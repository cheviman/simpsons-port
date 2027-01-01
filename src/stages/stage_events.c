/**
 *    Name:        stages/stage_events.c
 *    Description: the stage events: holding the scroll, the waves of enemies
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    01-01-2027
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (Konami, 1991), decompiled into C by tools/decompile.py with the names of
 *    symbols.txt.
 */
#include "game.h"

/* Runs the stage event that holds the scroll while there are more enemies than its count. */
void scroll_lock_update(struct object *object, uint8_t state)
{
	switch (state)
	{
	case SCROLL_LOCK_START:
		scroll_lock_start(object);
		return;
	case SCROLL_LOCK:
		scroll_lock(object);
		return;
	}
}

/* Runs the stage event that holds the scroll and puts in waves of enemies, by its step. */
void enemy_waves_update(struct object *object, uint8_t state)
{
	switch (state)
	{
	case ENEMY_WAVES_START:
		enemy_waves_start(object);
		break;
	case ENEMY_WAVES_SPAWN:
		enemy_waves_spawn(object);
		break;
	case ENEMY_WAVES_NEXT:
		enemy_waves_next(object);
		break;
	case ENEMY_WAVES_END:
		enemy_waves_end(object);
		break;
	}
	game.camera_x_held--;
}

/* Runs the stage event that puts in objects and, once no enemy is left, two more goons. */
void cleared_wave_update(struct object *object, uint8_t state)
{
	switch (state)
	{
	case CLEARED_WAVE_START:
		cleared_wave_start(object);
		return;
	case CLEARED_WAVE_WAIT:
		cleared_wave_wait(object);
		return;
	}
}

/* Puts in one helper object, or two from difficulty 3, then waits for the wave of enemies to be cleared. */
void cleared_wave_start(struct object *object)
{
	object->x = 224;
	struct object *child = spawn_child_object(object, cleared_wave_child_1);
	if (child != NULL)
		child->story_actor.awaited = object;
	if (game.difficulty >= 3)
	{
		child = spawn_child_object(object, cleared_wave_child_2);
		if (child != NULL)
			child->story_actor.awaited = object;
	}
	object->state++;
	cleared_wave_wait(object);
}

/* Holds the scroll until no enemy is left, then moves to the stage's next part, plays the stage 7 music
   and puts in two goons. */
void cleared_wave_wait(struct object *object)
{
	if (game.enemies_present != 0)
	{
		game.camera_x_held--;
		return;
	}
	game.stage_part = 2;
	queue_sound(SONG_STAGE_7);
	object->flags = OBJECT_FREE;
	spawn_child_object(object, cleared_wave_child_3);
	spawn_child_object(object, cleared_wave_child_4);
}

/* Starts holding the scroll. */
void scroll_lock_start(struct object *object)
{
	object->state++;
	scroll_lock(object);
}

/* Holds the scroll while there are more enemies than its count, then goes away. */
void scroll_lock(struct object *object)
{
	if (object->scroll_lock.enemies_left < game.enemies_present)
	{
		game.camera_x_held--;
		return;
	}
	object->flags = OBJECT_FREE;
}

/* Takes its spawn list and its counts by its spawn's state: the enemies left for the next wave (by the
   players) and for its end. */
void enemy_waves_start(struct object *object)
{
	uint8_t wave = object->enemy_waves.next_wave_enemies;

	object->enemy_waves.end_enemies = enemy_waves_end_enemies[wave];
	object->enemy_waves.spawns = enemy_wave_spawn_lists[wave];
	object->enemy_waves.next_wave_enemies = enemy_waves_next_wave_enemies[wave * 4 + ((game.player_count - 1) & 3)];
	object->state++;
}

/* Puts in the spawns of the current wave for which enough players are present. */
void enemy_waves_spawn(struct object *object)
{
	const struct timed_spawn *spawn = object->enemy_waves.spawns;

	if (spawn->wave == 0xFF)
	{
		object->state = ENEMY_WAVES_END;
		return;
	}
	while (spawn->wave == object->enemy_waves.wave)
	{
		if (spawn->players < game.stage_player_count)
		{
			struct object *enemy = take_free_object_for_spawn(spawn->flags);

			if (enemy != NULL)
			{
				enemy->parameter = spawn->state;
				enemy->type = spawn->type;
				enemy->x = spawn->x * 8;
				enemy->y = spawn->y * 8 + game.camera_y;
				uint8_t enemy_z = spawn->z;
				enemy->z = enemy_z;
				enemy->floor_z = enemy_z;
			}
		}
		spawn++;
		object->enemy_waves.spawns = spawn;
	}
	object->state++;
}

/* Waits until the enemies are down to the wave's count, then goes on to the next wave. */
void enemy_waves_next(struct object *object)
{
	if (game.enemies_present <= object->enemy_waves.next_wave_enemies)
	{
		object->enemy_waves.wave++;
		object->state--;
	}
}

/* Once the list has ended, waits until the enemies are down to its last count and goes away. */
void enemy_waves_end(struct object *object)
{
	if (game.enemies_present <= object->enemy_waves.end_enemies)
		object->flags = OBJECT_FREE;
}
