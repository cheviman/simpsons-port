/**
 *    Name:        objects/shaking_scenery.c
 *    Description: the scenery that shakes when hit, and what falls off it
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    01-01-2027
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (Konami, 1991), decompiled into C by tools/decompile.py with the names of
 *    symbols.txt.
 */
#include "game.h"

/* Runs a small piece that falls off the shaking scenery when it is hit from above. */
void shaken_bit_update(struct object *object, uint8_t state)
{
	switch (state)
	{
	case SHAKEN_BIT_START:
		shaken_bit_start(object);
		return;
	case SHAKEN_BIT_FALL:
		shaken_bit_fall(object);
		return;
	}
	unreachable();
}

/* Runs the scenery that shakes when a player hits it, dropping food five times. */
void shaking_scenery_update(struct object *object, uint8_t state)
{
	switch (state)
	{
	case SHAKING_SCENERY_START:
		shaking_scenery_start(object);
		break;
	case SHAKING_SCENERY_IDLE:
		shaking_scenery_idle();
		break;
	case SHAKING_SCENERY_HIT_FROM_ABOVE_STEPS:
		shaking_scenery_hit_from_above_steps(object);
		break;
	case OBJECT_BEATEN:
		shaking_scenery_shake_steps(object);
		break;
	case OBJECT_HURT:
		shaking_scenery_hit_steps(object);
		break;
	}
	object_take_flinching_hit(object);
	shaking_scenery_check_hit_from_above(object);
	remove_off_screen(object, false);
}

/* Runs the object on the shaking scenery that falls off it when shaken and lets out a chaser. */
void shaken_object_update(struct object *object, uint8_t state)
{
	switch (state)
	{
	case SHAKEN_OBJECT_START:
		shaken_object_start(object);
		break;
	case SHAKEN_OBJECT_WAIT:
		shaken_object_wait(object);
		break;
	case SHAKEN_OBJECT_FALL:
		shaken_object_fall(object);
		break;
	case SHAKEN_OBJECT_LAND:
		shaken_object_land(object);
		break;
	}
	remove_off_screen(object, false);
}

/* Sets up a small piece falling off the shaking scenery. */
void shaken_bit_start(struct object *object)
{
	start_object_from_setup(object, shaken_bit_setup);
	object->attributes = (object->attributes & ~OBJECT_PRIORITY) | OBJECT_PRIORITY_1;
	object->flags = OBJECT_SHOWN;
	object->timer = 32;
	object->x_speed = PIXELS(1) / 8;
	object->z_speed = -PIXELS(1);
	if (object->parameter != 0)
		object->animation = ANIMATION_RESTART | 16;
	object->state++;
}

/* Falls for 32 frames or until near the floor, then goes away. */
void shaken_bit_fall(struct object *object)
{
	if (--object->timer == 0 || (object->z >= 0 && object->z < 16))
		object->flags = OBJECT_FREE;
}

/* Sets up the object sitting on the shaking scenery. */
void shaken_object_start(struct object *object)
{
	start_object_from_setup(object, shaken_object_setup);
	object->flags = OBJECT_SHOWN;
	object->attributes = (object->attributes & ~OBJECT_PRIORITY) | OBJECT_PRIORITY_1;
	object->parameter = 28;
	object->state++;
}

/* Waits until the scenery under it shakes, then starts falling. */
void shaken_object_wait(struct object *object)
{
	if (!(object->parent->flags & OBJECT_HITTABLE))
	{
		object->flags = OBJECT_SHOWN | OBJECT_IN_AIR;
		object->state++;
	}
}

/* Falls and bounces off the floor. */
void shaken_object_fall(struct object *object)
{
	if (apply_gravity(object))
	{
		object->flags = OBJECT_SHOWN | OBJECT_IN_AIR;
		object->x_speed = PIXELS(2);
		object->z_speed = PIXELS(2);
		object->state++;
	}
}

/* Lands for good: becomes a throwable and lets out a buzzing chaser, or simply disappears if the floor
   under it does not allow it. */
void shaken_object_land(struct object *object)
{
	if (!apply_gravity(object))
		return;
	object->x_speed = 0;
	if (!(floor_at_offset(object, 0) & 0x80))
	{
		object->type = OBJECT_TYPE_THROWABLE;
		object->state = 0;
		spawn_list_2_child(object, shaken_object_land_child);
		return;
	}
	object->flags = OBJECT_FREE;
}

/* When hit by something 80 pixels or more over its floor, starts the reaction to a hit from above;
   otherwise stays idle. */
void shaking_scenery_check_hit_from_above(struct object *object)
{
	if (!(object->state & 0x80) && (object->flags & OBJECT_WAS_HIT))
	{
		uint16_t height_above_floor = object->hit_by->z - object->floor_z;

		if (height_above_floor >= 80)
		{
			object->flags = OBJECT_SHOWN;
			object->state = SHAKING_SCENERY_HIT_FROM_ABOVE_STEPS;
			object->action = 0;
		}
	}
	shaking_scenery_idle();
}

/* Does nothing between hits. */
void shaking_scenery_idle(void)
{
}

/* Sets the scenery up by its spawn's state: its kind, food pattern and shake animations, and what sits
   in it. */
void shaking_scenery_start(struct object *object)
{
	start_object_from_setup(object, shaking_scenery_setup);
	uint8_t variant = object->parameter;
	if (variant & 0x80)
	{
		uint8_t masked_parameter = variant & 0x7F;

		if (masked_parameter == 0)
		{
			object->attributes = (object->attributes & ~OBJECT_PRIORITY) | OBJECT_PRIORITY_2;
			object->flags = OBJECT_SHOWN;
			return;
		}
		object->parameter = masked_parameter;
		if (masked_parameter != 1)
		{
			spawn_child_object(object, shaking_scenery_child_4);
			variant = 2;
		}
		else
		{
			spawn_child_object(object, shaking_scenery_child_1);
			spawn_child_object(object, shaking_scenery_child_2);
			spawn_child_object(object, shaking_scenery_child_3);
			variant = 0;
		}
	}
	object->shaking_scenery.food_flags = shaking_scenery_flags[variant];
	const struct pattern_start *pattern_start = &shaking_scenery_kinds[variant];
	object->shaking_scenery.pattern = pattern_start->pattern;
	object->shaking_scenery.kept_animation = pattern_start->animation;
	object->kind = pattern_start->kind;
	object->animation = object->shaking_scenery.kept_animation;
	object->shaking_scenery.standing_animation = object->shaking_scenery.kept_animation;
	const struct shaking_scenery_animation_run *shaking_scenery_animation_run = &shaking_scenery_animation_runs[object->parameter & 0x7F];
	object->shaking_scenery.shake_animation_1 = shaking_scenery_animation_run->first;
	object->shaking_scenery.shake_animation_2 = shaking_scenery_animation_run->second;
	object->shaking_scenery.shake_animation_3 = shaking_scenery_animation_run->third;
	object->shaking_scenery.shake_animation_4 = shaking_scenery_animation_run->fourth;
	object->shaking_scenery.food_left = 5;
	object->state++;
	object->y -= 2;
	scenery_block_floor(object);
}

/* Marks the 3 floor cells under the object as no floor, keeping their place. */
void scenery_block_floor(struct object *object)
{
	object->blocked++;
	uint8_t row = floor_cell_under(object);
	object->scenery.floor_start = game.floor_cell_column;
	uint8_t column = object->scenery.floor_start - 2;
	for (uint8_t floor_columns_left = 3; floor_columns_left != 0; floor_columns_left--)
	{
		FLOOR_CELL_AT(column, row) = 0xFF;
		column++;
	}
}

/* Runs the scenery's shake by its substep. */
void shaking_scenery_shake_steps(struct object *object)
{
	switch (object->action_step)
	{
	case SHAKING_SCENERY_SHAKE:
		shaking_scenery_shake(object);
		return;
	case SHAKING_SCENERY_SHAKE_SECOND:
		shaking_scenery_shake_second(object);
		return;
	case SHAKING_SCENERY_SHAKE_THIRD:
		shaking_scenery_shake_third(object);
		return;
	case SHAKING_SCENERY_SHAKE_FOURTH:
		shaking_scenery_shake_fourth(object);
		return;
	case SHAKING_SCENERY_SHAKE_END:
		shaking_scenery_shake_end(object);
		return;
	}
	unreachable();
}

/* Plays its shaking sound and the shake's first animation. */
void shaking_scenery_shake(struct object *object)
{
	queue_sound(SOUND_SHAKE);
	object->animation = object->shaking_scenery.shake_animation_1;
	object->action_step++;
}

/* Plays a sound at the first animation's mark; when that animation ends, plays the second. */
void shaking_scenery_shake_second(struct object *object)
{
	if (object->animation_flags & ANIMATION_ENDED)
	{
		object->animation = object->shaking_scenery.shake_animation_2;
		object->action_step++;
		return;
	}
	if (!(object->animation_flags & ANIMATION_MARK))
		return;
	queue_sound(SOUND_SCENERY_SHAKES);
}

/* After the second animation, the third. */
void shaking_scenery_shake_third(struct object *object)
{
	if (object->animation_flags & ANIMATION_ENDED)
	{
		object->animation = object->shaking_scenery.shake_animation_3;
		object->action_step++;
	}
}

/* After the third animation, the fourth. */
void shaking_scenery_shake_fourth(struct object *object)
{
	if (object->animation_flags & ANIMATION_ENDED)
	{
		object->animation = object->shaking_scenery.shake_animation_4;
		object->action_step++;
	}
}

/* After the fourth animation, goes back to standing. */
void shaking_scenery_shake_end(struct object *object)
{
	if (object->animation_flags & ANIMATION_ENDED)
	{
		object->flags = OBJECT_SHOWN | OBJECT_HITTABLE;
		object->animation = object->shaking_scenery.kept_animation;
		object->state = SHAKING_SCENERY_IDLE;
	}
}

/* Runs the step of the reaction to a hit from above: the drop, then the recovery. */
void shaking_scenery_hit_from_above_steps(struct object *object)
{
	switch (object->action)
	{
	case SHAKING_SCENERY_DROP_BIT:
		shaking_scenery_drop_bit(object);
		return;
	case SHAKING_SCENERY_RECOVER:
		shaking_scenery_recover(object);
		return;
	}
	unreachable();
}

/* Shows its hit animation and drops a small piece. */
void shaking_scenery_drop_bit(struct object *object)
{
	object->animation = object->shaking_scenery.standing_animation + 1;
	object->timer = 32;
	object->action++;
	if (object->kind != KIND_STAGE_SCENERY)
	{
		spawn_child_object(object, shaking_scenery_bit_2);
		return;
	}
	spawn_child_object(object, shaking_scenery_bit_1);
}

/* Runs the step of the reaction to a hit: the drop of food, then the recovery. */
void shaking_scenery_hit_steps(struct object *object)
{
	switch (object->action)
	{
	case SHAKING_SCENERY_DROP_FOOD:
		shaking_scenery_drop_food(object);
		return;
	case SHAKING_SCENERY_RECOVER:
		shaking_scenery_recover(object);
		return;
	}
	unreachable();
}

/* Lets out the next food of its pattern with a sound, the food chosen by how many are playing; after the
   fifth it can take no more. */
void shaking_scenery_drop_food(struct object *object)
{
	struct object *food = spawn_child_object(object, shaking_scenery_drop_food_child);

	if (food != NULL)
	{
		const uint8_t *food_data = object->shaking_scenery.pattern;

		if (--object->shaking_scenery.food_left == 0)
			object->vitality = 0;
		uint8_t food_state = food_data[object->shaking_scenery.food_left & 0xF];
		if (game.player_count <= food_state / 4)
			food->parameter = object->shaking_scenery.food_flags;
		else
			food->parameter = food_state;
		food->food_jump_out.source = object->hit_by;
	}
	queue_sound(SOUND_DROP);
	object->animation = object->shaking_scenery.standing_animation + 1;
	object->timer = 32;
	object->action++;
}

/* After 32 frames, goes back to standing. */
void shaking_scenery_recover(struct object *object)
{
	if (--object->timer == 0)
	{
		object->animation = object->shaking_scenery.standing_animation;
		object->state = SHAKING_SCENERY_IDLE;
		object->flags = OBJECT_SHOWN | OBJECT_HITTABLE;
		object->action = 0;
	}
}
