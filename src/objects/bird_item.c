/**
 *    Name:        objects/bird_item.c
 *    Description: the bird that rises, flutters and turns into an object to pick up
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    01-01-2027
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (Konami, 1991), decompiled into C by tools/decompile.py with the names of
 *    symbols.txt.
 */
#include "game.h"

/* Runs the bird that rises, flutters and comes down as an object to pick up. */
void bird_item_update(struct object *object, uint8_t state)
{
	switch (state)
	{
	case BIRD_ITEM_START:
		bird_item_start(object);
		break;
	case BIRD_ITEM_RISE:
		bird_item_rise(object);
		break;
	case BIRD_ITEM_FLUTTER:
		bird_item_flutter(object);
		break;
	case BIRD_ITEM_LAND:
		bird_item_land(object);
		break;
	}
	remove_off_screen(object, false);
}

/* Sets the bird up under the floor, rising. */
void bird_item_start(struct object *object)
{
	start_object_from_setup(object, bird_item_setup);
	object->z = -128;
	object->flags = OBJECT_SHOWN;
	object->attributes = OBJECT_PRIORITY_2;
	object->z_speed = PIXELS(3) / 4;
	object->state++;
}

/* Rises until 112 pixels over the floor, then flutters there for 48 frames. */
void bird_item_rise(struct object *object)
{
	int16_t z = object->z;

	if (z >= 0 && (z < 0 || z >= 112))
	{
		object->z_speed = -PIXELS(1);
		object->timer = 48;
		object->state++;
	}
}

/* Flutters in place for 48 frames, then hops up and toward the front, to fall onto a floor 80 high. */
void bird_item_flutter(struct object *object)
{
	if (--object->timer != 0)
	{
		object->z_speed = -object->z_speed;
		return;
	}
	object->attributes = OBJECT_PRIORITY_1;
	object->y_speed = -PIXELS(1);
	object->z_speed = PIXELS(2);
	object->floor_z = 80;
	object->animation = ANIMATION_RESTART | 1;
	object->state++;
}

/* On landing it becomes an obstacle object lying there as something to pick up and throw. */
void bird_item_land(struct object *object)
{
	if (apply_gravity(object))
	{
		object->flags = OBJECT_SHOWN | OBJECT_HITTABLE;
		object->y_speed = 0;
		object->kind = KIND_OBSTACLES;
		object->animation = ANIMATION_RESTART | 12;
		object->type = OBJECT_TYPE_THROWABLE;
		object->state = 2;
		object->blocked = 1;
		object->carried = false;
	}
}
