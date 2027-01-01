/**
 *    Name:        assets.h
 *    Description: the game's assets, which the game reads as it starts (tools/extract_assets.py makes them once from the player's ROM set)
 *    Version:     0.3.0
 *    Created:     06-11-2026
 *    Modified:    01-01-2027
 *    Author:      Sebastian Toyos
 *
 *    license:BSD-3-Clause
 *    The pictures (PNG sheets) go to game/pictures.h; the samples (WAV) and the factory's settings are here; the version of the game they
 *    are of says which rules it can be played by (game/rules.h). The game's data are game/program_data.h's, and the sound's
 *    game/native_sound.h's. The files are at the top of runtime/src/assets.c.
 */
#ifndef GAME_ASSETS_H
#define GAME_ASSETS_H

#include "game/settings.h"

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* The assets of a folder (assets/), or with no folder (NULL) those of the player's ROM set, which one of the next has taken. NULL, or what
   is wrong */
const char *game_assets_load(const char *folder);

/* ---- the player's ROM set, and the pack made from it (runtime/src/assets_pack.c) ---- */

#define GAME_ASSETS_PACK_FILE "simpsons.assets"

/* The ROM set at 'source', simpsons.zip or a folder of its files, and with it the Japanese one (simpsons2pj) if it is there too: in the
   same place or in simpsons2pj.zip beside it. 'japan' (or NULL): what the Japanese one lacks, "" if nothing. NULL, or what is wrong */
const char *game_assets_rom_set_take(const char *source, const char **japan);

/* What was taken as a file, the pack, which has of it only what the game needs; and a pack, from a file or already read whole (a device's
   own asset), in the place of the ROM set. Writing takes the place of a pack that is there once the new one is whole */
const char *game_assets_pack_write(const char *path);
bool game_assets_is_pack(const char *path);
const char *game_assets_pack_take(const char *path);
const char *game_assets_pack_take_bytes(const uint8_t *pack, size_t size);

/* Whether what was taken has the Japanese set: the later versions' rules need it (game/rules.h) */
bool game_assets_have_japan(void);

/* The Japanese set at 'source' (simpsons2pj.zip, or a folder), beside what was taken without it: NULL, or what is wrong. The pack is to be
   written again with it */
const char *game_assets_japan_take(const char *source);

/* Lets go of what the pictures and the samples are made from, once the game has been loaded and the pack, if it is to be, written: what is
   left is enough for game_change_rules (game/game.h) */
void game_assets_forget_pictures(void);

/* The samples, by the numbers the instruments have for them: the pitch each starts at, and its levels and how many; none (NULL) where
   there is no sample of that number. 'owned' is the loader's */
typedef struct
{
	uint16_t pitch;
	const int8_t *levels;
	uint32_t count;
	int8_t *owned;
} game_sample;

const game_sample *game_assets_samples(uint32_t *count);

/* The settings as the game leaves the factory (settings.txt) */
const struct settings *game_assets_factory_settings(void);

/* The settings an EEPROM's 128 bytes have, as 1.0.x kept them (simpsons.nv), once the ROM set or the pack has been taken: false, they are
   not the game's (their sum is another), and 'into' stays as it was */
#define GAME_ASSETS_EEPROM_SIZE 128
bool game_assets_settings_of_eeprom(const uint8_t *eeprom, struct settings *into);

/* Which version the last load's assets are of (set.txt): 0 simpsons, 1 simpsons2p, 2 simpsons2pj; and its name */
int game_assets_set(void);
const char *game_assets_set_name(int set);

/* Where a version's own assets are, by the folder of those that were loaded: that one, or the version's beside its own */
void game_assets_version_folder(char *own, size_t size, const char *folder, int set);

/* The factory's settings of a version, in the place of the ones loaded. NULL, or what failed */
const char *game_assets_load_settings_of(const char *folder, int set);

#ifdef __cplusplus
}
#endif

#endif
