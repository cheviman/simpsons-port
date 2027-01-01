/**
 *    Name:        enemies/cloud_devil.c
 *    Description: stage 6's devil on a cloud and its lightning bolt
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    01-01-2027
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (Konami, 1991), decompiled into C by tools/decompile.py with the names of
 *    symbols.txt.
 */
#include "game.h"

/* Runs the devil on a cloud (stage 6) by its step: it appears, circles a player, stops to drop lightning
   and flies off when its time is up; checks its hits. */
void cloud_devil_update(struct object *object, uint8_t state)
{
	switch (state)
	{
	case CLOUD_DEVIL_SETUP:
		cloud_devil_setup(object);
		break;
	case CLOUD_DEVIL_COME_IN:
		cloud_devil_come_in(object);
		break;
	case CLOUD_DEVIL_FLY:
		cloud_devil_fly(object);
		break;
	case CLOUD_DEVIL_STOP_TO_SHOOT:
		cloud_devil_stop_to_shoot(object);
		break;
	case CLOUD_DEVIL_DROP_BOLT:
		cloud_devil_drop_bolt(object);
		break;
	case CLOUD_DEVIL_RESUME:
		cloud_devil_resume(object);
		break;
	case OBJECT_BEATEN:
		cloud_devil_die(object);
		break;
	case OBJECT_HURT:
		cloud_devil_hurt(object);
		break;
	}
	object_take_flinching_hit(object);
}

/* Runs the devil's lightning bolt by its step: it strikes below the cloud with a sound and goes when its
   animation ends. */
void lightning_bolt_update(struct object *object, uint8_t state)
{
	switch (state)
	{
	case LIGHTNING_BOLT_SETUP:
		lightning_bolt_setup(object);
		return;
	case LIGHTNING_BOLT_END:
		lightning_bolt_end(object);
		return;
	}
	unreachable();
}

/* Sets the lightning bolt up below the cloud with its sound. */
void lightning_bolt_setup(struct object *object)
{
	start_object_from_setup(object, lightning_bolt_object_setup);
	object->attributes = (object->attributes & ~OBJECT_PRIORITY) | OBJECT_PRIORITY_1;
	object->z -= 48;
	queue_sound(SOUND_LIGHTNING);
	object->state++;
}

/* Frees the bolt's slot when its animation ends. */
void lightning_bolt_end(struct object *object)
{
	if (object->animation_flags & ANIMATION_ENDED)
		object->flags = OBJECT_FREE;
}

/* Sets the devil up, hidden, at its height, with its x, heading and sweep from the cloud_devil tables by
   its parameter and 600 frames to stay. */
void cloud_devil_setup(struct object *object)
{
	start_object_from_setup(object, cloud_devil_object_setup);
	object->flags = OBJECT_HIDDEN;
	uint8_t variant = object->parameter;
	object->cloud_devil.sweep_way = cloud_devil_sweep_ways[variant];
	object->cloud_devil.heading = cloud_devil_headings[variant] << 8;
	object->cloud_devil.sweep_rate = cloud_devil_sweep_rates[variant];
	object->x = cloud_devil_start_x[object->parameter];
	object->z = 64;
	object->timer = 128;
	object->cloud_devil.stay_time = 600;
	enemy_target_nearest_player(object);
	object->state++;
}

/* The devil's way in, by its action_step. */
void cloud_devil_come_in(struct object *object)
{
	switch (object->action_step)
	{
	case CLOUD_DEVIL_APPEAR:
		cloud_devil_appear(object);
		return;
	case CLOUD_DEVIL_START_FLYING:
		cloud_devil_start_flying(object);
		return;
	case CLOUD_DEVIL_WAIT_TO_FLY:
		cloud_devil_wait_to_fly(object);
		return;
	}
}

/* Shows the devil appearing, bobbing, with a sound. */
void cloud_devil_appear(struct object *object)
{
	cloud_devil_bob_in(object);
	object->flags = OBJECT_SHOWN | OBJECT_IN_AIR;
	queue_sound(SOUND_BURST);
	object->animation = ANIMATION_RESTART | 4;
	object->action_step++;
}

/* When it has appeared, sets the devil flying at the nearest player with a wait before its first bolt. */
void cloud_devil_start_flying(struct object *object)
{
	if (!(object->animation_flags & ANIMATION_ENDED))
		return;
	object->animation = ANIMATION_RESTART | 1;
	if (object->parameter != 3)
	{
		if (object->parameter == 2)
			queue_sound(SOUND_CLOUD_DEVIL_FLIES);
		cloud_devil_take_off(object);
		return;
	}
	object->timer = 8;
	object->action_step++;
}

/* Counts a short wait down before the devil flies. */
void cloud_devil_wait_to_fly(struct object *object)
{
	if (--object->timer != 0)
		return;
	cloud_devil_take_off(object);
}

/* Makes the devil hittable and sends it flying at the nearest player, with its first wait before a bolt
   and its speeds. */
void cloud_devil_take_off(struct object *object)
{
	object->flags = OBJECT_SHOWN | OBJECT_HITTABLE | OBJECT_IN_AIR;
	enemy_target_nearest_player(object);
	cloud_devil_choose_shot_wait(object);
	cloud_devil_set_speeds(object);
	object->state++;
	object->action = 0;
	object->action_step = 0;
}

/* Flies the devil around its player, bobbing, until its next bolt is due, then turns it to face him;
   when its stay (stay_time) is over, it rises off the screen and goes. */
void cloud_devil_fly(struct object *object)
{
	if (object->cloud_devil.stay_time == 0)
	{
		cloud_devil_steer(object);
		object->z_speed = PIXELS(1);
		if (object->z < 0 || object->z >= 256)
			object->flags = OBJECT_FREE;
		return;
	}
	object->cloud_devil.stay_time--;
	cloud_devil_bob(object);
	cloud_devil_steer(object);
	if (--object->timer != 0)
		return;
	object->timer = 1;
	object->state++;
	if (object->flags == OBJECT_FREE)
		return;
	if (object->target->x <= object->x)
		object->attributes |= OBJECT_FACES_LEFT;
	else
		object->attributes &= ~OBJECT_FACES_LEFT;
}

/* Stops the devil and plays its lightning animation for 64 frames. */
void cloud_devil_stop_to_shoot(struct object *object)
{
	object->x_speed = 0;
	object->y_speed = 0;
	object->z_speed = 0;
	object->animation = ANIMATION_RESTART | 3;
	object->timer = 64;
	object->state++;
}

/* Counts down, then puts in a lightning bolt under the cloud. */
void cloud_devil_drop_bolt(struct object *object)
{
	if (--object->timer != 0)
		return;
	spawn_child_object(object, cloud_devil_drop_bolt_child);
	object->timer = 32;
	object->state++;
}

/* Counts down, then sends the devil flying again with a new wait before its next bolt. */
void cloud_devil_resume(struct object *object)
{
	if (--object->timer == 0)
	{
		object->state = CLOUD_DEVIL_FLY;
		object->animation = ANIMATION_RESTART | 1;
		cloud_devil_choose_shot_wait(object);
	}
}

/* The devil's hit (OBJECT_HURT), by its action_step. */
void cloud_devil_hurt(struct object *object)
{
	switch (object->action_step)
	{
	case CLOUD_DEVIL_HURT_START:
		cloud_devil_hurt_start(object);
		return;
	case CLOUD_DEVIL_HURT_SHAKE:
		cloud_devil_hurt_shake(object);
		return;
	}
}

/* Stops the hit devil, keeps its height and plays its hurt animation for 30 frames, with the hit sound. */
void cloud_devil_hurt_start(struct object *object)
{
	object->flags = OBJECT_SHOWN | OBJECT_IN_AIR;
	object->x_speed = 0;
	object->y_speed = 0;
	object->z_speed = 0;
	object->cloud_devil.kept_height = object->z;
	object->timer = 30;
	queue_sound(SOUND_HIT);
	object->animation = ANIMATION_RESTART | 5;
	object->action_step++;
}

/* Flashes a hit flyer every other frame until its time is up. True while it does. */
bool flyer_shake_when_hurt(struct object *object)
{
	if (--object->timer != 0)
	{
		if (object->timer & 1)
			object->attributes = (object->attributes & OBJECT_PRIORITY) | OBJECT_OWN_COLOUR | 0xF;
		else
			object->attributes &= ~OBJECT_OWN_COLOUR;
		object->animation_flags = ANIMATION_DRAW_NOW;
		return true;
	}
	object->attributes &= ~OBJECT_OWN_COLOUR;
	return false;
}

/* Shakes and flashes the hit devil, then sends it flying again. */
void cloud_devil_hurt_shake(struct object *object)
{
	cloud_devil_shake_height(object);
	if (flyer_shake_when_hurt(object))
		return;
	object->animation = ANIMATION_RESTART | 1;
	object->state = CLOUD_DEVIL_FLY;
	object->flags = OBJECT_SHOWN | OBJECT_HITTABLE | OBJECT_IN_AIR;
	object->animation_flags = ANIMATION_DRAW_NOW;
	object->timer = 16;
}

/* The beaten devil (OBJECT_BEATEN), by its action_step. */
void cloud_devil_die(struct object *object)
{
	switch (object->action_step)
	{
	case CLOUD_DEVIL_DIE_START:
		cloud_devil_die_start(object);
		return;
	case CLOUD_DEVIL_DIE_FALL:
		cloud_devil_die_fall(object);
		return;
	case CLOUD_DEVIL_DIE_END:
		cloud_devil_die_end(object);
		return;
	}
}

/* Stops the beaten devil with the hit sound and its falling animation. */
void cloud_devil_die_start(struct object *object)
{
	object->flags = OBJECT_SHOWN | OBJECT_IN_AIR;
	object->x_speed = 0;
	object->y_speed = 0;
	object->z_speed = 0;
	queue_sound(SOUND_HIT);
	object->animation = ANIMATION_RESTART | 6;
	object->action_step++;
}

/* Pulls the beaten devil down; when it lands, with a sound, plays its last animation. */
void cloud_devil_die_fall(struct object *object)
{
	if (!apply_gravity(object))
		return;
	object->points |= POINTS_DUE;
	queue_sound(SOUND_SHAKE);
	object->animation = ANIMATION_RESTART | 8;
	object->action_step++;
}

/* Frees the devil's slot when its last animation ends. */
void cloud_devil_die_end(struct object *object)
{
	if (object->animation_flags & ANIMATION_ENDED)
		object->flags = OBJECT_FREE;
}

/* Sets the hit devil's height speed toward its kept height plus a shake from cloud_devil_hurt_shakes. */
void cloud_devil_shake_height(struct object *object)
{
	object->z_speed = PIXELS(cloud_devil_hurt_shakes[object->timer & 3] + object->cloud_devil.kept_height - object->z);
}

/* Flies toward its player's depth at 1 pixel a frame unless it is within 4 pixels of it. */
void flyer_follow_target_depth(struct object *object)
{
	int16_t dy = object->y - object->target->y;
	int8_t steer_dy_high = dy >> 8;
	uint16_t depth_distance = dy < 0 ? -dy : dy;

	if (depth_distance >= 4)
	{
		object->y_speed = PIXELS(1);
		if (steer_dy_high >= 0)
			object->y_speed = -object->y_speed;
	}
}

/* Brings a flyer back to the depths it may fly at when it leaves them. */
void flyer_keep_depth_on_screen(struct object *object)
{
	uint16_t goal_y = object->y;

	if (goal_y < 144)
	{
		object->y_speed = PIXELS(144 - object->y);
		return;
	}
	if (goal_y >= 256)
		object->y_speed = PIXELS(255 - object->y);
}

/* Turns the heading at the sweep's rate, down or up, and the other way from the last heading on that side. */
static void cloud_devil_sweep(struct object *object, uint8_t last_down, uint8_t last_up)
{
	if (object->cloud_devil.sweep_way != 0)
	{
		uint16_t heading_down = -object->cloud_devil.sweep_rate + object->cloud_devil.heading;
		uint8_t heading_whole = (heading_down >> 8) & 0xF;

		object->cloud_devil.heading = heading_down & 0xFFF;
		if (heading_whole == last_down)
			object->cloud_devil.sweep_way = ~object->cloud_devil.sweep_way;
	}
	else
	{
		uint16_t heading_up = object->cloud_devil.sweep_rate + object->cloud_devil.heading;
		uint8_t heading_whole = (heading_up >> 8) & 0xF;

		object->cloud_devil.heading = heading_up & 0xFFF;
		if (heading_whole == last_up)
			object->cloud_devil.sweep_way = ~object->cloud_devil.sweep_way;
	}
}

/* Steers the devil around its player: sweeps its heading back and forth on its side of him, follows his
   depth and keeps it on the screen. */
void cloud_devil_steer(struct object *object)
{
	struct object *target_player = object->target;

	if (!(game.frame_count & 0x7F00))
		target_player = enemy_target_nearest_player(object);
	if (object->x < target_player->x)
		cloud_devil_sweep(object, 0xC, 4);
	else
		cloud_devil_sweep(object, 4, 0xC);
	cloud_devil_set_speeds(object);
	flyer_follow_target_depth(object);
	uint16_t goal_x = object->x;
	if (goal_x < 96)
		object->x_speed = PIXELS(96 - object->x);
	else if (goal_x >= 352)
		object->x_speed = PIXELS(95 - object->x);
	flyer_keep_depth_on_screen(object);
}

/* Bobs the appearing devil's height by cloud_devil_bob_up. */
void cloud_devil_bob_in(struct object *object)
{
	object->z_speed = PIXELS(cloud_devil_bob_up[object->cloud_devil.bob_phase] + 64 - object->z);
	object->cloud_devil.bob_phase = (object->cloud_devil.bob_phase + 1) & 0x1F;
}

/* Bobs the flying devil's height up and down by cloud_devil_bob_down and cloud_devil_bob_up. */
void cloud_devil_bob(struct object *object)
{
	uint8_t phase = object->cloud_devil.bob_phase;
	int8_t height;

	if (phase & 0xE0)
		height = cloud_devil_bob_up[phase & 0x1F];
	else
		height = cloud_devil_bob_down[phase & 0x1F];
	object->z_speed = PIXELS(height + 64 - object->z);
	object->cloud_devil.bob_phase++;
}

/* Sets the devil's x and y speeds by its heading, slow while it circles its player, fast otherwise. */
void cloud_devil_set_speeds(struct object *object)
{
	const struct velocity *speeds;

	if (object->state != CLOUD_DEVIL_FLY)
		speeds = cloud_devil_fast_velocities;
	else
		speeds = cloud_devil_slow_velocities;
	speeds += object->cloud_devil.heading >> 8;
	object->x_speed = speeds->x_speed;
	object->y_speed = speeds->y_speed;
}

/* Picks the frames before the devil's next bolt at random from cloud_devil_shot_waits. */
void cloud_devil_choose_shot_wait(struct object *object)
{
	object->timer = cloud_devil_shot_waits[enemy_random() & 3];
}
