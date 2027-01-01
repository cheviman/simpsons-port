/**
 *    Name:        rom_pictures.c
 *    Description: the tiles, the sprites' cells and the samples from the player's ROM set, and its factory settings (rom_data.h)
 *    Version:     0.1.0
 *    Created:     01-01-2027
 *    Modified:    01-01-2027
 *    Author:      Sebastian Toyos
 *
 *    license:BSD-3-Clause
 *    A tile's row is four bytes, one for each bit of its pixels' colours, the first pixel the highest bit of each; a cell's row is eight, two
 *    pixels a byte, each pair of bytes the other way round. In game/pictures.h's rows the first pixel is the lowest four bits.
 *    A sample's record, in the sound program, is 8 bytes: its pitch (12 bits), its length, its start (21 bits) and, in bit 0 of the last,
 *    whether it is ADPCM. The sampler plays the bytes after the start, each one a level or two steps of the level, the low four bits first.
 */
#include "rom_data.h"

#include "game/pictures.h"

#include <stdlib.h>
#include <string.h>

#define ROW_BYTES       4u
#define CELL_ROW_BYTES  8u
#define SAMPLE_RECORD   8u

/* the settings' bytes in the memory that keeps them (tools/extract_assets.py, factory_settings) */
enum
{
	KEPT_COINAGE = 0x69, KEPT_COINAGE_2, KEPT_DIFFICULTY = 0x6C, KEPT_LIVES, KEPT_ATTRACT_SOUND, KEPT_FLIP_SCREEN, KEPT_SHARED_SLOTS,
	KEPT_STEREO, KEPT_EXTRA_COINS
};

const char *rom_pictures(const uint8_t *tiles, const uint8_t *sprites)
{
	uint32_t spread[256];       /* a byte's bits, the highest first, four bits apart */
	uint32_t *tile = pictures_room(PICTURE_TILES, TILE_NUMBERS);
	uint64_t *cell = pictures_room(PICTURE_CELLS, SPRITE_CELL_NUMBERS);

	if (!tile || !cell)
		return "no memory for the pictures";
	for (uint32_t byte = 0; byte < 256u; byte++)
	{
		spread[byte] = 0;
		for (uint32_t pixel = 0; pixel < 8u; pixel++)
			spread[byte] |= (byte >> (7u - pixel) & 1u) << (4u * pixel);
	}
	for (uint32_t row = 0; row < TILE_NUMBERS * TILE_SIDE; row++, tiles += ROW_BYTES)
		tile[row] = spread[tiles[0]] | spread[tiles[1]] << 1 | spread[tiles[2]] << 2 | spread[tiles[3]] << 3;
	for (uint32_t row = 0; row < SPRITE_CELL_NUMBERS * CELL_SIDE; row++, sprites += CELL_ROW_BYTES)
	{
		uint64_t pixels = 0;

		for (uint32_t pair = 0; pair < CELL_ROW_BYTES; pair++)
		{
			const uint32_t byte = sprites[pair ^ 1u];

			pixels |= (uint64_t)(byte >> 4 | (byte & 0x0Fu) << 4) << (8u * pair);
		}
		cell[row] = pixels;
	}
	return NULL;
}

static uint32_t little_at(const uint8_t *bytes)
{
	return bytes[0] | (uint32_t)bytes[1] << 8;
}

/* A sample's levels: as they are, or each four bits a step from the one before */
static void put_levels(int8_t *out, const uint8_t *in, uint32_t length, bool steps)
{
	static const int8_t STEPS[16] = { 0, 1, 2, 4, 8, 16, 32, 64, -128, -64, -32, -16, -8, -4, -2, -1 };
	uint8_t level = 0;

	if (!steps)
		memcpy(out, in, length);
	else
		for (uint32_t byte = 0; byte < length; byte++)
		{
			level = (uint8_t)(level + (uint8_t)STEPS[in[byte] & 0x0Fu]);
			*out++ = (int8_t)level;
			level = (uint8_t)(level + (uint8_t)STEPS[in[byte] >> 4]);
			*out++ = (int8_t)level;
		}
}

int rom_samples(const rom_version *rom, const uint8_t *samples, game_sample *into, uint32_t most)
{
	const uint8_t *table = rom->sound + rom->layout->samples;
	const uint32_t count = rom->layout->sample_count < most ? rom->layout->sample_count : most;

	for (uint32_t number = 0; number < count; number++)
	{
		const uint8_t *record = table + SAMPLE_RECORD * number;
		const uint32_t start = little_at(record + 4) | (uint32_t)(record[6] & 0x1Fu) << 16, length = little_at(record + 2);
		const bool steps = record[7] & 1u;
		game_sample *sample = &into[number];
		uint32_t same = 0;

		memset(sample, 0, sizeof(*sample));
		if (start + 1u + length > ROM_SAMPLES_SIZE)         /* (one that is not there) */
			continue;
		sample->pitch = (uint16_t)(little_at(record) & 0xFFFu);
		sample->count = steps ? 2u * length : length;
		/* (two numbers may be the same one, at their own pitch) */
		while (same < number && (!into[same].levels || memcmp(table + SAMPLE_RECORD * same + 2, record + 2, 4)
			|| ((table[SAMPLE_RECORD * same + 6] ^ record[6]) & 0x1Fu) || ((table[SAMPLE_RECORD * same + 7] ^ record[7]) & 1u)))
			same++;
		if (same < number)
		{
			sample->levels = into[same].levels;
			continue;
		}
		if (!(sample->owned = malloc(sample->count + 1u)))
			return -1;
		put_levels(sample->owned, samples + start + 1u, length, steps);
		sample->levels = sample->owned;
	}
	return (int)count;
}

void rom_settings(const rom_version *rom, struct settings *into)
{
	const uint8_t *kept = rom->eeprom;

	memset(into, 0, sizeof(*into));
	for (uint32_t slot = 0; slot < 2u; slot++)
	{
		const uint8_t worth = rom->program[rom->layout->coinages + (kept[KEPT_COINAGE + slot] & 0x0Fu)];

		into->coinage[slot] = (struct coinage){ worth >> 4, worth & 0x0Fu };
	}
	into->first_credit_extra_coins = kept[KEPT_EXTRA_COINS];
	into->separate_coin_slots = kept[KEPT_SHARED_SLOTS] == 0;
	into->lives_per_credit = kept[KEPT_LIVES] + 1u;
	into->difficulty = kept[KEPT_DIFFICULTY];
	into->attract_sound = kept[KEPT_ATTRACT_SOUND];
	into->flip_screen = kept[KEPT_FLIP_SCREEN];
	into->stereo = kept[KEPT_STEREO];
}
