/**
 *    Name:        sound_program.c
 *    Description: the sound's data (src/sound) out of the assets: its instruments and tables, its songs and its samples
 *    Version:     0.4.0
 *    Created:     30-12-2026
 *    Modified:    01-01-2027
 *    Author:      Sebastian Toyos
 *
 *    license:BSD-3-Clause
 */
#include "sound_program.h"

#include "assets_source.h"
#include "game/assets.h"
#include "game/data_lists.h"
#include "music.h"
#include "sound.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define SAMPLE_NUMBERS  256u        /* an instrument says its sample by a byte */
#define NOTE_LENGTH     0x10000u    /* a note lasts what its length lacks to this */

/* A version's sound data: its lists (instruments.txt, tables.txt) and its songs */
typedef struct
{
	data_lists *lists;
	music_songs music;
} sound_data;

static char g_problem[640];

/* What there is of each table, in bytes, and the songs, for the save states */
#define MOST_TABLES 512u

static uint32_t g_table_bytes[MOST_TABLES];
static const music_songs *g_songs;

static void forget(sound_data *data)
{
	data_lists_forget(data->lists);
	music_forget(&data->music);
	data->lists = NULL;
}

static uint16_t kind_named(const char *name)
{
	uint16_t kind = 0;

	while (kind < sound_record_count && strcmp(sound_records[kind].name, name))
		kind++;
	return kind;
}

/* The lists of FOLDER/sound_data and its songs, whose notes are by two of them: whether they are all there. No folder: those of a
   version's ROM set */
static bool read_data(sound_data *data, const char *folder, int version)
{
	uint32_t lengths[256], length_count, transposition_count;
	int32_t transpositions[256];
	const uint16_t *each_length;
	const int16_t *each_transposition;
	const char *problem = NULL;
	music_tables tables;
	char path[1024];
	rom_version rom;

	if (!folder && !assets_source_version(version, &rom))
	{
		snprintf(g_problem, sizeof(g_problem), "the sound's rules need the Japanese version's ROM set (simpsons2pj.zip)");
		return false;
	}
	snprintf(path, sizeof(path), "%s/sound_data", folder ? folder : "");
	data->lists = folder ? data_lists_read(path, sound_records, sound_record_count, &problem)
		: rom_sound_lists(&rom, sound_records, sound_record_count, &problem);
	if (!data->lists)
	{
		snprintf(g_problem, sizeof(g_problem), "%s", problem);
		return false;
	}
	each_length = data_lists_find(data->lists, "note_lengths", kind_named("u16"), &length_count);
	each_transposition = data_lists_find(data->lists, "music_pcm_transpositions", kind_named("s16"), &transposition_count);
	if (!each_length || !each_transposition || length_count > 256 || transposition_count > 256)
	{
		snprintf(g_problem, sizeof(g_problem), "sound_data has no note_lengths or no music_pcm_transpositions");
		return false;
	}
	for (uint32_t index = 0; index < length_count; index++)
		lengths[index] = NOTE_LENGTH - each_length[index];
	for (uint32_t index = 0; index < transposition_count; index++)
		transpositions[index] = each_transposition[index];
	snprintf(path, sizeof(path), "%s/sound_data/music", folder ? folder : "");
	tables = (music_tables){ lengths, length_count, transpositions, transposition_count };
	if ((problem = folder ? music_read(path, &tables, &data->music) : rom_songs(&rom, &tables, &data->music)) != NULL)
	{
		snprintf(g_problem, sizeof(g_problem), "sound_data/music: %s", problem);
		return false;
	}
	return true;
}

/* A table in the C's place for it, with zeros after it up to all the entries it can be asked for. What one version lacks is the
   other's: the whole table, or the entries that the other has after as many */
static bool set_table(const sound_table *table, const data_lists *first, const data_lists *other, bool needed, uint32_t *bytes)
{
	const size_t size = sound_records[table->kind].size;
	uint32_t count = 0, more = 0;
	const uint8_t *own = data_lists_find(first, table->name, table->kind, &count);
	const uint8_t *others = other ? data_lists_find(other, table->name, table->kind, &more) : NULL;
	const uint32_t all = count > more ? count : more;
	uint8_t *copy;

	free((void *)(uintptr_t)*table->data);
	*table->data = NULL;
	*bytes = 0;
	if (!own && !others)
	{
		if (needed)
			snprintf(g_problem, sizeof(g_problem), "the assets have no %s, of the sound's data", table->name);
		return !needed;
	}
	copy = calloc(all > table->entries ? all : table->entries, size);
	if (!copy)
	{
		snprintf(g_problem, sizeof(g_problem), "no memory for the sound's data");
		return false;
	}
	if (own)
		memcpy(copy, own, count * size);
	if (more > count)
		memcpy(copy + count * size, others + count * size, (more - count) * size);
	*table->data = copy;
	*bytes = (uint32_t)((all > table->entries ? all : table->entries) * size);
	return true;
}

/* The songs by their numbers */
static bool set_songs(const music_songs *music)
{
	static struct song loaded[SONGS];

	memset(loaded, 0, sizeof(loaded));
	for (size_t index = 0; index < music->count; index++)
	{
		const music_song *song = &music->song[index];

		for (size_t each = 0; each < song->number_count; each++)
		{
			const unsigned number = song->numbers[each] - (unsigned)FIRST_SONG;

			if (number >= SONGS || loaded[number].data)
			{
				snprintf(g_problem, sizeof(g_problem), "music.txt has a song %02X more", song->numbers[each]);
				return false;
			}
			loaded[number].data = song->data;
			memcpy(loaded[number].tracks, song->tracks, sizeof(loaded[number].tracks));
		}
	}
	for (unsigned number = 0; number < SONGS; number++)
		if (!loaded[number].data)
		{
			snprintf(g_problem, sizeof(g_problem), "music.txt has no song %02X", FIRST_SONG + number);
			return false;
		}
	songs_data = loaded;
	return true;
}

/* The samples by their numbers: one there is not has no levels */
static bool set_samples(void)
{
	static struct sample loaded[SAMPLE_NUMBERS];
	uint32_t count;
	const game_sample *given = game_assets_samples(&count);

	if (count > SAMPLE_NUMBERS)
	{
		snprintf(g_problem, sizeof(g_problem), "the assets have more samples than an instrument can say");
		return false;
	}
	memset(loaded, 0, sizeof(loaded));
	for (uint32_t number = 0; number < count; number++)
	{
		loaded[number].pitch = given[number].pitch;
		loaded[number].levels = given[number].levels;
		loaded[number].count = given[number].count;
	}
	samples_data = loaded;
	return true;
}

const char *sound_program_load(const char *folder, const char *later, bool later_chosen)
{
	static sound_data own, others;
	bool good;

	forget(&own);
	forget(&others);
	if (sound_table_count + later_sound_table_count > MOST_TABLES)
		return "the sound has more tables than there is room for";
	good = read_data(&own, folder, 0) && (!later || read_data(&others, folder ? later : NULL, 1));
	if (good)
	{
		const sound_data *first = later_chosen ? &others : &own, *other = later_chosen ? &own : &others;

		for (size_t index = 0; good && index < sound_table_count; index++)
			good = set_table(&sound_tables[index], first->lists, other->lists, true, &g_table_bytes[index]);
		for (size_t index = 0; good && index < later_sound_table_count; index++)
			good = set_table(&later_sound_tables[index], first->lists, other->lists, false, &g_table_bytes[sound_table_count + index]);
		good = good && set_songs(&first->music) && set_samples();
		g_songs = &first->music;
	}
	/* (the tables are copies; the songs are where they were read) */
	data_lists_forget(own.lists);
	data_lists_forget(others.lists);
	own.lists = others.lists = NULL;
	return good ? NULL : g_problem;
}

/* ---- what a pointer into them leads to, for the save states (runtime/src/game_state.c) ---- */

/* Each thing the sound's pointers can lead to has a number: the tables, then the songs, then the samples; its first byte and how
   many. NULL: there is no such one */
static const uint8_t *numbered(uint32_t which, size_t *bytes)
{
	const uint32_t tables = (uint32_t)(sound_table_count + later_sound_table_count);
	uint32_t count;
	const game_sample *given;

	if (which < tables)
	{
		*bytes = g_table_bytes[which];
		return which < sound_table_count ? *sound_tables[which].data : *later_sound_tables[which - sound_table_count].data;
	}
	which -= tables;
	if (which < g_songs->count)
	{
		*bytes = g_songs->song[which].size;
		return g_songs->song[which].data;
	}
	which -= (uint32_t)g_songs->count;
	given = game_assets_samples(&count);
	if (which >= count)
		return NULL;
	*bytes = given[which].count;
	return (const uint8_t *)given[which].levels;
}

static uint32_t numbers(void)
{
	uint32_t count;

	game_assets_samples(&count);
	return (uint32_t)(sound_table_count + later_sound_table_count + g_songs->count) + count;
}

bool sound_data_place(const void *pointer, uint32_t *which, uint32_t *at)
{
	const uint32_t count = numbers();

	for (uint32_t number = 0; number < count; number++)
	{
		size_t bytes = 0;
		const uintptr_t start = (uintptr_t)numbered(number, &bytes), place = (uintptr_t)pointer;

		if (start && place >= start && place - start <= bytes)
		{
			*which = number;
			*at = (uint32_t)(place - start);
			return true;
		}
	}
	return false;
}

void *sound_data_at(uint32_t which, uint32_t at)
{
	size_t bytes = 0;
	const uint8_t *start = which < numbers() ? numbered(which, &bytes) : NULL;

	return start && at <= bytes ? (void *)(uintptr_t)(start + at) : NULL;
}
