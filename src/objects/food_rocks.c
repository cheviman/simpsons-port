/**
 *    Name:        objects/food_rocks.c
 *    Description: a rock that raises the floor under it and, thrown, lets a food out
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    01-01-2027
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (Konami, 1991), decompiled into C by tools/decompile.py with the names of
 *    symbols.txt.
 */
#include "game.h"

/* Runs the rock. */
void food_rock_update(struct object *object)
{
	switch (object->state)
	{
	case FOOD_ROCK_START:
		food_rock_start(object);
		break;
	case FOOD_ROCK_CARRIED:
		food_rock_carried(object);
		break;
	case FOOD_ROCK_PICK_UP:
		food_rock_pick_up(object);
		break;
	case FOOD_ROCK_THROWN:
		food_rock_thrown(object);
		break;
	case FOOD_ROCK_FLY:
		food_rock_fly(object);
		break;
	case FOOD_ROCK_BREAK:
		if (object->animation_flags & ANIMATION_ENDED)
			object->flags = OBJECT_FREE;
		break;
	case OBJECT_BEATEN:
	case OBJECT_HURT:
		object->flags = OBJECT_FREE;
		break;
	}
	remove_off_screen(object, false);
}

/* Sets the rock up and, once on the screen, raises the floor under it by 4 steps. */
void food_rock_start(struct object *object)
{
	if (object->action == 0)
	{
		start_object_from_setup(object, food_rock_object_setup);
		object->shadow_player = OF_NO_PLAYER;
		object->action = 64;
		object->carried = 64;
		object->y -= 2;
	}
	if (object->x >= PAST_RIGHT(-32))
		return;
	if (!food_rock_raise_floor(object, 4))
		object->state++;
}

/* Raises the 5 floor cells under the rock, in two rows that have to be all alike; else the rock goes. */
bool food_rock_raise_floor(struct object *object, uint8_t raise_steps)
{
	game.floor_raise_height = raise_steps;
	uint8_t row = floor_cell_under(object);
	uint8_t cell = FLOOR_CELL_AT(game.floor_cell_column, row);
	object->obstacle.floor_cell = cell;
	object->obstacle.floor_column = game.floor_cell_column;
	object->obstacle.floor_row = row;
	object->obstacle.floor_taken = true;
	uint8_t first = object->obstacle.floor_column - 2;
	for (uint8_t column = 0; column < 5; column++)
		if (FLOOR_CELL_AT(first + column, row) != cell || FLOOR_CELL_AT(first + column, row + 1) != cell)
		{
			object->state = OBJECT_BEATEN;
			return true;
		}
	uint8_t raised_cell = (cell & 0xF) + game.floor_raise_height;
	if (raised_cell >= 0x10)
	{
		object->state = OBJECT_BEATEN;
		return true;
	}
	for (uint8_t column = 0; column < 5; column++)
		FLOOR_CELL_AT(first + column, row) = raised_cell;
	object->obstacle.floor_raised++;
	return false;
}

/* Gives the 5 floor cells under the rock their old value back. */
void food_rock_restore_floor(struct object *object)
{
	uint8_t first = object->obstacle.floor_column - 2;

	for (uint8_t column = 0; column < 5; column++)
		FLOOR_CELL_AT(first + column, object->obstacle.floor_row) = object->obstacle.floor_cell;
	object->obstacle.floor_raised = 0;
}

/* Carried: it is put at the floor's height, then 2 higher as it is lifted. */
void food_rock_carried(struct object *object)
{
	switch (object->action)
	{
	case 1:
		object->z = object->floor_z;
		break;
	case 2:
		object->z += 2;
		break;
	default:
		return;
	}
	object->animation_flags = ANIMATION_DRAW_NOW;
	object->action--;
}

/* Picked up: it gives the floor back and goes with who carries it; if it was let go at once, it falls. */
void food_rock_pick_up(struct object *object)
{
	if (!object->carried)
	{
		object->animation = ANIMATION_RESTART | 55;
		object->state = FOOD_ROCK_FLY;
		food_rock_fly(object);
		return;
	}
	object->state--;
	object->action = 0;
	object->attack = HIT_NONE;
	food_rock_restore_floor(object);
}

/* Thrown: it hops up and ahead, and lets its food out. */
void food_rock_thrown(struct object *object)
{
	object->carried = false;
	object->y_speed = -PIXELS(1);
	object->z_speed = PIXELS(6);
	object->flags = OBJECT_SHOWN;
	take_hit_box(object, food_rock_thrown_box);
	spawn_child_object(object, food_rock_released_food);
	object->state++;
}

/* Flies, a blow to the enemies it touches, and breaks where it lands. */
void food_rock_fly(struct object *object)
{
	if (apply_gravity(object))
	{
		object->y_speed = 0;
		queue_sound(SOUND_BURST);
		object->animation = ANIMATION_RESTART;
		object->state++;
	}
	check_hits_with_enemies(object);
}
