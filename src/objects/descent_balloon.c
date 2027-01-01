/**
 *    Name:        objects/descent_balloon.c
 *    Description: the balloon a descending fat goon lets go of
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    01-01-2027
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (Konami, 1991), decompiled into C by tools/decompile.py with the names of
 *    symbols.txt.
 */
#include "game.h"

/* Runs the balloon a descending fat goon lets go of, by its step. */
void descent_balloon_update(struct object *object, uint8_t state)
{
	switch (state)
	{
	case DESCENT_BALLOON_START:
		descent_balloon_start(object);
		return;
	case DESCENT_BALLOON_WAIT:
		descent_balloon_wait();
		return;
	case DESCENT_BALLOON_RELEASE:
		descent_balloon_release(object);
		return;
	case DESCENT_BALLOON_FLY_AWAY:
		descent_balloon_fly_away(object);
		return;
	}
	unreachable();
}

/* Sets up the balloon, hidden until the fat goon lets it go. */
void descent_balloon_start(struct object *object)
{
	start_object_from_setup(object, descent_balloon_setup);
	object->flags = OBJECT_HIDDEN;
	object->state++;
	descent_balloon_wait();
}

/* Does nothing while the fat goon holds the balloon. */
void descent_balloon_wait(void)
{
}

/* Shows the balloon over the fat goon's place and starts it rising. */
void descent_balloon_release(struct object *object)
{
	object->flags = OBJECT_SHOWN | OBJECT_IN_AIR;
	struct object *carrier = object->parent;
	object->attributes = (object->attributes & ~OBJECT_PRIORITY) | (carrier->attributes & OBJECT_PRIORITY);
	object->x = carrier->x;
	object->y = carrier->y;
	object->z = carrier->z + 60;
	object->z_speed = PIXELS(1);
	object->state++;
}

/* Rises ever faster, gone once high enough. */
void descent_balloon_fly_away(struct object *object)
{
	object->z_speed += PIXELS(1) / 64;
	if (object->z < 0 || object->z >= 240)
		object->flags = OBJECT_FREE;
}
