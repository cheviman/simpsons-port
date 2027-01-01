/**
 *    Name:        enemies/goon_bomb.c
 *    Description: the bomb the goons throw
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    01-01-2027
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (Konami, 1991), decompiled into C by tools/decompile.py with the names of
 *    symbols.txt.
 */
#include "game.h"

/* The bomb a goon throws: runs its state; a strike breaks it. */
void goon_bomb(struct object *object, uint8_t state)
{
	switch (state)
	{
	case GOON_BOMB_SET_UP:
		goon_bomb_set_up(object);
		break;
	case GOON_BOMB_FLY:
		goon_bomb_fly(object);
		break;
	case GOON_BOMB_EXPLODE:
		goon_bomb_explode(object);
		break;
	case GOON_BOMB_EXPLOSION_END:
		goon_bomb_explosion_end(object);
		break;
	case OBJECT_BEATEN:
	case OBJECT_HURT:
		goon_bomb_broken(object);
		break;
	}
	object_take_flinching_hit(object);
	enemy_remove_off_screen(object);
}

/* Struck (OBJECT_BEATEN or OBJECT_HURT): runs its step. */
void goon_bomb_broken(struct object *object)
{
	switch (object->action_step)
	{
	case GOON_BOMB_BREAK:
		goon_bomb_break(object);
		return;
	case GOON_BOMB_BREAK_END:
		goon_bomb_break_end(object);
		return;
	}
	unreachable();
}

/* Stops and shows hit sparks. */
void goon_bomb_break(struct object *object)
{
	object->x_speed = 0;
	object->z_speed = 0;
	object->kind = KIND_HIT_SPARKS;
	object->animation = ANIMATION_RESTART;
	object->action_step++;
}

/* Gone at the sparks' end. */
void goon_bomb_break_end(struct object *object)
{
	if (object->animation_flags & ANIMATION_ENDED)
		object->flags = OBJECT_FREE;
}

/* A new bomb, thrown up and forward the way its thrower faces. */
void goon_bomb_set_up(struct object *object)
{
	start_object_from_setup(object, goon_bomb_setup);
	object->z_speed = PIXELS(2);
	object->x_speed = PIXELS(game_rules.enemy_balance && (game.frame_count & 1) ? 4 : 2);
	if (object->parent->attributes & OBJECT_FACES_LEFT)
		object->x_speed = -object->x_speed;
	object->flags = OBJECT_SHOWN | OBJECT_HITTABLE | OBJECT_IN_AIR;
	object->state++;
}

/* The bomb in the air: falls with gravity and on landing explodes, with a hit box and a sound. */
void goon_bomb_fly(struct object *object)
{
	if (!apply_gravity(object))
		return;
	object->x_speed = 0;
	object->kind = KIND_SMITHERS;
	object->animation = ANIMATION_RESTART | 10;
	object->flags = OBJECT_SHOWN | OBJECT_HITTABLE;
	take_hit_box(object, goon_bomb_burst_box);
	object->state++;
	queue_sound(SOUND_EXPLOSION);
}

/* Exploding: its flags go back to shown alone, then waits for the explosion's end. */
void goon_bomb_explode(struct object *object)
{
	object->flags = OBJECT_SHOWN;
	object->state++;
	goon_bomb_explosion_end(object);
}

/* Gone at the explosion's end. */
void goon_bomb_explosion_end(struct object *object)
{
	if (object->animation_flags & ANIMATION_ENDED)
		object->flags = OBJECT_FREE;
}
