/**
 *    Name:        game/score.c
 *    Description: the points that each enemy gives
 *    Version:     0.1.0
 *    Created:     31-12-2026
 *    Modified:    31-12-2026
 *    Author:      Sebastian Toyos
 *
 *    The Japan version's (simpsons2pj), written from its decompiled C: tools/core/decompiler/variants.py adds it to the
 *    program's file of this name.
 */

/* What one that is beaten gives, by its entry of score_additions: its own, or the same for all. */
uint8_t points_of_its_own(uint8_t points)
{
	return game_rules.score_by_enemy ? points : 1;
}
