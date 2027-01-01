/**
 *    Name:        objects/goon_hat.c
 *    Description: the hat a goon with a hat throws
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    01-01-2027
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (Konami, 1991), decompiled into C by tools/decompile.py with the names of
 *    symbols.txt.
 */
#include "game.h"

/* Runs the hat a goon with a hat throws: it flies out and back, hurting what it touches. */
void goon_hat_update(struct object *object, uint8_t state)
{
	switch (state)
	{
	case GOON_HAT_THROW_START:
		goon_hat_throw_start(object);
		break;
	case GOON_HAT_TURN_BACK:
		if (game_rules.straight_hats)
			goon_hat_done();
		else
			goon_hat_turn_back(object);
		break;
	case GOON_HAT_RETURN:
		goon_hat_return(object);
		break;
	case GOON_HAT_DONE:
		goon_hat_done();
		break;
	case OBJECT_BEATEN:
	case OBJECT_HURT:
		goon_hat_burst_steps(object);
		break;
	}
	goon_hat_check_thrower(object);
	goon_hat_floor_priority(object);
	object_take_flinching_hit(object);
	if (!X_BETWEEN(object->x, PAST_LEFT(64), PAST_RIGHT(64)))
		object->flags = OBJECT_FREE;
	if (object->state & 0x80)
		return;
	if (object->timer & 3)
	{
		object->damage = 0;
		object->attack = HIT_NONE;
		return;
	}
	object->damage = game_rules.enemy_balance ? 4 : 2;
	object->attack = HIT_BLOW;
}

/* When the burst's animation ends, the hat goes away. */
void goon_hat_burst_end(struct object *object)
{
	if (object->animation_flags & ANIMATION_ENDED)
		object->flags = OBJECT_FREE;
}

/* Runs the hat's burst after a hit, by its substep. */
void goon_hat_burst_steps(struct object *object)
{
	switch (object->action_step)
	{
	case GOON_HAT_BURST:
		goon_hat_burst(object);
		return;
	case GOON_HAT_BURST_END:
		goon_hat_burst_end(object);
		return;
	}
	unreachable();
}

/* Turns the hat into a burst of hit sparks and stops it. */
void goon_hat_burst(struct object *object)
{
	object->kind = KIND_HIT_SPARKS;
	object->animation = ANIMATION_RESTART;
	object->x_speed = 0;
	object->action_step++;
}

/* Gives the hat the priority of the floor under it. */
void goon_hat_floor_priority(struct object *object)
{
	uint8_t cell = floor_at_offset(object, 0);

	if (!(cell & 0x80))
	{
		uint8_t priority_bits = cell;

		object->floor_z = FLOOR_HEIGHT(cell) * 256 + (object->floor_z & 0xFF);
		priority_bits &= OBJECT_PRIORITY;
		object->attributes = (object->attributes & ~OBJECT_PRIORITY) | priority_bits;
	}
}

/* Sets the hat flying fast the way its thrower faces, at the thrower's floor. */
void goon_hat_throw_start(struct object *object)
{
	start_object_from_setup(object, goon_hat_throw_setup);
	object->flags = OBJECT_SHOWN | OBJECT_HITTABLE | OBJECT_IN_AIR;
	object->timer = 32;
	object->goon_hat.flight = 32;
	struct object *thrower = object->parent;
	object->floor_z = thrower->floor_z;
	object->x_speed = PIXELS(9) / 2;
	if (thrower->attributes & OBJECT_FACES_LEFT)
		object->x_speed = -object->x_speed;
	object->state++;
	face_movement(object);
}

/* Does nothing once the hat's flight has ended. */
void goon_hat_done(void)
{
}

/* After 32 frames turns the hat back towards its thrower. */
void goon_hat_turn_back(struct object *object)
{
	if (--object->timer != 0)
		return;
	object->timer = 32;
	if (object->goon_hat.flight == 0)
	{
		object->state = GOON_HAT_DONE;
		return;
	}
	object->x_speed = -object->x_speed;
	object->state++;
	face_movement(object);
}

/* Flies back; when its time runs out it goes away, or flies on if its thrower has been hit. */
void goon_hat_return(struct object *object)
{
	if (object->goon_hat.flight == 0)
	{
		object->state = GOON_HAT_DONE;
		return;
	}
	if (--object->timer != 0)
		return;
	if (object->parent->state != ENEMY_REACT)
	{
		object->flags = OBJECT_FREE;
		return;
	}
	object->state++;
}

/* Ends the hat's flight once its thrower is hit. */
void goon_hat_check_thrower(struct object *object)
{
	if (object->goon_hat.flight != 0)
	{
		if (object->parent->state == ENEMY_REACT)
			object->goon_hat.flight = 0;
	}
}
