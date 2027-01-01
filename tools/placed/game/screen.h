/**
 *    Name:        screen.h
 *    Description: the game's screen: what it shows (three layers of tiles, up to 256 sprites, 2048 colours) and the
 *                 drawing of it
 *    Version:     0.1.0
 *    Created:     30-12-2026
 *    Modified:    31-12-2026
 *    Author:      Sebastian Toyos
 *
 *    license:BSD-3-Clause
 *    The C of the steps before the last one (tools/core/decompiler/complete.py) was written over this, and they read it to know what each of
 *    its functions takes and gives. Nothing of the game has it: the runtime's own is another.
 *
 *    The game says what is on its screen in the screen's own terms: a tile at a cell, a layer's scroll, a sprite's
 *    picture, size and place, a colour ("what the game draws with", below). struct screen holds it as plain values, in
 *    the computer's order, and screen_draw makes the picture from it and from nothing else: there is no video chip, no
 *    register and no video memory here. The picture is the arcade's, pixel for pixel (docs/native_video.md).
 */
#ifndef GAME_SCREEN_H
#define GAME_SCREEN_H

#include "game/memory.h"

#include <stdbool.h>
#include <stdint.h>
#include <string.h>

#ifdef __cplusplus
extern "C" {
#endif

#define SCREEN_WIDTH        320
#define SCREEN_HEIGHT       224

/* A layer is a map of 64 x 32 tiles of 8 x 8 pixels, which goes round */
#define LAYER_COLUMNS       64
#define LAYER_ROWS          32
#define LAYER_TILES         (LAYER_COLUMNS * LAYER_ROWS)
#define LAYER_LINES         (LAYER_ROWS * 8)

#define SCREEN_COLOURS      2048
#define PALETTE_COLOURS     16
#define SCREEN_PALETTES     (SCREEN_COLOURS / PALETTE_COLOURS)
#define SCREEN_SPRITES      256

enum screen_layer
{
	LAYER_TEXT,                 /* it does not scroll */
	LAYER_A,
	LAYER_B,
	LAYERS
};

struct screen_layer_state
{
	uint8_t tile[LAYER_TILES];      /* a tile's number, its low 8 bits */
	uint8_t colour[LAYER_TILES];    /* the rest of it: bits 0-1 and 4-5 more of the number, bits 2-3 which of the
	                                   screen's tile pages, bits 6-7 the colours */
	uint16_t scroll_x, scroll_y;    /* (layer A's x is line_scroll's) */
	uint8_t depth;                  /* the smaller, the nearer: a sprite is over the layers of a greater one */
	uint8_t colours;                /* the first of its colours, in palettes of 16 */
};

/* A sprite: a picture of 1 to 8 by 1 to 8 cells of 16 x 16 pixels, about its centre */
struct screen_sprite
{
	uint16_t picture;               /* its first cell */
	int16_t x, y;                   /* 0-1023 */
	uint16_t zoom_x, zoom_y;        /* 0x40 its size, 0x80 half of it */
	uint8_t columns, rows;          /* cells */
	uint8_t order;                  /* among the sprites: the greater ones over the others */
	uint8_t depth;                  /* against the layers' */
	uint8_t colours;                /* its colours, a palette of 16 */
	bool flip_x, flip_y;
	bool mirror_x, mirror_y;        /* half of it, and the same turned round */
	bool shadow;                    /* its last colour darkens what is under it */
};

struct screen
{
	struct screen_layer_state layer[LAYERS];
	uint16_t line_scroll[LAYER_LINES];    /* layer A's x scroll: the first line's for all of it, or each line's */
	bool scroll_by_lines;
	uint8_t tile_page[4];                 /* the tile pages a tile's colour picks from: bits 10-11 (bits 0-1) and
	                                         14-15 (bits 2-3) of the tile's whole number */
	bool flipped;                         /* the layers turned round */
	bool sprites_flipped;
	int16_t sprites_x, sprites_y;         /* where the sprites' 0, 0 is */
	uint8_t background_colours;           /* the palette whose first colour is behind everything, in palettes of 512 */
	uint8_t sprite_colours;               /* the first of the sprites' colours, in palettes of 16 */
	uint16_t colour[SCREEN_COLOURS];      /* blue, green, red, 5 bits each from the top */
	struct screen_sprite sprite[SCREEN_SPRITES];
	int sprites;                          /* how many it shows */
};

/* ---- what the game draws with ----

   The game's program (src/) reaches its screen by these, and says where in a layer's columns (0-63) and rows (0-31). How
   the cells and the colours are kept is this file's business and no one else's: the colours of the cells are in the order of
   the arcade's, because the original goes by one now and then where it follows a link that is nothing (game/memory.h,
   docs/native_video.md). The sprites it hands over are its state's (game.sprites). A layer goes round: past its last column is its first one, and so with its rows. */

/* What the game has on its screen. The cells' colours are the memory's: the runtime takes them from there when it draws the
   screen, and the ones here are old in between */
extern struct screen game_screen;

/* Where a layer has a cell: this file's own */
static inline uint32_t screen_cell(uint32_t column, uint32_t row)
{
	return (row & (LAYER_ROWS - 1u)) * LAYER_COLUMNS + (column & (LAYER_COLUMNS - 1u));
}

/* A cell is a tile and the colours it has: bits 6-7 are its palette and the others the rest of the tile's number */
static inline void set_cell_tile(uint32_t layer, uint32_t column, uint32_t row, uint32_t tile)
{
	game_screen.layer[layer].tile[screen_cell(column, row)] = (uint8_t)tile;
}

static inline void set_cell_colours(uint32_t layer, uint32_t column, uint32_t row, uint32_t colours)
{
	*memory_byte(MEMORY_COLOURS + layer * MEMORY_LAYER_TILES + screen_cell(column, row)) = (uint8_t)colours;
}

static inline uint8_t cell_colours(uint32_t layer, uint32_t column, uint32_t row)
{
	return *memory_byte(MEMORY_COLOURS + layer * MEMORY_LAYER_TILES + screen_cell(column, row));
}

static inline void draw_cell(uint32_t layer, uint32_t column, uint32_t row, uint32_t tile, uint32_t colours)
{
	set_cell_colours(layer, column, row, colours);
	set_cell_tile(layer, column, row, tile);
}

/* The tile of a cell with nothing in it */
#define BLANK_TILE 0x10u

static inline void erase_cell(uint32_t layer, uint32_t column, uint32_t row)
{
	draw_cell(layer, column, row, BLANK_TILE, 0u);
}

/* So many columns by so many rows of cells, from the one at the top left: a picture, its tiles row by row in the same
   colours; the same tile in all of them; nothing; or only their colours, or only their tile */
static inline void draw_cells(uint32_t layer, uint32_t column, uint32_t row, uint32_t columns, uint32_t rows,
	const uint8_t *tiles, uint32_t colours)
{
	for (uint32_t down = 0; down < rows; down++)
		for (uint32_t across = 0; across < columns; across++)
			draw_cell(layer, column + across, row + down, *tiles++, colours);
}

static inline void fill_cells(uint32_t layer, uint32_t column, uint32_t row, uint32_t columns, uint32_t rows,
	uint32_t tile, uint32_t colours)
{
	for (uint32_t down = 0; down < rows; down++)
		for (uint32_t across = 0; across < columns; across++)
			draw_cell(layer, column + across, row + down, tile, colours);
}

static inline void erase_cells(uint32_t layer, uint32_t column, uint32_t row, uint32_t columns, uint32_t rows)
{
	fill_cells(layer, column, row, columns, rows, BLANK_TILE, 0u);
}

static inline void colour_cells(uint32_t layer, uint32_t column, uint32_t row, uint32_t columns, uint32_t rows,
	uint32_t colours)
{
	for (uint32_t down = 0; down < rows; down++)
		for (uint32_t across = 0; across < columns; across++)
			set_cell_colours(layer, column + across, row + down, colours);
}

static inline void tile_cells(uint32_t layer, uint32_t column, uint32_t row, uint32_t columns, uint32_t rows, uint32_t tile)
{
	for (uint32_t down = 0; down < rows; down++)
		for (uint32_t across = 0; across < columns; across++)
			set_cell_tile(layer, column + across, row + down, tile);
}

static inline void erase_layer(uint32_t layer)
{
	erase_cells(layer, 0u, 0u, LAYER_COLUMNS, LAYER_ROWS);
}

/* The program's data, and the few variables of its state that keep a cell, have it as one number: read here into its
   column and its row, and made here for those variables. How far one cell is from another is a number too, across (from
   31 to the left to 32 to the right) and down */
#define CELL_NUMBERS 0x2000u        /* the text layer's first cell; A's and B's go on from its last */

static inline uint8_t cell_column(uint32_t number)
{
	return number & (LAYER_COLUMNS - 1u);
}

static inline uint8_t cell_row(uint32_t number)
{
	return number / LAYER_COLUMNS & (LAYER_ROWS - 1u);
}

static inline uint16_t cell_number(uint32_t layer, uint32_t column, uint32_t row)
{
	return (uint16_t)(CELL_NUMBERS + layer * LAYER_TILES + screen_cell(column, row));
}

static inline int cells_across(uint32_t distance)
{
	return (int)((distance + LAYER_COLUMNS / 2u - 1u) & (LAYER_COLUMNS - 1u)) - (LAYER_COLUMNS / 2 - 1);
}

static inline uint32_t cells_down(uint32_t distance)
{
	return (distance + LAYER_COLUMNS / 2u - 1u) / LAYER_COLUMNS;
}

/* ---- the colours: palettes of 16, 0 to 127. A colour past a palette's last one is of the next ---- */

static inline void set_colour(uint32_t palette, uint32_t number, uint32_t colour)
{
	game_screen.colour[(palette * PALETTE_COLOURS + number) % SCREEN_COLOURS] = (uint16_t)colour;
}

static inline uint16_t colour_of(uint32_t palette, uint32_t number)
{
	return game_screen.colour[(palette * PALETTE_COLOURS + number) % SCREEN_COLOURS];
}

/* so many palettes with all their colours the same */
static inline void fill_palettes(uint32_t palette, uint32_t palettes, uint32_t colour)
{
	for (uint32_t number = 0; number < palettes * PALETTE_COLOURS; number++)
		set_colour(palette, number, colour);
}

/* The program's data has a colour as one number: its palette and which of its 16 it is */
static inline uint8_t colour_palette(uint32_t number)
{
	return number / (2u * PALETTE_COLOURS) & (SCREEN_PALETTES - 1u);
}

static inline uint8_t colour_in_palette(uint32_t number)
{
	return number / 2u & (PALETTE_COLOURS - 1u);
}

/* ---- the sprites: 256, eight for each of the game's objects, which hold them by a pointer nothing else looks into ---- */

struct sprite_entry
{
	uint8_t flags;                  /* its form */
	uint8_t depth;                  /* its order among the sprites */
	uint16_t code;                  /* its picture */
	uint16_t y;
	uint16_t x;
	uint16_t zoom_y;
	uint16_t zoom_x;
	uint16_t priority_and_colour;
	struct object *borrowed_object; /* (the game's own: the object that lends the sprites from the ninth on) */
};

/* A sprite's form: how many columns (bits 0-1) and rows (2-3) of cells it has, 1, 2, 4 or 8, as the animations' data say
   it, and these */
enum sprite_form
{
	SPRITE_TURNED = 0x10,           /* turned round */
	SPRITE_UPSIDE_DOWN = 0x20,
	SPRITE_ONE_SIZE = 0x40,         /* as wide as it is high: its width is not looked at */
	SPRITE_SHOWN = 0x80
};

#define SPRITE_SHADOW 0x80          /* with a sprite's depth (set_sprite_colours): its last colour darkens what is under it */

static inline bool sprite_is_on(const struct sprite_entry *sprite)
{
	return sprite->flags != 0;
}

/* no picture, and no order among the others */
static inline void take_sprite_off(struct sprite_entry *sprite)
{
	sprite->flags = 0;
	sprite->depth = 0;
}

/* all of it, what the game keeps beside it too */
static inline void clear_sprite(struct sprite_entry *sprite)
{
	memset(sprite, 0, sizeof(*sprite));
}

static inline void set_sprite_picture(struct sprite_entry *sprite, uint32_t picture, uint32_t form)
{
	sprite->code = (uint16_t)picture;
	sprite->flags = (uint8_t)form;
}

/* its order among the sprites: the greater ones over the others; none with 0 */
static inline void set_sprite_order(struct sprite_entry *sprite, uint32_t order)
{
	sprite->depth = (uint8_t)order;
}

/* its colours, a palette of the sprites', and its depth against the layers', with bit 7 for a shadow */
static inline void set_sprite_colours(struct sprite_entry *sprite, uint32_t colours, uint32_t depth)
{
	sprite->priority_and_colour = (uint16_t)(depth << 8 | (colours & 0xFFu));
}

/* what a sprite was given: its picture and its form, where it is across, its height, and its colours with its depth over them */
static inline uint16_t sprite_picture_of(const struct sprite_entry *sprite)
{
	return sprite->code;
}

static inline uint8_t sprite_form_of(const struct sprite_entry *sprite)
{
	return sprite->flags;
}

static inline uint16_t sprite_x_of(const struct sprite_entry *sprite)
{
	return sprite->x;
}

static inline uint8_t sprite_height_of(const struct sprite_entry *sprite)
{
	return (uint8_t)sprite->zoom_y;
}

static inline uint16_t sprite_colours_of(const struct sprite_entry *sprite)
{
	return sprite->priority_and_colour;
}

static inline bool sprite_is_shadow(const struct sprite_entry *sprite)
{
	return (sprite->priority_and_colour & 0x8000u) != 0;
}

static inline void place_sprite(struct sprite_entry *sprite, uint32_t x, uint32_t y)
{
	sprite->y = (uint16_t)y;
	sprite->x = (uint16_t)x;
}

static inline void move_sprite(struct sprite_entry *sprite, uint32_t x, uint32_t y)
{
	sprite->y = (uint16_t)(sprite->y + y);
	sprite->x = (uint16_t)(sprite->x + x);
}

/* its size, NORMAL_SIZE its own and half of that twice it: both ways, for one whose form says SPRITE_ONE_SIZE; each way, for
   one that is not so any more; or one way alone */
static inline void set_sprite_height(struct sprite_entry *sprite, uint32_t size)
{
	sprite->zoom_y = (sprite->zoom_y & 0xFF00u) | (uint8_t)size;
}

static inline void set_sprite_width(struct sprite_entry *sprite, uint32_t size)
{
	sprite->zoom_x = (sprite->zoom_x & 0xFF00u) | (uint8_t)size;
}

static inline void set_sprite_size(struct sprite_entry *sprite, uint32_t size)
{
	set_sprite_height(sprite, size);
}

static inline void set_sprite_sizes(struct sprite_entry *sprite, uint32_t width, uint32_t height)
{
	sprite->flags &= (uint8_t)~SPRITE_ONE_SIZE;
	set_sprite_width(sprite, width);
	set_sprite_height(sprite, height);
}

/* ---- the picture ---- */

/* The picture: 0x00RRGGBB */
struct picture
{
	uint32_t pixels[SCREEN_WIDTH * SCREEN_HEIGHT];
};

/* Draws the screen, with the tiles and the sprites' cells of the assets (game/data.h) */
void screen_draw(const struct screen *screen, struct picture *picture);

/* A sprite as the game writes it, its eight words (struct sprite_entry), put among the ones the screen shows; one that is
   off (or has no order yet) is not */
void screen_take_sprite(struct screen *screen, const uint16_t words[8]);

/* The colours of the layers, the sprites and the background, from the game's two bytes of them: which palettes the
   background (bits 0-1), the sprites (2-3) and the text (4-5) have; and layers A (0-2) and B (3-5) */
void screen_choose_colours(struct screen *screen, uint8_t background_sprites_text, uint8_t layers);

/* FNV-1a over the picture's pixels, red, green and blue */
uint64_t picture_hash(const struct picture *picture);

#ifdef __cplusplus
}
#endif

#endif
