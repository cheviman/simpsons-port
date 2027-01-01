/**
 *    Name:        enemies/enemy_hit_reactions.c
 *    Description: flinching, knocked down, getting up, dying
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    01-01-2027
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (Konami, 1991), decompiled into C by tools/decompile.py with the names of
 *    symbols.txt.
 */
#include "game.h"

/* Unused: plays the sound of an enemy being hit. */
void unused_enemy_hit_sound(void)
{
	queue_sound(SOUND_HIT);
}

/* Reaction 0, a hit from behind: a hit sound and its flinch, then back to thinking. */
void enemy_flinch_from_behind(struct object *object, uint8_t step)
{
	switch (step)
	{
	case ENEMY_FLINCH_FROM_BEHIND_START:
		enemy_flinch_from_behind_start(object);
		return;
	case ENEMY_BACK_TO_THINKING_AFTER_ANIMATION:
		enemy_back_to_thinking_after_animation(object);
		return;
	}
	unreachable();
}

/* Stops a hit enemy with the hit's sound and a flinch's animation. */
static void enemy_flinch_start(struct object *object, uint8_t animation)
{
	queue_sound(SOUND_HIT);
	object->x_speed = 0;
	object->y_speed = 0;
	object->animation = animation;
	object->action_step++;
}

/* The hit sound, stopped, the flinch animation from behind. */
void enemy_flinch_from_behind_start(struct object *object)
{
	enemy_flinch_start(object, ANIMATION_RESTART | 11);
}

/* Once its animation has ended: back in the hit checks with its hit box, thinking. */
void enemy_back_to_thinking_after_animation(struct object *object)
{
	if (!(object->animation_flags & ANIMATION_ENDED))
		return;
	object->flags = OBJECT_SHOWN | OBJECT_HITTABLE;
	take_hit_box(object, object->hit_box);
	object->state = ENEMY_THINK;
	object->timer = 0;
}

/* The reaction to a player's third move from the front: a hit sound and its flinch, then back to
   thinking. */
void enemy_flinch_from_third_move(struct object *object, uint8_t step)
{
	switch (step)
	{
	case ENEMY_FLINCH_HARD_START:
		enemy_flinch_from_third_move_start(object);
		return;
	case ENEMY_BACK_TO_THINKING_AFTER_ANIMATION:
		enemy_back_to_thinking_after_animation(object);
		return;
	}
	unreachable();
}

/* Plays the hit sound, stops the enemy and starts its flinch from a third move. */
void enemy_flinch_from_third_move_start(struct object *object)
{
	enemy_flinch_start(object, ANIMATION_RESTART | 10);
}

/* The reaction to a player's first move from the front: a hit sound and its flinch, then back to
   thinking. */
void enemy_flinch_from_first_move(struct object *object, uint8_t step)
{
	switch (step)
	{
	case ENEMY_FLINCH_START:
		enemy_flinch_from_first_move_start(object);
		return;
	case ENEMY_BACK_TO_THINKING_AFTER_ANIMATION:
		enemy_back_to_thinking_after_animation(object);
		return;
	}
	unreachable();
}

/* Plays the hit sound, stops the enemy and starts its flinch from a first move. */
void enemy_flinch_from_first_move_start(struct object *object)
{
	enemy_flinch_start(object, ANIMATION_RESTART | 9);
}

/* Reaction 2: knocked down forward, flying the way it faces; on landing it dies or lies to get up. */
void enemy_knocked_forward(struct object *object, uint8_t step)
{
	switch (step)
	{
	case ENEMY_KNOCKED_FORWARD_START:
		enemy_knocked_forward_start(object);
		break;
	case ENEMY_KNOCKED_FALL:
		enemy_knocked_fall(object);
		break;
	}
	stop_beyond_screen_edge(object);
}

/* The hit throws the enemy by its x speed taken along the way it faces (backward for a negative one), and
   up when it is under 32 pixels above its floor. */
static void enemy_thrown_by_hit(struct object *object)
{
	object->y_speed = 0;
	uint16_t height_above_floor = object->z - object->floor_z;
	if (height_above_floor < 32)
		object->z_speed = PIXELS(2);
	if (object->attributes & OBJECT_FACES_LEFT)
		object->x_speed = -object->x_speed;
	object->action_step++;
}

/* The hit sound, the knocked-down animation, 2 pixels a frame the way it faces, thrown up when near its
   floor. */
void enemy_knocked_forward_start(struct object *object)
{
	queue_sound(SOUND_HIT);
	object->animation = ANIMATION_RESTART | 14;
	object->x_speed = PIXELS(2);
	enemy_thrown_by_hit(object);
}

/* Drops an enemy that something has stopped in the air, with the animation of its class or, with none, the
   plain one. */
static void enemy_drop_when_stopped(struct object *object, uint8_t animation, uint8_t plain_animation)
{
	if (object->x_speed != 0)
		return;
	if (object->enemy_class != ENEMY_CLASS_NONE)
		object->animation = animation;
	else
		object->animation = plain_animation;
	object->action = ENEMY_DROP;
	object->action_step = 0;
}

/* Falls with gravity; landed, it dies or lies to get up; stopped by a wall in the air, it drops. */
void enemy_knocked_fall(struct object *object)
{
	object->z_speed -= PIXELS(1) / 8;
	if (land_if_falling(object))
	{
		object->x_speed = 0;
		object->y_speed = 0;
		enemy_die_or_get_up(object);
		return;
	}
	enemy_drop_when_stopped(object, ANIMATION_RESTART | 21, ANIMATION_RESTART | 5);
}

/* With no life left, dies; otherwise lies 32 frames and gets up. */
void enemy_die_or_get_up(struct object *object)
{
	if (object->vitality != 0)
	{
		object->action = ENEMY_GET_UP;
		object->action_step = 0;
		object->timer = 32;
		return;
	}
	object->action = ENEMY_DIE;
	object->action_step = 0;
}

/* Reaction 3: knocked down backward; on landing it lies on its back, then dies or gets up. */
void enemy_knocked_back(struct object *object, uint8_t step)
{
	switch (step)
	{
	case ENEMY_KNOCKED_BACK_START:
		enemy_knocked_back_start(object);
		break;
	case ENEMY_KNOCKED_BACK_FALL:
		enemy_knocked_back_fall(object);
		break;
	case ENEMY_LIE_THEN_GET_UP:
		enemy_lie_then_get_up(object);
		break;
	}
	stop_beyond_screen_edge(object);
}

/* The hit sound, the knocked-back animation, 2 pixels a frame backward, thrown up when near its floor. */
void enemy_knocked_back_start(struct object *object)
{
	queue_sound(SOUND_HIT);
	object->animation = ANIMATION_RESTART | 12;
	object->x_speed = -PIXELS(2);
	enemy_thrown_by_hit(object);
}

/* Falls with gravity; landed on its back, it dies with no life left or lies 4 frames; stopped by a wall
   in the air, it drops. */
void enemy_knocked_back_fall(struct object *object)
{
	object->z_speed -= PIXELS(1) / 8;
	if (land_if_falling(object))
	{
		object->x_speed = 0;
		object->y_speed = 0;
		object->animation = ANIMATION_RESTART | 13;
		if (object->vitality != 0)
		{
			object->timer = 4;
			object->action_step++;
			return;
		}
		object->action = ENEMY_DIE;
		object->action_step = 0;
		return;
	}
	enemy_drop_when_stopped(object, ANIMATION_RESTART | 22, ANIMATION_RESTART | 4);
}

/* Lies until its timer runs out, then gets up after 16 frames more. */
void enemy_lie_then_get_up(struct object *object)
{
	if (--object->timer == 0)
	{
		object->timer = 16;
		object->action = ENEMY_GET_UP;
		object->action_step = 0;
	}
}

/* Reaction 4: lies until its timer runs out, gets up, and thinks again. */
void enemy_get_up(struct object *object, uint8_t step)
{
	switch (step)
	{
	case ENEMY_GET_UP_START:
		enemy_get_up_start(object);
		return;
	case ENEMY_BACK_TO_THINKING_AFTER_ANIMATION:
		enemy_back_to_thinking_after_animation(object);
		return;
	}
	unreachable();
}

/* Lies until its timer runs out, then the getting-up animation. */
void enemy_get_up_start(struct object *object)
{
	if (--object->timer == 0)
	{
		object->animation = ANIMATION_RESTART | 15;
		object->action_step++;
	}
}

/* Reaction 5: lies blinking, then is gone, defeated. */
bool enemy_die(struct object *object, uint8_t step)
{
	switch (step)
	{
	case 0:
		enemy_die_start(object);
		return false;
	case ENEMY_DIE_BLINK:
		return enemy_die_blink(object);
	}
	return false;
}

/* Starts the dying animation, unless one particular animation is already playing, lets the enemy be hurt
   again and gives it 32 frames to go. */
void enemy_die_start(struct object *object)
{
	if (object->animation != 14)
		object->animation = ANIMATION_RESTART | 8;
	object->flags &= ~OBJECT_INVULNERABLE;
	object->timer = 32;
	object->action_step++;
}

/* Blinks in its last 16 frames, then is removed and marked defeated, and its handler stops there. */
bool enemy_die_blink(struct object *object)
{
	if (object->timer < 16)
		blink(object);
	if (--object->timer != 0)
		return false;
	object->flags = OBJECT_FREE;
	enemy_mark_defeated(object);
	return true;
}

/* Reaction 6: drops to its floor, then dies or lies to get up. */
void enemy_drop(struct object *object, uint8_t step)
{
	switch (step)
	{
	case 0:
		break;
	}
	enemy_drop_fall(object);
}

/* Falls with a lighter pull than the knock-downs' (16 a frame against 32); landed, it dies or lies to
   get up. */
void enemy_drop_fall(struct object *object)
{
	object->z_speed -= PIXELS(1) / 16;
	if (land_if_falling(object))
		enemy_die_or_get_up(object);
}

/* Reaction 7: sent flying the way it faces, nudged up when it hits a wall, then dies or lies to get up. */
void enemy_sent_flying(struct object *object, uint8_t step)
{
	switch (step)
	{
	case ENEMY_SENT_FLYING_START:
		enemy_sent_flying_start(object);
		break;
	case ENEMY_SENT_FLYING_STEP:
		enemy_sent_flying_step(object);
		break;
	case ENEMY_SPIN_LAND:
		enemy_spin_land(object);
		break;
	}
	stop_beyond_screen_edge(object);
}

/* The hit sound, the flying animation, 2 pixels a frame the way it faces for 32 frames, its speed kept. */
void enemy_sent_flying_start(struct object *object)
{
	object->timer = 32;
	queue_sound(SOUND_HIT);
	object->animation = ANIMATION_RESTART | 24;
	object->x_speed = PIXELS(2);
	object->y_speed = 0;
	if (object->attributes & OBJECT_FACES_LEFT)
		object->x_speed = -object->x_speed;
	object->enemy_sent_flying.flight_x_speed = object->x_speed;
	object->action_step++;
}

/* Flies with gravity for its 32 frames; when a step stops it, it is lifted a pixel and keeps its speed. */
void enemy_sent_flying_step(struct object *object)
{
	if (--object->timer == 0)
		object->action_step++;
	object->z_speed -= PIXELS(1) / 8;
	land_if_falling(object);
	if ((object->blocked & BLOCKED_BY_WALL) && !(object->blocked & BLOCKED_EVERYWHERE))
	{
		object->z++;
		object->x_speed = object->enemy_sent_flying.flight_x_speed;
	}
}

/* The hit throws the enemy 4 pixels a frame along the way it faces or backward, and up. */
static void enemy_thrown_far(struct object *object, uint8_t animation, int16_t x_speed)
{
	object->x_speed = object->attributes & OBJECT_FACES_LEFT ? -x_speed : x_speed;
	object->z_speed = PIXELS(5) + PIXELS(random_byte() & 2);
	object->animation = animation;
	queue_sound(SOUND_HIT);
	object->y_speed = 0;
	object->action_step++;
}

/* Knocked far forward, flying the way it faces; on landing it dies or lies to get up. */
void enemy_knocked_forward_far(struct object *object, uint8_t step)
{
	switch (step)
	{
	case ENEMY_KNOCKED_FORWARD_START:
		enemy_thrown_far(object, ANIMATION_RESTART | 14, PIXELS(4));
		break;
	case ENEMY_KNOCKED_FALL:
		enemy_knocked_fall(object);
		break;
	}
}

/* Knocked far backward; on landing it lies on its back, then dies or gets up. */
void enemy_knocked_back_far(struct object *object, uint8_t step)
{
	switch (step)
	{
	case ENEMY_KNOCKED_BACK_START:
		enemy_thrown_far(object, ANIMATION_RESTART | 12, -PIXELS(4));
		break;
	case ENEMY_KNOCKED_BACK_FALL:
		enemy_knocked_back_fall(object);
		break;
	case ENEMY_LIE_THEN_GET_UP:
		enemy_lie_then_get_up(object);
		break;
	}
}
