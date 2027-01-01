/**
 *    Name:        objects/bystander.c
 *    Description: stage 1's bystanders
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    01-01-2027
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (Konami, 1991), decompiled into C by tools/decompile.py with the names of
 *    symbols.txt.
 */
#include "game.h"

/* Runs a bystander of stage 1 who flees when the police car stops. */
void bystander_update(struct object *object, uint8_t state)
{
	switch (state)
	{
	case BYSTANDER_START:
		bystander_start(object);
		break;
	case BYSTANDER_WAIT_CAR:
		bystander_wait_car(object);
		break;
	case BYSTANDER_FLEE:
		bystander_flee(object);
		break;
	case BYSTANDER_GONE:
		bystander_gone();
		break;
	}
	remove_off_screen(object, false);
}

/* Sets a bystander up by its spawn's state: its kind, facing and animations, waiting. */
void bystander_start(struct object *object)
{
	start_object_from_setup(object, bystander_setup);
	object->flags = OBJECT_SHOWN;
	const struct bystander *bystander = &bystanders[object->parameter];
	uint8_t place = bystander->place;
	object->kind = bystander->kind;
	if (place & 0x80)
		object->attributes = OBJECT_FACES_LEFT;
	object->bystander.animations = bystander->animations;
	object->animation = bystander->animations->waiting;
	object->timer = 64;
	object->state++;
}

/* Waits until the police car stops, then is startled. */
void bystander_wait_car(struct object *object)
{
	if (game.police_car_stop_signal)
	{
		object->animation = object->bystander.animations->startled;
		object->state++;
	}
}

/* When the startled animation ends, runs off to the left. */
void bystander_flee(struct object *object)
{
	if (!(object->animation_flags & ANIMATION_ENDED))
	{
		bystander_gone();
		return;
	}
	object->x_speed = -PIXELS(2);
	object->animation = object->bystander.animations->fleeing;
	object->state++;
	face_movement(object);
}

/* Does nothing while it runs off. */
void bystander_gone(void)
{
}
