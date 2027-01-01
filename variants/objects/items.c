/**
 *    Name:        objects/items.c
 *    Description: the food that the beaten boss of stage 8 lets out
 *    Version:     0.1.0
 *    Created:     01-01-2027
 *    Modified:    01-01-2027
 *    Author:      Sebastian Toyos
 *
 *    The Japan version's (simpsons2pj), written from its decompiled C: tools/core/decompiler/variants.py adds it to the
 *    program's file of this name.
 */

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
