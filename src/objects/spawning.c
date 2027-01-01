/**
 *    Name:        objects/spawning.c
 *    Description: the stage's spawns by the scroll, the free-slot search, child objects, the enemy limit
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    01-01-2027
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (Konami, 1991), decompiled into C by tools/decompile.py with the names of
 *    symbols.txt.
 */
#include "game.h"

/* Puts an object of list 2 in a free slot, with the type and offset from the object that the record
   gives; NULL when there is no room. */
struct object *spawn_list_2_child(struct object *object, const struct child_object *child_object)
{
	struct object *child;

	if (!take_free_object(&child, 2))
		return NULL;
	child->type = child_object->list;
	place_child_object(object, child_object, child);
	return child;
}

/* At a stage's start: points the spawns at the scene's spawn list, puts in the spawns already due, and
   runs the four object lists once. */
void start_stage_objects(void)
{
	game.nearest_player_found = &game.objects[0];
	game.enemies_present = 0;
	game.spawn_next = *spawn_list_places[game.scene];
	spawn_stage_objects();
	run_enemies();
	run_list_1_objects();
	run_child_objects();
	run_stage_event();
}

/* Sets a spawn's object up: its type, parameter (the spawn's state), place (just off the right edge, or the
   left with bit 7 of the spawn's flags), height and floor. */
static void spawn_set_up_object(struct object *spawned, const struct spawn *record)
{
	spawned->type = record->kind;
	spawned->state = 0;
	spawned->parameter = record->state;
	spawned->x = record->x - game.camera_x + 64;
	if (record->flags & 0x80)
		spawned->x -= 352;
	spawned->x_fraction = 0;
	uint16_t height_on_screen = -(record->y * 8) + game.camera_y;
	spawned->y = height_on_screen + 400;
	spawned->y_fraction = 0;
	uint8_t spawn_height = record->depth;
	spawned->z = spawn_height;
	spawned->z_fraction = 0;
	spawned->floor_z = spawn_height;
	spawned->carried = false;
	spawned->blocked = 0;
}

/* Puts in every spawn of the scene's list the camera has reached (its x within 336 pixels past the
   camera's, in the cemetery by the climb), unless the stage holds too many enemies: each in a free slot
   of its list, with its type, parameter, place (just off the right edge, or the left when 128 is added
   to its flags), height and floor; spawns above the game's difficulty are skipped. */
void CONSOLE_ORIGINAL(spawn_stage_objects)(void)
{
	game.enemy_walk_speed = enemy_speeds_by_rank[game.rank] * 2;
	game.stage_player_count = game.player_count;
	if (!game.in_cemetery)
	{
		if (check_enemy_limit())
			return;
	}
	for (;;)
	{
		const struct spawn *record = game.spawn_next;

		if (record->x >= 0xFF00)
			break;
		if (!game.in_cemetery)
		{
			uint16_t spawn_edge = game.camera_x + 336;

			if (spawn_edge < record->x)
				break;
		}
		else
		{
			if (game.cemetery_scroll < record->x)
				break;
			if (!(record->flags & 0xC))
			{
				if (check_enemy_limit())
				{
					game.spawn_next = game.spawn_next + 1;
					continue;
				}
			}
		}
		if (game.difficulty >= record->level)
		{
			struct object *spawned = take_free_object_for_spawn(record->flags);

			if (spawned != NULL)
				spawn_set_up_object(spawned, record);
		}
		game.spawn_next = game.spawn_next + 1;
	}
}

/* Takes a free object in the list a spawn's flags name. */
struct object *take_free_object_for_spawn(uint8_t spawn_flags)
{
	struct object *slot;

	if (!take_free_object(&slot, (spawn_flags & 0xC) >> 2))
		return NULL;
	return slot;
}

/* Takes the first free object of an object list (0 enemies, 1, 2 child objects, 3 the stage's event),
   cleared but for its sprites' place and hidden. False when the list is full. */
bool take_free_object(struct object **p_slot, uint8_t list_number)
{
	uint8_t slots_left = object_list_sizes[list_number];
	struct object *slot_object = &game.objects[object_lists[list_number]];

	while (slot_object->flags != OBJECT_FREE)
	{
		slot_object = slot_object + 1;
		slots_left--;
		if (slots_left == 0)
		{
			*p_slot = slot_object;
			return false;
		}
	}
	struct sprite_entry *free_slot_sprites = slot_object->sprites;
	clear_object(slot_object);
	slot_object->sprites = free_slot_sprites;
	slot_object->flags = OBJECT_HIDDEN;
	*p_slot = slot_object;
	return true;
}

/* Puts in a child object a record describes (child_object: its list, state and type) at an offset from
   the object. */
struct object *spawn_child_object(struct object *object, const struct child_object *record)
{
	struct object *child;

	if (!take_free_object(&child, record->list))
		return NULL;
	child->parameter = record->state;
	child->type = record->type;
	place_child_object(object, record, child);
	return child;
}

/* Places a new child object at the record's offset from its parent (the x offset mirrored, and the child
   turned, when the parent faces left), keeping the parent in it. */
void place_child_object(struct object *object, const struct child_object *record, struct object *child)
{
	child->parent = object;
	child->state = 0;
	int16_t child_dx = record->dx;
	if (object->attributes & OBJECT_FACES_LEFT)
	{
		child->attributes |= OBJECT_FACES_LEFT;
		child_dx = -child_dx;
	}
	child->x = child_dx + object->x;
	child->y = record->dy + object->y;
	child->z = record->dz + object->z;
	child->carried = false;
}

/* Works out how many enemies the stage holds at most (by the difficulty and the scene, in the cemetery
   by the players) and whether there are more; in most scenes holding the camera's x scroll
   while there are; with a hold flag set (one nothing writes), holds both scrolls instead. */
bool check_enemy_limit(void)
{
	if (game.in_cemetery)
	{
		game.enemies_allowed = cemetery_enemy_limits_by_players[game.player_count];
		switch (game.scene)
		{
		case SCENE_STAGE_1:
		case SCENE_STAGE_2:
		case SCENE_FOREST:
		case SCENE_STAGE_4:
		case SCENE_STAGE_5:
		case SCENE_STAGE_6:
		case SCENE_STAGE_7:
		case SCENE_STAGE_8:
			return hold_scroll_over_enemy_limit(game.enemies_allowed);
		case 2:
		case SCENE_CEMETERY:
		case 7:
		case 10:
			return compare_enemy_limit(game.enemies_allowed);
		}
	}
	if (game.hold_both_scrolls)
	{
		game.camera_x_held = 1;
		game.camera_y_held = true;
		return false;
	}
	game.enemies_allowed = enemy_limits_by_difficulty[game.difficulty];
	game.enemies_allowed += extra_enemies_by_scene[game.scene];
	switch (game.scene)
	{
	case SCENE_STAGE_1:
	case SCENE_STAGE_2:
	case SCENE_FOREST:
	case SCENE_STAGE_4:
	case SCENE_STAGE_5:
	case SCENE_STAGE_6:
	case SCENE_STAGE_7:
	case SCENE_STAGE_8:
		return hold_scroll_over_enemy_limit(game.enemies_allowed);
	case 2:
	case SCENE_CEMETERY:
	case 7:
	case 10:
		return compare_enemy_limit(game.enemies_allowed);
	}
	unreachable();
}

/* Holds the camera's x scroll while there are more enemies than the limit (true), lets it go
   otherwise. */
bool hold_scroll_over_enemy_limit(uint8_t enemy_limit)
{
	game.camera_x_held = 0;
	uint8_t enemies = game.enemies_present;
	if (enemy_limit < enemies)
		game.camera_x_held--;
	return enemy_limit < enemies;
}

/* Whether there are more enemies than the limit, without touching the scroll. */
bool compare_enemy_limit(uint8_t enemy_limit)
{
	return enemy_limit < game.enemies_present;
}
