/**
 *    Name:        enemies/goon_actions.c
 *    Description: the goons' strikes, jumps, grabs and throws
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    01-01-2027
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (Konami, 1991), decompiled into C by tools/decompile.py with the names of
 *    symbols.txt.
 */
#include "game.h"

/* Attack: waits facing its target (longer with fewer players), then strikes. */
void goon_wait_then_strike(struct object *object, uint8_t step)
{
	switch (step)
	{
	case GOON_WAIT_FOR_TARGET_ON_FLOOR:
		goon_wait_for_target_on_floor(object);
		return;
	case GOON_WAIT_THEN_STRIKE_SWING:
		goon_wait_then_strike_swing(object);
		return;
	case GOON_STRIKE_HIT:
		goon_strike_hit(object);
		return;
	case GOON_STRIKE_RECOVER:
		goon_strike_recover(object);
		return;
	case GOON_ACTION_END:
		enemy_end_action_with_animation(object);
		return;
	}
	unreachable();
}

/* Attack: waits facing its target, then makes its other strike. */
void goon_wait_then_other_strike(struct object *object, uint8_t step)
{
	switch (step)
	{
	case GOON_WAIT_FOR_TARGET_ON_FLOOR:
		goon_wait_for_target_on_floor(object);
		return;
	case GOON_WAIT_THEN_OTHER_STRIKE_SWING:
		goon_wait_then_other_strike_swing(object);
		return;
	case GOON_STRIKE_HIT:
		goon_strike_hit(object);
		return;
	case GOON_STRIKE_RECOVER:
		goon_strike_recover(object);
		return;
	case GOON_ACTION_END:
		enemy_end_action_with_animation(object);
		return;
	}
	unreachable();
}

/* Attack: strikes at once. */
void goon_quick_strike(struct object *object, uint8_t step)
{
	switch (step)
	{
	case GOON_QUICK_STRIKE_SWING:
		goon_quick_strike_swing(object);
		return;
	case GOON_QUICK_STRIKE_HIT:
		goon_quick_strike_hit(object);
		return;
	case GOON_QUICK_STRIKE_RECOVER:
		goon_strike_recover(object);
		return;
	case GOON_QUICK_STRIKE_ACTION_END:
		enemy_end_action_with_animation(object);
		return;
	}
	unreachable();
}

/* Attack: makes its other quick strike at once. */
void goon_other_quick_strike(struct object *object, uint8_t step)
{
	switch (step)
	{
	case GOON_OTHER_QUICK_STRIKE_SWING:
		goon_other_quick_strike_swing(object);
		return;
	case GOON_OTHER_QUICK_STRIKE_HIT:
		goon_other_quick_strike_hit(object);
		return;
	case GOON_OTHER_QUICK_STRIKE_RECOVER:
		goon_strike_recover(object);
		return;
	case GOON_OTHER_QUICK_STRIKE_ACTION_END:
		enemy_end_action_with_animation(object);
		return;
	}
	unreachable();
}

/* Attack: by a chance the game's rank gives, jumps at its target and comes down striking; else runs a
   little. */
void goon_jump_attack(struct object *object, uint8_t step)
{
	switch (step)
	{
	case GOON_JUMP_OR_RUN:
		goon_jump_or_run(object);
		return;
	case GOON_JUMP_ATTACK_LEAP:
		goon_jump_attack_leap(object);
		return;
	case GOON_JUMP_ATTACK_FALL:
		goon_jump_attack_fall(object);
		return;
	case GOON_JUMP_ATTACK_LAND:
		goon_jump_attack_land(object);
		return;
	case GOON_JUMP_ATTACK_RUN_END:
		enemy_end_action_with_time(object);
		return;
	}
	unreachable();
}

/* Attack: by the rank's chance jumps straight up and comes down striking; else goes for a grab (no
   behaviour picks it). */
void goon_jump_up_or_grab(struct object *object, uint8_t step)
{
	switch (step)
	{
	case GOON_JUMP_OR_RUN:
		goon_jump_or_run(object);
		return;
	case GOON_JUMP_UP_LEAP:
		goon_jump_up_leap(object);
		return;
	case GOON_JUMP_ATTACK_FALL:
		goon_jump_attack_fall(object);
		return;
	case GOON_JUMP_ATTACK_LAND:
		goon_jump_attack_land(object);
		return;
	case GOON_JUMP_UP_OR_GRAB_APPROACH:
		goon_grab_approach(object);
		return;
	case GOON_JUMP_UP_OR_GRAB_TRY:
		goon_grab_try(object);
		return;
	case GOON_JUMP_UP_OR_GRAB_HOLD:
		goon_grab_hold(object);
		return;
	case GOON_JUMP_UP_OR_GRAB_SQUEEZE:
		goon_grab_squeeze(object);
		return;
	}
}

/* Attack: throws a bomb. */
void bomb_goon_throw(struct object *object, uint8_t step)
{
	switch (step)
	{
	case BOMB_GOON_THROW_START:
		bomb_goon_throw_start(object);
		return;
	case BOMB_GOON_THROW_RELEASE:
		bomb_goon_throw_release(object);
		return;
	case BOMB_GOON_THROW_ARMED_GOON_ACTION_END:
		enemy_end_action_with_animation(object);
		return;
	}
	unreachable();
}

/* Attack: waits facing its target (shovel_goon_near_strike_waits_by_players), then strikes with the
   shovel. */
void shovel_goon_close_strike(struct object *object, uint8_t step)
{
	switch (step)
	{
	case SHOVEL_GOON_WAIT_FOR_TARGET:
		shovel_goon_wait_for_target(object);
		return;
	case SHOVEL_GOON_CLOSE_SWING:
		shovel_goon_close_swing(object);
		return;
	case SHOVEL_GOON_CLOSE_HIT:
		shovel_goon_close_hit(object);
		return;
	case ARMED_GOON_STRIKE_RECOVER:
		armed_goon_strike_recover(object);
		return;
	case ARMED_GOON_ACTION_END:
		enemy_end_action_with_animation(object);
		return;
	}
	unreachable();
}

/* Attack: walks up to its target and grabs it, holding and squeezing the player until it breaks free or
   is beaten. */
void goon_grab(struct object *object, uint8_t step)
{
	switch (step)
	{
	case GOON_GRAB_APPROACH:
		goon_grab_approach(object);
		return;
	case GOON_GRAB_TRY:
		goon_grab_try(object);
		return;
	case GOON_GRAB_HOLD:
		goon_grab_hold(object);
		return;
	case GOON_GRAB_SQUEEZE:
		goon_grab_squeeze(object);
		return;
	}
}

/* Attack: with fewer than 3 players present keeps 48 to 80 away from its target for 64 frames, facing
   it. */
void goon_keep_distance(struct object *object, uint8_t step)
{
	switch (step)
	{
	case GOON_KEEP_DISTANCE_START:
		goon_keep_distance_start(object);
		break;
	case GOON_KEEP_DISTANCE_CHECK:
		goon_keep_distance_check(object);
		break;
	case GOON_KEEP_DISTANCE_CLOSING:
		goon_keep_distance_closing(object);
		break;
	case GOON_KEEP_DISTANCE_BACKING:
		goon_keep_distance_backing(object);
		break;
	}
	enemy_face_target(object);
}

/* Attack: throws its hat, waits while it flies and catches it. */
void hat_goon_throw_hat(struct object *object, uint8_t step)
{
	switch (step)
	{
	case HAT_GOON_THROW_START:
		hat_goon_throw_start(object);
		return;
	case HAT_GOON_THROW_RELEASE:
		hat_goon_throw_release(object);
		return;
	case HAT_GOON_THROW_WAIT:
		hat_goon_throw_wait(object);
		return;
	case HAT_GOON_THROW_END:
		enemy_end_action_with_animation(object);
		return;
	}
	unreachable();
}

/* Attack: strikes with the umbrella. */
void umbrella_goon_strike(struct object *object, uint8_t step)
{
	switch (step)
	{
	case UMBRELLA_GOON_SWING:
		umbrella_goon_swing(object);
		return;
	case UMBRELLA_GOON_HIT:
		umbrella_goon_hit(object);
		return;
	case UMBRELLA_GOON_STRIKE_ARMED_GOON_STRIKE_RECOVER:
		armed_goon_strike_recover(object);
		return;
	case UMBRELLA_GOON_STRIKE_ARMED_GOON_ACTION_END:
		enemy_end_action_with_animation(object);
		return;
	}
	unreachable();
}

/* Attack: runs at its target with the umbrella out for a time that depends on the distance. */
void umbrella_goon_charge(struct object *object, uint8_t step)
{
	switch (step)
	{
	case UMBRELLA_GOON_CHARGE_START:
		umbrella_goon_charge_start(object);
		return;
	case UMBRELLA_GOON_CHARGE_HIT:
		umbrella_goon_charge_hit(object);
		return;
	case GOON_RUN_THROUGH_END:
		goon_run_through_end(object);
		return;
	}
	unreachable();
}

/* Attack: a long strike with the umbrella, held 16 frames, then its recovery. */
void umbrella_goon_long_strike(struct object *object, uint8_t step)
{
	switch (step)
	{
	case UMBRELLA_GOON_LONG_SWING:
		umbrella_goon_long_swing(object);
		return;
	case UMBRELLA_GOON_LONG_HIT:
		umbrella_goon_long_hit(object);
		return;
	case UMBRELLA_GOON_LONG_RECOVER:
		umbrella_goon_long_recover(object);
		return;
	case UMBRELLA_GOON_LONG_END:
		umbrella_goon_long_end(object);
		return;
	}
	unreachable();
}

/* Attack: waits facing its target, then strikes with the shovel. */
void shovel_goon_strike(struct object *object, uint8_t step)
{
	switch (step)
	{
	case SHOVEL_GOON_WAIT_FOR_TARGET:
		shovel_goon_wait_for_target(object);
		return;
	case SHOVEL_GOON_SWING:
		shovel_goon_swing(object);
		return;
	case SHOVEL_GOON_HIT:
		shovel_goon_hit(object);
		return;
	case ARMED_GOON_STRIKE_RECOVER:
		armed_goon_strike_recover(object);
		return;
	case ARMED_GOON_ACTION_END:
		enemy_end_action_with_animation(object);
		return;
	}
	unreachable();
}

/* Attack: waits facing its target (shovel_goon_far_strike_waits_by_players), then makes the long shovel
   strike. */
void shovel_goon_far_strike(struct object *object, uint8_t step)
{
	switch (step)
	{
	case SHOVEL_GOON_FAR_WAIT:
		shovel_goon_far_wait(object);
		return;
	case SHOVEL_GOON_FAR_SWING:
		shovel_goon_far_swing(object);
		return;
	case SHOVEL_GOON_FAR_HIT:
		shovel_goon_far_hit(object);
		return;
	case ARMED_GOON_STRIKE_RECOVER:
		armed_goon_strike_recover(object);
		return;
	case ARMED_GOON_ACTION_END:
		enemy_end_action_with_animation(object);
		return;
	}
	unreachable();
}

/* Walks away from its target for 32 frames. */
void goon_back_off(struct object *object, uint8_t step)
{
	switch (step)
	{
	case GOON_BACK_OFF_START:
		goon_back_off_start(object);
		return;
	case GOON_BACK_OFF_WALK:
		enemy_end_action_with_time(object);
		return;
	}
	unreachable();
}

/* Attack: strikes and runs on through (no behaviour picks it). */
void goon_strike_and_run(struct object *object, uint8_t step)
{
	switch (step)
	{
	case GOON_STRIKE_AND_RUN_SWING:
		goon_strike_and_run_swing(object);
		return;
	case GOON_STRIKE_AND_RUN_HIT:
		goon_strike_and_run_hit(object);
		return;
	case GOON_RUN_THROUGH_END:
		goon_run_through_end(object);
		return;
	}
	unreachable();
}

/* Attack: strikes at once with the umbrella. */
void umbrella_goon_quick_strike(struct object *object, uint8_t step)
{
	switch (step)
	{
	case UMBRELLA_GOON_QUICK_SWING:
		umbrella_goon_quick_swing(object);
		return;
	case UMBRELLA_GOON_QUICK_HIT:
		umbrella_goon_quick_hit(object);
		return;
	case UMBRELLA_GOON_QUICK_STRIKE_ARMED_GOON_STRIKE_RECOVER:
		armed_goon_strike_recover(object);
		return;
	case UMBRELLA_GOON_QUICK_STRIKE_ARMED_GOON_ACTION_END:
		enemy_end_action_with_animation(object);
		return;
	}
	unreachable();
}

/* Attack: dashes at its target and, when close in line with it, strikes. */
void goon_dash_strike(struct object *object, uint8_t step)
{
	switch (step)
	{
	case GOON_DASH_START:
		goon_dash_start(object);
		return;
	case GOON_DASH_UNTIL_CLOSE:
		goon_dash_until_close(object);
		return;
	case GOON_DASH_STRIKE_HIT:
		goon_dash_strike_hit(object);
		return;
	case GOON_STRIKE_RECOVER:
		goon_strike_recover(object);
		return;
	case GOON_ACTION_END:
		enemy_end_action_with_animation(object);
		return;
	}
	unreachable();
}

/* Attack: runs up to its target and, when close in line with it, strikes with a sound, then recovers. */
void goon_approach_strike(struct object *object, uint8_t step)
{
	switch (step)
	{
	case GOON_DASH_START:
		goon_dash_start(object);
		return;
	case GOON_APPROACH_UNTIL_CLOSE:
		goon_approach_until_close(object);
		return;
	case GOON_APPROACH_STRIKE_HIT:
		goon_approach_strike_hit(object);
		return;
	case GOON_APPROACH_STRIKE_RECOVER:
		goon_approach_strike_recover(object);
		return;
	case GOON_APPROACH_STRIKE_RECOVER_2:
		goon_strike_recover(object);
		return;
	case GOON_APPROACH_STRIKE_ACTION_END:
		enemy_end_action_with_animation(object);
		return;
	}
	unreachable();
}

/* Unused: a goon's action step that waits by the game's rank (unused_goon_waits_by_rank), facing its
   target. */
void unused_goon_wait_by_rank(struct object *object)
{
	object->timer = unused_goon_waits_by_rank[game.rank];
	object->animation = ANIMATION_RESTART | 6;
	object->action_step++;
	face_target(object);
}

/* Goes back to thinking if its target is 8 or more away in depth, or strikes with an animation. True if it
   gives up. */
static bool goon_gives_up_or_strikes(struct object *object, uint8_t animation)
{
	if (object->target_dy >= 8)
	{
		object->state = ENEMY_THINK;
		object->timer = 0;
		return true;
	}
	object->animation = animation;
	return false;
}

/* Runs on until within 64 pixels of its target in x or its time is up; out of line (8 pixels or more in
   y) gives up, else strikes with its sound. */
void goon_approach_until_close(struct object *object)
{
	if (object->target_dx >= 64)
	{
		if (--object->timer != 0)
			return;
	}
	if (goon_gives_up_or_strikes(object, ANIMATION_RESTART | 57))
		return;
	queue_sound(SOUND_SHAKE);
	object->timer = 32;
	object->action_step++;
}

/* The goon's approach strike, third step: at the animation's marked frame takes the strike's hit box. */
void goon_approach_strike_hit(struct object *object)
{
	if (!(object->animation_flags & ANIMATION_MARK))
		return;
	take_hit_box(object, goon_approach_strike_hit_box);
	object->action_step++;
}

/* When the time of its strike is up, stops and plays its recovery. */
void goon_approach_strike_recover(struct object *object)
{
	if (--object->timer == 0)
	{
		object->x_speed = 0;
		object->animation = ANIMATION_RESTART | 58;
		object->action_step++;
	}
}

/* Faces its target and starts walking away from it for 32 frames. */
void goon_back_off_start(struct object *object)
{
	face_target(object);
	object->animation = ANIMATION_RESTART | 6;
	object->x_speed = PIXELS(1);
	if (object->target_direction < TURN / 4 || object->target_direction >= (TURN * 3) / 4)
		object->x_speed = -object->x_speed;
	object->timer = 32;
	object->action_step++;
	enemy_face_target(object);
}

/* Ends the enemy's action when its time is up. */
void enemy_end_action_with_time(struct object *object)
{
	if (--object->timer != 0)
		return;
	object->state = ENEMY_THINK;
	object->timer = 0;
}

/* Goes across toward its target at so much for so many frames. */
void enemy_go_across_at_target(struct object *object, int16_t speed, uint8_t frames)
{
	object->x_speed = speed;
	if (object->target_direction >= TURN / 4 && object->target_direction < (TURN * 3) / 4)
		object->x_speed = -object->x_speed;
	object->timer = frames;
	object->action_step++;
}

/* Starts running at its target for up to 64 frames. */
void goon_dash_start(struct object *object)
{
	face_target(object);
	object->animation = ANIMATION_RESTART | 16;
	enemy_go_across_at_target(object, PIXELS(2), 64);
	face_movement(object);
}

/* Unused: does nothing. */
void unused_goon_action_no_op(void)
{
}

/* Runs on until within 32 pixels of its target in x or its time is up, and stops; out of line in y it
   gives up, else strikes. */
void goon_dash_until_close(struct object *object)
{
	if (object->target_dx >= 32 && --object->timer != 0)
		return;
	object->x_speed = 0;
	if (goon_gives_up_or_strikes(object, ANIMATION_RESTART | 56))
		return;
	object->action_step++;
}

/* The goon's dash strike, third step: at the animation's marked frame takes the strike's hit box. */
void goon_dash_strike_hit(struct object *object)
{
	if (!(object->animation_flags & ANIMATION_MARK))
		return;
	take_hit_box(object, goon_dash_strike_hit_box);
	object->action_step++;
}

/* Keeping its distance, first step: with 3 players or more present done at once; else faces its target,
   standing, for up to 64 frames. */
void goon_keep_distance_start(struct object *object)
{
	if (game.stage_player_count >= 3)
	{
		object->state = ENEMY_THINK;
		object->timer = 0;
		return;
	}
	object->animation = ANIMATION_RESTART | 6;
	face_target(object);
	object->timer = 64;
	object->action_step++;
}

/* Keeping its distance, second step: within 48 of its target steps away, beyond 80 steps closer, between
   them stands. */
void goon_keep_distance_check(struct object *object)
{
	if (--object->timer == 0)
	{
		object->state = ENEMY_THINK;
		object->timer = 0;
		return;
	}
	if (object->target_dx < 48)
	{
		object->action_step++;
		if (object->target_direction >= TURN / 4)
			object->x_speed = PIXELS(1) / 2;
		else
			object->x_speed = -PIXELS(1) / 2;
		object->action_step++;
		return;
	}
	if (object->target_dx < 80)
	{
		object->x_speed = 0;
		object->y_speed = 0;
		return;
	}
	if (object->target_direction >= TURN / 4)
		object->x_speed = -PIXELS(1) / 2;
	else
		object->x_speed = PIXELS(1) / 2;
	object->action_step++;
}

/* Keeping its distance, third step: stepping closer until within 48. */
void goon_keep_distance_closing(struct object *object)
{
	if (--object->timer == 0)
	{
		object->state = ENEMY_THINK;
		object->timer = 0;
		return;
	}
	if (object->target_dx < 48)
		object->action_step = GOON_KEEP_DISTANCE_CHECK;
}

/* Keeping its distance, fourth step: stepping away until 80 off. */
void goon_keep_distance_backing(struct object *object)
{
	if (--object->timer == 0)
	{
		object->state = ENEMY_THINK;
		object->timer = 0;
		return;
	}
	if (object->target_dx >= 80)
		object->action_step = GOON_KEEP_DISTANCE_CHECK;
}

/* Before a strike, faces its target; with the target on the floor stands for the wait of
   goon_strike_waits_by_players, else for one frame. */
void goon_wait_for_target_on_floor(struct object *object)
{
	if (target_in_air(object->target))
	{
		object->action_step++;
		object->timer = 1;
	}
	else
	{
		object->animation = ANIMATION_RESTART | 6;
		object->timer = goon_strike_waits_by_players[game.player_count];
		object->action_step++;
	}
	face_target(object);
}

/* When its wait is over, strikes with an animation, facing its target. */
void enemy_strike_after_wait(struct object *object, uint8_t animation)
{
	if (--object->timer != 0)
		return;
	object->animation = animation;
	object->action_step++;
	face_target(object);
}

/* After its wait, starts the strike facing its target. */
void goon_wait_then_strike_swing(struct object *object)
{
	enemy_strike_after_wait(object, ANIMATION_RESTART | 36);
}

/* At the animation's event, puts on the hit box of its strike. */
void goon_strike_hit(struct object *object)
{
	if (!(object->animation_flags & ANIMATION_MARK))
		return;
	take_hit_box(object, goon_strike_hit_box);
	object->action_step++;
}

/* A strike's end: back to the hit box of its body, and done at the animation's end. */
void goon_strike_recover(struct object *object)
{
	take_hit_box(object, goon_action_body_box);
	object->action_step++;
	enemy_end_action_with_animation(object);
}

/* After its wait, starts its other strike, facing its target. */
void goon_wait_then_other_strike_swing(struct object *object)
{
	enemy_strike_after_wait(object, ANIMATION_RESTART | 50);
}

/* Unused: a goon's action step that waits 4 frames, facing its target. */
void unused_goon_short_wait(struct object *object)
{
	object->animation = ANIMATION_RESTART | 6;
	object->timer = 4;
	object->action_step++;
	face_target(object);
}

/* Starts its quick strike facing its target. */
void goon_quick_strike_swing(struct object *object)
{
	object->animation = ANIMATION_RESTART | 37;
	object->action_step++;
	face_target(object);
}

/* At the animation's event, puts on the hit box of its quick strike. */
void goon_quick_strike_hit(struct object *object)
{
	if (!(object->animation_flags & ANIMATION_MARK))
		return;
	take_hit_box(object, goon_quick_strike_hit_box);
	object->action_step++;
}

/* Starts its other quick strike, facing its target. */
void goon_other_quick_strike_swing(struct object *object)
{
	object->animation = ANIMATION_RESTART | 35;
	face_target(object);
	object->action_step++;
}

/* At the animation's event, puts on the hit box of its other quick strike. */
void goon_other_quick_strike_hit(struct object *object)
{
	if (!(object->animation_flags & ANIMATION_MARK))
		return;
	take_hit_box(object, goon_other_quick_strike_hit_box);
	object->action_step++;
}

/* Turns to its target and runs the way it faces at so much for so many frames. */
void enemy_run_the_way_it_faces(struct object *object, int16_t speed, uint8_t frames)
{
	face_target(object);
	object->x_speed = speed;
	if (object->attributes & OBJECT_FACES_LEFT)
		object->x_speed = -object->x_speed;
	object->timer = frames;
}

/* When goon_jump_attack_chances_by_rank's chance comes up, crouches to jump; else runs the way it faces
   for 16 frames. */
void goon_jump_or_run(struct object *object)
{
	if (random_byte() <= goon_jump_attack_chances_by_rank[game.rank])
	{
		object->animation = ANIMATION_RESTART | 38;
		object->action_step++;
		face_target(object);
		return;
	}
	object->animation = ANIMATION_RESTART | 16;
	enemy_run_the_way_it_faces(object, PIXELS(3) / 2, 16);
	object->action_step = 4;
}

/* When its animation ends starts another and goes the way it faces at so much. True until then. */
bool enemy_wait_to_charge(struct object *object, uint8_t animation, int16_t speed)
{
	if (!(object->animation_flags & ANIMATION_ENDED))
		return true;
	object->animation = animation;
	object->x_speed = speed;
	if (object->attributes & OBJECT_FACES_LEFT)
		object->x_speed = -object->x_speed;
	return false;
}

/* At the end of the crouch's animation, leaps forward. */
void goon_jump_attack_leap(struct object *object)
{
	if (enemy_wait_to_charge(object, ANIMATION_RESTART | 39, PIXELS(2)))
		return;
	object->z_speed = PIXELS(4);
	object->action_step++;
}

/* Falls fast with its strike's hit box on from the animation's event; near the floor it lands, back to
   the hit box of its body. */
void goon_jump_attack_fall(struct object *object)
{
	uint16_t height = object->z - object->floor_z;

	if (height >= 4)
	{
		if (object->animation_flags & ANIMATION_MARK)
			take_hit_box(object, goon_jump_attack_fall_box);
	}
	else
	{
		object->animation = ANIMATION_RESTART | 40;
		take_hit_box(object, goon_action_body_box);
		object->action_step++;
	}
	goon_jump_attack_settle(object, object->z_speed - PIXELS(1) / 4);
}

/* Comes down the rest of the way, under a lighter gravity. */
void goon_jump_attack_land(struct object *object)
{
	goon_jump_attack_settle(object, object->z_speed - PIXELS(1) / 16);
}

/* Takes the new z speed and moves; on the floor, plays the landing and is done. */
void goon_jump_attack_settle(struct object *object, int16_t z_speed)
{
	object->z_speed = z_speed;
	if (!land_if_falling(object))
		return;
	object->animation = ANIMATION_RESTART | 40;
	object->state = ENEMY_THINK;
	object->timer = 0;
}

/* At the end of the crouch's animation, leaps straight up. */
void goon_jump_up_leap(struct object *object)
{
	if (object->animation_flags & ANIMATION_ENDED)
	{
		object->animation = ANIMATION_RESTART | 39;
		object->z_speed = PIXELS(4);
		object->action_step++;
	}
}

/* If not_behind_target has its top bit set, makes its quick strike instead; with its target down or
   already held gives up; else walks at it for up to 64 frames. */
void goon_grab_approach(struct object *object)
{
	if (object->goon.not_behind_target < 0)
	{
		object->action = ATTACK_GOON_QUICK_STRIKE;
		object->action_step = 0;
		goon_quick_strike_swing(object);
		return;
	}
	enemy_start_grab(object);
}

/* The enemy has got hold of the player: twelve presses to get free, the player marked as grabbed, and the
   enemy still, where the player is. */
void enemy_hold_player(struct object *object, struct object *target_player)
{
	enemy_leave_side_if_holding(object, target_player);
	target_player->player.holder = object;
	target_player->player.hold_presses = 12;
	target_player->flags |= OBJECT_WAS_HIT;
	target_player->hit = HIT_GRAB;
	object->x_speed = 0;
	object->y_speed = 0;
	object->x = target_player->x;
	object->y = target_player->y;
}

/* Walks at the player to grab it; goes back to choosing when the player is down or its time is up. */
void enemy_walk_to_grab(struct object *object, struct object *target, uint8_t speed)
{
	if (target_is_down(target) || --object->timer == 0)
	{
		object->state = ENEMY_THINK;
		object->timer = 0;
		return;
	}
	set_speeds_from_direction(object, direction_to(object, target), speed);
	enemy_pick_walk_animation(object);
}

/* When it touches its target, close and both on the floor, grabs the player and shows the animation of
   holding that character (goon_hold_animations); hit or touched while its target blinks or is held, it
   turns to its quick strike; else keeps walking at it until its time is up. */
void goon_grab_try(struct object *object)
{
	struct object *target_player = object->target;

	if (target_player != NULL && (object->flags & OBJECT_WAS_HIT))
	{
		if (target_player->player.blink_frames != 0 || target_player->player.hold_presses != 0)
		{
			object->x_speed = 0;
			object->y_speed = 0;
			object->action = ATTACK_GOON_QUICK_STRIKE;
			object->action_step = 0;
			return;
		}
		if (target_player == object->hit_by)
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
						object->animation = goon_hold_animations[target_player->shadow_player >> 4] | ANIMATION_RESTART;
						object->action_step++;
						return;
					}
				}
			}
		}
	}
	enemy_walk_to_grab(object, target_player, WALK_HALF_PIXELS(3));
}

/* The player it held breaks free: the enemy, its vitality not under 0, reacts as hurt in one of two ways. */
void enemy_hurt_by_break_free(struct object *object)
{
	if (object->vitality & 0x80)
		object->vitality = 0;
	object->attack = HIT_NONE;
	object->flags = OBJECT_SHOWN | OBJECT_IN_AIR;
	object->state = 4;
	object->action = (random_byte() & 1) + 2;
	object->action_step = 0;
}

/* Holds the player: if the player breaks free the goon loses 2 health and is hurt one of two ways by
   chance; if the player is beaten, done; when the held player takes a blow it squeezes. */
void goon_grab_hold(struct object *object)
{
	object->attack = HIT_NONE;
	struct object *player = object->target;
	if (player->player.hold_presses == 0)
	{
		object->vitality -= 2;
		enemy_hurt_by_break_free(object);
		enemy_hit_reaction(object);
		return;
	}
	if (player->vitality == 0)
	{
		object->state = ENEMY_THINK;
		object->timer = 0;
	}
	else if (object->goon.squeeze_step == 2)
	{
		object->goon.squeeze_step++;
		object->animation = (goon_hold_animations[player->shadow_player >> 4] + 1) | ANIMATION_RESTART;
		object->action_step = 3;
	}
}

/* At the end of the squeeze goes back to holding. */
void goon_grab_squeeze(struct object *object)
{
	if (object->animation_flags & ANIMATION_ENDED)
	{
		object->goon.squeeze_step = 1;
		object->action_step--;
	}
	goon_grab_hold(object);
}

/* Winds up to throw a bomb, facing its target. */
void bomb_goon_throw_start(struct object *object)
{
	object->animation = ANIMATION_RESTART | 17;
	face_target(object);
	object->action_step++;
}

/* At the animation's event throws a bomb forward. */
void bomb_goon_throw_release(struct object *object)
{
	if (!(object->animation_flags & ANIMATION_MARK))
		return;
	object->action_step++;
	struct object *bomb = spawn_list_2_child(object, bomb_goon_throw_release_child);
	if (bomb != NULL)
	{
		bomb->x_speed = PIXELS(3);
		if (object->attributes & OBJECT_FACES_LEFT)
			bomb->x_speed = -bomb->x_speed;
	}
}

/* Before a shovel strike, faces its target; with the target on the floor stands for the wait of
   shovel_goon_near_strike_waits_by_players, else for one frame. */
void shovel_goon_wait_for_target(struct object *object)
{
	if (target_in_air(object->target))
	{
		object->action_step++;
		object->timer = 1;
	}
	else
	{
		object->animation = ANIMATION_RESTART;
		object->timer = shovel_goon_near_strike_waits_by_players[game.player_count];
		object->action_step++;
	}
	face_target(object);
}

/* After its wait, starts the close shovel strike. */
void shovel_goon_close_swing(struct object *object)
{
	enemy_strike_after_wait(object, ANIMATION_RESTART | 18);
}

/* At the animation's event, puts on the hit box of the close shovel strike. */
void shovel_goon_close_hit(struct object *object)
{
	if (!(object->animation_flags & ANIMATION_MARK))
		return;
	take_hit_box(object, shovel_goon_close_hit_box);
	object->action_step++;
}

/* Stands facing its target for the wait of shovel_goon_far_strike_waits_by_players. */
void shovel_goon_far_wait(struct object *object)
{
	object->animation = ANIMATION_RESTART;
	object->timer = shovel_goon_far_strike_waits_by_players[game.player_count];
	object->action_step++;
	face_target(object);
}

/* After its wait, starts the long shovel strike. */
void shovel_goon_far_swing(struct object *object)
{
	if (--object->timer == 0)
	{
		object->animation = ANIMATION_RESTART | 17;
		object->action_step++;
	}
}

/* At the animation's event, puts on the hit box of the long shovel strike. */
void shovel_goon_far_hit(struct object *object)
{
	if (!(object->animation_flags & ANIMATION_MARK))
		return;
	take_hit_box(object, shovel_goon_far_hit_box);
	object->action_step++;
}

/* The end of an armed goon's strike: back to the hit box of its body, and done at the animation's end. */
void armed_goon_strike_recover(struct object *object)
{
	take_hit_box(object, armed_goon_body_box);
	object->action_step++;
	enemy_end_action_with_animation(object);
}

/* After its wait, starts the shovel strike facing its target. */
void shovel_goon_swing(struct object *object)
{
	enemy_strike_after_wait(object, ANIMATION_RESTART | 32);
}

/* At the animation's event, puts on the hit box of the shovel. */
void shovel_goon_hit(struct object *object)
{
	if (!(object->animation_flags & ANIMATION_MARK))
		return;
	take_hit_box(object, shovel_goon_hit_box);
	object->action_step++;
}

/* Starts the quick umbrella strike facing its target. */
void umbrella_goon_quick_swing(struct object *object)
{
	object->animation = ANIMATION_RESTART | 17;
	face_target(object);
	object->action_step++;
}

/* At the animation's event, puts on the hit box of the quick umbrella strike. */
void umbrella_goon_quick_hit(struct object *object)
{
	if (!(object->animation_flags & ANIMATION_MARK))
		return;
	take_hit_box(object, umbrella_goon_quick_hit_box);
	object->action_step++;
}

/* Starts the long umbrella strike facing its target. */
void umbrella_goon_long_swing(struct object *object)
{
	object->animation = ANIMATION_RESTART | 18;
	face_target(object);
	object->action_step++;
}

/* At the animation's event, puts on the umbrella's long hit box, held for 16 frames. */
void umbrella_goon_long_hit(struct object *object)
{
	if (!(object->animation_flags & ANIMATION_MARK))
		return;
	take_hit_box(object, umbrella_goon_long_hit_box);
	object->timer = 16;
	object->action_step++;
}

/* When the long strike's time is up, goes back to the hit box of its body and plays the recovery. */
void umbrella_goon_long_recover(struct object *object)
{
	if (--object->timer != 0)
		return;
	take_hit_box(object, armed_goon_body_box);
	object->animation = ANIMATION_RESTART | 37;
	object->action_step++;
}

/* The umbrella goon's long strike, fourth step: done. */
void umbrella_goon_long_end(struct object *object)
{
	object->state = ENEMY_THINK;
	object->timer = 0;
}

/* Starts the umbrella strike facing its target. */
void umbrella_goon_swing(struct object *object)
{
	object->animation = ANIMATION_RESTART | 32;
	face_target(object);
	object->action_step++;
}

/* At the animation's event, puts on the hit box of the umbrella. */
void umbrella_goon_hit(struct object *object)
{
	if (!(object->animation_flags & ANIMATION_MARK))
		return;
	take_hit_box(object, umbrella_goon_hit_box);
	object->action_step++;
}

/* Faces its target and, standing, shows its run animation for 8 frames. */
void umbrella_goon_charge_start(struct object *object)
{
	face_target(object);
	object->animation = ANIMATION_RESTART | 16;
	object->timer = 8;
	object->action_step++;
}

/* After 8 frames puts out the umbrella's hit box and runs through. */
void umbrella_goon_charge_hit(struct object *object)
{
	if (--object->timer != 0)
		return;
	take_hit_box(object, umbrella_goon_charge_hit_box);
	goon_run_through(object);
}

/* Runs on the way it faces for 8 frames plus an eighth of the x distance to its target. */
void goon_run_through(struct object *object)
{
	object->timer = object->target_dx / 8 + 8;
	object->y_speed = 0;
	object->x_speed = PIXELS(2);
	if (object->attributes & OBJECT_FACES_LEFT)
		object->x_speed = -object->x_speed;
	object->action_step++;
}

/* After its run back to its body's hit box, done. */
void goon_run_through_end(struct object *object)
{
	if (--object->timer != 0)
		return;
	take_hit_box(object, armed_goon_body_box);
	object->state = ENEMY_THINK;
	object->timer = 0;
}

/* Starts the running strike facing its target. */
void goon_strike_and_run_swing(struct object *object)
{
	face_target(object);
	object->animation = ANIMATION_RESTART | 36;
	object->timer = 8;
	object->action_step++;
}

/* After 8 frames puts on the hit box of its strike and runs through. */
void goon_strike_and_run_hit(struct object *object)
{
	if (--object->timer != 0)
		return;
	take_hit_box(object, goon_strike_and_run_hit_box);
	goon_run_through(object);
}

/* Winds up to throw its hat, facing its target. */
void hat_goon_throw_start(struct object *object)
{
	object->animation = ANIMATION_RESTART | 43;
	object->action_step++;
	face_target(object);
}

/* At the animation's event throws its hat and keeps it in hat; with no room for it, done. */
void hat_goon_throw_release(struct object *object)
{
	if (!(object->animation_flags & ANIMATION_MARK))
		return;
	struct object *hat = spawn_list_2_child(object, hat_goon_throw_release_child);
	if (hat == NULL)
	{
		object->state = ENEMY_THINK;
		object->timer = 0;
		return;
	}
	if (!game_rules.straight_hats)
		object->hat_goon_throw.hat = hat;
	object->timer = game_rules.straight_hats ? 16 : 48;
	object->action_step++;
}

/* Done once the hat is gone; after 48 frames it catches it. */
void hat_goon_throw_wait(struct object *object)
{
	if (!game_rules.straight_hats && object->hat_goon_throw.hat->flags == OBJECT_FREE)
	{
		object->state = ENEMY_THINK;
		object->timer = 0;
		return;
	}
	if (--object->timer == 0)
	{
		object->animation = ANIMATION_RESTART | 44;
		object->action_step++;
	}
}
