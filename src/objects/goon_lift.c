/**
 *    Name:        objects/goon_lift.c
 *    Description: stage 7's lift that brings goons down
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    01-01-2027
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (Konami, 1991), decompiled into C by tools/decompile.py with the names of
 *    symbols.txt.
 */
#include "game.h"

/* Runs stage 7's lift that brings two goons down by its step; removed off screen. */
void goon_lift_update(struct object *object, uint8_t state)
{
	switch (state)
	{
	case GOON_LIFT_SETUP:
		goon_lift_setup(object);
		break;
	case GOON_LIFT_ARRIVE:
		goon_lift_arrive(object);
		break;
	case GOON_LIFT_STOP:
		goon_lift_stop(object);
		break;
	case GOON_LIFT_DESCEND:
		goon_lift_descend(object);
		break;
	case GOON_LIFT_SETTLE:
		goon_lift_settle(object);
		break;
	case GOON_LIFT_OPEN:
		goon_lift_open(object);
		break;
	case GOON_LIFT_RISE:
		goon_lift_rise(object);
		break;
	case GOON_LIFT_REMOVE:
		goon_lift_remove(object);
		break;
	}
	remove_off_screen(object, false);
}

/* Runs a part of stage 7's lift by its step: it changes its look at the lift's steps; removed off
   screen. */
void goon_lift_part_update(struct object *object, uint8_t state)
{
	switch (state)
	{
	case GOON_LIFT_PART_SETUP:
		goon_lift_part_setup(object);
		break;
	case GOON_LIFT_PART_WAIT_FOR_LIFT:
		goon_lift_part_wait_for_lift(object);
		break;
	case GOON_LIFT_PART_CHANGE:
		goon_lift_part_change(object);
		break;
	case GOON_LIFT_PART_IDLE:
		goon_lift_part_idle();
		break;
	}
	remove_off_screen(object, false);
}

/* Sets the lift up hidden and puts in its two parts. */
void goon_lift_setup(struct object *object)
{
	start_object_from_setup(object, goon_lift_object_setup);
	object->flags = OBJECT_HIDDEN;
	object->attributes = OBJECT_PRIORITY_2;
	object->state++;
	spawn_child_object(object, goon_lift_part_child_1);
	spawn_child_object(object, goon_lift_part_child_2);
}

/* When the scroll brings it on, shows the lift coming down with its two goons. */
void goon_lift_arrive(struct object *object)
{
	if (object->x >= 320)
		return;
	object->flags = OBJECT_SHOWN;
	object->z_speed = -PIXELS(1);
	object->timer = 96;
	object->state++;
	spawn_child_object(object, goon_lift_goon_1);
	spawn_child_object(object, goon_lift_goon_2);
}

/* Counts the descent down, then stops the lift for 128 frames. */
void goon_lift_stop(struct object *object)
{
	if (--object->timer == 0)
	{
		object->z_speed = 0;
		object->timer = 128;
		object->state++;
	}
}

/* Counts down, then moves the lift down again for 96 frames. */
void goon_lift_descend(struct object *object)
{
	if (--object->timer == 0)
	{
		object->z_speed = -PIXELS(1);
		object->timer = 96;
		object->state++;
	}
}

/* Counts down, then stops the lift for 32 frames. */
void goon_lift_settle(struct object *object)
{
	if (--object->timer != 0)
		return;
	object->z_speed = 0;
	object->timer = 32;
	object->state++;
}

/* Counts down, then makes the lift hittable for 96 frames. */
void goon_lift_open(struct object *object)
{
	if (--object->timer == 0)
	{
		object->flags = OBJECT_SHOWN | OBJECT_HITTABLE;
		object->timer = 96;
		object->state++;
	}
}

/* Counts down, then sends the lift back up, unhittable. */
void goon_lift_rise(struct object *object)
{
	if (--object->timer == 0)
	{
		object->flags = OBJECT_SHOWN;
		object->z_speed = PIXELS(1);
		object->state++;
	}
}

/* Counts the rise down and frees the lift's slot. */
void goon_lift_remove(struct object *object)
{
	if (--object->timer == 0)
		object->flags = OBJECT_FREE;
}

/* Sets the lift's part up with the lift's step it changes at, its wait and its height from
   goon_lift_part_starts. */
void goon_lift_part_setup(struct object *object)
{
	start_object_from_setup(object, goon_lift_part_object_setup);
	object->flags = OBJECT_SHOWN;
	object->attributes = OBJECT_PRIORITY_2;
	const struct goon_lift_part_start *part = &goon_lift_part_starts[object->parameter];
	object->goon_lift_part.lift_step = part->parent_step;
	object->goon_lift_part.wait = part->wait;
	object->z = part->height;
	object->state++;
}

/* Waits for the lift to reach the part's step, then plays its next animation. */
void goon_lift_part_wait_for_lift(struct object *object)
{
	if (object->parent->state == object->goon_lift_part.lift_step)
	{
		object->animation = ANIMATION_RESTART | 2;
		object->state++;
	}
}

/* Counts its wait down, then plays its next animation. */
void goon_lift_part_change(struct object *object)
{
	if (--object->goon_lift_part.wait == 0)
	{
		object->animation = ANIMATION_RESTART | 15;
		object->state++;
	}
	goon_lift_part_idle();
}

/* The part after its change: nothing to do. */
void goon_lift_part_idle(void)
{
}
