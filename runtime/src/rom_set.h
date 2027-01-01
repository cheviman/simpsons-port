/**
 *    Name:        rom_set.h
 *    Description: the player's ROM set, by its files (rom_set.c)
 *    Version:     0.2.0
 *    Created:     05-11-2026
 *    Modified:    01-01-2027
 *    Author:      Sebastian Toyos
 *
 *    license:BSD-3-Clause
 */
#ifndef ROM_SET_H
#define ROM_SET_H

#include <stdbool.h>
#include <stdint.h>

/* The sets whose game there is: the one of four seats (simpsons, 4 Players World), which has to be there, and the Japanese one (simpsons2pj) */
enum rom_set_number
{
	ROM_SET_WORLD,
	ROM_SET_JAPAN,
	ROM_SETS
};

/* What the sets have, each region as its chips are read one after another or one by one word; calloc's, and NULL where there is none. The
   pictures and the samples are the same chips in both */
typedef struct
{
	uint8_t *program[ROM_SETS], *sound[ROM_SETS], *eeprom[ROM_SETS];
	uint8_t *tiles, *sprites, *samples;
} rom_regions;

/* The sets in 'source': a .zip, with its files by their CRC32, whatever their names; or a folder, with them by MAME's names, or with
   simpsons.zip. The Japanese one's files may be in the same, or in simpsons2pj.zip beside it or in it. NULL, or what is wrong: with the
   first set; without the second one, its regions are NULL. 'japan' (NULL: it is not asked): what of it is not there, "" if all is */
const char *rom_set_read(const char *source, rom_regions *regions, const char **japan);

/* The Japanese set alone, its own files of simpsons2pj.zip (or of a folder, or of the .zip in it), beside what 'regions' has already: NULL,
   or what is wrong, with 'regions' as it was */
const char *rom_set_read_japan(const char *source, rom_regions *regions);

void rom_set_forget(rom_regions *regions);

#endif
