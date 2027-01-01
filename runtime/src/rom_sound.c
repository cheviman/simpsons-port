/**
 *    Name:        rom_sound.c
 *    Description: the sound's lists and its songs from the player's ROM set (rom_data.h)
 *    Version:     0.1.0
 *    Created:     01-01-2027
 *    Modified:    01-01-2027
 *    Author:      Sebastian Toyos
 *
 *    license:BSD-3-Clause
 *    What tools/sound_data_assets.py and tools/sound_music.py write as files, without them. The Z80's numbers of two bytes have the low one first.
 */
#include "rom_data.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BANKS           0x10000u    /* the banks' place in the sound's region, 16 KB each, from the third on */
#define SOUND_BANK      0x4000u
#define BANKS_BEFORE    2u

static uint32_t little_at(const uint8_t *bytes)
{
	return bytes[0] | (uint32_t)bytes[1] << 8;
}

data_lists *rom_sound_lists(const rom_version *rom, const game_record *records, size_t record_count, const char **problem)
{
	static char missing[120];
	data_lists *made = data_lists_new(records, record_count);
	const rom_layout *layout = rom->layout;

	*problem = "no memory for the sound's data";
	for (uint32_t index = 0; made && index < layout->sound_list_count; index++)
	{
		const layout_sound_list *list = &layout->sound_lists[index];
		const game_record *record;
		uint32_t bytes = 0, count, kind = 0;
		uint8_t *out;

		while (kind < record_count && strcmp(records[kind].name, list->kind))
			kind++;
		if (kind == record_count || list->place + (uint32_t)list->bytes > ROM_SOUND_SIZE)
		{
			snprintf(missing, sizeof(missing), "the sound has no kind of list that is %s", list->kind);
			*problem = missing;
			data_lists_forget(made);
			return NULL;
		}
		record = &records[kind];
		for (size_t field = 0; field < record->field_count; field++)
			bytes += record->fields[field].many * (record->fields[field].value <= VALUE_S8 ? 1u : 2u);
		count = list->bytes / bytes;
		if (!(out = data_lists_add(made, (uint16_t)kind, count)))
		{
			data_lists_forget(made);
			return NULL;
		}
		for (const uint8_t *in = rom->sound + list->place; count--; out += record->size)
			for (size_t field = 0; field < record->field_count; field++)
				for (size_t one = 0; one < record->fields[field].many; one++)
					if (record->fields[field].value <= VALUE_S8)
						out[record->fields[field].at + one] = *in++;
					else
					{
						const uint16_t number = (uint16_t)little_at(in);

						memcpy(out + record->fields[field].at + one * sizeof(number), &number, sizeof(number));
						in += sizeof(number);
					}
		data_lists_name(made, index, list->name);
	}
	if (made && !data_lists_ready(made, problem))
	{
		data_lists_forget(made);
		return NULL;
	}
	return made;
}

const char *rom_songs(const rom_version *rom, const music_tables *tables, music_songs *songs)
{
	const rom_layout *layout = rom->layout;

	memset(songs, 0, sizeof(*songs));
	if (!(songs->song = calloc(layout->song_count, sizeof(music_song))))
		return "no memory for the music";
	for (uint32_t index = 0; index < layout->song_count; index++)
	{
		const layout_song *song = &layout->songs[index];
		const uint32_t bank = BANKS + (song->bank > BANKS_BEFORE ? song->bank - BANKS_BEFORE : 0u) * SOUND_BANK;
		uint16_t starts[SONG_TRACKS];
		const char *problem;

		for (uint32_t track = 0; track < SONG_TRACKS; track++)
			starts[track] = (uint16_t)little_at(rom->sound + song->place + 2u * track);
		songs->count++;
		if ((problem = music_from_program(rom->sound, rom->sound + bank, starts, tables, &songs->song[index])) != NULL)
			return problem;
		songs->song[index].number_count = song->number_count;
		memcpy(songs->song[index].numbers, song->numbers, sizeof(song->numbers));
	}
	return NULL;
}
