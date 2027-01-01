/**
 *    Name:        state.h
 *    Description: a save state: the whole game's state in a file, written and read back by the parts that keep it
 *    Version:     0.1.0
 *    Created:     13-11-2026
 *    Modified:    01-01-2027
 *    Author:      Sebastian Toyos
 *
 *    license:BSD-3-Clause
 *    Each part of the game visits what it keeps (simpsons_state_part, then its bytes) the same way to save it and to
 *    load it. What the game keeps is struct game, its screen, its settings and scores and its sound (runtime/src/game_state.c),
 *    with pointers in it: into itself, to the assets' data, to the sound's routines. A pointer is of one run alone, so
 *    each is visited on its own (simpsons_state_pointer): the file says what it leads to, and the load makes it again.
 *
 *    The file (little endian): "SMST", u32 the format, u32 0x01020304 in the host's byte order (the parts are the
 *    host's memory), u32 the game's version (runtime/src/game_state.c: the data it runs on and the rules
 *    it is played by), u32 the layout (FNV-1a of every part's name and of every block's size, in the order they are
 *    visited: a build whose parts differ has another), u64 the frame, then the parts' bytes. A file of
 *    another format, byte order, version or layout is refused, and so is one whose bytes do not end where the parts
 *    do; nothing is changed before the whole file has been checked.
 */
#ifndef SIMPSONS_SAVE_STATE_H
#define SIMPSONS_SAVE_STATE_H

#include "simpsons/script.h"

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef struct simpsons_state simpsons_state;

/* What a save or a load came to */
typedef enum
{
	SIMPSONS_STATE_DONE,
	SIMPSONS_STATE_NOT_HERE,          /* the game is where no state can be taken or put back (game/state.h) */
	SIMPSONS_STATE_NONE,              /* no file to load */
	SIMPSONS_STATE_NOT_A_STATE,       /* a file that is no saved state */
	SIMPSONS_STATE_OTHER_VERSION,     /* a state of another format, byte order, version or layout of the game */
	SIMPSONS_STATE_DAMAGED,           /* its bytes do not end where its parts do */
	SIMPSONS_STATE_NOT_WRITTEN,       /* the file could not be written (or no memory for it, or a pointer of no place) */
	SIMPSONS_STATE_RESULTS
} simpsons_state_result;

/* The result in words, for a log */
const char *simpsons_state_problem(simpsons_state_result result);

/* A part begins: its name goes in the layout */
void simpsons_state_part(simpsons_state *state, const char *name);

/* 'size' bytes at 'data': saved, or loaded over them (the size goes in the layout) */
void simpsons_state_bytes(simpsons_state *state, void *data, size_t size);

/* A count of what follows, elements of 'element' bytes: saved, or loaded into 'count' (no larger than what the file
   has left for them); its value is no layout's. Then the elements themselves, simpsons_state_more */
void simpsons_state_count(simpsons_state *state, uint64_t *count, size_t element);
void simpsons_state_more(simpsons_state *state, void *data, size_t size);

/* What a pointer can lead to: 'name' says it of one, as two numbers (false: it is none of this kind's), and 'find'
   gives it back of them (NULL: there is no such place in this run) */
typedef struct
{
	bool (*name)(const void *pointer, uint32_t *which, uint32_t *at);
	void *(*find)(uint32_t which, uint32_t at);
} simpsons_state_place;

/* The pointer at 'slot', visited after the bytes it is in: saved as what it leads to in the first of 'places' that
   names it, and made again from that. One that none of them names fails the save: it would come back as nothing */
void simpsons_state_pointer(simpsons_state *state, void *slot, const simpsons_state_place *places, size_t place_count);

/* Whether the visit is a load (a part then puts back its pointers and what follows from what it loaded) */
bool simpsons_state_loading(const simpsons_state *state);

/* The state each of 'visit''s parts visits, into 'path' (a file of its own, written whole and then put in the old
   one's place) or back from it; 'version' is the game's, 'frame' its frame's number, which
   the file only says */
simpsons_state_result simpsons_state_write(const char *path, uint32_t version, uint64_t frame, void (*visit)(simpsons_state *state));
simpsons_state_result simpsons_state_read(const char *path, uint32_t version, void (*visit)(simpsons_state *state));

#ifdef __cplusplus
}
#endif

#endif
