/**
 *    Name:        enemies/rising_zombie.c
 *    Description: the zombie that rises out of the ground and drifts toward an object
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    01-01-2027
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (Konami, 1991), decompiled into C by tools/decompile.py with the names of
 *    symbols.txt.
 */
#include "game.h"

/* Runs a rising zombie by its step: it waits, rises out of the ground and drifts toward its drift
   target. */
void rising_zombie_update(struct object *object, uint8_t state)
{
	switch (state)
	{
	case RISING_ZOMBIE_SETUP:
		rising_zombie_setup(object);
		return;
	case RISING_ZOMBIE_WAIT:
	case RISING_ZOMBIE_WAIT_2:
		rising_zombie_wait(object);
		return;
	case RISING_ZOMBIE_CLIMB_OUT:
	case RISING_ZOMBIE_CLIMB_OUT_2:
		rising_zombie_climb_out(object);
		return;
	case RISING_ZOMBIE_AIM:
		rising_zombie_aim(object);
		return;
	case RISING_ZOMBIE_STAND:
		rising_zombie_stand(object);
		return;
	case RISING_ZOMBIE_RISE_UP:
		rising_zombie_rise_up(object);
		return;
	case RISING_ZOMBIE_SET_OFF:
		rising_zombie_set_off(object);
		return;
	case RISING_ZOMBIE_DRIFT:
		rising_zombie_drift(object);
		return;
	case RISING_ZOMBIE_COUNT_DOWN:
		rising_zombie_count_down(object);
		return;
	case RISING_ZOMBIE_SLOW_DOWN:
		rising_zombie_slow_down(object);
		return;
	case RISING_ZOMBIE_CLIMB_OUT_AGAIN:
		rising_zombie_climb_out_again(object);
		return;
	case RISING_ZOMBIE_STAND_AGAIN:
		rising_zombie_stand_again(object);
		return;
	case RISING_ZOMBIE_WALK_OFF:
		rising_zombie_walk_off(object);
		return;
	}
	unreachable();
}

/* Sets the rising zombie up, hidden, with its wait, flags and the step it starts at from
   rising_zombie_appearances, and the object kept in stage_kept_object_2 to drift toward. */
void rising_zombie_setup(struct object *object)
{
	start_object_from_setup(object, rising_zombie_object_setup);
	object->flags = OBJECT_HIDDEN;
	object->rising_zombie.drift_target = game.stage_kept_object_2;
	const struct appearance *start = &rising_zombie_appearances[object->parameter & 0x7F];
	object->timer = start->wait;
	object->attributes = start->flags;
	object->state = start->step;
}

/* Counts the zombie's wait down, then shows it rising out of the ground with its sound. */
void rising_zombie_wait(struct object *object)
{
	if (--object->timer != 0)
		return;
	object->flags = OBJECT_SHOWN;
	object->animation = ANIMATION_RESTART | 18;
	object->state++;
	queue_sound(SOUND_ZOMBIE_RISES);
}

/* When the rising animation ends, plays the climbing-out one. */
void rising_zombie_climb_out(struct object *object)
{
	if (object->animation_flags & ANIMATION_ENDED)
	{
		object->animation = ANIMATION_RESTART | 7;
		object->state++;
	}
}

/* When the climbing-out animation ends, takes the direction toward the object it drifts to
   (drift_target) and waits 64 frames. */
void rising_zombie_aim(struct object *object)
{
	if (!(object->animation_flags & ANIMATION_ENDED))
		return;
	object->rising_zombie.direction = direction_to(object, object->rising_zombie.drift_target);
	object->timer = 64;
	object->state++;
}

/* Counts the wait down, then plays the zombie's standing animation and goes on for another 128 frames. */
void rising_zombie_stand(struct object *object)
{
	if (--object->timer == 0)
	{
		object->timer = 128;
		object->animation = ANIMATION_RESTART | 20;
		object->state++;
	}
}

/* When the zombie's animation ends, plays the next one and goes on. */
void rising_zombie_rise_up(struct object *object)
{
	if (object->animation_flags & ANIMATION_ENDED)
	{
		object->animation = ANIMATION_RESTART | 25;
		object->state++;
	}
}

/* Counts down, then sets the zombie drifting slowly in its direction for 128 frames. */
void rising_zombie_set_off(struct object *object)
{
	if (--object->timer != 0)
		return;
	set_speeds_from_direction(object, object->rising_zombie.direction, WALK_HALF_PIXELS(3) / 4);
	object->animation = ANIMATION_RESTART | 26;
	object->timer = 128;
	object->state++;
}

/* Counts the drift down, then stops its move in depth. */
void rising_zombie_drift(struct object *object)
{
	if (--object->timer == 0)
	{
		object->y_speed = 0;
		object->state++;
	}
}

/* Counts its timer down, then goes on to the next step. */
void rising_zombie_count_down(struct object *object)
{
	if (--object->timer == 0)
		object->state++;
}

/* Takes a little off its x speed each frame. */
void rising_zombie_slow_down(struct object *object)
{
	object->x_speed--;
}

/* The second way in: when the rising animation ends, plays the climbing-out one. */
void rising_zombie_climb_out_again(struct object *object)
{
	if (object->animation_flags & ANIMATION_ENDED)
	{
		object->animation = ANIMATION_RESTART | 7;
		object->state++;
	}
}

/* When the climbing-out animation ends, the zombie stands again. */
void rising_zombie_stand_again(struct object *object)
{
	if (object->animation_flags & ANIMATION_ENDED)
	{
		object->animation = ANIMATION_RESTART | 20;
		object->state++;
	}
}

/* Counts down, then sets the zombie walking slowly right and goes on to the step that slows it down. */
void rising_zombie_walk_off(struct object *object)
{
	if (--object->timer == 0)
	{
		object->x_speed = PIXELS(1) / 2;
		object->animation = ANIMATION_RESTART | 26;
		object->state = RISING_ZOMBIE_SLOW_DOWN;
	}
}
