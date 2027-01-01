/**
 *    Name:        enemies/ninja.c
 *    Description: stage 7's ninjas, their ways in, their actions and their star
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    01-01-2027
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (Konami, 1991), decompiled into C by tools/decompile.py with the names of
 *    symbols.txt.
 */
#include "game.h"

/* Runs a ninja of stage 7: setup, way in and shared enemy steps, checking its hits and removing it off
   screen; once the ninjas are dismissed it leaves in smoke. */
void ninja_update(struct object *object, uint8_t state)
{
	switch (state)
	{
	case NINJA_SETUP:
		ninja_setup(object);
		break;
	case NINJA_COME_IN:
		ninja_come_in(object);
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
	case NINJA_LEAVE:
		ninja_leave(object);
		break;
	}
	enemy_check_hit(object);
	enemy_remove_off_screen(object);
	if (game.ninjas_dismissed && object->flags != OBJECT_FREE && object->state != NINJA_LEAVE)
	{
		object->state = NINJA_LEAVE;
		object->action = 0;
		object->action_step = 0;
		object->x_speed = 0;
		object->y_speed = 0;
		object->z_speed = 0;
		object->flags = OBJECT_SHOWN;
	}
}

/* The ninjas' crouching strike, by its step: it crouches for a wait (ninja_attack_delays_by_players),
   then strikes. */
void ninja_crouch_strike_action(struct object *object, uint8_t step)
{
	switch (step)
	{
	case NINJA_CROUCH:
		ninja_crouch(object);
		return;
	case NINJA_CROUCH_STRIKE_START:
		ninja_crouch_strike_start(object);
		return;
	case NINJA_CROUCH_STRIKE_HIT:
		ninja_crouch_strike_hit(object);
		return;
	case NINJA_CROUCH_STRIKE_ATTACK_RECOVER:
		ninja_attack_recover(object);
		return;
	case NINJA_CROUCH_STRIKE_ATTACK_END:
		enemy_end_action_with_animation(object);
		return;
	}
	unreachable();
}

/* The ninjas' slash by its step, striking on the animation's marked frame. */
void ninja_slash_action(struct object *object, uint8_t step)
{
	switch (step)
	{
	case NINJA_SLASH_START:
		ninja_slash_start(object);
		return;
	case NINJA_SLASH_HIT:
		ninja_slash_hit(object);
		return;
	case NINJA_ATTACK_RECOVER:
		ninja_attack_recover(object);
		return;
	case NINJA_ATTACK_END:
		enemy_end_action_with_animation(object);
		return;
	}
	unreachable();
}

/* The ninjas throw a star on the animation's marked frame, by the step of this action. */
void ninja_throw_action(struct object *object, uint8_t step)
{
	switch (step)
	{
	case NINJA_THROW_START:
		ninja_throw_start(object);
		return;
	case NINJA_THROW_RELEASE:
		ninja_throw_release(object);
		return;
	case NINJA_THROW_ATTACK_END:
		enemy_end_action_with_animation(object);
		return;
	}
	unreachable();
}

/* Runs a ninja's thrown star by its step; it goes when it hits something, leaves its floor or the
   screen. */
void ninja_star_update(struct object *object, uint8_t state)
{
	switch (state)
	{
	case NINJA_STAR_SETUP:
		ninja_star_setup(object);
		break;
	case NINJA_STAR_FLY:
		ninja_star_fly();
		break;
	}
	remove_off_screen(object, false);
	uint8_t flags = object->flags;
	if (flags == OBJECT_FREE)
		return;
	if (flags & OBJECT_WAS_HIT)
		object->flags = OBJECT_FREE;
	else
	{
		uint8_t cell = floor_at_offset(object, 0);

		if ((cell & 0x80) || object->floor_z < FLOOR_HEIGHT(cell))
			object->flags = OBJECT_FREE;
	}
}

/* The ninjas' high jump at the player, striking on the way down, by its step. */
void ninja_jump_attack_action(struct object *object, uint8_t step)
{
	switch (step)
	{
	case NINJA_JUMP_ATTACK_START:
		ninja_jump_attack_start(object);
		return;
	case NINJA_JUMP_ATTACK_TAKE_OFF:
		ninja_jump_attack_take_off(object);
		return;
	case NINJA_JUMP_ATTACK_SPIN:
		ninja_jump_attack_spin(object);
		return;
	case NINJA_JUMP_ATTACK_DIVE:
		ninja_jump_attack_dive(object);
		return;
	case NINJA_JUMP_ATTACK_FALL:
		ninja_jump_attack_fall(object);
		return;
	}
	unreachable();
}

/* The ninja runs at the player and leaps into a slash, bouncing off the screen's edge, by its step. */
void ninja_rush_action(struct object *object, uint8_t step)
{
	switch (step)
	{
	case NINJA_RUSH_START:
		ninja_rush_start(object);
		return;
	case NINJA_RUSH_RUN:
		ninja_rush_run(object);
		return;
	case NINJA_RUSH_LEAP:
		ninja_rush_leap(object);
		return;
	case NINJA_RUSH_END:
		enemy_end_action_with_animation(object);
		return;
	}
	unreachable();
}

/* The ninjas' hopping strike, by its step: a strike while it hops back. */
void ninja_hop_strike_action(struct object *object, uint8_t step)
{
	switch (step)
	{
	case NINJA_HOP_STRIKE_START:
		ninja_hop_strike_start(object);
		return;
	case NINJA_HOP_STRIKE_HIT:
		ninja_hop_strike_hit(object);
		return;
	case NINJA_ATTACK_RECOVER:
		ninja_attack_recover(object);
		return;
	case NINJA_ATTACK_END:
		enemy_end_action_with_animation(object);
		return;
	}
	unreachable();
}

/* Runs a ninja that only fights hand to hand (stage 7) by its step; checks its hits and removes it off
   screen. */
void ninja_fighter_update(struct object *object, uint8_t state)
{
	switch (state)
	{
	case NINJA_FIGHTER_SETUP:
		ninja_fighter_setup(object);
		break;
	case NINJA_COME_IN:
		ninja_come_in(object);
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

/* The ninjas' vanishing, by its step: it vanishes in a puff of smoke, moves hidden toward the player and
   appears again. */
void ninja_vanish_action(struct object *object, uint8_t step)
{
	switch (step)
	{
	case NINJA_VANISH_START:
		ninja_vanish_start(object);
		return;
	case NINJA_VANISH_PUFF:
		ninja_vanish_puff(object);
		return;
	case NINJA_VANISH_MOVE:
		ninja_vanish_move(object);
		return;
	case NINJA_VANISH_REAPPEAR:
		ninja_vanish_reappear(object);
		return;
	case NINJA_VANISH_SOLID:
		ninja_vanish_solid(object);
		return;
	case NINJA_VANISH_END:
		enemy_end_action_with_animation(object);
		return;
	}
	unreachable();
}

/* Runs a ninja that throws stars (stage 7) by its step; checks its hits and removes it off screen. */
void ninja_thrower_update(struct object *object, uint8_t state)
{
	switch (state)
	{
	case NINJA_THROWER_SETUP:
		ninja_thrower_setup(object);
		break;
	case NINJA_COME_IN:
		ninja_come_in(object);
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

/* Sets a star-throwing ninja up with its behaviour ninja_thrower_behaviour. */
void ninja_thrower_setup(struct object *object)
{
	start_object_from_setup(object, ninja_object_setup);
	object->behaviour = ninja_thrower_behaviour;
	object->attributes = (object->attributes & OBJECT_PRIORITY) | OBJECT_OWN_COLOUR | 6;
	ninja_setup_common(object);
}

/* Sets a hand-to-hand ninja up with its behaviour ninja_fighter_behaviour. */
void ninja_fighter_setup(struct object *object)
{
	start_object_from_setup(object, ninja_object_setup);
	object->behaviour = ninja_fighter_behaviour;
	object->attributes = (object->attributes & OBJECT_PRIORITY) | OBJECT_OWN_COLOUR | 6;
	ninja_setup_common(object);
}

/* The ninja called away, by its action_step: it vanishes in smoke. */
void ninja_leave(struct object *object)
{
	switch (object->action_step)
	{
	case NINJA_LEAVE_START:
		ninja_leave_start(object);
		return;
	case NINJA_LEAVE_END:
		ninja_leave_end(object);
		return;
	}
}

/* Plays the ninja vanishing in a puff of smoke. */
void ninja_leave_start(struct object *object)
{
	object->animation = ANIMATION_RESTART | 21;
	object->action_step++;
}

/* Frees the ninja's slot when the smoke ends. */
void ninja_leave_end(struct object *object)
{
	if (object->animation_flags & ANIMATION_ENDED)
		object->flags = OBJECT_FREE;
}

/* Sets a ninja up with its behaviour and what all the ninjas share. */
void ninja_setup(struct object *object)
{
	start_object_from_setup(object, ninja_object_setup);
	object->behaviour = ninja_behaviour;
	ninja_setup_common(object);
}

/* The ninjas' common setup: turned to the nearest player; with a parameter of 0 it fights at once,
   another stays hidden for its way in. */
void ninja_setup_common(struct object *object)
{
	object->enemy_class = ENEMY_CLASS_GOON;
	enemy_look_at_target(object, enemy_target_nearest_player(object));
	object->ninja.vanishes = 1;
	if (enemy_start_fighting(object))
		return;
	object->flags = OBJECT_HIDDEN;
	object->state++;
}

/* The ninja's way in, by its action_step (ninja_entrance_steps gives the step it starts at). */
void ninja_come_in(struct object *object)
{
	switch (object->action_step)
	{
	case NINJA_CHOOSE_ENTRANCE:
		ninja_choose_entrance(object);
		return;
	case NINJA_RUN_IN:
		ninja_run_in(object);
		return;
	case NINJA_RUN_IN_END:
		ninja_run_in_end(object);
		return;
	case NINJA_APPEAR:
	case NINJA_APPEAR_2:
		ninja_appear(object);
		return;
	case NINJA_APPEAR_END:
		ninja_appear_end(object);
		return;
	case NINJA_RISE_IN:
		ninja_rise_in(object);
		return;
	case NINJA_DROP_FORWARD:
		ninja_drop_forward(object);
		return;
	case NINJA_DROP_LAND:
		ninja_drop_land(object);
		return;
	case NINJA_LEAP_IN:
		ninja_leap_in(object);
		return;
	case NINJA_LEAP_FORWARD:
		ninja_leap_forward(object);
		return;
	case NINJA_LEAP_STOP_FORWARD:
	case NINJA_LEAP_STOP_FORWARD_2:
		ninja_leap_stop_forward(object);
		return;
	case NINJA_LEAP_LAND:
	case NINJA_LEAP_LAND_2:
		ninja_leap_land(object);
		return;
	case NINJA_RUN_AND_JUMP_IN:
		ninja_run_and_jump_in(object);
		return;
	case NINJA_JUMP_ONTO_LEDGE:
		ninja_jump_onto_ledge(object);
		return;
	case NINJA_JUMP_BACK:
		ninja_jump_back(object);
		return;
	case NINJA_SPLIT:
		ninja_split(object);
		return;
	case NINJA_SPLIT_MOVE:
		ninja_split_move(object);
		return;
	case NINJA_SPLIT_FLICKER:
		ninja_split_flicker(object);
		return;
	case NINJA_SPLIT_COPY:
		ninja_split_copy(object);
		return;
	case NINJA_WAIT_TO_STEP_OUT:
		ninja_wait_to_step_out(object);
		return;
	case NINJA_STEP_OUT:
		ninja_step_out(object);
		return;
	case NINJA_STEP_OUT_END:
		ninja_step_out_end(object);
		return;
	case NINJA_DASH_IN:
		ninja_dash_in(object);
		return;
	case NINJA_DASH_IN_END:
		ninja_dash_in_end(object);
		return;
	case NINJA_FALL_IN:
		ninja_fall_in(object);
		return;
	case NINJA_FALL_IN_LAND:
		ninja_fall_in_land(object);
		return;
	}
}

/* Takes the step the ninja's way in starts at from ninja_entrance_steps by its parameter. */
void ninja_choose_entrance(struct object *object)
{
	object->action_step = ninja_entrance_steps[object->parameter];
	object->parameter = 0;
}

/* Runs across toward its target with an animation. */
static void ninja_run_at_target(struct object *object, uint8_t animation)
{
	object->animation = animation;
	object->x_speed = PIXELS(2);
	if (object->target_direction >= TURN / 4 && object->target_direction < (TURN * 3) / 4)
		object->x_speed = -object->x_speed;
	object->action_step++;
	face_movement(object);
}

/* Shows the ninja running in at its player for 48 frames. */
void ninja_run_in(struct object *object)
{
	object->flags = OBJECT_SHOWN | OBJECT_HITTABLE;
	object->timer = 48;
	ninja_run_at_target(object, ANIMATION_RESTART | 16);
}

/* Counts the run down, then lets the ninja fight. */
void ninja_run_in_end(struct object *object)
{
	if (--object->timer == 0)
		object->state++;
}

/* Shows the ninja appearing in a puff of smoke, with its sound. */
void ninja_appear(struct object *object)
{
	object->flags = OBJECT_SHOWN;
	object->animation = ANIMATION_RESTART | 22;
	object->action_step++;
	queue_sound(SOUND_BURST);
}

/* When the smoke ends, makes the ninja hittable and lets it fight. */
void ninja_appear_end(struct object *object)
{
	if (object->animation_flags & ANIMATION_ENDED)
	{
		object->flags = OBJECT_SHOWN | OBJECT_HITTABLE;
		object->state++;
	}
}

/* Shows the ninja rising slowly, drawn far back, for 128 frames. */
void ninja_rise_in(struct object *object)
{
	object->flags = OBJECT_SHOWN;
	object->attributes = (object->attributes & ~OBJECT_PRIORITY) | OBJECT_PRIORITY_2;
	object->animation = ANIMATION_RESTART | 38;
	object->z_speed = PIXELS(1);
	object->timer = 128;
	object->action_step++;
}

/* Counts down, then jumps the ninja toward the front. */
void ninja_drop_forward(struct object *object)
{
	if (--object->timer == 0)
	{
		object->attributes = (object->attributes & ~OBJECT_PRIORITY) | OBJECT_PRIORITY_1;
		object->y_speed = -PIXELS(2);
		object->z_speed = PIXELS(1);
		object->animation = ANIMATION_RESTART | 4;
		object->action_step++;
	}
}

/* Pulls the ninja down onto the floor under it; when it lands it can be hit and fights. */
void ninja_drop_land(struct object *object)
{
	object->z_speed -= PIXELS(1) / 8;
	if (land_if_falling(object))
	{
		object->flags = OBJECT_SHOWN | OBJECT_HITTABLE;
		object->y_speed = 0;
		object->state++;
		return;
	}
	if (object->y_speed == 0)
		return;
	uint8_t cell = floor_at_offset(object, 0);
	if (!(cell & 0x80))
	{
		object->floor_z = FLOOR_HEIGHT(cell);
		object->y_speed = 0;
	}
}

/* Shows the ninja leaping in high from behind. */
void ninja_leap_in(struct object *object)
{
	object->flags = OBJECT_SHOWN;
	object->attributes = (object->attributes & ~OBJECT_PRIORITY) | OBJECT_PRIORITY_2;
	object->animation = ANIMATION_RESTART | 4;
	object->z_speed = PIXELS(6);
	object->action_step++;
}

/* Moves the leaping ninja toward the front. */
void ninja_leap_forward(struct object *object)
{
	object->y_speed = -PIXELS(2);
	ninja_leap_find_floor(object);
}

/* Takes the floor under the leaping ninja once it is below its height. */
void ninja_leap_find_floor(struct object *object)
{
	uint8_t cell = floor_at_offset(object, 0);

	if (cell & 0x80)
	{
		ninja_leap_land(object);
		return;
	}
	uint8_t floor_z = FLOOR_HEIGHT(cell);
	if (object->z <= floor_z)
	{
		ninja_leap_stop_forward(object);
		return;
	}
	object->floor_z = floor_z;
	object->flags = OBJECT_SHOWN | OBJECT_IN_AIR;
	object->attributes = (object->attributes & ~OBJECT_PRIORITY) | OBJECT_PRIORITY_1;
	object->action_step++;
}

/* Stops the ninja's move toward the front and lets it fall. */
void ninja_leap_stop_forward(struct object *object)
{
	object->y_speed = 0;
	ninja_leap_land(object);
}

/* Pulls the ninja down until it lands crouching, then lets it fight. */
void ninja_leap_land(struct object *object)
{
	object->z_speed -= PIXELS(1) / 8;
	if (land_if_falling(object))
	{
		object->animation = ANIMATION_RESTART | 30;
		object->flags = OBJECT_SHOWN | OBJECT_HITTABLE;
		object->state++;
	}
}

/* Shows the ninja running in from the side for 32 frames. */
void ninja_run_and_jump_in(struct object *object)
{
	object->flags = OBJECT_SHOWN;
	object->attributes = (object->attributes & ~OBJECT_PRIORITY) | OBJECT_PRIORITY_1;
	object->timer = 32;
	object->animation = ANIMATION_RESTART | 16;
	object->x_speed = PIXELS(2);
	if (object->x >= 224)
		object->x_speed = -object->x_speed;
	object->action_step++;
	face_movement(object);
}

/* Counts the run down, then jumps the ninja up toward a floor 32 high. */
void ninja_jump_onto_ledge(struct object *object)
{
	if (--object->timer == 0)
	{
		object->x_speed = 0;
		object->z_speed = PIXELS(4);
		object->animation = ANIMATION_RESTART | 24;
		object->floor_z = 32;
		object->action_step++;
	}
}

/* Moves the jumping ninja toward the back once it is high enough. */
void ninja_jump_back(struct object *object)
{
	if (object->z < 0 || object->z >= 40)
		object->y_speed = PIXELS(4);
	ninja_leap_find_floor(object);
}

/* When its animation ends, puts in another ninja at its place; with no free slot it fights at once. */
void ninja_split(struct object *object)
{
	if (!(object->animation_flags & ANIMATION_ENDED))
		return;
	if (spawn_child_object(object, ninja_split_child) == NULL)
	{
		object->flags = OBJECT_SHOWN | OBJECT_HITTABLE;
		object->state++;
		return;
	}
	object->action_step++;
}

/* Moves the ninja right for 64 frames with a sound. */
void ninja_split_move(struct object *object)
{
	queue_sound(SOUND_NINJA_SPLITS);
	object->timer = 64;
	object->x_speed = PIXELS(1);
	object->action_step++;
}

/* Flickers the ninja in and out of sight, then makes it hittable and lets it fight. */
void ninja_split_flicker(struct object *object)
{
	object->flags ^= OBJECT_SHOWN | OBJECT_INVULNERABLE;
	if (--object->timer == 0)
	{
		object->flags = OBJECT_SHOWN | OBJECT_HITTABLE;
		object->state++;
	}
}

/* The ninja put in by another: shows it leaving the first one, moving left, flickering. */
void ninja_split_copy(struct object *object)
{
	object->flags = OBJECT_SHOWN;
	object->animation = ANIMATION_RESTART | 23;
	object->timer = 64;
	object->x_speed = -PIXELS(1);
	object->action_step--;
}

/* Waits 8 frames. */
void ninja_wait_to_step_out(struct object *object)
{
	object->timer = 8;
	object->action_step++;
}

/* Counts down, then shows the ninja walking toward the front. */
void ninja_step_out(struct object *object)
{
	if (--object->timer == 0)
	{
		object->flags = OBJECT_SHOWN;
		object->animation = ANIMATION_RESTART | 1;
		object->y_speed = -PIXELS(1);
		object->action_step++;
	}
}

/* Once the ninja is on a floor, makes it hittable and lets it fight. */
void ninja_step_out_end(struct object *object)
{
	if (!(floor_at_offset(object, 0) & 0x80))
	{
		object->flags = OBJECT_SHOWN | OBJECT_HITTABLE;
		object->state++;
	}
}

/* Shows the ninja dashing in at its player for three runs of its animation. */
void ninja_dash_in(struct object *object)
{
	object->flags = OBJECT_SHOWN | OBJECT_HITTABLE;
	object->ninja.loops = 3;
	ninja_run_at_target(object, ANIMATION_RESTART | 34);
}

/* Counts the dash's runs down, then stops the ninja and lets it fight. */
void ninja_dash_in_end(struct object *object)
{
	if (object->animation_flags & ANIMATION_ENDED)
	{
		if (--object->ninja.loops == 0)
		{
			object->x_speed = 0;
			object->state++;
		}
	}
}

/* Shows the ninja falling in, facing the nearest player, onto the floor under it. */
void ninja_fall_in(struct object *object)
{
	object->flags = OBJECT_SHOWN | OBJECT_HITTABLE | OBJECT_IN_AIR;
	object->animation = ANIMATION_RESTART | 4;
	enemy_look_at_target(object, enemy_target_nearest_player(object));
	uint8_t cell = floor_at_offset(object, 0);
	object->floor_z = FLOOR_HEIGHT(cell);
	object->action_step++;
	enemy_face_target(object);
}

/* Pulls the ninja down until it lands, then lets it fight. */
void ninja_fall_in_land(struct object *object)
{
	object->z_speed -= PIXELS(1) / 8;
	if (land_if_falling(object))
		object->state++;
}

/* Starts the ninja's strike, turned to its player. */
void ninja_hop_strike_start(struct object *object)
{
	object->animation = ANIMATION_RESTART | 25;
	object->action_step++;
	face_target(object);
}

/* On the marked frame, hops the ninja back with its attacking hit box. */
void ninja_hop_strike_hit(struct object *object)
{
	if (!(object->animation_flags & ANIMATION_MARK))
		return;
	object->action_step++;
	object->x_speed = PIXELS(2);
	if (!(object->attributes & OBJECT_FACES_LEFT))
		object->x_speed = -object->x_speed;
	take_hit_box(object, ninja_hop_strike_and_slash_hit_box);
}

/* Starts the ninja's throw, turned to its player. */
void ninja_throw_start(struct object *object)
{
	object->animation = ANIMATION_RESTART | 18;
	object->action_step++;
	face_target(object);
}

/* On the animation's marked frame, the ninja puts in its throwing star. */
void ninja_throw_release(struct object *object)
{
	if (!(object->animation_flags & ANIMATION_MARK))
		return;
	object->action_step++;
	spawn_list_2_child(object, ninja_throw_release_child);
}

/* Sets the star up on its thrower's floor, flying fast the way it faces. */
void ninja_star_setup(struct object *object)
{
	start_object_from_setup(object, ninja_star_object_setup);
	uint8_t next_floor_cell = object->next_floor_cell;
	if (!(next_floor_cell & 0x80))
		object->floor_z = FLOOR_HEIGHT(next_floor_cell);
	object->x_speed = PIXELS(4);
	if (object->attributes & OBJECT_FACES_LEFT)
		object->x_speed = -object->x_speed;
	object->state++;
	ninja_star_fly();
}

/* The star's flight: nothing to do, it moves by its speed. */
void ninja_star_fly(void)
{
}

/* Starts the ninja's slash, turned to its player. */
void ninja_slash_start(struct object *object)
{
	object->animation = ANIMATION_RESTART | 17;
	object->action_step++;
	face_target(object);
}

/* On the marked frame, gives the ninja its attacking hit box. */
void ninja_slash_hit(struct object *object)
{
	if (!(object->animation_flags & ANIMATION_MARK))
		return;
	object->action_step++;
	take_hit_box(object, ninja_hop_strike_and_slash_hit_box);
}

/* Shows the ninja crouching for the wait ninja_attack_delays_by_players gives. */
void ninja_crouch(struct object *object)
{
	object->animation = ANIMATION_RESTART | 39;
	object->timer = ninja_attack_delays_by_players[game.player_count];
	object->action_step++;
}

/* Counts the crouch down, then starts the strike, turned to its player. */
void ninja_crouch_strike_start(struct object *object)
{
	enemy_strike_after_wait(object, ANIMATION_RESTART | 36);
}

/* On the marked frame, gives the ninja its low attacking hit box. */
void ninja_crouch_strike_hit(struct object *object)
{
	if (!(object->animation_flags & ANIMATION_MARK))
		return;
	object->action_step++;
	take_hit_box(object, ninja_crouch_strike_hit_box);
}

/* Gives the ninja back its plain hit box and ends the action when the attack ends. */
void ninja_attack_recover(struct object *object)
{
	take_hit_box(object, ninja_body_box);
	object->action_step++;
	enemy_end_action_with_animation(object);
}

/* Crouches the ninja, turned to its player, keeping the direction to jump in. */
void ninja_jump_attack_start(struct object *object)
{
	object->animation = ANIMATION_RESTART | 26;
	face_target(object);
	enemy_look_at_target(object, object->target);
	object->ninja.jump_direction = object->target_direction;
	object->ninja.loops = 2;
	object->action_step++;
}

/* When the crouch ends, jumps the ninja high toward its player. */
void ninja_jump_attack_take_off(struct object *object)
{
	if (!(object->animation_flags & ANIMATION_ENDED))
		return;
	object->animation = ANIMATION_RESTART | 24;
	object->x_speed = PIXELS(1);
	if (object->ninja.jump_direction >= TURN / 4 && object->ninja.jump_direction < (TURN * 3) / 4)
		object->x_speed = -object->x_speed;
	object->z_speed = PIXELS(6);
	object->action_step++;
}

/* Plays the jump's somersault twice, then the dive. */
void ninja_jump_attack_spin(struct object *object)
{
	if (object->animation_flags & ANIMATION_ENDED)
	{
		if (--object->ninja.loops == 0)
		{
			object->animation = ANIMATION_RESTART | 28;
			object->action_step++;
		}
	}
	ninja_jump_attack_dive(object);
}

/* Pulls the diving ninja down, with its attacking hit box on the marked frame; near the floor it lands. */
void ninja_jump_attack_dive(struct object *object)
{
	uint16_t height = object->z - object->floor_z;

	if (height >= 4)
	{
		if (object->animation_flags & ANIMATION_MARK)
			take_hit_box(object, ninja_jump_attack_dive_box);
	}
	else
	{
		object->animation = ANIMATION_RESTART | 29;
		take_hit_box(object, ninja_body_box);
		object->action_step++;
	}
	ninja_jump_attack_land(object, object->z_speed - PIXELS(1) / 8);
}

/* Pulls the ninja down slowly. */
void ninja_jump_attack_fall(struct object *object)
{
	ninja_jump_attack_land(object, object->z_speed - PIXELS(1) / 16);
}

/* When the ninja lands, gives it back its plain hit box and ends the action. */
void ninja_jump_attack_land(struct object *object, int16_t z_speed)
{
	object->z_speed = z_speed;
	if (!land_if_falling(object))
		return;
	take_hit_box(object, ninja_body_box);
	object->animation = ANIMATION_RESTART | 29;
	object->state = ENEMY_THINK;
	object->timer = 0;
}

/* Near its player leaps at him at once; otherwise starts running at him. */
void ninja_rush_start(struct object *object)
{
	object->ninja.bounced = 0;
	uint16_t screen_offset = object->x - PAST_LEFT(0);
	if (screen_offset >= SCREEN_SPAN(0, 0))
		object->ninja.bounced++;
	if (object->target_dx >= 128)
	{
		object->animation = ANIMATION_RESTART | 34;
		object->action_step++;
	}
	else
	{
		object->animation = ANIMATION_RESTART | 24;
		object->z_speed = PIXELS(5);
		object->action_step = NINJA_RUSH_LEAP;
	}
	enemy_run_the_way_it_faces(object, PIXELS(2), 3);
}

/* Runs the ninja at its player; once near, leaps at him; after three runs of the animation gives up. */
void ninja_rush_run(struct object *object)
{
	if (!(object->animation_flags & ANIMATION_ENDED))
		return;
	if (object->target_dx >= 128)
	{
		if (--object->timer == 0)
			object->action_step = NINJA_RUSH_END;
		return;
	}
	object->z_speed = PIXELS(5);
	object->animation = ANIMATION_RESTART | 24;
	object->action_step++;
}

/* Pulls the leaping ninja down; it bounces once off the screen's edge, and when it lands it goes on with
   a slash. */
void CONSOLE_ORIGINAL(ninja_rush_leap)(struct object *object)
{
	object->z_speed -= PIXELS(1) / 8;
	if (land_if_falling(object))
	{
		object->x_speed = 0;
		object->action = ATTACK_NINJA_SLASH;
		object->action_step = 0;
		take_hit_box(object, ninja_body_box);
		return;
	}
	if (object->ninja.bounced || X_BETWEEN(object->x, PAST_LEFT(-8), PAST_RIGHT(-8)))
		return;
	object->x_speed = -object->x_speed;
	object->z_speed = PIXELS(2);
	object->animation = ANIMATION_RESTART | 4;
	take_hit_box(object, ninja_jump_attack_dive_box);
	object->ninja.bounced++;
	face_movement(object);
}

/* Starts the ninja vanishing in smoke. */
void ninja_vanish_start(struct object *object)
{
	object->animation = ANIMATION_RESTART | 21;
	object->action_step++;
}

/* On the marked frame, makes the ninja unhittable with the smoke's sound. */
void ninja_vanish_puff(struct object *object)
{
	if (!(object->animation_flags & ANIMATION_MARK))
		return;
	object->flags = OBJECT_SHOWN;
	object->action_step++;
	queue_sound(SOUND_BURST);
}

/* When the smoke ends, hides the ninja and moves it toward its player for 64 frames. */
void ninja_vanish_move(struct object *object)
{
	if (!(object->animation_flags & ANIMATION_ENDED))
		return;
	object->flags = OBJECT_HIDDEN;
	enemy_go_across_at_target(object, PIXELS(2), 64);
}

/* Counts the move down, then shows the ninja appearing in smoke, with its sound. */
void ninja_vanish_reappear(struct object *object)
{
	if (--object->timer != 0)
		return;
	object->x_speed = 0;
	object->flags = OBJECT_SHOWN;
	object->animation = ANIMATION_RESTART | 22;
	object->action_step++;
	queue_sound(SOUND_BURST);
}

/* On the marked frame, makes the ninja hittable again. */
void ninja_vanish_solid(struct object *object)
{
	if (object->animation_flags & ANIMATION_MARK)
	{
		object->flags = OBJECT_SHOWN | OBJECT_HITTABLE;
		object->action_step++;
	}
}
