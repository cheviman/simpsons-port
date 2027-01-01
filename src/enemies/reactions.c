/**
 *    Name:        enemies/reactions.c
 *    Description: the enemies' shared reactions: spun away, defeated and knocked into the distance, fallen into a pit
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    01-01-2027
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (Konami, 1991), decompiled into C by tools/decompile.py with the names of
 *    symbols.txt.
 */
#include "game.h"

/* Lets the spinning enemy fall; once it lands it stops and lies down (it gets up, or dies with no
   vitality left). */
void enemy_spin_land(struct object *object)
{
	object->z_speed -= PIXELS(1) / 8;
	if (!land_if_falling(object))
		return;
	object->x_speed = 0;
	object->y_speed = 0;
	enemy_die_or_get_up(object);
}

/* The enemy hit from the front by a certain kind of attack spins away backwards, step by step, stopped
   by the screen's edges. */
void enemy_spin_backward(struct object *object, uint8_t step)
{
	switch (step)
	{
	case ENEMY_SPIN_BACKWARD_START:
		enemy_spin_backward_start(object);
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

/* Starts the backward spin: the hit's sound, the spin animation, x speed 2 backwards (kept to start it
   again after a wall) and a time of 32 frames. */
void enemy_spin_backward_start(struct object *object)
{
	object->timer = 32;
	queue_sound(SOUND_HIT);
	object->animation = ANIMATION_RESTART | 23;
	object->x_speed = -PIXELS(2);
	object->y_speed = 0;
	if (object->attributes & OBJECT_FACES_LEFT)
		object->x_speed = -object->x_speed;
	object->enemy_spin.spin_x_speed = object->x_speed;
	object->action_step++;
}

/* The enemy defeated from behind is knocked forwards and away, by its step. */
bool enemy_defeated_forward(struct object *object, uint8_t step)
{
	switch (step)
	{
	case 0:
		enemy_defeated_forward_start(object);
		return false;
	case 1:
		enemy_defeated_fly(object);
		return false;
	case ENEMY_DEFEATED_SHRINK:
		return enemy_defeated_shrink(object);
	}
	return false;
}

/* Starts the forward knock: the enemy's falling animation and a push of half a pixel a frame forwards. */
void enemy_defeated_forward_start(struct object *object)
{
	object->animation = ANIMATION_RESTART | 14;
	object->x_speed = PIXELS(1) / 2;
	enemy_defeated_launch(object);
}

/* Launches the defeated enemy, no longer hittable, with its hit sound: up at 2 pixels a frame and toward
   the back at 1, or toward the front and for less time when it is less than 160 pixels up from the
   camera's y. */
void enemy_defeated_launch(struct object *object)
{
	object->flags = OBJECT_SHOWN | OBJECT_IN_AIR;
	queue_sound(SOUND_HIT);
	object->z_speed = PIXELS(2);
	object->y_speed = PIXELS(1);
	object->timer = 104;
	uint16_t screen_y = object->y - game.camera_y;
	if (screen_y < 160)
	{
		object->timer = 72;
		object->y_speed = -object->y_speed;
	}
	if (object->attributes & OBJECT_FACES_LEFT)
		object->x_speed = -object->x_speed;
	object->action_step++;
}

/* Flies the defeated enemy: when it lands it blinks out; when it is over a place with no floor it starts
   going into the distance, without its shadow, drawn further back when its y speed is not negative. */
void enemy_defeated_fly(struct object *object)
{
	object->z_speed -= PIXELS(1) / 8;
	if (land_if_falling(object))
	{
		object->x_speed = 0;
		object->y_speed = 0;
		object->action = ENEMY_DIE;
		object->action_step = 0;
		return;
	}
	if (!(floor_at_offset(object, 0) & 0x80))
		return;
	if (object->y_speed >= 0)
		object->attributes = (object->attributes & ~OBJECT_PRIORITY) | OBJECT_PRIORITY_2;
	object->flags = OBJECT_SHOWN;
	object->zoom_x = NORMAL_SIZE;
	object->zoom_y = NORMAL_SIZE;
	object->action_step++;
}

/* Lets the defeated enemy fall into the distance, smaller each frame for its last 23 frames, with the
   falling sound at 64; at the end it is gone and its points scored. */
bool enemy_defeated_shrink(struct object *object)
{
	int16_t falling_z_speed = object->z_speed - PIXELS(1) / 8;

	if (falling_z_speed >= -PIXELS(4))
		object->z_speed = falling_z_speed;
	if (--object->timer == 0)
	{
		object->flags = OBJECT_FREE;
		enemy_mark_defeated(object);
		return true;
	}
	if (object->timer < 24)
	{
		object->y_speed = 0;
		object->flags = OBJECT_SHOWN | OBJECT_ZOOMED;
		object->zoom_x++;
		object->zoom_y = object->zoom_x;
	}
	if (object->timer == 64)
		queue_sound(SOUND_FALL);
	return false;
}

/* The enemy defeated from the front is knocked backwards and away, by its step. */
bool enemy_defeated_backward(struct object *object, uint8_t step)
{
	switch (step)
	{
	case 0:
		enemy_defeated_backward_start(object);
		return false;
	case 1:
		enemy_defeated_fly(object);
		return false;
	case ENEMY_DEFEATED_SHRINK:
		return enemy_defeated_shrink(object);
	}
	return false;
}

/* Starts the backward knock: the enemy's falling animation and a push of half a pixel a frame backwards. */
void enemy_defeated_backward_start(struct object *object)
{
	object->animation = ANIMATION_RESTART | 12;
	object->x_speed = -PIXELS(1) / 2;
	enemy_defeated_launch(object);
}

/* The enemy over a place with no floor falls into the pit, by its step. */
bool enemy_pit(struct object *object, uint8_t step)
{
	switch (step)
	{
	case 0:
		enemy_pit_start(object);
		return false;
	case ENEMY_PIT_FALL:
		return enemy_pit_fall(object);
	}
	return false;
}

/* Starts the fall into the pit: no vitality left, a time of 64 frames. */
void enemy_pit_start(struct object *object)
{
	object->timer = 64;
	object->vitality = 0;
	object->action_step++;
}

/* Drops the enemy into the pit, with the falling sound, drawn further back once below the floor; at the
   end it is gone and its points scored. */
bool enemy_pit_fall(struct object *object)
{
	if (--object->timer == 0)
	{
		object->flags = OBJECT_FREE;
		enemy_mark_defeated(object);
		return true;
	}
	if (object->timer == 56)
		queue_sound(SOUND_FALL);
	int16_t falling_z_speed = object->z_speed - PIXELS(1) / 4;
	if (falling_z_speed >= -PIXELS(4))
		object->z_speed = falling_z_speed;
	if (object->z < 0)
		object->attributes = (object->attributes & ~OBJECT_PRIORITY) | OBJECT_PRIORITY_2;
	return false;
}
