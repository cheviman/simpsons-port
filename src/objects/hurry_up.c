/**
 *    Name:        objects/hurry_up.c
 *    Description: the HURRY UP that comes for idle players
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    01-01-2027
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (Konami, 1991), decompiled into C by tools/decompile.py with the names of
 *    symbols.txt.
 */
#include "game.h"

/* Runs the HURRY UP: set up on its first frame, then by its step */
void hurry_up(struct object *object)
{
	if (object->flags == OBJECT_HIDDEN)
	{
		object->hurry_up.step = HURRY_UP_ENTER;
		object->hurry_up.time &= 0xFF;
		object->flags = OBJECT_SHOWN;
		object->kind = KIND_HURRY_UP;
		object->animation = ANIMATION_RESTART;
		object->x_speed = 0;
		object->y_speed = 0;
		object->z_speed = 0;
		object->box_width = game_rules.later_fixes ? 48 : 36;
		object->box_depth = game_rules.later_fixes ? 48 : 36;
		object->box_height = game_rules.later_fixes ? 48 : 36;
		object->box_dz = game_rules.later_fixes ? 48 : 36;
		object->hurry_up.time = 512;
		object->hurry_up.player = &game.objects[(random_byte() & 3) * 2];
		object->hurry_up.tries = 0;
		object->hurry_up.scroll_x = game.camera_x;
	}
	switch (object->hurry_up.step)
	{
	case HURRY_UP_ENTER:
	case HURRY_UP_ENTER_2:
	case HURRY_UP_ENTER_3:
		hurry_up_enter(object);
		return;
	case HURRY_UP_NEXT_PLAYER:
	case HURRY_UP_NEXT_PLAYER_2:
		hurry_up_next_player(object);
		return;
	case HURRY_UP_GO_TO_PLAYER:
		hurry_up_go_to_player(object);
		return;
	case HURRY_UP_HIT:
		hurry_up_hit(object);
		return;
	case HURRY_UP_VANISH:
		hurry_up_vanish(object);
		return;
	}
	unreachable();
}

/* Comes in with its sound, keeping pace with the camera */
void hurry_up_enter(struct object *object)
{
	object->x = 328;
	object->y = 128;
	object->z = 128;
	object->y_speed = -game.camera_y_speed;
	if (object->animation_flags == ANIMATION_MARK)
		queue_sound(SOUND_HURRY_UP);
	if (--object->hurry_up.time == 0)
	{
		object->hurry_up.step++;
		object->animation = (object->animation + 1) | ANIMATION_RESTART;
		object->hurry_up.time = 320;
	}
	hurry_up_check_scroll(object);
}

/* Picks the next player in use to go to; leaves once it has looked at four player places. */
void hurry_up_next_player(struct object *object)
{
	object->hurry_up.step = HURRY_UP_GO_TO_PLAYER;
	struct object *candidate = object->hurry_up.player;
	do
	{
		if (++object->hurry_up.tries == 5)
		{
			object->hurry_up.step = HURRY_UP_VANISH;
			object->kind = KIND_HIT_SPARKS;
			object->animation = ANIMATION_RESTART;
			return;
		}
		candidate = candidate + 2;
		if (candidate == &game.objects[8])
			candidate = &game.objects[0];
	} while (candidate->flags == OBJECT_FREE);
	object->hurry_up.player = candidate;
	object->hurry_up.time = 200;
	hurry_up_go_to_player(object);
}

/* Flies at its player, whose height counts as depth, and vanishes if the camera has moved. */
static void hurry_up_fly_to_player(struct object *object)
{
	struct object *target = object->hurry_up.player;

	set_speeds_from_direction(object, direction_to_beside(object, target, -10), WALK_HALF_PIXELS(8));
	target->y = target->y - target->z + 128;
	target->animation_flags = ANIMATION_DRAW_NOW;
	hurry_up_check_scroll(object);
}

/* Flies to its player and hits it on reaching it */
void hurry_up_go_to_player(struct object *object)
{
	struct object *target = object->hurry_up.player;

	if (target->flags == OBJECT_FREE || --object->hurry_up.time == 0)
	{
		hurry_up_after_hit(object);
		return;
	}
	target->y = target->y + target->z - 128;
	int16_t right_edge = object->x + 24;
	int16_t left_edge = right_edge - 48;
	int16_t target_x = target->x;
	if (right_edge <= target_x || target_x <= left_edge)
	{
		hurry_up_fly_to_player(object);
		return;
	}
	int16_t far_edge = object->y + 16;
	int16_t near_edge = far_edge - 32;
	if (far_edge <= target->y || target->y <= near_edge)
	{
		hurry_up_fly_to_player(object);
		return;
	}
	object->x_speed = 0;
	object->y_speed = 0;
	target->y = target->y - target->z + 128;
	object->animation = ANIMATION_RESTART | 4;
	object->x_speed = 0;
	object->y_speed = 0;
	object->z_speed = 0;
	object->flags = OBJECT_SHOWN | OBJECT_HITTABLE;
	target = object->hurry_up.player;
	object->hurry_up.player_y = object->y;
	object->y = object->hurry_up.player_y - target->z + 128;
	object->hurry_up.player_height = object->z;
	object->z = object->hurry_up.player_height + target->z - 128;
	object->damage = 20;
	object->attack = HIT_KNOCK_AWAY;
	object->hurry_up.step++;
}

/* Waits for its hit's animation to end */
void hurry_up_hit(struct object *object)
{
	if (object->animation_flags & ANIMATION_ENDED)
		hurry_up_after_hit(object);
}

/* After its hit, goes back to its place and on to the next player */
void hurry_up_after_hit(struct object *object)
{
	object->flags = OBJECT_SHOWN;
	object->hurry_up.step = HURRY_UP_NEXT_PLAYER_2;
	object->z = 0;
	object->damage = 0;
	object->attack = HIT_NONE;
	object->y = object->hurry_up.player_y;
	object->z = object->hurry_up.player_height;
	object->animation_flags = ANIMATION_DRAW_NOW;
}

/* Vanishes in a puff when the camera moves on */
void hurry_up_check_scroll(struct object *object)
{
	uint16_t scroll_x = game.camera_x;

	if (scroll_x == object->hurry_up.scroll_x && !(game_rules.later_fixes && game.enemies_entered != 0))
	{
		object->hurry_up.scroll_x = scroll_x;
		return;
	}
	object->hurry_up.step = HURRY_UP_VANISH;
	object->kind = KIND_HIT_SPARKS;
	object->animation = ANIMATION_RESTART;
}

/* Gone at its puff's end, letting the timer start again */
void hurry_up_vanish(struct object *object)
{
	if (object->animation_flags & ANIMATION_ENDED)
	{
		object->flags = OBJECT_FREE;
		game.hurry_up_out = false;
	}
	object->x_speed = game.camera_x_speed;
	object->y_speed = -game.camera_y_speed;
}

/* Unused: does nothing. */
void unused_hurry_up_no_op(void)
{
}
