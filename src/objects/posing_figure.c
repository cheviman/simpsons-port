/**
 *    Name:        objects/posing_figure.c
 *    Description: the posing figure and the unused Homer object
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    01-01-2027
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (Konami, 1991), decompiled into C by tools/decompile.py with the names of
 *    symbols.txt.
 */
#include "game.h"

/* Unused: runs an object with Homer's sprites that holds the player who hits it; nothing puts one in. */
void unused_homer_object_update(struct object *object, uint8_t state)
{
	switch (state)
	{
	case UNUSED_HOMER_OBJECT_START:
		unused_homer_object_start(object);
		break;
	case UNUSED_HOMER_OBJECT_WAIT_NEAR:
		unused_homer_object_wait_near(object);
		break;
	case UNUSED_HOMER_OBJECT_WAIT_HIT:
		unused_homer_object_wait_hit(object);
		break;
	case UNUSED_HOMER_OBJECT_RELEASE:
		unused_homer_object_release(object);
		break;
	case UNUSED_HOMER_OBJECT_REST:
		unused_homer_object_rest(object);
		break;
	case UNUSED_HOMER_OBJECT_HOLD:
		unused_homer_object_hold(object);
		break;
	case OBJECT_BEATEN:
		unused_homer_object_idle();
		break;
	case OBJECT_HURT:
		unused_homer_object_let_go(object);
		break;
	}
	object_take_flinching_hit(object);
	remove_off_screen(object, false);
}

/* Runs a figure of stage 1 that strikes a pose picked at random. */
void random_pose_figure_update(struct object *object, uint8_t state)
{
	switch (state)
	{
	case RANDOM_POSE_FIGURE_START:
		random_pose_figure_start(object);
		break;
	case RANDOM_POSE_FIGURE_POSE:
		random_pose_figure_pose(object);
		break;
	}
	remove_off_screen(object, false);
}

/* Sets a figure up by its spawn's state: its kind, attributes and four poses. */
void random_pose_figure_start(struct object *object)
{
	start_object_from_setup(object, random_pose_figure_setup);
	object->flags = OBJECT_SHOWN;
	const struct random_pose_figure *random_pose_figure = &random_pose_figures[object->parameter];
	object->kind = random_pose_figure->kind;
	object->attributes = random_pose_figure->attributes;
	object->random_pose_figure.poses = random_pose_figure->poses;
	object->timer = 1;
	object->state++;
	random_pose_figure_pose(object);
}

/* Strikes one of its four poses at random. */
void random_pose_figure_pose(struct object *object)
{
	if (--object->timer == 0)
	{
		object->animation = object->random_pose_figure.poses[(random_byte() + object->x) & 3] | ANIMATION_RESTART;
	}
}

/* Unused: lets go and stays. */
void unused_homer_object_let_go(struct object *object)
{
	object->animation = ANIMATION_RESTART | 1;
	object->state = OBJECT_BEATEN;
	unused_homer_object_idle();
}

/* Unused: does nothing. */
void unused_homer_object_idle(void)
{
}

/* Unused: sets up the object with Homer's sprites. */
void unused_homer_object_start(struct object *object)
{
	start_object_from_setup(object, unused_homer_object_setup);
	object->timer = 1;
	object->state++;
}

/* Unused: waits until the nearest player is close, then gets ready. */
void unused_homer_object_wait_near(struct object *object)
{
	if (--object->timer == 0)
	{
		object->timer = 16;
		enemy_target_nearest_player(object);
	}
	enemy_look_at_target(object, object->target);
	uint16_t target_distance = object->target_dy + object->target_dx;
	if (target_distance < 64)
	{
		object->flags = OBJECT_SHOWN | OBJECT_HITTABLE;
		object->animation = ANIMATION_RESTART | 47;
		object->state++;
	}
}

/* Unused: when a player hits it, holds that player. */
void unused_homer_object_wait_hit(struct object *object)
{
	if (!(object->flags & OBJECT_WAS_HIT))
	{
		if (object->animation_flags & ANIMATION_ENDED)
		{
			object->animation = ANIMATION_RESTART | 47;
			object->state++;
		}
		return;
	}
	struct object *hitter = object->hit_by;
	if (object_number(hitter) >= 14)
	{
		if (object->animation_flags & ANIMATION_ENDED)
		{
			object->animation = ANIMATION_RESTART | 47;
			object->state++;
		}
		return;
	}
	object->target = hitter;
	object->animation = ANIMATION_RESTART | 56;
	hitter->player.state_timer = 16;
	hitter->player.hold_presses = 6;
	object->state = UNUSED_HOMER_OBJECT_HOLD;
}

/* Unused: holds the player until it breaks free or is beaten. */
void unused_homer_object_hold(struct object *object)
{
	struct object *held = object->target;

	if (held->vitality == 0 || held->player.hold_presses == 0)
	{
		object->animation = ANIMATION_RESTART | 47;
		object->state = UNUSED_HOMER_OBJECT_RELEASE;
	}
}

/* Unused: when its animation ends, stands for 64 frames. */
void unused_homer_object_release(struct object *object)
{
	if (object->animation_flags & ANIMATION_ENDED)
	{
		object->animation = ANIMATION_RESTART;
		object->timer = 64;
		object->state++;
	}
}

/* Unused: after its rest, waits for a player again. */
void unused_homer_object_rest(struct object *object)
{
	if (--object->timer == 0)
		object->state = UNUSED_HOMER_OBJECT_WAIT_NEAR;
}
