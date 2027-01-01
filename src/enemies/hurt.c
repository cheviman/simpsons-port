/**
 *    Name:        enemies/hurt.c
 *    Description: the hit reaction of the enemies with their own hit animations, and the plain goon they turn into
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    01-01-2027
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (Konami, 1991), decompiled into C by tools/decompile.py with the names of
 *    symbols.txt.
 */
#include "game.h"

/* The hit reaction of the enemies with their own hit animations, by its step: a flinch or a knock-down
   by field action and getting up, or when defeated lying down and then becoming a plain goon or blinking
   out; it keeps them inside the screen and stops them at the walls. */
void enemy_hurt(struct object *object)
{
	switch (object->action_step)
	{
	case ENEMY_HURT_START:
		enemy_hurt_start(object);
		break;
	case ENEMY_HURT_RECOVER:
		enemy_back_to_thinking_after_animation(object);
		break;
	case ENEMY_HURT_FALL_DEFEATED:
		enemy_hurt_fall_defeated(object);
		break;
	case ENEMY_HURT_LIE_DEFEATED:
		enemy_hurt_lie_defeated(object);
		break;
	case ENEMY_HURT_VANISH:
		enemy_hurt_vanish(object);
		break;
	case ENEMY_HURT_FALL:
		enemy_hurt_fall(object);
		break;
	case ENEMY_HURT_GET_UP:
		enemy_hurt_get_up(object);
		break;
	}
	if (object->flags == OBJECT_FREE)
		return;
	stop_beyond_screen_edge(object);
	check_floor(object);
}

/* Turns the knocked enemy into a plain goon lying on the ground, which then gets up and fights on. */
void enemy_hurt_become_goon(struct object *object)
{
	enemy_become_goon(object);
	object->animation = ANIMATION_RESTART | 13;
	object->timer = 24;
	object->state = 4;
	object->action = 4;
	object->action_step = 0;
}

/* Starts the reaction to a hit: the hit's sound and the hit animation of its action; a flinch for
   ENEMY_FLINCH_FROM_BEHIND and ENEMY_FLINCH_HARD, else knocked up and away from the hitter; with no
   vitality left, the defeat. */
void enemy_hurt_start(struct object *object)
{
	queue_sound(SOUND_HIT);
	if (object->vitality == 0)
	{
		object->action_step = ENEMY_HURT_FALL_DEFEATED;
		enemy_hurt_fall_defeated(object);
		return;
	}
	const uint8_t *animations = hit_animations;
	uint8_t reaction = object->action;
	if (reaction < 2)
	{
		object->action_step++;
		object->animation = animations[reaction] | ANIMATION_RESTART;
		object->x_speed = 0;
		object->y_speed = 0;
		return;
	}
	object->animation = animations[reaction] | ANIMATION_RESTART;
	if (reaction >= ENEMY_KNOCKED_FORWARD_FAR)
	{
		object->z_speed = PIXELS(8);
		object->x_speed = -PIXELS(6);
	}
	else
	{
		object->y_speed = 0;
		object->z_speed = PIXELS(4);
		object->x_speed = -PIXELS(2);
	}
	/* (no one hit the one that a player broke free of: it flies away from where something was last thrown from) */
	struct object *hitter = object->hit_by;
	int16_t hitter_speed = hitter != NULL ? hitter->x_speed : 0;
	if (hitter_speed >= 0)
	{
		if (hitter_speed == 0)
		{
			if (x_of_target(hitter) < object->x)
				object->x_speed = -object->x_speed;
		}
		else
			object->x_speed = -object->x_speed;
	}
	object->action_step = ENEMY_HURT_FALL;
}

/* Lets the defeated enemy fall; once it lands it lies down. */
void enemy_hurt_fall_defeated(struct object *object)
{
	if (apply_gravity(object))
	{
		object->x_speed = 0;
		object->y_speed = 0;
		object->animation = ANIMATION_RESTART | 8;
		object->action_step++;
	}
}

/* Keeps the defeated enemy lying until its animation is over, with its sound on the marked frame; then
   it gets up as a plain goon, or (field vanishes) it starts to blink out. */
void enemy_hurt_lie_defeated(struct object *object)
{
	if (object->animation_flags & ANIMATION_ENDED)
	{
		if (!object->enemy_hurt.vanishes)
		{
			object->x_speed = 0;
			enemy_hurt_become_goon(object);
			return;
		}
		object->timer = 16;
		object->action_step++;
	}
	if (object->animation_flags & ANIMATION_MARK)
	{
		uint16_t frame_sound = object->enemy_hurt.frame_sound;

		if (frame_sound != 0)
			queue_sound(frame_sound);
	}
}

/* Blinks the defeated enemy out; at the end it is gone and its points scored. */
void enemy_hurt_vanish(struct object *object)
{
	if (--object->timer != 0)
	{
		object->flags = (object->flags ^ OBJECT_SHOWN) | OBJECT_INVULNERABLE;
		return;
	}
	object->flags = OBJECT_FREE;
	enemy_mark_defeated(object);
}

/* Lets the knocked enemy fall; once it lands it stays down for 16 frames. */
void enemy_hurt_fall(struct object *object)
{
	if (apply_gravity(object))
	{
		object->x_speed = 0;
		object->timer = 16;
		object->action_step++;
	}
}

/* After its time down, the knocked enemy gets up with its hit box back and can be hit again. */
void enemy_hurt_get_up(struct object *object)
{
	if (--object->timer != 0)
		return;
	take_hit_box(object, object->hit_box);
	object->flags = OBJECT_SHOWN | OBJECT_HITTABLE;
	object->animation = ANIMATION_RESTART | 15;
	object->action_step = ENEMY_HURT_RECOVER;
}
