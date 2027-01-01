/**
 *    Name:        objects/kent_brockman.c
 *    Description: stage 7's Kent Brockman, who takes six hits
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    01-01-2027
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (Konami, 1991), decompiled into C by tools/decompile.py with the names of
 *    symbols.txt.
 */
#include "game.h"

/* Runs the Kent Brockman object of stage 7, which takes six hits. */
void kent_brockman_update(struct object *object, uint8_t state)
{
	switch (state)
	{
	case KENT_BROCKMAN_START:
		kent_brockman_start(object);
		break;
	case KENT_BROCKMAN_WAIT_HIT:
		kent_brockman_wait_hit(object);
		break;
	case KENT_BROCKMAN_HIT_END:
		kent_brockman_hit_end(object);
		break;
	case KENT_BROCKMAN_REST:
		kent_brockman_rest(object);
		break;
	case KENT_BROCKMAN_BROKEN:
		kent_brockman_broken();
		break;
	}
	remove_off_screen(object, false);
}

/* Sets up Kent Brockman, good for six hits. */
void kent_brockman_start(struct object *object)
{
	start_object_from_setup(object, kent_brockman_setup);
	object->attributes = (object->attributes & ~OBJECT_PRIORITY) | OBJECT_PRIORITY_2;
	object->kent_brockman.hits_left = 6;
	object->state++;
}

/* Takes a hit, showing the animation of the hits left; the sixth breaks it for good. */
void kent_brockman_wait_hit(struct object *object)
{
	if (!(object->flags & OBJECT_WAS_HIT))
		return;
	if (--object->kent_brockman.hits_left == 0)
	{
		object->animation = ANIMATION_RESTART | 3;
		object->state = KENT_BROCKMAN_BROKEN;
		return;
	}
	object->animation = kent_brockman_damage_animations[object->kent_brockman.hits_left];
	object->flags = OBJECT_SHOWN;
	object->timer = 32;
	object->state++;
}

/* After 32 frames goes back to its standing animation. */
void kent_brockman_hit_end(struct object *object)
{
	if (--object->timer == 0)
	{
		object->animation = ANIMATION_RESTART;
		object->timer = 64;
		object->state++;
	}
}

/* After 64 frames waits for the next hit. */
void kent_brockman_rest(struct object *object)
{
	if (--object->timer == 0)
	{
		object->flags = OBJECT_SHOWN | OBJECT_HITTABLE;
		object->state = KENT_BROCKMAN_WAIT_HIT;
	}
	kent_brockman_broken();
}

/* Does nothing once broken. */
void kent_brockman_broken(void)
{
}
