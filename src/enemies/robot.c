/**
 *    Name:        enemies/robot.c
 *    Description: stage 7's robot, its actions, its pieces, sparks and launched part
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    01-01-2027
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (Konami, 1991), decompiled into C by tools/decompile.py with the names of
 *    symbols.txt.
 */
#include "game.h"

/* Runs the robot (stage 7) by its step: its setup, the shared enemy steps and its own hit reaction;
   checks its hits, removes it off screen and plays its footsteps while it walks. */
void robot_update(struct object *object, uint8_t state)
{
	switch (state)
	{
	case ROBOT_SETUP:
		robot_setup(object);
		break;
	case ENEMY_THINK:
		enemy_think(object);
		break;
	case ENEMY_ACT:
		enemy_attack(object);
		break;
	case ROBOT_HIT_REACTION:
		robot_hit_reaction(object);
		break;
	case ENEMY_CLIMB:
		enemy_climb(object);
		break;
	}
	enemy_check_hit(object);
	enemy_remove_off_screen(object);
	if (object->state != ENEMY_THINK || object->parameter != 3)
		return;
	uint8_t animation_now = object->animation;
	if (animation_now != (ANIMATION_RESTART | 7) && animation_now != ANIMATION_RESTART)
		return;
	queue_sound(SOUND_ROBOT_MOVES);
}

/* The robot turns to its player and gives its close shock, putting in sparks by
   robot_near_shock_sparks_by_frame. */
void robot_near_shock_action(struct object *object, uint8_t step)
{
	switch (step)
	{
	case ROBOT_NEAR_SHOCK_START:
		robot_near_shock_start(object);
		return;
	case ROBOT_NEAR_SHOCK_SPARKS:
		robot_near_shock_sparks(object);
		return;
	case ROBOT_ATTACK_END:
		robot_attack_end(object);
		return;
	}
	unreachable();
}

/* The robot turns to its player and gives its long-range shock, putting in sparks by
   robot_far_shock_sparks_by_frame. */
void robot_far_shock_action(struct object *object, uint8_t step)
{
	switch (step)
	{
	case ROBOT_FAR_SHOCK_START:
		robot_far_shock_start(object);
		return;
	case ROBOT_FAR_SHOCK_SPARKS:
		robot_far_shock_sparks(object);
		return;
	case ROBOT_ATTACK_END:
		robot_attack_end(object);
		return;
	}
	unreachable();
}

/* The robot's punches, by its step: two blows on the animation's marked frames, flashing while it cannot
   be hurt. */
void robot_punch_action(struct object *object, uint8_t step)
{
	switch (step)
	{
	case ROBOT_PUNCH_START:
		robot_punch_start(object);
		break;
	case ROBOT_PUNCH_FIRST_HIT:
		robot_punch_first_hit(object);
		break;
	case ROBOT_PUNCH_RECOVER:
		robot_punch_recover(object);
		break;
	case ROBOT_PUNCH_SECOND_HIT:
		robot_punch_second_hit(object);
		break;
	case ROBOT_PUNCH_RECOVER_AGAIN:
		robot_punch_recover_again(object);
		break;
	case ROBOT_PUNCH_ATTACK_END_WITH_ANIMATION:
		robot_attack_end_with_animation(object);
		break;
	}
	if (object->robot.flashing)
		robot_flash(object);
}

/* The robot's combo, by its step: a pause, two shocks, another pause, a turn and two more shocks. */
void robot_combo_action(struct object *object, uint8_t step)
{
	switch (step)
	{
	case ROBOT_COMBO_WIND_UP:
		robot_combo_wind_up(object);
		return;
	case ROBOT_COMBO_READY:
	case ROBOT_COMBO_READY_2:
		robot_combo_ready(object);
		return;
	case ROBOT_NEAR_SHOCK_BEGIN:
	case ROBOT_NEAR_SHOCK_BEGIN_2:
		robot_near_shock_begin(object);
		return;
	case ROBOT_COMBO_NEAR_SHOCK_SPARKS:
	case ROBOT_COMBO_NEAR_SHOCK_SPARKS_2:
		robot_near_shock_sparks(object);
		return;
	case ROBOT_FAR_SHOCK_BEGIN:
	case ROBOT_FAR_SHOCK_BEGIN_2:
		robot_far_shock_begin(object);
		return;
	case ROBOT_COMBO_FAR_SHOCK_SPARKS:
	case ROBOT_COMBO_FAR_SHOCK_SPARKS_2:
		robot_far_shock_sparks(object);
		return;
	case ROBOT_COMBO_PAUSE:
		robot_combo_pause(object);
		return;
	case ROBOT_COMBO_TURN:
		robot_combo_turn(object);
		return;
	case ROBOT_COMBO_ATTACK_END_WITH_ANIMATION:
		robot_attack_end_with_animation(object);
		return;
	}
	unreachable();
}

/* The robot sends off one of its parts, which comes out toward the front of the screen, by the step of
   this action. */
void robot_launch_part_action(struct object *object, uint8_t step)
{
	switch (step)
	{
	case ROBOT_LAUNCH_PART_START:
		robot_launch_part_start(object);
		return;
	case ROBOT_LAUNCH_PART_RELEASE:
		robot_launch_part_release(object);
		return;
	case ROBOT_LAUNCH_PART_WAIT:
		robot_launch_part_wait(object);
		return;
	case ROBOT_LAUNCH_PART_ATTACK_END_WITH_ANIMATION:
		robot_attack_end_with_animation(object);
		return;
	}
	unreachable();
}

/* Runs the part the robot sends off by its step: it comes out toward the front of the screen, growing,
   and goes. */
void robot_part_update(struct object *object, uint8_t state)
{
	switch (state)
	{
	case ROBOT_PART_SETUP:
		robot_part_setup(object);
		return;
	case ROBOT_PART_LAUNCH:
		robot_part_launch(object);
		return;
	case ROBOT_PART_FLY_AWAY:
		robot_part_fly_away(object);
		return;
	}
	unreachable();
}

/* Runs a piece of the beaten robot by its step: it flies up, falls, bounces once and bursts into sparks. */
void robot_piece_update(struct object *object, uint8_t state)
{
	switch (state)
	{
	case ROBOT_PIECE_SETUP:
		robot_piece_setup(object);
		return;
	case ROBOT_PIECE_WAIT:
		robot_piece_wait(object);
		return;
	case ROBOT_PIECE_FALL:
		robot_piece_fall(object);
		return;
	case ROBOT_PIECE_BOUNCE:
		robot_piece_bounce(object);
		return;
	case ROBOT_PIECE_BURST:
		robot_piece_burst(object);
		return;
	}
	unreachable();
}

/* Runs a spark of the robot's shock by its step: it lasts the frames hit_spark_times gives by its
   parameter. */
void robot_spark_update(struct object *object, uint8_t state)
{
	switch (state)
	{
	case ROBOT_SPARK_SETUP:
		robot_spark_setup(object);
		return;
	case ROBOT_SPARK_FADE:
		robot_spark_fade(object);
		return;
	}
	unreachable();
}

/* The robot steps forward with a shock that puts in sparks by robot_advance_shock_sparks_by_frame. */
void robot_advance_shock_action(struct object *object, uint8_t step)
{
	switch (step)
	{
	case ROBOT_ADVANCE_SHOCK_START:
		robot_advance_shock_start(object);
		return;
	case ROBOT_ADVANCE_SHOCK_SPARKS:
		robot_advance_shock_sparks(object);
		return;
	case ROBOT_ATTACK_END:
		robot_attack_end(object);
		return;
	}
	unreachable();
}

/* Sets a robot piece up, hidden, with its rise, wait, animation and direction from robot_pieces. */
void robot_piece_setup(struct object *object)
{
	start_object_from_setup(object, robot_piece_object_setup);
	object->flags = OBJECT_HIDDEN;
	object->kind = KIND_ROBOT;
	const struct robot_piece *piece = &robot_pieces[object->parameter];
	object->z_speed = PIXELS(piece->rise);
	object->timer = piece->wait;
	object->animation = piece->animation | ANIMATION_RESTART;
	set_speeds_from_direction(object, piece->direction, WALK_HALF_PIXELS(2));
	object->state++;
}

/* Counts the piece's wait down, then shows it. */
void robot_piece_wait(struct object *object)
{
	if (--object->timer == 0)
	{
		object->flags = OBJECT_SHOWN | OBJECT_IN_AIR;
		object->state++;
	}
}

/* Pulls the piece down; when it lands it bounces once. */
void robot_piece_fall(struct object *object)
{
	object->z_speed -= PIXELS(1) / 4;
	if (land_if_falling(object))
	{
		object->z_speed = PIXELS(2);
		object->state++;
	}
	robot_piece_bounce_off_walls(object);
}

/* Pulls the bouncing piece down; when it lands it stops and turns into sparks. */
void robot_piece_bounce(struct object *object)
{
	object->z_speed -= PIXELS(3) / 16;
	if (land_if_falling(object))
	{
		object->x_speed = 0;
		object->y_speed = 0;
		object->kind = KIND_HIT_SPARKS;
		object->animation = ANIMATION_RESTART;
		object->state++;
	}
	robot_piece_bounce_off_walls(object);
}

/* Turns the piece's speeds back where it meets the stage's edges. */
void robot_piece_bounce_off_walls(struct object *object)
{
	if (floor_ahead_x(object) & 0x80)
		object->x_speed = -object->x_speed;
	if (floor_ahead_y(object) & 0x80)
		object->y_speed = -object->y_speed;
}

/* When the sparks end, frees the robot piece's slot; the first piece becomes instead the scrap the robot
   leaves. */
void robot_piece_burst(struct object *object)
{
	if (!(object->animation_flags & ANIMATION_ENDED))
		return;
	if (object->parameter == 0)
	{
		object->type = -11;
		object->state = 0;
		object->kind = KIND_HIT_SPARKS;
		object->animation = 32;
		object->parameter = 32;
		return;
	}
	object->flags = OBJECT_FREE;
}

/* Sets the spark up with the time it lasts from hit_spark_times. */
void robot_spark_setup(struct object *object)
{
	start_object_from_setup(object, robot_spark_object_setup);
	object->flags = OBJECT_HITTABLE;
	object->timer = hit_spark_times[object->parameter];
	object->state++;
}

/* Counts the spark's time down and frees its slot. */
void robot_spark_fade(struct object *object)
{
	if (--object->timer == 0)
		object->flags = OBJECT_FREE;
}

/* Sets the robot up with its behaviour robot_behaviour (less vitality with 1 or 3 players), turned to
   its player, fighting at once; sets the stage's part to 1 and starts its music. */
void robot_setup(struct object *object)
{
	start_object_from_setup(object, robot_object_setup);
	object->vitality = game_rules.enemy_balance ? 48 : 64;
	if (game.player_count & 1)
		object->vitality = game_rules.enemy_balance ? 32 : 48;
	enemy_look_at_target(object, enemy_target_nearest_player(object));
	object->robot.flashing = 1;
	object->behaviour = robot_behaviour;
	object->retarget_time = 16;
	object->attributes = (object->attributes & ~OBJECT_COLOUR) | 7;
	object->parameter = 0;
	object->state = ENEMY_THINK;
	game.stage_part = 1;
	queue_sound_unless_attract(SONG_STAGE_7_ALIENS);
}

/* Plays the robot's wind-up for 64 frames, with a sound. */
void robot_combo_wind_up(struct object *object)
{
	object->animation = ANIMATION_RESTART | 11;
	object->timer = 64;
	object->action_step++;
	queue_sound(SOUND_ROBOT_MOVES);
}

/* Counts the wind-up down, then makes the robot hittable. */
void robot_combo_ready(struct object *object)
{
	if (--object->timer == 0)
	{
		object->flags = OBJECT_SHOWN | OBJECT_HITTABLE;
		object->action_step++;
	}
}

/* Plays the robot's wind-up again for 32 frames, with a sound. */
void robot_combo_pause(struct object *object)
{
	object->animation = ANIMATION_RESTART | 11;
	object->timer = 32;
	object->action_step++;
	queue_sound(SOUND_ROBOT_MOVES);
}

/* Turns the robot round. */
void robot_combo_turn(struct object *object)
{
	object->attributes = (object->attributes & ~OBJECT_OWN_COLOUR) ^ OBJECT_FACES_LEFT;
	object->animation_flags |= ANIMATION_DRAW_NOW;
	object->action_step++;
}

/* Unused: when its animation ends the robot goes back to its usual colour and starts thinking. */
void unused_robot_fight_at_animation_end(struct object *object)
{
	if (!(object->animation_flags & ANIMATION_ENDED))
		return;
	object->attributes &= ~OBJECT_OWN_COLOUR;
	object->animation_flags |= ANIMATION_DRAW_NOW;
	object->state = 2;
	object->timer = 0;
}

/* Starts the robot's blows, turned to its player. */
void robot_punch_start(struct object *object)
{
	face_target(object);
	object->animation = ANIMATION_RESTART | 16;
	object->action_step++;
}

/* On the first marked frame, gives the robot its first attacking hit box. */
void robot_punch_first_hit(struct object *object)
{
	if (!(object->animation_flags & ANIMATION_MARK))
		return;
	object->action_step++;
	take_hit_box(object, robot_punch_first_hit_box);
}

/* Gives the robot back its plain hit box. */
void robot_punch_recover(struct object *object)
{
	take_hit_box(object, robot_body_box);
	object->action_step++;
	robot_punch_second_hit(object);
}

/* On the next marked frame, gives the robot its second attacking hit box. */
void robot_punch_second_hit(struct object *object)
{
	if (!(object->animation_flags & ANIMATION_MARK))
		return;
	object->action_step++;
	take_hit_box(object, robot_punch_second_hit_box);
}

/* Gives the robot back its plain hit box again. */
void robot_punch_recover_again(struct object *object)
{
	take_hit_box(object, robot_body_box);
	object->action_step++;
	robot_attack_end_with_animation(object);
}

/* Ends the robot's action when its animation ends. */
void robot_attack_end_with_animation(struct object *object)
{
	if (!(object->animation_flags & ANIMATION_ENDED))
		return;
	robot_attack_end(object);
}

/* Ends the robot's action: hittable again, no longer flashing. */
void robot_attack_end(struct object *object)
{
	object->robot.flashing = 0;
	object->flags = OBJECT_SHOWN | OBJECT_HITTABLE;
	object->attributes &= ~OBJECT_OWN_COLOUR;
	object->animation_flags |= ANIMATION_DRAW_NOW;
	object->state = ENEMY_THINK;
	object->timer = 0;
}

/* Flashes the robot a frame, out of the hits' reach. */
void robot_flash(struct object *object)
{
	object->attributes ^= OBJECT_OWN_COLOUR;
	object->animation_flags |= ANIMATION_DRAW_NOW;
	object->flags = OBJECT_SHOWN | OBJECT_HITTABLE | OBJECT_INVULNERABLE;
}

/* Starts the robot's shock, turned to its player, stepping forward. */
void robot_advance_shock_start(struct object *object)
{
	face_target(object);
	object->animation = ANIMATION_RESTART | 29;
	object->x_speed = PIXELS(1) / 2;
	if (object->attributes & OBJECT_FACES_LEFT)
		object->x_speed = -object->x_speed;
	object->action_step++;
}

/* On the advancing shock's marked frames puts in its sparks by robot_advance_shock_sparks_by_frame, with
   a sound on two of them; goes on when the animation ends. */
void robot_advance_shock_sparks(struct object *object)
{
	if (object->animation_flags & ANIMATION_MARK)
	{
		uint8_t animation_frame = object->frame;

		if (animation_frame == 6 || animation_frame == 14)
			queue_sound(SOUND_ROBOT_SPARKS);
		const struct child_object *sparks = robot_advance_shock_sparks_by_frame[object->frame];
		if (sparks != NULL)
			spawn_child_object(object, sparks);
	}
	if (object->animation_flags & ANIMATION_ENDED)
		object->action_step++;
}

/* Turns the robot to its player and starts the shock. */
void robot_near_shock_start(struct object *object)
{
	face_target(object);
	robot_near_shock_begin(object);
}

/* Starts the robot's shock at close range. */
void robot_near_shock_begin(struct object *object)
{
	object->animation = ANIMATION_RESTART | 18;
	object->action_step++;
}

/* On the shock's marked frames puts in its sparks by robot_near_shock_sparks_by_frame. */
void robot_near_shock_sparks(struct object *object)
{
	if (object->animation_flags & ANIMATION_MARK)
	{
		if (object->frame == 6)
			queue_sound(SOUND_ROBOT_SPARKS);
		const struct child_object *sparks = robot_near_shock_sparks_by_frame[object->frame];
		if (sparks != NULL)
			spawn_child_object(object, sparks);
	}
	if (object->animation_flags & ANIMATION_ENDED)
		object->action_step++;
}

/* Turns the robot to its player and starts the shock. */
void robot_far_shock_start(struct object *object)
{
	face_target(object);
	robot_far_shock_begin(object);
}

/* Starts the robot's shock at long range. */
void robot_far_shock_begin(struct object *object)
{
	object->animation = ANIMATION_RESTART | 17;
	object->action_step++;
}

/* On the shock's marked frames puts in its sparks by robot_far_shock_sparks_by_frame. */
void robot_far_shock_sparks(struct object *object)
{
	if (object->animation_flags & ANIMATION_MARK)
	{
		if (object->frame == 6)
			queue_sound(SOUND_ROBOT_SPARKS);
		const struct child_object *sparks = robot_far_shock_sparks_by_frame[object->frame];
		if (sparks != NULL)
			spawn_child_object(object, sparks);
	}
	if (object->animation_flags & ANIMATION_ENDED)
		object->action_step++;
}

/* The robot's own hit reaction, by its action_step. */
void robot_hit_reaction(struct object *object)
{
	switch (object->action_step)
	{
	case ROBOT_HIT_LAND:
		robot_hit_land(object);
		break;
	case ROBOT_HIT_STRIKE_BACK:
		robot_hit_strike_back(object);
		break;
	case ROBOT_HIT_STRIKE_BACK_RECOVER:
		robot_punch_recover(object);
		break;
	case ROBOT_HIT_STRIKE_BACK_SECOND:
		robot_punch_second_hit(object);
		break;
	case ROBOT_HIT_CHOOSE_ACTION:
		robot_hit_choose_action(object);
		break;
	case ROBOT_BREAK_DOWN:
		robot_break_down(object);
		break;
	case ROBOT_EXPLODE:
		robot_explode(object);
		break;
	}
	stop_beyond_screen_edge(object);
	check_floor(object);
}

/* Flashes the hit robot with the hit sound until it lands; beaten, it plays its breaking down, otherwise
   it strikes back. */
void robot_hit_land(struct object *object)
{
	robot_flash(object);
	take_hit_box(object, object->hit_box);
	queue_sound(SOUND_HIT);
	if (!apply_gravity(object))
		return;
	object->x_speed = 0;
	object->y_speed = 0;
	if (object->vitality != 0)
	{
		object->animation = ANIMATION_RESTART | 16;
		object->action_step++;
		return;
	}
	object->animation = ANIMATION_RESTART | 8;
	object->action_step = ROBOT_BREAK_DOWN;
}

/* Flashes the robot while its strike back reaches the first blow. */
void robot_hit_strike_back(struct object *object)
{
	robot_flash(object);
	robot_punch_first_hit(object);
}

/* When the strike back ends, takes the robot's next action and flags from robot_actions_after_hit and
   robot_status_after_hit and acts, marked to flash while it punches. */
void robot_hit_choose_action(struct object *object)
{
	take_hit_box(object, object->hit_box);
	if (object->animation_flags & ANIMATION_ENDED)
	{
		object->flags = OBJECT_SHOWN | OBJECT_HITTABLE | OBJECT_INVULNERABLE;
		object->robot.flashing = 0xC4;
		object->attributes &= ~OBJECT_OWN_COLOUR;
		object->animation_flags |= ANIMATION_DRAW_NOW;
		object->robot.hit_round--;
		uint8_t hit_index = object->robot.hit_round & 7;
		object->action = robot_actions_after_hit[hit_index];
		object->action_step = 0;
		object->flags = robot_status_after_hit[hit_index];
		object->state = ENEMY_ACT;
	}
}

/* Flashes the beaten robot until its breaking down ends, then waits 64 frames. */
void robot_break_down(struct object *object)
{
	robot_flash(object);
	if (object->animation_flags & ANIMATION_ENDED)
	{
		object->timer = 64;
		object->attributes &= ~OBJECT_OWN_COLOUR;
		object->animation_flags |= ANIMATION_DRAW_NOW;
		object->action_step++;
	}
}

/* Flashes the beaten robot for its wait, then bursts it into pieces and counts it beaten. */
void robot_explode(struct object *object)
{
	robot_flash(object);
	if (--object->timer != 0)
		return;
	robot_put_in_pieces(object);
	object->flags = OBJECT_FREE;
	enemy_mark_defeated(object);
}

/* Puts in the robot's 8 pieces, as many as there is room for, with the explosion's sound. */
void robot_put_in_pieces(struct object *object)
{
	queue_sound(SOUND_BREAKS_IN_PIECES);
	const struct child_object *child_record = robot_piece_children;
	for (uint8_t robot_pieces_left = 8; robot_pieces_left != 0; robot_pieces_left--)
	{
		if (spawn_child_object(object, child_record) == NULL)
			break;
		child_record++;
	}
}

/* Starts the robot's launch with a sound. */
void robot_launch_part_start(struct object *object)
{
	object->animation = ANIMATION_RESTART | 23;
	object->action_step++;
	queue_sound(SOUND_ROBOT_MOVES);
}

/* When the animation ends, makes the robot hittable, sends off one of its parts and waits 128 frames. */
void robot_launch_part_release(struct object *object)
{
	if (!(object->animation_flags & ANIMATION_ENDED))
		return;
	object->flags = OBJECT_SHOWN | OBJECT_HITTABLE;
	object->action_step++;
	object->timer = 128;
	spawn_list_2_child(object, robot_launch_part_release_child);
}

/* Counts the wait down and goes on with a sound. */
void robot_launch_part_wait(struct object *object)
{
	if (--object->timer != 0)
		return;
	object->action_step++;
	queue_sound(SOUND_ROBOT_MOVES);
}

/* Sets the launched part up, small, at a third of its size, for 32 frames. */
void robot_part_setup(struct object *object)
{
	start_object_from_setup(object, robot_part_object_setup);
	object->flags = OBJECT_SHOWN;
	object->zoom_x = NORMAL_SIZE * 3;
	object->zoom_y = NORMAL_SIZE * 3;
	object->timer = 32;
	object->state++;
}

/* Counts down, then sends the part off toward the front with a sound. */
void robot_part_launch(struct object *object)
{
	if (--object->timer != 0)
		return;
	object->animation = ANIMATION_RESTART | 25;
	object->flags = OBJECT_SHOWN | OBJECT_ZOOMED;
	object->y_speed = -PIXELS(1) / 2;
	object->timer = 48;
	object->state++;
	queue_sound(SOUND_ROBOT_SPARKS);
}

/* Grows the part by robot_part_zooms as it comes, stops it, and frees its slot at the end. */
void robot_part_fly_away(struct object *object)
{
	if (--object->timer == 0)
	{
		object->flags = OBJECT_FREE;
		return;
	}
	if (object->timer == 26)
		object->y_speed = 0;
	object->flags = OBJECT_SHOWN | OBJECT_ZOOMED;
	object->zoom_x = robot_part_zooms[object->timer];
	object->zoom_y = object->zoom_x;
}
