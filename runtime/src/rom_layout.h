/**
 *    Name:        rom_layout.h
 *    Description: what a ROM set's layout is made of (layout_SET.c, which tools/assets_layout.py writes): where the lists of the game's
 *                 data are, for rom_data.c to make them from the player's ROM set
 *    Version:     0.1.0
 *    Created:     01-01-2027
 *    Modified:    01-01-2027
 *    Author:      Sebastian Toyos
 *
 *    license:BSD-3-Clause
 *    The places are the 053248 program's, 512 KB in order, 64 banks of 8 KB. Its numbers of two bytes have the high one first. An
 *    address of its data is 6000-7FFF, in a bank, or 8000-FFFF, the last four banks, which it always sees.
 */
#ifndef ROM_LAYOUT_H
#define ROM_LAYOUT_H

#include <stdint.h>

/* ---- the kinds of record ---- */

/* Whose bank an address is of: the one that it is in itself, or a byte of its record's says it; under these, a bank's number */
#define BANK_OWN        0x40u
#define BANK_OF_BYTE    0x80u       /* and which byte */

/* Where a field's value comes from, 'at' in its record */
enum layout_from
{
	FROM_VALUE,         /* a number, as it is */
	FROM_RECORD,        /* a record of its own */
	FROM_OBJECT,        /* an object, by its place in the original's memory: its number, or the caller's */
	FROM_QUARTER,       /* an object, by a quarter of its bytes' place */
	FROM_PALETTE,       /* the palette of a colour, by its place */
	FROM_COLOUR,        /* the colour's number in its palette */
	FROM_PALETTES,      /* how many palettes, by their bytes less one */
	FROM_LINK,          /* an address of 'bank', 'past' so many bytes on; 'when' is not 0: only if the record's byte 'byte' has 'value'
	                       in the bits 'when' */
	FROM_WINDOW,        /* the same of a byte: how far in the bank */
	FROM_SELF           /* what follows the record, 'past' bytes on from its start */
};

typedef struct
{
	uint8_t from, at, bank;
	int8_t past;
	uint8_t byte, when, value;
} layout_field;

/* The C's name of a kind, the bytes that one takes in the ROM, and its fields, in the C's order (none: it is of numbers, or its lists say
   how they are) */
typedef struct
{
	const char *name;
	uint8_t size;
	uint16_t first_field;
	uint8_t field_count;
} layout_kind;

/* ---- the lists ---- */

enum layout_way
{
	LIST_PLAIN,         /* records or numbers one after another */
	LIST_LINKS,         /* addresses of the run's bank */
	LIST_SETS,          /* a bank and how far in it: where the address is */
	LIST_OBJECTS,       /* objects, by their places */
	LIST_STRIPS,        /* a map's strips: one before them and two after them too */
	LIST_CHECKS,        /* the camera's rules: what their number is, each says */
	LIST_PATH,          /* a path's steps, and after FFFF where it goes on */
	LIST_STEPS,         /* a palette effect's */
	LIST_MARKED,        /* records, and a last one that is only its first byte */
	LIST_MIXED          /* bytes, words and names: 'mixed' says, from the run's 'more' on */
};

/* What 'mixed' has: 01-7F so many bytes as they are; 80 and 01-3F, so many words; or */
#define MIXED_WORDS     0x80u
#define MIXED_NAME      0xC0u       /* the number of a name of the game's (game/data_names.h), low byte first, for a word */
#define MIXED_ZEROS     0xC1u       /* so many zeros, for as many bytes */
#define MIXED_SKIP      0xC2u       /* nothing, for so many bytes */
/* and 0 ends it */

/* Lists of one kind, one after another: the first one's place, and 'count' sizes from 'sizes' on. A list's number is how many there are
   before it; they go by their kind's name and their place */
typedef struct
{
	uint8_t kind, way;
	uint16_t more;
	uint32_t first;
	uint16_t sizes, count;
} layout_run;

/* A map whose strips have one before the first, and the blocks that it is of from 'first' bytes into their list on */
typedef struct
{
	uint16_t strips, blocks, first;
} layout_edge;

typedef struct
{
	const char *name;
	uint16_t list;
} layout_name;

/* ---- the sound's ---- */

typedef struct
{
	const char *name, *kind;
	uint16_t place, bytes;
} layout_sound_list;

typedef struct
{
	uint32_t place;
	uint8_t bank, number_count, numbers[4];
} layout_song;

/* ---- a ROM set ---- */

typedef struct
{
	uint32_t place, length;
} layout_span;

typedef struct
{
	const layout_kind *kinds;
	uint32_t kind_count;
	const layout_field *fields;
	const layout_run *runs;
	uint32_t run_count;
	const uint16_t *sizes;
	uint32_t list_count;
	const uint8_t *mixed;
	const uint32_t *none;           /* the links that lead to nothing, by their places, in order */
	uint32_t none_count;
	const layout_edge *edges;
	uint32_t edge_count;
	const layout_name *names;
	uint32_t name_count;
	const layout_sound_list *sound_lists;
	uint32_t sound_list_count;
	const layout_song *songs;
	uint32_t song_count;
	uint16_t samples, sample_count; /* the sound program's table of the samples */
	uint32_t coinages;              /* the program's table of what each coin setting is worth */
	const layout_span *program_spans;
	uint32_t program_span_count;
	const layout_span *sound_spans;
	uint32_t sound_span_count;
} rom_layout;

extern const rom_layout layout_simpsons, layout_simpsons2pj;

#endif
