/**
 *    Name:        assets_pack.c
 *    Description: the game's assets from the player's ROM set and as one file, the pack (simpsons.assets): game/assets.h
 *    Version:     0.2.0
 *    Created:     13-11-2026
 *    Modified:    01-01-2027
 *    Author:      Sebastian Toyos
 *
 *    license:BSD-3-Clause
 *    The pack is made on the player's computer from the player's ROM set, and never shared. It has of the set what the game takes its
 *    data from (the layouts' spans: rom_layout.h) and no code. Format (little endian, its parts 4-byte aligned): "SMAP", u32 the pack's
 *    format, u32 a number of the writer's, then the regions: u32 the count of the region's spans, each span's place and length (u32 each),
 *    and the spans' bytes one after another (then zeros to the next 4).
 *
 *      format 1    the versions of the port up to 1.0.6: six regions, the 053248's program, the Z80's, the tiles, the sprites, the samples
 *                  and the settings as they leave the factory. It is read too: what it has is enough for the game of four seats
 *      format 2    the same six, and then the Japanese set's two programs and its settings, with no spans if the player had no such set
 *
 *    A pack is good if it gives every byte that the layouts ask for. Those of format 1 lack one thing, 256 random numbers that one drum's pitch
 *    wanders by (the sound program's own bytes, which the versions up to 1.0.6 played as zeros: the drum was still): it is given others, so
 *    that the players who have one don't have to look for the ROM set again.
 */
#include "game/assets.h"

#include "assets_source.h"
#include "rom_data.h"
#include "rom_set.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define PACK_MAGIC      "SMAP"
#define PACK_HEADER     12u
#define PACK_FORMAT_1   1u
#define PACK_FORMAT_2   2u

enum
{
	REGION_PROGRAM, REGION_SOUND, REGION_TILES, REGION_SPRITES, REGION_SAMPLES, REGION_EEPROM,
	REGIONS_1,
	REGION_JAPAN_PROGRAM = REGIONS_1, REGION_JAPAN_SOUND, REGION_JAPAN_EEPROM,
	REGIONS
};

static const uint32_t REGION_SIZES[REGIONS] = { ROM_PROGRAM_SIZE, ROM_SOUND_SIZE, ROM_TILES_SIZE, ROM_SPRITES_SIZE, ROM_SAMPLES_SIZE,
	ROM_EEPROM_SIZE, ROM_PROGRAM_SIZE, ROM_SOUND_SIZE, ROM_EEPROM_SIZE };

static const rom_layout *const LAYOUTS[ROM_SETS] = { &layout_simpsons, &layout_simpsons2pj };

static rom_regions g_rom;                   /* what the game's assets are made from */
static char g_problem[200];

#define RANDOM_NUMBERS      0x200u      /* the sound's random_numbers (src/sound/drums.c) */
#define RANDOM_NUMBER_COUNT 256u

/* Random numbers for a pack with none: the high bytes of a generator of 16 bits */
static void put_random_numbers(uint8_t *sound, uint8_t *given)
{
	uint32_t random = 1;

	if (memchr(given + RANDOM_NUMBERS, 1, RANDOM_NUMBER_COUNT))
		return;
	for (uint32_t index = 0; index < RANDOM_NUMBER_COUNT; index++)
	{
		random = (random * 25173u + 13849u) & 0xFFFFu;
		sound[RANDOM_NUMBERS + index] = (uint8_t)(random >> 8);
	}
	memset(given + RANDOM_NUMBERS, 1, RANDOM_NUMBER_COUNT);
}

static uint8_t **region_of(rom_regions *rom, int region)
{
	uint8_t **const regions[REGIONS] = { &rom->program[ROM_SET_WORLD], &rom->sound[ROM_SET_WORLD], &rom->tiles, &rom->sprites, &rom->samples,
		&rom->eeprom[ROM_SET_WORLD], &rom->program[ROM_SET_JAPAN], &rom->sound[ROM_SET_JAPAN], &rom->eeprom[ROM_SET_JAPAN] };

	return regions[region];
}

/* What of a region the game needs */
static const layout_span *spans_of(int region, uint32_t *count)
{
	static layout_span whole[REGIONS];
	const rom_layout *layout = LAYOUTS[region >= REGIONS_1 ? ROM_SET_JAPAN : ROM_SET_WORLD];

	if (region == REGION_PROGRAM || region == REGION_JAPAN_PROGRAM)
	{
		*count = layout->program_span_count;
		return layout->program_spans;
	}
	if (region == REGION_SOUND || region == REGION_JAPAN_SOUND)
	{
		*count = layout->sound_span_count;
		return layout->sound_spans;
	}
	whole[region] = (layout_span){ 0, REGION_SIZES[region] };
	*count = 1;
	return &whole[region];
}

static size_t aligned(size_t size)
{
	return (size + 3u) & ~(size_t)3u;
}

static void put32(uint8_t *at, uint32_t value)
{
	for (int byte = 0; byte < 4; byte++)
		at[byte] = (uint8_t)(value >> (8 * byte));
}

static uint32_t get32(const uint8_t *at)
{
	return at[0] | (uint32_t)at[1] << 8 | (uint32_t)at[2] << 16 | (uint32_t)at[3] << 24;
}

/* ---- the pack written ---- */

const char *game_assets_pack_write(const char *path)
{
	size_t size = PACK_HEADER, at = PACK_HEADER;
	uint8_t *pack;
	char whole[1200];
	FILE *output;
	bool written;

	if (!g_rom.program[ROM_SET_WORLD] || !g_rom.tiles)
		return "no ROM set has been read to make the assets pack from";
	for (int region = 0; region < REGIONS; region++)
	{
		uint32_t count;
		const layout_span *spans = spans_of(region, &count);
		size_t bytes = 0;

		for (uint32_t index = 0; index < count && *region_of(&g_rom, region); index++)
			bytes += 8u + spans[index].length;
		size += 4u + aligned(bytes);
	}
	if (!(pack = calloc(size, 1)))
		return "no memory for the assets pack";
	memcpy(pack, PACK_MAGIC, 4);
	put32(pack + 4, PACK_FORMAT_2);
	for (int region = 0; region < REGIONS; region++)
	{
		const uint8_t *bytes = *region_of(&g_rom, region);
		uint32_t count;
		const layout_span *spans = spans_of(region, &count);

		if (!bytes)
			count = 0;
		put32(pack + at, count);
		at += 4u;
		for (uint32_t index = 0; index < count; index++, at += 8u)
		{
			put32(pack + at, spans[index].place);
			put32(pack + at + 4, spans[index].length);
		}
		for (uint32_t index = 0; index < count; index++)
		{
			memcpy(pack + at, bytes + spans[index].place, spans[index].length);
			at += spans[index].length;
		}
		at = aligned(at);
	}
	/* (beside it, and in its place only once it is whole: the one there may be the only one the player has) */
	snprintf(whole, sizeof(whole), "%s.new", path);
	output = fopen(whole, "wb");
	written = output && fwrite(pack, 1, size, output) == size;
	free(pack);
	if (output && fclose(output) != 0)
		written = false;
	if (written && rename(whole, path) != 0)
	{
		remove(path);    /* (Windows' rename does not take the place of a file) */
		written = rename(whole, path) == 0;
	}
	else if (output && !written)
		remove(whole);
	return written ? NULL : "the assets pack cannot be written";
}

/* ---- the pack read ---- */

bool game_assets_is_pack(const char *path)
{
	FILE *input = fopen(path, "rb");
	char magic[4];
	bool is_pack;

	if (!input)
		return false;
	is_pack = fread(magic, 1, 4, input) == 4 && !memcmp(magic, PACK_MAGIC, 4);
	fclose(input);
	return is_pack;
}

/* A region of a pack at '*at', which goes on to the next: false, the pack is wrong */
static bool read_region(const uint8_t *pack, size_t size, size_t *at, int region, rom_regions *into)
{
	const size_t spans = *at + 4u;
	uint32_t count, needed;
	const layout_span *need = spans_of(region, &needed);
	uint8_t *bytes, *given;
	size_t from;
	bool good = true;

	if (size - *at < 4u || (size - spans) / 8u < (count = get32(pack + *at)))
		return false;
	from = spans + 8u * (size_t)count;
	if (!count)
	{
		*at = from;
		return region >= REGIONS_1;
	}
	*region_of(into, region) = bytes = calloc(REGION_SIZES[region], 1);
	given = calloc(REGION_SIZES[region], 1);
	good = bytes && given;
	for (uint32_t index = 0; good && index < count; index++)
	{
		const uint32_t place = get32(pack + spans + 8u * (size_t)index), length = get32(pack + spans + 8u * (size_t)index + 4u);

		if (place > REGION_SIZES[region] || length > REGION_SIZES[region] - place || length > size - from)
			good = false;
		else
		{
			memcpy(bytes + place, pack + from, length);
			memset(given + place, 1, length);
			from += length;
		}
	}
	if (good && region == REGION_SOUND)
		put_random_numbers(bytes, given);
	for (uint32_t index = 0; good && index < needed; index++)
		good = !memchr(given + need[index].place, 0, need[index].length);
	free(given);
	*at = aligned(from) <= size ? aligned(from) : size;
	return good;
}

const char *game_assets_pack_take_bytes(const uint8_t *pack, size_t size)
{
	rom_regions read;
	size_t at = PACK_HEADER;
	int regions;

	memset(&read, 0, sizeof(read));
	if (size < PACK_HEADER || memcmp(pack, PACK_MAGIC, 4))
		return "the file is not an assets pack";
	regions = get32(pack + 4) == PACK_FORMAT_1 ? REGIONS_1 : get32(pack + 4) == PACK_FORMAT_2 ? REGIONS : 0;
	if (!regions)
	{
		snprintf(g_problem, sizeof(g_problem), "the assets pack is of a format this game does not read (%u): it is to be made again",
			(unsigned)get32(pack + 4));
		return g_problem;
	}
	for (int region = 0; region < regions; region++)
		if (!read_region(pack, size, &at, region, &read))
		{
			rom_set_forget(&read);
			return "the assets pack does not hold all that the game needs: it is to be made again from the ROM set";
		}
	rom_set_forget(&g_rom);
	g_rom = read;
	return NULL;
}

const char *game_assets_pack_take(const char *path)
{
	FILE *input = fopen(path, "rb");
	uint8_t *bytes = NULL;
	const char *problem = "the assets pack cannot be read";
	long size = 0;

	if (!input)
		return problem;
	if (fseek(input, 0, SEEK_END) == 0 && (size = ftell(input)) > 0 && fseek(input, 0, SEEK_SET) == 0
		&& (bytes = malloc((size_t)size)) != NULL && fread(bytes, 1, (size_t)size, input) == (size_t)size)
		problem = game_assets_pack_take_bytes(bytes, (size_t)size);
	fclose(input);
	free(bytes);
	return problem;
}

/* ---- the ROM set ---- */

const char *game_assets_rom_set_take(const char *source, const char **japan)
{
	rom_regions read;
	const char *problem = rom_set_read(source, &read, japan);

	if (problem)
		return problem;
	rom_set_forget(&g_rom);
	g_rom = read;
	return NULL;
}

const char *game_assets_japan_take(const char *source)
{
	return rom_set_read_japan(source, &g_rom);
}

bool game_assets_settings_of_eeprom(const uint8_t *eeprom, struct settings *into)
{
	rom_version rom;
	unsigned sum = 0;

	if (!assets_source_version(0, &rom))
		return false;
	for (int place = 0; place < GAME_ASSETS_EEPROM_SIZE - 2; place++)
		sum += eeprom[place];
	if (eeprom[GAME_ASSETS_EEPROM_SIZE - 2] != (sum >> 8 & 0xFFu) || eeprom[GAME_ASSETS_EEPROM_SIZE - 1] != (sum & 0xFFu))
		return false;
	rom.eeprom = eeprom;
	rom_settings(&rom, into);
	return true;
}

void game_assets_forget_pictures(void)
{
	free(g_rom.tiles);
	free(g_rom.sprites);
	free(g_rom.samples);
	g_rom.tiles = g_rom.sprites = g_rom.samples = NULL;
}

/* ---- what the loaders make of them (assets_source.h) ---- */

bool game_assets_have_japan(void)
{
	return g_rom.program[ROM_SET_JAPAN] != NULL;
}

bool assets_source_version(int version, rom_version *rom)
{
	const int set = version ? ROM_SET_JAPAN : ROM_SET_WORLD;

	*rom = (rom_version){ LAYOUTS[set], g_rom.program[set], g_rom.sound[set], g_rom.eeprom[set] };
	return rom->program != NULL;
}

const uint8_t *assets_source_tiles(void)
{
	return g_rom.tiles;
}

const uint8_t *assets_source_sprites(void)
{
	return g_rom.sprites;
}

const uint8_t *assets_source_samples(void)
{
	return g_rom.samples;
}
