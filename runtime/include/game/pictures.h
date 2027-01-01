/**
 *    Name:        pictures.h
 *    Description: the game's tiles and sprites' cells, as the sheets of the assets have them
 *    Version:     0.1.0
 *    Created:     30-12-2026
 *    Modified:    30-12-2026
 *    Author:      Sebastian Toyos
 *
 *    license:BSD-3-Clause
 *    Each sheet of the assets (assets/tiles, assets/sprites: one an object, a stage's scenery, the letters...) is loaded
 *    on its own, and its tiles or cells are kept as rows of colours, a number each row: the leftmost pixel's colour in
 *    its lowest four bits, in the computer's own order. The game's program and its maps call a tile or a cell by a
 *    number (sheet lists: tiles.txt, sprites.txt); picture_tile and picture_cell find the one with it, in the sheet it is
 *    in. There is no image of the arcade's graphics chips, nor any order between the sheets.
 */
#ifndef GAME_PICTURES_H
#define GAME_PICTURES_H

#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

#define TILE_SIDE       8           /* a tile is 8 x 8 pixels */
#define CELL_SIDE       16          /* a cell of a sprite, 16 x 16 */
#define TILE_NUMBERS    0x8000u     /* the numbers the game's program can say */
#define SPRITE_CELL_NUMBERS    0x8000u

enum picture_kind
{
	PICTURE_TILES,
	PICTURE_CELLS
};

/* Forgets every sheet */
void pictures_forget(void);

/* Whether any sheet is loaded */
bool pictures_loaded(void);

/* A sheet: 'pixels', a colour (0-15) a byte, 'width' a row; its 'count' tiles or cells left to right and top to bottom,
   the sheet's width of them a row, and the number of each. NULL, or what is wrong */
const char *pictures_add_sheet(enum picture_kind kind, const uint8_t *pixels, uint32_t width, uint32_t height,
	const uint16_t *numbers, uint32_t count);

/* The same with its rows still to be put, by the caller: a sheet of the numbers from 0 to 'count' less one, a row of four bytes for each of a
   tile's 8 and of eight for each of a cell's 16. NULL: no memory */
void *pictures_room(enum picture_kind kind, uint32_t count);

/* The rows of a tile (8) and of a cell (16) by its number: a row of no colour is 0. One no sheet has is empty */
const uint32_t *picture_tile(uint32_t number);
const uint64_t *picture_cell(uint32_t number);

/* A cell's rows from here on: the caller's, which stay as it leaves them */
void picture_cell_set(uint32_t number, const uint64_t *rows);

#ifdef __cplusplus
}
#endif

#endif
