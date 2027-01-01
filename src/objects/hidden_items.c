/**
 *    Name:        objects/hidden_items.c
 *    Description: what the stages' scenery hides: items, droppers, and the food and items they let out
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    01-01-2027
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (Konami, 1991), decompiled into C by tools/decompile.py with the names of
 *    symbols.txt.
 */
#include "game.h"

/* Runs the objects that only game_rules.hidden_items puts in the stages, by their type. */
void run_hidden_object(struct object *object, uint8_t type, bool on_screen)
{
	switch (type)
	{
	case OBJECT_TYPE_SCENERY_DROPPER:
		scenery_dropper_update(object);
		break;
	case OBJECT_TYPE_POPPED_FOOD:
		popped_food_update(object);
		break;
	case OBJECT_TYPE_FOOD_ROCK:
		food_rock_update(object);
		break;
	case OBJECT_TYPE_RELEASED_ITEM:
		released_item_update(object);
		break;
	case OBJECT_TYPE_HIDDEN_ITEM:
		hidden_item_update(object);
		break;
	case OBJECT_TYPE_BOMB:
		bomb_update(object, on_screen);
		break;
	case OBJECT_TYPE_STAGE_8_BOSS_FOOD:
		stage_8_boss_food_update(object);
		break;
	}
}

/* Runs an item that something hit let out: it hops up, falls, and where it lands turns into what its record says: a food, a
   weapon, an obstacle, a bomb. */
void released_item_update(struct object *object)
{
	switch (object->state)
	{
	case 0:
		released_item_start(object);
		return;
	case 1:
		released_item_land(object);
		return;
	}
}

/* Sets the item up from its record and sends it up. The one thrown in from the side has no floor but the lowest. */
void released_item_start(struct object *object)
{
	const struct released_item_record *record = &released_item_records[object->parameter];

	start_object_from_setup(object, scenery_item_object_setup);
	object->flags = OBJECT_SHOWN | OBJECT_IN_AIR;
	object->kind = record->kind;
	object->animation = record->animation;
	object->released_item.landed_type = record->landed_type;
	object->attributes = (object->attributes & OBJECT_PRIORITY) | record->attributes;
	object->z_speed = PIXELS(6);
	if (object->parameter != RELEASED_ITEM_FROM_SIDE)
		object->floor_z = FLOOR_HEIGHT(floor_at_offset(object, 0));
	else
	{
		object->floor_z = 0;
		object->attributes = OBJECT_PRIORITY_1;
		object->x_speed = PIXELS(4);
	}
	object->parameter = released_item_pickup_parameters[object->parameter];
	object->state++;
}

/* Falls and, where it lands, turns into an object of the type its record gave, from that one's start. */
void released_item_land(struct object *object)
{
	if (!apply_gravity(object))
		return;
	object->x_speed = 0;
	queue_sound(SOUND_THUD);
	object->type = object->released_item.landed_type;
	object->state = 0;
	object->action = 0;
	object->action_step = 0;
}

/* Runs a place of the scenery that is not seen and that, hit by a player, lets out the item its number says. */
void hidden_item_update(struct object *object)
{
	switch (object->state)
	{
	case 0:
		hidden_item_start(object);
		break;
	case OBJECT_BEATEN:
	case OBJECT_HURT:
		if (object->action_step == 0)
			hidden_item_release(object);
		else if (object->animation_flags & ANIMATION_ENDED)
			object->flags = OBJECT_FREE;
		break;
	}
	object_take_flinching_hit(object);
	remove_off_screen(object, false);
}

/* Sets the hidden item up, out of sight; number 0 is seen, and hit it shows sparks of another kind. */
void hidden_item_start(struct object *object)
{
	start_object_from_setup(object, scenery_item_object_setup);
	object->attributes = OBJECT_PRIORITY_1;
	object->hidden_item.out_of_sight = hidden_item_uses_sparks[object->parameter];
	if (object->hidden_item.out_of_sight)
		object->flags = OBJECT_HITTABLE;
	object->state++;
}

/* Hit: it shows sparks and lets its item out with a sound. */
void hidden_item_release(struct object *object)
{
	object->flags = OBJECT_SHOWN;
	object->kind = object->hidden_item.out_of_sight ? KIND_HIT_SPARKS : KIND_CHANNEL_6_SCENERY;
	object->animation = object->hidden_item.out_of_sight ? ANIMATION_RESTART : ANIMATION_RESTART | 24;
	queue_sound(SOUND_DROP);
	struct object *item = spawn_child_object(object, hidden_item_released_child);
	if (item != NULL)
		item->parameter = object->parameter;
	object->action_step++;
}

/* Runs a place of the scenery that is not seen and that, hit by a player, drops two foods, high or low, or an obstacle. */
void scenery_dropper_update(struct object *object)
{
	switch (object->state)
	{
	case 0:
		start_object_from_setup(object, scenery_item_object_setup);
		object->flags = OBJECT_HITTABLE;
		object->attributes = OBJECT_PRIORITY_1;
		object->state++;
		break;
	case OBJECT_BEATEN:
	case OBJECT_HURT:
		scenery_dropper_hit(object);
		break;
	}
	object_take_flinching_hit(object);
	remove_off_screen(object, false);
}

/* Hit: it puts in what its parameter says and is gone. */
void scenery_dropper_hit(struct object *object)
{
	switch (object->parameter)
	{
	case 0:
		spawn_child_object(object, &scenery_dropper_popped_foods[0]);
		spawn_child_object(object, &scenery_dropper_popped_foods[1]);
		break;
	case 1:
		spawn_child_object(object, &scenery_dropper_popped_foods[2]);
		spawn_child_object(object, &scenery_dropper_popped_foods[3]);
		break;
	case 2:
		spawn_child_object(object, scenery_dropper_released_obstacle);
		break;
	default:
		return;
	}
	queue_sound(SOUND_DROP);
	object->flags = OBJECT_FREE;
}

/* Runs a food that a dropper let out: it appears in the air, waits to be hit, then falls and lies to be eaten. */
void popped_food_update(struct object *object)
{
	switch (object->state)
	{
	case 0:
		start_object_from_setup(object, popped_food_object_setup);
		object->flags = OBJECT_SHOWN;
		object->attributes = OBJECT_PRIORITY_1;
		object->state++;
		break;
	case 1:
		popped_food_appear(object);
		break;
	case OBJECT_BEATEN:
	case OBJECT_HURT:
		if (object->action_step == 0)
		{
			queue_sound(SOUND_DROP);
			object->action_step++;
		}
		else
			released_item_land(object);
		break;
	}
	object_take_flinching_hit(object);
	remove_off_screen(object, false);
}

/* Once what it appears with has ended, it is a food that can be hit. */
void popped_food_appear(struct object *object)
{
	if (!(object->animation_flags & ANIMATION_ENDED))
		return;
	object->flags = OBJECT_SHOWN | OBJECT_HITTABLE;
	object->kind = KIND_FOOD;
	object->animation = popped_food_animations[object->parameter];
	object->parameter = object->animation & ~ANIMATION_RESTART;
	object->released_item.landed_type = OBJECT_TYPE_FOOD;
	object->floor_z = FLOOR_HEIGHT(floor_at_offset(object, 0));
	object->state++;
}
