/**
 *    Name:        engine/directions.c
 *    Description: speeds from a direction, the sine tables, the direction from one object to another
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    01-01-2027
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (Konami, 1991), decompiled into C by tools/decompile.py with the names of
 *    symbols.txt.
 */
#include "game.h"

/* Turns the object to face the way its target_direction points (left when it is 64 to 191, in 256ths of
   a turn). */
void face_target(struct object *object)
{
	object->attributes &= ~OBJECT_FACES_LEFT;
	if (object->target_direction >= TURN / 4 && object->target_direction < (TURN * 3) / 4)
		object->attributes |= OBJECT_FACES_LEFT;
}

/* Turns the object to face the way it moves across, when it moves. */
void face_movement(struct object *object)
{
	if (object->x_speed == 0)
		return;
	if (object->x_speed >= 0)
		object->attributes &= ~OBJECT_FACES_LEFT;
	else
		object->attributes |= OBJECT_FACES_LEFT;
}

/* Finds the nearest player in play to the object (nearest_player_found); the distance it gives back,
   when asked, is that of the last player it measured, not of the nearest. True when there is one. */
bool find_nearest_player(struct object *object, uint8_t *p_last_distance)
{
	bool player_found;

	if (game.stage_player_count != 0)
	{
		struct object *player = &game.objects[0];
		uint16_t distance = 0x7FFF;
		uint16_t nearest_player_distance = 0x7FFF;

		for (uint8_t players_to_check = 0; players_to_check < 4; players_to_check++)
		{
			if (player->flags != OBJECT_FREE && !(player->state & 0x80))
			{
				int16_t x_distance = object->x - player->x;

				if (x_distance < 0)
					x_distance = -x_distance;
				int16_t y_distance = object->y - player->y;
				if (y_distance < 0)
					y_distance = -y_distance;
				distance = x_distance + y_distance;
				if (distance < nearest_player_distance)
				{
					nearest_player_distance = distance;
					game.nearest_player_found = player;
				}
			}
			player = player + 2;
		}
		if (p_last_distance != NULL)
			*p_last_distance = distance;
		player_found = nearest_player_distance < 0x7F00;
	}
	else
		player_found = false;
	return player_found;
}

/* Sets the object's y and x speeds from a direction (in 256ths of a turn: 0 is +x, 64 +y) and a speed:
   the speed times the sine and the cosine, over 16. */
void set_speeds_from_direction(struct object *object, uint8_t walk_direction, uint8_t walk_speed)
{
	object->y_speed = scaled_sine(walk_direction, walk_speed);
	object->x_speed = scaled_sine_from_table(sines, walk_direction + TURN / 4, walk_speed);
}

/* The sine of a direction (sines) times a factor, over 16, signed. */
int16_t scaled_sine(uint8_t walk_direction, uint8_t walk_speed)
{
	return scaled_sine_from_table(sines, walk_direction, walk_speed);
}

/* The sine of a direction times a factor, over 16, signed, from the quarter-wave table given. */
int16_t scaled_sine_from_table(const uint8_t *quarter_wave, uint8_t direction, uint8_t walk_speed)
{
	int8_t sine_direction = direction;

	direction &= 0x7F;
	if (direction & 0x40)
		direction = TURN / 4 - (direction & 0x3F);
	uint8_t sine = quarter_wave[direction];
	int16_t heading;
	if (walk_speed != 0)
		heading = (sine * walk_speed) >> 4;
	else
		heading = sine * 16;
	if (sine_direction < 0)
		heading = -heading;
	return heading;
}

/* Gives the signed sine of a direction at walking speed, from the walk_sines quarter wave (1.25 pixels a
   frame at a quarter turn). */
int16_t walk_sine(uint8_t sine)
{
	return walk_sine_from_table(walk_sines, sine);
}

/* The sine of a direction from the quarter-wave table given, times 16, signed. */
int16_t walk_sine_from_table(const uint8_t *quarter_wave, uint8_t heading)
{
	int8_t sine_direction = heading;

	heading &= 0x7F;
	if (heading & 0x40)
		heading = TURN / 4 - (heading & 0x3F);
	int16_t speed = quarter_wave[heading] << 4;
	if (sine_direction < 0)
		speed = -speed;
	return speed;
}

/* Sets the object's y and x speeds to walk in a direction (in 256ths of a turn) at the walking speed. */
void set_walk_speeds_from_direction(struct object *object, uint8_t heading)
{
	object->y_speed = walk_sine(heading);
	heading += TURN / 4;
	object->x_speed = walk_sine_from_table(walk_sines, heading);
}

/* The direction from the object to a point as deep as the other one and so many pixels away in x, in 256ths
   of a turn (0 is +x, 64 +y), from the arctangent of the shorter distance over the longer. */
static uint8_t direction_by_distances(int16_t x_distance, int16_t y_distance)
{
	int8_t direction_dx_sign = x_distance >> 8;
	uint16_t direction_dx = x_distance < 0 ? -x_distance : x_distance;
	int8_t direction_dy_sign = y_distance >> 8;
	uint16_t direction_dy = y_distance < 0 ? -y_distance : y_distance;
	int8_t shifts = 6;
	uint8_t angle;

	if (direction_dx < direction_dy)
	{
		while (direction_dy >= 256)
		{
			direction_dy >>= 1;
			shifts--;
		}
		if (shifts != 0)
		{
			if (shifts >= 0)
			{
				do
				{
					direction_dx *= 2;
					shifts--;
				} while (shifts != 0);
			}
			else
			{
				do
				{
					direction_dx >>= 1;
					shifts++;
				} while (shifts != 0);
			}
		}
		angle = TURN / 4 - arctangents[direction_dx / direction_dy];
	}
	else
	{
		while (direction_dx >= 256)
		{
			direction_dx >>= 1;
			shifts--;
		}
		if (shifts != 0)
		{
			if (shifts >= 0)
			{
				do
				{
					direction_dy *= 2;
					shifts--;
				} while (shifts != 0);
			}
			else
			{
				do
				{
					direction_dy >>= 1;
					shifts++;
				} while (shifts != 0);
			}
		}
		angle = arctangents[direction_dx == 0 ? 0 : direction_dy / direction_dx];
	}
	if (direction_dx_sign >= 0)
	{
		if (direction_dy_sign < 0)
			angle = -angle;
		return angle;
	}
	angle += TURN / 2;
	if (direction_dy_sign >= 0)
		angle = -angle;
	return angle;
}

/* The direction from the object to a point beside the other one, a signed number of pixels away from it
   in x. */
uint8_t direction_to_beside(struct object *object, struct object *other, int8_t x_offset)
{
	return direction_by_distances(x_offset + x_of_target(other) - object->x, y_of_target(other) - object->y);
}

/* The direction from the object to the other one, in 256ths of a turn (0 is +x, 64 +y), from the
   arctangent of the shorter distance over the longer. */
uint8_t direction_to(struct object *object, struct object *other)
{
	return direction_by_distances(x_of_target(other) - object->x, y_of_target(other) - object->y);
}

/* The direction from the object to a place. */
uint8_t direction_to_place(const struct object *object, const struct place *place)
{
	return direction_by_distances(place->x - object->x, place->y - object->y);
}
