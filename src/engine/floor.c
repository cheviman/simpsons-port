/**
 *    Name:        engine/floor.c
 *    Description: the floor map: the cell under an object or where its speeds take it
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    01-01-2027
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (Konami, 1991), decompiled into C by tools/decompile.py with the names of
 *    symbols.txt.
 */
#include "game.h"

/* Returns the floor map's cell at the object's place moved by floor_probe_dx across and floor_probe_dy
   on the floor. */
int8_t floor_at_scratch_offset(struct object *object)
{
	game.floor_offset_x = game.floor_probe_dx;
	game.floor_offset_y = game.floor_probe_dy;
	uint8_t row = floor_cell_at(object);
	return FLOOR_CELL_AT(game.floor_cell_column, row);
}

/* Unused: on a floor, takes the floor cell's height and sprite priority under the object. */
void unused_take_floor_height_and_priority(struct object *object)
{
	uint8_t floor_cell = floor_at_offset(object, 0);

	if (!(floor_cell & 0x80))
	{
		uint8_t floor_priority_bits = floor_cell;

		object->floor_z = FLOOR_HEIGHT(floor_cell);
		floor_priority_bits &= 0x30;
		object->attributes = (object->attributes & ~OBJECT_PRIORITY) | floor_priority_bits;
	}
}

/* Gives the row of the floor map's cell under the object; its column is left in floor_cell_column. */
uint8_t floor_cell_under(struct object *object)
{
	game.floor_offset_x = 0;
	game.floor_offset_y = 0;
	return floor_cell_at(object);
}

/* The floor map's cell at the object's place moved the given pixels across: its low four bits the
   floor's height in steps of 8, the next two the sprites' priority there, the top bit no floor. */
uint8_t floor_at_offset(struct object *object, uint8_t x_offset)
{
	game.floor_offset_x = x_offset << 8;
	game.floor_offset_y = 0;
	uint8_t row = floor_cell_at(object);
	return FLOOR_CELL_AT(game.floor_cell_column, row);
}

/* The floor map's cell where the object's x speed takes it next. */
uint8_t floor_ahead_x(struct object *object)
{
	game.floor_offset_x = object->x_speed;
	game.floor_offset_y = 0;
	uint8_t row = floor_cell_at(object);
	return FLOOR_CELL_AT(game.floor_cell_column, row);
}

/* The floor map's cell where the object's y speed takes it next. */
uint8_t floor_ahead_y(struct object *object)
{
	game.floor_offset_x = 0;
	game.floor_offset_y = object->y_speed;
	uint8_t row = floor_cell_at(object);
	return FLOOR_CELL_AT(game.floor_cell_column, row);
}

/* The floor map's cell where the object's x and y speeds take it next. */
uint8_t floor_ahead(struct object *object)
{
	game.floor_offset_x = object->x_speed;
	game.floor_offset_y = object->y_speed;
	uint8_t row = floor_cell_at(object);
	return FLOOR_CELL_AT(game.floor_cell_column, row);
}

/* Gives the row of the floor map's cell (64 cells of 8 pixels a row) at the object's place moved by
   floor_offset_x and floor_offset_y; its column is left in floor_cell_column. */
uint8_t floor_cell_at(struct object *object)
{
	uint32_t cell_x = PIXELS(object->x) + object->x_fraction + game.floor_offset_x;
	uint16_t map_x = (cell_x >> 8) + game.camera_x;
	uint16_t map_column_x = map_x - 64;

	game.floor_cell_column = (map_column_x >> 3) & 0x3F;
	uint32_t cell_y = PIXELS(object->y) + object->y_fraction + game.floor_offset_y;
	uint8_t map_y = 112 - (cell_y >> 8) + game.camera_y;
	return map_y / 8;
}

/* Unused: on a floor, takes the floor cell's sprite priority under the object and marks it active. */
void unused_take_floor_priority(struct object *object)
{
	uint8_t floor_cell = floor_at_offset(object, 0);

	if (!(floor_cell & 0x80))
	{
		object->attributes = (object->attributes & ~OBJECT_PRIORITY) | (floor_cell & 0x30);
		object->flags = OBJECT_SHOWN | OBJECT_HITTABLE;
	}
}

/* Sets the object's speed up to jump onto a floor the given level (in steps of 8 pixels) by how many
   steps it is above the one it is on (climb_speeds). */
void set_climb_speed(struct object *object, uint8_t target_level)
{
	uint8_t current_level = object->floor_z / 8;

	object->z_speed = climb_speeds[target_level - current_level] * 16;
}

/* Reads the floor map under the object (its cell, its floor's height, its priority) and, while it moves,
   where its speeds take it: on another floor or no floor there, checks the way ahead. */
void check_floor(struct object *object)
{
	object->blocked &= BLOCKED_BEFORE;
	if (object->z != object->floor_z)
	{
		object->blocked |= BLOCKED_IN_AIR;
		object->flags |= OBJECT_IN_AIR;
	}
	object->floor_cell = floor_at_offset(object, 0);
	game.floor_cell_here = object->floor_cell;
	object->floor_z = FLOOR_HEIGHT(object->floor_cell);
	game.floor_cell_probe = game.floor_cell_here & 0x30;
	object->attributes = (object->attributes & ~OBJECT_PRIORITY) | game.floor_cell_probe;
	if (object->x_speed == 0 && object->y_speed == 0)
	{
		game.floor_cell_ahead = object->next_floor_cell;
		check_floor_ahead(object);
		return;
	}
	object->next_floor_cell = floor_ahead(object);
	game.floor_cell_ahead = object->next_floor_cell;
	if (object->next_floor_cell != game.floor_cell_here)
	{
		check_floor_ahead(object);
		return;
	}
	object->blocked &= ~BLOCKED_BEFORE;
}

/* Notes the level of a step to its side, and tells which side it is on. */
static uint8_t floor_step_across(struct object *object)
{
	object->enemy.step_level = game.floor_cell_probe & 0xF;
	uint8_t blocked;
	if (object->x_speed >= 0)
		blocked = BLOCKED_BY_WALL | 3;
	else
		blocked = BLOCKED_BY_WALL | 2;
	return blocked;
}

/* Notes the level of a step in front of it or behind it, and tells which. */
static uint8_t floor_step_in_depth(struct object *object)
{
	object->enemy.step_level = game.floor_cell_probe & 0xF;
	uint8_t blocked;
	if (object->y_speed >= 0)
		blocked = BLOCKED_BY_WALL | 1;
	else
		blocked = BLOCKED_BY_WALL;
	return blocked;
}

/* Checks the floor where the object is going: before a step it notes the step's level and the way it met
   it (front, back, left, right) and stops, and notes whether its target is beyond it; before a gap or a
   wall it stops (sliding along one way first when it was already looking for a way round). */
void check_floor_ahead(struct object *object)
{
	uint8_t blocked;

	if (!(game.floor_cell_ahead & 0x80))
	{
		game.floor_cell_probe = floor_ahead_y(object);
		if (!((game.floor_cell_probe ^ game.floor_cell_here) & 0xF))
		{
			game.floor_cell_probe = floor_ahead_x(object);
			if ((game.floor_cell_probe ^ game.floor_cell_here) & 0xF)
				blocked = floor_step_across(object);
			else
			{
				if (!((game.floor_cell_ahead ^ game.floor_cell_here) & 0xF) || (object->x_speed == 0 && object->y_speed == 0))
					return;
				object->enemy.step_level = game.floor_cell_ahead & 0xF;
				if (object->y_speed >= 0)
					blocked = BLOCKED_BY_WALL | 1;
				else
					blocked = BLOCKED_BY_WALL;
			}
		}
		else
			blocked = floor_step_in_depth(object);
	}
	else
	{
		uint8_t floor_cell = object->blocked;

		if (!(floor_cell & 0x10))
		{
			object->blocked = floor_cell | BLOCKED_BY_WALL | BLOCKED_EVERYWHERE;
			object->x_speed = 0;
			object->y_speed = 0;
			return;
		}
		floor_cell = floor_ahead_x(object);
		game.floor_cell_probe = floor_cell;
		if (floor_cell & 0x80)
		{
			floor_cell = floor_ahead_y(object);
			game.floor_cell_probe = floor_cell;
			if (floor_cell & 0x80)
			{
				object->blocked = floor_cell | BLOCKED_BY_WALL | BLOCKED_EVERYWHERE;
				object->x_speed = 0;
				object->y_speed = 0;
				return;
			}
			object->x_speed = 0;
			game.floor_cell_ahead = floor_cell;
			if (!((floor_cell ^ game.floor_cell_here) & 0xF))
				return;
			blocked = floor_step_in_depth(object);
		}
		else
		{
			object->y_speed = 0;
			game.floor_cell_ahead = floor_cell;
			if (!((floor_cell ^ game.floor_cell_here) & 0xF))
				return;
			blocked = floor_step_across(object);
		}
	}
	blocked |= object->blocked;
	object->blocked = blocked;
	if (blocked & BLOCKED_IN_AIR)
	{
		object->blocked = blocked & ~BLOCKED_BEFORE;
		uint16_t height = object->z;
		if (height <= object->enemy.step_level * 8)
		{
			object->x_speed = 0;
			object->y_speed = 0;
		}
		return;
	}
	if (floor_of_target(object->target) != object->floor_z)
	{
		object->x_speed = 0;
		object->y_speed = 0;
		object->blocked |= BLOCKED_BY_FLOOR;
		return;
	}
	blocked = object->blocked;
	if (blocked & BLOCKED_BEFORE)
	{
		blocked |= BLOCKED_BY_FLOOR;
		object->blocked = blocked;
	}
	object->blocked = blocked | BLOCKED_BEFORE;
	object->x_speed = 0;
	object->y_speed = 0;
}

/* When the floor check stopped the enemy on the ground at a step it means to take (its target is on
   another floor, or it met the step twice): starts climbing it, up when the step is higher than its
   floor, hopping down otherwise, the way it met it. */
void enemy_start_climbing(struct object *object)
{
	if (!(object->blocked & BLOCKED_IN_AIR))
	{
		uint8_t blocked = object->blocked;

		if ((blocked & 0x80) && !(blocked & BLOCKED_EVERYWHERE) && (blocked & BLOCKED_BY_FLOOR))
		{
			if (object->enemy.step_level * 8 <= object->floor_z)
				object->blocked |= 4;
			object->action = object->blocked & ~(BLOCKED_BY_WALL | BLOCKED_IN_AIR | BLOCKED_BY_FLOOR | BLOCKED_BEFORE | BLOCKED_EVERYWHERE);
			object->action_step = 0;
			object->state = ENEMY_CLIMB;
		}
	}
}
