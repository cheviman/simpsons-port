/**
 *    Name:        objects/woman_in_apron.c
 *    Description: stage 1's woman in an apron and her device
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    01-01-2027
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (Konami, 1991), decompiled into C by tools/decompile.py with the names of
 *    symbols.txt.
 */
#include "game.h"

/* Runs the woman in an apron, who wanders near her device and runs to it when it is hit; she turns back
   when she strays too far from home. */
void woman_in_apron_update(struct object *object, uint8_t state)
{
	switch (state)
	{
	case WOMAN_IN_APRON_START:
		woman_in_apron_start(object);
		break;
	case WOMAN_IN_APRON_STOP:
		woman_in_apron_stop(object);
		break;
	case WOMAN_IN_APRON_WANDER:
		woman_in_apron_wander(object);
		break;
	case WOMAN_IN_APRON_RUN_TO_DEVICE:
		woman_in_apron_run_to_device(object);
		break;
	case WOMAN_IN_APRON_REACH_DEVICE:
		woman_in_apron_reach_device(object);
		break;
	case WOMAN_IN_APRON_IN_FRONT_OF_DEVICE:
		woman_in_apron_in_front_of_device(object);
		break;
	case WOMAN_IN_APRON_COME_BACK:
		woman_in_apron_come_back(object);
		break;
	case WOMAN_IN_APRON_BACK:
		woman_in_apron_back(object);
		break;
	}
	if (!X_BETWEEN(object->x, PAST_LEFT(64), PAST_RIGHT(64)))
	{
		object->flags = OBJECT_FREE;
		return;
	}
	int16_t home_distance = object->x + game.camera_x - object->woman_in_apron.home_x;
	uint16_t apart = home_distance < 0 ? -home_distance : home_distance;
	if (apart < 52)
	{
		object->blocked = 0;
		return;
	}
	if (object->blocked != 0)
		return;
	object->blocked++;
	object->x_speed = -object->x_speed;
	face_movement(object);
}

/* Runs the device of the woman in an apron, which strikes when she works it. */
void woman_in_apron_device_update(struct object *object, uint8_t state)
{
	switch (state)
	{
	case WOMAN_IN_APRON_DEVICE_START:
		woman_in_apron_device_start(object);
		break;
	case WOMAN_IN_APRON_DEVICE_WAIT_HIT:
		woman_in_apron_device_wait_hit(object);
		break;
	case WOMAN_IN_APRON_DEVICE_IDLE:
		woman_in_apron_device_idle();
		break;
	case WOMAN_IN_APRON_DEVICE_STRIKE:
		woman_in_apron_device_strike(object);
		break;
	case WOMAN_IN_APRON_DEVICE_STRIKE_END:
		woman_in_apron_device_strike_end(object);
		break;
	case WOMAN_IN_APRON_DEVICE_RESET:
		woman_in_apron_device_reset(object);
		break;
	case WOMAN_IN_APRON_DEVICE_RESET_END:
		woman_in_apron_device_reset_end(object);
		break;
	case WOMAN_IN_APRON_DEVICE_REST:
		woman_in_apron_device_rest(object);
		break;
	}
	remove_off_screen(object, false);
}

/* Sets up the device. */
void woman_in_apron_device_start(struct object *object)
{
	start_object_from_setup(object, woman_in_apron_device_setup);
	object->attributes = 0;
	object->state++;
}

/* Checks every 16 frames whether a player hit the device, and then calls its keeper over. */
void woman_in_apron_device_wait_hit(struct object *object)
{
	if (!(game.frame_count & 0xF) && (object->flags & OBJECT_WAS_HIT))
	{
		object->woman_in_apron_device.keeper->state = WOMAN_IN_APRON_RUN_TO_DEVICE;
		object->state++;
	}
	woman_in_apron_device_idle();
}

/* Does nothing. */
void woman_in_apron_device_idle(void)
{
}

/* Worked by its keeper: the device strikes with a sound, harder every other time. */
void woman_in_apron_device_strike(struct object *object)
{
	take_hit_box(object, woman_in_apron_device_strike_box);
	if (--object->woman_in_apron_device.strikes_left & 1)
		object->attack = HIT_FLING;
	queue_sound(SOUND_DOOR_OPENS);
	object->animation = ANIMATION_RESTART | 7;
	object->state++;
}

/* When the strike's animation ends, takes its standing hit box back. */
void woman_in_apron_device_strike_end(struct object *object)
{
	if (!(object->animation_flags & ANIMATION_ENDED))
		return;
	take_hit_box(object, woman_in_apron_device_body_box);
	object->timer = 32;
	object->state++;
}

/* After 32 frames, starts its reset animation. */
void woman_in_apron_device_reset(struct object *object)
{
	if (--object->timer == 0)
	{
		object->animation = ANIMATION_RESTART | 8;
		object->state++;
	}
}

/* When the reset ends, waits 64 frames. */
void woman_in_apron_device_reset_end(struct object *object)
{
	if (object->animation_flags & ANIMATION_ENDED)
	{
		object->timer = 64;
		object->state++;
	}
}

/* After its rest, waits for the next hit. */
void woman_in_apron_device_rest(struct object *object)
{
	if (--object->timer == 0)
		object->state = WOMAN_IN_APRON_DEVICE_WAIT_HIT;
}

/* Sets up the woman in an apron with her device, walking in from the right edge. */
void woman_in_apron_start(struct object *object)
{
	start_object_from_setup(object, woman_in_apron_setup);
	object->flags = OBJECT_SHOWN;
	object->attributes = (object->attributes & ~OBJECT_PRIORITY) | OBJECT_PRIORITY_2;
	object->woman_in_apron.home_x = object->x + game.camera_x - 48;
	struct object *child = spawn_child_object(object, woman_in_apron_child);
	/* (she waits for there to be room for it) */
	if (child == NULL)
		return;
	object->woman_in_apron.device = child;
	object->x = 398;
	object->y -= 6;
	object->x_speed = -PIXELS(1);
	object->timer = 64;
	object->state++;
	face_movement(object);
}

/* After 64 frames stops. */
void woman_in_apron_stop(struct object *object)
{
	if (--object->timer == 0)
	{
		object->timer = 32;
		object->x_speed = 0;
		object->animation = ANIMATION_RESTART;
		object->state++;
	}
}

/* After a random wait, walks a random way, or back towards its home. */
void woman_in_apron_wander(struct object *object)
{
	if (--object->timer != 0)
		return;
	object->timer = (random_byte() & 0x3F) + 16;
	if (object->blocked == 0)
	{
		object->x_speed = -PIXELS(1);
		if (!(random_byte() & 0x80))
			object->x_speed = -object->x_speed;
	}
	else
	{
		uint16_t world_x = object->x + game.camera_x;

		if (object->woman_in_apron.home_x <= world_x)
			object->x_speed = -PIXELS(1);
		else
			object->x_speed = PIXELS(1);
	}
	object->animation = ANIMATION_RESTART | 1;
	object->state--;
	face_movement(object);
}

/* Runs to its device. */
void woman_in_apron_run_to_device(struct object *object)
{
	object->x_speed = PIXELS(4);
	if (object->woman_in_apron.device->x <= object->x)
	{
		object->x_speed = -object->x_speed;
		object->blocked++;
	}
	object->animation = ANIMATION_RESTART | 1;
	object->state++;
	face_movement(object);
}

/* At the device, steps in front of it and works it. */
void woman_in_apron_reach_device(struct object *object)
{
	int16_t x_difference = object->x - object->woman_in_apron.device->x;
	uint16_t x_distance = x_difference < 0 ? -x_difference : x_difference;

	if (x_distance < 4)
	{
		object->x_speed = 0;
		object->y_speed = -PIXELS(1);
		object->timer = 8;
		object->woman_in_apron.device->state = WOMAN_IN_APRON_DEVICE_STRIKE;
		object->animation = ANIMATION_RESTART | 1;
		object->attributes = (object->attributes & ~OBJECT_PRIORITY) | OBJECT_PRIORITY_1;
		object->state++;
	}
}

/* After the 8 frames of that step, stands in front of the device for 32 frames. */
void woman_in_apron_in_front_of_device(struct object *object)
{
	if (--object->timer == 0)
	{
		object->y_speed = 0;
		object->timer = 32;
		object->animation = ANIMATION_RESTART;
		object->state++;
	}
}

/* After the wait, steps back from in front of the device. */
void woman_in_apron_come_back(struct object *object)
{
	if (--object->timer == 0)
	{
		object->attributes = (object->attributes & ~OBJECT_PRIORITY) | OBJECT_PRIORITY_2;
		object->x_speed = 0;
		object->y_speed = PIXELS(1);
		object->timer = 8;
		object->animation = ANIMATION_RESTART | 1;
		object->state++;
	}
}

/* Back at the depth she left, just behind the device: wanders again. */
void woman_in_apron_back(struct object *object)
{
	if (--object->timer == 0)
	{
		object->y_speed = 0;
		object->state = WOMAN_IN_APRON_STOP;
		object->timer = 1;
	}
}
