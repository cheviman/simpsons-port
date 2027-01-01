/**
 *    Name:        enemies/grabbing_zombie.c
 *    Description: stage 3's zombie that takes hold of the players
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    01-01-2027
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (Konami, 1991), decompiled into C by tools/decompile.py with the names of
 *    symbols.txt.
 */
#include "game.h"

/* Runs a zombie that comes out of the ground and takes hold of the players (stage 3) by its step; checks
   its hits and removes it off screen. */
void grabbing_zombie_update(struct object *object, uint8_t state)
{
	switch (state)
	{
	case GRABBING_ZOMBIE_SETUP:
		grabbing_zombie_setup(object);
		break;
	case GRABBING_ZOMBIE_COME_OUT:
		grabbing_zombie_come_out(object);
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

/* The grabbing zombie's grab, by its step: it walks at its player, takes hold of the player and holds on
   until shaken off. */
void zombie_grab_action(struct object *object, uint8_t step)
{
	switch (step)
	{
	case ZOMBIE_GRAB_START:
		enemy_start_grab(object);
		return;
	case ZOMBIE_GRAB_REACH:
		zombie_grab_reach(object);
		return;
	case ZOMBIE_GRAB_HOLD:
		zombie_grab_hold(object);
		return;
	case ZOMBIE_GRAB_HOLD_LOOP:
		zombie_grab_hold_loop(object);
		return;
	}
	unreachable();
}

/* An enemy without a way of coming in of its own is ready to fight from the start. True if it is so. */
bool enemy_start_fighting(struct object *object)
{
	object->retarget_time = 16;
	if (object->parameter == 0)
	{
		object->parameter = 0;
		object->state = ENEMY_THINK;
		return true;
	}
	return false;
}

/* Sets the grabbing zombie up with its behaviour grabbing_zombie_behaviour, turned to its player: with a
   parameter of 0 it joins the fight at once, another stays hidden for its way out. */
void grabbing_zombie_setup(struct object *object)
{
	start_object_from_setup(object, grabbing_zombie_object_setup);
	enemy_look_at_target(object, enemy_target_nearest_player(object));
	object->grabbing_zombie.frame_sound = 0x5100;
	object->grabbing_zombie.vanishes = 1;
	object->behaviour = grabbing_zombie_behaviour;
	if (enemy_start_fighting(object))
		return;
	object->flags = OBJECT_HIDDEN;
	object->state++;
}

/* The grabbing zombie's way out of the ground, by its action_step. */
void grabbing_zombie_come_out(struct object *object)
{
	switch (object->action_step)
	{
	case GRABBING_ZOMBIE_PLACE:
		grabbing_zombie_place(object);
		return;
	case GRABBING_ZOMBIE_RISE:
		grabbing_zombie_rise(object);
		return;
	case GRABBING_ZOMBIE_JOIN_FIGHT:
		grabbing_zombie_join_fight(object);
		return;
	}
}

/* Shows the zombie's hand coming out at its place from grabbing_zombie_entrances, for its wait. */
void grabbing_zombie_place(struct object *object)
{
	object->flags = OBJECT_SHOWN;
	object->timer = grabbing_zombie_entrances[object->parameter].wait;
	object->x = grabbing_zombie_entrances[object->parameter].x * 16;
	object->animation = ANIMATION_RESTART | 16;
	object->action_step++;
}

/* Counts the wait down, then plays the zombie climbing out, with a sound. */
void grabbing_zombie_rise(struct object *object)
{
	if (--object->timer != 0)
		return;
	object->animation = ANIMATION_RESTART | 17;
	object->action_step++;
	queue_sound(SOUND_SHAKE);
}

/* When the climbing-out animation ends, makes the zombie hittable and lets it join the fight. */
void grabbing_zombie_join_fight(struct object *object)
{
	if (object->animation_flags & ANIMATION_ENDED)
	{
		object->flags = OBJECT_SHOWN | OBJECT_HITTABLE;
		object->parameter = 0;
		object->state++;
	}
}

/* Heads for its target for up to 64 frames to grab it; with the target down or already held it goes back to
   choosing. */
void enemy_start_grab(struct object *object)
{
	struct object *target_player = object->target;

	if (target_is_down(target_player) || (target_player != NULL && target_player->player.hold_presses != 0))
	{
		object->state = ENEMY_THINK;
		object->timer = 0;
		return;
	}
	face_target(object);
	object->timer = 64;
	set_speeds_from_direction(object, direction_to(object, target_player), WALK_HALF_PIXELS(3));
	object->action_step++;
	enemy_restart_walk_animation(object);
}

/* Walks the zombie at its player; when it touches him on the ground, takes hold of him (the player's
   holder points to it), puts itself on his place and plays the hold for his character; gives up after
   its time. */
void zombie_grab_reach(struct object *object)
{
	struct object *target_player = object->target;

	if (target_player != NULL && (object->flags & OBJECT_WAS_HIT) && target_player->player.blink_frames == 0 && target_player->player.hold_presses == 0 && target_player == object->hit_by)
	{
		if (object->target_dx < 8)
		{
			if (object->target_dy < 4)
			{
				int16_t floor = target_player->floor_z;

				if (floor == target_player->z && floor == object->floor_z)
				{
					enemy_hold_player(object, target_player);
					uint8_t grab_facing = target_player->attributes & OBJECT_FACES_LEFT;
					object->attributes = (object->attributes & ~OBJECT_FACES_LEFT) | grab_facing;
					object->points = (object->points & ~(POINTS_FOR_NO_ONE | POINTS_PLAYER)) | (target_player->shadow_player & (POINTS_FOR_NO_ONE | POINTS_PLAYER));
					object->animation = grabbing_zombie_hold_animations[target_player->shadow_player >> 4] | ANIMATION_RESTART;
					object->action_step++;
					return;
				}
			}
		}
	}
	enemy_walk_to_grab(object, target_player, WALK_HALF_PIXELS(3));
}

/* Sees to the player an enemy holds: one who breaks free costs the enemy 3 of its life and throws it off;
   when the player is beaten the enemy goes back to choosing. True if it holds the player no more. */
bool enemy_check_held_player(struct object *object)
{
	object->attack = HIT_NONE;
	struct object *held_player = object->target;
	if (held_player->player.hold_presses == 0)
	{
		object->vitality -= 3;
		enemy_hurt_by_break_free(object);
		return true;
	}
	if (held_player->vitality == 0)
	{
		object->attack = HIT_NONE;
		object->state = ENEMY_THINK;
		object->timer = 0;
		return true;
	}
	return false;
}

/* Holds the player while he is held; when he breaks free the zombie loses 3 vitality and is thrown off
   into the hit reaction; if the player is beaten, it ends the action. */
void zombie_grab_hold(struct object *object)
{
	if (enemy_check_held_player(object))
		return;
	if (object->zombie_grab.squeeze_step == 2)
	{
		object->zombie_grab.squeeze_step++;
		object->action_step = ZOMBIE_GRAB_HOLD_LOOP;
	}
}

/* At the end of its animation goes back to plain holding, and holds on meanwhile. */
void zombie_grab_hold_loop(struct object *object)
{
	if (object->animation_flags & ANIMATION_ENDED)
	{
		object->zombie_grab.squeeze_step = 1;
		object->action_step--;
	}
	zombie_grab_hold(object);
}
