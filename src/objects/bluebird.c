/**
 *    Name:        objects/bluebird.c
 *    Description: the bluebird that comes in or is launched from the shaking scenery
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    01-01-2027
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (Konami, 1991), decompiled into C by tools/decompile.py with the names of
 *    symbols.txt.
 */
#include "game.h"

/* Runs the bluebird, a small creature that comes in or is launched from the shaking scenery and runs
   off. */
void bluebird_update(struct object *object, uint8_t state)
{
	switch (state)
	{
	case BLUEBIRD_START:
		bluebird_start(object);
		break;
	case BLUEBIRD_ENTER:
		bluebird_enter(object);
		break;
	case BLUEBIRD_LAND:
		bluebird_land(object);
		break;
	case BLUEBIRD_SIT:
		bluebird_sit(object);
		break;
	case BLUEBIRD_SIT_FOR_TIME:
		bluebird_sit_for_time(object);
		break;
	case BLUEBIRD_JUMP:
		bluebird_jump(object);
		break;
	case BLUEBIRD_RUN_OFF:
		bluebird_run_off(object);
		break;
	case BLUEBIRD_SPEED_UP:
		bluebird_speed_up(object);
		break;
	case BLUEBIRD_WAIT_LAUNCH:
		bluebird_wait_launch(object);
		break;
	case BLUEBIRD_LAUNCH_FLY:
		bluebird_launch_fly(object);
		break;
	case BLUEBIRD_SIT_ON_SCENERY:
		bluebird_sit_on_scenery(object);
		break;
	}
	if (object->state == BLUEBIRD_SPEED_UP && object->flags != OBJECT_FREE)
	{
		if (!X_BETWEEN(object->x, PAST_LEFT(64), PAST_RIGHT(64)))
			object->flags = OBJECT_FREE;
	}
}

/* Sets the creature up by its spawn's state: coming in, sitting still, or hidden on the shaking scenery. */
void bluebird_start(struct object *object)
{
	start_object_from_setup(object, bluebird_setup);
	object->shadow_player = 2;
	object->attributes = (object->attributes & ~OBJECT_PRIORITY) | OBJECT_PRIORITY_1;
	uint8_t parameter = object->parameter;
	if (!(parameter & 0x80))
	{
		object->flags = OBJECT_SHOWN | OBJECT_IN_AIR;
		const struct bluebird_entry *bluebird_entry = &bluebird_entries[object->parameter & 0x7F];
		object->z_speed = bluebird_entry->z_speed;
		object->x_speed = bluebird_entry->x_speed;
		object->x = bluebird_entry->x;
		object->timer = bluebird_entry->frames;
		bluebird_take_floor(object);
		object->state++;
		face_movement(object);
		return;
	}
	uint8_t masked_parameter = parameter & 0x7F;
	if (masked_parameter == 0)
	{
		object->animation = ANIMATION_RESTART | 3;
		object->state = BLUEBIRD_SIT;
		return;
	}
	object->parameter = masked_parameter - 1;
	object->flags = OBJECT_HIDDEN;
	object->animation = ANIMATION_RESTART | 2;
	object->state = BLUEBIRD_WAIT_LAUNCH;
}

/* Moves in for its frames, then stops moving across. */
void bluebird_enter(struct object *object)
{
	if (--object->timer == 0)
	{
		object->x_speed = 0;
		object->state++;
	}
	bluebird_take_floor(object);
}

/* Takes the height of the floor under it. */
void bluebird_take_floor(struct object *object)
{
	uint8_t cell = floor_at_offset(object, 0);

	if (!(cell & 0x80))
		object->floor_z = FLOOR_HEIGHT(cell);
}

/* Falls and, on landing, sits. */
void bluebird_land(struct object *object)
{
	object->z_speed -= PIXELS(1) / 8;
	if (land_if_falling(object))
	{
		object->animation = ANIMATION_RESTART | 1;
		object->flags = OBJECT_SHOWN | OBJECT_HITTABLE;
		object->timer = 128;
		object->state = BLUEBIRD_SIT_FOR_TIME;
	}
}

/* Sits, looking round, until it is hit or comes left of x 224; then jumps. */
void bluebird_sit(struct object *object)
{
	if (!(object->flags & OBJECT_WAS_HIT))
	{
		if (object->x >= 224)
		{
			if (!(game.frame_count & 0x3F))
			{
				object->animation = (object->animation ^ 2) | ANIMATION_RESTART;
				object->attributes ^= OBJECT_FACES_LEFT;
			}
			return;
		}
	}
	object->floor_z = 0;
	object->flags = OBJECT_SHOWN | OBJECT_IN_AIR;
	object->animation = ANIMATION_RESTART | 2;
	object->z_speed = PIXELS(2);
	object->timer = 16;
	object->state = BLUEBIRD_JUMP;
}

/* Starts the bluebird's jump. */
static void bluebird_start_jump(struct object *object)
{
	object->flags = OBJECT_SHOWN | OBJECT_IN_AIR;
	object->animation = ANIMATION_RESTART | 2;
	object->z_speed = PIXELS(2);
	object->timer = 16;
	object->state++;
}

/* Sits for its time, or until hit, then jumps. */
void bluebird_sit_for_time(struct object *object)
{
	if (!(object->flags & OBJECT_WAS_HIT))
	{
		if (--object->timer == 0)
			bluebird_start_jump(object);
		return;
	}
	bluebird_start_jump(object);
}

/* After its jump's 16 frames, levels off. */
void bluebird_jump(struct object *object)
{
	if (--object->timer == 0)
	{
		object->z_speed = 0;
		object->timer = 32;
		object->state++;
	}
}

/* After 32 frames goes off to the right, rising at half a pixel a frame. */
void bluebird_run_off(struct object *object)
{
	if (--object->timer != 0)
		return;
	object->x_speed = PIXELS(1);
	object->z_speed = PIXELS(1) / 2;
	object->state++;
	face_movement(object);
}

/* The bluebird goes faster each frame, up to 2 pixels a frame, still rising, and takes the height of the
   floor under it. */
void bluebird_speed_up(struct object *object)
{
	uint16_t x_speed = object->x_speed + PIXELS(1) / 32;

	if (x_speed < PIXELS(2))
		object->x_speed = x_speed;
	bluebird_take_floor(object);
}

/* Waits hidden until the shaking scenery is left of x 352, then is launched at the speeds
   bluebird_launches gives for its parameter. */
void bluebird_wait_launch(struct object *object)
{
	if (object->parent->x >= 352)
		return;
	object->flags = OBJECT_SHOWN | OBJECT_IN_AIR;
	const struct bluebird_launch *bluebird_launch = &bluebird_launches[object->parameter];
	object->x_speed = bluebird_launch->x_speed;
	object->y_speed = bluebird_launch->y_speed;
	object->z_speed = bluebird_launch->z_speed;
	object->bluebird.parent_x = bluebird_launch->parent_x;
	if (object->parameter == 2)
	{
		object->animation = ANIMATION_RESTART | 4;
		object->zoom_x = NORMAL_SIZE / 4;
		object->zoom_y = NORMAL_SIZE / 4;
	}
	object->timer = 64;
	object->state++;
	face_movement(object);
}

/* Flies out of the scenery (the third starting four times its size and shrinking to its own), then lands
   on it, setting it shaking from above. */
void bluebird_launch_fly(struct object *object)
{
	if (--object->timer == 0)
	{
		object->x_speed = 0;
		object->y_speed = 0;
		object->z_speed = 0;
		object->flags = OBJECT_SHOWN | OBJECT_HITTABLE;
		object->parent->state = 0xFD;
		if (object->parameter != 0)
			object->animation = ANIMATION_RESTART | 3;
		else
			object->animation = ANIMATION_RESTART | 1;
		object->state++;
		return;
	}
	if (object->parameter != 2)
	{
		if (object->parameter == 8)
			object->animation = ANIMATION_RESTART | 2;
		return;
	}
	object->flags = OBJECT_SHOWN | OBJECT_ZOOMED | OBJECT_IN_AIR;
	if (object->timer >= 48)
	{
		object->zoom_x += 3;
		object->zoom_y = object->zoom_x;
	}
	else if (object->timer == 8)
		object->animation = ANIMATION_RESTART | 2;
}

/* Sits on the scenery, looking round, until it stops shaking, is hit, or comes left of its x; then jumps
   off. */
void bluebird_sit_on_scenery(struct object *object)
{
	if (!((random_byte() + object->parameter) & 0x3F))
	{
		object->animation = (object->animation ^ 2) | ANIMATION_RESTART;
		object->attributes ^= OBJECT_FACES_LEFT;
	}
	struct object *scenery = object->parent;
	if (scenery->flags & OBJECT_HITTABLE)
	{
		if (!(object->flags & OBJECT_WAS_HIT))
		{
			if (object->bluebird.parent_x <= scenery->x)
				return;
		}
		scenery->state = 0xFD;
	}
	object->flags = OBJECT_SHOWN | OBJECT_IN_AIR;
	object->animation = ANIMATION_RESTART | 2;
	object->z_speed = PIXELS(2);
	object->timer = 1;
	object->state = BLUEBIRD_RUN_OFF;
}
