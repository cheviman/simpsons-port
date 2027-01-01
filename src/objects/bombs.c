/**
 *    Name:        objects/bombs.c
 *    Description: a bomb that lies in the stage, to be picked up and thrown
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    01-01-2027
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (Konami, 1991), decompiled into C by tools/decompile.py with the names of
 *    symbols.txt.
 */
#include "game.h"

/* Runs the bomb. One whose fuse burns is not taken away as it leaves the screen. */
void bomb_update(struct object *object, bool on_screen)
{
	if (!(object->state & 0x80) && !remove_off_screen(object, on_screen))
		return;
	switch (object->state)
	{
	case BOMB_START:
		bomb_start(object);
		break;
	case BOMB_PICK_UP:
		object->flags = OBJECT_SHOWN;
		object->state--;
		break;
	case BOMB_THROW:
		bomb_throw(object);
		break;
	case BOMB_FLY:
		bomb_fly(object);
		break;
	case BOMB_REBOUND:
		bomb_rebound(object);
		break;
	case OBJECT_BEATEN:
	case OBJECT_HURT:
		bomb_burn(object);
		break;
	}
	throwable_follow_floor(object);
}

/* Sets the bomb up, lying, with 32 frames of fuse. */
void bomb_start(struct object *object)
{
	start_object_from_setup(object, bomb_setup);
	object->attributes = (object->attributes & OBJECT_PRIORITY) | OBJECT_OWN_COLOUR | 7;
	object->timer = 32;
	object->state++;
}

/* Thrown: it flies at half its speed, or, against a wall as high as itself, burns there. */
void bomb_throw(struct object *object)
{
	if (FLOOR_HEIGHT(floor_at_offset(object, 0)) >= object->z)
	{
		object->x_speed = 0;
		object->state = OBJECT_BEATEN;
		return;
	}
	object->carried = false;
	object->x_speed >>= 1;
	object->animation = ANIMATION_RESTART | 57;
	object->state++;
}

/* Flies and, where it lands, its fuse starts to burn. */
void bomb_fly(struct object *object)
{
	if (!apply_gravity(object))
		return;
	queue_sound(SOUND_BOMB_LANDS);
	object->state = OBJECT_BEATEN;
	object->action = 0;
}

/* It hit something: it hops up and back, and flies on. */
void bomb_rebound(struct object *object)
{
	object->carried = false;
	object->z_speed = PIXELS(6);
	object->animation = ANIMATION_RESTART | 57;
	object->x_speed = PIXELS(1) / 2;
	if (!(object->parent->attributes & OBJECT_FACES_LEFT))
		object->x_speed = -object->x_speed;
	object->state--;
}

/* Runs the bomb that burns: its fuse, its explosion, the blow of its blast to all around. */
void bomb_burn(struct object *object)
{
	switch (object->action_step)
	{
	case 0:
		bomb_burn_fuse(object);
		return;
	case 1:
		bomb_explode(object);
		return;
	case 2:
		take_hit_box(object, bomb_blast_box);
		object->flags = OBJECT_SHOWN;
		check_hits_with_enemies(object);
		object->action_step++;
		/* fall through */
	case 3:
		if (object->animation_flags & ANIMATION_ENDED)
			object->flags = OBJECT_FREE;
		return;
	}
}

/* As the fuse burns the bomb slides, back from a wall. */
void bomb_burn_fuse(struct object *object)
{
	apply_gravity(object);
	if (--object->timer == 0)
	{
		object->x_speed = 0;
		object->y_speed = 0;
		object->z_speed = 0;
		object->action_step++;
		return;
	}
	if (object->z < FLOOR_HEIGHT(floor_ahead(object)))
		object->x_speed = -object->x_speed;
}

/* The explosion: the screen shakes and flashes white. */
void bomb_explode(struct object *object)
{
	game.screen_shake_on = 1;
	game.screen_shake_kind = 0;
	request_white_flash(0xE, 32);
	queue_sound(SOUND_LIGHTNING);
	object->kind = KIND_MOE;
	object->animation = ANIMATION_RESTART | 8;
	object->attributes = (object->attributes & (OBJECT_PRIORITY | OBJECT_FACES_LEFT)) | OBJECT_OWN_COLOUR | 3;
	take_hit_box(object, bomb_explosion_box);
	object->flags = OBJECT_SHOWN | OBJECT_HITTABLE;
	object->action_step++;
}
