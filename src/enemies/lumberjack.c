/**
 *    Name:        enemies/lumberjack.c
 *    Description: stage 5's lumberjack and its axe
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    01-01-2027
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (Konami, 1991), decompiled into C by tools/decompile.py with the names of
 *    symbols.txt.
 */
#include "game.h"

/* Runs a lumberjack (stage 5) by its step: its setup, its jump in, then the shared enemy steps; checks
   its hits and removes it off screen. */
void lumberjack_update(struct object *object, uint8_t state)
{
	switch (state)
	{
	case LUMBERJACK_SETUP:
		lumberjack_setup(object);
		break;
	case LUMBERJACK_JUMP_IN:
		lumberjack_jump_in(object);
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

/* The lumberjack's attack, by its step: swings of the axe, then a pause. */
void lumberjack_axe_action(struct object *object, uint8_t step)
{
	switch (step)
	{
	case LUMBERJACK_AXE_START:
		lumberjack_axe_start(object);
		return;
	case LUMBERJACK_AXE_SWING:
		lumberjack_axe_swing(object);
		return;
	case LUMBERJACK_AXE_RECOVER:
		lumberjack_axe_recover(object);
		return;
	case ENEMY_END_ACTION_WITH_ANIMATION:
		enemy_end_action_with_animation(object);
		return;
	case LUMBERJACK_AXE_REST:
		lumberjack_axe_rest(object);
		return;
	case LUMBERJACK_AXE_PAUSE:
		lumberjack_axe_pause(object);
		return;
	case LUMBERJACK_AXE_WAIT:
		lumberjack_axe_wait(object);
		return;
	}
	unreachable();
}

/* Sets the lumberjack up with its behaviour lumberjack_behaviour, turned to its player: with a parameter
   of 0 it joins the fight at once, another jumps in first. */
void lumberjack_setup(struct object *object)
{
	start_object_from_setup(object, lumberjack_object_setup);
	enemy_look_at_target(object, enemy_target_nearest_player(object));
	object->lumberjack.vanishes = 1;
	object->behaviour = lumberjack_behaviour;
	if (enemy_start_fighting(object))
		return;
	object->flags = OBJECT_SHOWN;
	object->attributes = (object->attributes & ~OBJECT_PRIORITY) | OBJECT_PRIORITY_2;
	object->state++;
}

/* The lumberjack's way in, by its action_step: a walk, then a jump down into the stage. */
void lumberjack_jump_in(struct object *object)
{
	switch (object->action_step)
	{
	case LUMBERJACK_WALK_IN:
		lumberjack_walk_in(object);
		return;
	case LUMBERJACK_JUMP_DOWN:
		lumberjack_jump_down(object);
		return;
	case LUMBERJACK_LAND:
		lumberjack_land(object);
		return;
	}
}

/* Walks the lumberjack in toward its player for 96 frames. */
void lumberjack_walk_in(struct object *object)
{
	object->x_speed = PIXELS(1);
	object->timer = 96;
	object->action_step++;
	face_target(object);
	if (object->attributes & OBJECT_FACES_LEFT)
		object->x_speed = -object->x_speed;
}

/* When the walk is over, jumps the lumberjack down toward the front. */
void lumberjack_jump_down(struct object *object)
{
	if (--object->timer == 0)
	{
		object->x_speed = 0;
		object->y_speed = -PIXELS(1) / 2;
		object->z_speed = PIXELS(4);
		object->timer = 16;
		object->action_step++;
	}
}

/* Pulls the lumberjack down until it lands, then makes it hittable and lets it fight. */
void lumberjack_land(struct object *object)
{
	object->z_speed -= PIXELS(3) / 16;
	if (!land_if_falling(object))
	{
		if (--object->timer == 0)
			object->attributes = (object->attributes & ~OBJECT_PRIORITY) | OBJECT_PRIORITY_1;
		return;
	}
	object->parameter = 0;
	object->flags = OBJECT_SHOWN | OBJECT_HITTABLE;
	object->state = ENEMY_THINK;
	object->timer = 0;
}

/* Starts the lumberjack's swing with its sound, turned to its player. */
void lumberjack_axe_start(struct object *object)
{
	object->animation = ANIMATION_RESTART | 16;
	object->action_step++;
	queue_sound(SOUND_SWING);
	face_target(object);
}

/* On the swing's marked frame gives it the axe's hit box with the sound; every other swing goes on to
   the pause. */
void lumberjack_axe_swing(struct object *object)
{
	if (!(object->animation_flags & ANIMATION_MARK))
		return;
	object->action_step++;
	queue_sound(SOUND_SWING);
	take_hit_box(object, lumberjack_axe_swing_box);
	if (--object->lumberjack.swings & 1)
		object->action_step = LUMBERJACK_AXE_REST;
}

/* Gives the lumberjack back its plain hit box and ends the action when the swing ends. */
void lumberjack_axe_recover(struct object *object)
{
	take_hit_box(object, lumberjack_body_box);
	object->action_step++;
	enemy_end_action_with_animation(object);
}

/* Ends the enemy's action when its animation ends (shared by many enemies' attacks). */
void enemy_end_action_with_animation(struct object *object)
{
	if (!(object->animation_flags & ANIMATION_ENDED))
		return;
	object->state = ENEMY_THINK;
	object->timer = 0;
}

/* Gives the lumberjack back its plain hit box and goes on to its pause. */
void lumberjack_axe_rest(struct object *object)
{
	take_hit_box(object, lumberjack_body_box);
	object->action_step++;
	lumberjack_axe_pause(object);
}

/* When the swing ends, starts the pause animation for as many times as lumberjack_pause_loops_by_players
   gives. */
void lumberjack_axe_pause(struct object *object)
{
	if (object->animation_flags & ANIMATION_ENDED)
	{
		object->animation = ANIMATION_RESTART | 6;
		object->lumberjack.pause_loops = lumberjack_pause_loops_by_players[game.player_count];
		object->action_step++;
	}
}

/* Counts the pause's loops down and ends the action. */
void lumberjack_axe_wait(struct object *object)
{
	if (object->animation_flags & ANIMATION_ENDED)
	{
		if (--object->lumberjack.pause_loops == 0)
		{
			object->state = ENEMY_THINK;
			object->timer = 0;
		}
	}
}
