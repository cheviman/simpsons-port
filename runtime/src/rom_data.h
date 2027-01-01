/**
 *    Name:        rom_data.h
 *    Description: the game's data and the sound's, and the pictures and the samples, made from the player's ROM set (rom_data.c,
 *                 rom_sound.c)
 *    Version:     0.1.0
 *    Created:     01-01-2027
 *    Modified:    01-01-2027
 *    Author:      Sebastian Toyos
 *
 *    license:BSD-3-Clause
 */
#ifndef ROM_DATA_H
#define ROM_DATA_H

#include "game/assets.h"
#include "game/data_lists.h"
#include "music.h"
#include "rom_layout.h"

#define ROM_PROGRAM_SIZE  0x080000u    /* the 053248's program: its four chips, one after another */
#define ROM_SOUND_SIZE    0x028000u    /* the Z80's: 32 KB, and from 10000 on its six banks of 16 KB */
#define ROM_TILES_SIZE    0x100000u
#define ROM_SPRITES_SIZE  0x400000u
#define ROM_SAMPLES_SIZE  0x140000u
#define ROM_EEPROM_SIZE   0x000080u

/* A ROM set's own: its two programs' data by their places (zeros where there is none), and the settings that it leaves the factory with */
typedef struct
{
	const rom_layout *layout;
	const uint8_t *program, *sound, *eeprom;
} rom_version;

/* The lists of the game's data, as data_lists_read gives those of a folder's files. NULL: 'problem' says why */
data_lists *rom_data_lists(const rom_version *rom, const game_record *records, size_t record_count, const char **problem);

/* The sound's: the same, and its songs */
data_lists *rom_sound_lists(const rom_version *rom, const game_record *records, size_t record_count, const char **problem);
const char *rom_songs(const rom_version *rom, const music_tables *tables, music_songs *songs);

/* The samples by their numbers, from the sampler's ROM: how many; their levels are the caller's to free. -1: no memory */
int rom_samples(const rom_version *rom, const uint8_t *samples, game_sample *into, uint32_t most);

/* The tiles and the sprites' cells into game/pictures.h: NULL, or what failed */
const char *rom_pictures(const uint8_t *tiles, const uint8_t *sprites);

/* The factory's settings */
void rom_settings(const rom_version *rom, struct settings *into);

#endif
