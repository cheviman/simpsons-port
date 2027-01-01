/**
 *    Name:        objects/items.c
 *    Description: the items and the food lying in the stages, and who brings them
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    01-01-2027
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (Konami, 1991), decompiled into C by tools/decompile.py with the names of
 *    symbols.txt.
 */
#include "game.h"

/* Runs a piece of food lying in the stage until a player eats it. */
void food_update(struct object *object, uint8_t state)
{
	switch (state)
	{
	case FOOD_START:
		food_start(object);
		break;
	case FOOD_LIE:
		food_lie();
		break;
	case FOOD_EATEN:
		food_eaten(object);
		break;
	case FOOD_EATEN_GROW:
		food_eaten_grow(object);
		break;
	case FOOD_EATEN_VANISH:
		food_eaten_vanish(object);
		break;
	}
	remove_off_screen(object, false);
}

/* Runs food jumping out of the shaking scenery, then lying until eaten or gone. */
void food_jump_out_update(struct object *object, uint8_t state)
{
	switch (state)
	{
	case FOOD_JUMP_OUT_START:
		food_jump_out_start(object);
		break;
	case FOOD_JUMP_OUT_BOUNCE:
		food_jump_out_bounce(object);
		break;
	case FOOD_EATEN:
		food_eaten(object);
		break;
	case FOOD_JUMP_OUT_EATEN_GROW:
		food_eaten_grow(object);
		break;
	case FOOD_JUMP_OUT_EATEN_VANISH:
		food_eaten_vanish(object);
		break;
	case FOOD_JUMP_OUT_EXPIRE:
		food_jump_out_expire(object);
		break;
	case FOOD_JUMP_OUT_VANISH:
		if (game_rules.later_fixes)
		{
			object->kind = KIND_HIT_SPARKS;
			if (game_rules.object_details)
				object->animation = ANIMATION_RESTART;
			object->state++;
		}
		food_jump_out_vanish(object);
		break;
	case FOOD_JUMP_OUT_VANISHING:
		food_jump_out_vanish(object);
		break;
	}
	remove_off_screen(object, false);
}

/* Runs food dropped by a character, lying until eaten. */
void dropped_food_update(struct object *object, uint8_t state)
{
	switch (state)
	{
	case DROPPED_FOOD_START:
		dropped_food_start(object);
		return;
	case DROPPED_FOOD_EATEN:
		food_eaten(object);
		return;
	case DROPPED_FOOD_EATEN_GROW:
		food_eaten_grow(object);
		return;
	case DROPPED_FOOD_EATEN_VANISH:
		food_eaten_vanish(object);
		return;
	}
	unreachable();
}

/* Runs the girl who walks in, maybe with a partner, and drops food. */
void girl_with_food_update(struct object *object, uint8_t state)
{
	switch (state)
	{
	case GIRL_WITH_FOOD_START:
		girl_with_food_start(object);
		break;
	case GIRL_WITH_FOOD_WALK_IN:
		girl_with_food_walk_in(object);
		break;
	case GIRL_WITH_FOOD_DROP_FOOD:
		girl_with_food_drop_food(object);
		break;
	case GIRL_WITH_FOOD_AFTER_DROP:
		girl_with_food_after_drop(object);
		break;
	case GIRL_WITH_FOOD_WALKING:
		girl_with_food_walking();
		break;
	case GIRL_WITH_FOOD_TURN:
		girl_with_food_turn(object);
		break;
	case GIRL_WITH_FOOD_WAIT:
		girl_with_food_wait(object);
		break;
	}
	if (!X_BETWEEN(object->x, PAST_LEFT(0), PAST_RIGHT(80)))
		object->flags = OBJECT_FREE;
}

/* Runs an item lying in the stage until a player takes it. */
void item_update(struct object *object, uint8_t state)
{
	switch (state)
	{
	case ITEM_START:
		item_start(object);
		break;
	case ITEM_LIE:
	case ITEM_LIE_2:
		item_lie();
		break;
	case ITEM_TAKEN:
		item_taken(object);
		break;
	}
	remove_off_screen(object, false);
}

/* Runs Sideshow Bob in stage 5: he walks in, drops food and walks off. */
void sideshow_bob_update(struct object *object, uint8_t state)
{
	switch (state)
	{
	case SIDESHOW_BOB_START:
		sideshow_bob_start(object);
		break;
	case SIDESHOW_BOB_WALK_IN:
		sideshow_bob_walk_in(object);
		break;
	case SIDESHOW_BOB_DROP_FOOD:
		sideshow_bob_drop_food(object);
		break;
	case SIDESHOW_BOB_LEAVE:
		sideshow_bob_leave(object);
		break;
	case SIDESHOW_BOB_WALKING:
		sideshow_bob_walking();
		break;
	case SIDESHOW_BOB_PAUSE:
		sideshow_bob_pause(object);
		break;
	case SIDESHOW_BOB_PAUSE_END:
		sideshow_bob_pause_end(object);
		break;
	}
	if (object->flags != OBJECT_FREE)
	{
		uint16_t screen_offset = object->x - PAST_LEFT(48);

		if (screen_offset >= SCREEN_SPAN(48, 64))
			object->flags = OBJECT_FREE;
	}
}

/* Runs a character that walks in, puts down an item and walks off. */
void item_carrier_update(struct object *object, uint8_t state)
{
	switch (state)
	{
	case ITEM_CARRIER_START:
		item_carrier_start(object);
		break;
	case ITEM_CARRIER_WALK_IN:
		item_carrier_walk_in(object);
		break;
	case ITEM_CARRIER_PUT_DOWN:
		item_carrier_put_down(object);
		break;
	case ITEM_CARRIER_LEAVE:
		item_carrier_leave(object);
		break;
	case ITEM_CARRIER_WALKING:
		item_carrier_walking();
		break;
	case ITEM_CARRIER_PAUSE:
		item_carrier_pause(object);
		break;
	case ITEM_CARRIER_PAUSE_END:
		item_carrier_pause_end(object);
		break;
	}
	remove_off_screen(object, false);
}

/* Runs the item a carrier puts down, which pops up and vanishes. */
void carried_item_update(struct object *object, uint8_t state)
{
	switch (state)
	{
	case CARRIED_ITEM_START:
		carried_item_start(object);
		return;
	case CARRIED_ITEM_POP:
		carried_item_pop(object);
		return;
	case CARRIED_ITEM_FOOD_EATEN_GROW:
		food_eaten_grow(object);
		return;
	case CARRIED_ITEM_FOOD_EATEN_VANISH:
		food_eaten_vanish(object);
		return;
	}
	unreachable();
}

/* Sets up the item its spawn's state picks. */
void item_start(struct object *object)
{
	start_object_from_setup(object, item_setups[object->parameter]);
	object->state++;
	item_lie();
}

/* Does nothing while the item lies. */
void item_lie(void)
{
}

/* Taken: the item goes away. */
void item_taken(struct object *object)
{
	object->flags = OBJECT_FREE;
}

/* Sets food jumping out: its animation, hit kind, gravity and speeds by its spawn's state, toward the
   side of the one whose hit let it out. */
void food_jump_out_start(struct object *object)
{
	start_object_from_setup(object, food_jump_out_setup);
	object->flags = OBJECT_SHOWN;
	const struct food_move *chosen_move = food_move_choices[object->parameter & 3];
	object->animation = chosen_move->animation | ANIMATION_RESTART;
	object->attack = chosen_move->hit_kind;
	object->food_jump_out.gravity = chosen_move->gravity;
	object->x_speed = chosen_move->x_speed;
	uint8_t roll = random_byte();
	uint8_t half_roll = roll / 2;
	if (!(roll & 1))
		object->x_speed += half_roll - PART_OF_PIXEL(object->x_speed);
	object->z_speed = chosen_move->z_speed;
	object->zoom_x = NORMAL_SIZE;
	object->zoom_y = NORMAL_SIZE;
	object->attributes = (object->attributes & ~OBJECT_PRIORITY) | OBJECT_PRIORITY_1;
	if (object->food_jump_out.source->x < object->x)
		object->x_speed = -object->x_speed;
	if (game_rules.object_details)
		object->y_speed = food_jump_out_start_table[object->parent->shaking_scenery.food_left & 7];
	object->food_jump_out.bounces_left = 3;
	object->state++;
}

/* Falls and bounces three times, lower each time, then lies for 64 frames (with a parameter of 0 or 1 it
   vanishes on landing). */
void food_jump_out_bounce(struct object *object)
{
	object->z_speed -= object->food_jump_out.gravity;
	if (!land_if_falling(object))
		return;
	if (object->parameter < 2)
	{
		object->flags = OBJECT_FREE;
		return;
	}
	object->flags = OBJECT_SHOWN | OBJECT_HITTABLE;
	if (--object->food_jump_out.bounces_left == 0)
	{
		object->x_speed = 0;
		if (game_rules.object_details)
			object->y_speed = 0;
		object->timer = game_rules.object_details ? 128 : 64;
		object->state = FOOD_JUMP_OUT_EXPIRE;
		return;
	}
	object->z_speed = PIXELS(object->food_jump_out.bounces_left * 2);
}

/* When its time runs out uneaten, turns into a puff. */
void food_jump_out_expire(struct object *object)
{
	if (--object->timer == 0)
	{
		if (!game_rules.later_fixes)
		{
			object->kind = KIND_HIT_SPARKS;
			object->animation = ANIMATION_RESTART;
		}
		object->flags = OBJECT_SHOWN;
		object->state++;
	}
}

/* Takes the puff away when its animation ends. */
void food_jump_out_vanish(struct object *object)
{
	if (object->animation_flags & ANIMATION_ENDED)
		object->flags = OBJECT_FREE;
}

/* Sets up a piece of food: its animation and hit kind by its spawn's state. */
void food_start(struct object *object)
{
	start_object_from_setup(object, food_setup);
	food_set_hit_kind(object);
	object->zoom_x = NORMAL_SIZE;
	object->zoom_y = NORMAL_SIZE;
	object->animation = object->parameter | ANIMATION_RESTART;
	object->state++;
	food_lie();
}

/* Does nothing while the food lies. */
void food_lie(void)
{
}

/* Gives the food the hit kind of its animation (what touching it does). */
void food_set_hit_kind(struct object *object)
{
	uint8_t food = (object->parameter & 0x7F) / 2;
	object->attack = food_hit_kinds[food];
	if (game_rules.hidden_items && (food == 10 || food == 11))
	{
		object->attack = HIT_BIG_FOOD;
		take_hit_box(object, food_set_hit_kind_box);
	}
}

/* Pops an item up with its sound. */
static void item_pop_up(struct object *object)
{
	object->attributes &= ~OBJECT_FACES_LEFT;
	object->flags = OBJECT_SHOWN;
	queue_sound(SOUND_FOOD_EATEN);
	object->x_speed = 0;
	object->y_speed = -PIXELS(1) / 2;
}

/* Eaten: pops up with its sound. */
void food_eaten(struct object *object)
{
	item_pop_up(object);
	object->z_speed = PIXELS(3);
	object->timer = 32;
	object->state++;
}

/* Grows for 32 frames, then stops. */
void food_eaten_grow(struct object *object)
{
	object->flags = OBJECT_SHOWN | OBJECT_ZOOMED;
	object->zoom_x--;
	object->zoom_y = object->zoom_x;
	if (--object->timer == 0)
	{
		object->timer = 16;
		object->y_speed = 0;
		object->z_speed = 0;
		object->state++;
	}
}

/* Vanishes after 16 frames. */
void food_eaten_vanish(struct object *object)
{
	object->flags = OBJECT_SHOWN | OBJECT_ZOOMED;
	if (--object->timer == 0)
		object->flags = OBJECT_FREE;
}

/* Sets up dropped food with the animation its spawn's state gives. */
void dropped_food_start(struct object *object)
{
	start_object_from_setup(object, food_setup);
	object->flags = OBJECT_SHOWN;
	object->attributes = OBJECT_PRIORITY_1;
	object->zoom_x = NORMAL_SIZE;
	object->zoom_y = NORMAL_SIZE;
	object->animation = object->parameter | ANIMATION_RESTART;
	object->state++;
}

/* Sets up the girl with food walking in from the right, with a partner when more than 2 players are
   present. */
void girl_with_food_start(struct object *object)
{
	start_object_from_setup(object, girl_with_food_setup);
	food_set_hit_kind(object);
	object->attributes = (object->attributes & ~OBJECT_PRIORITY) | OBJECT_PRIORITY_1;
	game.girl_with_food_drop_count = 0;
	game.girl_with_food_leave_count = 0;
	object->girl_with_food.drop_asked = false;
	uint8_t parameter = object->parameter;
	if (!(parameter & 0x80) && game.stage_player_count > 2)
		spawn_child_object(object, girl_with_food_partners[parameter & 3]);
	object->animation = (object->parameter * 2) | ANIMATION_RESTART;
	object->timer = 64;
	object->x_speed = -PIXELS(1);
	object->state++;
	face_movement(object);
}

/* Walks in for 64 frames and stops, or stops at once when another one has dropped food. */
void girl_with_food_walk_in(struct object *object)
{
	if (--object->timer == 0)
	{
		object->x_speed = 0;
		object->state = GIRL_WITH_FOOD_TURN;
		return;
	}
	if (game.girl_with_food_drop_count != 0)
		object->state++;
}

/* Stops and, if it has food to drop, drops it, counts the drop and shows its dropping animation;
   otherwise goes on without it. */
void girl_with_food_drop_food(struct object *object)
{
	object->x_speed = 0;
	if (!object->girl_with_food.drop_asked)
	{
		object->timer = 0;
		object->state = GIRL_WITH_FOOD_TURN;
		return;
	}
	game.girl_with_food_drop_count++;
	spawn_child_object(object, girl_with_food_food_drops[object->parameter & 0x7F]);
	object->flags = OBJECT_SHOWN;
	object->animation = ANIMATION_RESTART | 10;
	object->state++;
}

/* When the dropping animation ends, walks off, or waits. */
void girl_with_food_after_drop(struct object *object)
{
	if (!(object->animation_flags & ANIMATION_ENDED))
	{
		girl_with_food_walking();
		return;
	}
	if (object->girl_with_food.drop_asked)
	{
		object->state++;
		object->animation = ANIMATION_RESTART | 8;
		girl_with_food_walk_off(object);
		return;
	}
	object->state = GIRL_WITH_FOOD_WAIT;
}

/* Walks off, counting who has left; she and her partner go the same way, left if she leaves first and
   right if the partner does. */
void girl_with_food_walk_off(struct object *object)
{
	object->x_speed = PIXELS(3) / 2;
	if (++game.girl_with_food_leave_count == 1)
	{
		if (!(object->parameter & 0x80))
			object->x_speed = -object->x_speed;
	}
	else if (object->parameter & 0x80)
		object->x_speed = -object->x_speed;
	face_movement(object);
}

/* Does nothing while it walks. */
void girl_with_food_walking(void)
{
}

/* Shows its next animation. */
void girl_with_food_turn(struct object *object)
{
	object->animation = (object->animation + 1) | ANIMATION_RESTART;
	object->state++;
}

/* After its wait, walks off. */
void girl_with_food_wait(struct object *object)
{
	if (--object->timer != 0)
		return;
	object->animation = (object->parameter * 2) | ANIMATION_RESTART;
	object->state = GIRL_WITH_FOOD_WALKING;
	girl_with_food_walk_off(object);
}

/* Sets up Sideshow Bob walking in from the right. */
void sideshow_bob_start(struct object *object)
{
	start_object_from_setup(object, sideshow_bob_setup);
	object->x_speed = -PIXELS(1);
	object->timer = 64;
	object->state++;
	face_movement(object);
}

/* Walks in for 64 frames and stops. */
void sideshow_bob_walk_in(struct object *object)
{
	if (--object->timer == 0)
	{
		object->x_speed = 0;
		object->state = SIDESHOW_BOB_PAUSE;
	}
}

/* Once told to (drop_asked), drops its food and shows its dropping animation. */
void sideshow_bob_drop_food(struct object *object)
{
	object->x_speed = 0;
	if (!object->sideshow_bob.drop_asked)
		return;
	spawn_child_object(object, sideshow_bob_drop_food_child);
	object->flags = OBJECT_SHOWN;
	object->animation = ANIMATION_RESTART | 2;
	object->state++;
}

/* After the drop, walks off to the left. */
void sideshow_bob_leave(struct object *object)
{
	if (--object->timer == 0)
	{
		object->x_speed = -PIXELS(2);
		object->animation = ANIMATION_RESTART;
		object->state++;
	}
	sideshow_bob_walking();
}

/* Does nothing while it walks. */
void sideshow_bob_walking(void)
{
}

/* Stops and shows its waiting animation. */
void sideshow_bob_pause(struct object *object)
{
	object->animation = ANIMATION_RESTART | 3;
	object->state++;
}

/* After its wait, walks on to the left. */
void sideshow_bob_pause_end(struct object *object)
{
	if (--object->timer == 0)
	{
		object->animation = ANIMATION_RESTART | 1;
		object->x_speed = -PIXELS(1);
		object->state = SIDESHOW_BOB_WALKING;
	}
}

/* Sets up the item carrier its spawn's state picks, walking in from the right. */
void item_carrier_start(struct object *object)
{
	start_object_from_setup(object, item_carrier_setups[object->parameter]);
	object->timer = 64;
	object->x_speed = -PIXELS(1);
	object->state++;
	face_movement(object);
}

/* Walks in for 64 frames and stops. */
void item_carrier_walk_in(struct object *object)
{
	if (--object->timer == 0)
	{
		object->x_speed = 0;
		object->state = ITEM_CARRIER_PAUSE;
	}
}

/* Puts down its item and shows its putting-down animation (without a free slot it just walks off). */
void item_carrier_put_down(struct object *object)
{
	object->x_speed = 0;
	struct object *item = spawn_child_object(object, item_carrier_items[object->parameter]);
	if (item == NULL)
	{
		object->target = NULL;
		object->x_speed = -PIXELS(3) / 2;
		object->state = ITEM_CARRIER_WALKING;
		return;
	}
	object->target = item;
	object->flags = OBJECT_SHOWN;
	object->animation = ANIMATION_RESTART | 4;
	object->state++;
}

/* When the putting-down animation ends, walks off to the left. */
void item_carrier_leave(struct object *object)
{
	if (object->animation_flags & ANIMATION_ENDED)
	{
		object->animation = ANIMATION_RESTART;
		object->x_speed = -PIXELS(3) / 2;
		object->state++;
	}
	item_carrier_walking();
}

/* Does nothing while it walks. */
void item_carrier_walking(void)
{
}

/* Shows its next animation. */
void item_carrier_pause(struct object *object)
{
	object->animation = (object->animation + 1) | ANIMATION_RESTART;
	object->state++;
}

/* After its wait, walks on to the left. */
void item_carrier_pause_end(struct object *object)
{
	if (--object->timer == 0)
	{
		object->animation = ANIMATION_RESTART | 1;
		object->x_speed = -PIXELS(1);
		object->state = ITEM_CARRIER_WALKING;
	}
}

/* Sets up the item a carrier puts down, with the kind its spawn's state picks. */
void carried_item_start(struct object *object)
{
	start_object_from_setup(object, carried_item_setup);
	object->animation = ANIMATION_RESTART;
	object->kind = carried_item_kinds[object->parameter];
	object->flags = OBJECT_SHOWN;
	object->zoom_x = NORMAL_SIZE;
	object->zoom_y = NORMAL_SIZE;
	object->state++;
}

/* Pops up with its sound, then grows and vanishes like eaten food. */
void carried_item_pop(struct object *object)
{
	object->animation = (object->animation + 1) | ANIMATION_RESTART;
	item_pop_up(object);
	object->z_speed = PIXELS(1);
	object->timer = 32;
	object->state++;
}

/* Runs a food that the beaten boss of stage 8 lets out. It is not taken away as it leaves the screen. */
void stage_8_boss_food_update(struct object *object)
{
	switch (object->state)
	{
	case FOOD_JUMP_OUT_START:
		stage_8_boss_food_start(object);
		return;
	case FOOD_JUMP_OUT_BOUNCE:
		stage_8_boss_food_bounce(object);
		return;
	case FOOD_EATEN:
		food_eaten(object);
		return;
	case FOOD_JUMP_OUT_EATEN_GROW:
		food_eaten_grow(object);
		return;
	case FOOD_JUMP_OUT_EATEN_VANISH:
		food_eaten_vanish(object);
		return;
	case FOOD_JUMP_OUT_EXPIRE:
		if (--object->timer == 0)
		{
			object->flags = OBJECT_SHOWN;
			object->state++;
		}
		return;
	case FOOD_JUMP_OUT_VANISH:
		object->kind = KIND_HIT_SPARKS;
		object->animation = ANIMATION_RESTART;
		object->state++;
		/* fall through */
	case FOOD_JUMP_OUT_VANISHING:
		food_jump_out_vanish(object);
		return;
	}
}

/* Sets the food up with one of two ways to jump out, to any side. */
void stage_8_boss_food_start(struct object *object)
{
	const struct food_move *move = food_move_choices[(object->parameter & 1) + 2];
	uint8_t roll = random_byte();

	start_object_from_setup(object, food_jump_out_setup);
	object->flags = OBJECT_SHOWN;
	object->food_jump_out.over_floor = 0x80;
	object->animation = move->animation | ANIMATION_RESTART;
	object->attack = move->hit_kind;
	object->food_jump_out.gravity = move->gravity;
	object->x_speed = move->x_speed;
	if (!(roll & 1))
		object->x_speed += roll / 2 - PART_OF_PIXEL(object->x_speed);
	object->z_speed = move->z_speed;
	object->zoom_x = NORMAL_SIZE;
	object->zoom_y = NORMAL_SIZE;
	object->attributes = (object->attributes & ~OBJECT_PRIORITY) | OBJECT_PRIORITY_1;
	if (roll & 2)
		object->x_speed = -object->x_speed;
	object->y_speed = food_jump_out_start_table[roll & 7];
	object->food_jump_out.bounces_left = 3;
	object->state++;
}

/* Falls and bounces three times, lower each time, then lies for 128 frames. At the floor's end it goes no farther. */
void stage_8_boss_food_bounce(struct object *object)
{
	object->z_speed -= object->food_jump_out.gravity;
	if (land_if_falling(object))
	{
		object->flags = OBJECT_SHOWN | OBJECT_HITTABLE;
		if (--object->food_jump_out.bounces_left == 0)
		{
			object->x_speed = 0;
			object->y_speed = 0;
			object->timer = 128;
			object->state = FOOD_JUMP_OUT_EXPIRE;
			return;
		}
		object->z_speed = PIXELS(object->food_jump_out.bounces_left * 2);
	}
	if (object->food_jump_out.over_floor && (floor_ahead(object) & 0x80))
	{
		object->x_speed = 0;
		object->y_speed = 0;
		object->food_jump_out.over_floor = 0;
	}
}
