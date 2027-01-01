/**
 *    Name:        enemies/enemy_hit_reactions.c
 *    Description: an enemy that a blow knocked far
 *    Version:     0.1.0
 *    Created:     31-12-2026
 *    Modified:    31-12-2026
 *    Author:      Sebastian Toyos
 *
 *    The Japan version's (simpsons2pj), written from its decompiled C: tools/core/decompiler/variants.py adds it to the
 *    program's file of this name.
 */

/* The hit throws the enemy 4 pixels a frame along the way it faces or backward, and up. */
static void enemy_thrown_far(struct object *object, uint8_t animation, int16_t x_speed)
{
	object->x_speed = object->attributes & OBJECT_FACES_LEFT ? -x_speed : x_speed;
	object->z_speed = PIXELS(5) + PIXELS(random_byte() & 2);
	object->animation = animation;
	queue_sound(SOUND_HIT);
	object->y_speed = 0;
	object->action_step++;
}

/* Knocked far forward, flying the way it faces; on landing it dies or lies to get up. */
void enemy_knocked_forward_far(struct object *object, uint8_t step)
{
	switch (step)
	{
	case ENEMY_KNOCKED_FORWARD_START:
		enemy_thrown_far(object, ANIMATION_RESTART | 14, PIXELS(4));
		break;
	case ENEMY_KNOCKED_FALL:
		enemy_knocked_fall(object);
		break;
	}
}

/* Knocked far backward; on landing it lies on its back, then dies or gets up. */
void enemy_knocked_back_far(struct object *object, uint8_t step)
{
	switch (step)
	{
	case ENEMY_KNOCKED_BACK_START:
		enemy_thrown_far(object, ANIMATION_RESTART | 12, -PIXELS(4));
		break;
	case ENEMY_KNOCKED_BACK_FALL:
		enemy_knocked_back_fall(object);
		break;
	case ENEMY_LIE_THEN_GET_UP:
		enemy_lie_then_get_up(object);
		break;
	}
}
