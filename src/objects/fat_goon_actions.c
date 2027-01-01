/**
 *    Name:        objects/fat_goon_actions.c
 *    Description: the fat goons' attacks
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    01-01-2027
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (Konami, 1991), decompiled into C by tools/decompile.py with the names of
 *    symbols.txt.
 */
#include "game.h"

/* The fat goon walks up to its target and strikes, by the step of this action. */
void fat_goon_walk_up_strike_update(struct object *object, uint8_t step)
{
	switch (step)
	{
	case FAT_GOON_WALK_UP:
		fat_goon_walk_up(object);
		return;
	case FAT_GOON_WALK_UP_TO_TARGET:
		fat_goon_walk_up_to_target(object);
		return;
	case FAT_GOON_WALK_UP_SWING:
		fat_goon_walk_up_swing(object);
		return;
	case FAT_GOON_WALK_UP_HIT:
		fat_goon_walk_up_hit(object);
		return;
	case FAT_GOON_WALK_UP_STRIKE_RECOVER:
		fat_goon_strike_recover(object);
		return;
	case FAT_GOON_WALK_UP_STRIKE_END:
		enemy_end_action_with_animation(object);
		return;
	}
	unreachable();
}

/* The fat goon jumps the way it faces and slams down, by the step of this action. */
void fat_goon_body_slam_update(struct object *object, uint8_t step)
{
	switch (step)
	{
	case FAT_GOON_BODY_SLAM_WIND_UP:
		fat_goon_body_slam_wind_up(object);
		return;
	case FAT_GOON_BODY_SLAM_JUMP:
		fat_goon_body_slam_jump(object);
		return;
	case FAT_GOON_BODY_SLAM_FALL:
		fat_goon_body_slam_fall(object);
		return;
	case FAT_GOON_BODY_SLAM_BOUNCE:
		fat_goon_body_slam_bounce(object);
		return;
	case FAT_GOON_BODY_SLAM_END:
		enemy_end_action_with_time(object);
		return;
	}
	unreachable();
}

/* The fat goon winds up and strikes, by the step of this action. */
void fat_goon_strike_update(struct object *object, uint8_t step)
{
	switch (step)
	{
	case FAT_GOON_STRIKE_WIND_UP:
		fat_goon_strike_wind_up(object);
		return;
	case FAT_GOON_STRIKE_SWING:
		fat_goon_strike_swing(object);
		return;
	case FAT_GOON_STRIKE_HIT:
		fat_goon_strike_hit(object);
		return;
	case FAT_GOON_STRIKE_RECOVER:
		fat_goon_strike_recover(object);
		return;
	case FAT_GOON_STRIKE_END:
		enemy_end_action_with_animation(object);
		return;
	}
	unreachable();
}

/* The fat goon winds up and strikes with a taller hit box, by the step of this action. */
void fat_goon_reach_strike_update(struct object *object, uint8_t step)
{
	switch (step)
	{
	case FAT_GOON_STRIKE_WIND_UP:
		fat_goon_strike_wind_up(object);
		return;
	case FAT_GOON_REACH_STRIKE_SWING:
		fat_goon_reach_strike_swing(object);
		return;
	case FAT_GOON_REACH_STRIKE_HIT:
		fat_goon_reach_strike_hit(object);
		return;
	case FAT_GOON_STRIKE_RECOVER:
		fat_goon_strike_recover(object);
		return;
	case FAT_GOON_STRIKE_END:
		enemy_end_action_with_animation(object);
		return;
	}
	unreachable();
}

/* The fat goon backs into its target, by its step. */
void fat_goon_bump_update(struct object *object, uint8_t step)
{
	switch (step)
	{
	case FAT_GOON_BUMP_WIND_UP:
		fat_goon_bump_wind_up(object);
		return;
	case FAT_GOON_BUMP_MOVE:
		fat_goon_bump_move(object);
		return;
	case FAT_GOON_BUMP_STOP:
		fat_goon_bump_stop(object);
		return;
	case FAT_GOON_BUMP_END:
		fat_goon_bump_end(object);
		return;
	}
	unreachable();
}

/* The fat goon's strongest strike, by the step of this action. */
void fat_goon_heavy_strike_update(struct object *object, uint8_t step)
{
	switch (step)
	{
	case FAT_GOON_HEAVY_STRIKE_SWING:
		fat_goon_heavy_strike_swing(object);
		return;
	case FAT_GOON_HEAVY_STRIKE_HIT:
		fat_goon_heavy_strike_hit(object);
		return;
	case FAT_GOON_HEAVY_STRIKE_RECOVER:
		fat_goon_strike_recover(object);
		return;
	case FAT_GOON_HEAVY_STRIKE_END:
		enemy_end_action_with_animation(object);
		return;
	}
	unreachable();
}

/* An action of the fat goon whose first step does nothing, so the action never ends. */
void fat_goon_idle_action_update(uint8_t step)
{
	switch (step)
	{
	case 0:
		break;
	}
	fat_goon_action_wait();
}

/* The fat goon goes for its target, grabs it and squeezes, by its step. */
void fat_goon_grab_update(struct object *object, uint8_t step)
{
	switch (step)
	{
	case FAT_GOON_GRAB_APPROACH:
		enemy_start_grab(object);
		return;
	case FAT_GOON_GRAB:
		fat_goon_grab(object);
		return;
	case FAT_GOON_SQUEEZE:
		fat_goon_squeeze(object);
		return;
	case FAT_GOON_SQUEEZE_AGAIN:
		fat_goon_squeeze_again(object);
		return;
	}
	unreachable();
}

/* The fat goon walks away from its target for a while, by the step of this action. */
void fat_goon_back_off_update(struct object *object, uint8_t step)
{
	switch (step)
	{
	case FAT_GOON_BACK_OFF:
		goon_back_off_start(object);
		return;
	case FAT_GOON_BACK_OFF_END:
		enemy_end_action_with_time(object);
		return;
	}
	unreachable();
}

/* Starts the bump's wind-up facing the target and sets how long the bump lasts: 64 frames plus the
   game's rank. */
void fat_goon_bump_wind_up(struct object *object)
{
	object->animation = ANIMATION_RESTART | 50;
	object->timer = 64 + game.rank;
	object->action_step++;
	face_target(object);
}

/* At the animation's mark, backs the fat goon into its target with the bump's hit box and sound. */
void fat_goon_bump_move(struct object *object)
{
	if (!(object->animation_flags & ANIMATION_MARK))
		return;
	object->x_speed = PIXELS(1) / 2;
	if (object->attributes & OBJECT_FACES_LEFT)
		object->x_speed = -object->x_speed;
	object->action_step++;
	face_movement(object);
	object->attributes ^= OBJECT_FACES_LEFT;
	queue_sound(SOUND_CHARGE);
	take_hit_box(object, fat_goon_bump_move_box);
}

/* When the bump's time runs out, stops and turns the fat goon round. */
void fat_goon_bump_stop(struct object *object)
{
	if (--object->timer != 0)
		return;
	object->x_speed = 0;
	object->attributes ^= OBJECT_FACES_LEFT;
	object->animation = ANIMATION_RESTART | 19;
	object->action_step++;
	object->timer = 32;
	take_hit_box(object, fat_goon_body_box);
}

/* After 32 frames goes back to the fight. */
void fat_goon_bump_end(struct object *object)
{
	if (--object->timer == 0)
	{
		object->state = ENEMY_THINK;
		object->timer = 0;
	}
}

/* Starts the fat goon walking towards its target for up to 64 frames. */
void fat_goon_walk_up(struct object *object)
{
	object->animation = ANIMATION_RESTART | 16;
	face_target(object);
	object->x_speed = PIXELS(3) / 2;
	object->y_speed = 0;
	if (object->target_direction >= TURN / 4 && object->target_direction < (TURN * 3) / 4)
		object->x_speed = -object->x_speed;
	object->timer = 64;
	object->action_step++;
}

/* Winds up for a time by the players in the game, or strikes at once if the target is in the air. */
static void fat_goon_wind_up(struct object *object, struct object *target)
{
	if (target_in_air(target))
		object->timer = 1;
	else
	{
		object->animation = ANIMATION_RESTART | 42;
		object->timer = fat_goon_strike_waits_by_players[game.player_count];
	}
	object->action_step++;
}

/* Walks until near the target, then winds up for a time by the players in the game. */
void fat_goon_walk_up_to_target(struct object *object)
{
	if (--object->timer == 0)
	{
		object->state = ENEMY_THINK;
		object->timer = 0;
		return;
	}
	struct object *target = object->target;
	enemy_look_at_target(object, target);
	if (object->target_dx >= 32)
		return;
	object->x_speed = 0;
	fat_goon_wind_up(object, target);
}

/* When the wind-up ends, swings. */
void fat_goon_walk_up_swing(struct object *object)
{
	if (--object->timer == 0)
	{
		object->animation = ANIMATION_RESTART | 36;
		object->action_step++;
	}
}

/* At the swing's mark, puts out the strike's hit box. */
void fat_goon_walk_up_hit(struct object *object)
{
	if (!(object->animation_flags & ANIMATION_MARK))
		return;
	object->action_step++;
	take_hit_box(object, fat_goon_walk_up_hit_box);
}

/* Takes the strike's hit box back to the body's, then waits for the animation's end. */
void fat_goon_strike_recover(struct object *object)
{
	take_hit_box(object, fat_goon_body_box);
	object->action_step++;
	enemy_end_action_with_animation(object);
}

/* Starts the body slam's wind-up facing the target. */
void fat_goon_body_slam_wind_up(struct object *object)
{
	object->animation = ANIMATION_RESTART | 42;
	object->action_step++;
	face_target(object);
}

/* When the wind-up ends, jumps forward, keeping the jump's direction. */
void fat_goon_body_slam_jump(struct object *object)
{
	if (!(object->animation_flags & ANIMATION_ENDED))
		return;
	object->x_speed = PIXELS(2);
	if (object->attributes & OBJECT_FACES_LEFT)
		object->x_speed = -object->x_speed;
	object->fat_goon.direction = object->x_speed >> 8;
	object->z_speed = PIXELS(6);
	object->animation = ANIMATION_RESTART | 40;
	object->timer = 32;
	object->action_step++;
}

/* Falls with the body slam's hit box once the jump has risen; on landing takes the body's hit box. */
void fat_goon_body_slam_fall(struct object *object)
{
	object->z_speed -= PIXELS(1) / 4;
	if (!land_if_falling(object))
	{
		if (--object->timer != 0)
			return;
		take_hit_box(object, fat_goon_body_slam_fall_box);
		return;
	}
	object->x_speed = 0;
	take_hit_box(object, fat_goon_body_box);
	object->timer = 4;
	object->action_step++;
}

/* After landing, waits 4 frames and plays its bounce animation; its turn back of the x speed does
   nothing, as landing has cleared it. */
void fat_goon_body_slam_bounce(struct object *object)
{
	if (--object->timer != 0)
		return;
	object->animation = ANIMATION_RESTART | 41;
	if (object->fat_goon.direction >= 0)
		object->x_speed = -object->x_speed;
	object->timer = 8;
	object->action_step++;
}

/* Winds up for a time that depends on the players in the game, or for just one frame if the target is in
   the air. */
void fat_goon_strike_wind_up(struct object *object)
{
	fat_goon_wind_up(object, object->target);
	face_target(object);
}

/* When the wind-up ends, swings. */
void fat_goon_strike_swing(struct object *object)
{
	if (--object->timer != 0)
		return;
	object->animation = ANIMATION_RESTART | 43;
	object->action_step++;
	face_target(object);
}

/* At the swing's mark, puts out the strike's hit box. */
void fat_goon_strike_hit(struct object *object)
{
	if (!(object->animation_flags & ANIMATION_MARK))
		return;
	take_hit_box(object, fat_goon_strike_hit_box);
	object->action_step++;
}

/* When the wind-up ends, swings the taller strike. */
void fat_goon_reach_strike_swing(struct object *object)
{
	enemy_strike_after_wait(object, ANIMATION_RESTART | 35);
}

/* At the swing's mark, puts out the taller strike's hit box. */
void fat_goon_reach_strike_hit(struct object *object)
{
	if (!(object->animation_flags & ANIMATION_MARK))
		return;
	take_hit_box(object, fat_goon_reach_strike_hit_box);
	object->action_step++;
}

/* Does nothing: the fat goon's action that starts here never leaves. */
void fat_goon_action_wait(void)
{
}

/* Starts the heavy strike's swing facing the target. */
void fat_goon_heavy_strike_swing(struct object *object)
{
	object->animation = ANIMATION_RESTART | 35;
	face_target(object);
	object->action_step++;
}

/* At the swing's mark, puts out the heavy strike's hit box with its sound. */
void fat_goon_heavy_strike_hit(struct object *object)
{
	if (!(object->animation_flags & ANIMATION_MARK))
		return;
	take_hit_box(object, fat_goon_heavy_strike_hit_box);
	object->action_step++;
	queue_sound(SOUND_THUD);
}

/* Closes in on the target and, when level with it on the floor, holds it (the animation by the held
   character). */
void fat_goon_grab(struct object *object)
{
	struct object *target = object->target;

	if (target == NULL || !(object->flags & OBJECT_WAS_HIT))
	{
		enemy_walk_to_grab(object, target, WALK_HALF_PIXELS(2));
		return;
	}
	if (target->player.blink_frames != 0)
	{
		object->action = ATTACK_FAT_GOON_STRIKE;
		object->action_step = 0;
		object->x_speed = 0;
		object->y_speed = 0;
		return;
	}
	if (target->player.hold_presses != 0)
	{
		object->action = ATTACK_FAT_GOON_REACH_STRIKE;
		object->action_step = 0;
		object->x_speed = 0;
		object->y_speed = 0;
		return;
	}
	if (target != object->hit_by || object->target_dx >= 8 || object->target_dy >= 4)
	{
		enemy_walk_to_grab(object, target, WALK_HALF_PIXELS(2));
		return;
	}
	int16_t floor_z = target->floor_z;
	if (floor_z != target->z || floor_z != object->floor_z)
	{
		enemy_walk_to_grab(object, target, WALK_HALF_PIXELS(2));
		return;
	}
	enemy_hold_player(object, target);
	uint8_t grab_facing = (target->attributes & OBJECT_FACES_LEFT) ^ 0x40;
	object->attributes = (object->attributes & ~OBJECT_FACES_LEFT) | grab_facing;
	object->points = (object->points & ~(POINTS_FOR_NO_ONE | POINTS_PLAYER)) | (target->shadow_player & (POINTS_FOR_NO_ONE | POINTS_PLAYER));
	object->animation = fat_goon_hold_animations[target->shadow_player >> 4] | ANIMATION_RESTART;
	object->timer = 6;
	object->action_step++;
}

/* Squeezes the held player, with a sound every 16 frames, until it breaks free, which costs the fat goon
   life, or is beaten. */
void fat_goon_squeeze(struct object *object)
{
	if (!(--object->timer & 0xF))
		queue_sound(SOUND_THUD);
	if (enemy_check_held_player(object))
		return;
	if (object->fat_goon.squeeze_step == 2)
	{
		object->fat_goon.squeeze_step++;
		object->action_step = FAT_GOON_SQUEEZE_AGAIN;
	}
}

/* When the squeeze's animation ends, starts it again, and squeezes. */
void fat_goon_squeeze_again(struct object *object)
{
	if (object->animation_flags & ANIMATION_ENDED)
	{
		object->fat_goon.squeeze_step = 1;
		object->action_step--;
	}
	fat_goon_squeeze(object);
}
