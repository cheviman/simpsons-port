/**
 *    Name:        rom_pack.c
 *    Description: the makers' assets pack (simpsons.assets) out of the player's ROM set, as the computer's
 *                 first run makes it
 *    Version:     0.1.0
 *    Created:     13-11-2026
 *    Modified:    13-11-2026
 *    Author:      Sebastian Toyos
 *
 *    license:BSD-3-Clause
 *    The first run's steps, the game's own (ports/sdl2/first_run.c's pack_made): the ROM set read once through the
 *    assets' layout (game_assets_rom_set_take: only what the assets give, no code) and written as the pack the devices'
 *    builds read (game_assets_pack_write, runtime/src/assets_pack.c). As tmnt-port's, with no folder between the set
 *    and the pack: the set's load is the pack's. With simpsons2pj.zip beside the set, the pack has the Japanese version
 *    too (OPTIONS > VERSION).
 */
#include "rom_pack.h"

#include "game/assets.h"

#include <stdio.h>
#include <string.h>

#define PATH_SIZE     1200

static char taken_from[PATH_SIZE];    /* the ROM set whose assets the tool holds, or "" */

const char *rom_pack_make(const char *rom, const char *pack)
{
	const char *problem;

	if (strcmp(taken_from, rom) != 0)
	{
		taken_from[0] = '\0';
		if ((problem = game_assets_rom_set_take(rom, NULL)) != NULL)
			return problem;
		snprintf(taken_from, sizeof(taken_from), "%s", rom);
	}
	return game_assets_pack_write(pack);
}
