/**
 *    Name:        objects/fireman_goon.c
 *    Description: stage 1's goon dressed as a fireman, which throws, and what it throws
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    01-01-2027
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (Konami, 1991), decompiled into C by tools/decompile.py with the names of
 *    symbols.txt.
 */
#include "game.h"

/* Runs the fireman goon of stage 1, who throws things: his entrance, then the enemies' shared fight. */
void fireman_goon_update(struct object *object, uint8_t state)
{
	switch (state)
	{
	case FIREMAN_GOON_SETUP:
		fireman_goon_setup(object);
		break;
	case FIREMAN_GOON_ENTRANCE_STEPS:
		fireman_goon_entrance_steps(object);
		break;
	case ENEMY_THINK:
		enemy_think(object);
		break;
	case ENEMY_ACT:
		enemy_attack(object);
		break;
	case ENEMY_HURT:
		enemy_hurt(object);
		break;
	case ENEMY_CLIMB:
		enemy_climb(object);
		break;
	}
	enemy_check_hit(object);
	enemy_remove_off_screen(object);
}

/* The fireman goon throws at his target, by the step of this action. */
void fireman_goon_throw_update(struct object *object, uint8_t step)
{
	switch (step)
	{
	case FIREMAN_GOON_THROW_WIND_UP:
		fireman_goon_throw_wind_up(object);
		return;
	case FIREMAN_GOON_THROW:
		fireman_goon_throw(object);
		return;
	case FIREMAN_GOON_THROW_END:
		fireman_goon_throw_end(object);
		return;
	}
	unreachable();
}

/* Runs what the fireman goon throws, gone when its animation ends. */
void fireman_goon_missile_update(struct object *object, uint8_t state)
{
	switch (state)
	{
	case FIREMAN_GOON_MISSILE_START:
		fireman_goon_missile_start(object);
		return;
	case FIREMAN_GOON_MISSILE_FLY:
		fireman_goon_missile_fly(object);
		return;
	case FIREMAN_GOON_MISSILE_SPENT:
		fireman_goon_missile_spent(object);
		return;
	case FIREMAN_GOON_MISSILE_END:
		fireman_goon_missile_end(object);
		return;
	}
	unreachable();
}

/* Sets up the hidden firefighter goon, out of play: its x and facing, its wait and its throws by its
   parameter. */
void fireman_goon_setup(struct object *object)
{
	start_object_from_setup(object, fireman_goon_object_setup);
	object->y += 2;
	object->floor_z = 0;
	object->attributes = (object->attributes & ~OBJECT_PRIORITY) | OBJECT_PRIORITY_2;
	object->entrance_pending = 0xFF;
	object->flags = OBJECT_HIDDEN;
	object->enemy_class = -1;
	object->fireman_goon.vanishes = 1;
	object->behaviour = fireman_goon_setup_enemy_behaviour;
	object->retarget_time = 16;
	const struct fireman_goon_start *fireman_goon_start = &fireman_goon_starts[object->parameter];
	object->fireman_goon.start_x = fireman_goon_start->x;
	if (object->fireman_goon.start_x >= 256)
		object->attributes |= OBJECT_FACES_LEFT;
	else
		object->attributes &= ~OBJECT_FACES_LEFT;
	object->timer = fireman_goon_start->wait;
	object->fireman_goon.throw_count = fireman_goon_start->throws;
	object->parameter = 0;
	object->state++;
}

/* Runs the firefighter goon's entrance, one step at a time. */
void fireman_goon_entrance_steps(struct object *object)
{
	switch (object->action_step)
	{
	case FIREMAN_GOON_WAIT_CAMERA:
		fireman_goon_wait_camera(object);
		return;
	case FIREMAN_GOON_WALK_OUT:
		fireman_goon_walk_out(object);
		return;
	case FIREMAN_GOON_FIND_FLOOR:
		fireman_goon_find_floor(object);
		return;
	case FIREMAN_GOON_LAND:
		fireman_goon_land(object);
		return;
	}
}

/* Waits for the camera to reach 976, then shows the firefighter goon in play facing the nearest player. */
void fireman_goon_wait_camera(struct object *object)
{
	if (game.camera_x < 976)
		return;
	object->flags = OBJECT_SHOWN;
	object->entrance_pending = 0;
	enemy_look_at_target(object, enemy_target_nearest_player(object));
	object->animation = ANIMATION_RESTART | 6;
	object->action_step++;
}

/* After its wait, walks out diagonally. */
void fireman_goon_walk_out(struct object *object)
{
	if (--object->timer != 0)
		return;
	object->enemy_class = ENEMY_CLASS_NONE;
	set_speeds_from_direction(object, (TURN * 7) / 8, WALK_HALF_PIXELS(4));
	object->attributes = (object->attributes & ~OBJECT_PRIORITY) | OBJECT_PRIORITY_1;
	object->animation = ANIMATION_RESTART | 2;
	object->action_step++;
}

/* Walks until there is floor under it. */
void fireman_goon_find_floor(struct object *object)
{
	if (!(floor_at_offset(object, 0) & 0x80))
		object->action_step++;
}

/* Lands on the floor and starts fighting. */
void fireman_goon_land(struct object *object)
{
	if (!apply_gravity(object))
		return;
	object->flags = OBJECT_SHOWN | OBJECT_HITTABLE;
	object->x_speed = 0;
	object->y_speed = 0;
	object->state = ENEMY_THINK;
	object->timer = 0;
}

/* Starts the throwing animation. */
void fireman_goon_throw_wind_up(struct object *object)
{
	object->animation = ANIMATION_RESTART | 16;
	object->action_step++;
}

/* When the animation ends, throws with its sound: always from difficulty 3, else three times out of
   four. */
void fireman_goon_throw(struct object *object)
{
	if (!(object->animation_flags & ANIMATION_ENDED))
		return;
	if (game.difficulty >= 3)
	{
		if (!fireman_goon_put_in_missile(object))
		{
			fireman_goon_throw_end(object);
			return;
		}
	}
	else if (!(--object->fireman_goon.throw_count & 3) || !fireman_goon_put_in_missile(object))
	{
		fireman_goon_throw_end(object);
		return;
	}
	object->action_step++;
	queue_sound(SOUND_FIRE_THROWN);
}

/* Ends the throw and goes back to the fight. */
void fireman_goon_throw_end(struct object *object)
{
	object->animation = ANIMATION_RESTART | 1;
	object->state = ENEMY_THINK;
	object->timer = 0;
}

/* Puts in what the firefighter goon throws, and gives the goon its parent's sprite priority. */
bool fireman_goon_put_in_missile(struct object *object)
{
	struct object *missile = spawn_list_2_child(object, fireman_goon_put_in_missile_child);

	/* (one of the stage's list was put in by no one) */
	object->attributes &= ~OBJECT_PRIORITY;
	if (object->parent != NULL)
		object->attributes |= object->parent->attributes & OBJECT_PRIORITY;
	return missile != NULL;
}

/* Sets up the thrown thing at its thrower's priority. */
void fireman_goon_missile_start(struct object *object)
{
	start_object_from_setup(object, fireman_goon_missile_setup);
	object->flags = OBJECT_SHOWN;
	uint8_t priority_bits = object->parent->attributes & (OBJECT_PRIORITY | 0x40);
	object->attributes = (object->attributes & ~(OBJECT_FACES_LEFT | OBJECT_PRIORITY)) | priority_bits;
	object->state++;
}

/* At its animation's mark, starts hitting. */
void fireman_goon_missile_fly(struct object *object)
{
	if (object->animation_flags & ANIMATION_MARK)
	{
		object->flags = OBJECT_SHOWN | OBJECT_HITTABLE;
		object->state++;
	}
}

/* Stops hitting and waits for its animation's end. */
void fireman_goon_missile_spent(struct object *object)
{
	object->flags = OBJECT_SHOWN;
	object->state++;
	fireman_goon_missile_end(object);
}

/* Goes away when its animation ends. */
void fireman_goon_missile_end(struct object *object)
{
	if (object->animation_flags & ANIMATION_ENDED)
		object->flags = OBJECT_FREE;
}
