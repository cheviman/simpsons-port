/**
 *    Name:        enemies/enemy_hits.c
 *    Description: a blow that knocks an enemy far
 *    Version:     0.1.0
 *    Created:     31-12-2026
 *    Modified:    31-12-2026
 *    Author:      Sebastian Toyos
 *
 *    The Japan version's (simpsons2pj), written from its decompiled C: tools/core/decompiler/variants.py adds it to the
 *    program's file of this name.
 */

/* Starts the reaction to a blow that knocks it far: backward, or forward if it came from behind. */
void enemy_react_knocked_far(struct object *object)
{
	object->action = object->hit_from_behind ? ENEMY_KNOCKED_FORWARD_FAR : ENEMY_KNOCKED_BACK_FAR;
	object->action_step = 0;
}
