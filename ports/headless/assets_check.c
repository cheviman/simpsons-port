/**
 *    Name:        assets_check.c
 *    Description: checks that what the game makes from the player's ROM set, and from its pack, is what the assets folder has, value by value
 *    Version:     0.2.0
 *    Created:     13-11-2026
 *    Modified:    01-01-2027
 *    Author:      Sebastian Toyos
 *
 *    license:BSD-3-Clause
 *    Usage: simpsons_assets_check ASSETS ROM [PACK]
 *    ASSETS: the folder that tools/extract_assets.py writes, with its versions/simpsons2p and versions/simpsons2pj. ROM: the ROM set, with the
 *    Japanese one. PACK: a pack to read too (one of an older version of the port, with no Japanese set); without it, the one that is written
 *    beside the program and read again.
 *    The lists are compared from each table that the C reads by name on (of the later versions, those that a rule takes: game/rules.h): as
 *    many records, with the same numbers, and whose links lead to the same record of lists that are the same; each list of one side is one of
 *    the other, and the folder has none that is not come to. The tables of version 1 (simpsons2p) that the game of four seats takes
 *    are compared with the Japanese set's too, which is where the players' game has them from. A song's tracks are compared command by command, as each has them in an order of its
 *    own.
 */
#include "game/assets.h"
#include "game/data_lists.h"
#include "game/pictures.h"
#include "game/program_data.h"
#include "game/rules.h"

#include "assets_source.h"
#include "rom_data.h"
#include "sound.h"
#undef samples

#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define NO_LIST 0xFFFFFFFFu

static int g_differences;

static void differs(const char *what, const char *name, unsigned number)
{
	if (g_differences++ < 20)
		fprintf(stderr, "%s: %s, %u\n", what, name, number);
}

/* ---- the lists ---- */

typedef struct
{
	const char *what;
	const game_record *records;
	const data_lists *folder, *rom;
	uint32_t *same;                 /* by a list of the folder's: the ROM's that is the same one, and one more */
	uint32_t *waiting;              /* a list of the folder's, and its kind */
	size_t count, room;
	size_t lists, values;
} comparison;

/* Notes that two pointers have to lead to the same: the records of the folder's list, if it is the first time, are to be compared */
static void pair(comparison *both, const void *folder, const void *rom, uint16_t kind, const char *name)
{
	uint32_t list, at, other, other_at;

	if (!folder || !rom)
	{
		if (folder != rom)
			differs(both->what, name, 0);
		return;
	}
	if (!data_lists_place(both->folder, folder, &list, &at) || !data_lists_place(both->rom, rom, &other, &other_at) || at != other_at)
	{
		differs(both->what, name, 1);
		return;
	}
	if (both->same[list])
	{
		if (both->same[list] != other + 1u)
			differs(both->what, name, 2);
		return;
	}
	both->same[list] = other + 1u;
	both->waiting = realloc(both->waiting, (both->count + 2u) * sizeof(uint32_t));
	both->waiting[both->count++] = list;
	both->waiting[both->count++] = kind;
}

static void compare_record(comparison *both, const game_record *record, const uint8_t *folder, const uint8_t *rom, const char *name)
{
	for (size_t index = 0; index < record->field_count; index++)
	{
		const game_field *field = &record->fields[index];

		for (size_t one = 0; one < field->many; one++)
			if (field->value == VALUE_RECORD)
				compare_record(both, &both->records[field->of], folder + field->at + one * both->records[field->of].size,
					rom + field->at + one * both->records[field->of].size, name);
			else if (field->value == VALUE_LINK)
			{
				const void *leads, *other;

				memcpy(&leads, folder + field->at + one * sizeof(leads), sizeof(leads));
				memcpy(&other, rom + field->at + one * sizeof(other), sizeof(other));
				pair(both, leads, other, field->of, name);
			}
			else
			{
				const size_t bytes = field->value == VALUE_U8 || field->value == VALUE_S8 ? 1 : 2;

				both->values++;
				if (memcmp(folder + field->at + one * bytes, rom + field->at + one * bytes, bytes))
					differs(name, field->name[0] ? field->name : record->name, (unsigned)one);
			}
	}
}

/* The lists that the ones given lead to, which are 'lists' (0: version 1's, which are some of the folder's) */
static void compare_lists(comparison *both, size_t lists)
{
	for (size_t next = 0; next < both->count; next += 2u)
	{
		const uint32_t list = both->waiting[next], other = both->same[list] - 1u;
		const game_record *record = &both->records[both->waiting[next + 1]];
		const uint8_t *folder = data_lists_at(both->folder, list, 0), *rom = data_lists_at(both->rom, other, 0);
		const size_t left = data_lists_left(both->rom, rom);
		size_t size = data_lists_left(both->folder, folder);

		both->lists++;
		/* (version 1's may go on with the empty bytes after it, more of them in one program than in the other) */
		while (!lists && size && folder[size - 1u] == 0xFF)
			size--;
		if (lists ? size != left : size > left)
		{
			differs(both->what, record->name, (unsigned)size);
			continue;
		}
		for (size_t at = 0; at < size; at += record->size)
			compare_record(both, record, folder + at, rom + at, record->name);
	}
	printf("%s: %zu lists, %zu values\n", both->what, both->lists, both->values);
	if (lists && both->lists != lists)
		differs(both->what, "lists that were not come to, of", (unsigned)lists);
	free(both->same);
	free(both->waiting);
}

static size_t lists_of(const data_lists *lists)
{
	uint32_t count = 0;

	while (data_lists_at(lists, count, 0))
		count++;
	return count;
}

static const data_lists *read_folder(const char *folder, const char *sub, const game_record *records, size_t count)
{
	char path[1200];
	const char *problem;
	const data_lists *lists;

	snprintf(path, sizeof(path), "%s/%s", folder, sub);
	if (!(lists = data_lists_read(path, records, count, &problem)))
	{
		fprintf(stderr, "%s: %s\n", path, problem);
		exit(1);
	}
	return lists;
}

/* Whether the game takes a table from a version; of version 1, whether the game of four seats does */
static bool is_taken(const char *table, int version)
{
	const size_t two_seats = offsetof(struct game_rules, choose_character);

	for (size_t index = 0; index < game_rule_table_count && version; index++)
	{
		const game_rule_table *taken = &game_rule_tables[index];

		if (!strcmp(taken->table, table) && taken->version == version
			&& (version != 1 || (taken->rule != two_seats && taken->also != two_seats)))
			return true;
	}
	return !version;
}

/* The game's data of a folder against a version's of the ROM set */
static void check_data(const char *folder, const char *sub, int version)
{
	comparison both = { .what = sub, .records = game_records };
	const char *problem;
	rom_version rom;

	assets_source_version(version, &rom);
	both.folder = read_folder(folder, sub, game_records, game_record_count);
	if (!(both.rom = rom_data_lists(&rom, game_records, game_record_count, &problem)))
	{
		fprintf(stderr, "%s: %s\n", sub, problem);
		exit(1);
	}
	both.same = calloc(lists_of(both.folder) + 1u, sizeof(uint32_t));
	for (size_t index = 0; index < game_table_count; index++)
	{
		const void *table = data_lists_find(both.folder, game_tables[index].name, game_tables[index].kind, NULL);

		if (is_taken(game_tables[index].name, version))
			pair(&both, table, data_lists_find(both.rom, game_tables[index].name, game_tables[index].kind, NULL), game_tables[index].kind,
				game_tables[index].name);
	}
	compare_lists(&both, version == 1 ? 0 : lists_of(both.folder));
	data_lists_forget((data_lists *)(uintptr_t)both.folder);
	data_lists_forget((data_lists *)(uintptr_t)both.rom);
}

/* ---- the sound ---- */

static uint32_t command_bytes(const uint8_t *at)
{
	static const uint8_t BYTES[32] = { 2, 2, 2, 2, 2, 0, 2, 10, 0, 0, 0, 0, 0, 5, 2, 2, 3, 4, 2, 1, 2, 1, 4, 1, 0, 0, 0, 0, 0, 0, 2, 1 };
	uint32_t held = 2;

	if (*at < 0xE0)
		return 1;
	if (*at != 0xE5)
		return BYTES[*at - 0xE0];
	while (at[held] >> 4 != 0x0F && (at[held] & 0x0F) != 0x0F)
		held++;
	return held + 1u;
}

/* Two songs, command by command from where each track starts and from each place that they go on at */
static void check_song(const music_song *folder, const music_song *rom)
{
	uint32_t *same = calloc(folder->size + 1u, sizeof(uint32_t)), *waiting = malloc((folder->size + SONG_TRACKS) * 2u * sizeof(uint32_t));
	size_t count = 0;

	for (size_t track = 0; track < SONG_TRACKS; track++)
	{
		waiting[count++] = folder->tracks[track];
		waiting[count++] = rom->tracks[track];
	}
	while (count)
	{
		uint32_t other = waiting[--count], at = waiting[--count];

		while (at < folder->size && !same[at])
		{
			const uint8_t *one = folder->data + at, *two = rom->data + other;
			const uint32_t bytes = command_bytes(one), position = *one == 0xF0 ? 1 : *one == 0xF1 || *one == 0xF6 ? 2 : 0;

			same[at] = other + 1u;
			if (other + bytes > rom->size || memcmp(one, two, position ? position : bytes))
			{
				differs("song", "a command", folder->numbers[0]);
				break;
			}
			if (position)
			{
				waiting[count++] = one[position] | (uint32_t)one[position + 1] << 8;
				waiting[count++] = two[position] | (uint32_t)two[position + 1] << 8;
			}
			if (*one == 0xF0 || *one == 0xF7 || *one == 0xFF)
				break;
			at += bytes;
			other += bytes;
		}
		if (at < folder->size && same[at] && same[at] != other + 1u && memcmp(folder->data + at, rom->data + other, 1))
			differs("song", "a place", folder->numbers[0]);
	}
	free(same);
	free(waiting);
}

static uint16_t sound_kind(const char *name)
{
	uint16_t kind = 0;

	while (strcmp(sound_records[kind].name, name))
		kind++;
	return kind;
}

static void check_sound(const char *folder, const char *sub, int version)
{
	comparison both = { .what = sub, .records = sound_records };
	uint32_t lengths[256], length_count, transposition_count;
	int32_t transpositions[256];
	music_songs folders, roms;
	const uint16_t *length;
	const int16_t *transposition;
	const char *problem;
	char path[1200];
	music_tables tables;
	rom_version rom;

	assets_source_version(version, &rom);
	both.folder = read_folder(folder, sub, sound_records, sound_record_count);
	if (!(both.rom = rom_sound_lists(&rom, sound_records, sound_record_count, &problem)))
	{
		fprintf(stderr, "%s: %s\n", sub, problem);
		exit(1);
	}
	both.same = calloc(lists_of(both.folder) + 1u, sizeof(uint32_t));
	for (size_t index = 0; index < sound_table_count + later_sound_table_count; index++)
	{
		const sound_table *table = index < sound_table_count ? &sound_tables[index] : &later_sound_tables[index - sound_table_count];
		const void *list = data_lists_find(both.folder, table->name, table->kind, NULL);

		if (list)
			pair(&both, list, data_lists_find(both.rom, table->name, table->kind, NULL), table->kind, table->name);
	}
	compare_lists(&both, lists_of(both.folder));
	length = data_lists_find(both.rom, "note_lengths", sound_kind("u16"), &length_count);
	transposition = data_lists_find(both.rom, "music_pcm_transpositions", sound_kind("s16"), &transposition_count);
	for (uint32_t index = 0; index < length_count; index++)
		lengths[index] = 0x10000u - length[index];
	for (uint32_t index = 0; index < transposition_count; index++)
		transpositions[index] = transposition[index];
	tables = (music_tables){ lengths, length_count, transpositions, transposition_count };
	snprintf(path, sizeof(path), "%s/%s/music", folder, sub);
	if ((problem = music_read(path, &tables, &folders)) != NULL || (problem = rom_songs(&rom, &tables, &roms)) != NULL)
	{
		fprintf(stderr, "%s: %s\n", path, problem);
		exit(1);
	}
	if (folders.count != roms.count)
		differs(sub, "songs", (unsigned)roms.count);
	for (size_t song = 0; song < folders.count && song < roms.count; song++)
	{
		size_t other = 0;

		while (other < roms.count && roms.song[other].numbers[0] != folders.song[song].numbers[0])
			other++;
		if (other == roms.count || memcmp(roms.song[other].numbers, folders.song[song].numbers, sizeof(roms.song[other].numbers))
			|| roms.song[other].number_count != folders.song[song].number_count)
			differs(sub, "a song's numbers", folders.song[song].numbers[0]);
		else
			check_song(&folders.song[song], &roms.song[other]);
	}
	printf("%s: %zu songs\n", sub, folders.count);
	music_forget(&folders);
	music_forget(&roms);
	data_lists_forget((data_lists *)(uintptr_t)both.folder);
	data_lists_forget((data_lists *)(uintptr_t)both.rom);
}

/* ---- the pictures, the samples and the settings ---- */

typedef struct
{
	uint32_t tiles[TILE_NUMBERS][TILE_SIDE];
	uint64_t cells[SPRITE_CELL_NUMBERS][CELL_SIDE];
	game_sample samples[256];
	uint32_t sample_count;
	struct settings settings[3];
} media;

static void must(const char *problem)
{
	if (!problem)
		return;
	fprintf(stderr, "%s\n", problem);
	exit(1);
}

static media *load_media(const char *folder, bool japan)
{
	media *one = calloc(1, sizeof(media));
	const game_sample *samples;

	must(game_assets_load(folder));
	for (uint32_t number = 0; number < TILE_NUMBERS; number++)
		memcpy(one->tiles[number], picture_tile(number), sizeof(one->tiles[number]));
	for (uint32_t number = 0; number < SPRITE_CELL_NUMBERS; number++)
		memcpy(one->cells[number], picture_cell(number), sizeof(one->cells[number]));
	samples = game_assets_samples(&one->sample_count);
	for (uint32_t number = 0; number < one->sample_count; number++)
	{
		one->samples[number] = samples[number];
		one->samples[number].owned = malloc(samples[number].count + 1u);
		if (samples[number].count)
			memcpy(one->samples[number].owned, samples[number].levels, samples[number].count);
	}
	one->settings[0] = *game_assets_factory_settings();
	if (japan)
	{
		must(game_assets_load_settings_of(folder, 2));
		one->settings[2] = *game_assets_factory_settings();
	}
	return one;
}

static void check_media(const media *folder, const media *rom)
{
	for (uint32_t number = 0; number < TILE_NUMBERS; number++)
		if (memcmp(folder->tiles[number], rom->tiles[number], sizeof(folder->tiles[number])))
			differs("the pictures", "a tile", number);
	for (uint32_t number = 0; number < SPRITE_CELL_NUMBERS; number++)
		if (memcmp(folder->cells[number], rom->cells[number], sizeof(folder->cells[number])))
			differs("the pictures", "a cell", number);
	if (folder->sample_count != rom->sample_count)
		differs("the samples", "how many", rom->sample_count);
	for (uint32_t number = 0; number < folder->sample_count && number < rom->sample_count; number++)
		if (folder->samples[number].pitch != rom->samples[number].pitch || folder->samples[number].count != rom->samples[number].count
			|| memcmp(folder->samples[number].owned, rom->samples[number].owned, folder->samples[number].count))
			differs("the samples", "a sample", number);
	if (memcmp(folder->settings, rom->settings, sizeof(folder->settings)))
		differs("the settings", "the factory's", 0);
	printf("%u tiles, %u cells, %u samples, the settings\n", TILE_NUMBERS, SPRITE_CELL_NUMBERS, folder->sample_count);
}

static void check_all(const char *folder, bool japan)
{
	media *folders = load_media(folder, japan), *roms = load_media(NULL, japan);

	check_media(folders, roms);
	check_data(folder, "data", 0);
	check_sound(folder, "sound_data", 0);
	if (japan)
	{
		check_data(folder, "versions/simpsons2pj/data", 2);
		check_data(folder, "versions/simpsons2p/data", 1);
		check_sound(folder, "versions/simpsons2pj/sound_data", 2);
		check_sound(folder, "versions/simpsons2p/sound_data", 1);
	}
	free(folders);
	free(roms);
}

int main(int argc, char **argv)
{
	const char *japan, *written = "assets_check.assets";

	if (argc < 3)
	{
		fprintf(stderr, "Usage: simpsons_assets_check ASSETS ROM [PACK]\n");
		return 1;
	}
	must(game_assets_rom_set_take(argv[2], &japan));
	if (*japan)
		printf("the Japanese set: %s\n", japan);
	check_all(argv[1], !*japan);
	if (argc < 4)
		must(game_assets_pack_write(written));
	must(game_assets_pack_take(argc < 4 ? written : argv[3]));
	printf("the pack%s:\n", game_assets_have_japan() ? "" : ", with no Japanese set");
	check_all(argv[1], game_assets_have_japan());
	if (argc < 4)
		remove(written);
	printf(g_differences ? "%d differences\n" : "the same\n", g_differences);
	return g_differences != 0;
}
