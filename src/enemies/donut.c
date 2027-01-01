/**
 *    Name:        enemies/donut.c
 *    Description: stage 6's walking donut, its roll, its throw and the small donut it throws
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    01-01-2027
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (Konami, 1991), decompiled into C by tools/decompile.py with the names of
 *    symbols.txt.
 */
#include "game.h"

/* Runs a walking donut (stage 6) by its step: its setup, its way in, the shared enemy steps; checks its
   hits and removes it off screen. */
void donut_update(struct object *object, uint8_t state)
{
	switch (state)
	{
	case DONUT_SETUP:
		donut_setup(object);
		break;
	case DONUT_COME_IN:
		donut_come_in(object);
		break;
	case ENEMY_THINK:
		enemy_think(object);
		break;
	case ENEMY_ACT:
		enemy_attack(object);
		break;
	case ENEMY_HURT:
		enemy_hurt(object);
		break;
	case ENEMY_CLIMB:
		enemy_climb(object);
		break;
	}
	enemy_check_hit(object);
	enemy_remove_off_screen(object);
}

/* The walking donut rolls fast at the player for 32 frames, by the step of this action. */
void donut_roll_action(struct object *object, uint8_t step)
{
	switch (step)
	{
	case DONUT_ROLL_START:
		donut_roll_start(object);
		return;
	case DONUT_ROLL_GO:
		donut_roll_go(object);
		return;
	case DONUT_ROLL_END:
		donut_roll_end(object);
		return;
	}
	unreachable();
}

/* The walking donut throws a small donut on the animation's marked frame, by the step of this action. */
void donut_throw_action(struct object *object, uint8_t step)
{
	switch (step)
	{
	case DONUT_THROW_START:
		donut_throw_start(object);
		return;
	case DONUT_THROW_RELEASE:
		donut_throw_release(object);
		return;
	case DONUT_THROW_END:
		enemy_end_action_with_animation(object);
		return;
	}
	unreachable();
}

/* Runs what the donut throws by its step: it flies straight, fast; removed off screen. */
void donut_shot_update(struct object *object, uint8_t state)
{
	switch (state)
	{
	case DONUT_SHOT_SETUP:
		donut_shot_setup(object);
		break;
	case DONUT_SHOT_FLY:
		donut_shot_fly();
		break;
	}
	remove_off_screen(object, false);
}

/* Sets the donut up with its behaviour donut_behaviour, turned to its player: with 128 added to its
   parameter it stays hidden for its way in, otherwise it fights at once. */
void donut_setup(struct object *object)
{
	start_object_from_setup(object, donut_object_setup);
	enemy_look_at_target(object, enemy_target_nearest_player(object));
	object->donut.vanishes = 1;
	object->behaviour = donut_behaviour;
	object->retarget_time = 16;
	if (!(object->parameter & 0x80))
	{
		object->parameter = 0;
		object->state = ENEMY_THINK;
		return;
	}
	object->flags = OBJECT_HIDDEN;
	object->state++;
}

/* The donut's way in, by its action_step (walking_donut_entrances gives where it starts). */
void donut_come_in(struct object *object)
{
	switch (object->action_step)
	{
	case DONUT_CHOOSE_ENTRANCE:
		donut_choose_entrance(object);
		return;
	case DONUT_FALL_IN_START:
		donut_fall_in_start(object);
		return;
	case DONUT_FLY_ACROSS:
		donut_fly_across(object);
		return;
	case DONUT_FLY_UP_AND_GROW:
		donut_fly_up_and_grow(object);
		return;
	case DONUT_DROP_DOWN:
		donut_drop_down(object);
		return;
	case DONUT_DROP_SLOW:
		donut_drop_slow(object);
		return;
	case DONUT_LAND:
		donut_land(object);
		return;
	case DONUT_WALK_IN:
		donut_walk_in(object);
		return;
	case DONUT_WALK_IN_END:
		donut_walk_in_end(object);
		return;
	}
}

/* Takes the donut's wait and the step its way in starts at from walking_donut_entrances. */
void donut_choose_entrance(struct object *object)
{
	object->timer = walking_donut_entrances[object->parameter & 0x7F].wait;
	object->action_step = walking_donut_entrances[object->parameter & 0x7F].step;
	object->parameter = 0;
}

/* Places the donut at x 224 for its way in, drawn at two thirds of its size. */
void donut_fall_in_start(struct object *object)
{
	object->x = 224;
	object->animation = ANIMATION_RESTART | 18;
	object->zoom_x = (NORMAL_SIZE * 3) / 2;
	object->zoom_y = (NORMAL_SIZE * 3) / 2;
	object->action_step++;
}

/* Counts its wait down, then sends the donut flying across with a sound. */
void donut_fly_across(struct object *object)
{
	if (--object->timer != 0)
		return;
	object->attributes = OBJECT_PRIORITY_1;
	object->flags = OBJECT_SHOWN | OBJECT_ZOOMED;
	object->x_speed = PIXELS(4);
	object->timer = 48;
	queue_sound(SOUND_DONUT_THROWN);
	object->action_step++;
}

/* Grows the donut as it rises, then puts it high up at the right edge of the screen. */
void donut_fly_up_and_grow(struct object *object)
{
	object->z_speed += PIXELS(1) / 8;
	uint8_t zoom = object->zoom_x - 1;
	if (zoom >= NORMAL_SIZE / 4)
	{
		object->zoom_x = zoom;
		object->zoom_y = zoom;
	}
	object->flags = OBJECT_SHOWN | OBJECT_ZOOMED;
	if (--object->timer == 0)
	{
		object->x = 384;
		object->y = 160;
		object->z = 192;
		object->x_speed = 0;
		object->z_speed = 0;
		object->timer = 1;
		object->action_step++;
	}
}

/* Sends the donut toward the middle of the screen for 64 frames. */
static void donut_roll_in(struct object *object)
{
	object->x_speed = PIXELS(3) / 2;
	if (object->x >= 224)
		object->x_speed = -object->x_speed;
	object->timer = 64;
	object->action_step++;
	face_movement(object);
}

/* Drops the donut down fast toward the middle of the screen. */
void donut_drop_down(struct object *object)
{
	if (--object->timer != 0)
		return;
	object->flags = OBJECT_SHOWN | OBJECT_IN_AIR;
	object->floor_z = 0;
	object->animation = ANIMATION_RESTART | 4;
	object->z_speed = -PIXELS(6);
	donut_roll_in(object);
}

/* Slows the donut's drop, then plays its landing animation. */
void donut_drop_slow(struct object *object)
{
	if (--object->timer != 0)
	{
		object->z_speed += PIXELS(1) / 8;
		return;
	}
	object->animation = ANIMATION_RESTART | 17;
	object->action_step++;
}

/* Pulls the donut down until it lands, then lets it fight. */
void donut_land(struct object *object)
{
	if (apply_gravity(object))
	{
		object->flags = OBJECT_SHOWN | OBJECT_HITTABLE;
		object->state = ENEMY_THINK;
	}
}

/* Counts its wait down, then walks the donut in from the right for 64 frames. */
void donut_walk_in(struct object *object)
{
	if (--object->timer != 0)
	{
		face_movement(object);
		return;
	}
	object->x = 384;
	object->flags = OBJECT_SHOWN | OBJECT_HITTABLE;
	object->animation = ANIMATION_RESTART | 1;
	donut_roll_in(object);
}

/* Counts the walk down and lets the donut fight. */
void donut_walk_in_end(struct object *object)
{
	if (--object->timer == 0)
		object->state = ENEMY_THINK;
}

/* Starts the donut's roll, turned to its player. */
void donut_roll_start(struct object *object)
{
	object->animation = ANIMATION_RESTART | 19;
	object->action_step++;
	face_target(object);
}

/* When the wind-up ends, rolls the donut fast with its attacking hit box for 32 frames. */
void donut_roll_go(struct object *object)
{
	if (enemy_wait_to_charge(object, ANIMATION_RESTART | 20, PIXELS(3)))
		return;
	object->timer = 32;
	object->action_step++;
	take_hit_box(object, donut_roll_go_box);
}

/* Counts the roll down, then stops the donut with its plain hit box and ends the action. */
void donut_roll_end(struct object *object)
{
	if (--object->timer != 0)
		return;
	object->x_speed = 0;
	take_hit_box(object, donut_body_box);
	object->state = ENEMY_THINK;
	object->timer = 0;
}

/* Starts the donut's throw, turned to its player. */
void donut_throw_start(struct object *object)
{
	object->animation = ANIMATION_RESTART | 16;
	object->action_step++;
	face_target(object);
}

/* On the marked frame, puts in the small donut; otherwise goes on to the end of the throw. */
void donut_throw_release(struct object *object)
{
	if (!(object->animation_flags & ANIMATION_MARK))
	{
		enemy_end_action_with_animation(object);
		return;
	}
	object->action_step++;
	spawn_child_object(object, donut_throw_release_child);
}

/* Sets the thrown small donut up flying fast the way it faces, with a sound. */
void donut_shot_setup(struct object *object)
{
	start_object_from_setup(object, donut_shot_object_setup);
	object->flags = OBJECT_SHOWN | OBJECT_HITTABLE | OBJECT_IN_AIR;
	object->x_speed = PIXELS(4);
	if (object->attributes & OBJECT_FACES_LEFT)
		object->x_speed = -object->x_speed;
	queue_sound(SOUND_DONUT_THROWN);
	object->state++;
	donut_shot_fly();
}

/* The thrown donut's flight: nothing to do, it moves by its speed. */
void donut_shot_fly(void)
{
}
