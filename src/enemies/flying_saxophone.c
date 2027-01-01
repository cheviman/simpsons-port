/**
 *    Name:        enemies/flying_saxophone.c
 *    Description: stage 6's flying saxophone, which throws things, and its shots
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    01-01-2027
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (Konami, 1991), decompiled into C by tools/decompile.py with the names of
 *    symbols.txt.
 */
#include "game.h"

/* Runs the flying saxophone of stage 6, which throws things, by its step, and checks its hits. */
void flying_saxophone_update(struct object *object, uint8_t state)
{
	switch (state)
	{
	case FLYING_SAXOPHONE_SETUP:
		flying_saxophone_setup(object);
		break;
	case FLYING_SAXOPHONE_COME_IN:
		flying_saxophone_come_in(object);
		break;
	case FLYING_SAXOPHONE_FLY:
		flying_saxophone_fly(object);
		break;
	case FLYING_SAXOPHONE_VOLLEY:
		flying_saxophone_volley(object);
		break;
	case FLYING_SAXOPHONE_SINGLE_THROW:
		flying_saxophone_single_throw(object);
		break;
	case OBJECT_BEATEN:
		flying_saxophone_die(object);
		break;
	case OBJECT_HURT:
		flying_saxophone_hurt(object);
		break;
	}
	object_take_flinching_hit(object);
}

/* Runs what the flying saxophone throws: thrown up, it falls and bursts where it lands. */
void flying_saxophone_shot_update(struct object *object, uint8_t state)
{
	switch (state)
	{
	case FLYING_SAXOPHONE_SHOT_SETUP:
		flying_saxophone_shot_setup(object);
		return;
	case FLYING_SAXOPHONE_SHOT_FALL:
		flying_saxophone_shot_fall(object);
		return;
	case FLYING_SAXOPHONE_SHOT_BURST:
		flying_saxophone_shot_burst(object);
		return;
	case FLYING_SAXOPHONE_SHOT_REMOVE:
		flying_saxophone_shot_remove(object);
		return;
	}
	unreachable();
}

/* Turns the flyer toward its player by which side of him it is. */
void flying_saxophone_face_player(struct object *object)
{
	if (object->flags == OBJECT_FREE)
		return;
	if (object->target->x <= object->x)
		object->attributes |= OBJECT_FACES_LEFT;
	else
		object->attributes &= ~OBJECT_FACES_LEFT;
}

/* Sets the flyer up leaping in small from the back with a sound, with its heading, sweep and descent
   from the flying_saxophone tables and about 20 seconds to stay. */
void flying_saxophone_setup(struct object *object)
{
	start_object_from_setup(object, flying_saxophone_object_setup);
	object->flying_saxophone.throw_count = game_rules.enemy_balance ? 1 : 2;
	object->zoom_x = NORMAL_SIZE * 2;
	object->zoom_y = NORMAL_SIZE * 2;
	object->flags = OBJECT_SHOWN | OBJECT_ZOOMED | OBJECT_IN_AIR;
	object->floor_z = 0;
	uint8_t variant = object->parameter;
	object->flying_saxophone.sweep_way = flying_saxophone_sweep_ways[variant];
	object->flying_saxophone.heading = flying_saxophone_headings[variant] << 8;
	object->flying_saxophone.sweep_rate = flying_saxophone_sweep_rates[variant];
	object->flying_saxophone.descent_slowdown = flying_saxophone_descent_slowdowns[variant];
	object->flying_saxophone.descent_y_speed = flying_saxophone_descent_y_speeds[object->parameter];
	object->attributes = OBJECT_PRIORITY_2;
	object->x = 224;
	queue_sound(SOUND_FALL);
	object->x_speed = PIXELS(3);
	object->y_speed = -PIXELS(1) / 2;
	object->z_speed = PIXELS(2);
	object->flying_saxophone.stay_time = 1200;
	enemy_target_nearest_player(object);
	object->state++;
}

/* The flyer's way in, by its action_step. */
void flying_saxophone_come_in(struct object *object)
{
	switch (object->action_step)
	{
	case FLYING_SAXOPHONE_LEAP_IN:
		flying_saxophone_leap_in(object);
		return;
	case FLYING_SAXOPHONE_DESCEND:
		flying_saxophone_descend(object);
		return;
	case FLYING_SAXOPHONE_HOVER:
		flying_saxophone_hover(object);
		return;
	case FLYING_SAXOPHONE_RISE:
		flying_saxophone_rise(object);
		return;
	case FLYING_SAXOPHONE_TAKE_OFF:
		flying_saxophone_take_off(object);
		return;
	}
}

/* Grows the leaping flyer and slows it; once it falls, gives it its y speed
   (flying_saxophone_descent_y_speeds). */
void flying_saxophone_leap_in(struct object *object)
{
	object->flags = OBJECT_SHOWN | OBJECT_ZOOMED | OBJECT_IN_AIR;
	object->zoom_x--;
	object->zoom_y = object->zoom_x;
	object->x_speed -= PIXELS(1) / 16;
	object->z_speed -= PIXELS(1) / 16;
	if (object->z_speed < 0)
	{
		object->y_speed = object->flying_saxophone.descent_y_speed;
		object->attributes = OBJECT_PRIORITY_1;
		object->action_step++;
	}
}

/* Grows the flyer to its plain size and slows it as it comes down to its flying height, then stops it
   for 32 frames. */
void flying_saxophone_descend(struct object *object)
{
	show_coming_down(object, object->zoom_x - 2);
	if (object->z < 0 || object->z > 64)
	{
		object->x_speed -= object->flying_saxophone.descent_slowdown;
		object->z_speed -= PIXELS(1) / 8;
		return;
	}
	object->x_speed = 0;
	object->y_speed = 0;
	object->z_speed = 0;
	object->timer = 32;
	object->action_step++;
}

/* Bobs the flyer for its wait, then lifts it a little. */
void flying_saxophone_hover(struct object *object)
{
	flying_saxophone_bob_in(object);
	if (--object->timer == 0)
	{
		object->flags = OBJECT_SHOWN | OBJECT_IN_AIR;
		object->timer = 18;
		object->z_speed = PIXELS(1);
		object->action_step++;
	}
}

/* Moves the flyer by its heading while it rises to its flying height. */
void flying_saxophone_rise(struct object *object)
{
	flying_saxophone_set_speeds(object);
	if (--object->timer == 0)
	{
		object->z_speed = 0;
		object->action_step++;
		return;
	}
	if (object->z < 0 || object->z >= 64)
		object->z_speed = 0;
}

/* Makes the flyer hittable and sends it flying at the nearest player with a wait before its first throw. */
void flying_saxophone_take_off(struct object *object)
{
	object->flags = OBJECT_SHOWN | OBJECT_HITTABLE | OBJECT_IN_AIR;
	enemy_target_nearest_player(object);
	flying_saxophone_choose_throw_wait(object);
	object->state++;
	object->action = 0;
	object->action_step = 0;
}

/* Flies the flyer around its player, bobbing, until its next throw (a volley three times in four, else
   single shots); when its stay is over it rises off the screen and goes. */
void flying_saxophone_fly(struct object *object)
{
	if (object->flying_saxophone.stay_time == 0)
	{
		flying_saxophone_steer(object);
		object->z_speed = PIXELS(1);
		if (object->z < 0 || object->z >= 256)
			object->flags = OBJECT_FREE;
		return;
	}
	object->flying_saxophone.stay_time--;
	flying_saxophone_bob(object);
	flying_saxophone_steer(object);
	if (--object->timer != 0)
		return;
	object->flying_saxophone.shots_left = 4;
	object->timer = 1;
	if (--object->flying_saxophone.throw_count & 3)
		object->state = FLYING_SAXOPHONE_VOLLEY;
	else
		object->state = FLYING_SAXOPHONE_SINGLE_THROW;
	flying_saxophone_face_player(object);
}

/* Flies on until it is time for the next shot. True until then. */
static bool flying_saxophone_wait_to_throw(struct object *object)
{
	flying_saxophone_bob(object);
	flying_saxophone_steer(object);
	if (--object->timer != 0)
	{
		flying_saxophone_face_player(object);
		return true;
	}
	return false;
}

/* Counts a shot; after the last one flies again with a new wait. True then. */
static bool flying_saxophone_count_shot(struct object *object)
{
	if (--object->flying_saxophone.shots_left == 0)
	{
		object->state = FLYING_SAXOPHONE_FLY;
		object->animation = ANIMATION_RESTART;
		flying_saxophone_choose_throw_wait(object);
		return true;
	}
	return false;
}

/* Throws three shots in a row, 7 frames apart, with a sound at the first, still flying. */
void flying_saxophone_volley(struct object *object)
{
	if (flying_saxophone_wait_to_throw(object))
		return;
	if (object->flying_saxophone.shots_left == 4)
		queue_sound(SOUND_SAXOPHONE_VOLLEY);
	if (flying_saxophone_count_shot(object))
		return;
	object->animation = ANIMATION_RESTART | 21;
	spawn_child_object(object, flying_saxophone_volley_shots[object->flying_saxophone.shots_left & 3]);
	flying_saxophone_next_throw_wait(object);
}

/* Waits 7 frames before the next shot and turns the flyer to its player. */
void flying_saxophone_next_throw_wait(struct object *object)
{
	object->timer = 7;
	flying_saxophone_face_player(object);
}

/* Throws its single shots one after the other, still flying, then sends it flying again with a new wait. */
void flying_saxophone_single_throw(struct object *object)
{
	if (flying_saxophone_wait_to_throw(object))
		return;
	if (flying_saxophone_count_shot(object))
		return;
	object->animation = ANIMATION_RESTART | 16;
	spawn_child_object(object, flying_saxophone_single_shots[object->flying_saxophone.shots_left & 1]);
	flying_saxophone_next_throw_wait(object);
}

/* The flyer's hit (OBJECT_HURT), by its action_step. */
void flying_saxophone_hurt(struct object *object)
{
	switch (object->action_step)
	{
	case FLYING_SAXOPHONE_HURT_START:
		flying_saxophone_hurt_start(object);
		return;
	case FLYING_SAXOPHONE_HURT_SHAKE:
		flying_saxophone_hurt_shake(object);
		return;
	}
}

/* Stops the hit flyer, keeps its height and plays its hurt animation for 30 frames with its sound. */
void flying_saxophone_hurt_start(struct object *object)
{
	object->flags = OBJECT_SHOWN | OBJECT_IN_AIR;
	object->x_speed = 0;
	object->y_speed = 0;
	object->z_speed = 0;
	object->flying_saxophone.kept_height = object->z;
	object->timer = 30;
	queue_sound(SOUND_SAXOPHONE_HURT);
	object->animation = ANIMATION_RESTART | 9;
	object->action_step++;
}

/* Shakes and flashes the hit flyer, then sends it flying again. */
void flying_saxophone_hurt_shake(struct object *object)
{
	flying_saxophone_shake_height(object);
	if (flyer_shake_when_hurt(object))
		return;
	object->animation = ANIMATION_RESTART;
	object->state = FLYING_SAXOPHONE_FLY;
	object->flags = OBJECT_SHOWN | OBJECT_HITTABLE | OBJECT_IN_AIR;
	object->animation_flags = ANIMATION_DRAW_NOW;
	object->timer = 16;
}

/* The beaten flyer (OBJECT_BEATEN), by its action_step. */
void flying_saxophone_die(struct object *object)
{
	switch (object->action_step)
	{
	case FLYING_SAXOPHONE_DIE_START:
		flying_saxophone_die_start(object);
		return;
	case FLYING_SAXOPHONE_DIE_FALL:
		flying_saxophone_die_fall(object);
		return;
	case FLYING_SAXOPHONE_DIE_END:
		flying_saxophone_die_end(object);
		return;
	}
}

/* Stops the beaten flyer with its sound and its falling animation. */
void flying_saxophone_die_start(struct object *object)
{
	queue_sound(SOUND_SAXOPHONE_HURT);
	object->x_speed = 0;
	object->y_speed = 0;
	object->flags = OBJECT_SHOWN | OBJECT_IN_AIR;
	object->animation = ANIMATION_RESTART | 8;
	object->action_step++;
}

/* Pulls the beaten flyer down; when it lands, plays a sound. */
void flying_saxophone_die_fall(struct object *object)
{
	if (apply_gravity(object))
	{
		queue_sound(SOUND_SAXOPHONE_FALLS);
		object->action_step++;
	}
	flying_saxophone_die_end(object);
}

/* Frees the flyer's slot when its animation ends. */
void flying_saxophone_die_end(struct object *object)
{
	if (object->animation_flags & ANIMATION_ENDED)
	{
		object->points |= POINTS_DUE;
		object->flags = OBJECT_FREE;
	}
}

/* Sets the hit flyer's height speed toward its kept height plus a shake from
   flying_saxophone_hurt_shakes. */
void flying_saxophone_shake_height(struct object *object)
{
	object->z_speed = PIXELS(flying_saxophone_hurt_shakes[object->timer & 3] + object->flying_saxophone.kept_height - object->z);
}

/* Turns the heading at the sweep's rate, down or up, and the other way from the last heading on that side. */
static void flying_saxophone_sweep(struct object *object, uint8_t last_down, uint8_t last_up)
{
	if (object->flying_saxophone.sweep_way != 0)
	{
		uint16_t heading_down = -object->flying_saxophone.sweep_rate + object->flying_saxophone.heading;
		uint8_t heading_whole = (heading_down >> 8) & 0xF;

		object->flying_saxophone.heading = heading_down & 0xFFF;
		if (heading_whole == last_down)
			object->flying_saxophone.sweep_way = ~object->flying_saxophone.sweep_way;
	}
	else
	{
		uint16_t heading_up = object->flying_saxophone.sweep_rate + object->flying_saxophone.heading;
		uint8_t heading_whole = (heading_up >> 8) & 0xF;

		object->flying_saxophone.heading = heading_up & 0xFFF;
		if (heading_whole == last_up)
			object->flying_saxophone.sweep_way = ~object->flying_saxophone.sweep_way;
	}
}

/* Steers the flyer around its player: sweeps its heading back and forth on its side of him, follows his
   depth and keeps it on the screen. */
void flying_saxophone_steer(struct object *object)
{
	struct object *target_player = object->target;

	if (!(game.frame_count & 0x7F00))
		target_player = enemy_target_nearest_player(object);
	if (object->x < target_player->x)
		flying_saxophone_sweep(object, 0xC, 4);
	else
		flying_saxophone_sweep(object, 4, 0xC);
	flying_saxophone_set_speeds(object);
	flyer_follow_target_depth(object);
	uint16_t goal_x = object->x;
	if (goal_x < 64)
		object->x_speed = PIXELS(64 - object->x);
	else if (goal_x >= 384)
		object->x_speed = PIXELS(127 - object->x);
	flyer_keep_depth_on_screen(object);
}

/* Bobs the arriving flyer's height by flying_saxophone_bob_up. */
void flying_saxophone_bob_in(struct object *object)
{
	object->z_speed = PIXELS(flying_saxophone_bob_up[object->flying_saxophone.bob_phase] + 64 - object->z);
	object->flying_saxophone.bob_phase = (object->flying_saxophone.bob_phase + 1) & 0x1F;
}

/* Bobs the flying flyer's height up and down by flying_saxophone_bob_down and flying_saxophone_bob_up. */
void flying_saxophone_bob(struct object *object)
{
	uint8_t phase = object->flying_saxophone.bob_phase;
	int8_t height;

	if (phase & 0xE0)
		height = flying_saxophone_bob_up[phase & 0x1F];
	else
		height = flying_saxophone_bob_down[phase & 0x1F];
	object->z_speed = PIXELS(height + 64 - object->z);
	object->flying_saxophone.bob_phase++;
}

/* Sets the flyer's x and y speeds by its heading from flying_saxophone_velocities. */
void flying_saxophone_set_speeds(struct object *object)
{
	const struct velocity *speeds = &flying_saxophone_velocities[object->flying_saxophone.heading >> 8];

	object->x_speed = speeds->x_speed;
	object->y_speed = speeds->y_speed;
}

/* Picks the frames before the flyer's next throw at random from flying_saxophone_shot_waits. */
void flying_saxophone_choose_throw_wait(struct object *object)
{
	object->timer = flying_saxophone_shot_waits[enemy_random() & 3];
}

/* Sets the shot up with its animation by its parameter, thrown up with one of four x speeds at random. */
void flying_saxophone_shot_setup(struct object *object)
{
	start_object_from_setup(object, flying_saxophone_shot_object_setup);
	object->flags = OBJECT_SHOWN;
	object->animation = flying_saxophone_shot_animations[object->parameter];
	object->z_speed = PIXELS(4);
	object->x_speed = flying_saxophone_shot_speeds[random_byte() & 3];
	if (object->attributes & OBJECT_FACES_LEFT)
		object->x_speed = -object->x_speed;
	object->attributes = (object->attributes & ~(OBJECT_FACES_LEFT | OBJECT_PRIORITY)) | OBJECT_FACES_LEFT | OBJECT_PRIORITY_1;
	object->floor_z = 0;
	object->state++;
}

/* Pulls the shot down; where it lands it bursts (hit sparks), able to hurt for 2 frames. */
void flying_saxophone_shot_fall(struct object *object)
{
	if (apply_gravity(object))
	{
		object->x_speed = 0;
		object->z_speed = PIXELS(1);
		object->flags = OBJECT_SHOWN | OBJECT_HITTABLE;
		object->kind = KIND_HIT_SPARKS;
		object->animation = ANIMATION_RESTART;
		object->timer = 2;
		object->state++;
	}
}

/* Counts the 2 frames down and makes the burst harmless. */
void flying_saxophone_shot_burst(struct object *object)
{
	if (--object->timer != 0)
		return;
	object->flags = OBJECT_SHOWN;
	object->state++;
	flying_saxophone_shot_remove(object);
}

/* Frees the shot's slot when its burst ends. */
void flying_saxophone_shot_remove(struct object *object)
{
	if (!(object->animation_flags & ANIMATION_ENDED))
		return;
	object->flags = OBJECT_FREE;
}
