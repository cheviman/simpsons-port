/**
 *    Name:        program_data.h
 *    Description: the game's data as its C has it: tables and records by name, each with its type, and pointers where one
 *                 leads to another
 *    Version:     0.2.0
 *    Created:     30-12-2026
 *    Modified:    01-01-2027
 *    Author:      Sebastian Toyos
 *
 *    license:BSD-3-Clause
 *    src/table.c says what each table the C reads by name is made of (game_tables) and what the kinds of record are (game_records);
 *    the assets have them by the same names (assets/data, game/data_lists.h).
 */
#ifndef GAME_PROGRAM_DATA_H
#define GAME_PROGRAM_DATA_H

#include "game/data_lists.h"

#include <string.h>

#ifdef __cplusplus
extern "C" {
#endif

/* A number of two bytes in a list of bytes, a text or a script */
static inline uint16_t data_word(const uint8_t *bytes)
{
	uint16_t word;

	memcpy(&word, bytes, sizeof(word));
	return word;
}

extern const game_record game_records[];
extern const size_t game_record_count;
extern const game_table game_tables[];
extern const size_t game_table_count;

/* Every table, from the assets in 'folder', by the rules as they are: a rule may take one from another version's data
   (game/rules.h), which is in versions/SET there. NULL, or what failed */
const char *game_data_load(const char *folder);

/* What a pointer into the data leads to, as two numbers (false: nothing of theirs), the pointer again (NULL: there is no such
   place), and which data they are, in a number: for the save states (runtime/src/game_state.c) */
bool game_data_place(const void *pointer, uint32_t *which, uint32_t *at);
void *game_data_at(uint32_t which, uint32_t at);
uint32_t game_data_sum(void);

/* How many bytes of the data there are from there to the end of the list it is in (0: it is in none) */
size_t game_data_left(const void *pointer);

#ifdef __cplusplus
}
#endif

#endif
