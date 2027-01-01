/**
 *    Name:        bosses/bear.c
 *    Description: stage 5's boss, the bear, and its cage's parts
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    01-01-2027
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (Konami, 1991), decompiled into C by tools/decompile.py with the names of
 *    symbols.txt.
 */
#include "game.h"

/* Runs the bear, stage 5's boss: shows its gauge and runs its state */
void bear(struct object *object)
{
	stage_boss_set_gauge(object, bear_gauge_healths, 3);
	switch (object->bear.phase)
	{
	case BEAR_START:
		bear_start(object);
		return;
	case BEAR_WAIT_ENTRANCE:
		bear_wait_entrance(object);
		return;
	case BEAR_STIR:
		bear_stir(object);
		return;
	case BEAR_BREAK_OUT:
		bear_break_out(object);
		return;
	case BEAR_STEP_OUT:
		bear_step_out(object);
		return;
	case BEAR_ROAR:
		bear_roar(object);
		return;
	case BEAR_CHOOSE_TARGET:
		bear_choose_target(object);
		return;
	case BEAR_WALK:
		bear_walk(object);
		return;
	case BEAR_SWIPE:
		bear_swipe(object);
		return;
	case BEAR_START_CHARGE:
		bear_start_charge(object);
		return;
	case BEAR_CHARGE:
		bear_charge(object);
		return;
	case BEAR_RECOVER:
	case BEAR_RECOVER_2:
		bear_recover(object);
		return;
	case BEAR_KNOCKED_DOWN:
		bear_knocked_down(object);
		return;
	case BEAR_CHANGE:
		bear_change(object);
		return;
	case BEAR_CHANGED:
		bear_changed(object);
		return;
	case BEAR_LONG_GET_UP:
		bear_long_get_up(object);
		return;
	case BEAR_GET_UP:
		bear_get_up(object);
		return;
	case BEAR_ATTACK_WAIT:
		bear_attack_wait(object);
		return;
	case BEAR_DEFEATED:
		bear_defeated(object);
		return;
	}
	unreachable();
}

/* A part of the bear's cage: shakes while the bear stirs, flies off as it breaks out */
void bear_part(struct object *object)
{
	if (object->flags == OBJECT_HIDDEN)
	{
		object->flags = OBJECT_SHOWN;
		object->kind = KIND_MOES_AND_GORGE_SCENERY;
		object->animation = ANIMATION_RESTART | 17;
		return;
	}
	if (object->bear_part.phase != 0)
	{
		int16_t z_speed = object->z_speed;

		if (object->z < 0)
		{
			object->z = 0;
			int16_t gravity = -z_speed;
			z_speed = gravity >> 1;
		}
		object->z_speed = z_speed - PIXELS(3) / 8;
		if (object->y <= 118)
			object->flags = OBJECT_FREE;
		return;
	}
	uint8_t parts_phase = game.object_group_count;
	if (parts_phase == 0)
		return;
	if (parts_phase != 1)
	{
		object->bear_part.phase = parts_phase;
		const struct part_flight *flight_record = &bear_part_flights[object->bear_part.number];
		object->x_speed = flight_record->speed_x;
		object->y_speed = PIXELS(flight_record->speed_y);
		object->z_speed = PIXELS(flight_record->speed_z);
		object->flags = OBJECT_SHOWN | OBJECT_IN_AIR;
		return;
	}
	object->z = object->bear_part.rest_height;
	if ((game.frame_count + object->bear_part.number) & 4)
		object->z += 2;
	object->animation_flags = ANIMATION_DRAW_NOW;
}

/* Puts the boulder in the air: it hurts who it touches while the bear has any life left. */
static void bear_boulder_set_hit(struct object *object)
{
	struct object *bear = object->parent;

	object->flags = OBJECT_SHOWN | OBJECT_HITTABLE | OBJECT_IN_AIR;
	object->damage = 4;
	object->attack = HIT_BLOW;
	if (bear->vitality == 0)
	{
		object->flags = OBJECT_SHOWN | OBJECT_IN_AIR;
		object->damage = 0;
		object->attack = HIT_NONE;
	}
}

/* A boulder the bear's steps and knock-downs bring down: it falls, bounces toward the front and breaks
   apart, hurting players while the bear has life; while the bear has more than 72 it hits the enemies
   instead on every other frame. */
void bear_boulder(struct object *object)
{
	if (object->flags == OBJECT_HIDDEN)
	{
		object->flags = OBJECT_SHOWN | OBJECT_HITTABLE | OBJECT_IN_AIR;
		object->shadow_player = OF_NO_PLAYER;
		object->kind = KIND_BOULDER;
		object->animation = ANIMATION_RESTART | 3;
		object->box_width = 16;
		object->box_depth = 4;
		object->box_height = 16;
		object->box_dz = 16;
		object->x = (random_byte() & 0x1F) * 8 + 96;
		object->y = 240 + game.camera_y;
		object->z = 128;
		return;
	}
	if (object->bear_boulder.landed)
	{
		if (object->animation_flags & ANIMATION_ENDED)
			object->flags = OBJECT_FREE;
		return;
	}
	int16_t z_speed = object->z_speed;
	if (object->z < 0)
	{
		if (z_speed < -PIXELS(17) / 16)
		{
			queue_sound(SOUND_CRASH);
			object->y_speed = -PIXELS(3) / 2;
		}
		object->z = 0;
		int16_t rebound_thrice = -z_speed * 3;
		z_speed = rebound_thrice >> 2;
		int16_t row = 152 + game.camera_y;
		if (object->y <= row)
		{
			object->z_speed = 0;
			object->y_speed = 0;
			object->kind = KIND_OBSTACLES;
			object->animation = ANIMATION_RESTART;
			object->bear_boulder.landed++;
			return;
		}
	}
	object->z_speed = z_speed - PIXELS(3) / 8;
	if (!(game.frame_count & 1))
		bear_boulder_set_hit(object);
	else
	{
		object->flags = OBJECT_SHOWN | OBJECT_IN_AIR;
		if (object->parent->vitality <= 72)
		{
			bear_boulder_set_hit(object);
			return;
		}
		object->damage = 1;
		object->attack = HIT_FLINCH;
		check_hits_with_enemies(object);
	}
}

/* The effect shown as the beaten bear changes */
void bear_change_effect(struct object *object)
{
	if (object->flags == OBJECT_HIDDEN)
	{
		object->flags = OBJECT_SHOWN;
		object->kind = KIND_FIREMAN_GOON;
		object->animation = ANIMATION_RESTART | 17;
		queue_sound(SOUND_BURST);
		return;
	}
	if (object->animation_flags & ANIMATION_ENDED)
		object->flags = OBJECT_FREE;
}

/* Sets the bear up and puts in the parts of its cage */
void bear_start(struct object *object)
{
	object->kind = KIND_BEAR;
	object->vitality = 224;
	object->bear.flinch_health = 224;
	object->bear.attack_health = 224;
	object->x += 64;
	object->enemy_class = -1;
	object->entrance_pending = 0xFF;
	object->attributes = OBJECT_FACES_LEFT;
	object->hit_from_behind = 0x40;
	game.cage_part_offsets = bear_part_offsets;
	game.cage_part_number = 0;
	game.cage_parts_left = 8;
	bear_put_parts(object, bear_start_child_2);
	game.cage_parts_left = 10;
	bear_put_parts(object, bear_start_child_3);
	game.cage_parts_left = 6;
	bear_put_parts(object, bear_start_child_1);
	game.object_group_count = 0;
	object->bear.phase++;
}

/* Puts in up to 11 cage parts from a child record, each at its offset */
void bear_put_parts(struct object *object, const struct child_object *child_record)
{
	do
	{
		if (game.cage_part_number >= 11)
			break;
		struct object *part = spawn_child_object(object, child_record);
		if (part != NULL)
		{
			const struct cage_part_offset *offset = game.cage_part_offsets;

			part->x += offset->dx;
			part->y += offset->dy;
			part->z += offset->dz;
			part->bear_part.rest_height = part->z;
			game.cage_part_offsets = offset + 1;
			part->enemy_class = -1;
			part->entrance_pending = 0xFF;
			part->bear_part.number = game.cage_part_number;
			game.cage_part_number++;
		}
	} while (--game.cage_parts_left != 0);
}

/* Waits for the stage to let it in, then stirs */
void bear_wait_entrance(struct object *object)
{
	if (game.stage_scrolls_on)
		return;
	queue_sound(SOUND_FADE_OUT);
	object->enemy_class = ENEMY_CLASS_NONE;
	object->entrance_pending = 0;
	stage_boss_set_state(object, BEAR_STIR, 60, ANIMATION_RESTART | 10);
}

/* Shakes its cage, then starts breaking out */
void bear_stir(struct object *object)
{
	if (--object->bear.wait == 0)
	{
		game.object_group_count = 1;
		stage_boss_set_state(object, BEAR_BREAK_OUT, 250, ANIMATION_RESTART | 10);
	}
}

/* Breaks out of its cage: the parts shake, then fly; its tiles are cleared */
void bear_break_out(struct object *object)
{
	if (--object->bear.wait == 0)
	{
		stage_boss_set_state(object, BEAR_STEP_OUT, 40, ANIMATION_RESTART);
		object->x_speed = -PIXELS(1);
		object->y_speed = -PIXELS(1);
		return;
	}
	uint8_t wait_left = object->bear.wait;
	if (wait_left == 220)
		game.boss_arrived = 1;
	if (wait_left > 75 && wait_left < 0x80)
	{
		game.object_group_count = 0;
		if (!(wait_left & 0x10))
			game.object_group_count++;
		return;
	}
	if (wait_left != 75)
		return;
	uint8_t row = floor_cell_under(object);
	/* (the whole rows of four, all along the map) */
	uint8_t first_row = row & 0x1C;
	for (uint8_t floor_row = first_row; floor_row < first_row + 4; floor_row++)
		for (uint8_t column = 0; column < LAYER_COLUMNS; column++)
			FLOOR_CELL_AT(column, floor_row) = 0;
	object->flags = OBJECT_SHOWN;
	object->y += 16;
	queue_sound(SOUND_BEAR_BREAKS_OUT);
	game.object_group_count = 2;
}

/* Steps out with a roar and takes its hit box */
void bear_step_out(struct object *object)
{
	game.boss_arrived = 0;
	if (object->bear.wait == 38)
		queue_sound(VOICE_BEAR_STEPS_OUT);
	if (--object->bear.wait != 0)
		return;
	stage_boss_set_hit_box(object, bear_box);
	queue_sound(SOUND_BEAR_ROARS);
	stage_boss_set_state(object, BEAR_ROAR, 60, ANIMATION_RESTART | 9);
}

/* Waits out its roar, then turns to a player */
void bear_roar(struct object *object)
{
	if (--object->bear.wait != 0)
	{
		bear_move(object);
		return;
	}
	bear_turn_to_player(object);
}

/* Goes to choosing its target, facing the nearest player. */
void bear_turn_to_player(struct object *object)
{
	bear_face_player(object, BEAR_CHOOSE_TARGET, 16);
}

/* The bear takes the given state with the nearest player as its target, hurtable; if it has already
   roared at a downed player it only thinks, else it roars when a player is down and moves on when none
   is. */
void bear_face_player(struct object *object, uint8_t phase, uint8_t wait)
{
	stage_boss_set_hit_box(object, bear_box);
	stage_boss_set_state(object, phase, wait, ANIMATION_RESTART | 9);
	object->bear.chase_target = enemy_target_nearest_player(object);
	stage_boss_unshield(object);
	if (object->bear.taunted)
	{
		bear_think(object);
		return;
	}
	if (!stage_boss_any_player_down())
	{
		bear_move(object);
		return;
	}
	object->bear.taunted++;
	queue_sound(SOUND_BEAR_ROARS);
	stage_boss_set_state(object, BEAR_ROAR, 60, ANIMATION_RESTART | 10);
	bear_check_hit(object);
}

/* Picks its target, at random or the nearest player, and walks */
void bear_choose_target(struct object *object)
{
	if (--object->bear.wait != 0)
	{
		bear_move(object);
		return;
	}
	uint8_t roll = random_byte();
	struct object *chosen_target;
	if (!(roll & 8))
	{
		chosen_target = &game.objects[(roll & 3) * 2];
		if (chosen_target->flags == OBJECT_FREE)
			chosen_target = enemy_target_nearest_player(object);
	}
	else
		chosen_target = enemy_target_nearest_player(object);
	object->bear.chase_target = chosen_target;
	stage_boss_set_state(object, BEAR_WALK, 0, ANIMATION_RESTART);
	bear_move(object);
}

/* A step of the bear: shakes the screen and at random, more often the higher the rank, brings down
   boulders. */
static void bear_stomp(struct object *object)
{
	game.screen_shake_on = 1;
	game.screen_shake_kind = 2;
	queue_sound(SOUND_BEAR_WALKS);
	uint16_t boulder_roll = game.rank * 8 * random_byte();
	if (boulder_roll >= (game_rules.boss_balance ? 0x8000 : 0x3000))
	{
		const struct child_object *boulder_record = bear_boulder_child_1;

		if ((object->vitality < 32 || object->vitality >= 0x80) && !(random_byte() & 3))
			boulder_record = bear_boulder_child_2;
		spawn_child_object(object, boulder_record);
	}
}

/* Walks the bear to its target, turning to it every 8 frames. */
static void bear_walk_to_target(struct object *object)
{
	struct object *target = object->bear.chase_target;

	if (game.frame_count & 7)
	{
		uint8_t direction = direction_to_beside(object, target, game.players_playing >> 4);

		stage_boss_walk_by_rank(object, bear_walk_speeds, direction);
		bear_move(object);
		return;
	}
	bool facing = (object->attributes & OBJECT_FACES_LEFT) != 0;
	if (!is_left_of(object, target))
	{
		if (!facing)
		{
			object->attributes |= OBJECT_FACES_LEFT;
			object->animation_flags |= ANIMATION_DRAW_NOW;
		}
		stage_boss_walk_by_rank(object, bear_walk_speeds, direction_to_beside(object, target, -38));
		bear_move(object);
		return;
	}
	if (facing)
	{
		object->attributes &= ~OBJECT_FACES_LEFT;
		object->animation_flags |= ANIMATION_DRAW_NOW;
	}
	stage_boss_walk_by_rank(object, bear_walk_speeds, direction_to_beside(object, target, 38));
	bear_move(object);
}

/* Walks at its target, shaking the screen and dropping boulders, and swipes at a player in reach */
void bear_walk(struct object *object)
{
	if (object->animation_flags & ANIMATION_MARK)
		bear_stomp(object);
	game.reach_x = 48;
	game.reach_y = 8;
	if (!stage_boss_find_near_player(object))
	{
		bear_walk_to_target(object);
		return;
	}
	queue_sound(SOUND_SWING);
	object->box_width = 40;
	object->box_dx = -6;
	stage_boss_face_nearest_player(object);
	if (game.player_count != 1)
	{
		if (stage_boss_any_player_off_floor())
		{
			stage_boss_set_state(object, BEAR_SWIPE, 0, ANIMATION_RESTART | 1);
			if (!game_rules.open_bosses)
				stage_boss_shield(object);
			bear_swipe(object);
			return;
		}
	}
	uint8_t health_lost = object->bear.attack_health - object->vitality;
	if (health_lost > 16)
	{
		object->bear.attack_health = object->vitality;
		stage_boss_set_state(object, BEAR_ATTACK_WAIT, 1, ANIMATION_RESTART | 10);
	}
	else
	{
		uint8_t wait = bear_attack_delays_by_players[game.player_count - 1];

		stage_boss_set_state(object, BEAR_ATTACK_WAIT, wait, ANIMATION_RESTART | 10);
	}
	bear_move(object);
}

/* After its wind-up, charges across the screen */
void bear_start_charge(struct object *object)
{
	if (!(object->animation_flags & ANIMATION_ENDED))
	{
		bear_charge_check_hit(object);
		return;
	}
	object->flags = OBJECT_SHOWN | OBJECT_HITTABLE;
	stage_boss_set_state(object, BEAR_CHARGE, 0, ANIMATION_RESTART | 12);
	object->x_speed = bear_charge_speeds_by_rank[game.rank / 4];
	if (object->attributes & OBJECT_FACES_LEFT)
		object->x_speed = -object->x_speed;
	stage_boss_set_hit_box(object, bear_charge_box);
	bear_charge_check_hit(object);
}

/* Its hits while charging: flashes, or beaten */
void bear_charge_check_hit(struct object *object)
{
	if (stage_boss_check_hit(object, bear_beaten_vitality))
	{
		if (object->vitality == 0)
		{
			bear_beaten(object);
			return;
		}
		request_palette_effect(39);
		object->flags = OBJECT_SHOWN | OBJECT_HITTABLE | OBJECT_INVULNERABLE;
	}
	stage_boss_move_on_screen(object);
}

/* Hurts while it charges; stops into a pose, then gets up */
void bear_charge(struct object *object)
{
	object->damage = 8;
	object->attack = HIT_KNOCK_DOWN;
	if (object->x_speed == 0)
	{
		object->damage = 0;
		object->attack = HIT_NONE;
		object->flags = OBJECT_SHOWN | OBJECT_HITTABLE;
		stage_boss_set_state(object, BEAR_GET_UP, 0, ANIMATION_RESTART | 8);
	}
	bear_charge_check_hit(object);
}

/* Gets up unhurtable, then turns to a player */
void bear_get_up(struct object *object)
{
	stage_boss_shield(object);
	if (!(object->animation_flags & ANIMATION_ENDED))
	{
		bear_move(object);
		return;
	}
	bear_face_player(object, BEAR_CHOOSE_TARGET, 3);
}

/* Waits before its swipe, then swipes */
void bear_attack_wait(struct object *object)
{
	if (--object->bear.wait != 0)
	{
		bear_move(object);
		return;
	}
	stage_boss_set_state(object, BEAR_SWIPE, 0, ANIMATION_RESTART | 1);
	if (!game_rules.open_bosses)
		stage_boss_shield(object);
	bear_swipe(object);
}

/* Its swipe's damage on the attack frames */
void bear_swipe(struct object *object)
{
	if (stage_boss_attack_frame(object, 8, HIT_KNOCK_UP))
	{
		bear_turn_to_player(object);
		return;
	}
	bear_check_hit(object);
}

/* Moves until its animation ends, then turns to a player */
void bear_recover(struct object *object)
{
	stage_boss_move_on_screen(object);
	if (object->animation_flags & ANIMATION_ENDED)
		bear_face_player(object, BEAR_CHOOSE_TARGET, 1);
}

/* Knocked down: lands shaking the screen, maybe bringing boulders down */
void bear_knocked_down(struct object *object)
{
	if (!stage_boss_move_on_screen(object))
		return;
	if (object->bear.wait == 0)
	{
		bear_land(object);
		return;
	}
	if (--object->bear.wait != 0)
	{
		game.screen_shake_on = 1;
		game.screen_shake_kind = 1;
		if (game.rank > (game_rules.boss_balance ? 13 : 12))
		{
			spawn_child_object(object, bear_boulder_child_1);
			if (game.rank > (game_rules.boss_balance ? 21 : 20))
				spawn_child_object(object, bear_boulder_child_1);
		}
		if (!(random_byte() & 0x80))
		{
			bear_land(object);
			return;
		}
		stage_boss_knock_away(object, PIXELS(4), PIXELS(5) / 2);
		return;
	}
	game.screen_shake_on = 1;
	game.screen_shake_kind = 1;
	if (game.rank <= 8)
		return;
	spawn_child_object(object, bear_boulder_child_1);
	if (game.rank > (game_rules.boss_balance ? 17 : 15))
		spawn_child_object(object, bear_boulder_child_1);
}

/* Unused: lands the bear; it was meant to stop its x speed outside the area it keeps to, but no x is
   both left of 112 and right of 320, so it never does. */
void unused_bear_land_in_area(struct object *object)
{
	int16_t place_x = object->x;

	if (place_x < 112 && place_x > 320)
		object->x_speed = 0;
	bear_land(object);
}

/* Its landing after a knock-down: recovers (a longer animation every fourth time), or, beaten, starts
   its change */
void bear_land(struct object *object)
{
	if (object->vitality == 0)
	{
		stage_boss_set_state(object, BEAR_CHANGE, 0, ANIMATION_RESTART | 6);
		object->flags = OBJECT_SHOWN;
		object->zoom_x = NORMAL_SIZE;
		object->zoom_y = NORMAL_SIZE;
		object->damage = 0;
		object->attack = HIT_NONE;
		return;
	}
	if (++object->bear.bounces > 3)
	{
		object->bear.bounces = 0;
		stage_boss_set_state(object, BEAR_LONG_GET_UP, 0, ANIMATION_RESTART | 4);
		return;
	}
	if (!(object->animation_flags & ANIMATION_ENDED))
		return;
	stage_boss_set_state(object, BEAR_RECOVER_2, 0, ANIMATION_RESTART | 8);
}

/* Every fourth knock-down's longer animation, then it recovers */
void bear_long_get_up(struct object *object)
{
	if (object->animation_flags & ANIMATION_ENDED)
	{
		if (object->animation_flags & ANIMATION_ENDED)
			stage_boss_set_state(object, BEAR_RECOVER_2, 0, ANIMATION_RESTART | 8);
	}
}

/* The beaten bear shrinks at the end of its 256 frames, with an effect over it, and then changes into a fat
   goon. */
void bear_change(struct object *object)
{
	if (--object->bear.wait == 0)
	{
		object->bear.phase = BEAR_CHANGED;
		object->bear.wait = 120;
		object->kind = KIND_FAT_GOON;
		object->animation = ANIMATION_RESTART | 59;
		bear_changed(object);
		return;
	}
	/* (it does not shrink in the frame that the effect comes in) */
	if (object->bear.wait == 17 && spawn_child_object(object, bear_change_child) != NULL)
		return;
	if (object->bear.wait <= 40)
	{
		object->flags = OBJECT_SHOWN | OBJECT_ZOOMED;
		object->zoom_x++;
		object->zoom_y = object->zoom_x;
	}
}

/* Waits as its new self, then blinks out */
void bear_changed(struct object *object)
{
	if (--object->bear.wait == 0)
	{
		object->bear.phase = BEAR_DEFEATED;
		object->bear.wait = 90;
	}
}

/* Blinks out; then plays area_clear, marks the boss beaten and moves the stage on */
void bear_defeated(struct object *object)
{
	if (!stage_boss_blink_out(object, POINTS_30))
		return;
	queue_sound_unless_attract(SONG_AREA_CLEAR);
	stage_boss_is_beaten();
}

/* Moves it on the screen, then decides whether to charge */
void bear_move(struct object *object)
{
	stage_boss_move_on_screen(object);
	object->bear.taunted = 0;
	bear_think(object);
}

/* Charges now and then (more often with more players), unless a lone player is down */
void bear_think(struct object *object)
{
	object->flags |= OBJECT_SHOWN | OBJECT_HITTABLE;
	if (object->bear.charge_timer < 150 - game.player_count * 16)
	{
		bear_check_hit(object);
		return;
	}
	object->bear.charge_timer = 0;
	if (game.player_count == 1)
	{
		if (stage_boss_any_player_down())
		{
			bear_check_hit(object);
			return;
		}
	}
	queue_sound(SOUND_BEAR_ROARS);
	int16_t bear_x = object->x;
	if (bear_x >= 88)
	{
		if (bear_x > 354)
			object->attributes = OBJECT_FACES_LEFT;
	}
	else
		object->attributes = 0;
	stage_boss_set_state(object, BEAR_START_CHARGE, 0, ANIMATION_RESTART | 11);
	bear_check_hit(object);
}

/* Its hits: flinches with a flash, is knocked down or beaten */
void bear_check_hit(struct object *object)
{
	stage_boss_move_on_screen(object);
	if (object->bear.charge_timer != 255)
		object->bear.charge_timer++;
	if (!stage_boss_check_hit(object, bear_beaten_vitality))
		return;
	uint8_t flinch_animation;
	if ((object->attributes ^ object->hit_by->attributes) == 0)
		flinch_animation = ANIMATION_RESTART | 3;
	else
		flinch_animation = ANIMATION_RESTART | 2;
	stage_boss_set_state(object, BEAR_RECOVER, 0, flinch_animation);
	request_palette_effect(39);
	if (object->vitality == 0)
	{
		bear_beaten(object);
		return;
	}
	uint8_t health_lost = object->bear.flinch_health - object->vitality;
	if (health_lost > 12)
		bear_knocked_away(object);
}

/* Stops the sounds, plays boss_defeated and knocks it away */
void bear_beaten(struct object *object)
{
	queue_sound(SOUND_STOP);
	queue_sound_unless_attract(SONG_BOSS_DEFEATED);
	bear_knocked_away(object);
}

/* Knocked away, shaking the screen */
void bear_knocked_away(struct object *object)
{
	object->bear.flinch_health = object->vitality;
	stage_boss_set_state(object, BEAR_KNOCKED_DOWN, 2, ANIMATION_RESTART | 5);
	game.screen_shake_on = 1;
	game.screen_shake_kind = 1;
	stage_boss_knock_away(object, PIXELS(5), PIXELS(7) / 2);
}
