/**
 *    Name:        enemies/enemy_moves.c
 *    Description: the moves an enemy's behaviour picks while it thinks
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    01-01-2027
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (Konami, 1991), decompiled into C by tools/decompile.py with the names of
 *    symbols.txt.
 */
#include "game.h"

/* Faces the target; an enemy with walk animations by direction also keeps the direction and picks its
   walk animation. */
void enemy_face_noting_direction(struct object *object)
{
	if (object->enemy_class != ENEMY_CLASS_NONE)
	{
		enemy_pick_walk_animation_noting_direction(object);
		return;
	}
	enemy_face_target(object);
}

/* Faces the target; an enemy with walk animations by direction also picks its walk animation. */
void enemy_face_with_animation(struct object *object)
{
	if (object->enemy_class != ENEMY_CLASS_NONE)
	{
		enemy_pick_walk_animation(object);
		return;
	}
	enemy_face_target(object);
}

/* Unused: moves the enemy at an angle to its target's direction, slower in depth. */
void unused_enemy_move_aside(struct object *object)
{
	uint8_t angle = object->target_direction;

	if (object->enemy.way_round != 0)
		angle += (TURN * 3) / 8;
	else
		angle -= TURN / 8;
	set_speeds_from_direction(object, angle, WALK_HALF_PIXELS(3));
	object->y_speed >>= 1;
}

/* Move 13, taken before ground it cannot walk on: walks at an angle to its target, the other way round
   each time it is stopped, then a stretch straight on. */
void enemy_get_around(struct object *object, uint8_t step)
{
	switch (step)
	{
	case ENEMY_GET_AROUND_START:
		enemy_get_around_start(object);
		break;
	case ENEMY_GET_AROUND_STEP:
		enemy_get_around_step(object);
		break;
	case ENEMY_GO_STRAIGHT:
		enemy_go_straight(object);
		break;
	}
	if (object->action_step != ENEMY_GET_AROUND_START)
		enemy_face_noting_direction(object);
}

/* Picks at random the side to go around its target by, and starts that way. */
static void enemy_choose_way_round(struct object *object)
{
	if (!(random_byte() & 0x80))
		object->enemy.way_round = 0xFF;
	else
		object->enemy.way_round = 0;
	object->action_step++;
	enemy_aim_beside_target(object);
}

/* Walks for 96 frames, 3 tries, at an angle to its target to a random side. */
void enemy_get_around_start(struct object *object)
{
	if (object->enemy_class == ENEMY_CLASS_NONE)
		object->animation = ANIMATION_RESTART | 1;
	else
		enemy_restart_walk_animation(object);
	object->timer = 96;
	object->enemy.count = 3;
	enemy_choose_way_round(object);
}

/* Aims again at the angle when the direction to its target changes, the other way round when stopped;
   after 3 stops goes straight for 16 frames; out of time, gives the target's side back. */
void enemy_get_around_step(struct object *object)
{
	if (--object->timer == 0)
	{
		enemy_leave_side_if_holding(object, object->target);
		return;
	}
	if (!(object->blocked & 0x80))
	{
		if (object->target_direction != object->enemy.aimed_direction)
			enemy_aim_beside_target(object);
		return;
	}
	if (--object->enemy.count != 0)
	{
		object->enemy.way_round = ~object->enemy.way_round;
		enemy_aim_beside_target(object);
		return;
	}
	object->timer = 16;
	if (object->blocked & 2)
	{
		object->x_speed = 0;
		object->y_speed = -PIXELS(1);
	}
	else
	{
		object->x_speed = PIXELS(1);
		object->y_speed = 0;
	}
	object->action_step++;
}

/* Goes on as it is while its timer runs. */
void enemy_go_straight(struct object *object)
{
	object->timer--;
}

/* Move 12: walks to a point 80 pixels to the side of its target, then at it once level with it in depth. */
void enemy_walk_to_target_side(struct object *object, uint8_t step)
{
	switch (step)
	{
	case ENEMY_WALK_START_IN_TURN:
		enemy_walk_start_in_turn(object);
		return;
	case ENEMY_WALK_TO_TARGET_SIDE_STEP:
		enemy_walk_to_target_side_step(object);
		return;
	}
	unreachable();
}

/* Counts the walk's 8 frames down, and goes around what blocks the way. True until they are over. */
static bool enemy_walk_on(struct object *object)
{
	if (--object->timer != 0)
	{
		if (object->blocked & BLOCKED_EVERYWHERE)
		{
			object->action = ENEMY_GET_AROUND;
			object->action_step = 0;
		}
		return true;
	}
	object->timer = 8;
	return false;
}

/* Every 8 frames aims at the point 80 pixels to the side of its target (at the target itself once level
   with it in depth); on another floor, walks its way and looks for a way up. */
void enemy_walk_to_target_side_step(struct object *object)
{
	enemy_face_with_animation(object);
	struct object *target = object->target;
	if (object->floor_z == floor_of_target(target))
	{
		if (object->target_dy >= 8)
		{
			if (--object->timer == 0)
			{
				object->timer = 8;
				int8_t side_offset = 80;
				if (object->target_direction < TURN / 4 || object->target_direction >= (TURN * 3) / 4)
					side_offset = -side_offset;
				set_walk_speeds_from_direction(object, direction_to_beside(object, target, side_offset));
			}
			if (object->blocked & BLOCKED_EVERYWHERE)
			{
				object->action = ENEMY_GET_AROUND;
				object->action_step = 0;
			}
			return;
		}
		if (enemy_walk_on(object))
			return;
		set_walk_speeds_from_direction(object, direction_to(object, target));
		return;
	}
	object->blocked |= BLOCKED_BEFORE;
	set_walk_speeds_from_direction(object, object->target_direction);
	if (object->blocked & BLOCKED_EVERYWHERE)
	{
		object->action = ENEMY_GET_AROUND;
		object->action_step = 0;
	}
}

/* Move 10: walks level with its target in depth, then toward it in x, stopping 32 pixels short, at 1
   pixel a frame. */
void enemy_line_up_near_target(struct object *object, uint8_t step)
{
	switch (step)
	{
	case ENEMY_LINE_UP_NEAR_START:
		enemy_line_up_near_start(object);
		return;
	case ENEMY_LINE_UP_NEAR_IN_DEPTH:
		enemy_line_up_near_in_depth(object);
		return;
	case ENEMY_LINE_UP_NEAR_IN_X:
		enemy_line_up_near_in_x(object);
		return;
	}
	unreachable();
}

/* A long timer, the next step, and the walk animation. */
void enemy_line_up_near_start(struct object *object)
{
	object->timer = 255;
	object->action_step++;
	enemy_restart_walk_animation(object);
}

/* Goes on once it is within 3 pixels of its target's depth, or around what blocks the way. */
static void enemy_check_lined_up(struct object *object)
{
	if (object->target_dy < 3)
		object->action_step++;
	if (object->blocked & BLOCKED_EVERYWHERE)
	{
		object->action = ENEMY_GET_AROUND;
		object->action_step = 0;
	}
}

/* Walks to its target's depth at 1 pixel a frame (sideways first when close in x), on to the next step
   once within 3. */
void enemy_line_up_near_in_depth(struct object *object)
{
	enemy_face_with_animation(object);
	object->timer--;
	int8_t past_side = object->target_direction - TURN / 4 - object->enemy.side;
	if (object->target_dx < 64 || past_side < 0)
	{
		object->y_speed = 0;
		object->x_speed = PIXELS(1);
		if (object->enemy.side & 0x80)
			object->x_speed = -object->x_speed;
	}
	else
	{
		object->x_speed = 0;
		object->y_speed = PIXELS(1);
		if (object->target_direction & 0x80)
			object->y_speed = -object->y_speed;
	}
	enemy_check_lined_up(object);
}

/* Walks toward its target in x at 1 pixel a frame until 32 pixels short, back a step when out of line in
   depth; close but on another floor, it walks at the target instead. */
void enemy_line_up_near_in_x(struct object *object)
{
	enemy_face_with_animation(object);
	object->timer--;
	if (object->target_dx >= 32)
	{
		object->y_speed = 0;
		object->x_speed = PIXELS(1);
		if (object->target_direction >= TURN / 4 && object->target_direction < (TURN * 3) / 4)
			object->x_speed = -object->x_speed;
	}
	else
		object->x_speed = 0;
	if (object->target_dy >= 3)
	{
		object->action_step--;
		return;
	}
	if (object->target_dx < 32)
	{
		if (object->floor_z != floor_of_target(object->target))
		{
			object->action = ENEMY_WALK_TO_TARGET;
			object->action_step = 0;
		}
	}
}

/* Move 0: walks straight at its target, aiming again every 8 frames, after a delay each enemy gets in
   turn. */
void enemy_walk_to_target(struct object *object, uint8_t step)
{
	switch (step)
	{
	case ENEMY_WALK_START_IN_TURN:
		enemy_walk_start_in_turn(object);
		return;
	case ENEMY_WALK_TO_TARGET_STEP:
		enemy_walk_to_target_step(object);
		return;
	case ENEMY_WALK_TO_TARGET_LINE_UP_START:
		enemy_line_up_start(object);
		return;
	case ENEMY_WALK_TO_TARGET_LINE_UP_IN_DEPTH:
		enemy_line_up_in_depth(object);
		return;
	case ENEMY_WALK_TO_TARGET_LINE_UP_IN_X:
		enemy_line_up_in_x(object);
		return;
	case ENEMY_WALK_TO_TARGET_KEEP_DISTANCE_START:
		enemy_keep_distance_start(object);
		return;
	case ENEMY_WALK_TO_TARGET_KEEP_DISTANCE_STEP:
		enemy_keep_distance_step(object);
		return;
	case ENEMY_WALK_TO_TARGET_KEEP_DISTANCE_BACK_OFF:
		enemy_keep_distance_back_off(object);
		return;
	case ENEMY_WALK_TO_TARGET_KEEP_DISTANCE_CLOSE_IN:
		enemy_keep_distance_close_in(object);
		return;
	case ENEMY_WALK_TO_TARGET_WAIT_START:
		enemy_wait_start(object);
		return;
	case ENEMY_WALK_TO_TARGET_WAIT_FOR_TARGET_TO_STAND:
	case ENEMY_WALK_TO_TARGET_WAIT_FOR_TARGET_TO_STAND_2:
		enemy_wait_for_target_to_stand(object);
		return;
	case ENEMY_WALK_TO_TARGET_BACK_OFF_START:
		enemy_back_off_start(object);
		return;
	case ENEMY_WALK_TO_TARGET_BACK_OFF_STEP:
		enemy_back_off_step(object);
		return;
	}
	unreachable();
}

/* Goes on to the action's next step with the walk animation, its class's own if it has one. */
static void enemy_next_step_walking(struct object *object)
{
	object->action_step++;
	if (object->enemy_class != ENEMY_CLASS_NONE)
	{
		enemy_restart_walk_animation(object);
		return;
	}
	object->animation = ANIMATION_RESTART | 1;
}

/* Takes the next of the delays the enemies take in turn this frame and starts the walk animation. */
void enemy_walk_start_in_turn(struct object *object)
{
	game.walk_delay_turn++;
	object->timer = game.walk_delay_turn;
	object->animation = ANIMATION_RESTART | 1;
	enemy_next_step_walking(object);
}

/* Every 8 frames aims at its target and walks that way, stopping within 32 pixels of it; on another
   floor, walks its way and looks for a way up. */
void enemy_walk_to_target_step(struct object *object)
{
	enemy_face_with_animation(object);
	struct object *target_player = object->target;
	uint8_t angle;
	if (object->floor_z == floor_of_target(target_player))
	{
		if (object->target_dx < 32)
		{
			if (object->target_dy < 32)
			{
				object->x_speed = 0;
				object->y_speed = 0;
				return;
			}
		}
		if (enemy_walk_on(object))
			return;
		angle = direction_to(object, target_player);
	}
	else
	{
		object->blocked |= BLOCKED_BEFORE;
		angle = object->target_direction;
	}
	set_walk_speeds_from_direction(object, angle);
	if (object->blocked & BLOCKED_EVERYWHERE)
	{
		object->action = ENEMY_GET_AROUND;
		object->action_step = 0;
	}
}

/* Move 1: walks level with its target in depth, then toward it in x until 16 pixels short, at the
   enemies' speed. */
void enemy_line_up_with_target(struct object *object, uint8_t step)
{
	switch (step)
	{
	case ENEMY_LINE_UP_START:
		enemy_line_up_start(object);
		return;
	case ENEMY_LINE_UP_IN_DEPTH:
		enemy_line_up_in_depth(object);
		return;
	case ENEMY_LINE_UP_WITH_TARGET_IN_X:
		enemy_line_up_in_x(object);
		return;
	}
	unreachable();
}

/* A long timer, the next step, and the walk animation. */
void enemy_line_up_start(struct object *object)
{
	object->timer = 255;
	object->action_step++;
	enemy_restart_walk_animation(object);
}

/* Walks to its target's depth at the enemies' speed (sideways first when close in x), on to the next
   step once within 3. */
void enemy_line_up_in_depth(struct object *object)
{
	enemy_face_with_animation(object);
	object->timer--;
	int8_t past_side = object->target_direction - TURN / 4 - object->enemy.side;
	if (object->target_dx < 32 || past_side < 0)
	{
		object->y_speed = 0;
		object->x_speed = game.enemy_walk_speed;
		if (object->enemy.side & 0x80)
			object->x_speed = -object->x_speed;
	}
	else
	{
		object->x_speed = 0;
		object->y_speed = game.enemy_walk_speed;
		if (object->target_direction & 0x80)
			object->y_speed = -object->y_speed;
	}
	enemy_check_lined_up(object);
}

/* Walks toward its target in x at the enemies' speed until 16 pixels short, back a step when out of line
   in depth; close but on another floor, it walks at the target instead. */
void enemy_line_up_in_x(struct object *object)
{
	enemy_face_with_animation(object);
	object->timer--;
	if (object->target_dx >= 16)
	{
		object->y_speed = 0;
		object->x_speed = game.enemy_walk_speed;
		if (object->target_direction >= TURN / 4 && object->target_direction < (TURN * 3) / 4)
			object->x_speed = -object->x_speed;
	}
	else
		object->x_speed = 0;
	if (object->target_dy >= 3)
	{
		object->action_step--;
		return;
	}
	if (object->target_dx < 16)
	{
		if (object->floor_z != floor_of_target(object->target))
		{
			object->action = ENEMY_WALK_TO_TARGET;
			object->action_step = 0;
		}
	}
}

/* Move 2: keeps its distance from its target: backs off when it is too close, comes closer when it is
   far, and stands facing it in between. */
void enemy_keep_distance(struct object *object, uint8_t step)
{
	switch (step)
	{
	case ENEMY_KEEP_DISTANCE_START:
		enemy_keep_distance_start(object);
		return;
	case ENEMY_KEEP_DISTANCE_STEP:
		enemy_keep_distance_step(object);
		return;
	case ENEMY_KEEP_DISTANCE_BACK_OFF:
		enemy_keep_distance_back_off(object);
		return;
	case ENEMY_KEEP_DISTANCE_CLOSE_IN:
		enemy_keep_distance_close_in(object);
		return;
	}
	unreachable();
}

/* A long timer, the next step, and the walk animation. */
void enemy_keep_distance_start(struct object *object)
{
	object->timer = 255;
	enemy_next_step_walking(object);
}

/* Within 80 pixels in x and 32 in depth of its target, walks away from it; beyond 112 in x or 64 in
   depth, walks at it; in between, stands facing it. */
void enemy_keep_distance_step(struct object *object)
{
	enemy_face_with_animation(object);
	object->timer--;
	if (object->target_dx < 80)
	{
		if (object->target_dy < 32)
		{
			set_walk_speeds_from_direction(object, object->target_direction - TURN / 2);
			object->animation = ANIMATION_RESTART | 1;
			object->action_step++;
			return;
		}
	}
	if (object->target_dx >= 112 || object->target_dy >= 64)
	{
		object->action_step++;
		set_walk_speeds_from_direction(object, object->target_direction);
		object->animation = ANIMATION_RESTART | 1;
		object->action_step++;
		return;
	}
	if (object->enemy_class != ENEMY_CLASS_NONE)
	{
		if (!(object->target_direction & 0x80))
			object->animation = ANIMATION_RESTART | 20;
		else
			object->animation = ANIMATION_RESTART | 6;
	}
	else
		object->animation = ANIMATION_RESTART | 7;
	object->x_speed = 0;
	object->y_speed = 0;
}

/* Walks away from its target until it is no longer too close, then looks again. */
void enemy_keep_distance_back_off(struct object *object)
{
	enemy_face_with_animation(object);
	if (object->target_dx >= 80 || object->target_dy >= 32)
		object->action_step = 0;
}

/* Walks at its target, aiming again every 16 frames, until it is no longer far, then looks again. */
void enemy_keep_distance_close_in(struct object *object)
{
	enemy_face_with_animation(object);
	if (object->target_dx < 112 && object->target_dy < 64)
	{
		object->action_step = 0;
		return;
	}
	if (!(game.frame_count & 0xF))
		set_walk_speeds_from_direction(object, object->target_direction);
}

/* Move 9: stands still while its target is down, stopped when off the screen. */
void CONSOLE_ORIGINAL(enemy_wait_while_target_down)(struct object *object, uint8_t step)
{
	switch (step)
	{
	case ENEMY_WAIT_WHILE_TARGET_DOWN_START:
		enemy_wait_start(object);
		break;
	case ENEMY_WAIT_WHILE_TARGET_DOWN_FOR_TARGET_TO_STAND:
		enemy_wait_for_target_to_stand(object);
		break;
	}
	if (!X_BETWEEN(object->x, PAST_LEFT(0), PAST_RIGHT(0)))
	{
		object->x_speed = 0;
		object->y_speed = 0;
	}
}

/* Move 3: backs away from its target for 32 frames, then stands while its target is down, stopped when
   off the screen. */
void CONSOLE_ORIGINAL(enemy_back_off)(struct object *object, uint8_t step)
{
	switch (step)
	{
	case ENEMY_BACK_OFF_START:
		enemy_back_off_start(object);
		break;
	case ENEMY_BACK_OFF_STEP:
		enemy_back_off_step(object);
		break;
	case ENEMY_BACK_OFF_WAIT_FOR_TARGET_TO_STAND:
		enemy_wait_for_target_to_stand(object);
		break;
	}
	if (!X_BETWEEN(object->x, PAST_LEFT(0), PAST_RIGHT(0)))
	{
		object->x_speed = 0;
		object->y_speed = 0;
	}
}

/* Walks away from its target at 1 pixel a frame for 32 frames, with the walk animation. */
void enemy_back_off_start(struct object *object)
{
	object->timer = 32;
	set_speeds_from_direction(object, object->target_direction - TURN / 2, WALK_HALF_PIXELS(2));
	enemy_next_step_walking(object);
}

/* When the 32 frames are up: stops, in a pose by whether its target has life left, and goes on to wait
   for its target to get up (the 64 it puts in its timer is not counted down). */
void enemy_back_off_step(struct object *object)
{
	if (--object->timer != 0)
		return;
	if (object->target != NULL && object->target->vitality != 0)
		object->animation = ANIMATION_RESTART;
	else if (object->enemy_class == ENEMY_CLASS_NONE)
		object->animation = ANIMATION_RESTART | 7;
	else
	{
		if (game.frame_count & 0x80)
		{
			enemy_wait_start(object);
			return;
		}
		object->animation = ANIMATION_RESTART | 19;
	}
	object->x_speed = 0;
	object->y_speed = 0;
	object->timer = 64;
	object->action_step++;
}

/* Stops, stands and goes on to wait for its target to get up (the 64 it puts in its timer is not counted
   down). */
void enemy_wait_start(struct object *object)
{
	object->animation = ANIMATION_RESTART | 7;
	object->x_speed = 0;
	object->y_speed = 0;
	object->timer = 64;
	object->action_step++;
}

/* Once its target is no longer down, comes at it again and ends the move. */
void enemy_wait_for_target_to_stand(struct object *object)
{
	if (!target_is_down(object->target))
	{
		object->parameter = 0;
		object->timer = 0;
	}
}

/* Move 4: does nothing; it sets no timer, so a move is picked again on the next frame. */
void enemy_stand_still(void)
{
}

/* Move 5: walks toward its target in x for 64 frames. */
void enemy_step_toward_target(struct object *object, uint8_t step)
{
	switch (step)
	{
	case ENEMY_STEP_TOWARD_TARGET_START:
		enemy_step_toward_target_start(object);
		return;
	case ENEMY_STEP_TOWARD_TARGET_STEP:
		enemy_step_toward_target_step(object);
		return;
	}
	unreachable();
}

/* Walks toward its target in x at 3/4 of a pixel a frame for 64 frames, with the walk animation. */
void enemy_step_toward_target_start(struct object *object)
{
	object->animation = ANIMATION_RESTART | 7;
	object->timer = 64;
	object->x_speed = PIXELS(3) / 4;
	if (object->target_direction >= TURN / 4 && object->target_direction < (TURN * 3) / 4)
		object->x_speed = -object->x_speed;
	object->y_speed = 0;
	enemy_next_step_walking(object);
}

/* Stops when the 64 frames are up. */
void enemy_step_toward_target_step(struct object *object)
{
	if (--object->timer == 0)
		object->x_speed = 0;
}

/* Move 6: walks round its target at an angle to it, to a random side, turning the other way when
   stopped. */
void enemy_circle_target(struct object *object, uint8_t step)
{
	switch (step)
	{
	case ENEMY_CIRCLE_TARGET_START:
		enemy_circle_target_start(object);
		break;
	case ENEMY_CIRCLE_TARGET_STEP:
		enemy_circle_target_step(object);
		break;
	}
	if (object->action_step != ENEMY_CIRCLE_TARGET_START)
		enemy_face_noting_direction(object);
}

/* A long timer, a random side, the walk animation, and the walk at an angle to its target. */
void enemy_circle_target_start(struct object *object)
{
	if (object->enemy_class == ENEMY_CLASS_NONE)
		object->animation = ANIMATION_RESTART | 1;
	else
		enemy_restart_walk_animation(object);
	object->timer = 255;
	enemy_choose_way_round(object);
}

/* Walks at an angle to its target, to one side or the other, at half speed in depth. */
void enemy_aim_beside_target(struct object *object)
{
	uint8_t angle = object->target_direction;

	if (object->enemy.way_round != 0)
		angle += (TURN * 5) / 16;
	else
		angle -= (TURN * 3) / 16;
	set_walk_speeds_from_direction(object, angle);
	object->y_speed >>= 1;
}

/* Aims again when the direction to its target changes, the other way round when stopped. */
void enemy_circle_target_step(struct object *object)
{
	object->timer--;
	if (object->blocked & 0x80)
	{
		object->enemy.way_round = ~object->enemy.way_round;
		enemy_aim_beside_target(object);
		return;
	}
	if (object->target_direction != object->enemy.aimed_direction)
		enemy_aim_beside_target(object);
}

/* Move 11: walks in short turning stretches, a random way round, resting a while after each one. */
void enemy_wander(struct object *object, uint8_t step)
{
	switch (step)
	{
	case ENEMY_WANDER_START:
		enemy_wander_start(object);
		return;
	case ENEMY_WANDER_WALK:
		enemy_wander_walk(object);
		return;
	case ENEMY_WANDER_REST:
		enemy_wander_rest(object);
		return;
	}
	unreachable();
}

/* Starts from the direction to its target, a random way round, 7 frames a stretch. */
void enemy_wander_start(struct object *object)
{
	object->timer = 7;
	object->enemy_wander.wander_direction = object->target_direction;
	if (!(random_byte() & 0x80))
		object->enemy_wander.way_round = 0xFF;
	else
		object->enemy_wander.way_round = 0;
	object->action_step++;
	enemy_wander_turn(object);
}

/* Turns its heading one way or the other and walks that way. */
void enemy_wander_turn(struct object *object)
{
	object->animation = ANIMATION_RESTART | 1;
	if (object->enemy_wander.way_round != 0)
		object->enemy_wander.wander_direction += (TURN * 5) / 16;
	else
		object->enemy_wander.wander_direction -= (TURN * 3) / 16;
	set_walk_speeds_from_direction(object, object->enemy_wander.wander_direction);
}

/* Walks its stretch (turning the other way when stopped), then stands for 72 frames. */
void enemy_wander_walk(struct object *object)
{
	if (object->blocked & 0x80)
	{
		object->enemy_wander.way_round = ~object->enemy_wander.way_round;
		enemy_wander_turn(object);
		return;
	}
	if (--object->timer == 0)
	{
		object->timer = 72;
		object->x_speed = 0;
		object->y_speed = 0;
		object->animation = ANIMATION_RESTART | 6;
		object->action_step++;
	}
}

/* Stands until its timer runs out, then turns and walks again. */
void enemy_wander_rest(struct object *object)
{
	if (--object->timer != 0)
		return;
	object->timer = 7;
	object->action_step--;
	enemy_wander_turn(object);
}

/* Move 7: runs at its target in x and, near it, slows from 2 pixels a frame to 1 in the move's last 8
   frames. */
void enemy_rush_at_target(struct object *object, uint8_t step)
{
	switch (step)
	{
	case ENEMY_RUSH_START:
		enemy_rush_start(object);
		return;
	case ENEMY_RUSH_STEP:
		enemy_rush_step(object);
		return;
	case ENEMY_RUSH_SLOW_DOWN:
		enemy_rush_slow_down(object);
		return;
	}
	unreachable();
}

/* The run animation, 2 pixels a frame toward its target in x, and the slowing down kept for later,
   facing it. */
void enemy_rush_start(struct object *object)
{
	object->animation = ANIMATION_RESTART | 16;
	object->timer = 64;
	object->y_speed = 0;
	object->x_speed = PIXELS(2);
	object->enemy_rush.slow_down = -PIXELS(1) / 8;
	if (object->target_direction >= TURN / 4 && object->target_direction < (TURN * 3) / 4)
	{
		object->x_speed = -object->x_speed;
		object->enemy_rush.slow_down = -object->enemy_rush.slow_down;
	}
	enemy_face_target(object);
	object->action_step++;
}

/* Once within 64 pixels of its target in x, goes on 8 frames more (40 at times when out of line in
   depth), the last 8 slowing down. */
void enemy_rush_step(struct object *object)
{
	object->timer--;
	if (object->target_dx > 64)
		return;
	if (object->target_dy < 16 || !(game.frame_count & 0x80))
		object->timer = 8;
	else
		object->timer = 40;
	object->action_step++;
}

/* Slows down in its last 8 frames. */
void enemy_rush_slow_down(struct object *object)
{
	if (--object->timer < 8)
		object->x_speed += object->enemy_rush.slow_down;
}

/* Move 8: walks level with its target in depth, then paces back and forth 4 times in front of it. */
void enemy_line_up_and_pace(struct object *object, uint8_t step)
{
	switch (step)
	{
	case ENEMY_LINE_UP_START:
		enemy_line_up_start(object);
		return;
	case ENEMY_LINE_UP_IN_DEPTH:
		enemy_line_up_in_depth(object);
		return;
	case ENEMY_PACE_START:
		enemy_pace_start(object);
		return;
	case ENEMY_PACE_STEP:
		enemy_pace_step(object);
		return;
	case ENEMY_PACE_END:
		enemy_pace_end(object);
		return;
	}
	unreachable();
}

/* Walks toward its target in x at 1 pixel a frame, 32 frames a way, 4 ways. */
void enemy_pace_start(struct object *object)
{
	enemy_face_with_animation(object);
	object->timer = 32;
	object->enemy.count = 4;
	object->y_speed = 0;
	object->x_speed = PIXELS(1);
	if (object->target_direction >= TURN / 4 && object->target_direction < (TURN * 3) / 4)
		object->x_speed = -object->x_speed;
	object->action_step++;
}

/* Turns round every 32 frames, 4 times. */
void enemy_pace_step(struct object *object)
{
	enemy_face_with_animation(object);
	if (--object->timer == 0)
	{
		object->timer = 32;
		object->x_speed = -object->x_speed;
		if (--object->enemy.count == 0)
			object->action_step++;
	}
}

/* Ends the move. */
void enemy_pace_end(struct object *object)
{
	object->timer = 0;
}
