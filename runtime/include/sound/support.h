/**
 *    Name:        support.h
 *    Description: what the decompiled sound program uses besides its own C and the sound layer: its data
 *    Version:     0.3.0
 *    Created:     06-11-2026
 *    Modified:    01-01-2027
 *    Author:      Sebastian Toyos
 *
 *    license:BSD-3-Clause
 *    What the program knows is in one structure of its own (sound.h: struct driver), and its data is the assets': each table,
 *    instrument and song is a pointer set when they are loaded (runtime/src/sound_program.c).
 */
#ifndef SOUND_SUPPORT_H
#define SOUND_SUPPORT_H

#include "game/data_lists.h"

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

/* ---- the data ---- */

/* A table the C reads by name (src/sound/tables.c): the name, which is the assets' too; the pointer sound_program_load sets
   to it; how many entries it can be asked for (256: by a byte, whatever it has); and what it is a list of, one of
   sound_records */
typedef struct
{
	const char *name;
	const void **data;
	uint16_t entries, kind;
} sound_table;

extern const game_record sound_records[];
extern const size_t sound_record_count;
extern const sound_table sound_tables[];
extern const size_t sound_table_count;
/* Those that only the later version has in its assets (tools/core/z80/variants.py) */
extern const sound_table later_sound_tables[];
extern const size_t later_sound_table_count;

#endif
