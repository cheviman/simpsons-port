/**
 *    Name:        objects/unused_objects.c
 *    Description: objects nothing puts in
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    01-01-2027
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (Konami, 1991), decompiled into C by tools/decompile.py with the names of
 *    symbols.txt.
 */
#include "game.h"

/* Unused: runs a walking donut that bounces in from the right; nothing puts one in. */
void unused_walking_donut_update(struct object *object, uint8_t state)
{
	switch (state)
	{
	case UNUSED_WALKING_DONUT_START:
		unused_walking_donut_start(object);
		break;
	case UNUSED_WALKING_DONUT_BOUNCE:
		unused_walking_donut_bounce(object);
		break;
	case UNUSED_WALKING_DONUT_LAND:
		unused_walking_donut_land(object);
		break;
	case UNUSED_WALKING_DONUT_SPEED_UP:
		unused_walking_donut_speed_up(object);
		break;
	}
	remove_off_screen(object, false);
}

/* Unused: sets the walking donut moving left; with parameter 0 it only slides. */
void unused_walking_donut_start(struct object *object)
{
	start_object_from_setup(object, unused_walking_donut_setup);
	object->flags = OBJECT_SHOWN | OBJECT_HITTABLE | OBJECT_IN_AIR;
	object->floor_z = 0;
	object->x_speed = -PIXELS(2);
	if (object->parameter != 0)
	{
		object->state++;
		return;
	}
	object->state = UNUSED_WALKING_DONUT_SPEED_UP;
}

/* Unused: falls and bounces high with a sound. */
void unused_walking_donut_bounce(struct object *object)
{
	object->z_speed -= PIXELS(1) / 4;
	if (!land_if_falling(object))
		return;
	object->flags = OBJECT_SHOWN | OBJECT_HITTABLE | OBJECT_IN_AIR;
	object->z_speed = PIXELS(6);
	queue_sound(SOUND_THUD);
	object->state++;
}

/* Unused: falls and lands with a sound. */
void unused_walking_donut_land(struct object *object)
{
	object->z_speed -= PIXELS(1) / 4;
	if (!land_if_falling(object))
		return;
	queue_sound(SOUND_THUD);
	object->state++;
	unused_walking_donut_speed_up(object);
}

/* Unused: speeds the object up to the left. */
void unused_walking_donut_speed_up(struct object *object)
{
	object->x_speed -= PIXELS(1) / 16;
}

/* Unused: runs the unused obstacle by its state, then takes a special hit. */
void unused_obstacle_update(struct object *object, uint8_t state)
{
	switch (state)
	{
	case UNUSED_OBSTACLE_START:
		unused_obstacle_start(object);
		break;
	case UNUSED_OBSTACLE_IDLE:
		unused_obstacle_idle();
		break;
	case UNUSED_OBSTACLE_BREAK_STEPS:
	case UNUSED_OBSTACLE_BREAK_STEPS_2:
		unused_obstacle_break_steps(object);
		break;
	}
	object_take_flinching_hit(object);
}

/* Unused: runs the obstacle's breaking by its substep. */
void unused_obstacle_break_steps(struct object *object)
{
	switch (object->action_step)
	{
	case UNUSED_OBSTACLE_BREAK:
		unused_obstacle_break(object);
		return;
	case UNUSED_OBSTACLE_BREAK_END:
		unused_obstacle_break_end(object);
		return;
	}
}

/* Unused: breaks the obstacle with a sound. */
void unused_obstacle_break(struct object *object)
{
	object->animation = ANIMATION_RESTART;
	queue_sound(SOUND_BURST);
	object->action_step++;
}

/* Unused: takes the obstacle away when its breaking animation ends. */
void unused_obstacle_break_end(struct object *object)
{
	if (object->animation_flags & ANIMATION_ENDED)
		object->flags = OBJECT_FREE;
}

/* Unused: sets up an obstacle at x 512 with a sound. */
void unused_obstacle_start(struct object *object)
{
	start_object_from_setup(object, unused_obstacle_setup);
	object->x = 512;
	object->attributes = OBJECT_PRIORITY_1;
	queue_sound(SOUND_BOSS_CRIES);
	object->state++;
}

/* Unused: does nothing. */
void unused_obstacle_idle(void)
{
}
