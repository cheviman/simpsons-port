/**
 *    Name:        objects/object_setup.c
 *    Description: an enemy that falls into a pit
 *    Version:     0.1.0
 *    Created:     31-12-2026
 *    Modified:    31-12-2026
 *    Author:      Sebastian Toyos
 *
 *    The Japan version's (simpsons2pj), written from its decompiled C: tools/core/decompiler/variants.py adds it to the
 *    program's file of this name.
 */

/* An enemy that is far down a pit falls no more. */
void enemy_stop_deep_fall(struct object *object)
{
	if (game_rules.enemy_balance && object->z >= -512 && object->z < -384)
		object->z_speed = 0;
}
