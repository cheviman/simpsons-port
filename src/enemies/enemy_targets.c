/**
 *    Name:        enemies/enemy_targets.c
 *    Description: the nearest player, the direction and distance to it, the attack ranges, the random number
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    01-01-2027
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (Konami, 1991), decompiled into C by tools/decompile.py with the names of
 *    symbols.txt.
 */
#include "game.h"

/* Makes the nearest player in play (by the x and the y distance added) the enemy's target; with no
   players, the last one found. */
struct object *enemy_target_nearest_player(struct object *object)
{
	if (game.stage_player_count == 0)
	{
		struct object *target = game.nearest_player_found;

		object->target = target;
		return target;
	}
	struct object *player = &game.objects[0];
	uint16_t nearest_player_distance = 0x7FFF;
	for (uint8_t slots_left = 4; slots_left != 0; slots_left--)
	{
		if (player->flags != OBJECT_FREE)
		{
			int16_t x_distance = object->x - player->x;

			if (x_distance < 0)
				x_distance = -x_distance;
			int16_t distance = object->y - player->y;
			if (distance < 0)
				distance = -distance;
			distance += x_distance;
			if (distance < nearest_player_distance)
			{
				nearest_player_distance = distance;
				game.nearest_player_found = player;
			}
		}
		player = player + 2;
	}
	struct object *target = game.nearest_player_found;
	object->target = target;
	return target;
}

/* A random number for the enemies' choices: the frame's random number added to the last one. */
uint8_t enemy_random(void)
{
	game.enemy_random_number += random_byte();
	return game.enemy_random_number;
}

/* Measures the enemy's distance to its target in x and in depth, the direction to it in eighths of a
   turn, and whether it stands close behind a target that faces away. */
void enemy_look_at_target(struct object *object, struct object *target)
{
	uint8_t target_left_bit = 0;

	object->target_direction = 0;
	int16_t dx = x_of_target(target) - object->x;
	if (dx >= 0)
		object->target_dx = dx;
	else
	{
		object->target_dx = -dx;
		object->target_direction = TURN / 4;
		target_left_bit = 0x40;
	}
	int16_t dy = y_of_target(target) - object->y;
	if (dy >= 0)
		object->target_dy = dy;
	else
	{
		object->target_dy = -dy;
		object->target_direction ^= 0xC0;
	}
	if (object->target_direction & 0x40)
	{
		if (object->target_dy <= object->target_dx)
			object->target_direction |= 0x20;
	}
	else if (object->target_dx < object->target_dy)
		object->target_direction |= 0x20;
	if (!((target_left_bit ^ (target != NULL ? target->attributes : 0)) & OBJECT_FACES_LEFT))
	{
		if (object->target_dy < 8)
		{
			if (object->target_dx < 64)
			{
				object->enemy.not_behind_target = 0;
				return;
			}
		}
	}
	object->enemy.not_behind_target = 0x80;
}

/* Gives the first of its behaviour's 4 attack ranges its target is in (within the range's depth and
   between its least and most x distance), or NULL. */
const struct attack_range *enemy_find_attack_range(struct object *object, const struct attack_range *range)
{
	if (object->target_dx >= 256)
		return NULL;
	if (object->target_dy >= 256)
		return NULL;
	uint8_t ranges_left = 4;
	for (;;)
	{
		if (range->most_dy < object->target_dy)
			return NULL;
		uint8_t x_distance = object->target_dx;
		if (x_distance < range->least_dx || range->most_dx < x_distance)
		{
			range++;
			ranges_left--;
			if (ranges_left != 0)
				continue;
			return NULL;
		}
		return range;
	}
}
