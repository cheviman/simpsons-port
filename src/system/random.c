/**
 *    Name:        system/random.c
 *    Description: the random number
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    01-01-2027
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (Konami, 1991), decompiled into C by tools/decompile.py with the names of
 *    symbols.txt.
 */
#include "game.h"

/* Steps the random number on: five times its value plus a constant. */
void next_random(void)
{
	int16_t old_random = game.random_state;
	int16_t saved_random = old_random;

	old_random += game.random_state;
	game.random_state = old_random;
	game.random_state = old_random + game.random_state + saved_random + 0x3711;
}
