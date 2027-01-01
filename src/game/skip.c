/**
 *    Name:        game/skip.c
 *    Description: whether a player's button skips what is on (a story)
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    01-01-2027
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (Konami, 1991), decompiled into C by tools/decompile.py with the names of
 *    symbols.txt.
 */
#include "game.h"

/* After waiting the frames given, whether a player in the game newly presses attack or jump, which skips
   a story. */
bool CONSOLE_ORIGINAL(check_skip)(uint8_t wait)
{
	if (game.skip_wait <= wait)
	{
		game.skip_wait++;
		return false;
	}
	uint8_t skip_player = 0;
	uint8_t player_bits = game.players_playing;
	for (;;)
	{
		if (skip_player == 4)
			return false;
		if ((player_bits & 1) && (game.player_controls[skip_player].pressed & 0x30))
			break;
		player_bits >>= 1;
		skip_player++;
	}
	game.skip_wait = 0;
	return true;
}
