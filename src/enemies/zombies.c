/**
 *    Name:        enemies/zombies.c
 *    Description: stage 3's zombie, with its swipe, its burrow and its leap, and the wandering zombie that rises, walks a while and sinks back
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    01-01-2027
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (Konami, 1991), decompiled into C by tools/decompile.py with the names of
 *    symbols.txt.
 */
#include "game.h"

/* Runs a zombie (stage 3) by its step: its setup, its way out of the ground, then the shared enemy steps
   (choosing and running an action, the hit reaction); checks its hits and removes it off screen. */
void zombie_update(struct object *object, uint8_t state)
{
	switch (state)
	{
	case ZOMBIE_SETUP:
		zombie_setup(object);
		break;
	case ZOMBIE_COME_OUT:
		zombie_come_out(object);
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

/* The zombies' close attack by its step: a swipe at the player, then a step back. */
void zombie_swipe_action(struct object *object, uint8_t step)
{
	switch (step)
	{
	case ZOMBIE_SWIPE_START:
		zombie_swipe_start(object);
		return;
	case ZOMBIE_SWIPE_HIT:
		zombie_swipe_hit(object);
		return;
	case ZOMBIE_SWIPE_RECOVER:
		zombie_swipe_recover(object);
		return;
	case ZOMBIE_SWIPE_STEP_BACK:
		zombie_swipe_step_back(object);
		return;
	case ZOMBIE_SWIPE_END:
		zombie_swipe_end(object);
		return;
	}
	unreachable();
}

/* Runs a grabbing zombie that rises after a wait, walks one way for a while and sinks back; when hit it
   sinks at once. */
void wandering_zombie_update(struct object *object, uint8_t state)
{
	if (game_rules.no_wandering_zombie)
		return;
	switch (state)
	{
	case WANDERING_ZOMBIE_SETUP:
		wandering_zombie_setup(object);
		break;
	case WANDERING_ZOMBIE_WAIT:
		wandering_zombie_wait(object);
		break;
	case WANDERING_ZOMBIE_SET_OFF:
		wandering_zombie_set_off(object);
		break;
	case WANDERING_ZOMBIE_WALK:
		wandering_zombie_walk(object);
		break;
	case WANDERING_ZOMBIE_REMOVE_WHEN_GONE:
		wandering_zombie_remove_when_gone(object);
		break;
	case OBJECT_BEATEN:
	case OBJECT_HURT:
		wandering_zombie_hit(object);
		break;
	}
	object_take_flinching_hit(object);
	enemy_remove_off_screen(object);
}

/* The zombies' burrowing attack by its step: it sinks into the ground, moves under it and comes up again
   elsewhere. */
void zombie_burrow_action(struct object *object, uint8_t step)
{
	switch (step)
	{
	case ZOMBIE_BURROW_START:
		zombie_burrow_start(object);
		return;
	case ZOMBIE_BURROW_MOVE:
		zombie_burrow_move(object);
		return;
	case ZOMBIE_BURROW_SURFACE:
		zombie_burrow_surface(object);
		return;
	case ZOMBIE_BURROW_END:
		zombie_burrow_end(object);
		return;
	}
	unreachable();
}

/* The zombies' far attack, by its step: a leap at the player. */
void zombie_leap_action(struct object *object, uint8_t step)
{
	switch (step)
	{
	case ZOMBIE_LEAP_START:
		zombie_leap_start(object);
		return;
	case ZOMBIE_LEAP_TAKE_OFF:
		zombie_leap_take_off(object);
		return;
	case ZOMBIE_LEAP_RISE:
		zombie_leap_rise(object);
		return;
	case ZOMBIE_LEAP_FALL:
		zombie_leap_fall(object);
		return;
	case ZOMBIE_LEAP_TURN:
		zombie_leap_turn(object);
		return;
	case ZOMBIE_LEAP_END:
		zombie_leap_end(object);
		return;
	}
	unreachable();
}

/* When a wandering zombie is hit: by its action it starts sinking, then goes when that ends. */
void wandering_zombie_hit(struct object *object)
{
	switch (object->action)
	{
	case WANDERING_ZOMBIE_START_SINKING:
		wandering_zombie_start_sinking(object);
		return;
	case WANDERING_ZOMBIE_REMOVE_WHEN_SUNK:
		wandering_zombie_remove_when_sunk(object);
		return;
	}
}

/* Starts the wandering zombie's sinking animation (its base animation in its parameter, plus 2). */
void wandering_zombie_start_sinking(struct object *object)
{
	object->animation = (object->parameter + 2) | ANIMATION_RESTART;
	object->action++;
}

/* Frees the wandering zombie's slot when its sinking animation ends. */
void wandering_zombie_remove_when_sunk(struct object *object)
{
	if (object->animation_flags & ANIMATION_ENDED)
		object->flags = OBJECT_FREE;
}

/* Sets the wandering zombie up, hidden, with its wait, how long it walks, its direction and its
   animation from wandering_zombie_moves by its parameter. */
void wandering_zombie_setup(struct object *object)
{
	start_object_from_setup(object, wandering_zombie_object_setup);
	object->flags = OBJECT_HIDDEN;
	const struct timed_move *move = &wandering_zombie_moves[object->parameter & 0x7F];
	object->wandering_zombie.wait = move->delay;
	object->timer = move->travel;
	object->parameter = move->animation;
	object->wandering_zombie.direction = move->direction;
	object->animation = object->parameter;
	object->state++;
}

/* Counts the wandering zombie's wait down, then shows it rising, turned to the nearest player. */
void wandering_zombie_wait(struct object *object)
{
	if (--object->wandering_zombie.wait != 0)
		return;
	enemy_look_at_target(object, enemy_target_nearest_player(object));
	object->flags = OBJECT_SHOWN;
	object->animation |= ANIMATION_RESTART;
	object->state++;
	enemy_face_target(object);
}

/* When the rising animation ends, sets the wandering zombie walking in its direction
   (wandering_zombie.direction), facing the way it goes. */
void wandering_zombie_set_off(struct object *object)
{
	if (!(object->animation_flags & ANIMATION_ENDED))
		return;
	object->flags = OBJECT_SHOWN | OBJECT_HITTABLE;
	set_walk_speeds_from_direction(object, object->wandering_zombie.direction);
	object->animation = (object->parameter + 1) | ANIMATION_RESTART;
	object->state++;
	face_movement(object);
}

/* Counts the wandering zombie's walk down, then stops it and starts it sinking. */
void wandering_zombie_walk(struct object *object)
{
	if (--object->timer == 0)
	{
		object->x_speed = 0;
		object->y_speed = 0;
		object->animation = (object->parameter + 2) | ANIMATION_RESTART;
		object->flags = object->animation;
		object->state++;
	}
}

/* Frees the wandering zombie's slot when its sinking animation ends. */
void wandering_zombie_remove_when_gone(struct object *object)
{
	if (object->animation_flags & ANIMATION_ENDED)
		object->flags = OBJECT_FREE;
}

/* Sets a zombie up: with 128 added to its parameter it comes in at once with the behaviour
   zombie_behaviour, turned to its player; otherwise it stays hidden and takes its parameter, sprite
   attributes and behaviour from zombie_behaviours by its parameter. */
void zombie_setup(struct object *object)
{
	start_object_from_setup(object, zombie_object_setup);
	object->zombie.vanishes = 1;
	if (object->parameter & 0x80)
	{
		object->behaviour = zombie_behaviour;
		enemy_look_at_target(object, enemy_target_nearest_player(object));
		object->parameter = 0;
		object->state = ENEMY_THINK;
		return;
	}
	object->flags = OBJECT_HIDDEN;
	const struct behaviour_choice *choice = &zombie_behaviours[object->parameter & 0x7F];
	object->parameter = choice->state;
	object->attributes = choice->flags | (object->attributes & OBJECT_PRIORITY);
	object->behaviour = choice->behaviour;
	object->state++;
}

/* The zombie's way in, by its action: rising out of the ground, or walking in as a grabbing zombie,
   until it joins the fight. */
void zombie_come_out(struct object *object)
{
	switch (object->action)
	{
	case ZOMBIE_START_COMING_OUT:
		zombie_start_coming_out(object);
		return;
	case ZOMBIE_FINISH_RISING:
		zombie_finish_rising(object);
		return;
	case ZOMBIE_FINISH_CLIMBING:
		zombie_finish_climbing(object);
		return;
	case ZOMBIE_REMOVE_WHEN_SUNK:
		zombie_remove_when_sunk(object);
		return;
	case ZOMBIE_WALK_IN:
		zombie_walk_in(object);
		return;
	}
}

/* Starts the zombie's way in: either walking in from the side's edge as a grabbing zombie, or rising out
   of the ground with its sound. */
void zombie_start_coming_out(struct object *object)
{
	if ((object->parameter & 3) == 3)
		object->vitality = 8;
	enemy_look_at_target(object, enemy_target_nearest_player(object));
	uint8_t parameter = object->parameter;
	if (parameter & 0x80)
	{
		object->flags = OBJECT_SHOWN;
		object->kind = KIND_GRABBING_ZOMBIE;
		object->animation = ANIMATION_RESTART | 16;
		object->x_speed = PIXELS(1);
		if (object->x >= 224)
			object->x_speed = -object->x_speed;
		object->timer = 128;
		object->action = ZOMBIE_WALK_IN;
		return;
	}
	object->parameter = parameter & 0x7F;
	object->flags = OBJECT_SHOWN;
	object->animation = ANIMATION_RESTART | 18;
	object->action++;
	queue_sound(SOUND_ZOMBIE_RISES);
}

/* Unused: does nothing. */
void unused_zombie_no_op(void)
{
}

/* When the zombie's rising animation ends, makes it hittable and, for a parameter of 0 or 1, plays its
   climbing-out animation; others join the fight at once. */
void zombie_finish_rising(struct object *object)
{
	if (!(object->animation_flags & ANIMATION_ENDED))
		return;
	object->flags = OBJECT_SHOWN | OBJECT_HITTABLE;
	if (object->parameter >= 2)
	{
		object->retarget_time = 16;
		object->parameter = 0;
		object->state++;
		return;
	}
	object->animation = ANIMATION_RESTART | 7;
	object->action++;
}

/* When the climbing-out animation ends, a zombie with parameter 1 joins the fight; one with parameter 0
   sinks back into the ground, out of reach. */
void zombie_finish_climbing(struct object *object)
{
	if (!(object->animation_flags & ANIMATION_ENDED))
		return;
	if (object->parameter == 0)
	{
		object->flags = OBJECT_SHOWN;
		object->animation = ANIMATION_RESTART | 19;
		object->action++;
		return;
	}
	object->retarget_time = 16;
	object->parameter = 0;
	object->state++;
}

/* Frees the zombie's slot when its sinking animation ends. */
void zombie_remove_when_sunk(struct object *object)
{
	if (object->animation_flags & ANIMATION_ENDED)
		object->flags = OBJECT_FREE;
}

/* Walks the zombie in for the time of its timer, then turns it back into a zombie rising out of the
   ground, with its sound. */
void zombie_walk_in(struct object *object)
{
	if (--object->timer != 0)
		return;
	object->x_speed = 0;
	object->kind = KIND_ZOMBIE;
	object->animation = ANIMATION_RESTART | 18;
	object->action = ZOMBIE_FINISH_RISING;
	queue_sound(SOUND_ZOMBIE_RISES);
}

/* Starts the zombie sinking into the ground. */
void zombie_burrow_start(struct object *object)
{
	object->animation = ANIMATION_RESTART | 19;
	object->action_step++;
}

/* When the zombie has sunk, moves it under the ground toward its player: across if it is far, along the
   depth if it is near. */
void zombie_burrow_move(struct object *object)
{
	uint8_t frame_flags = object->animation_flags;

	if (frame_flags & ANIMATION_MARK)
		object->flags = OBJECT_SHOWN;
	if (!(frame_flags & ANIMATION_ENDED))
		return;
	if (object->target_dx < 64)
	{
		object->timer = 32;
		object->y_speed = PIXELS(1) / 2;
		if (object->target_direction & 0x80)
			object->y_speed = -object->y_speed;
		object->action_step++;
		return;
	}
	enemy_go_across_at_target(object, PIXELS(3) / 2, 80);
}

/* When the zombie's move under the ground is over, stops it and brings it up again with its sound,
   facing its player. */
void zombie_burrow_surface(struct object *object)
{
	if (--object->timer != 0)
		return;
	object->flags = OBJECT_SHOWN;
	object->x_speed = 0;
	object->y_speed = 0;
	object->animation = ANIMATION_RESTART | 18;
	object->action_step++;
	queue_sound(SOUND_ZOMBIE_RISES);
	enemy_face_target(object);
}

/* Makes the zombie hittable on the rising animation's marked frame and ends the action when it ends. */
void zombie_burrow_end(struct object *object)
{
	uint8_t frame_flags = object->animation_flags;

	if (frame_flags & ANIMATION_MARK)
		object->flags = OBJECT_SHOWN | OBJECT_HITTABLE;
	if (frame_flags & ANIMATION_ENDED)
	{
		object->state = ENEMY_THINK;
		object->timer = 0;
	}
}

/* Turns the zombie to its player and starts its crouch before the leap. */
void zombie_leap_start(struct object *object)
{
	face_target(object);
	object->animation = ANIMATION_RESTART | 17;
	object->action_step++;
}

/* On the crouch's marked frame, sends the zombie leaping toward its player with a sound. */
void zombie_leap_take_off(struct object *object)
{
	if (!(object->animation_flags & ANIMATION_MARK))
		return;
	queue_sound(SOUND_FALL);
	object->x_speed = PIXELS(1);
	object->z_speed = PIXELS(4);
	if (object->target_direction >= TURN / 4 && object->target_direction < (TURN * 3) / 4)
		object->x_speed = -object->x_speed;
	object->flags = OBJECT_SHOWN | OBJECT_HITTABLE | OBJECT_IN_AIR;
	object->animation_flags = ANIMATION_DRAW_NOW;
	object->action_step++;
}

/* Slows the zombie's leap as it rises; once it falls, gives it its attacking hit box. */
void zombie_leap_rise(struct object *object)
{
	if (object->z_speed >= 0)
	{
		object->z_speed -= PIXELS(1) / 16;
		zombie_leap_land(object);
		return;
	}
	take_hit_box(object, zombie_leap_fall_box);
	object->action_step++;
	zombie_leap_fall(object);
}

/* Pulls the zombie down faster as it falls, then checks its landing. */
void zombie_leap_fall(struct object *object)
{
	object->z_speed -= PIXELS(1) / 4;
	zombie_leap_land(object);
}

/* When the leaping zombie lands, gives it back its plain hit box and stops it with the landing sound and
   a wait. */
void zombie_leap_land(struct object *object)
{
	if (!land_if_falling(object))
		return;
	take_hit_box(object, zombie_body_box);
	object->x_speed = 0;
	queue_sound(SOUND_THUD);
	object->timer = 32;
	object->action_step++;
}

/* Holds the zombie still after landing, then turns it round. */
void zombie_leap_turn(struct object *object)
{
	object->animation = ANIMATION_RESTART | 16;
	if (--object->timer == 0)
	{
		object->timer = 32;
		object->action_step++;
		object->attributes ^= OBJECT_FACES_LEFT;
	}
}

/* Holds the zombie still a moment more and ends the action. */
void zombie_leap_end(struct object *object)
{
	object->animation = ANIMATION_RESTART | 16;
	if (--object->timer == 0)
	{
		object->state = ENEMY_THINK;
		object->timer = 0;
	}
}

/* Starts the zombie's swipe, turned to its player. */
void zombie_swipe_start(struct object *object)
{
	object->animation = ANIMATION_RESTART | 16;
	object->action_step++;
	face_target(object);
}

/* On the swipe's marked frame, gives the zombie its attacking hit box. */
void zombie_swipe_hit(struct object *object)
{
	if (!(object->animation_flags & ANIMATION_MARK))
		return;
	object->action_step++;
	take_hit_box(object, zombie_swipe_hit_box);
}

/* Gives the zombie back its plain hit box and goes on to its step back. */
void zombie_swipe_recover(struct object *object)
{
	take_hit_box(object, zombie_body_box);
	object->action_step++;
	zombie_swipe_step_back(object);
}

/* When the swipe ends, walks the zombie backwards for 32 frames. */
void zombie_swipe_step_back(struct object *object)
{
	if (!(object->animation_flags & ANIMATION_ENDED))
		return;
	object->animation = ANIMATION_RESTART | 1;
	object->x_speed = -PIXELS(1);
	if (object->attributes & OBJECT_FACES_LEFT)
		object->x_speed = -object->x_speed;
	object->timer = 32;
	object->action_step++;
}

/* Stops the zombie's step back when its time is up and ends the action. */
void zombie_swipe_end(struct object *object)
{
	if (--object->timer != 0)
		return;
	object->x_speed = 0;
	object->state = ENEMY_THINK;
	object->timer = 0;
}

/* Unused: when its animation ends, sets its timer to 1 and goes back to coming out. */
void unused_zombie_restart_at_animation_end(struct object *object)
{
	if (object->animation_flags & ANIMATION_ENDED)
	{
		object->timer = 1;
		object->state = 1;
	}
}
