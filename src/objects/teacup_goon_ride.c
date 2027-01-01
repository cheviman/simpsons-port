/**
 *    Name:        objects/teacup_goon_ride.c
 *    Description: Krustyland's ride: its hub, its arms and the fat goons in teacups riding it
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    01-01-2027
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (Konami, 1991), decompiled into C by tools/decompile.py with the names of
 *    symbols.txt.
 */
#include "game.h"

/* Runs the fat goon in a teacup of Krustyland: riding round, leaping off, then fighting; if its arm of
   the ride goes before the arm's timed turns begin, it is hit. */
void teacup_goon_update(struct object *object, uint8_t state)
{
	switch (state)
	{
	case TEACUP_GOON_START:
		teacup_goon_start(object);
		break;
	case TEACUP_GOON_WAIT_RIDE:
		teacup_goon_wait_ride(object);
		break;
	case TEACUP_GOON_SHOWN_ON_RIDE:
		teacup_goon_shown_on_ride(object);
		break;
	case TEACUP_GOON_RIDING:
		teacup_goon_riding(object);
		break;
	case TEACUP_GOON_LEAP_OFF:
		teacup_goon_leap_off(object);
		break;
	case TEACUP_GOON_LEAP_LAND:
		teacup_goon_leap_land(object);
		break;
	case TEACUP_GOON_READY:
		teacup_goon_ready(object);
		break;
	case TEACUP_GOON_READY_WAIT:
		teacup_goon_ready_wait(object);
		break;
	case TEACUP_GOON_FIGHT_STEPS:
		teacup_goon_fight_steps(object);
		break;
	case TEACUP_GOON_HOP_LAND:
		teacup_goon_hop_land(object);
		break;
	case TEACUP_GOON_HOP_WAIT:
		teacup_goon_hop_wait(object);
		break;
	case OBJECT_BEATEN:
		teacup_goon_beaten(object);
		break;
	case OBJECT_HURT:
		teacup_goon_hit_steps(object);
		break;
	}
	object_take_flinching_hit(object);
	if (object->state < TEACUP_GOON_RIDING)
	{
		if (object->parent->flags == OBJECT_FREE)
		{
			object->x_speed = 0;
			object->y_speed = 0;
			object->state = OBJECT_HURT;
		}
	}
}

/* Runs the unseen hub of the Krustyland ride whose arms carry goons in teacups, holding the camera back
   and limiting the riders let out by the players in the stage. */
void teacup_goon_ride_update(struct object *object, uint8_t state)
{
	switch (state)
	{
	case TEACUP_GOON_RIDE_START:
		teacup_goon_ride_start(object);
		break;
	case TEACUP_GOON_RIDE_PUT_IN_ARMS:
		teacup_goon_ride_put_in_arms(object);
		break;
	case TEACUP_GOON_RIDE_WAIT_SIGNAL:
		teacup_goon_ride_wait_signal(object);
		break;
	case TEACUP_GOON_RIDE_WAIT:
		teacup_goon_ride_wait(object);
		break;
	case TEACUP_GOON_RIDE_WAIT_ENEMIES:
		teacup_goon_ride_wait_enemies(object);
		break;
	case TEACUP_GOON_RIDE_END:
		teacup_goon_ride_end(object);
		break;
	}
	if (object->flags == OBJECT_FREE)
		return;
	if (object->x < 224)
		game.camera_x_held--;
	object->teacup_goon_ride.too_many_out = 0;
	if (krustyland_child_limits_by_players[game.stage_player_count] < object->teacup_goon_ride.riders_out)
		object->teacup_goon_ride.too_many_out++;
	if (!X_BETWEEN(object->x, PAST_LEFT(64), PAST_RIGHT(96)))
		object->flags = OBJECT_FREE;
}

/* Runs an arm of the ride, turning round the hub with two goons in teacups. */
void teacup_goon_ride_arm_update(struct object *object, uint8_t state)
{
	switch (state)
	{
	case TEACUP_GOON_RIDE_ARM_START:
		teacup_goon_ride_arm_start(object);
		return;
	case TEACUP_GOON_RIDE_ARM_WAIT_START:
		teacup_goon_ride_arm_wait_start(object);
		return;
	case TEACUP_GOON_RIDE_ARM_TURN:
		teacup_goon_ride_arm_turn(object);
		return;
	case TEACUP_GOON_RIDE_ARM_TURN_FOR_TIME:
		teacup_goon_ride_arm_turn_for_time(object);
		return;
	case TEACUP_GOON_RIDE_ARM_TURN_UNTIL_EMPTY:
		teacup_goon_ride_arm_turn_until_empty(object);
		return;
	}
	unreachable();
}

/* Runs the piece a beaten goon in a teacup sheds, which flies up, falls and blinks away. */
void teacup_goon_piece_update(struct object *object, uint8_t state)
{
	switch (state)
	{
	case TEACUP_GOON_PIECE_START:
		teacup_goon_piece_start(object);
		return;
	case TEACUP_GOON_PIECE_FALL:
		teacup_goon_piece_fall(object);
		return;
	case TEACUP_GOON_PIECE_BLINK:
		teacup_goon_piece_blink(object);
		return;
	}
	unreachable();
}

/* Sets up the ride's hub, unseen. */
void teacup_goon_ride_start(struct object *object)
{
	start_object_from_setup(object, teacup_goon_ride_setup);
	object->flags = OBJECT_HIDDEN;
	object->attributes = (object->attributes & ~OBJECT_PRIORITY) | OBJECT_PRIORITY_2;
	object->x += 64;
	object->state++;
}

/* Holds the scroll until fewer than 2 enemies are left, then puts in its three arms a third of a turn
   apart. */
void teacup_goon_ride_put_in_arms(struct object *object)
{
	game.camera_x_held--;
	if (game.enemies_present >= 2)
		return;
	object->state++;
	object->teacup_goon_ride.arms = 0;
	uint8_t ride_part_angle = TURN / 4;
	for (uint8_t ride_parts_left = 3; ride_parts_left != 0; ride_parts_left--)
	{
		struct object *arm = spawn_list_2_child(object, teacup_goon_ride_put_in_arms_child);

		if (arm == NULL)
			break;
		arm->teacup_goon_ride_arm.ride_hub = object;
		object->teacup_goon_ride.arms++;
		arm->teacup_goon_ride_arm.radius = 128;
		arm->teacup_goon_ride_arm.angle = ride_part_angle;
		ride_part_angle += 85;
		arm->teacup_goon_ride_arm.frame_offset = ride_parts_left * 8;
	}
}

/* Waits until the police car stop signal is set. */
void teacup_goon_ride_wait_signal(struct object *object)
{
	if (game.police_car_stop_signal)
	{
		object->timer = 64;
		object->state++;
	}
}

/* Waits 64 frames. */
void teacup_goon_ride_wait(struct object *object)
{
	if (--object->timer == 0)
		object->state++;
}

/* Waits until fewer than 2 enemies are left. */
void teacup_goon_ride_wait_enemies(struct object *object)
{
	if (game.enemies_present < 2)
		object->state++;
}

/* Once its arms and riders are gone, goes away, putting in a last goon. */
void teacup_goon_ride_end(struct object *object)
{
	if (object->teacup_goon_ride.arms != 0 || object->teacup_goon_ride.riders_out != 0)
		return;
	object->flags = OBJECT_FREE;
	spawn_child_object(object, teacup_goon_ride_end_child);
}

/* Sets up an arm of the ride, unseen, at its place round the hub. */
void teacup_goon_ride_arm_start(struct object *object)
{
	start_object_from_setup(object, teacup_goon_ride_setup);
	object->flags = OBJECT_HIDDEN;
	object->attributes = (object->attributes & ~OBJECT_PRIORITY) | OBJECT_PRIORITY_1;
	object->timer = 1;
	teacup_goon_ride_arm_orbit(object);
	object->action++;
	object->state++;
}

/* Puts in the arm's two fat goons in teacups, half a turn apart, and counts the riders on it. */
void teacup_goon_ride_arm_put_in_riders(struct object *object)
{
	object->teacup_goon_ride_arm.riders = 0;
	uint8_t ride_part_angle = TURN / 4;
	for (uint8_t ride_parts_left = 2; ride_parts_left != 0; ride_parts_left--)
	{
		struct object *rider = spawn_child_object(object, teacup_goon_ride_arm_put_in_riders_child);

		if (rider == NULL)
			break;
		object->teacup_goon_ride_arm.riders++;
		rider->teacup_goon.radius = 64;
		rider->teacup_goon.angle = ride_part_angle;
		ride_part_angle -= TURN / 2;
		rider->teacup_goon.leave_turn = ride_parts_left;
		rider->teacup_goon.frame_offset = rider->teacup_goon.leave_turn + object->teacup_goon_ride_arm.frame_offset;
		rider->timer = 1;
	}
}

/* Puts in its riders, then waits until the hub starts the ride. */
void teacup_goon_ride_arm_wait_start(struct object *object)
{
	if (object->action != 0)
	{
		object->action = 0;
		teacup_goon_ride_arm_put_in_riders(object);
	}
	if (object->teacup_goon_ride_arm.ride_hub->state == TEACUP_GOON_RIDE_WAIT_SIGNAL)
	{
		object->timer = 1;
		object->state++;
	}
}

/* Turns round the hub until the hub's next step. */
void teacup_goon_ride_arm_turn(struct object *object)
{
	if (--object->timer == 0)
	{
		object->timer = 1;
		teacup_goon_ride_arm_orbit(object);
	}
	if (object->teacup_goon_ride_arm.ride_hub->state == TEACUP_GOON_RIDE_WAIT)
	{
		object->timer = 1;
		object->teacup_goon_ride_arm.turn_time = 64;
		object->state++;
	}
}

/* Turns round the hub for 64 frames more. */
void teacup_goon_ride_arm_turn_for_time(struct object *object)
{
	if (--object->timer != 0)
		return;
	object->timer = 1;
	teacup_goon_ride_arm_orbit(object);
	if (--object->teacup_goon_ride_arm.turn_time == 0)
		object->state++;
}

/* Turns until both its riders are gone, then goes away, counted off the hub's arms. */
void teacup_goon_ride_arm_turn_until_empty(struct object *object)
{
	if (--object->timer == 0)
	{
		object->timer = 1;
		teacup_goon_ride_arm_orbit(object);
	}
	if (object->teacup_goon_ride_arm.riders == 0)
	{
		object->teacup_goon_ride_arm.ride_hub->teacup_goon_ride.arms--;
		object->flags = OBJECT_FREE;
	}
}

/* Moves the arm one step round the hub, by its angle and radius. */
void teacup_goon_ride_arm_orbit(struct object *object)
{
	struct object *hub = object->teacup_goon_ride_arm.ride_hub;

	object->teacup_goon_ride_arm.angle -= 1;
	orbit_offset(object->teacup_goon_ride_arm.angle, object->teacup_goon_ride_arm.radius);
	object->x_speed = PIXELS(hub->x + game.orbit_x_offset - object->x);
	game.orbit_y_offset >>= 1;
	object->y_speed = PIXELS(hub->y + game.orbit_y_offset - object->y);
}

/* Sends the piece flying up and away at a random speed, with one of two looks. */
void teacup_goon_piece_start(struct object *object)
{
	start_object_from_setup(object, teacup_goon_piece_setup);
	object->attributes = object->parent->attributes & OBJECT_PRIORITY;
	object->flags = OBJECT_SHOWN | OBJECT_IN_AIR;
	object->z_speed = PIXELS(4);
	uint8_t random = random_byte();
	object->x_speed = 0x100 | random;
	if (random & 1)
	{
		object->teacup_goon_piece.second_look++;
		object->animation = ANIMATION_RESTART | 57;
	}
	if (object->x >= 224)
		object->x_speed = -object->x_speed;
	object->state++;
	face_movement(object);
}

/* Falls and lands, lying with its landed look. */
void teacup_goon_piece_fall(struct object *object)
{
	object->z_speed -= PIXELS(3) / 32;
	if (!land_if_falling(object))
		return;
	if (!object->teacup_goon_piece.second_look)
		object->animation = ANIMATION_RESTART | 59;
	else
		object->animation = ANIMATION_RESTART | 58;
	object->x_speed = 0;
	object->timer = 32;
	object->state++;
}

/* Blinks for 32 frames and goes away. */
void teacup_goon_piece_blink(struct object *object)
{
	object->flags = (object->flags ^ OBJECT_SHOWN) | OBJECT_INVULNERABLE;
	if (--object->timer == 0)
		object->flags = OBJECT_FREE;
}

/* Beaten: the goon goes away with a sound, is counted off the hub and sheds its piece. */
void teacup_goon_beaten(struct object *object)
{
	queue_sound(SOUND_BURST);
	struct object *hub = object->teacup_goon.hub;
	if (--hub->teacup_goon_ride.riders_out & 0x80)
		hub->teacup_goon_ride.riders_out = 0;
	object->flags = OBJECT_FREE;
	object->points |= POINTS_DUE;
	spawn_list_2_child(object, teacup_goon_beaten_child);
	spawn_beaten_enemy_effect(object);
}

/* Runs the enemy's knock-back by its substep, keeping it on screen. */
void teacup_goon_hit_steps(struct object *object)
{
	switch (object->action_step)
	{
	case TEACUP_GOON_KNOCKED:
		teacup_goon_knocked(object);
		break;
	case TEACUP_GOON_KNOCKED_FALL:
		teacup_goon_knocked_fall(object);
		break;
	case TEACUP_GOON_KNOCKED_WAIT:
		teacup_goon_knocked_wait();
		break;
	}
	teacup_goon_keep_on_screen(object);
}

/* Gives the enemy its weak colour once its life is under 7. */
void teacup_goon_colour_by_health(struct object *object)
{
	uint8_t healthy = object->vitality >= 7;

	object->attributes = (object->attributes & OBJECT_PRIORITY) | teacup_goon_attributes_by_health[healthy];
}

/* Knocked back: flies up and away with a sound. */
void teacup_goon_knocked(struct object *object)
{
	object->animation = ANIMATION_RESTART | 4;
	object->attributes = (object->attributes & ~OBJECT_COLOUR) | 9;
	object->flags = OBJECT_SHOWN | OBJECT_IN_AIR;
	object->timer = 16;
	object->x_speed = PIXELS(2);
	if (object->blocked != 0)
	{
		if (object->x >= 224)
			object->x_speed = -object->x_speed;
	}
	else if (random_byte() & 1)
		object->x_speed = -object->x_speed;
	object->z_speed = PIXELS(2);
	object->action_step++;
	queue_sound(SOUND_HIT);
}

/* Falls back, blinking for its first 16 frames, and lands with a sound. */
void teacup_goon_knocked_fall(struct object *object)
{
	if (--object->timer > 16)
		teacup_goon_colour_by_health(object);
	else
	{
		object->attributes ^= OBJECT_OWN_COLOUR;
		object->animation_flags |= ANIMATION_DRAW_NOW;
	}
	object->z_speed -= PIXELS(1) / 8;
	if (!land_if_falling(object))
	{
		teacup_goon_knocked_wait();
		return;
	}
	queue_sound(SOUND_TEACUP_LANDS);
	object->animation = ANIMATION_RESTART | 3;
	object->action_step++;
	teacup_goon_colour_by_health(object);
}

/* Does nothing after landing. */
void teacup_goon_knocked_wait(void)
{
}

/* Sets up a fat goon in a teacup, hidden, riding on its arm. */
void teacup_goon_start(struct object *object)
{
	start_object_from_setup(object, teacup_goon_setup);
	object->teacup_goon.hub = object->parent->teacup_goon_ride_arm.ride_hub;
	object->shadow_player = 1;
	object->entrance_pending++;
	object->attributes = (object->attributes & ~OBJECT_PRIORITY) | OBJECT_PRIORITY_2;
	object->flags = OBJECT_HIDDEN;
	object->enemy_class--;
	object->action++;
	teacup_goon_follow_arm(object);
	object->state++;
}

/* Waits on its arm until the ride starts. */
void teacup_goon_wait_ride(struct object *object)
{
	if (object->action != 0)
	{
		object->frame_time = object->teacup_goon.frame_offset;
		object->action = 0;
	}
	if (object->parent->state != TEACUP_GOON_RIDE_ARM_TURN)
		return;
	object->state++;
	teacup_goon_follow_arm(object);
}

/* Shows the rider and follows its arm until the arm's next step. */
void teacup_goon_shown_on_ride(struct object *object)
{
	if (--object->timer == 0)
	{
		object->flags = OBJECT_SHOWN;
		object->timer = 1;
		teacup_goon_follow_arm(object);
	}
	if (object->parent->state == TEACUP_GOON_RIDE_ARM_TURN_FOR_TIME)
	{
		object->kind = KIND_FAT_GOON_IN_TEACUP;
		object->animation = ANIMATION_RESTART | 2;
		object->state++;
	}
}

/* Rides round with its arm until the arm turns for good. */
void teacup_goon_riding(struct object *object)
{
	if (--object->timer == 0)
	{
		object->timer = 1;
		teacup_goon_follow_arm(object);
	}
	if (object->parent->state == TEACUP_GOON_RIDE_ARM_TURN_UNTIL_EMPTY)
		object->state++;
}

/* Moves the rider one step round its arm. */
void teacup_goon_follow_arm(struct object *object)
{
	struct object *arm = object->parent;
	uint8_t angle;

	if (object->parameter != 1)
		angle = object->teacup_goon.angle + 2;
	else
		angle = object->teacup_goon.angle + 4;
	object->teacup_goon.angle = angle;
	object->teacup_goon.angle = angle;
	orbit_offset(angle, object->teacup_goon.radius);
	object->x_speed = PIXELS(arm->x + game.orbit_x_offset - object->x);
	game.orbit_y_offset >>= 1;
	game.orbit_y_offset >>= 1;
	object->y_speed = PIXELS(arm->y + game.orbit_y_offset - object->y);
}

/* Rides round until its turn comes with the arm at the front, then leaps off towards the players. */
void teacup_goon_leap_off(struct object *object)
{
	teacup_goon_follow_arm(object);
	struct object *arm = object->parent;
	if (arm->teacup_goon_ride_arm.riders <= object->teacup_goon.leave_turn)
	{
		struct object *hub = object->teacup_goon.hub;

		if (hub->teacup_goon_ride.too_many_out || arm->teacup_goon_ride_arm.angle < (TURN * 5) / 8 || arm->teacup_goon_ride_arm.angle >= (TURN * 7) / 8 || (object->teacup_goon.angle & 0x7F) < TURN / 32)
			return;
		hub->teacup_goon_ride.riders_out++;
		object->x_speed = random_byte() * 2;
		if (random_byte() & 1)
			object->x_speed = -object->x_speed;
		object->y_speed = -PIXELS(2);
		object->z_speed = PIXELS(4);
		object->flags = OBJECT_SHOWN | OBJECT_HITTABLE | OBJECT_IN_AIR | OBJECT_INVULNERABLE;
		object->entrance_pending = 0;
		object->attributes = (object->attributes & ~OBJECT_PRIORITY) | OBJECT_PRIORITY_1;
		object->state++;
		take_hit_box(object, teacup_goon_leap_off_box);
		object->box_dz = 48;
	}
}

/* Lands from its leap with a sound, is counted off its arm and is in play. */
void teacup_goon_leap_land(struct object *object)
{
	object->z_speed -= PIXELS(1) / 8;
	if (!land_if_falling(object))
		return;
	queue_sound(SOUND_TEACUP_LANDS);
	object->parent->teacup_goon_ride_arm.riders--;
	object->animation = ANIMATION_RESTART;
	object->enemy_class = ENEMY_CLASS_NONE;
	object->flags = OBJECT_SHOWN | OBJECT_HITTABLE;
	object->box_dz = 16;
	object->timer = 64;
	object->blocked = 0;
	object->parameter = 0;
	object->state++;
}

/* Takes its standing hit box. */
void teacup_goon_ready(struct object *object)
{
	take_hit_box(object, teacup_goon_body_box);
	object->state++;
	teacup_goon_ready_wait(object);
}

/* After 64 frames faces the nearest player and starts fighting. */
void teacup_goon_ready_wait(struct object *object)
{
	if (--object->timer == 0)
	{
		object->animation = ANIMATION_RESTART | 1;
		enemy_look_at_target(object, enemy_target_nearest_player(object));
		object->state++;
		object->action_step = 0;
	}
	teacup_goon_keep_on_screen(object);
}

/* Turns the enemy back with a hop when it goes off the screen's sides, and off walls up and down. */
void teacup_goon_keep_on_screen(struct object *object)
{
	uint16_t from_left_edge = object->x - 64;

	if (from_left_edge < 320)
		object->blocked = 0;
	else
	{
		if (object->blocked != 0)
		{
			if (floor_ahead_y(object) & 0x80)
				object->y_speed = -object->y_speed;
			return;
		}
		object->x_speed >>= 1;
		object->x_speed = -object->x_speed;
		object->blocked = 1;
		uint8_t random = random_byte();
		object->y_speed = random - PIXELS(1);
		if (!(random & 0x80))
			object->y_speed = -object->y_speed;
		object->z_speed = PIXELS(2);
		object->flags = OBJECT_SHOWN | OBJECT_IN_AIR;
		object->state = TEACUP_GOON_HOP_LAND;
		take_hit_box(object, teacup_goon_body_box);
		object->animation = ANIMATION_RESTART | 1;
	}
	if (floor_ahead_y(object) & 0x80)
		object->y_speed = -object->y_speed;
}

/* Runs the current step of the teacup goon's fight, keeping track of the nearest player. */
void teacup_goon_fight_steps(struct object *object)
{
	switch (object->action_step)
	{
	case TEACUP_GOON_SWITCH_SIDE:
		teacup_goon_switch_side(object);
		break;
	case TEACUP_GOON_APPROACH:
		teacup_goon_approach(object);
		break;
	case TEACUP_GOON_CHARGE:
		teacup_goon_charge(object);
		break;
	case TEACUP_GOON_CHARGE_HIT:
		teacup_goon_charge_hit(object);
		break;
	}
	if (!(game.frame_count & 0xF))
		enemy_target_nearest_player(object);
	enemy_look_at_target(object, object->target);
	teacup_goon_keep_on_screen(object);
}

/* Switches the side it comes at its target from. */
void teacup_goon_switch_side(struct object *object)
{
	object->teacup_goon.approach_side ^= 0x80;
	object->action_step++;
}

/* Walks across until it is 64 pixels or more past its target on its chosen side, then up or down until
   level with it, and stops. */
void teacup_goon_approach(struct object *object)
{
	int8_t past_side = object->target_direction - TURN / 4 - object->teacup_goon.approach_side;

	if (object->target_dx < 64 || past_side < 0)
	{
		object->y_speed = 0;
		object->x_speed = PIXELS(1);
		if (object->teacup_goon.approach_side & 0x80)
			object->x_speed = -object->x_speed;
	}
	else
	{
		object->x_speed = 0;
		object->y_speed = PIXELS(1);
		if (object->target_direction & 0x80)
			object->y_speed = -object->y_speed;
	}
	if (object->target_dy < 3)
	{
		object->timer = 16;
		object->animation = ANIMATION_RESTART | 2;
		object->x_speed = 0;
		object->y_speed = 0;
		object->action_step++;
	}
}

/* After a moment, charges at its target. */
void teacup_goon_charge(struct object *object)
{
	if (--object->timer != 0)
		return;
	object->y_speed = 0;
	object->x_speed = PIXELS(3);
	if (object->blocked != 0)
	{
		if (object->x >= 224)
			object->x_speed = -object->x_speed;
		object->action_step++;
		return;
	}
	if (object->target_direction >= TURN / 4 && object->target_direction < (TURN * 3) / 4)
		object->x_speed = -object->x_speed;
	face_movement(object);
	object->attributes ^= OBJECT_FACES_LEFT;
	object->action_step++;
}

/* Puts out the charging hit box one frame in eight. */
void teacup_goon_charge_hit(struct object *object)
{
	if (--object->timer & 7)
	{
		take_hit_box(object, teacup_goon_body_box);
		return;
	}
	take_hit_box(object, teacup_goon_leap_off_box);
}

/* Lands from its hop with a sound. */
void teacup_goon_hop_land(struct object *object)
{
	if (apply_gravity(object))
	{
		teacup_goon_colour_by_health(object);
		queue_sound(SOUND_TEACUP_LANDS);
		object->timer = 64;
		object->flags = OBJECT_SHOWN | OBJECT_HITTABLE;
		object->state++;
	}
	teacup_goon_keep_on_screen(object);
}

/* After 64 frames, gets ready to fight again. */
void teacup_goon_hop_wait(struct object *object)
{
	if (--object->timer == 0)
	{
		object->timer = 16;
		object->state = TEACUP_GOON_READY_WAIT;
	}
	teacup_goon_keep_on_screen(object);
}
