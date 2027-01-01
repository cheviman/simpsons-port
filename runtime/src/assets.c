/**
 *    Name:        assets.c
 *    Description: the game's assets (game/assets.h): its pictures, its samples, its factory settings and its version
 *    Version:     0.3.0
 *    Created:     06-11-2026
 *    Modified:    01-01-2027
 *    Author:      Sebastian Toyos
 *
 *    license:BSD-3-Clause
 *    The files, as tools/extract_assets.py writes them ('#' starts a comment in any of the lists):
 *      tiles/tiles.txt, sprites/sprites.txt   a line for each sheet: its PNG's name, and the numbers (hex) that the game calls its
 *                                             tiles of 8 x 8, or its sprites' cells of 16 x 16, by; 32 or 16 a row
 *      sounds/samples.txt                     a line for each sample, in the order an instrument numbers them: its WAV's name and
 *                                             its pitch; or -, where there is none
 *      settings.txt                           the factory settings (game/settings.h)
 *      set.txt                                the version of the game that the assets are of
 *    The game's data and the sound's, in data/ and sound_data/, are read by program_data.c and sound_program.c.
 */
#include "game/assets.h"

#include "game/pictures.h"
#include "asset_text.h"
#include "assets_source.h"
#include "png.h"

#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define TILE_COLUMNS    32
#define SPRITE_COLUMNS  16

static char g_problem[512];

static int fail(const char *format, ...)
{
	va_list arguments;

	va_start(arguments, format);
	vsnprintf(g_problem, sizeof(g_problem), format, arguments);
	va_end(arguments);
	return 0;
}

static char *read_asset(const char *folder, const char *path)
{
	char full[2400], *text;

	snprintf(full, sizeof(full), "%s/%s", folder, path);
	if (!(text = read_file(full, NULL)))
		fail("no %s in the assets", path);
	return text;
}

/* The next line that has something, without its comment */
static char *next_entry(char **cursor)
{
	char *line;

	while ((line = next_line(cursor)) != NULL)
	{
		char *comment = strchr(line, '#');

		if (comment)
			*comment = 0;
		if (!blank(line))
			break;
	}
	return line;
}

/* ---- the tiles and the sprites ---- */

/* The sheets that 'sub'/'sub'.txt lists, of pictures of 'size' pixels, 'columns' a row */
static int read_sheets(const char *folder, const char *sub, enum picture_kind kind, uint32_t size, uint32_t columns)
{
	static uint16_t numbers[TILE_NUMBERS > SPRITE_CELL_NUMBERS ? TILE_NUMBERS : SPRITE_CELL_NUMBERS];
	const uint32_t most = kind == PICTURE_TILES ? TILE_NUMBERS : SPRITE_CELL_NUMBERS;
	char path[1200], *text, *cursor, *line;
	int ok = 1;

	snprintf(path, sizeof(path), "%s/%s.txt", sub, sub);
	if (!(text = read_asset(folder, path)))
		return 0;
	cursor = text;
	while (ok && (line = next_entry(&cursor)) != NULL)
	{
		char *at = line, *sheet = next_token(&at), *item;
		png_image image;
		const char *problem;
		uint32_t count = 0;

		snprintf(path, sizeof(path), "%s/%s/%s.png", folder, sub, sheet);
		if ((problem = png_read(path, &image)) != NULL)
		{
			ok = fail("%s/%s.png %s", sub, sheet, problem);
			break;
		}
		while (ok && (item = next_token(&at)) != NULL)
		{
			uint32_t number;

			if (!hex_number(item, &number) || number >= most || count == most)
				ok = fail("%s/%s.txt: %s, %s is no number of a picture", sub, sub, sheet, item);
			else
				numbers[count++] = (uint16_t)number;
		}
		if (ok && image.width != columns * size)
			ok = fail("%s/%s.png is not %u pictures wide", sub, sheet, (unsigned)columns);
		if (ok && (count + columns - 1) / columns * size > image.height)
			ok = fail("%s/%s.png has fewer pictures than its line", sub, sheet);
		if (ok && (problem = pictures_add_sheet(kind, image.pixels, image.width, image.height, numbers, count)) != NULL)
			ok = fail("%s/%s.png %s", sub, sheet, problem);
		png_free(&image);
	}
	free(text);
	return ok;
}

/* ---- the samples ---- */

#define MOST_SAMPLES 256                /* an instrument says its sample by a byte */

static game_sample g_samples[MOST_SAMPLES];
static uint32_t g_sample_count;

const game_sample *game_assets_samples(uint32_t *count)
{
	*count = g_sample_count;
	return g_samples;
}

static void forget_samples(void)
{
	for (uint32_t number = 0; number < g_sample_count; number++)
		free(g_samples[number].owned);
	memset(g_samples, 0, sizeof(g_samples));
	g_sample_count = 0;
}

/* A mono PCM WAV's levels, signed, in 8 bits (the high ones of one of 16) */
static int read_wav(const char *folder, const char *name, int8_t **levels, uint32_t *count)
{
	char path[1200];
	size_t size, at = 12;
	uint8_t *file;
	const uint8_t *data = NULL;
	size_t data_size = 0;
	int bits = 0, channels = 0, ok = 1;

	snprintf(path, sizeof(path), "%s/sounds/%s.wav", folder, name);
	if (!(file = (uint8_t *)read_file(path, &size)))
		return fail("no sounds/%s.wav in the assets", name);
	if (size < 12 || memcmp(file, "RIFF", 4) || memcmp(file + 8, "WAVE", 4))
		ok = fail("sounds/%s.wav is not a WAV file", name);
	while (ok && at + 8 <= size)
	{
		size_t chunk = (size_t)file[at + 4] | (size_t)file[at + 5] << 8 | (size_t)file[at + 6] << 16
			| (size_t)file[at + 7] << 24;
		const uint8_t *body = file + at + 8;
		const size_t length = chunk <= size - at - 8 ? chunk : size - at - 8;

		if (!memcmp(file + at, "fmt ", 4) && length >= 16)
		{
			if ((body[0] | body[1] << 8) != 1)
				ok = fail("sounds/%s.wav is not PCM", name);
			channels = body[2] | body[3] << 8;
			bits = body[14] | body[15] << 8;
		}
		else if (!memcmp(file + at, "data", 4))
		{
			data = body;
			data_size = length;
		}
		at += 8 + chunk + (chunk & 1);
	}
	if (ok && (!data || (bits != 8 && bits != 16) || channels != 1))
		ok = fail("sounds/%s.wav is not a mono 8 or 16-bit PCM WAV", name);
	if (ok)
	{
		*count = (uint32_t)(bits == 8 ? data_size : data_size / 2);
		if (!(*levels = malloc(*count + 1u)))
			ok = fail("no memory for sounds/%s.wav", name);
		for (uint32_t index = 0; ok && index < *count; index++)
			(*levels)[index] = (int8_t)(bits == 8 ? data[index] - 128 : (int8_t)data[2 * index + 1]);
	}
	free(file);
	return ok;
}

/* Each of samples.txt's lines; two may be the same WAV */
static int read_samples(const char *folder)
{
	const char *names[MOST_SAMPLES];
	char *text = read_asset(folder, "sounds/samples.txt"), *cursor = text, *line;
	int ok = text != NULL;

	while (ok && (line = next_entry(&cursor)) != NULL)
	{
		char *at = line, *name = next_token(&at), *pitch = next_token(&at);
		const uint32_t number = g_sample_count;
		game_sample *sample = &g_samples[number];
		int32_t value;
		uint32_t same = 0;

		if (number == MOST_SAMPLES)
		{
			ok = fail("sounds/samples.txt has more than %d samples", MOST_SAMPLES);
			break;
		}
		g_sample_count++;
		names[number] = name;
		if (!strcmp(name, "-"))
			continue;
		if (!pitch || !decimal_number(pitch, &value) || value < 0 || value > 0xFFFF)
		{
			ok = fail("sounds/samples.txt: %s has no pitch", name);
			break;
		}
		while (strcmp(names[same], name))
			same++;
		if (same < number)
			*sample = g_samples[same];
		else
			ok = read_wav(folder, name, &sample->owned, &sample->count);
		sample->levels = g_samples[same].owned;
		if (same < number)
			sample->owned = NULL;
		sample->pitch = (uint16_t)value;
	}
	free(text);
	return ok;
}

/* ---- the factory's settings: settings.txt (game/settings.h says what it has) ---- */

static struct settings g_factory_settings;

const struct settings *game_assets_factory_settings(void)
{
	return &g_factory_settings;
}

static int read_settings(const char *folder)
{
	char *text = read_asset(folder, "settings.txt");
	const char *problem = text ? settings_from_text(text, &g_factory_settings, NULL, true) : NULL;
	const int ok = text && (!problem || fail("settings.txt: %s", problem));

	free(text);
	return ok;
}

/* ---- the version the assets are of: set.txt ---- */

static const char *const SET_NAMES[] = { "simpsons", "simpsons2p", "simpsons2pj" };
static int g_set;

static int read_set(const char *folder)
{
	char *text = read_asset(folder, "set.txt"), *cursor = text, *line = text ? next_entry(&cursor) : NULL;
	const char *name = line ? next_token(&line) : "nothing";
	int ok = text != NULL;

	g_set = 0;
	while (ok && strcmp(SET_NAMES[g_set], name))
		if (++g_set == sizeof(SET_NAMES) / sizeof(SET_NAMES[0]))
		{
			g_set = 0;
			ok = fail("set.txt: %s is no version of the game", name);
		}
	free(text);
	return ok;
}

int game_assets_set(void)
{
	return g_set;
}

const char *game_assets_set_name(int set)
{
	return SET_NAMES[set];
}

void game_assets_version_folder(char *own, size_t size, const char *folder, int set)
{
	if (!folder)
		snprintf(own, size, "%s", SET_NAMES[set]);      /* (no folder: the player's ROM set) */
	else if (set == g_set)
		snprintf(own, size, "%s", folder);
	else
		snprintf(own, size, g_set ? "%s/../%s" : "%s/versions/%s", folder, SET_NAMES[set]);
}

/* ---- all of them ---- */

/* Whether a folder has a file */
static bool has(const char *folder, const char *path)
{
	char full[1200];
	FILE *file;

	snprintf(full, sizeof(full), "%s/%s", folder, path);
	if (!(file = fopen(full, "rb")))
		return false;
	fclose(file);
	return true;
}

/* The same from the player's ROM set (runtime/src/assets_pack.c) */
static const char *load_from_rom(void)
{
	rom_version rom;
	const char *problem;
	int count;

	if (!assets_source_version(0, &rom))
		return "there is no ROM set nor assets pack to load";
	if ((problem = rom_pictures(assets_source_tiles(), assets_source_sprites())) != NULL)
		return problem;
	if ((count = rom_samples(&rom, assets_source_samples(), g_samples, MOST_SAMPLES)) < 0)
	{
		g_sample_count = MOST_SAMPLES;          /* (those that were made are let go of) */
		forget_samples();
		return "no memory for the samples";
	}
	g_sample_count = (uint32_t)count;
	rom_settings(&rom, &g_factory_settings);
	g_set = 0;
	return NULL;
}

const char *game_assets_load(const char *folder)
{
	char shared[1024];

	g_problem[0] = 0;
	pictures_forget();
	forget_samples();
	if (!folder)
		return load_from_rom();
	/* (a version's folder, ASSETS/versions/NAME, has only what it has of its own: the pictures and the samples are those of ASSETS) */
	snprintf(shared, sizeof(shared), has(folder, "tiles/tiles.txt") ? "%s" : "%s/../..", folder);
	if (!read_sheets(shared, "tiles", PICTURE_TILES, TILE_SIDE, TILE_COLUMNS)
		|| !read_sheets(shared, "sprites", PICTURE_CELLS, CELL_SIDE, SPRITE_COLUMNS)
		|| !read_samples(shared) || !read_settings(folder) || !read_set(folder))
		return g_problem[0] ? g_problem : "the assets do not load";
	return NULL;
}

const char *game_assets_load_settings_of(const char *folder, int set)
{
	char own[1024];

	g_problem[0] = 0;
	if (!folder)
	{
		rom_version rom;

		if (!assets_source_version(set, &rom))
			return "there is no ROM set of that version";
		rom_settings(&rom, &g_factory_settings);
		return NULL;
	}
	game_assets_version_folder(own, sizeof(own), folder, set);
	return read_settings(own) ? NULL : g_problem[0] ? g_problem : "the version's settings do not load";
}
