/**
 *    Name:        objects/buzzing_chaser.c
 *    Description: the buzzing thing let out by the object falling off the shaking scenery
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    01-01-2027
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (Konami, 1991), decompiled into C by tools/decompile.py with the names of
 *    symbols.txt.
 */
#include "game.h"

/* Runs the buzzing thing that spirals out and chases a player for a while. */
void buzzing_chaser_update(struct object *object, uint8_t state)
{
	switch (state)
	{
	case BUZZING_CHASER_START:
		buzzing_chaser_start(object);
		break;
	case BUZZING_CHASER_RISE:
		buzzing_chaser_rise(object);
		break;
	case BUZZING_CHASER_SPIRAL_END:
		buzzing_chaser_spiral_end(object);
		break;
	case BUZZING_CHASER_CHASE:
		buzzing_chaser_chase(object);
		break;
	case BUZZING_CHASER_FLY_OFF:
		buzzing_chaser_fly_off(object);
		break;
	case BUZZING_CHASER_IDLE:
		buzzing_chaser_idle();
		break;
	}
	remove_off_screen(object, false);
}

/* Sets the chaser rising out with its sound, its chases_left at four. */
void buzzing_chaser_start(struct object *object)
{
	start_object_from_setup(object, buzzing_chaser_setup);
	object->flags = OBJECT_SHOWN;
	object->attributes = (object->attributes & ~OBJECT_PRIORITY) | OBJECT_PRIORITY_1;
	object->z_speed = PIXELS(1) / 4;
	object->timer = 32;
	object->buzzing_chaser.turn = 1;
	object->buzzing_chaser.speed = WALK_HALF_PIXELS(4);
	object->buzzing_chaser.chases_left = 4;
	queue_sound(SOUND_BUZZING);
	object->state++;
}

/* Rises for 32 frames while spiralling, then flies level. */
void buzzing_chaser_rise(struct object *object)
{
	if (--object->timer == 0)
	{
		object->z_speed = 0;
		object->animation = ANIMATION_RESTART | 30;
		object->timer = 32;
		object->state++;
	}
	buzzing_chaser_spiral(object);
}

/* Moves along a tightening spiral: its direction turning faster, its speed falling. */
void buzzing_chaser_spiral(struct object *object)
{
	if (!(object->timer & 1))
		return;
	object->buzzing_chaser.turn++;
	object->buzzing_chaser.speed--;
	object->buzzing_chaser.direction += object->buzzing_chaser.turn;
	set_speeds_from_direction(object, object->buzzing_chaser.direction, object->buzzing_chaser.speed);
}

/* After 32 frames more of spiralling, starts hitting and chasing. */
void buzzing_chaser_spiral_end(struct object *object)
{
	if (--object->timer != 0)
	{
		buzzing_chaser_spiral(object);
		return;
	}
	object->timer = 1;
	object->state++;
	object->flags = OBJECT_SHOWN | OBJECT_HITTABLE;
}

/* Chases its target (circling while it is down), buzzing and picking the nearest player every 64 frames,
   four times. */
void buzzing_chaser_chase(struct object *object)
{
	struct object *target = object->target;

	if (--object->timer != 0)
	{
		if (!(target->state & 0x80))
		{
			if (!(object->timer & 0xF))
			{
				uint16_t target_height = target->z + 48;
				uint16_t height = object->z;
				int16_t z_speed;

				if (height <= target_height)
					z_speed = PIXELS(1) / 4;
				else
					z_speed = -PIXELS(1) / 4;
				object->z_speed = z_speed;
			}
			if (object->timer >= 15)
			{
				object->buzzing_chaser.direction = direction_to(object, target);
				set_speeds_from_direction(object, object->buzzing_chaser.direction, WALK_HALF_PIXELS(4));
				return;
			}
		}
		object->buzzing_chaser.direction += TURN / 16;
		set_speeds_from_direction(object, object->buzzing_chaser.direction, WALK_HALF_PIXELS(4));
		buzzing_chaser_idle();
		return;
	}
	queue_sound(SOUND_BUZZING);
	object->timer = 64;
	target = enemy_target_nearest_player(object);
	if (--object->buzzing_chaser.chases_left == 0)
	{
		object->flags = OBJECT_SHOWN;
		object->z_speed = 0;
		object->timer = 32;
		object->state++;
		return;
	}
	object->buzzing_chaser.direction = direction_to(object, target);
	set_speeds_from_direction(object, object->buzzing_chaser.direction, WALK_HALF_PIXELS(4));
}

/* Does nothing. */
void buzzing_chaser_idle(void)
{
}

/* Circles for 32 frames more, then flies off to the left. */
void buzzing_chaser_fly_off(struct object *object)
{
	if (--object->timer == 0)
	{
		object->x_speed = -PIXELS(4);
		object->y_speed = 0;
		object->state++;
		return;
	}
	object->buzzing_chaser.direction += TURN / 16;
	set_speeds_from_direction(object, object->buzzing_chaser.direction, WALK_HALF_PIXELS(4));
	buzzing_chaser_idle();
}
