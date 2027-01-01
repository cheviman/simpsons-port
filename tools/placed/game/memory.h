/**
 *    Name:        memory.h
 *    Description: the game's memory: its variables, its objects, its sprites, its palette jobs and the colours of its
 *                 tiles, each at the place the game knows it by
 *    Version:     0.1.0
 *    Created:     30-12-2026
 *    Modified:    30-12-2026
 *    Author:      Sebastian Toyos
 *
 *    license:BSD-3-Clause
 *    A place is the 16-bit number the game's own links hold (an object's sprites, the object after it in its row): the
 *    game's state, which stays what it was. The C reaches what is there through pointers to structures
 *    (game/support.h: memory_at), and the pointer and the place are a matter of arithmetic, so a link is followed, and
 *    a pointer's place taken, with no table and no copy. What is where:
 *
 *      0000-17FF  the colours of the tiles of the text layer, A and B, a byte a tile (screen.h draws with them). The
 *                 game follows a link that is 0 now and then, and finds these, as it always did
 *      1840-18FF  variables
 *      2000-2FFF  the 256 sprites the game writes (struct sprite_entry); the screen takes them at each frame
 *      3000-317F  the objects ordered by depth, a row for every two lines
 *      3840-386F  the name entry's variables
 *      3C00-3DFF  the 64 palette jobs
 *      4000-5FFF  variables, the objects among them
 *
 *    The rest up to 5FFF is no one's, and from 6000 on the original has its program: a pointer made to a place there finds 0.
 *
 *    A little-endian computer keeps the memory the other way round (the byte at the last place first), so that a value
 *    of the game's of any width at any place is a plain value of the computer's there; a big-endian one keeps it in the
 *    order of the places. The structures declare their fields in both orders (GAME_BIG_ENDIAN).
 */
#ifndef GAME_MEMORY_H
#define GAME_MEMORY_H

#include "game/host.h"

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* The places, and what a record that starts at the last ones takes after them */
#define MEMORY_PLACES       0x10000u
#define MEMORY_RECORD_MAX   0x100u
#define MEMORY_SIZE         (MEMORY_PLACES + MEMORY_RECORD_MAX)

#define MEMORY_COLOURS      0x0000u     /* the tiles' colours, MEMORY_LAYER_TILES a layer */
#define MEMORY_LAYER_TILES  0x0800u
#define MEMORY_SPRITES      0x2000u
#define MEMORY_SPRITES_SIZE 0x1000u
#define MEMORY_DEPTH_ROWS   0x3000u
#define MEMORY_VARIABLES    0x4000u
#define MEMORY_DATA         0x6000u     /* from here on, no memory: the original's program */

/* struct work_ram (the generated ram.h) goes from its first variable's place to its last one's */
#define MEMORY_RAM_START    0x1840u
#define MEMORY_RAM_SIZE     (MEMORY_DATA - MEMORY_RAM_START)

extern GAME_ALIGN4 uint8_t game_memory[MEMORY_SIZE];

/* The 'size' places from 'place' on, some of them past the memory, as a record's pointer finds them: 0 */
void memory_take_data(uint32_t place, uint32_t size);

/* Where the 'size' bytes from 'place' on are */
static inline uint32_t memory_index(uint32_t place, uint32_t size)
{
#if GAME_BIG_ENDIAN
	(void)size;
	return place;
#else
	return MEMORY_SIZE - place - size;
#endif
}

/* The 'size' bytes from 'place' on, as the computer has them */
static inline void *memory_at(uint32_t place, uint32_t size)
{
	place &= 0xFFFFu;
	if (place + size > MEMORY_DATA)
		memory_take_data(place, size);
	return &game_memory[memory_index(place, size)];
}

/* The place of the 'size' bytes memory_at gave 'pointer' for, or of a part of them (its own size); NULL's is 0 */
static inline uint16_t memory_place(const void *pointer, uint32_t size)
{
	if (!pointer)
		return 0;
#if GAME_BIG_ENDIAN
	(void)size;
	return (uint16_t)((const uint8_t *)pointer - game_memory);
#else
	return (uint16_t)(MEMORY_SIZE - size - (uint32_t)((const uint8_t *)pointer - game_memory));
#endif
}

/* The byte at 'place', below MEMORY_DATA */
static inline uint8_t *memory_byte(uint32_t place)
{
	return &game_memory[memory_index(place & 0xFFFFu, 1u)];
}

#ifdef __cplusplus
}
#endif

#endif
