/**
 *    Name:        data_lists.h
 *    Description: the game's data files: lists of values by name, as the C's own records
 *    Version:     0.1.0
 *    Created:     01-01-2027
 *    Modified:    01-01-2027
 *    Author:      Sebastian Toyos
 *
 *    license:BSD-3-Clause
 *    A folder of data (assets/data, assets/sound_data) has files of text, each with lists: a list's name, what it is a list of, and
 *    its values, written as values. A record's are by the names of its fields, and what leads to another list is that list's name.
 *    The program says what it reads by name (game_table) and what its records are made of (game_record: src/table.c and
 *    src/sound/tables.c), and here each list is put where the C has it. The format is at the top of runtime/src/data_lists.c.
 */
#ifndef GAME_DATA_LISTS_H
#define GAME_DATA_LISTS_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* ---- what the C reads ---- */

/* What a field is: a number, by its size and its sign; a pointer to a list; or a record of its own */
enum data_value
{
	VALUE_U8,
	VALUE_S8,
	VALUE_U16,
	VALUE_S16,
	VALUE_LINK,
	VALUE_RECORD
};

/* A field of a record: its name in the files, where the C has it, what it is and how many of them one after another; and the kind
   of what it leads to, or of the record that it is */
typedef struct
{
	const char *name;
	uint16_t at;
	uint8_t value, many;
	uint16_t of;
} game_field;

/* A kind of record: what the files call it, its size in the C and its fields. One with no name for its only field is a list of
   numbers, or of the names of other lists */
typedef struct
{
	const char *name;
	uint16_t size;
	const game_field *fields;
	uint16_t field_count;
} game_record;

/* A list that the C reads by its name, where it has it, and of what kind it is */
typedef struct
{
	const char *name;
	const void **data;
	uint16_t kind;
} game_table;

/* ---- the files ---- */

typedef struct data_lists data_lists;

/* The lists of the files that FOLDER/data.txt names, of the kinds given. NULL: they cannot be read, and '*problem' says why */
data_lists *data_lists_read(const char *folder, const game_record *records, size_t record_count, const char **problem);

void data_lists_forget(data_lists *lists);

/* The same made without files (runtime/src/rom_data.c): none; one more, of a kind, its records all zeros, which stay where they are (NULL:
   no memory); the name of the list of a number, in the order they were added; and once all have been, whether they can be asked for */
data_lists *data_lists_new(const game_record *records, size_t record_count);
void *data_lists_add(data_lists *lists, uint16_t kind, uint32_t count);
void data_lists_name(data_lists *lists, uint32_t number, const char *name);
bool data_lists_ready(data_lists *lists, const char **problem);

/* A list by its name, and how many records it has ('count' may be NULL). NULL: there is none of that name and kind */
const void *data_lists_find(const data_lists *lists, const char *name, uint16_t kind, uint32_t *count);

/* What a pointer into a list leads to, as its number among them and the bytes into it (false: none of them has it), the
   pointer again (NULL: there is no such place), and the lists' names and sizes in a number, FNV-1a from 'sum' on: for the
   save states */
bool data_lists_place(const data_lists *lists, const void *pointer, uint32_t *number, uint32_t *at);
void *data_lists_at(const data_lists *lists, uint32_t number, uint32_t at);
/* How many bytes of records there are from there to its list's end (0: in none) */
size_t data_lists_left(const data_lists *lists, const void *pointer);
uint32_t data_lists_sum(const data_lists *lists, uint32_t sum);

#ifdef __cplusplus
}
#endif

#endif
