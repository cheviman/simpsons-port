/**
 *    Name:        pictures.c
 *    Description: the game's tiles and sprites' cells, as the sheets of the assets have them (game/pictures.h)
 *    Version:     0.1.0
 *    Created:     30-12-2026
 *    Modified:    30-12-2026
 *    Author:      Sebastian Toyos
 *
 *    license:BSD-3-Clause
 */
#include "game/pictures.h"

#include <stdlib.h>
#include <string.h>

struct sheet
{
	struct sheet *next;
	uint32_t *tiles;        /* the rows of its tiles, or */
	uint64_t *cells;        /* those of its cells */
};

static struct sheet *g_sheets;
static const uint32_t *g_tile[TILE_NUMBERS];
static const uint64_t *g_cell[SPRITE_CELL_NUMBERS];
static const uint32_t k_empty_tile[TILE_SIDE];
static const uint64_t k_empty_cell[CELL_SIDE];

void pictures_forget(void)
{
	while (g_sheets)
	{
		struct sheet *const next = g_sheets->next;

		free(g_sheets->tiles);
		free(g_sheets->cells);
		free(g_sheets);
		g_sheets = next;
	}
	memset(g_tile, 0, sizeof(g_tile));
	memset(g_cell, 0, sizeof(g_cell));
}

bool pictures_loaded(void)
{
	return g_sheets != NULL;
}

/* 'side' pixels, the first in the lowest four bits */
static uint64_t row_of(const uint8_t *pixels, uint32_t side)
{
	uint64_t row = 0;

	for (uint32_t column = 0; column < side; column++)
		row |= (uint64_t)(pixels[column] & 15u) << (4u * column);
	return row;
}

void *pictures_room(enum picture_kind kind, uint32_t count)
{
	struct sheet *sheet = calloc(1, sizeof(*sheet));

	if (!sheet)
		return NULL;
	sheet->next = g_sheets;
	g_sheets = sheet;
	if (kind == PICTURE_TILES)
	{
		if (!(sheet->tiles = calloc(count * TILE_SIDE, sizeof(*sheet->tiles))))
			return NULL;
		for (uint32_t number = 0; number < count; number++)
			g_tile[number] = &sheet->tiles[number * TILE_SIDE];
		return sheet->tiles;
	}
	if (!(sheet->cells = calloc(count * CELL_SIDE, sizeof(*sheet->cells))))
		return NULL;
	for (uint32_t number = 0; number < count; number++)
		g_cell[number] = &sheet->cells[number * CELL_SIDE];
	return sheet->cells;
}

const char *pictures_add_sheet(enum picture_kind kind, const uint8_t *pixels, uint32_t width, uint32_t height,
	const uint16_t *numbers, uint32_t count)
{
	const uint32_t side = kind == PICTURE_TILES ? TILE_SIDE : CELL_SIDE, columns = width / side;
	struct sheet *sheet;

	if (!count)
		return NULL;
	if (!columns || (count + columns - 1u) / columns * side > height)
		return "is smaller than its codes";
	sheet = calloc(1, sizeof(*sheet));
	if (!sheet)
		return "has no memory to load into";
	sheet->next = g_sheets;
	g_sheets = sheet;
	if (kind == PICTURE_TILES)
		sheet->tiles = malloc(count * TILE_SIDE * sizeof(*sheet->tiles));
	else
		sheet->cells = malloc(count * CELL_SIDE * sizeof(*sheet->cells));
	if (!sheet->tiles && !sheet->cells)
		return "has no memory to load into";
	for (uint32_t index = 0; index < count; index++)
	{
		const uint8_t *corner = &pixels[(size_t)(index / columns * side) * width + index % columns * side];

		if (numbers[index] >= (kind == PICTURE_TILES ? TILE_NUMBERS : SPRITE_CELL_NUMBERS))
			return "has a code the game cannot say";
		for (uint32_t row = 0; row < side; row++, corner += width)
			if (kind == PICTURE_TILES)
				sheet->tiles[index * TILE_SIDE + row] = (uint32_t)row_of(corner, side);
			else
				sheet->cells[index * CELL_SIDE + row] = row_of(corner, side);
		if (kind == PICTURE_TILES)
			g_tile[numbers[index]] = &sheet->tiles[index * TILE_SIDE];
		else
			g_cell[numbers[index]] = &sheet->cells[index * CELL_SIDE];
	}
	return NULL;
}

const uint32_t *picture_tile(uint32_t number)
{
	const uint32_t *tile = g_tile[number % TILE_NUMBERS];

	return tile ? tile : k_empty_tile;
}

const uint64_t *picture_cell(uint32_t number)
{
	const uint64_t *cell = g_cell[number % SPRITE_CELL_NUMBERS];

	return cell ? cell : k_empty_cell;
}

void picture_cell_set(uint32_t number, const uint64_t *rows)
{
	g_cell[number % SPRITE_CELL_NUMBERS] = rows;
}
