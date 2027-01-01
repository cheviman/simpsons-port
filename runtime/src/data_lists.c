/**
 *    Name:        data_lists.c
 *    Description: the game's data files: lists of values by name, as the C's own records (game/data_lists.h)
 *    Version:     0.1.0
 *    Created:     01-01-2027
 *    Modified:    01-01-2027
 *    Author:      Sebastian Toyos
 *
 *    license:BSD-3-Clause
 *    data.txt has the names of the folder's files, one a line. A file, words with spaces between:
 *
 *      # ...                            a comment
 *      record KIND FIELD...             the fields of a kind of record, in the order this file gives their values
 *      operation NAME NUMBER TYPE...    an operation of this file's scripts: its number, and what it takes (u8 s8 u16 s16)
 *      [NAME] KIND                      a list: its name and what it is of: u8, s8, u16, s16, a kind of record, or "list of KIND", the
 *                                       names of other lists. Its values follow, in as many lines as they are:
 *        12  -3  0x1F                   a number
 *        #RRGGBB  #RRGGBB+              a colour, 5 bits a component; '+': with the bit over them
 *        NAME  NAME+N  -                another list, that list from its record N on, or none
 *        callers  stage_cue             an object that is the caller's, a variable of the game's (game/data_names.h)
 *      and in a list of u8:
 *        "TEXT"                         its characters, \xNN any one
 *        cell N  word N                 a number of two bytes
 *        NAME VALUE...                  an operation of the file's, at the start of a line: its number and what it takes
 *
 *    A field of several values, or that is a record of its own, takes them all one after another. A list may name one that comes later.
 */
#include "game/data_lists.h"

#include "asset_text.h"
#include "game/data_names.h"

#include <stdarg.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MOST_FIELDS     32
#define MOST_OPERATIONS 64
#define MOST_TAKEN      8
#define BLOCK_BYTES     0x40000u
#ifndef ROOM_BETWEEN
#define ROOM_BETWEEN    64u                 /* zeros after each list */
#endif

typedef struct
{
	const char *name;
	uint16_t kind;
	uint32_t count;
	uint8_t *records;
} list;

/* A pointer of a list's that is still a name: whose it is, where in it, and the kind that it has to lead to */
typedef struct
{
	uint32_t list, at;
	const char *name;
	uint16_t kind;
} link;

struct data_lists
{
	const game_record *records;
	size_t record_count;
	list *lists;
	size_t count, room;
	uint32_t *places;                       /* the lists by their names: a number more than each one's, 0 none */
	size_t place_count;
	link *links;
	size_t link_count, link_room;
	void **kept;                            /* the files' texts, which the names are in, and what the lists are in */
	size_t kept_count, kept_room;
	uint8_t *block;
	size_t block_left;
};

typedef struct
{
	const char *name;
	uint8_t number, count;
	uint8_t takes[MOST_TAKEN];              /* data_value */
} operation;

/* A file as it is read */
typedef struct
{
	data_lists *all;
	const char *file;
	char *cursor, *line;
	bool line_starts;                       /* the last word was the first of its line */
	uint8_t (*orders)[MOST_FIELDS];         /* by kind: the numbers of its fields, in the file's order */
	bool *ordered;
	operation operations[MOST_OPERATIONS];
	size_t operation_count;
	const char *name;                       /* the list's that is being read */
	uint8_t *values;                        /* and what there is of it */
	size_t used, room;
} reader;

static char g_problem[320];

static bool fail(const char *format, ...)
{
	va_list arguments;

	va_start(arguments, format);
	vsnprintf(g_problem, sizeof(g_problem), format, arguments);
	va_end(arguments);
	return false;
}

static bool no_memory(void)
{
	return fail("no memory for the game's data");
}

/* A list with room for one more of 'size' bytes each; NULL: no memory, and the old one is still there */
static void *with_room(void *old, size_t count, size_t *room, size_t size)
{
	void *grown;

	if (count < *room)
		return old;
	if ((grown = realloc(old, (*room * 2 + 64) * size)) != NULL)
		*room = *room * 2 + 64;
	return grown;
}

static bool keep(data_lists *all, void *memory)
{
	void **grown = memory ? with_room(all->kept, all->kept_count, &all->kept_room, sizeof(void *)) : NULL;

	if (!grown)
	{
		free(memory);
		return no_memory();
	}
	all->kept = grown;
	all->kept[all->kept_count++] = memory;
	return true;
}

/* ---- the lists by their names ---- */

static size_t hash_of(const char *name, size_t length)
{
	size_t hash = 2166136261u;

	while (length--)
		hash = (hash ^ (uint8_t)*name++) * 16777619u;
	return hash;
}

static const list *list_named(const data_lists *all, const char *name, size_t length)
{
	if (!all->place_count)
		return NULL;
	for (size_t place = hash_of(name, length);; place++)
	{
		const uint32_t number = all->places[place % all->place_count];
		const list *found = &all->lists[number - 1u];

		if (!number)
			return NULL;
		if (!strncmp(found->name, name, length) && !found->name[length])
			return found;
	}
}

static bool put_in_places(data_lists *all)
{
	all->place_count = all->count * 2 + 1;
	if (!(all->places = calloc(all->place_count, sizeof(uint32_t))))
		return no_memory();
	for (size_t number = 0; number < all->count; number++)
	{
		const char *name = all->lists[number].name;
		const size_t length = strlen(name);
		size_t place = hash_of(name, length);

		if (!length)                            /* (one that only others lead to) */
			continue;
		if (list_named(all, name, length))
			return fail("the data has %s twice", name);
		while (all->places[place % all->place_count])
			place++;
		all->places[place % all->place_count] = (uint32_t)number + 1u;
	}
	return true;
}

/* ---- the words of a file ---- */

/* Where the list being read is, for what is wrong in it */
static bool wrong(const reader *from, const char *what, const char *word)
{
	return fail("%s.txt, %s: %s %s", from->file, from->name ? from->name : "before its lists", what, word);
}

/* The next word of a list; NULL: the next list starts, or the file ends */
static char *next_word(reader *from)
{
	char *word;

	while (!(word = next_token(&from->line)))
	{
		if (!*from->cursor || *from->cursor == '[')
			return NULL;
		from->line = next_line(&from->cursor);
		if (from->line[0] == '#' && from->line[1] == ' ')
			from->line += strlen(from->line);
		from->line_starts = true;
	}
	return word;
}

static bool is_number(const char *word, int32_t *value)
{
	const bool minus = *word == '-';
	char *end;

	word += minus;
	if (*word < '0' || *word > '9')
		return false;
	*value = (int32_t)strtoul(word, &end, word[0] == '0' && word[1] == 'x' ? 16 : 10);
	if (minus)
		*value = -*value;
	return !*end;
}

/* #RRGGBB, '+' with the bit over the components, as the game has a colour: blue, green and red, 5 bits each */
static bool is_colour(const char *word, int32_t *value)
{
	uint32_t colour;
	char digits[7] = "";

	if (*word != '#' || strlen(word) < 7 || (word[7] && strcmp(word + 7, "+")))
		return false;
	memcpy(digits, word + 1, 6);
	if (!hex_number(digits, &colour))
		return false;
	*value = (int32_t)((colour >> 19 & 0x1F) | (colour >> 11 & 0x1F) << 5 | (colour >> 3 & 0x1F) << 10 | (word[7] ? 0x8000u : 0u));
	return true;
}

/* The number the game has for what the data name: the caller's object, a variable, or a field of an object's, objects[N].FIELD */
static bool is_name(const char *word, int32_t *value)
{
	static const char *const VARIABLES[DATA_NAMES] = {
		NULL, "stage_kept_object", "stage_kept_object_2", "police_car_part_1", "players_all_idle", "stage_8_door_order", "boss_beaten",
		"stage_cue", "stage_cue_timer", "profile_typed", "profile_alias_typed", "test_menu_cursor", "test_options_cursor",
		"test_check_cursor", "test_cursor", "test_music_number", "test_sound_number" };
	static const char *const FIELDS[DATA_FIELD_NAMES] = {
		"flags", "animation", "attributes", "y", "y_speed", "z", "children[0]", "children[1]" };
	char *end;
	unsigned long object;

	if (!strcmp(word, "callers"))
	{
		*value = CALLERS_OBJECT;
		return true;
	}
	for (int32_t name = NAME_NONE + 1; name < DATA_NAMES; name++)
		if (!strcmp(word, VARIABLES[name]))
		{
			*value = name;
			return true;
		}
	if (strncmp(word, "objects[", 8))
		return false;
	object = strtoul(word + 8, &end, 10);
	if (object >= GAME_OBJECTS || strncmp(end, "].", 2))
		return false;
	for (int32_t field = 0; field < DATA_FIELD_NAMES; field++)
		if (!strcmp(end + 2, FIELDS[field]))
		{
			*value = (int32_t)NAME_OF_FIELD((uint32_t)object, (uint32_t)field);
			return true;
		}
	return false;
}

/* ---- the values ---- */

static size_t bytes_of(const data_lists *all, const game_field *field)
{
	switch (field->value)
	{
	case VALUE_U8:
	case VALUE_S8:
		return 1;
	case VALUE_U16:
	case VALUE_S16:
		return 2;
	case VALUE_LINK:
		return sizeof(const void *);
	default:
		return all->records[field->of].size;
	}
}

/* Room for so many bytes more of the list, zeros: false, no memory */
static bool make_room(reader *from, size_t bytes)
{
	if (from->used + bytes > from->room)
	{
		const size_t room = (from->used + bytes) * 2;
		uint8_t *grown = realloc(from->values, room);

		if (!grown)
			return no_memory();
		from->values = grown;
		from->room = room;
	}
	memset(from->values + from->used, 0, bytes);
	return true;
}

static bool put_number(const reader *from, size_t at, uint8_t value, const char *word)
{
	const bool byte = value == VALUE_U8 || value == VALUE_S8;
	int32_t number;

	if (!is_number(word, &number) && (byte || (!is_colour(word, &number) && !is_name(word, &number))))
		return wrong(from, "no number is", word);
	if (number < (byte ? -0x80 : -0x8000) || number > (byte ? 0xFF : 0xFFFF))
		return wrong(from, byte ? "no byte is" : "no number of two bytes is", word);
	if (byte)
		from->values[at] = (uint8_t)number;
	else
	{
		const uint16_t both = (uint16_t)number;

		memcpy(from->values + at, &both, sizeof(both));
	}
	return true;
}

static bool put_link(reader *from, size_t at, uint16_t kind, const char *word)
{
	data_lists *all = from->all;
	link *grown;

	if (!strcmp(word, "-"))
		return true;
	if (!(grown = with_room(all->links, all->link_count, &all->link_room, sizeof(link))))
		return no_memory();
	all->links = grown;
	all->links[all->link_count++] = (link){ (uint32_t)all->count, (uint32_t)at, word, kind };
	return true;
}

/* A record of a kind, whose first word is 'word' */
static bool put_record(reader *from, size_t at, uint16_t kind, char *word)
{
	const game_record *record = &from->all->records[kind];

	if (record->fields[0].name[0] && !from->ordered[kind])
		return wrong(from, "the file does not say the fields of", record->name);
	for (size_t number = 0; number < record->field_count; number++)
	{
		const game_field *field = &record->fields[from->orders[kind][number]];
		const size_t bytes = bytes_of(from->all, field);

		for (size_t one = 0; one < field->many; one++)
		{
			const size_t place = at + field->at + bytes * one;

			if (!word && !(word = next_word(from)))
				return wrong(from, "its last record is not whole, a", record->name);
			if (field->value == VALUE_RECORD ? !put_record(from, place, field->of, word)
				: field->value == VALUE_LINK ? !put_link(from, place, field->of, word) : !put_number(from, place, field->value, word))
				return false;
			word = NULL;
		}
	}
	return true;
}

static bool add_number(reader *from, uint8_t value, const char *word)
{
	const size_t bytes = value == VALUE_U8 || value == VALUE_S8 ? 1 : 2;

	if (!word)
		return wrong(from, "a line ends before its last", "number");
	if (!make_room(from, bytes) || !put_number(from, from->used, value, word))
		return false;
	from->used += bytes;
	return true;
}

/* The characters of a text between quotes */
static bool add_text(reader *from, const char *word)
{
	const char *at = word + 1;

	while (*at && *at != '"')
	{
		uint32_t character = (uint8_t)*at++;

		if (character == '\\')
		{
			char digits[3] = "";

			if (*at != 'x' || !hex_char(at[1]) || !hex_char(at[2]))
				return wrong(from, "no text is", word);
			memcpy(digits, at + 1, 2);
			hex_number(digits, &character);
			at += 3;
		}
		if (!make_room(from, 1))
			return false;
		from->values[from->used++] = (uint8_t)character;
	}
	return strcmp(at, "\"") ? wrong(from, "no text is", word) : true;
}

/* What a word of a list of bytes gives */
static bool add_bytes(reader *from, char *word)
{
	if (from->line_starts)
		for (size_t index = 0; index < from->operation_count; index++)
		{
			const operation *one = &from->operations[index];

			if (strcmp(one->name, word))
				continue;
			if (!make_room(from, 1))
				return false;
			from->values[from->used++] = one->number;
			for (size_t taken = 0; taken < one->count; taken++)
				if (!add_number(from, one->takes[taken], next_token(&from->line)))
					return false;
			return true;
		}
	if (*word == '"')
		return add_text(from, word);
	if (!strcmp(word, "cell") || !strcmp(word, "word"))
		return add_number(from, VALUE_U16, next_token(&from->line));
	return add_number(from, *word == '-' || (*word >= '0' && *word <= '9') ? VALUE_U8 : VALUE_U16, word);
}

/* ---- the files ---- */

static bool kind_named(const data_lists *all, const char *name, uint16_t *kind)
{
	for (size_t number = 0; number < all->record_count; number++)
		if (!strcmp(all->records[number].name, name))
		{
			*kind = (uint16_t)number;
			return true;
		}
	return false;
}

/* record KIND FIELD... */
static bool read_order(reader *from, char *line)
{
	const char *name = next_token(&line);
	const game_record *record;
	uint32_t there = 0;
	size_t number = 0;
	uint16_t kind;

	if (!name || !kind_named(from->all, name, &kind))
		return wrong(from, "the game has no record", name ? name : "with no name");
	record = &from->all->records[kind];
	for (const char *field; (field = next_token(&line)) != NULL; number++)
	{
		size_t which = 0;

		while (which < record->field_count && strcmp(record->fields[which].name, field))
			which++;
		if (which == record->field_count || number == record->field_count || there >> which & 1)
			return wrong(from, record->name, field);
		there |= 1u << which;
		from->orders[kind][number] = (uint8_t)which;
	}
	if (number != record->field_count)
		return wrong(from, "not all its fields are there, of", record->name);
	from->ordered[kind] = true;
	return true;
}

/* operation NAME NUMBER TYPE... */
static bool read_operation(reader *from, char *line)
{
	static const char *const TYPES[] = { "u8", "s8", "u16", "s16" };
	operation *one = &from->operations[from->operation_count];
	const char *number, *type;
	int32_t value;

	if (from->operation_count == MOST_OPERATIONS)
		return wrong(from, "too many", "operations");
	memset(one, 0, sizeof(*one));
	if (!(one->name = next_token(&line)) || !(number = next_token(&line)) || !is_number(number, &value) || value < 0 || value > 0xFF)
		return wrong(from, "an operation with no", "number");
	one->number = (uint8_t)value;
	while ((type = next_token(&line)) != NULL)
	{
		uint8_t which = 0;

		while (which < 4 && strcmp(TYPES[which], type))
			which++;
		if (which == 4 || one->count == MOST_TAKEN)
			return wrong(from, one->name, type);
		one->takes[one->count++] = which;
	}
	from->operation_count++;
	return true;
}

/* One list more: its records, all zeros, with zeros after them too. NULL: no memory */
void *data_lists_add(data_lists *all, uint16_t kind, uint32_t count)
{
	const size_t taken = ((size_t)count * all->records[kind].size + ROOM_BETWEEN + 15u) / 16u * 16u;
	list *grown = with_room(all->lists, all->count, &all->room, sizeof(list));
	uint8_t *records;

	if (!grown)
	{
		no_memory();
		return NULL;
	}
	all->lists = grown;
	if (taken > all->block_left)
	{
		const size_t bytes = taken > BLOCK_BYTES ? taken : BLOCK_BYTES;

		if (!keep(all, all->block = calloc(bytes, 1)))
			return NULL;
		all->block_left = bytes;
	}
	records = all->block;
	all->lists[all->count++] = (list){ "", kind, count, records };
	all->block += taken;
	all->block_left -= taken;
	return records;
}

/* The list being read as it is from now on */
static bool keep_list(reader *from, uint16_t kind)
{
	data_lists *all = from->all;
	void *records = data_lists_add(all, kind, (uint32_t)(from->used / all->records[kind].size));

	if (!records)
		return false;
	memcpy(records, from->values, from->used);
	all->lists[all->count - 1].name = from->name;
	return true;
}

/* [NAME] KIND, and its values */
static bool read_list(reader *from, char *line)
{
	char *end = strchr(line, ']'), *word;
	const game_record *record;
	uint16_t kind;

	from->name = line + 1;
	if (!end || end[1] != ' ')
		return wrong(from, "no list starts so", line);
	*end = 0;
	if (!kind_named(from->all, end + 2, &kind))
		return wrong(from, "the game has no records that are", end + 2);
	record = &from->all->records[kind];
	from->used = 0;
	from->line = end + 2 + strlen(end + 2);
	while (from->line_starts = false, (word = next_word(from)) != NULL)
		if (!record->fields[0].name[0] && record->fields[0].value == VALUE_U8)
		{
			if (!add_bytes(from, word))
				return false;
		}
		else if (!make_room(from, record->size) || !put_record(from, from->used, kind, word))
			return false;
		else
			from->used += record->size;
	return make_room(from, 0) && keep_list(from, kind);
}

static bool read_data_file(reader *from, const char *folder, const char *name)
{
	char path[1024], *line;

	snprintf(path, sizeof(path), "%s/%s.txt", folder, name);
	from->file = name;
	from->name = NULL;
	from->operation_count = 0;
	memset(from->ordered, 0, from->all->record_count * sizeof(bool));
	memset(from->orders, 0, from->all->record_count * sizeof(from->orders[0]));
	if (!(from->cursor = read_file(path, NULL)))
		return fail("the assets have no %s", path);
	if (!keep(from->all, from->cursor))
		return false;
	while ((line = next_line(&from->cursor)) != NULL)
	{
		bool read = true;

		if (*line == '[')
			read = read_list(from, line);
		else if (!strncmp(line, "record ", 7))
			read = read_order(from, line + 7);
		else if (!strncmp(line, "operation ", 10))
			read = read_operation(from, line + 10);
		else if (*line != '#' && !blank(line))
			read = wrong(from, "no line of the data is", line);
		if (!read)
			return false;
	}
	return true;
}

/* Every pointer that is still a name */
static bool follow_links(data_lists *all)
{
	for (size_t number = 0; number < all->link_count; number++)
	{
		const link *one = &all->links[number];
		const size_t length = strcspn(one->name, "+");
		const list *to = list_named(all, one->name, length);
		int32_t record = 0;
		const void *data;

		if (!to || to->kind != one->kind)
			return fail("%s leads to %s, which is no list of %s", all->lists[one->list].name, one->name, all->records[one->kind].name);
		if (one->name[length] && (!is_number(one->name + length + 1, &record) || record < 0 || (uint32_t)record >= to->count))
			return fail("%s leads to %s, which has %u records", all->lists[one->list].name, one->name, (unsigned)to->count);
		data = to->records + (size_t)record * all->records[to->kind].size;
		memcpy(all->lists[one->list].records + one->at, &data, sizeof(data));
	}
	free(all->links);
	all->links = NULL;
	return true;
}

static bool read_data_files(reader *from, const char *folder)
{
	char path[1024], *cursor, *name;

	snprintf(path, sizeof(path), "%s/data.txt", folder);
	if (!(cursor = read_file(path, NULL)))
		return fail("the assets have no %s", path);
	if (!keep(from->all, cursor))
		return false;
	while ((name = next_token(&cursor)) != NULL)
		if (!read_data_file(from, folder, name))
			return false;
	return put_in_places(from->all) && follow_links(from->all);
}

data_lists *data_lists_read(const char *folder, const game_record *records, size_t record_count, const char **problem)
{
	data_lists *all = calloc(1, sizeof(data_lists));
	reader from = { .all = all };
	bool read = false;

	*problem = g_problem;
	from.ordered = calloc(record_count, sizeof(bool));
	from.orders = calloc(record_count, sizeof(from.orders[0]));
	if (all && from.ordered && from.orders)
	{
		all->records = records;
		all->record_count = record_count;
		read = read_data_files(&from, folder);
	}
	else
		no_memory();
	free(from.ordered);
	free(from.orders);
	free(from.values);
	if (read)
		return all;
	data_lists_forget(all);
	return NULL;
}

/* ---- the same made by a program, a list at a time ---- */

data_lists *data_lists_new(const game_record *records, size_t record_count)
{
	data_lists *all = calloc(1, sizeof(data_lists));

	if (all)
	{
		all->records = records;
		all->record_count = record_count;
	}
	return all;
}

void data_lists_name(data_lists *lists, uint32_t number, const char *name)
{
	if (number < lists->count)
		lists->lists[number].name = name;
}

bool data_lists_ready(data_lists *lists, const char **problem)
{
	*problem = g_problem;
	return put_in_places(lists);
}

void data_lists_forget(data_lists *lists)
{
	if (!lists)
		return;
	for (size_t index = 0; index < lists->kept_count; index++)
		free(lists->kept[index]);
	free(lists->kept);
	free(lists->links);
	free(lists->places);
	free(lists->lists);
	free(lists);
}

const void *data_lists_find(const data_lists *lists, const char *name, uint16_t kind, uint32_t *count)
{
	const list *found = list_named(lists, name, strlen(name));

	if (!found || found->kind != kind)
		return NULL;
	if (count)
		*count = found->count;
	return found->records;
}

/* ---- what a pointer into them leads to, for the save states (runtime/src/game_state.c) ---- */

bool data_lists_place(const data_lists *lists, const void *pointer, uint32_t *number, uint32_t *at)
{
	const uintptr_t place = (uintptr_t)pointer;

	for (size_t index = 0; index < lists->count; index++)
	{
		const list *one = &lists->lists[index];
		const uintptr_t start = (uintptr_t)one->records;

		/* (a list read to its end is left at the zeros after it) */
		if (place >= start && place - start < (size_t)one->count * lists->records[one->kind].size + ROOM_BETWEEN)
		{
			*number = (uint32_t)index;
			*at = (uint32_t)(place - start);
			return true;
		}
	}
	return false;
}

void *data_lists_at(const data_lists *lists, uint32_t number, uint32_t at)
{
	if (number >= lists->count || at >= (size_t)lists->lists[number].count * lists->records[lists->lists[number].kind].size + ROOM_BETWEEN)
		return NULL;
	return lists->lists[number].records + at;
}

size_t data_lists_left(const data_lists *lists, const void *pointer)
{
	uint32_t number, at;
	size_t size;

	if (!data_lists_place(lists, pointer, &number, &at))
		return 0;
	size = (size_t)lists->lists[number].count * lists->records[lists->lists[number].kind].size;
	return at < size ? size - at : 0;
}

uint32_t data_lists_sum(const data_lists *lists, uint32_t sum)
{
	for (size_t index = 0; index < lists->count; index++)
	{
		for (const char *name = lists->lists[index].name; *name; name++)
			sum = (sum ^ (uint8_t)*name) * 16777619u;
		for (uint32_t count = lists->lists[index].count, byte = 0; byte < 4; byte++, count >>= 8)
			sum = (sum ^ (count & 0xFFu)) * 16777619u;
	}
	return sum;
}
