/**
 *    Name:        enemies/knight.c
 *    Description: a knight that one blow beats
 *    Version:     0.1.0
 *    Created:     31-12-2026
 *    Modified:    31-12-2026
 *    Author:      Sebastian Toyos
 *
 *    The Japan version's (simpsons2pj), written from its decompiled C: tools/core/decompiler/variants.py adds it to the
 *    program's file of this name.
 */

/* One with an odd number has 1 of health, and does not get up once it falls. */
void knight_may_fall_in_one(struct object *object, uint8_t number)
{
	if (!game_rules.enemy_balance || !(number & 1))
		return;
	object->carried = 1;
	object->vitality = 1;
}

/* It fell and does not get up: it is beaten in its second form. */
void knight_fall_for_good(struct object *object)
{
	object->state = ENEMY_HURT;
	object->action = 0;
	object->action_step = 0;
	object->parameter = 0;
	object->knight.first_form = 0;
	object->kind = object->knight.second_form_kind;
}
