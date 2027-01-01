/**
 *    Name:        bosses/dreamland_boss.c
 *    Description: stage 6's boss, the Dreamland's: its forms, routines, hits and death
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    01-01-2027
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (Konami, 1991), decompiled into C by tools/decompile.py with the names of
 *    symbols.txt.
 */
#include "game.h"

/* Unused: prints in hex the first enemy's vitality, the Dreamland boss's vitality level for its form,
   the camera's x plus 336 and the cemetery's scroll (a debug display). */
void unused_show_debug_values(void)
{
	print_hex_byte(cell_column(unused_debug_tile_places[0]), cell_row(unused_debug_tile_places[0]), game.objects[14].vitality, 0);
	print_hex_byte(cell_column(unused_debug_tile_places[1]), cell_row(unused_debug_tile_places[1]), game.dreamland_boss_phase_vitality, 0);
	uint16_t debug_value = game.camera_x + 336;
	print_hex_byte(cell_column(unused_debug_tile_places[6]), cell_row(unused_debug_tile_places[6]), debug_value >> 8, 0);
	print_hex_byte(cell_column(unused_debug_tile_places[7]), cell_row(unused_debug_tile_places[7]), debug_value, 0);
	debug_value = game.cemetery_scroll;
	print_hex_byte(cell_column(unused_debug_tile_places[8]), cell_row(unused_debug_tile_places[8]), debug_value >> 8, 0);
	print_hex_byte(cell_column(unused_debug_tile_places[9]), cell_row(unused_debug_tile_places[9]), debug_value, 0);
}

/* Runs the step routine given, then checks the boss's hits and turns it back at the stage's edges. */
void dreamland_boss_run_step(struct object *object, uint8_t step)
{
	switch (step)
	{
	case DREAMLAND_BOSS_SETUP:
		dreamland_boss_setup(object);
		break;
	case DREAMLAND_BOSS_ENTRANCE:
		dreamland_boss_entrance(object);
		break;
	case DREAMLAND_BOSS_FLINCH:
	case DREAMLAND_BOSS_FLINCH_2:
		dreamland_boss_flinch(object);
		break;
	case DREAMLAND_BOSS_CHASE:
		dreamland_boss_chase(object);
		break;
	case DREAMLAND_BOSS_CHARGE:
		dreamland_boss_charge(object);
		break;
	case DREAMLAND_BOSS_FIRST_FORM_HIT:
		dreamland_boss_first_form_hit(object);
		break;
	case DREAMLAND_BOSS_CHANGE_TO_SECOND_FORM:
		dreamland_boss_change_to_second_form(object);
		break;
	case DREAMLAND_BOSS_POSE:
		dreamland_boss_pose(object);
		break;
	case DREAMLAND_BOSS_LEAP:
		dreamland_boss_leap(object);
		break;
	case DREAMLAND_BOSS_SECOND_FORM_HIT:
		dreamland_boss_second_form_hit(object);
		break;
	case DREAMLAND_BOSS_CHANGE_TO_THIRD_FORM:
		dreamland_boss_change_to_third_form(object);
		break;
	case DREAMLAND_BOSS_THIRD_FORM_WALK:
		dreamland_boss_third_form_walk(object);
		break;
	case DREAMLAND_BOSS_SPIT:
		dreamland_boss_spit(object);
		break;
	case DREAMLAND_BOSS_THIRD_FORM_HIT:
		dreamland_boss_third_form_hit(object);
		break;
	case DREAMLAND_BOSS_CHANGE_TO_LAST_FORM:
		dreamland_boss_change_to_last_form(object);
		break;
	case DREAMLAND_BOSS_WOBBLE:
		dreamland_boss_wobble(object);
		break;
	case DREAMLAND_BOSS_CREEP:
		dreamland_boss_creep(object);
		break;
	case DREAMLAND_BOSS_LASH:
		dreamland_boss_lash(object);
		break;
	case DREAMLAND_BOSS_DEFEAT:
		dreamland_boss_defeat(object);
		break;
	case OBJECT_BEATEN:
		dreamland_boss_beaten(object);
		break;
	case OBJECT_HURT:
		dreamland_boss_hit(object);
		break;
	}
	object_take_flinching_hit(object);
	dreamland_boss_bounce_off_edges(object);
}

/* Its vitality gone, the boss takes its plain hit box and goes to the step that ends its current form. */
void dreamland_boss_beaten(struct object *object)
{
	take_hit_box(object, object->hit_box);
	object->state = dreamland_boss_next_states[object->dreamland_boss.phase];
}

/* When the boss is hit: at or below its form's level for the players in the game it goes to its form's
   end, otherwise to its form's hit reaction. */
void dreamland_boss_hit(struct object *object)
{
	take_hit_box(object, object->hit_box);
	game.dreamland_boss_phase_vitality = dreamland_boss_vitality_level_rows[object->dreamland_boss.phase][game.player_count];
	if (object->vitality <= game.dreamland_boss_phase_vitality)
	{
		object->state = dreamland_boss_next_states[object->dreamland_boss.phase];
		return;
	}
	object->state = dreamland_boss_states_after[object->dreamland_boss.phase];
}

/* Sets the boss up hidden, with all the vitality there can be and out of the enemy count, with its
   sound, for its entrance. */
void dreamland_boss_setup(struct object *object)
{
	start_object_from_setup(object, dreamland_boss_object_setup);
	object->flags = OBJECT_HIDDEN;
	object->dreamland_boss.bounced_across = 4;
	object->dreamland_boss.bounced_in_depth = 4;
	object->shadow_player = 1;
	object->floor_z = 0;
	object->attributes = OBJECT_PRIORITY_1;
	object->vitality = 255;
	queue_sound(SOUND_BOSS_CRIES);
	object->dreamland_boss.phase = 0;
	object->enemy_class = -1;
	object->entrance_pending = 0xFF;
	object->state = DREAMLAND_BOSS_ENTRANCE;
	object->dreamland_boss.resume_step = DREAMLAND_BOSS_ENTRANCE;
	object->dreamland_boss.routine_step = 0;
	object->dreamland_boss.change_step = 0;
}

/* The dreamland boss's entrance, by its routine step. */
void dreamland_boss_entrance(struct object *object)
{
	switch (object->dreamland_boss.routine_step)
	{
	case DREAMLAND_BOSS_APPEAR:
		dreamland_boss_appear(object);
		return;
	case DREAMLAND_BOSS_DROP_IN:
		dreamland_boss_drop_in(object);
		return;
	case DREAMLAND_BOSS_BOUNCE_IN:
		dreamland_boss_bounce_in(object);
		return;
	case DREAMLAND_BOSS_SETTLE:
		dreamland_boss_settle(object);
		return;
	case DREAMLAND_BOSS_SHRINK:
		dreamland_boss_shrink(object);
		return;
	case DREAMLAND_BOSS_ENTRANCE_POSE:
		dreamland_boss_entrance_pose(object);
		return;
	case DREAMLAND_BOSS_ENTRANCE_POSE_END:
		dreamland_boss_entrance_pose_end(object);
		return;
	case DREAMLAND_BOSS_START_FIGHT:
		dreamland_boss_start_fight(object);
		return;
	}
}

/* Once the stage no longer scrolls on, shows the boss at four times its size, high over the stage, with
   a sound. */
void dreamland_boss_appear(struct object *object)
{
	if (game.stage_scrolls_on)
		return;
	object->flags = OBJECT_SHOWN | OBJECT_ZOOMED | OBJECT_IN_AIR;
	object->enemy_class = ENEMY_CLASS_NONE;
	object->entrance_pending = 0;
	object->zoom_x = NORMAL_SIZE / 4;
	object->zoom_y = NORMAL_SIZE / 4;
	object->animation = ANIMATION_RESTART;
	queue_sound(SOUND_FADE_OUT);
	object->attributes |= OBJECT_FACES_LEFT;
	object->x = 288;
	object->z = 352;
	game.camera_x_held--;
	object->dreamland_boss.routine_step++;
}

/* Drops the boss; when it lands it bounces with a thud and its attacking hit box. */
void dreamland_boss_drop_in(struct object *object)
{
	object->flags = OBJECT_SHOWN | OBJECT_ZOOMED | OBJECT_IN_AIR;
	if (dreamland_boss_fall(object))
	{
		object->flags = OBJECT_SHOWN | OBJECT_HITTABLE | OBJECT_ZOOMED | OBJECT_IN_AIR | OBJECT_INVULNERABLE;
		take_hit_box(object, dreamland_boss_attack_box);
		object->z_speed = PIXELS(2);
		queue_sound(SOUND_HEAVY_THUD);
		object->dreamland_boss.routine_step++;
	}
	game.camera_x_held--;
}

/* Pulls the bouncing boss down; when it lands it takes its plain hit box and waits 64 frames. */
void dreamland_boss_bounce_in(struct object *object)
{
	if (apply_gravity(object))
	{
		take_hit_box(object, dreamland_boss_body_box);
		object->timer = 64;
		object->dreamland_boss.routine_step++;
	}
	object->flags = OBJECT_SHOWN | OBJECT_ZOOMED | OBJECT_IN_AIR;
	game.camera_x_held--;
}

/* Counts the wait down, then waits 128 frames more. */
void dreamland_boss_settle(struct object *object)
{
	object->flags = OBJECT_SHOWN | OBJECT_ZOOMED | OBJECT_IN_AIR;
	if (--object->timer == 0)
	{
		object->timer = 128;
		object->dreamland_boss.routine_step++;
	}
	game.camera_x_held--;
}

/* Shrinks the boss to its own size; after the wait makes it hittable and marks the boss as arrived. */
void dreamland_boss_shrink(struct object *object)
{
	uint8_t grown_zoom = object->zoom_x + 1;

	if (grown_zoom < NORMAL_SIZE)
	{
		object->zoom_x = grown_zoom;
		object->zoom_y = grown_zoom;
		object->flags = OBJECT_SHOWN | OBJECT_ZOOMED | OBJECT_IN_AIR;
	}
	if (--object->timer == 0)
	{
		object->flags = OBJECT_SHOWN | OBJECT_HITTABLE | OBJECT_IN_AIR;
		object->animation = ANIMATION_RESTART | 1;
		game.boss_arrived = 1;
		object->dreamland_boss.routine_step++;
	}
	game.camera_x_held--;
}

/* When that animation ends, plays the entrance's next one for 64 frames. */
void dreamland_boss_entrance_pose(struct object *object)
{
	if (object->animation_flags & ANIMATION_ENDED)
	{
		object->animation = ANIMATION_RESTART | 2;
		object->timer = 64;
		object->dreamland_boss.routine_step++;
	}
	game.camera_x_held--;
}

/* Counts down, then plays the entrance's next animation for 128 frames. */
void dreamland_boss_entrance_pose_end(struct object *object)
{
	if (--object->timer == 0)
	{
		object->animation = ANIMATION_RESTART | 3;
		object->timer = 128;
		object->dreamland_boss.routine_step++;
	}
	game.camera_x_held--;
}

/* Counts down, then starts the boss's first form: it chases the players. */
void dreamland_boss_start_fight(struct object *object)
{
	if (--object->timer == 0)
	{
		object->dreamland_boss.phase = 1;
		object->vitality = 255;
		object->dreamland_boss.routine_step = DREAMLAND_BOSS_CHASE_START;
		object->state = DREAMLAND_BOSS_CHASE;
		object->dreamland_boss.resume_step = DREAMLAND_BOSS_CHASE;
	}
}

/* Turns the boss's flash on. */
void dreamland_boss_flash_on(struct object *object)
{
	object->attributes |= OBJECT_OWN_COLOUR;
	object->animation_flags = ANIMATION_DRAW_NOW;
}

/* Turns the boss's flash off. */
void dreamland_boss_flash_off(struct object *object)
{
	object->attributes &= ~OBJECT_OWN_COLOUR;
	object->animation_flags = ANIMATION_DRAW_NOW;
}

/* Turns the boss's flash over. */
void dreamland_boss_flash_toggle(struct object *object)
{
	object->attributes ^= OBJECT_OWN_COLOUR;
	object->animation_flags = ANIMATION_DRAW_NOW;
}

/* The boss's flinch when hit while it cannot be beaten, by action_step; it goes on with its routine
   meanwhile. */
void dreamland_boss_flinch(struct object *object)
{
	switch (object->action_step)
	{
	case DREAMLAND_BOSS_FLINCH_START:
		dreamland_boss_flinch_start(object);
		break;
	case DREAMLAND_BOSS_FLINCH_END:
		dreamland_boss_flinch_end(object);
		break;
	}
	dreamland_boss_run_step(object, object->dreamland_boss.resume_step);
}

/* Flashes the boss for 8 frames with the hit sound. */
void dreamland_boss_flinch_start(struct object *object)
{
	object->flags = OBJECT_SHOWN | OBJECT_IN_AIR;
	dreamland_boss_flash_on(object);
	queue_sound(SOUND_BOSS_HIT);
	object->dreamland_boss.flash_time = 8;
	object->action_step++;
}

/* Counts the flash down, then the boss goes back to its routine. */
void dreamland_boss_flinch_end(struct object *object)
{
	if (--object->dreamland_boss.flash_time != 0)
		return;
	object->flags = OBJECT_SHOWN | OBJECT_HITTABLE | OBJECT_IN_AIR;
	take_hit_box(object, dreamland_boss_body_box);
	dreamland_boss_flash_off(object);
	object->state = object->dreamland_boss.resume_step;
}

/* The first form's chase, by its routine step: legs at the nearest player and rests, until it is in line
   with its player. */
void dreamland_boss_chase(struct object *object)
{
	switch (object->dreamland_boss.routine_step)
	{
	case DREAMLAND_BOSS_CHASE_START:
		dreamland_boss_chase_start(object);
		return;
	case DREAMLAND_BOSS_CHASE_LEG:
		dreamland_boss_chase_leg(object);
		return;
	case DREAMLAND_BOSS_CHASE_RUN:
		dreamland_boss_chase_run(object);
		return;
	case DREAMLAND_BOSS_CHASE_NEXT_LEG:
		dreamland_boss_chase_next_leg(object);
		return;
	case DREAMLAND_BOSS_CHASE_REST:
		dreamland_boss_chase_rest(object);
		return;
	case DREAMLAND_BOSS_CHASE_REST_END:
		dreamland_boss_chase_rest_end(object);
		return;
	}
}

/* Starts the chase with 8 legs. */
void dreamland_boss_chase_start(struct object *object)
{
	object->flags = OBJECT_SHOWN | OBJECT_HITTABLE | OBJECT_IN_AIR;
	dreamland_boss_flash_off(object);
	object->animation = ANIMATION_RESTART | 6;
	object->dreamland_boss.count = 8;
	object->dreamland_boss.routine_step++;
	dreamland_boss_chase_leg(object);
}

/* Sends the boss at the nearest player for the leg's time (dreamland_boss_chase_leg_times), standing if
   already less than 4 apart in depth; at the eighth leg it goes to its rest. */
void dreamland_boss_chase_leg(struct object *object)
{
	struct object *nearest_player = enemy_target_nearest_player(object);
	int16_t dy = nearest_player->y - object->y;
	uint16_t depth_distance = dy < 0 ? -dy : dy;

	if (depth_distance < 4)
	{
		object->x_speed = 0;
		object->y_speed = 0;
	}
	else
		set_speeds_from_direction(object, direction_to(object, nearest_player), WALK_HALF_PIXELS(3));
	if (--object->dreamland_boss.count == 0)
	{
		object->dreamland_boss.routine_step = DREAMLAND_BOSS_CHASE_REST;
		return;
	}
	object->timer = dreamland_boss_chase_leg_times[object->dreamland_boss.count];
	object->dreamland_boss.routine_step++;
}

/* Counts the leg's time down. */
void dreamland_boss_chase_run(struct object *object)
{
	if (--object->timer == 0)
		object->dreamland_boss.routine_step++;
}

/* Goes on to the next leg, unless in line with its player. */
void dreamland_boss_chase_next_leg(struct object *object)
{
	object->dreamland_boss.routine_step = DREAMLAND_BOSS_CHARGE_DASH;
	dreamland_boss_check_in_line(object);
}

/* Stops the boss with an animation for 64 frames. */
static void dreamland_boss_stand(struct object *object, uint8_t animation)
{
	object->animation = animation;
	object->x_speed = 0;
	object->y_speed = 0;
	object->timer = 64;
	object->dreamland_boss.routine_step++;
}

/* When its animation ends, stops the boss for 64 frames. */
void dreamland_boss_chase_rest(struct object *object)
{
	if (object->animation_flags & ANIMATION_ENDED)
		dreamland_boss_stand(object, ANIMATION_RESTART | 2);
	dreamland_boss_check_in_line(object);
}

/* Counts the rest down and starts the chase again. */
void dreamland_boss_chase_rest_end(struct object *object)
{
	if (--object->timer == 0)
		object->dreamland_boss.routine_step = DREAMLAND_BOSS_CHARGE_WIND_UP;
	dreamland_boss_check_in_line(object);
}

/* When the boss is in line with its player (less than 4 apart in depth), sends it charging. */
void dreamland_boss_check_in_line(struct object *object)
{
	int16_t dy = object->target->y - object->y;
	uint16_t apart = dy < 0 ? -dy : dy;

	if (apart < 4)
	{
		object->dreamland_boss.routine_step = DREAMLAND_BOSS_CHARGE_WIND_UP;
		object->state = DREAMLAND_BOSS_CHARGE;
		object->dreamland_boss.resume_step = DREAMLAND_BOSS_CHARGE;
	}
}

/* The first form's charge across the screen, by its routine step. */
void dreamland_boss_charge(struct object *object)
{
	switch (object->dreamland_boss.routine_step)
	{
	case DREAMLAND_BOSS_CHARGE_WIND_UP:
		dreamland_boss_charge_wind_up(object);
		return;
	case DREAMLAND_BOSS_CHARGE_DASH:
		dreamland_boss_charge_dash(object);
		return;
	case DREAMLAND_BOSS_CHARGE_END:
		dreamland_boss_charge_end(object);
		return;
	}
}

/* Stops the boss for 64 frames before its charge. */
void dreamland_boss_charge_wind_up(struct object *object)
{
	object->flags = OBJECT_SHOWN | OBJECT_HITTABLE | OBJECT_IN_AIR;
	dreamland_boss_stand(object, ANIMATION_RESTART | 6);
}

/* Counts down, then dashes the boss across at its player with its attacking hit box for 48 frames. */
void dreamland_boss_charge_dash(struct object *object)
{
	if (--object->timer != 0)
		return;
	object->x_speed = PIXELS(8);
	if (object->target->x < object->x)
		object->x_speed = -object->x_speed;
	take_hit_box(object, dreamland_boss_attack_box);
	object->timer = 48;
	object->dreamland_boss.routine_step++;
}

/* Counts the dash down, gives back the plain hit box and goes back to the chase. */
void dreamland_boss_charge_end(struct object *object)
{
	if (--object->timer != 0)
		return;
	take_hit_box(object, dreamland_boss_body_box);
	object->state = DREAMLAND_BOSS_CHASE;
	object->dreamland_boss.resume_step = DREAMLAND_BOSS_CHASE;
	object->dreamland_boss.routine_step = 0;
}

/* Turns the boss's speeds back once where it meets the stage's edges, across or in depth; that it did is
   kept until it is away from them. */
void dreamland_boss_bounce_off_edges(struct object *object)
{
	if (!(floor_ahead(object) & 0x80))
	{
		object->dreamland_boss.bounced_across = 0;
		object->dreamland_boss.bounced_in_depth = 0;
		return;
	}
	if (!object->dreamland_boss.bounced_in_depth)
	{
		if (floor_ahead_y(object) & 0x80)
		{
			object->dreamland_boss.side_flip ^= 0x80;
			object->dreamland_boss.bounced_in_depth++;
			object->y_speed = -object->y_speed;
		}
	}
	if (object->dreamland_boss.bounced_across)
		return;
	if (floor_ahead_x(object) & 0x80)
	{
		object->dreamland_boss.side_flip ^= 0x80;
		object->dreamland_boss.bounced_across++;
		object->x_speed = -object->x_speed;
		return;
	}
	if (!object->dreamland_boss.bounced_in_depth)
	{
		object->x_speed = -object->x_speed;
		object->y_speed = -object->y_speed;
	}
}

/* Pulls the boss down hard; returns true when it has landed on its floor. */
bool dreamland_boss_fall(struct object *object)
{
	object->z_speed -= PIXELS(3) / 4;
	if (object->z_speed >= 0)
		return false;
	if (object->z_speed < -PIXELS(16))
		object->z_speed = -PIXELS(16) + PART_OF_PIXEL(object->z_speed);
	uint16_t land_at_height = object->floor_z + 16;
	uint16_t height = object->z;
	if (land_at_height < height)
		return false;
	object->z_speed = 0;
	object->z = object->floor_z;
	object->animation_flags = ANIMATION_DRAW_NOW;
	return true;
}

/* The end of the first form, by its change step: it changes into its second form. */
void dreamland_boss_change_to_second_form(struct object *object)
{
	switch (object->dreamland_boss.change_step)
	{
	case DREAMLAND_BOSS_SECOND_CHANGE_START:
		dreamland_boss_second_change_start(object);
		return;
	case DREAMLAND_BOSS_SECOND_CHANGE_FLASH:
		dreamland_boss_second_change_flash(object);
		return;
	case DREAMLAND_BOSS_SECOND_FORM_START:
		dreamland_boss_second_form_start(object);
		return;
	}
}

/* Stops the boss for 128 frames and goes on to the next step of its change. */
static void dreamland_boss_stop_to_change(struct object *object)
{
	object->x_speed = 0;
	object->y_speed = 0;
	object->z_speed = 0;
	object->timer = 128;
	object->dreamland_boss.change_step++;
}

/* Stops the boss, unbeatable, for 128 frames. */
void dreamland_boss_second_change_start(struct object *object)
{
	object->flags = OBJECT_SHOWN | OBJECT_HITTABLE | OBJECT_IN_AIR;
	object->dreamland_boss.resume_step = DREAMLAND_BOSS_CHANGE_TO_SECOND_FORM;
	object->dreamland_boss.phase = 0;
	object->animation = ANIMATION_RESTART | 1;
	dreamland_boss_stop_to_change(object);
}

/* Flashes the boss; after the wait it takes its next form's look with a sound and puts in its shadow. */
void dreamland_boss_second_change_flash(struct object *object)
{
	dreamland_boss_flash_toggle(object);
	if (--object->timer != 0)
		return;
	queue_sound(SOUND_THUD);
	object->kind = KIND_BUBBLES_2;
	object->animation = ANIMATION_RESTART | 4;
	spawn_child_object(object, dreamland_boss_second_change_flash_child);
	object->flags = OBJECT_SHOWN;
	object->timer = 64;
	object->dreamland_boss.change_step++;
}

/* Flashes the boss; after the wait starts its next form with its whole vitality. */
static void dreamland_boss_start_form(struct object *object, uint8_t phase, uint8_t flags, uint8_t state)
{
	dreamland_boss_flash_toggle(object);
	if (--object->timer != 0)
		return;
	dreamland_boss_flash_off(object);
	object->dreamland_boss.phase = phase;
	object->vitality = 255;
	object->flags = flags;
	take_hit_box(object, dreamland_boss_body_box);
	object->state = state;
	object->dreamland_boss.resume_step = state;
	object->dreamland_boss.routine_step = 0;
	object->dreamland_boss.change_step = 0;
	object->dreamland_boss.keeps_acting = 0;
}

/* Flashes the boss; after the wait starts its second form with its round of poses. */
void dreamland_boss_second_form_start(struct object *object)
{
	dreamland_boss_start_form(object, 2, OBJECT_SHOWN | OBJECT_HITTABLE, DREAMLAND_BOSS_POSE);
}

/* The first form's hit reaction, by action_step; while it only flashes it goes on with its routine. */
void dreamland_boss_first_form_hit(struct object *object)
{
	switch (object->action_step)
	{
	case DREAMLAND_BOSS_FIRST_FORM_HIT_START:
		dreamland_boss_first_form_hit_start(object);
		break;
	case DREAMLAND_BOSS_KNOCKED_UP:
		dreamland_boss_knocked_up(object);
		break;
	case DREAMLAND_BOSS_KNOCKED_RISE:
		dreamland_boss_knocked_rise(object);
		break;
	case DREAMLAND_BOSS_KNOCKED_FALL:
		dreamland_boss_knocked_fall(object);
		break;
	case DREAMLAND_BOSS_KNOCKED_LAND:
		dreamland_boss_knocked_land(object);
		break;
	case DREAMLAND_BOSS_KNOCKED_GET_UP:
		dreamland_boss_knocked_get_up(object);
		break;
	case DREAMLAND_BOSS_FIRST_FORM_FLASH_END:
		dreamland_boss_first_form_flash_end(object);
		break;
	case DREAMLAND_BOSS_FIRST_FORM_FLASH_END_CHARGE:
		dreamland_boss_first_form_flash_end_charge(object);
		break;
	}
	if (!object->dreamland_boss.keeps_acting)
		return;
	dreamland_boss_run_step(object, object->dreamland_boss.resume_step);
}

/* Counts the flash down; at its end the boss can be hit again and goes on with the given state. True while
   it flashes. */
static bool dreamland_boss_flash_down(struct object *object, uint8_t state)
{
	if (--object->dreamland_boss.flash_time != 0)
		return true;
	dreamland_boss_flash_off(object);
	object->flags = OBJECT_SHOWN | OBJECT_HITTABLE | OBJECT_IN_AIR;
	object->state = state;
	object->dreamland_boss.resume_step = state;
	return false;
}

/* Counts the flash down and goes on with the charge. */
void dreamland_boss_first_form_flash_end(struct object *object)
{
	if (dreamland_boss_flash_down(object, DREAMLAND_BOSS_CHARGE))
		return;
	object->action_step = 0;
}

/* Counts the flash down and starts a charge from its wind-up. */
void dreamland_boss_first_form_flash_end_charge(struct object *object)
{
	if (dreamland_boss_flash_down(object, DREAMLAND_BOSS_CHARGE))
		return;
	object->dreamland_boss.routine_step = 0;
	object->action_step = 0;
}

/* Flashes the hit boss with the hit sound; every eighth hit knocks it high into the air toward its
   player. */
void dreamland_boss_first_form_hit_start(struct object *object)
{
	object->flags = OBJECT_SHOWN | OBJECT_IN_AIR;
	dreamland_boss_flash_on(object);
	queue_sound(SOUND_BOSS_HIT);
	if (!(--object->dreamland_boss.hit_count & (game_rules.boss_balance ? 3 : 7)))
	{
		object->dreamland_boss.keeps_acting = 0;
		object->animation = ANIMATION_RESTART | 5;
		object->x_speed = PIXELS(1);
		object->z_speed = PIXELS(13);
		if (object->target->x < object->x)
			object->x_speed = -object->x_speed;
		object->timer = 32;
		object->action_step++;
		return;
	}
	object->dreamland_boss.keeps_acting = 1;
	object->dreamland_boss.flash_time = 8;
	if (object->dreamland_boss.resume_step != DREAMLAND_BOSS_CHARGE)
	{
		object->action_step = DREAMLAND_BOSS_FIRST_FORM_FLASH_END_CHARGE;
		return;
	}
	object->action_step = DREAMLAND_BOSS_FIRST_FORM_FLASH_END;
}

/* Turns the flash off for the knocked boss. */
void dreamland_boss_knocked_up(struct object *object)
{
	dreamland_boss_flash_off(object);
	object->action_step++;
	dreamland_boss_knocked_rise(object);
}

/* Pulls the knocked boss down; once it falls it takes its attacking hit box. */
void dreamland_boss_knocked_rise(struct object *object)
{
	if (object->z_speed < 0)
	{
		object->action_step++;
		object->flags = OBJECT_SHOWN | OBJECT_HITTABLE | OBJECT_IN_AIR | OBJECT_INVULNERABLE;
		take_hit_box(object, dreamland_boss_attack_box);
		return;
	}
	if (apply_gravity(object))
		dreamland_boss_knocked_bounce(object);
}

/* Pulls the knocked boss down hard; when it lands it bounces with a thud. */
void dreamland_boss_knocked_fall(struct object *object)
{
	if (!dreamland_boss_fall(object))
		return;
	dreamland_boss_knocked_bounce(object);
}

/* Bounces the landed boss up again with the next of dreamland_boss_bounce_animations and a thud. */
void dreamland_boss_knocked_bounce(struct object *object)
{
	object->retarget_time--;
	object->animation = dreamland_boss_bounce_animations[object->retarget_time & 3];
	object->flags = OBJECT_SHOWN | OBJECT_IN_AIR;
	object->x_speed = 0;
	object->y_speed = 0;
	object->z_speed = PIXELS(4);
	queue_sound(SOUND_HEAVY_THUD);
	object->action_step = DREAMLAND_BOSS_KNOCKED_LAND;
	take_hit_box(object, dreamland_boss_body_box);
}

/* Pulls the boss down hard; when it lands, a thud and a 32 frames' wait. */
void dreamland_boss_knocked_land(struct object *object)
{
	if (!dreamland_boss_fall(object))
		return;
	object->flags = OBJECT_SHOWN | OBJECT_IN_AIR;
	object->timer = 32;
	queue_sound(SOUND_HEAVY_THUD);
	object->action_step++;
}

/* Counts the wait down and sends the boss back to its chase. */
void dreamland_boss_knocked_get_up(struct object *object)
{
	if (--object->timer == 0)
	{
		object->flags = OBJECT_SHOWN | OBJECT_HITTABLE | OBJECT_IN_AIR;
		object->state = DREAMLAND_BOSS_CHASE;
		object->dreamland_boss.resume_step = DREAMLAND_BOSS_CHASE;
		object->action_step = 0;
		object->dreamland_boss.routine_step = 0;
	}
}

/* The second form's round of poses, by its routine step, measuring its player and turning back at the
   edges. */
void dreamland_boss_pose(struct object *object)
{
	switch (object->dreamland_boss.routine_step)
	{
	case DREAMLAND_BOSS_NEXT_POSE:
		dreamland_boss_next_pose(object);
		break;
	case DREAMLAND_BOSS_HOLD_POSE:
		dreamland_boss_hold_pose(object);
		break;
	}
	enemy_look_at_target(object, object->target);
	dreamland_boss_bounce_off_edges(object);
}

/* Takes the next pose of the round (dreamland_boss_pose_times, dreamland_boss_pose_animations); the mark
   after the last one ends the round. */
void dreamland_boss_next_pose(struct object *object)
{
	object->flags = OBJECT_SHOWN | OBJECT_HITTABLE;
	take_hit_box(object, dreamland_boss_body_box);
	dreamland_boss_flash_off(object);
	object->dreamland_boss.keeps_acting = 0;
	if (--object->dreamland_boss.hit_count & 3)
		object->dreamland_boss.keeps_acting++;
	object->retarget_time--;
	int8_t pose_time = dreamland_boss_pose_times[object->retarget_time & 7];
	if (pose_time < 0)
	{
		dreamland_boss_end_poses(object);
		return;
	}
	object->timer = pose_time;
	object->animation = dreamland_boss_pose_animations[object->retarget_time & 7];
	object->dreamland_boss.routine_step++;
}

/* Holds the pose for its time. */
void dreamland_boss_hold_pose(struct object *object)
{
	if (--object->timer != 0)
	{
		enemy_face_target(object);
		return;
	}
	dreamland_boss_end_poses(object);
}

/* Ends the round of poses and sends the boss leaping, facing its player. */
void dreamland_boss_end_poses(struct object *object)
{
	object->dreamland_boss.routine_step = DREAMLAND_BOSS_LEAP_CROUCH;
	object->state = DREAMLAND_BOSS_LEAP;
	object->dreamland_boss.resume_step = DREAMLAND_BOSS_LEAP;
	dreamland_boss_flash_off(object);
	object->flags = OBJECT_SHOWN | OBJECT_HITTABLE;
	take_hit_box(object, dreamland_boss_body_box);
	enemy_face_target(object);
}

/* The second form's leap at its player, by its routine step, turning back at the edges. */
void dreamland_boss_leap(struct object *object)
{
	switch (object->dreamland_boss.routine_step)
	{
	case DREAMLAND_BOSS_LEAP_CROUCH:
		dreamland_boss_leap_crouch(object);
		break;
	case DREAMLAND_BOSS_LEAP_TAKE_OFF:
		dreamland_boss_leap_take_off(object);
		break;
	case DREAMLAND_BOSS_LEAP_RISE:
		dreamland_boss_leap_rise(object);
		break;
	case DREAMLAND_BOSS_LEAP_FALL:
		dreamland_boss_leap_fall(object);
		break;
	case DREAMLAND_BOSS_LEAP_REBOUND:
		dreamland_boss_leap_rebound(object);
		break;
	case DREAMLAND_BOSS_LEAP_LAND:
		dreamland_boss_leap_land(object);
		break;
	}
	dreamland_boss_bounce_off_edges(object);
}

/* Crouches the boss, turned to the nearest player. */
void dreamland_boss_leap_crouch(struct object *object)
{
	object->flags = OBJECT_SHOWN | OBJECT_HITTABLE;
	dreamland_boss_flash_off(object);
	take_hit_box(object, dreamland_boss_body_box);
	object->dreamland_boss.keeps_acting = 1;
	object->x_speed = 0;
	object->y_speed = 0;
	enemy_look_at_target(object, enemy_target_nearest_player(object));
	object->animation = ANIMATION_RESTART | 11;
	object->dreamland_boss.routine_step++;
	enemy_face_target(object);
}

/* When the crouch ends, leaps the boss at its player, as far and high as its distance asks, with a
   sound. */
void dreamland_boss_leap_take_off(struct object *object)
{
	if (!(object->animation_flags & ANIMATION_ENDED))
		return;
	queue_sound(SOUND_DREAMLAND_BOSS_LEAPS);
	object->dreamland_boss.holder_attributes_seen = (object->target_dx >> 4) & 0xF;
	uint8_t angle = direction_to(object, object->target);
	set_speeds_from_direction(object, angle, dreamland_boss_leap_speeds[object->dreamland_boss.holder_attributes_seen]);
	object->z_speed = PIXELS(dreamland_boss_leap_heights[object->dreamland_boss.holder_attributes_seen]);
	object->flags = OBJECT_SHOWN;
	object->dreamland_boss.routine_step++;
	enemy_face_target(object);
}

/* Pulls the leaping boss down; lands it if it comes down. */
void dreamland_boss_leap_rise(struct object *object)
{
	object->flags = OBJECT_SHOWN;
	if (object->z_speed < 0)
		object->dreamland_boss.routine_step++;
	if (apply_gravity(object))
		dreamland_boss_leap_bounce(object);
}

/* Pulls the falling boss down hard until it lands. */
void dreamland_boss_leap_fall(struct object *object)
{
	if (!dreamland_boss_fall(object))
		return;
	dreamland_boss_leap_bounce(object);
}

/* The landed boss bounces up again with its attacking hit box and a thud. */
void dreamland_boss_leap_bounce(struct object *object)
{
	object->flags = OBJECT_SHOWN | OBJECT_HITTABLE | OBJECT_INVULNERABLE;
	take_hit_box(object, dreamland_boss_attack_box);
	queue_sound(SOUND_HEAVY_THUD);
	object->animation = ANIMATION_RESTART | 4;
	object->z_speed = PIXELS(4);
	object->dreamland_boss.routine_step = DREAMLAND_BOSS_LEAP_REBOUND;
}

/* Makes the bouncing boss unhittable while it comes down. */
void dreamland_boss_leap_rebound(struct object *object)
{
	object->flags = OBJECT_SHOWN;
	object->dreamland_boss.routine_step++;
	dreamland_boss_leap_land(object);
}

/* When the boss lands, stops it with its plain hit box and starts another round of poses. */
void dreamland_boss_leap_land(struct object *object)
{
	if (!apply_gravity(object))
		return;
	object->x_speed = 0;
	object->y_speed = 0;
	object->state = DREAMLAND_BOSS_POSE;
	object->dreamland_boss.resume_step = DREAMLAND_BOSS_POSE;
	object->dreamland_boss.routine_step = 0;
	dreamland_boss_flash_off(object);
	object->flags = OBJECT_SHOWN | OBJECT_HITTABLE;
	take_hit_box(object, dreamland_boss_body_box);
}

/* The second form's hit reaction, by action_step; while it only flashes it goes on with its routine. */
void dreamland_boss_second_form_hit(struct object *object)
{
	switch (object->action_step)
	{
	case DREAMLAND_BOSS_SECOND_FORM_HIT_START:
		dreamland_boss_second_form_hit_start(object);
		break;
	case DREAMLAND_BOSS_SECOND_FORM_REEL:
		dreamland_boss_second_form_reel(object);
		break;
	case DREAMLAND_BOSS_SECOND_FORM_RECOVER:
		dreamland_boss_second_form_recover(object);
		break;
	case DREAMLAND_BOSS_SECOND_FORM_FLASH_END:
		dreamland_boss_second_form_flash_end(object);
		break;
	}
	if (!object->dreamland_boss.keeps_acting)
		return;
	dreamland_boss_run_step(object, object->dreamland_boss.resume_step);
}

/* Counts the flash down and sends the boss back to its routine. */
void dreamland_boss_second_form_flash_end(struct object *object)
{
	if (--object->dreamland_boss.flash_time != 0)
		return;
	object->flags = OBJECT_SHOWN | OBJECT_HITTABLE;
	take_hit_box(object, dreamland_boss_body_box);
	dreamland_boss_flash_off(object);
	object->state = object->dreamland_boss.resume_step;
}

/* Flashes the hit boss with the hit sound: while it keeps acting it only flashes, otherwise it reels. */
void dreamland_boss_second_form_hit_start(struct object *object)
{
	object->flags = OBJECT_SHOWN;
	dreamland_boss_flash_on(object);
	object->x_speed = 0;
	object->y_speed = 0;
	queue_sound(SOUND_BOSS_HIT);
	if (!object->dreamland_boss.keeps_acting)
	{
		object->animation = ANIMATION_RESTART | 9;
		object->action_step++;
		return;
	}
	object->dreamland_boss.flash_time = 8;
	object->action_step = DREAMLAND_BOSS_SECOND_FORM_FLASH_END;
}

/* Turns the reeling boss's flash off. */
void dreamland_boss_second_form_reel(struct object *object)
{
	dreamland_boss_flash_off(object);
	object->action_step++;
	dreamland_boss_second_form_recover(object);
}

/* When the reel ends, gives back the plain hit box and starts another round of poses. */
void dreamland_boss_second_form_recover(struct object *object)
{
	if (!(object->animation_flags & ANIMATION_ENDED))
		return;
	object->flags = OBJECT_SHOWN | OBJECT_HITTABLE;
	take_hit_box(object, dreamland_boss_body_box);
	object->state = DREAMLAND_BOSS_POSE;
	object->dreamland_boss.resume_step = DREAMLAND_BOSS_POSE;
	object->action_step = 0;
	object->dreamland_boss.routine_step = 0;
}

/* The end of the second form, by its change step: it falls and changes into its third form. */
void dreamland_boss_change_to_third_form(struct object *object)
{
	switch (object->dreamland_boss.change_step)
	{
	case DREAMLAND_BOSS_THIRD_CHANGE_START:
		dreamland_boss_third_change_start(object);
		return;
	case DREAMLAND_BOSS_THIRD_CHANGE_LAND:
		dreamland_boss_third_change_land(object);
		return;
	case DREAMLAND_BOSS_THIRD_CHANGE_FLASH:
		dreamland_boss_third_change_flash(object);
		return;
	case DREAMLAND_BOSS_THIRD_CHANGE_KIND:
		dreamland_boss_third_change_kind(object);
		return;
	case DREAMLAND_BOSS_THIRD_FORM_START:
		dreamland_boss_third_form_start(object);
		return;
	}
}

/* Makes the boss unbeatable with the hit sound. */
void dreamland_boss_third_change_start(struct object *object)
{
	object->flags = OBJECT_SHOWN | OBJECT_HITTABLE | OBJECT_IN_AIR;
	object->dreamland_boss.resume_step = DREAMLAND_BOSS_CHANGE_TO_THIRD_FORM;
	object->dreamland_boss.phase = 0;
	queue_sound(SOUND_BOSS_HIT);
	object->dreamland_boss.change_step++;
	dreamland_boss_third_change_land(object);
}

/* Pulls the boss down; when it lands, plays its next animation for 128 frames. */
void dreamland_boss_third_change_land(struct object *object)
{
	if (apply_gravity(object))
	{
		object->flags = OBJECT_SHOWN | OBJECT_HITTABLE | OBJECT_IN_AIR;
		object->animation = ANIMATION_RESTART | 5;
		dreamland_boss_stop_to_change(object);
	}
}

/* Flashes the boss; after the wait it turns back to its bubbles look. */
void dreamland_boss_third_change_flash(struct object *object)
{
	dreamland_boss_flash_toggle(object);
	if (--object->timer == 0)
	{
		object->kind = KIND_BUBBLES;
		object->animation = ANIMATION_RESTART | 1;
		object->timer = 64;
		object->dreamland_boss.change_step++;
	}
}

/* Flashes the boss; after the wait it turns into its next look. */
void dreamland_boss_third_change_kind(struct object *object)
{
	dreamland_boss_flash_toggle(object);
	if (--object->timer == 0)
	{
		object->kind = KIND_BUBBLES_3;
		object->animation = ANIMATION_RESTART | 5;
		object->timer = 64;
		object->dreamland_boss.change_step++;
	}
}

/* Flashes the boss; after the wait starts its third form, hittable again and with full vitality. */
void dreamland_boss_third_form_start(struct object *object)
{
	dreamland_boss_start_form(object, 3, OBJECT_SHOWN | OBJECT_HITTABLE | OBJECT_IN_AIR, DREAMLAND_BOSS_THIRD_FORM_WALK);
}

/* When the boss's animation ends, sends it spitting. */
void dreamland_boss_check_spit(struct object *object)
{
	if (object->animation_flags & ANIMATION_ENDED)
	{
		object->state = DREAMLAND_BOSS_SPIT;
		object->dreamland_boss.resume_step = DREAMLAND_BOSS_SPIT;
		object->dreamland_boss.routine_step = 0;
	}
}

/* The third form's walk at its player, by its routine step, until it spits. */
void dreamland_boss_third_form_walk(struct object *object)
{
	switch (object->dreamland_boss.routine_step)
	{
	case DREAMLAND_BOSS_THIRD_FORM_WALK_START:
		dreamland_boss_third_form_walk_start(object);
		break;
	case DREAMLAND_BOSS_THIRD_FORM_APPROACH:
		dreamland_boss_third_form_approach(object);
		break;
	case DREAMLAND_BOSS_THIRD_FORM_CLOSE_IN:
		dreamland_boss_third_form_close_in(object);
		break;
	}
	dreamland_boss_check_spit(object);
	enemy_look_at_target(object, object->target);
	dreamland_boss_bounce_off_edges(object);
}

/* Starts the walk at the nearest player. */
void dreamland_boss_third_form_walk_start(struct object *object)
{
	object->flags = OBJECT_SHOWN | OBJECT_HITTABLE | OBJECT_IN_AIR;
	dreamland_boss_flash_off(object);
	object->dreamland_boss.keeps_acting = 1;
	object->animation = ANIMATION_RESTART | 6;
	enemy_target_nearest_player(object);
	object->dreamland_boss.side_flip ^= 0x80;
	object->timer = 255;
	object->dreamland_boss.routine_step++;
}

/* Walks the boss across, turning round at the edges and every 255 frames (in depth at a player far away
   across), until it is less than 3 apart in depth from its player; picks the nearest player every 32
   frames. */
void dreamland_boss_third_form_approach(struct object *object)
{
	int8_t past_side = object->target_direction - TURN / 4 - object->dreamland_boss.side_flip;

	if (object->target_dx < 256 || past_side < 0)
	{
		object->y_speed = 0;
		object->x_speed = PIXELS(1);
		if (object->dreamland_boss.side_flip & 0x80)
			object->x_speed = -object->x_speed;
	}
	else
	{
		object->x_speed = 0;
		object->y_speed = PIXELS(1);
		if (object->target_direction & 0x80)
			object->y_speed = -object->y_speed;
	}
	if (object->target_dy < 3)
		object->dreamland_boss.routine_step++;
	if (--object->timer == 0)
		object->dreamland_boss.side_flip ^= 0x80;
	if (!(object->timer & 0x1F))
		enemy_target_nearest_player(object);
	enemy_face_target(object);
}

/* While in line with its player, faces that player and walks across only while 224 or more away; out of
   line it goes back to approaching. */
void dreamland_boss_third_form_close_in(struct object *object)
{
	if (object->target_dx >= 224)
	{
		object->y_speed = 0;
		object->x_speed = PIXELS(1);
		if (object->target_direction >= TURN / 4 && object->target_direction < (TURN * 3) / 4)
			object->x_speed = -object->x_speed;
	}
	else
		object->x_speed = 0;
	if (object->target_dy >= 3)
		object->dreamland_boss.routine_step--;
	if (!(--object->timer & 0x1F))
		enemy_target_nearest_player(object);
	enemy_face_target(object);
}

/* The third form's spit, by its routine step, turning back at the edges. */
void dreamland_boss_spit(struct object *object)
{
	switch (object->dreamland_boss.routine_step)
	{
	case DREAMLAND_BOSS_SPIT_START:
		dreamland_boss_spit_start(object);
		break;
	case DREAMLAND_BOSS_SPIT_BALL:
		dreamland_boss_spit_ball(object);
		break;
	case DREAMLAND_BOSS_SPIT_END:
		dreamland_boss_spit_end(object);
		break;
	}
	dreamland_boss_bounce_off_edges(object);
}

/* Stops the boss and starts its spit, turned to the nearest player. */
void dreamland_boss_spit_start(struct object *object)
{
	object->flags = OBJECT_SHOWN | OBJECT_HITTABLE | OBJECT_IN_AIR;
	dreamland_boss_flash_off(object);
	object->x_speed = 0;
	object->y_speed = 0;
	object->dreamland_boss.keeps_acting = 1;
	object->animation = ANIMATION_RESTART | 7;
	object->dreamland_boss.routine_step++;
	enemy_look_at_target(object, enemy_target_nearest_player(object));
	enemy_face_target(object);
}

/* On the marked frame spits a ball; on any other goes on to the end of the spit. */
void dreamland_boss_spit_ball(struct object *object)
{
	if (!(object->animation_flags & ANIMATION_MARK))
	{
		dreamland_boss_spit_end(object);
		return;
	}
	object->dreamland_boss.routine_step++;
	spawn_list_2_child(object, dreamland_boss_spit_ball_child);
}

/* When the spit ends, sends the boss walking again. */
void dreamland_boss_spit_end(struct object *object)
{
	if (object->animation_flags & ANIMATION_ENDED)
	{
		object->state = DREAMLAND_BOSS_THIRD_FORM_WALK;
		object->dreamland_boss.resume_step = DREAMLAND_BOSS_THIRD_FORM_WALK;
		object->dreamland_boss.routine_step = 0;
		object->flags = OBJECT_SHOWN | OBJECT_HITTABLE | OBJECT_IN_AIR;
		object->attributes &= ~OBJECT_OWN_COLOUR;
		object->animation_flags = ANIMATION_DRAW_NOW;
	}
}

/* The third form's hit reaction, by action_step; while it only flashes it goes on with its routine. */
void dreamland_boss_third_form_hit(struct object *object)
{
	switch (object->action_step)
	{
	case DREAMLAND_BOSS_THIRD_FORM_HIT_START:
		dreamland_boss_third_form_hit_start(object);
		break;
	case DREAMLAND_BOSS_THIRD_FORM_REEL:
		dreamland_boss_third_form_reel(object);
		break;
	case DREAMLAND_BOSS_THIRD_FORM_REEL_ON:
		dreamland_boss_third_form_reel_on(object);
		break;
	case DREAMLAND_BOSS_THIRD_FORM_REEL_MORE:
		dreamland_boss_third_form_reel_more(object);
		break;
	case DREAMLAND_BOSS_THIRD_FORM_RECOVER:
		dreamland_boss_third_form_recover(object);
		break;
	case DREAMLAND_BOSS_THIRD_FORM_FLASH_END:
		dreamland_boss_third_form_flash_end(object);
		break;
	case DREAMLAND_BOSS_THIRD_FORM_FLASH_END_SPIT:
		dreamland_boss_third_form_flash_end_spit(object);
		break;
	}
	if (!object->dreamland_boss.keeps_acting)
		return;
	dreamland_boss_run_step(object, object->dreamland_boss.resume_step);
}

/* Counts the flash down and goes on with the spit. */
void dreamland_boss_third_form_flash_end(struct object *object)
{
	if (dreamland_boss_flash_down(object, DREAMLAND_BOSS_SPIT))
		return;
	object->action_step = 0;
}

/* Counts the flash down and starts a spit from its beginning. */
void dreamland_boss_third_form_flash_end_spit(struct object *object)
{
	if (dreamland_boss_flash_down(object, DREAMLAND_BOSS_SPIT))
		return;
	object->dreamland_boss.routine_step = 0;
	object->action_step = 0;
}

/* Flashes the hit boss with the hit sound; every eighth hit makes it reel. */
void dreamland_boss_third_form_hit_start(struct object *object)
{
	object->flags = OBJECT_SHOWN | OBJECT_IN_AIR;
	dreamland_boss_flash_on(object);
	object->x_speed = 0;
	object->y_speed = 0;
	queue_sound(SOUND_BOSS_HIT);
	if (!(--object->dreamland_boss.hit_count & 7))
	{
		object->dreamland_boss.keeps_acting = 0;
		object->animation = ANIMATION_RESTART | 3;
		object->action_step++;
		return;
	}
	object->dreamland_boss.keeps_acting = 1;
	object->dreamland_boss.flash_time = 8;
	if (object->dreamland_boss.resume_step != DREAMLAND_BOSS_SPIT)
	{
		object->action_step = DREAMLAND_BOSS_THIRD_FORM_FLASH_END_SPIT;
		return;
	}
	object->action_step = DREAMLAND_BOSS_THIRD_FORM_FLASH_END;
}

/* Turns the reeling boss's flash off. */
void dreamland_boss_third_form_reel(struct object *object)
{
	dreamland_boss_flash_off(object);
	object->action_step++;
	dreamland_boss_third_form_reel_on(object);
}

/* When the current animation ends, plays its next one and goes on to the next step. */
void dreamland_boss_third_form_reel_on(struct object *object)
{
	if (object->animation_flags & ANIMATION_ENDED)
	{
		object->animation = ANIMATION_RESTART | 4;
		object->action_step++;
	}
}

/* When that animation ends, plays the next of dreamland_boss_repeat_animations. */
void dreamland_boss_third_form_reel_more(struct object *object)
{
	if (object->animation_flags & ANIMATION_ENDED)
	{
		object->retarget_time--;
		object->animation = dreamland_boss_repeat_animations[object->retarget_time & 3];
		object->action_step++;
	}
}

/* When that animation ends, sends the boss walking again. */
void dreamland_boss_third_form_recover(struct object *object)
{
	if (object->animation_flags & ANIMATION_ENDED)
	{
		object->animation = ANIMATION_RESTART | 6;
		object->flags = OBJECT_SHOWN | OBJECT_HITTABLE | OBJECT_IN_AIR;
		object->state = DREAMLAND_BOSS_THIRD_FORM_WALK;
		object->dreamland_boss.resume_step = DREAMLAND_BOSS_THIRD_FORM_WALK;
		object->action_step = 0;
	}
}

/* The end of the third form: runs the step of the change into its last form. */
void dreamland_boss_change_to_last_form(struct object *object)
{
	switch (object->dreamland_boss.change_step)
	{
	case DREAMLAND_BOSS_LAST_CHANGE_START:
		dreamland_boss_last_change_start(object);
		return;
	case DREAMLAND_BOSS_LAST_CHANGE_POSE:
		dreamland_boss_last_change_pose(object);
		return;
	case DREAMLAND_BOSS_LAST_CHANGE_KIND:
		dreamland_boss_third_change_flash(object);
		return;
	case DREAMLAND_BOSS_LAST_FORM_START:
		dreamland_boss_last_form_start(object);
		return;
	}
}

/* Stops the boss, unbeatable, for 128 frames. */
void dreamland_boss_last_change_start(struct object *object)
{
	object->flags = OBJECT_SHOWN | OBJECT_HITTABLE | OBJECT_IN_AIR;
	object->dreamland_boss.resume_step = DREAMLAND_BOSS_CHANGE_TO_LAST_FORM;
	object->dreamland_boss.phase = 0;
	object->animation = ANIMATION_RESTART | 3;
	dreamland_boss_stop_to_change(object);
}

/* Flashes the boss; after the wait it plays the next animation of the change and waits 64 frames. */
void dreamland_boss_last_change_pose(struct object *object)
{
	dreamland_boss_flash_toggle(object);
	if (--object->timer == 0)
	{
		object->animation = ANIMATION_RESTART | 10;
		object->timer = 64;
		object->dreamland_boss.change_step++;
	}
}

/* Flashes the boss; after the wait it stops flashing and starts its wobble, unbeatable. */
void dreamland_boss_last_form_start(struct object *object)
{
	dreamland_boss_flash_toggle(object);
	if (--object->timer != 0)
		return;
	dreamland_boss_flash_off(object);
	object->animation = ANIMATION_RESTART | 2;
	object->dreamland_boss.phase = 0;
	object->vitality = 255;
	object->flags = OBJECT_SHOWN | OBJECT_HITTABLE | OBJECT_IN_AIR;
	object->state = DREAMLAND_BOSS_WOBBLE;
	object->dreamland_boss.resume_step = DREAMLAND_BOSS_WOBBLE;
	object->dreamland_boss.routine_step = 0;
	object->dreamland_boss.change_step = 0;
}

/* Runs the step of the boss's wobble before it puts out its chain. */
void dreamland_boss_wobble(struct object *object)
{
	switch (object->dreamland_boss.routine_step)
	{
	case DREAMLAND_BOSS_WOBBLE_START:
		dreamland_boss_wobble_start(object);
		return;
	case DREAMLAND_BOSS_SQUASH_SHORT:
		dreamland_boss_squash_short(object);
		return;
	case DREAMLAND_BOSS_STRETCH_BACK_UP:
		dreamland_boss_stretch_back_up(object);
		return;
	case DREAMLAND_BOSS_SQUEEZE_NARROW:
		dreamland_boss_squeeze_narrow(object);
		return;
	case DREAMLAND_BOSS_WIDEN_BACK:
		dreamland_boss_widen_back(object);
		return;
	case DREAMLAND_BOSS_WOBBLE_WAIT:
		dreamland_boss_wobble_wait(object);
		return;
	case DREAMLAND_BOSS_PUT_OUT_CHAIN:
		dreamland_boss_put_out_chain(object);
		return;
	case DREAMLAND_BOSS_LAST_FORM_FIGHT:
		dreamland_boss_last_form_fight(object);
		return;
	}
}

/* Starts the wobble at its plain size: 4 rounds of 4 squeezes. */
void dreamland_boss_wobble_start(struct object *object)
{
	object->flags = OBJECT_SHOWN | OBJECT_HITTABLE | OBJECT_IN_AIR;
	object->zoom_x = NORMAL_SIZE;
	object->zoom_y = NORMAL_SIZE;
	object->timer = 2;
	object->dreamland_boss.count = 4;
	object->retarget_time = 4;
	object->dreamland_boss.routine_step++;
}

/* Squashes the boss shorter for 2 frames. */
void dreamland_boss_squash_short(struct object *object)
{
	object->flags |= OBJECT_SHOWN | OBJECT_HITTABLE | OBJECT_ZOOMED | OBJECT_IN_AIR;
	object->zoom_y += object->dreamland_boss.count;
	if (--object->timer == 0)
	{
		object->timer = 2;
		object->dreamland_boss.routine_step++;
	}
}

/* Stretches the boss back up for 2 frames. */
void dreamland_boss_stretch_back_up(struct object *object)
{
	object->flags |= OBJECT_SHOWN | OBJECT_HITTABLE | OBJECT_ZOOMED | OBJECT_IN_AIR;
	object->zoom_y -= object->dreamland_boss.count;
	if (--object->timer == 0)
	{
		object->timer = 2;
		object->dreamland_boss.routine_step++;
	}
}

/* Squeezes the boss narrower for 2 frames. */
void dreamland_boss_squeeze_narrow(struct object *object)
{
	object->flags |= OBJECT_SHOWN | OBJECT_HITTABLE | OBJECT_ZOOMED | OBJECT_IN_AIR;
	object->zoom_x += object->dreamland_boss.count;
	if (--object->timer == 0)
	{
		object->timer = 2;
		object->dreamland_boss.routine_step++;
	}
}

/* Widens the boss back for 2 frames; after the squeezes and rounds, waits 128 frames. */
void dreamland_boss_widen_back(struct object *object)
{
	object->flags |= OBJECT_SHOWN | OBJECT_HITTABLE | OBJECT_ZOOMED | OBJECT_IN_AIR;
	object->zoom_x -= object->dreamland_boss.count;
	if (--object->timer != 0)
		return;
	object->timer = 2;
	if (--object->dreamland_boss.count == 0)
	{
		if (--object->retarget_time == 0)
		{
			object->timer = 128;
			object->dreamland_boss.routine_step++;
			return;
		}
		object->dreamland_boss.count = 4;
	}
	object->dreamland_boss.routine_step = DREAMLAND_BOSS_SQUASH_SHORT;
}

/* Counts the wait down. */
void dreamland_boss_wobble_wait(struct object *object)
{
	if (--object->timer == 0)
		object->dreamland_boss.routine_step++;
}

/* Puts out the boss's chain of balls, held by the boss, turns the players' balloons off and waits 128
   frames. */
void dreamland_boss_put_out_chain(struct object *object)
{
	struct object *chain = spawn_child_object(object, dreamland_boss_put_out_chain_child);

	if (chain != NULL)
	{
		chain->target = object;
		object->dreamland_boss.chain = chain;
		game.player_balloons_off = true;
		object->timer = 128;
		object->dreamland_boss.routine_step++;
	}
}

/* Counts down, then starts the last form: it creeps at the players and lashes its chain. */
void dreamland_boss_last_form_fight(struct object *object)
{
	if (--object->timer == 0)
	{
		object->vitality = 255;
		object->dreamland_boss.phase = 4;
		object->state = DREAMLAND_BOSS_CREEP;
		object->dreamland_boss.resume_step = DREAMLAND_BOSS_CREEP;
		object->dreamland_boss.routine_step = 0;
	}
}

/* Runs the step of the last form's creep at the players. */
void dreamland_boss_creep(struct object *object)
{
	switch (object->dreamland_boss.routine_step)
	{
	case DREAMLAND_BOSS_CREEP_START:
		dreamland_boss_creep_start(object);
		break;
	case DREAMLAND_BOSS_CREEP_END:
		dreamland_boss_creep_end(object);
		break;
	}
}

/* Sends the boss slowly at the nearest player for the time dreamland_boss_approach_times gives. */
void dreamland_boss_creep_start(struct object *object)
{
	object->flags = OBJECT_SHOWN | OBJECT_HITTABLE | OBJECT_IN_AIR;
	dreamland_boss_flash_off(object);
	set_speeds_from_direction(object, direction_to(object, enemy_target_nearest_player(object)), WALK_HALF_PIXELS(2));
	object->dreamland_boss.hit_count--;
	object->timer = dreamland_boss_approach_times[object->dreamland_boss.hit_count & 0xF];
	object->dreamland_boss.routine_step++;
}

/* Counts down, then stops the boss with a sound and sends it lashing. */
void dreamland_boss_creep_end(struct object *object)
{
	if (--object->timer != 0)
		return;
	queue_sound(SOUND_BOSS_CRIES);
	object->x_speed = 0;
	object->y_speed = 0;
	object->state = DREAMLAND_BOSS_LASH;
	object->dreamland_boss.resume_step = DREAMLAND_BOSS_LASH;
	object->dreamland_boss.routine_step = 0;
}

/* Runs the step of the last form's lash. */
void dreamland_boss_lash(struct object *object)
{
	switch (object->dreamland_boss.routine_step)
	{
	case DREAMLAND_BOSS_LASH_START:
		dreamland_boss_lash_start(object);
		return;
	case DREAMLAND_BOSS_LASH_END:
		dreamland_boss_lash_end(object);
		return;
	}
}

/* Has the chain's head go out on a lash and turns the boss to the nearest player for 128 frames. */
void dreamland_boss_lash_start(struct object *object)
{
	object->flags = OBJECT_SHOWN | OBJECT_HITTABLE | OBJECT_IN_AIR;
	object->dreamland_boss.chain->dreamland_boss_chain.chain_head->state = DREAMLAND_BOSS_CHAIN_HEAD_CHOOSE_LASH;
	enemy_look_at_target(object, enemy_target_nearest_player(object));
	enemy_face_target(object);
	object->timer = 128;
	object->dreamland_boss.routine_step++;
}

/* Counts down and sends the boss creeping again. */
void dreamland_boss_lash_end(struct object *object)
{
	if (--object->timer == 0)
	{
		object->state = DREAMLAND_BOSS_CREEP;
		object->dreamland_boss.resume_step = DREAMLAND_BOSS_CREEP;
		object->dreamland_boss.routine_step = 0;
	}
}

/* The beaten boss, step by step: it pulls its chain back, bursts, lets out what it held and goes, which
   ends the stage. The camera's held x counts down meanwhile. */
void dreamland_boss_defeat(struct object *object)
{
	switch (object->action_step)
	{
	case DREAMLAND_BOSS_DEFEAT_START:
		dreamland_boss_defeat_start(object);
		break;
	case DREAMLAND_BOSS_DEFEAT_REACH_MIDDLE:
		dreamland_boss_defeat_reach_middle(object);
		break;
	case DREAMLAND_BOSS_DEFEAT_POP_CHAIN:
		dreamland_boss_defeat_pop_chain(object);
		break;
	case DREAMLAND_BOSS_DEFEAT_BURST:
		dreamland_boss_defeat_burst(object);
		break;
	case DREAMLAND_BOSS_DEFEAT_RELEASE:
		dreamland_boss_defeat_release(object);
		break;
	case DREAMLAND_BOSS_DEFEAT_BOUNCE:
		dreamland_boss_defeat_bounce(object);
		break;
	case DREAMLAND_BOSS_DEFEAT_LAND:
		dreamland_boss_defeat_land(object);
		break;
	case DREAMLAND_BOSS_DEFEAT_VANISH:
		dreamland_boss_defeat_vanish(object, object->action_step * 2);
		break;
	}
	game.camera_x_held--;
}

/* Pulls the chain's head back, fades the sound out and walks the boss to the middle of the screen. */
void dreamland_boss_defeat_start(struct object *object)
{
	object->flags = OBJECT_SHOWN | OBJECT_IN_AIR;
	object->dreamland_boss.chain->dreamland_boss_chain.chain_head->state = DREAMLAND_BOSS_CHAIN_HEAD_RETRACT;
	dreamland_boss_flash_off(object);
	queue_sound(SOUND_FADE_OUT);
	object->x_speed = PIXELS(1);
	if (object->x >= 224)
		object->x_speed = -object->x_speed;
	object->action_step++;
}

/* When the boss reaches the middle, stops it with its still animation for 64 frames. */
void dreamland_boss_defeat_reach_middle(struct object *object)
{
	uint16_t middle_offset = object->x - 192;

	if (middle_offset < 64)
	{
		object->animation = ANIMATION_RESTART | 1;
		object->x_speed = 0;
		object->y_speed = 0;
		object->timer = 64;
		object->action_step++;
	}
}

/* Counts down, then bursts the chain from its head, which is told it is beaten, and waits 128 frames. */
void dreamland_boss_defeat_pop_chain(struct object *object)
{
	if (--object->timer == 0)
	{
		object->dreamland_boss.chain->dreamland_boss_chain.chain_head->state = DREAMLAND_BOSS_CHAIN_POP;
		object->timer = 128;
		object->action_step++;
	}
}

/* Counts down, then bursts the boss into its balls with their sounds, for 128 frames. */
void dreamland_boss_defeat_burst(struct object *object)
{
	if (--object->timer != 0)
		return;
	object->x_speed = 0;
	object->y_speed = 0;
	queue_sound(SONG_BOSS_DEFEATED);
	queue_sound(SOUND_DREAMLAND_BOSS_BURSTS);
	object->z = 64;
	object->kind = KIND_DREAMLAND_BOSS_BALLS;
	object->animation = ANIMATION_RESTART | 8;
	take_hit_box(object, dreamland_boss_defeat_burst_box);
	object->flags = OBJECT_SHOWN | OBJECT_HITTABLE | OBJECT_INVULNERABLE;
	object->timer = 128;
	object->action_step++;
}

/* Lets out one of dreamland_boss_released_objects every 32 frames, then makes what is left of the boss
   jump. */
void dreamland_boss_defeat_release(struct object *object)
{
	object->flags = OBJECT_SHOWN;
	uint8_t time_left = object->timer;
	if (time_left >= 64 && !(time_left & 0x1F))
	{
		object->dreamland_boss.count--;
		spawn_child_object(object, dreamland_boss_released_objects[object->dreamland_boss.count & 3]);
	}
	if (--object->timer == 0)
	{
		object->animation = ANIMATION_RESTART | 1;
		object->z_speed = PIXELS(4);
		object->flags = OBJECT_SHOWN | OBJECT_IN_AIR;
		object->shadow_player &= ~SHADOW;
		object->attributes |= OBJECT_FACES_LEFT;
		object->points |= POINTS_DUE;
		object->timer = 64;
		object->action_step++;
	}
}

/* When it lands, bounces it again with a thud. */
void dreamland_boss_defeat_bounce(struct object *object)
{
	if (!apply_gravity(object))
		return;
	queue_sound(SOUND_THUD);
	object->z_speed = PIXELS(4);
	object->flags = OBJECT_SHOWN | OBJECT_IN_AIR;
	object->action_step++;
}

/* When it lands again, a thud and a 128 frames' wait. */
void dreamland_boss_defeat_land(struct object *object)
{
	if (!apply_gravity(object))
		return;
	object->flags = OBJECT_SHOWN | OBJECT_IN_AIR;
	queue_sound(SOUND_THUD);
	object->timer = 128;
	object->action_step++;
}

/* Flickers what is left of the boss away and frees its slot: the boss is marked beaten and the stage
   step goes on. */
void dreamland_boss_defeat_vanish(struct object *object, uint8_t step_offset)
{
	if (object->timer < 64)
		object->flags ^= OBJECT_SHOWN | OBJECT_INVULNERABLE;
	if (--object->timer == 0)
	{
		object->flags = OBJECT_FREE;
		game.boss_beaten = true;
		game.step_phase++;
		game.step_subphase = 1;
		game.step_countdown = step_offset;
		return;
	}
	if (object->timer == 64)
		queue_sound(SONG_AREA_CLEAR);
}
