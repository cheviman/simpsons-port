/**
 *    Name:        objects/krustyland_bear.c
 *    Description: Krustyland's caged gorilla and the bear that rides across the stage
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    01-01-2027
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (Konami, 1991), decompiled into C by tools/decompile.py with the names of
 *    symbols.txt.
 */
#include "game.h"

/* Runs the caged gorilla of Krustyland, which idles, makes a sound once it is on screen and reacts to
   hits. */
void caged_gorilla_update(struct object *object, uint8_t state)
{
	switch (state)
	{
	case CAGED_GORILLA_START:
		caged_gorilla_start(object);
		break;
	case CAGED_GORILLA_IDLE:
		caged_gorilla_idle(object);
		break;
	case CAGED_GORILLA_HIT:
		caged_gorilla_hit(object);
		break;
	case CAGED_GORILLA_HIT_WAIT:
		caged_gorilla_hit_wait(object);
		break;
	case CAGED_GORILLA_RECOVER:
		caged_gorilla_recover(object);
		break;
	case CAGED_GORILLA_RECOVER_END:
		caged_gorilla_recover_end(object);
		break;
	}
	remove_off_screen(object, false);
}

/* Runs the bear that wakes when the camera comes and rides across the stage. */
void krustyland_bear_update(struct object *object, uint8_t state)
{
	switch (state)
	{
	case KRUSTYLAND_BEAR_START:
		krustyland_bear_start(object);
		break;
	case KRUSTYLAND_BEAR_WAIT_CAMERA:
		krustyland_bear_wait_camera(object);
		break;
	case KRUSTYLAND_BEAR_WAKE:
		krustyland_bear_wake(object);
		break;
	case KRUSTYLAND_BEAR_START_OFF:
		krustyland_bear_start_off(object);
		break;
	case KRUSTYLAND_BEAR_RIDE:
		krustyland_bear_ride(object);
		break;
	case KRUSTYLAND_BEAR_IDLE:
		krustyland_bear_idle();
		break;
	}
	remove_off_screen(object, false);
}

/* Sets up the bear. */
void krustyland_bear_start(struct object *object)
{
	start_object_from_setup(object, krustyland_bear_setup);
	object->attributes = OBJECT_OWN_COLOUR | OBJECT_PRIORITY_2 | 0xD;
	object->state++;
}

/* Waits for the camera to reach 1,056. */
void krustyland_bear_wait_camera(struct object *object)
{
	if (game.camera_x >= 1056)
	{
		object->timer = 32;
		object->state++;
	}
}

/* After 32 frames wakes with its sound. */
void krustyland_bear_wake(struct object *object)
{
	if (--object->timer != 0)
		return;
	queue_sound(SOUND_BEAR_ROARS);
	object->animation = ANIMATION_RESTART | 1;
	object->timer = 64;
	object->state++;
}

/* After 64 frames starts off toward the front with its sound (its companion leaps off now). */
void krustyland_bear_start_off(struct object *object)
{
	if (--object->timer != 0)
		return;
	queue_sound(SOUND_BEAR_STARTS_OFF);
	object->y_speed = -PIXELS(1);
	object->timer = 32;
	object->animation = ANIMATION_RESTART;
	object->attributes = OBJECT_OWN_COLOUR | OBJECT_PRIORITY_1 | 0xD;
	object->state++;
}

/* After 32 frames rides across the stage. */
void krustyland_bear_ride(struct object *object)
{
	if (--object->timer == 0)
	{
		object->x_speed = PIXELS(2);
		object->y_speed = 0;
		object->z = 0;
		object->animation = ANIMATION_RESTART | 13;
		object->shadow_player = 1;
		object->flags = OBJECT_SHOWN | OBJECT_HITTABLE | OBJECT_IN_AIR;
		object->state++;
	}
}

/* Does nothing while it rides. */
void krustyland_bear_idle(void)
{
}

/* Sets up the caged gorilla. */
void caged_gorilla_start(struct object *object)
{
	start_object_from_setup(object, caged_gorilla_setup);
	object->attributes = OBJECT_PRIORITY_1;
	object->caged_gorilla.not_called_yet = 0x10;
	object->state++;
}

/* Calls out once on screen and switches between its two idle animations, until hit. */
void caged_gorilla_idle(struct object *object)
{
	if (object->caged_gorilla.not_called_yet != 0)
	{
		if (object->x < 304)
		{
			if (object->y >= 0 && object->y < 288)
			{
				object->caged_gorilla.not_called_yet = 0;
				queue_sound(SOUND_BOSS_IDLE);
			}
		}
	}
	if (object->flags & OBJECT_WAS_HIT)
	{
		object->animation = ANIMATION_RESTART | 5;
		object->caged_gorilla.not_called_yet = 0;
		object->state++;
		return;
	}
	if (object->caged_gorilla.not_called_yet == 0)
	{
		if (!(--object->timer & 0x7F))
		{
			object->caged_gorilla.idle_number++;
			object->animation = caged_gorilla_idle_animations[object->caged_gorilla.idle_number & 1];
		}
	}
}

/* Hit: takes its hit hit box. */
void caged_gorilla_hit(struct object *object)
{
	take_hit_box(object, caged_gorilla_hit_box);
	object->state++;
}

/* Takes its standing hit box back and waits 128 frames. */
void caged_gorilla_hit_wait(struct object *object)
{
	take_hit_box(object, caged_gorilla_body_box);
	object->timer = 128;
	object->state++;
}

/* Calls out again and gets up. */
void caged_gorilla_recover(struct object *object)
{
	if (--object->timer != 0)
		return;
	queue_sound(SOUND_BOSS_IDLE);
	object->animation = ANIMATION_RESTART | 1;
	object->timer = 96;
	object->state++;
}

/* After 96 frames goes back to idling. */
void caged_gorilla_recover_end(struct object *object)
{
	if (--object->timer == 0)
	{
		object->state = CAGED_GORILLA_IDLE;
		object->timer = 1;
		object->caged_gorilla.idle_number = 1;
	}
}
