/**
 *    Name:        objects/robot_scrap.c
 *    Description: what the beaten robot leaves on the floor
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    01-01-2027
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (Konami, 1991), decompiled into C by tools/decompile.py with the names of
 *    symbols.txt.
 */
#include "game.h"

/* Runs the scrap the beaten robot leaves on the floor by its step: it lies there, can be carried, thrown
   or dropped, and bursts when it hits something or lands; removed off screen. */
void robot_scrap_update(struct object *object, uint8_t state)
{
	switch (state)
	{
	case ROBOT_SCRAP_SETUP:
		robot_scrap_setup(object);
		break;
	case ROBOT_SCRAP_LIE:
	case ROBOT_SCRAP_LIE_2:
		robot_scrap_lie();
		break;
	case ROBOT_SCRAP_PICK_UP:
		robot_scrap_pick_up(object);
		break;
	case ROBOT_SCRAP_THROW:
		robot_scrap_throw(object);
		break;
	case ROBOT_SCRAP_FLY:
		check_hits_with_enemies(object);
		break;
	case ROBOT_SCRAP_DROP:
		robot_scrap_drop(object);
		break;
	case ROBOT_SCRAP_DROP_LAND:
		robot_scrap_drop_land(object);
		break;
	case OBJECT_BEATEN:
	case OBJECT_HURT:
		robot_scrap_burst(object);
		break;
	}
	if (!(object->state & 0x80) && object->state > ROBOT_SCRAP_LIE_2)
	{
		object_take_flinching_hit(object);
		robot_scrap_check_hit(object);
	}
	robot_scrap_keep_on_floor(object);
	remove_off_screen(object, false);
}

/* While the scrap flies, sends it into its burst when it hits something. */
void robot_scrap_check_hit(struct object *object)
{
	if (object->state == ROBOT_SCRAP_FLY && (object->flags & OBJECT_WAS_HIT))
	{
		object->state = OBJECT_HURT;
		object->action = 0;
	}
}

/* The scrap's burst, one step at a time: the burst, then its removal. */
void robot_scrap_burst(struct object *object)
{
	switch (object->action)
	{
	case ROBOT_SCRAP_BURST_START:
		throwable_stop(object);
		return;
	case ROBOT_SCRAP_REMOVE:
		robot_scrap_remove(object);
		return;
	}
	unreachable();
}

/* Frees the scrap's slot when its burst ends. */
void robot_scrap_remove(struct object *object)
{
	if (object->animation_flags & ANIMATION_ENDED)
		object->flags = OBJECT_FREE;
}

/* Sets the scrap up with the animation its parameter picks, lying where it is. */
void robot_scrap_setup(struct object *object)
{
	start_object_from_setup(object, robot_piece_object_setup);
	object->animation = object->parameter | ANIMATION_RESTART;
	object->robot_scrap.lying++;
	object->state++;
}

/* The scrap lying or carried: nothing to do here. */
void robot_scrap_lie(void)
{
}

/* Marks the scrap carried by its holder, no longer lying and unhittable. */
void robot_scrap_pick_up(struct object *object)
{
	object->robot_scrap.lying = 0;
	object->carried = true;
	object->flags = OBJECT_SHOWN;
	object->state--;
}

/* Lets the thrown scrap fly with its hit box, facing the way it goes. */
void robot_scrap_throw(struct object *object)
{
	object->flags = OBJECT_SHOWN;
	object->carried = false;
	object->animation = (object->animation + 1) | ANIMATION_RESTART;
	take_hit_box(object, robot_scrap_throw_box);
	object->state++;
	face_movement(object);
	check_hits_with_enemies(object);
}

/* Sends the dropped scrap up, gives it the height of the floor under it and starts its next animation. */
void robot_scrap_drop(struct object *object)
{
	object->flags = OBJECT_SHOWN | OBJECT_IN_AIR;
	object->z_speed = PIXELS(8);
	uint8_t cell = floor_at_offset(object, 0);
	object->floor_z = FLOOR_HEIGHT(cell);
	object->animation = (object->animation + 1) | ANIMATION_RESTART;
	object->state++;
}

/* Pulls the dropped scrap down; it bursts when it lands. */
void robot_scrap_drop_land(struct object *object)
{
	if (apply_gravity(object))
	{
		object->state = OBJECT_HURT;
		object->action = 0;
	}
}

/* Keeps the scrap on the floor under it (or with its holder's priority while carried); off any floor, or
   under a higher one, it bursts. */
void robot_scrap_keep_on_floor(struct object *object)
{
	if (object->robot_scrap.lying)
		return;
	if (thrown_object_stays_on_floor(object))
		return;
	object->y_speed = 0;
	object->state = OBJECT_BEATEN;
}
