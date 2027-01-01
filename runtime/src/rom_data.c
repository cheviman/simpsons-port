/**
 *    Name:        rom_data.c
 *    Description: the lists of the game's data from the player's ROM set, where its layout says that they are (rom_layout.h)
 *    Version:     0.1.0
 *    Created:     01-01-2027
 *    Modified:    01-01-2027
 *    Author:      Sebastian Toyos
 *
 *    license:BSD-3-Clause
 *    For the players, who have no assets folder: the same lists that tools/extract_assets.py writes as files and data_lists.c reads,
 *    with the same values and the same links (simpsons_assets_check compares the two). The layout has places, sizes and kinds; what is a
 *    number is read from the program, high byte first, and what is an address leads to the list of its kind that is there. What the
 *    extractor does to some lists is done here the same: tools/data_files.py says why.
 */
#include "rom_data.h"

#include "game/data_names.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define WINDOW          0x6000u     /* where the program sees the bank it has chosen */
#define ALWAYS          0x8000u     /* and the last four, always */
#define BANK_BYTES      0x2000u
#define ALWAYS_THERE    0x78000u
#define NO_ADDRESS      0xFFFFu

#define FIRST_OBJECT    0x4A40u     /* the objects in the original's memory, and the bytes of each */
#define OBJECT_BYTES    0x60u
#define NO_OBJECT       0xFFFFu

#define PALETTES        128u
#define COLOURS         16u
#define BLOCK           18u         /* a map's block: its colour, its floor and its tiles */
#define STRIP_ROWS      8u          /* a strip's blocks: 8 by 8 */
#define STRIP_CELLS     64u
#define STRIPS_BEFORE   1u
#define STRIPS_MORE     3u          /* that one and two after */
#define TEXT_CELLS      0x800u

#define EFFECT_COMMAND  0x80u       /* a palette effect's step that is no colour */
#define EFFECT_REPEAT   0x82u
#define PATH_MARK       0xFFFFu
#define CHECKS_A_CORNER 4u          /* the camera's rules come in fours, the first two of which may say a part of the other move */

typedef struct
{
	uint8_t kind, way;
	uint16_t more, game_kind;
	uint32_t first, bytes, count;
	uint8_t *records;
} rom_list;

typedef struct
{
	const rom_layout *layout;
	const uint8_t *program;
	const game_record *records;
	rom_list *lists;
	uint32_t *kind_first;           /* by the layout's kind: its first list, and after the last kind the lists' end */
	uint16_t *kind_of;              /* the game's kind of each of the layout's */
	uint16_t *layout_kind_of;       /* and the other way; kind_count: the layout has none */
	data_lists *made;
} reader;

/* ---- the program ---- */

static uint32_t byte_at(const reader *from, uint32_t place)
{
	return place < ROM_PROGRAM_SIZE ? from->program[place] : 0u;
}

static uint32_t word_at(const reader *from, uint32_t place)
{
	return byte_at(from, place) << 8 | byte_at(from, place + 1);
}

/* Where an address is that is at 'at' in the program and of a bank: false, it is none of its data */
static bool place_of(uint32_t address, uint32_t bank, uint32_t at, uint32_t *place)
{
	if (address >= ALWAYS)
	{
		*place = ALWAYS_THERE + address - ALWAYS;
		return address != NO_ADDRESS;
	}
	if (address < WINDOW || (bank == BANK_OWN && at >= ALWAYS_THERE))
		return false;
	*place = (bank == BANK_OWN ? at / BANK_BYTES : bank) * BANK_BYTES + address - WINDOW;
	return true;
}

/* The record of the game's at a place of the program, of a kind: of the nearest list before it that has it. NULL: there is none */
static const void *record_at(const reader *from, uint16_t game_kind, uint32_t place)
{
	const uint32_t kind = from->layout_kind_of[game_kind];
	uint32_t low, high, first;

	if (kind == from->layout->kind_count)
		return NULL;
	first = low = from->kind_first[kind];
	high = from->kind_first[kind + 1];
	while (low < high)
	{
		const uint32_t middle = (low + high) / 2u;

		if (from->lists[middle].first <= place)
			low = middle + 1;
		else
			high = middle;
	}
	while (low-- > first)
	{
		const rom_list *list = &from->lists[low];
		const uint32_t into = place - list->first, size = from->layout->kinds[kind].size;

		if (into < list->bytes && into % size == 0)
			return list->records + (size_t)(into / size + (list->way == LIST_STRIPS ? STRIPS_BEFORE : 0u)) * from->records[game_kind].size;
		if (into > BANK_BYTES)
			break;
	}
	return NULL;
}

static bool leads_to_none(const reader *from, uint32_t at)
{
	for (uint32_t index = 0; index < from->layout->none_count; index++)
		if (from->layout->none[index] == at)
			return true;
	return false;
}

/* What the address at 'at' leads to, 'past' so many bytes on */
static const void *target(const reader *from, uint16_t game_kind, uint32_t address, uint32_t bank, uint32_t at, int past)
{
	uint32_t place;

	if (address == NO_ADDRESS || !place_of(address, bank, at, &place) || leads_to_none(from, at))
		return NULL;
	return record_at(from, game_kind, (uint32_t)((int32_t)place + past));
}

/* ---- the C's records ---- */

static void put_number(uint8_t *out, uint8_t value, uint32_t number)
{
	if (value == VALUE_U8 || value == VALUE_S8)
		*out = (uint8_t)number;
	else
	{
		const uint16_t both = (uint16_t)number;

		memcpy(out, &both, sizeof(both));
	}
}

static void put_link(uint8_t *out, const void *data)
{
	memcpy(out, &data, sizeof(data));
}

static uint32_t number_bytes(uint8_t value)
{
	return value == VALUE_U8 || value == VALUE_S8 ? 1u : 2u;
}

static uint32_t number_at(const reader *from, uint8_t value, uint32_t place)
{
	return number_bytes(value) == 1u ? byte_at(from, place) : word_at(from, place);
}

static uint32_t object_of(uint32_t word)
{
	return word == NO_OBJECT ? CALLERS_OBJECT : (word - FIRST_OBJECT) / OBJECT_BYTES;
}

/* A record of the program at 'place' as the C has it */
static void put_record(const reader *from, uint8_t *out, uint32_t kind, uint32_t place)
{
	const layout_kind *in_rom = &from->layout->kinds[kind];
	const game_record *record = &from->records[from->kind_of[kind]];

	if (!in_rom->field_count)       /* (numbers) */
	{
		put_number(out, record->fields[0].value, number_at(from, record->fields[0].value, place));
		return;
	}
	for (uint32_t index = 0; index < record->field_count; index++)
	{
		const game_field *field = &record->fields[index];
		const layout_field *source = &from->layout->fields[in_rom->first_field + index];

		for (uint32_t one = 0; one < field->many; one++)
		{
			const uint32_t at = place + source->at;
			uint32_t number = 0;

			switch ((enum layout_from)source->from)
			{
			case FROM_RECORD:
			{
				const uint32_t inside = from->layout_kind_of[field->of];

				put_record(from, out + field->at + (size_t)one * from->records[field->of].size, inside,
					at + one * from->layout->kinds[inside].size);
				continue;
			}
			case FROM_LINK:
			case FROM_WINDOW:
			{
				const uint32_t here = source->from == FROM_LINK ? at + 2u * one : place;
				const uint32_t address = source->from == FROM_LINK ? word_at(from, here) : WINDOW + byte_at(from, at);
				const uint32_t bank = source->bank & BANK_OF_BYTE ? byte_at(from, place + (source->bank & ~BANK_OF_BYTE)) : source->bank;
				const bool there = !source->when || (byte_at(from, place + source->byte) & source->when) == source->value;

				put_link(out + field->at + (size_t)one * sizeof(void *),
					there ? target(from, field->of, address, bank, here, source->past) : NULL);
				continue;
			}
			case FROM_SELF:
				put_link(out + field->at, record_at(from, field->of, place + (uint32_t)source->past));
				continue;
			case FROM_VALUE:
				number = number_at(from, field->value, at + number_bytes(field->value) * one);
				break;
			case FROM_OBJECT:
				number = object_of(word_at(from, at));
				break;
			case FROM_QUARTER:
				number = 4u * byte_at(from, at) / OBJECT_BYTES;
				break;
			case FROM_PALETTE:
				number = word_at(from, at) / (2u * COLOURS) % PALETTES;
				break;
			case FROM_COLOUR:
				number = word_at(from, at) / 2u % COLOURS;
				break;
			case FROM_PALETTES:
				number = (word_at(from, at) + 1u) / (2u * COLOURS);
				break;
			}
			put_number(out + field->at + (size_t)one * number_bytes(field->value), field->value, number);
		}
	}
}

/* A field of a record, by its order in the C: a number, or what it leads to */
static void put_field(const reader *from, uint16_t game_kind, uint8_t *record, uint32_t index, uint32_t number)
{
	const game_field *field = &from->records[game_kind].fields[index];

	put_number(record + field->at, field->value, number);
}

static void put_field_link(const reader *from, uint16_t game_kind, uint8_t *record, uint32_t index, const void *data)
{
	put_link(record + from->records[game_kind].fields[index].at, data);
}

/* ---- the lists that are more than their records ---- */

/* What there is where a map has no strip: the colours of the text layer's tiles, from a cell of it on */
static uint32_t text_cell_at(const reader *from, const rom_list *list, uint32_t place)
{
	const uint32_t word = place / BANK_BYTES == list->first / BANK_BYTES ? word_at(from, place) : 0u;

	return word < TEXT_CELLS ? word : 0u;
}

static void put_strips(const reader *from, const rom_list *list)
{
	const size_t size = from->records[list->game_kind].size;
	const uint16_t cells = from->records[list->game_kind].fields[0].of;
	const uint32_t count = list->bytes / 2u;

	put_field(from, list->game_kind, list->records, 1, text_cell_at(from, list, list->first - 2u));
	for (uint32_t index = 0; index < count; index++)
	{
		const uint32_t at = list->first + 2u * index;

		put_field_link(from, list->game_kind, list->records + (index + STRIPS_BEFORE) * size, 0,
			target(from, cells, word_at(from, at), BANK_OWN, at, 0));
	}
	for (uint32_t index = 0; index < STRIPS_MORE - STRIPS_BEFORE; index++)
		put_field(from, list->game_kind, list->records + (STRIPS_BEFORE + count + index) * size, 1,
			text_cell_at(from, list, list->first + list->bytes + 2u * index));
}

/* A rule's figure is a place, or how much of the other move it takes */
static void put_checks(const reader *from, const rom_list *list)
{
	const size_t size = from->records[list->game_kind].size;

	for (uint32_t index = 0; index < list->count; index++)
	{
		const uint32_t place = list->first + 3u * index, kind = byte_at(from, place);
		const bool follows = index % CHECKS_A_CORNER < 2u && (kind == 3u || kind == 4u);
		uint8_t *record = list->records + index * size;

		put_field(from, list->game_kind, record, 0, kind);
		put_field(from, list->game_kind, record, 1, follows ? 0u : word_at(from, place + 1u));
		put_field(from, list->game_kind, record, 2, follows ? byte_at(from, place + 1u) : 0u);
	}
}

/* A path's steps; and after its end where it goes back to, the path after it and how many times */
static void put_path(const reader *from, const rom_list *list)
{
	const size_t size = from->records[list->game_kind].size;

	for (uint32_t index = 0; index < list->count; index++)
	{
		const uint32_t place = list->first + 2u * index;
		uint8_t *record = list->records + index * size;

		put_field(from, list->game_kind, record, 0, byte_at(from, place));
		put_field(from, list->game_kind, record, 1, byte_at(from, place + 1u));
		if (word_at(from, place) != PATH_MARK)
			continue;
		for (uint32_t way = 1; way <= 2 && index + way < list->count; way++)
			put_field_link(from, list->game_kind, record + way * size, 2,
				target(from, list->game_kind, word_at(from, place + 2u * way), BANK_OWN, place + 2u * way, 0));
		if (index + 3u < list->count)
			put_field(from, list->game_kind, record + 3u * size, 0, byte_at(from, place + 6u));
		index += 3u;
	}
}

/* A palette effect's steps: a colour and where it goes, or a command */
static void put_steps(const reader *from, const rom_list *list)
{
	const size_t size = from->records[list->game_kind].size;

	for (uint32_t index = 0; index < list->count; index++)
	{
		const uint32_t place = list->first + 4u * index, does = byte_at(from, place), word = word_at(from, place);
		uint8_t *record = list->records + index * size;

		if (does & EFFECT_COMMAND)
		{
			put_field(from, list->game_kind, record, 0, does - EFFECT_COMMAND + 1u);
			if (does != EFFECT_REPEAT)
				continue;
			put_field(from, list->game_kind, record, 4, byte_at(from, place + 1u));
			put_field_link(from, list->game_kind, record, 5,
				target(from, list->game_kind, word_at(from, place + 2u), BANK_OWN, place + 2u, 0));
			continue;
		}
		put_field(from, list->game_kind, record, 1, word / (2u * COLOURS) % PALETTES);
		put_field(from, list->game_kind, record, 2, word / 2u % COLOURS);
		put_field(from, list->game_kind, record, 3, word_at(from, place + 2u));
	}
}

/* The bytes that a list of more than bytes gives; out NULL: only how many */
static uint32_t put_mixed(const reader *from, const rom_list *list, uint8_t *out)
{
	const uint8_t *step = from->layout->mixed + list->more;
	uint32_t place = list->first, count = 0;

	while (*step)
	{
		const uint32_t what = *step++;

		if (what < MIXED_WORDS)
		{
			for (uint32_t byte = 0; out && byte < what; byte++)
				out[count + byte] = (uint8_t)byte_at(from, place + byte);
			count += what;
			place += what;
		}
		else if (what < MIXED_NAME)
			for (uint32_t word = what & ~MIXED_WORDS; word; word--, count += 2u, place += 2u)
			{
				if (out)
					put_number(out + count, VALUE_U16, word_at(from, place));
			}
		else if (what == MIXED_NAME)
		{
			if (out)
				put_number(out + count, VALUE_U16, step[0] | (uint32_t)step[1] << 8);
			step += 2;
			count += 2u;
			place += 2u;
		}
		else
		{
			if (what == MIXED_ZEROS)
				count += *step;
			place += *step++;
		}
	}
	return count;
}

static void put_list(const reader *from, const rom_list *list)
{
	const game_record *record = &from->records[list->game_kind];
	const uint32_t size = from->layout->kinds[list->kind].size;

	switch ((enum layout_way)list->way)
	{
	case LIST_MARKED:
		for (uint32_t index = 0; index + 1u < list->count; index++)
			put_record(from, list->records + (size_t)index * record->size, list->kind, list->first + index * size);
		put_field(from, list->game_kind, list->records + (size_t)(list->count - 1u) * record->size, 0,
			byte_at(from, list->first + list->bytes - 1u));
		break;
	case LIST_PLAIN:
		for (uint32_t index = 0; index < list->bytes / size; index++)
			put_record(from, list->records + (size_t)index * record->size, list->kind, list->first + index * size);
		break;
	case LIST_LINKS:
		for (uint32_t index = 0; index < list->count; index++)
			put_link(list->records + (size_t)index * record->size, target(from, record->fields[0].of, word_at(from, list->first + 2u * index),
				list->more, list->first + 2u * index, 0));
		break;
	case LIST_SETS:
		for (uint32_t index = 0; index < list->count; index++)
		{
			const uint32_t at = list->first + 2u * index;
			uint32_t place;
			const void *data = NULL;

			if (place_of(WINDOW + byte_at(from, at + 1u), byte_at(from, at), at, &place))
				data = target(from, record->fields[0].of, word_at(from, place), BANK_OWN, place, 0);
			put_link(list->records + (size_t)index * record->size, data);
		}
		break;
	case LIST_OBJECTS:
		for (uint32_t index = 0; index < list->count; index++)
			put_number(list->records + (size_t)index * record->size, record->fields[0].value,
				object_of(word_at(from, list->first + 2u * index)));
		break;
	case LIST_STRIPS:
		put_strips(from, list);
		break;
	case LIST_CHECKS:
		put_checks(from, list);
		break;
	case LIST_PATH:
		put_path(from, list);
		break;
	case LIST_STEPS:
		put_steps(from, list);
		break;
	case LIST_MIXED:
		put_mixed(from, list, list->records);
		break;
	}
}

static uint32_t count_of(const reader *from, const rom_list *list)
{
	const uint32_t size = from->layout->kinds[list->kind].size;

	switch ((enum layout_way)list->way)
	{
	case LIST_STRIPS:
		return list->bytes / size + STRIPS_MORE;
	case LIST_MARKED:
		return (list->bytes - 1u) / size + 1u;
	case LIST_MIXED:
		return put_mixed(from, list, NULL);
	default:
		return list->bytes / size;
	}
}

/* ---- the maps' edges ---- */

/* Where in the program is what it sees at an address while it reads the bank that 'near' is in */
static uint32_t seen(uint32_t near, uint32_t address)
{
	return address >= ALWAYS ? ALWAYS_THERE + address - ALWAYS : near / BANK_BYTES * BANK_BYTES + address - WINDOW;
}

/* As some scenes begin the camera is a few pixels before their map, and for a frame the game draws the last column of a strip that there is
   not: where the strips' list would have it, the program has no strip. It is seen, so it is here as one: the blocks of that column, and
   those that the scene does not have after the scene's. 'blocks' NULL: only how many blocks each list has of more, in 'more' */
static bool put_edge(const reader *from, const layout_edge *edge, uint32_t *more, bool put, uint16_t u16_kind)
{
	const rom_list *strips = &from->lists[edge->strips], *blocks = &from->lists[edge->blocks];
	const uint32_t before = word_at(from, strips->first - 2u);
	const uint32_t own = blocks->bytes / BLOCK - edge->first / BLOCK;
	uint8_t *cells = put ? data_lists_add(from->made, u16_kind, STRIP_CELLS) : NULL;

	if (put && !cells)
		return false;
	for (uint32_t row = 0; row < STRIP_ROWS; row++)
	{
		const uint32_t address = before + 2u * (STRIP_ROWS * row + STRIP_ROWS - 1u);
		uint32_t number = word_at(from, seen(strips->first, address)) & 0x3FFu;

		if (number >= own)
		{
			const uint32_t at = WINDOW + (blocks->first + edge->first) % BANK_BYTES + BLOCK * number;

			for (uint32_t byte = 0; put && byte < BLOCK; byte++)
				blocks->records[blocks->bytes + BLOCK * more[edge->blocks] + byte] = (uint8_t)byte_at(from, seen(blocks->first, at + byte));
			number = own + more[edge->blocks]++;
		}
		if (put)
			put_number(cells + sizeof(uint16_t) * (STRIP_ROWS * row + STRIP_ROWS - 1u), VALUE_U16, number);
	}
	if (put)
	{
		put_field_link(from, strips->game_kind, strips->records, 0, cells);
		put_field(from, strips->game_kind, strips->records, 1, 0);
	}
	return true;
}

/* ---- all of them ---- */

static bool find_kinds(reader *from, size_t record_count, const char **problem)
{
	static char missing[120];

	for (size_t number = 0; number < record_count; number++)
		from->layout_kind_of[number] = (uint16_t)from->layout->kind_count;
	for (uint32_t kind = 0; kind < from->layout->kind_count; kind++)
	{
		size_t number = 0;

		while (number < record_count && strcmp(from->records[number].name, from->layout->kinds[kind].name))
			number++;
		if (number == record_count
			|| (from->layout->kinds[kind].field_count && from->layout->kinds[kind].field_count != from->records[number].field_count))
		{
			snprintf(missing, sizeof(missing), "the layout's %s is not what the game has by that name", from->layout->kinds[kind].name);
			*problem = missing;
			return false;
		}
		from->kind_of[kind] = (uint16_t)number;
		from->layout_kind_of[number] = (uint16_t)kind;
	}
	return true;
}

static void find_places(reader *from)
{
	uint32_t list = 0, kind = 0;

	for (uint32_t index = 0; index < from->layout->run_count; index++)
	{
		const layout_run *run = &from->layout->runs[index];
		uint32_t first = run->first;

		while (kind <= run->kind)
			from->kind_first[kind++] = list;
		for (uint32_t one = 0; one < run->count; one++, list++)
		{
			from->lists[list] = (rom_list){ .kind = run->kind, .way = run->way, .more = run->more, .game_kind = from->kind_of[run->kind],
				.first = first, .bytes = from->layout->sizes[run->sizes + one] };
			first += from->lists[list].bytes;
		}
	}
	while (kind <= from->layout->kind_count)
		from->kind_first[kind++] = list;
}

static bool make_lists(reader *from, uint32_t *more, const char **problem)
{
	const rom_layout *layout = from->layout;

	find_places(from);
	for (uint32_t index = 0; index < layout->edge_count; index++)
		put_edge(from, &layout->edges[index], more, false, 0);
	for (uint32_t index = 0; index < layout->list_count; index++)
	{
		rom_list *list = &from->lists[index];

		list->count = count_of(from, list);
		if (!(list->records = data_lists_add(from->made, list->game_kind, list->count + BLOCK * more[index])))
			return false;
		more[index] = 0;
	}
	for (uint32_t index = 0; index < layout->list_count; index++)
		put_list(from, &from->lists[index]);
	for (uint32_t index = 0; index < layout->edge_count; index++)
	{
		const layout_edge *edge = &layout->edges[index];

		if (!put_edge(from, edge, more, true, from->records[from->lists[edge->strips].game_kind].fields[0].of))
			return false;
	}
	for (uint32_t index = 0; index < layout->name_count; index++)
		data_lists_name(from->made, layout->names[index].list, layout->names[index].name);
	return data_lists_ready(from->made, problem);
}

data_lists *rom_data_lists(const rom_version *rom, const game_record *records, size_t record_count, const char **problem)
{
	const rom_layout *layout = rom->layout;
	reader from = { .layout = layout, .program = rom->program, .records = records };
	uint32_t *more = calloc(layout->list_count, sizeof(uint32_t));
	bool made = false;

	*problem = "no memory for the game's data";
	from.lists = calloc(layout->list_count, sizeof(rom_list));
	from.kind_first = calloc(layout->kind_count + 1u, sizeof(uint32_t));
	from.kind_of = calloc(layout->kind_count, sizeof(uint16_t));
	from.layout_kind_of = calloc(record_count, sizeof(uint16_t));
	from.made = data_lists_new(records, record_count);
	if (more && from.lists && from.kind_first && from.kind_of && from.layout_kind_of && from.made)
		made = find_kinds(&from, record_count, problem) && make_lists(&from, more, problem);
	free(more);
	free(from.lists);
	free(from.kind_first);
	free(from.kind_of);
	free(from.layout_kind_of);
	if (made)
		return from.made;
	data_lists_forget(from.made);
	return NULL;
}
