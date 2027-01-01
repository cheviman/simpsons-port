/**
 *    Name:        objects/clown_on_ball.c
 *    Description: Krustyland's clown on a ball, its attacks, and its ball
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    01-01-2027
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (Konami, 1991), decompiled into C by tools/decompile.py with the names of
 *    symbols.txt.
 */
#include "game.h"

/* Runs the clown on a ball: its pose until it comes left of x 224, then the enemies' shared fight. */
void clown_on_ball_update(struct object *object, uint8_t state)
{
	switch (state)
	{
	case CLOWN_ON_BALL_START:
		clown_on_ball_start(object);
		break;
	case CLOWN_ON_BALL_POSE:
		clown_on_ball_pose(object);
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
	if (object->state == ENEMY_HURT)
	{
		object->enemy_class = ENEMY_CLASS_NONE;
		object->entrance_pending = 0;
	}
	enemy_remove_off_screen(object);
}

/* The clown on a ball strikes, by the step of this action. */
void clown_on_ball_strike_update(struct object *object, uint8_t step)
{
	switch (step)
	{
	case CLOWN_ON_BALL_STRIKE_SWING:
		clown_on_ball_strike_swing(object);
		return;
	case CLOWN_ON_BALL_STRIKE:
		clown_on_ball_strike(object);
		return;
	}
	unreachable();
}

/* Runs a ball thrown off by a clown, which bursts on landing. */
void clown_ball_update(struct object *object, uint8_t state)
{
	switch (state)
	{
	case CLOWN_BALL_START:
		clown_ball_start(object);
		break;
	case CLOWN_BALL_FALL:
	case CLOWN_BALL_FALL_2:
		clown_ball_fall(object);
		break;
	case CLOWN_BALL_VANISH:
		clown_ball_vanish(object);
		break;
	case OBJECT_BEATEN:
	case OBJECT_HURT:
		clown_ball_burst_steps(object);
		break;
	}
	object_take_flinching_hit(object);
	remove_off_screen(object, false);
}

/* The clown on a ball jumps at its target, by the step of this action. */
void clown_on_ball_jump_update(struct object *object, uint8_t step)
{
	switch (step)
	{
	case CLOWN_ON_BALL_JUMP:
		clown_on_ball_jump(object);
		return;
	case CLOWN_ON_BALL_JUMP_FALL:
		clown_on_ball_jump_fall(object);
		return;
	}
	unreachable();
}

/* The clown on a ball rolls at its target and half the time back, stopped at the sides of the screen. */
void clown_on_ball_charge_update(struct object *object, uint8_t step)
{
	switch (step)
	{
	case CLOWN_ON_BALL_CHARGE_WIND_UP:
		clown_on_ball_charge_wind_up(object);
		break;
	case CLOWN_ON_BALL_CHARGE:
		clown_on_ball_charge(object);
		break;
	case CLOWN_ON_BALL_CHARGE_TURN:
		clown_on_ball_charge_turn(object);
		break;
	case CLOWN_ON_BALL_CHARGE_END:
		clown_on_ball_charge_end(object);
		break;
	}
	if (object->x < 96 || object->x > 351)
		object->x_speed = 0;
}

/* The clown on a ball pauses, by its step, for a time by the game's rank. */
void clown_on_ball_pause_update(struct object *object, uint8_t step)
{
	switch (step)
	{
	case CLOWN_ON_BALL_PAUSE:
		clown_on_ball_pause(object);
		return;
	case CLOWN_ON_BALL_PAUSE_END:
		clown_on_ball_pause_end(object);
		return;
	}
	unreachable();
}

/* The clown on a ball hops away four times, by its step. */
void clown_on_ball_hop_update(struct object *object, uint8_t step)
{
	switch (step)
	{
	case CLOWN_ON_BALL_HOP_AWAY:
		clown_on_ball_hop_away(object);
		return;
	case CLOWN_ON_BALL_HOP:
		clown_on_ball_hop(object);
		return;
	}
	unreachable();
}

/* Runs the step the ball's burst is in: the burst, then its end. */
void clown_ball_burst_steps(struct object *object)
{
	switch (object->action)
	{
	case CLOWN_BALL_BURST:
		clown_ball_burst(object);
		return;
	case CLOWN_BALL_BURST_END:
		clown_ball_burst_end(object);
		return;
	}
	unreachable();
}

/* Turns the ball into a burst. */
void clown_ball_burst(struct object *object)
{
	object->kind = KIND_HIT_SPARKS;
	object->animation = ANIMATION_RESTART;
	object->action++;
}

/* Takes the burst away when its animation ends. */
void clown_ball_burst_end(struct object *object)
{
	if (object->animation_flags & ANIMATION_ENDED)
		object->flags = OBJECT_FREE;
}

/* Sends the ball flying up the screen. */
void clown_ball_start(struct object *object)
{
	start_object_from_setup(object, clown_ball_setup);
	if (!(object->parameter & 1))
	{
		object->kind = KIND_KNIGHT_5;
		object->animation = ANIMATION_RESTART | 17;
	}
	object->y_speed = -PIXELS(1) / 4;
	object->z_speed = PIXELS(4);
	object->state = CLOWN_BALL_FALL_2;
	object->flags = OBJECT_SHOWN | OBJECT_IN_AIR;
}

/* Falls and bursts on landing. */
void clown_ball_fall(struct object *object)
{
	if (apply_gravity(object))
	{
		object->kind = KIND_HIT_SPARKS;
		object->animation = ANIMATION_RESTART;
		object->state++;
	}
}

/* Takes the burst away when its animation ends. */
void clown_ball_vanish(struct object *object)
{
	if (object->animation_flags & ANIMATION_ENDED)
		object->flags = OBJECT_FREE;
}

/* Sets up the clown on a ball: fighting at once, or posing out of play by its spawn's state. */
void clown_on_ball_start(struct object *object)
{
	start_object_from_setup(object, clown_on_ball_setup);
	object->clown_on_ball.vanishes = 1;
	object->behaviour = clown_on_ball_start_enemy_behaviour;
	object->retarget_time = 16;
	const struct clown_pose *clown_pose = clown_on_ball_poses;
	uint8_t parameter = object->parameter;
	if (!(parameter & 0x80))
	{
		object->parameter = 0;
		object->state = ENEMY_THINK;
		return;
	}
	clown_pose += parameter & 0x7F;
	object->animation = clown_pose->animation;
	object->attributes = (object->attributes & ~OBJECT_PRIORITY) | clown_pose->attributes;
	object->parameter = 0;
	object->entrance_pending = 0xFF;
	object->enemy_class = -1;
	object->state++;
}

/* Poses until it comes left of x 224, then fights. */
void clown_on_ball_pose(struct object *object)
{
	if (object->x < 224)
	{
		object->enemy_class = ENEMY_CLASS_NONE;
		object->entrance_pending = 0;
		object->state++;
	}
}

/* Starts its strike. */
void clown_on_ball_strike_swing(struct object *object)
{
	object->animation = ANIMATION_RESTART | 16;
	object->action_step++;
}

/* The strike's hit box while the animation is on a marked frame, the body's otherwise. */
static void clown_on_ball_put_out_hit_box(struct object *object)
{
	if (!(object->animation_flags & ANIMATION_MARK))
	{
		take_hit_box(object, clown_on_ball_body_box);
		return;
	}
	take_hit_box(object, clown_on_ball_strike_box);
}

/* Puts out the strike's hit box at its mark and goes back to the fight when the animation ends. */
void clown_on_ball_strike(struct object *object)
{
	if (!(object->animation_flags & ANIMATION_ENDED))
	{
		clown_on_ball_put_out_hit_box(object);
		return;
	}
	take_hit_box(object, clown_on_ball_body_box);
	object->state = ENEMY_THINK;
	object->timer = 0;
}

/* Jumps: straight up when near its target, towards it when far. */
void clown_on_ball_jump(struct object *object)
{
	object->animation = ANIMATION_RESTART | 16;
	object->z_speed = PIXELS(6);
	if (object->target_dx >= 32)
	{
		object->z_speed = PIXELS(4);
		object->x_speed = PIXELS(3) / 2;
		if (object->target_direction >= TURN / 4 && object->target_direction < (TURN * 3) / 4)
			object->x_speed = -object->x_speed;
	}
	object->action_step++;
}

/* Falls with its hit box and goes back to the fight on landing. */
void clown_on_ball_jump_fall(struct object *object)
{
	object->z_speed -= PIXELS(1) / 8;
	if (!land_if_falling(object))
	{
		clown_on_ball_put_out_hit_box(object);
		return;
	}
	take_hit_box(object, clown_on_ball_body_box);
	object->state = ENEMY_THINK;
	object->timer = 0;
}

/* Winds up for 32 frames. */
void clown_on_ball_charge_wind_up(struct object *object)
{
	object->animation = ANIMATION_RESTART | 16;
	object->timer = 32;
	object->action_step++;
	if (!(object->animation_flags & ANIMATION_MARK))
	{
		take_hit_box(object, clown_on_ball_body_box);
		return;
	}
	take_hit_box(object, clown_on_ball_strike_box);
}

/* Rolls at its target for 32 frames. */
void clown_on_ball_charge(struct object *object)
{
	if (--object->timer == 0)
	{
		object->timer = 32;
		object->x_speed = PIXELS(2);
		if (object->target_direction >= TURN / 4 && object->target_direction < (TURN * 3) / 4)
			object->x_speed = -object->x_speed;
		object->action_step++;
	}
	if (!(object->animation_flags & ANIMATION_MARK))
	{
		take_hit_box(object, clown_on_ball_body_box);
		return;
	}
	take_hit_box(object, clown_on_ball_strike_box);
}

/* Turns round half the time and rolls on for 40 frames. */
void clown_on_ball_charge_turn(struct object *object)
{
	if (--object->timer == 0)
	{
		if (random_byte() & 1)
			object->x_speed = -object->x_speed;
		object->timer = 40;
		object->action_step++;
	}
	if (!(object->animation_flags & ANIMATION_MARK))
	{
		take_hit_box(object, clown_on_ball_body_box);
		return;
	}
	take_hit_box(object, clown_on_ball_strike_box);
}

/* Stops and goes back to the fight. */
void clown_on_ball_charge_end(struct object *object)
{
	if (--object->timer != 0)
		return;
	object->x_speed = 0;
	take_hit_box(object, clown_on_ball_body_box);
	object->state = ENEMY_THINK;
	object->timer = 0;
}

/* Pauses (one of two animations) for a time by the game's rank. */
void clown_on_ball_pause(struct object *object)
{
	object->animation = ANIMATION_RESTART | 6;
	if (random_byte() & 1)
		object->animation = (object->animation + 1) | ANIMATION_RESTART;
	object->timer = clown_on_ball_pause_waits_by_rank[game.rank / 8];
	object->action_step++;
}

/* Goes back to the fight. */
void clown_on_ball_pause_end(struct object *object)
{
	if (--object->timer == 0)
	{
		object->state = ENEMY_THINK;
		object->timer = 0;
	}
}

/* Starts hopping away from its target, four hops. */
void clown_on_ball_hop_away(struct object *object)
{
	object->animation = ANIMATION_RESTART | 16;
	object->clown_on_ball.hops_left = 4;
	object->z_speed = PIXELS(6);
	object->x_speed = -PIXELS(1) / 2;
	if (object->target_direction >= TURN / 4 && object->target_direction < (TURN * 3) / 4)
		object->x_speed = -object->x_speed;
	object->action_step++;
}

/* Hops on until the fourth landing, staying within the screen, then goes back to the fight. */
void CONSOLE_ORIGINAL(clown_on_ball_hop)(struct object *object)
{
	if (apply_gravity(object))
	{
		if (--object->clown_on_ball.hops_left == 0)
		{
			object->state = ENEMY_THINK;
			object->timer = 0;
			return;
		}
		object->z_speed = PIXELS(4);
	}
	if (!X_BETWEEN(object->x, PAST_LEFT(0), PAST_RIGHT(0)))
		object->x_speed = 0;
}

/* Works out the x and y offsets of a point at a given angle and radius round a centre. */
void orbit_offset(uint8_t angle, uint8_t radius)
{
	uint8_t orbit_quarter_angle = angle;

	orbit_quarter_angle &= 0x3F;
	game.orbit_x_offset = (orbit_cosines[orbit_quarter_angle] * radius) >> 8;
	game.orbit_y_offset = (orbit_cosines[63 - orbit_quarter_angle] * radius) >> 8;
	if (angle & 0x40)
	{
		uint8_t swap = game.orbit_y_offset;

		game.orbit_y_offset = game.orbit_x_offset;
		game.orbit_x_offset = swap;
	}
	if (angle & 0x80)
		game.orbit_y_offset = -game.orbit_y_offset;
	uint8_t quadrant_bits = angle & 0xC0;
	if (quadrant_bits != 0 && quadrant_bits != (TURN * 3) / 4)
		game.orbit_x_offset = -game.orbit_x_offset;
}
