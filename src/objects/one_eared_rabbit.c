/**
 *    Name:        objects/one_eared_rabbit.c
 *    Description: Krustyland's rabbit with one ear, let out by the doors
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    01-01-2027
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (Konami, 1991), decompiled into C by tools/decompile.py with the names of
 *    symbols.txt.
 */
#include "game.h"

/* Runs the one-eared rabbit enemy of Krustyland: its walk out of a door, then the enemies' shared fight. */
void one_eared_rabbit_update(struct object *object, uint8_t state)
{
	switch (state)
	{
	case ONE_EARED_RABBIT_START:
		one_eared_rabbit_start(object);
		break;
	case ONE_EARED_RABBIT_ENTRANCE_STEPS:
		one_eared_rabbit_entrance_steps(object);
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

/* The one-eared rabbit strikes, by the step of this action. */
void one_eared_rabbit_strike_update(struct object *object, uint8_t step)
{
	switch (step)
	{
	case ONE_EARED_RABBIT_STRIKE_SWING:
		one_eared_rabbit_strike_swing(object);
		return;
	case ONE_EARED_RABBIT_STRIKE_HIT:
		one_eared_rabbit_strike_hit(object);
		return;
	case ONE_EARED_RABBIT_STRIKE_RECOVER:
		one_eared_rabbit_strike_recover(object);
		return;
	case ONE_EARED_RABBIT_STRIKE_END:
		one_eared_rabbit_strike_end(object);
		return;
	}
	unreachable();
}

/* The one-eared rabbit steps toward its target, by the step of this action. */
void one_eared_rabbit_step_forward_update(struct object *object, uint8_t step)
{
	switch (step)
	{
	case ONE_EARED_RABBIT_STEP_FORWARD:
		one_eared_rabbit_step_forward(object);
		return;
	case ONE_EARED_RABBIT_STEP_FORWARD_END:
		enemy_end_action_with_time(object);
		return;
	}
	unreachable();
}

/* Sets up the one-eared rabbit: with a zero parameter it fights at once, otherwise it walks out of a
   door first. */
void one_eared_rabbit_start(struct object *object)
{
	start_object_from_setup(object, one_eared_rabbit_setup);
	object->one_eared_rabbit.vanishes = 1;
	object->behaviour = one_eared_rabbit_behaviour;
	if (enemy_start_fighting(object))
		return;
	object->flags = OBJECT_SHOWN;
	object->attributes = OBJECT_PRIORITY_2;
	object->state++;
}

/* Runs the one-eared rabbit's walk out of the door, one step at a time. */
void one_eared_rabbit_entrance_steps(struct object *object)
{
	switch (object->action_step)
	{
	case ONE_EARED_RABBIT_ENTRANCE_SHOW:
		one_eared_rabbit_entrance_show(object);
		return;
	case ONE_EARED_RABBIT_ENTRANCE_NEXT:
		one_eared_rabbit_entrance_next(object);
		return;
	case ONE_EARED_RABBIT_ENTRANCE_WAIT:
		one_eared_rabbit_entrance_wait(object);
		return;
	case ONE_EARED_RABBIT_ENTRANCE_WALK:
		one_eared_rabbit_entrance_walk(object);
		return;
	case ONE_EARED_RABBIT_ENTRANCE_REACH_FLOOR:
		one_eared_rabbit_entrance_reach_floor(object);
		return;
	}
}

/* Shows the enemy in the doorway. */
void one_eared_rabbit_entrance_show(struct object *object)
{
	object->timer = 64;
	object->z = 4;
	object->animation = ANIMATION_RESTART | 6;
	object->floor_z = 0;
	object->parameter = 0;
	object->action_step++;
}

/* Goes on to the next substep. */
void one_eared_rabbit_entrance_next(struct object *object)
{
	object->action_step++;
}

/* Waits 64 frames in the doorway. */
void one_eared_rabbit_entrance_wait(struct object *object)
{
	if (--object->timer == 0)
	{
		object->timer = 32;
		object->action_step++;
	}
}

/* After 32 frames more, walks out. */
void one_eared_rabbit_entrance_walk(struct object *object)
{
	if (--object->timer == 0)
	{
		object->y_speed = -PIXELS(1);
		object->animation = ANIMATION_RESTART | 1;
		object->action_step++;
	}
}

/* Walks until there is floor under it, then fights. */
void one_eared_rabbit_entrance_reach_floor(struct object *object)
{
	if (!(floor_at_offset(object, 0) & 0x80))
	{
		object->flags = OBJECT_SHOWN | OBJECT_HITTABLE;
		object->state = ENEMY_THINK;
	}
}

/* Steps toward its target for 32 frames. */
void one_eared_rabbit_step_forward(struct object *object)
{
	object->animation = ANIMATION_RESTART | 7;
	face_target(object);
	object->timer = 32;
	object->x_speed = PIXELS(1) / 2;
	if (object->attributes & OBJECT_FACES_LEFT)
		object->x_speed = -object->x_speed;
	object->action_step++;
}

/* Starts its strike facing the target. */
void one_eared_rabbit_strike_swing(struct object *object)
{
	object->animation = ANIMATION_RESTART | 16;
	face_target(object);
	object->action_step++;
}

/* At the strike's mark, puts out its hit box. */
void one_eared_rabbit_strike_hit(struct object *object)
{
	if (!(object->animation_flags & ANIMATION_MARK))
		return;
	take_hit_box(object, one_eared_rabbit_strike_hit_box);
	object->action_step++;
}

/* Takes its body's hit box back and waits for the animation's end. */
void one_eared_rabbit_strike_recover(struct object *object)
{
	take_hit_box(object, one_eared_rabbit_body_box);
	object->action_step++;
	one_eared_rabbit_strike_end(object);
}

/* When the animation ends, goes back to the fight. */
void one_eared_rabbit_strike_end(struct object *object)
{
	if (object->animation_flags & ANIMATION_ENDED)
	{
		object->state = ENEMY_THINK;
		object->timer = 0;
	}
}
