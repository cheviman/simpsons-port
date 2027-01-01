/**
 *    Name:        view.c
 *    Description: the ports' drawing of the game's screen (game/view.h)
 *    Version:     0.1.0
 *    Created:     01-01-2027
 *    Modified:    01-01-2027
 *    Author:      Sebastian Toyos
 *
 *    license:BSD-3-Clause
 *    What the picture is made of is in runtime/src/screen.c, which this follows; how it is made is what changes:
 *
 *    The pixels are colours from the start (0x00RRGGBB) and there is one pass: no numbers of colours to look up at the end
 *    and no second map of what covers what. What a pixel has to remember goes in its free top byte: the layer on top of it,
 *    whether a sprite has it, whether it is darkened. Only the layer on top matters, because a sprite behind a layer is
 *    behind the nearer ones too: so a layer's pixel is written and nothing is read.
 *
 *    The sprites' order is kept while the game's does not change (its way of sorting compares them all with each other).
 */
#include "game/view.h"

#include "game/pictures.h"

#include <string.h>

/* The sprites and the layers count their lines from 16 above the picture */
#define TOP             16
#define BOTTOM          (TOP + SCREEN_HEIGHT - 1)
#define RIGHT           (SCREEN_WIDTH - 1)
#define MAP_WIDTH       (LAYER_COLUMNS * 8)
#define MAP_HEIGHT      (LAYER_ROWS * 8)

/* A pixel's top byte. The layers from the farthest to the nearest: 1, 2, 4 */
#define LAYER_MARK(at)  (0x01000000u << (at))
#define DARKENED        0x08000000u
#define SPRITE_THERE    0x10000000u
#define COLOUR_PART     0x00FFFFFFu

/* Where the layers' first column is on their maps, to the right of the scroll */
static const int k_left[LAYERS] = { 96, 90, 90 };

struct window
{
	int first, last;
};

/* What is asked for, and what the picture being drawn has of it */
struct wide
{
	int left, right, text_across;
	struct window layer[LAYERS];
};

static const struct wide k_arcade = { 0, 0, 0, { { VIEW_NO_FIRST, VIEW_NO_LAST }, { VIEW_NO_FIRST, VIEW_NO_LAST },
	{ VIEW_NO_FIRST, VIEW_NO_LAST } } };
static struct wide g_asked = { 0, 0, 0, { { VIEW_NO_FIRST, VIEW_NO_LAST }, { VIEW_NO_FIRST, VIEW_NO_LAST },
	{ VIEW_NO_FIRST, VIEW_NO_LAST } } };
static struct wide g_wide;

static uint32_t g_pixels[VIEW_MAX_WIDTH * SCREEN_HEIGHT];
static int g_width = SCREEN_WIDTH, g_left;

/* The screen's colours as the picture's; the recoloured ones; and each palette's shade */
static uint32_t g_colours[SCREEN_COLOURS], g_recoloured[SCREEN_COLOURS], g_shades[SCREEN_PALETTES];
static uint16_t g_colours_of[SCREEN_COLOURS];    /* (the screen's colours they were made of) */
static bool g_colours_made;
static struct view_recolouring g_recolouring;

/* ---- the colours ---- */

/* A colour's 5 bits as 8, and those 8 darkened (0.6 of them), by their 5 */
static uint32_t eight_bits(uint32_t five)
{
	return five << 3 | five >> 2;
}

static uint32_t picture_colour(uint32_t colour)
{
	return eight_bits(colour & 31) << 16 | eight_bits(colour >> 5 & 31) << 8 | eight_bits(colour >> 10 & 31);
}

static inline uint32_t darkened(uint32_t pixel)
{
	static const uint8_t k_darkened[32] = { 0, 4, 9, 14, 19, 24, 29, 34, 39, 44, 49, 54, 59, 64, 69, 73, 79, 84, 88,
		93, 99, 103, 108, 113, 118, 123, 128, 133, 138, 143, 148, 153 };

	return (uint32_t)k_darkened[pixel >> 19 & 31] << 16 | (uint32_t)k_darkened[pixel >> 11 & 31] << 8
		| k_darkened[pixel >> 3 & 31];
}

/* The colours that changed since the last picture */
static void make_colours(const struct screen *screen)
{
	if (g_colours_made && !memcmp(g_colours_of, screen->colour, sizeof(g_colours_of)))
		return;
	for (int number = 0; number < SCREEN_COLOURS; number++)
	{
		const uint16_t colour = screen->colour[number];

		if (g_colours_made && colour == g_colours_of[number])
			continue;
		g_colours_of[number] = colour;
		g_colours[number] = picture_colour(colour);
		if (g_recolouring.colour)
			g_recoloured[number] = picture_colour(g_recolouring.colour(colour & 0x7FFF));
		if (g_recolouring.shade && number % PALETTE_COLOURS == (g_recolouring.shade_number & 15))
			g_shades[number / PALETTE_COLOURS] = picture_colour(g_recolouring.shade(colour & 0x7FFF));
	}
	g_colours_made = true;
}

/* ---- the layers ---- */

/* The number, among all the tiles of the assets, of the one a layer has at a cell */
static inline int whole_tile(const struct screen *screen, const struct screen_layer_state *layer, int cell)
{
	const int colour = layer->colour[cell], page = screen->tile_page[(colour >> 2) & 3];

	return (layer->tile[cell] | (colour & 0x33) << 8 | (page & 3) << 10 | (page >> 2) << 14) % (int)TILE_NUMBERS;
}

static inline bool tile_is_empty(const uint32_t *tile)
{
	return !(tile[0] | tile[1] | tile[2] | tile[3] | tile[4] | tile[5] | tile[6] | tile[7]);
}

/* (none of a row's eight pixels is its tile's first colour, the one that is not drawn) */
static inline bool row_is_full(uint32_t row)
{
	return ((row | row >> 1 | row >> 2 | row >> 3) & 0x11111111u) == 0x11111111u;
}

/* The colours of a tile's palette that the recolouring changes */
static unsigned tile_recoloured(int number, int cell, int tile)
{
	unsigned colours = 0;

	for (int index = 0; index < g_recolouring.tile_rules; index++)
	{
		const struct view_tile_rule *rule = &g_recolouring.tiles[index];
		const int column = cell % LAYER_COLUMNS, row = cell / LAYER_COLUMNS;

		if (rule->layer == number && column >= rule->first_column && column <= rule->last_column && row >= rule->first_row
			&& row <= rule->last_row && tile >= rule->first_tile && tile <= rule->last_tile)
			colours |= rule->colours;
	}
	return colours;
}

/* 'run' pixels of a row of a tile from its column 'column' on, to the right or, with a 'step' of -1, to the left */
static inline void draw_tile_run(uint32_t *pixels, int run, uint32_t row, int column, int step, const uint32_t *colours,
	uint32_t mark)
{
	if (run == 8 && step > 0 && row_is_full(row))
	{
		pixels[0] = colours[row & 15] | mark;
		pixels[1] = colours[row >> 4 & 15] | mark;
		pixels[2] = colours[row >> 8 & 15] | mark;
		pixels[3] = colours[row >> 12 & 15] | mark;
		pixels[4] = colours[row >> 16 & 15] | mark;
		pixels[5] = colours[row >> 20 & 15] | mark;
		pixels[6] = colours[row >> 24 & 15] | mark;
		pixels[7] = colours[row >> 28] | mark;
		return;
	}
	for (int index = 0; index < run; index++, column += step)
	{
		const unsigned colour = (row >> (4 * column)) & 15;

		if (colour)
			pixels[index] = colours[colour] | mark;
	}
}

/* A layer over what is drawn. The screen flipped is the screen turned round: its pixel at x, y is the one at the opposite
   side */
static void draw_layer(const struct screen *screen, int number, uint32_t mark)
{
	const struct screen_layer_state *layer = &screen->layer[number];
	const bool by_lines = number == LAYER_A && screen->scroll_by_lines, flipped = screen->flipped;
	const bool rules = g_recolouring.colour && g_recolouring.tile_rules;
	const int step = flipped ? -1 : 1, across = number == LAYER_TEXT ? g_wide.text_across : 0;
	const struct window *window = &g_wide.layer[number];
	int first = -g_wide.left, last = RIGHT + g_wide.right, lines;

	if (first < window->first + across)
		first = window->first + across;
	if (last > window->last + across)
		last = window->last + across;
	for (int y = TOP; y <= BOTTOM; y += lines)
	{
		const int line = flipped ? LAYER_LINES - 1 - y : y;
		const int scroll_x = number == LAYER_A ? screen->line_scroll[by_lines ? line : 0] : layer->scroll_x;
		const int map_y = (line + layer->scroll_y) & (MAP_HEIGHT - 1);
		uint32_t *const there = &g_pixels[(y - TOP) * g_width + g_left];
		int map_x = ((flipped ? RIGHT - (first - across) : first - across) + k_left[number] + scroll_x) & (MAP_WIDTH - 1);
		int run;

		/* (the lines of the same row of tiles together, while they scroll together) */
		lines = by_lines ? 1 : flipped ? (map_y & 7) + 1 : 8 - (map_y & 7);
		if (lines > BOTTOM - y + 1)
			lines = BOTTOM - y + 1;
		for (int x = first; x <= last; x += run, map_x = (map_x + step * run) & (MAP_WIDTH - 1))
		{
			const int cell = (map_y >> 3) * LAYER_COLUMNS + (map_x >> 3), number_there = whole_tile(screen, layer, cell);
			const uint32_t *tile = picture_tile((uint32_t)number_there), *colours;
			uint32_t mixed[PALETTE_COLOURS];
			unsigned changed;

			run = flipped ? (map_x & 7) + 1 : 8 - (map_x & 7);
			if (run > last - x + 1)
				run = last - x + 1;
			if (tile_is_empty(tile))
				continue;
			colours = &g_colours[PALETTE_COLOURS * ((layer->colours + (layer->colour[cell] >> 6)) % SCREEN_PALETTES)];
			if (rules && (changed = tile_recoloured(number, cell, number_there)) != 0)
			{
				for (int colour = 0; colour < PALETTE_COLOURS; colour++)
					mixed[colour] = changed >> colour & 1 ? g_recoloured[colours - g_colours + colour] : colours[colour];
				colours = mixed;
			}
			for (int index = 0; index < lines; index++)
			{
				const uint32_t row = tile[(map_y + step * index) & 7];

				if (row)
					draw_tile_run(&there[index * g_width + x], run, row, map_x & 7, step, colours, mark);
			}
		}
	}
}

/* ---- the sprites ---- */

/* How a sprite's pixels go over what is there */
struct sprite_look
{
	int palette;                    /* of the screen's, */
	int number;                     /* and of the sprites' 32 */
	uint32_t behind;                /* the marks it does not go over */
	bool shadow;
};

/* (hidden or not, the pixel is the sprite's: what is farther does not show there) */
static inline void draw_solid(uint32_t *pixel, uint32_t colour, uint32_t behind)
{
	const uint32_t there = *pixel;

	*pixel = (there & behind ? there : colour) | SPRITE_THERE;
}

static inline void draw_shadow(uint32_t *pixel, uint32_t behind)
{
	const uint32_t there = *pixel;

	if (!(there & (behind | DARKENED)))
		*pixel = (there & ~COLOUR_PART) | darkened(there) | DARKENED;
}

/* A stretch of the sixteen pixels of a cell, across or down, on the screen's 'low' to 'high': where it starts and ends
   there, and the cell's pixel at the start and what it moves by, in 65536ths */
struct cell_span
{
	int first, last;
	int32_t from, step;
};

static bool span_of(struct cell_span *span, int at, int size, bool flip, int low, int high)
{
	if (size < 1)
		return false;
	span->first = at;
	span->last = at + size - 1;
	if (span->first > high || span->last < low)
		return false;
	span->step = size == CELL_SIDE ? 1 << 16 : (CELL_SIDE << 16) / size;
	span->from = 0;
	if (span->first < low)
	{
		span->from = (low - span->first) * span->step;
		span->first = low;
	}
	if (span->last > high)
		span->last = high;
	if (flip)
	{
		span->from = (size - 1) * span->step - span->from;
		span->step = -span->step;
	}
	return true;
}

/* A row of a cell, at its own size or at another */
static inline void draw_cell_run(uint32_t *pixels, const struct cell_span *across, uint64_t row, const uint32_t *colours,
	const struct sprite_look *look)
{
	const int count = across->last - across->first + 1;
	const uint32_t behind = look->behind;
	const unsigned shadow = look->shadow ? 15 : 16;    /* (16: no colour is) */
	int32_t from = across->from;

	for (int index = 0; index < count; index++, from += across->step)
	{
		const unsigned colour = (unsigned)(row >> (4 * (from >> 16))) & 15;

		if (!colour)
			continue;
		if (colour != shadow)
			draw_solid(&pixels[index], colours[colour], behind);
		else
			draw_shadow(&pixels[index], behind);
	}
}

/* A row of a mask of the recolouring's: bit n is its pixel n */
static unsigned mask_row(const uint16_t *places, const view_cell_mask *masks, int cell, int row)
{
	const int place = places && masks ? places[cell] : 0;

	return place ? (unsigned)(masks[place - 1][2 * row] | masks[place - 1][2 * row + 1] << 8) : 0u;
}

/* The same for a cell of the recolouring's: each pixel its own, recoloured, in the shade, or kept */
static void draw_recoloured_run(uint32_t *pixels, const struct cell_span *across, uint64_t row, int cell, int cell_row,
	const struct sprite_look *look)
{
	const uint32_t *colours = &g_colours[PALETTE_COLOURS * look->palette];
	const uint32_t *others = &g_recoloured[PALETTE_COLOURS * look->palette];
	const unsigned changed = g_recolouring.cell_colours ? g_recolouring.cell_colours[cell] : 0u;
	const unsigned keep = mask_row(g_recolouring.cell_keeps, g_recolouring.keep_masks, cell, cell_row);
	const unsigned shade = mask_row(g_recolouring.cell_shades, g_recolouring.shade_masks, cell, cell_row) & ~keep;
	int32_t from = across->from;

	for (int x = across->first; x <= across->last; x++, from += across->step, pixels++)
	{
		const int column = from >> 16;
		const unsigned colour = (unsigned)(row >> (4 * column)) & 15;

		if (!colour)
			continue;
		if (colour == 15 && look->shadow)
			draw_shadow(pixels, look->behind);
		else
			draw_solid(pixels, shade >> column & 1 ? g_shades[look->palette]
				: changed >> colour & 1 && !(keep >> column & 1) ? others[colour] : colours[colour], look->behind);
	}
}

/* A cell, 'width' by 'height' pixels on the screen */
static void draw_sprite_cell(int cell, bool flip_x, bool flip_y, int left, int top, int width, int height,
	const struct sprite_look *look)
{
	const uint32_t *colours = &g_colours[PALETTE_COLOURS * look->palette];
	struct cell_span across, down;
	const uint64_t *cell_rows;
	uint32_t *pixels;
	bool recoloured;

	if (!span_of(&across, left, width, flip_x, -g_wide.left, RIGHT + g_wide.right)
		|| !span_of(&down, top, height, flip_y, TOP, BOTTOM))
		return;
	cell %= (int)SPRITE_CELL_NUMBERS;
	cell_rows = picture_cell((uint32_t)cell);
	recoloured = g_recolouring.colour && g_recolouring.cell_palettes
		&& (g_recolouring.cell_palettes[cell] >> look->number & 1);
	pixels = &g_pixels[(down.first - TOP) * g_width + g_left + across.first];
	for (int y = down.first; y <= down.last; y++, down.from += down.step, pixels += g_width)
	{
		const uint64_t row = cell_rows[down.from >> 16];

		if (!row)
			continue;
		if (recoloured)
			draw_recoloured_run(pixels, &across, row, cell, down.from >> 16, look);
		else
			draw_cell_run(pixels, &across, row, colours, look);
	}
}

/* Which of a sprite's columns, or rows, is drawn at its place 'at' of 'count', and whether it is turned round */
static int cell_at(int at, int count, bool flip, bool turned_half, bool mirror, bool *turned)
{
	*turned = mirror ? turned_half : flip;
	return *turned ? count - 1 - at : at;
}

static int scaled(int zoom, int cells)
{
	return (zoom * cells + (1 << 11)) >> 12;
}

/* How much a cell of a size takes, 0x40 its own */
static int zoom_of(int size)
{
	return size ? (0x400000 + (size >> 1)) / size : 0x800000;
}

static void draw_sprite(const struct screen *screen, const struct sprite_entry *sprite, uint32_t behind)
{
	/* (the cells of a picture are numbered by halving: the bits of the column in 0, 2 and 4, the row's in 1, 3 and 5) */
	static const uint8_t k_column[8] = { 0, 1, 4, 5, 16, 17, 20, 21 };
	static const uint8_t k_row[8] = { 0, 2, 8, 10, 32, 34, 40, 42 };
	const int picture = sprite->picture;
	const int first_column = (picture & 1) | (picture >> 1 & 2) | (picture >> 2 & 4);
	const int first_row = (picture >> 1 & 1) | (picture >> 2 & 2) | (picture >> 3 & 4);
	const int columns = 1 << (sprite->form & 3), rows = 1 << (sprite->form >> 2 & 3);
	const int zoom_y = zoom_of(sprite->height), zoom_x = sprite->form & SPRITE_ONE_SIZE ? zoom_y : zoom_of(sprite->width);
	const struct sprite_look look = { (screen->sprite_colours + sprite->colours) % SCREEN_PALETTES, sprite->colours & 31,
		behind | SPRITE_THERE, sprite->shadow };
	const bool flip_x = ((sprite->form & SPRITE_TURNED) != 0) != screen->sprites_flipped;
	const bool flip_y = ((sprite->form & SPRITE_UPSIDE_DOWN) != 0) != (screen->sprites_flipped && !sprite->mirror_y);
	int x = screen->sprites_flipped ? -sprite->x : sprite->x, y = screen->sprites_flipped ? sprite->y : -sprite->y;

	/* the places go round every 1024 */
	x = (x - screen->sprites_x) & 1023;
	y = (y - screen->sprites_y) & 1023;
	if (x >= 640)
		x -= 1024;
	if (y >= 512)
		y -= 1024;
	x -= 43 + ((zoom_x * columns) >> 13);
	y -= 23 + ((zoom_y * rows) >> 13);
	if (x > RIGHT + g_wide.right || y > BOTTOM || x + scaled(zoom_x, columns) <= -g_wide.left || y + scaled(zoom_y, rows) <= TOP)
		return;

	for (int row = 0; row < rows; row++)
	{
		const int top = y + scaled(zoom_y, row), height = y + scaled(zoom_y, row + 1) - top;
		bool turned_y;
		const int row_there = cell_at(row, rows, flip_y, !flip_y != (2 * row >= rows), sprite->mirror_y,
			&turned_y);

		for (int column = 0; column < columns; column++)
		{
			const int left = x + scaled(zoom_x, column), width = x + scaled(zoom_x, column + 1) - left;
			bool turned_x;
			const int column_there = cell_at(column, columns, flip_x, 2 * column >= columns,
				sprite->mirror_x, &turned_x);
			const int cell = (picture & ~0x3F) + k_column[(column_there + first_column) & 7]
				+ k_row[(row_there + first_row) & 7];

			draw_sprite_cell(cell, turned_x, turned_y, left, top, width, height, &look);
			/* (the shadows: a mirrored sprite one cell high is drawn again upside down) */
			if (sprite->mirror_y && rows == 1)
				draw_sprite_cell(cell, turned_x, !turned_y, left, top, width, height, &look);
		}
	}
}

/* The sprites from the farthest to the nearest, by their order. Those that share an order are in the order this way of
   sorting leaves them in (runtime/src/screen.c): made again only when the sprites' orders are not the last picture's */
static const uint8_t *sorted_sprites(const struct screen *screen)
{
	static uint8_t sorted[SCREEN_SPRITES], orders[SCREEN_SPRITES];
	static int made = -1;
	const int count = screen->sprites;
	bool same = made == count;

	for (int index = 0; index < count; index++)
		if (orders[index] != screen->sprite[index].order)
		{
			orders[index] = screen->sprite[index].order;
			same = false;
		}
	if (same)
		return sorted;
	made = count;
	for (int index = 0; index < count; index++)
		sorted[index] = (uint8_t)index;
	for (int index = 0; index < count - 1; index++)
		for (int other = index + 1; other < count; other++)
			if (orders[sorted[index]] <= orders[sorted[other]])
			{
				const uint8_t swapped = sorted[index];

				sorted[index] = sorted[other];
				sorted[other] = swapped;
			}
	return sorted;
}

/* The nearest first */
static void draw_sprites(const struct screen *screen, const int depth[LAYERS])
{
	const uint8_t *sorted = sorted_sprites(screen);

	for (int index = screen->sprites - 1; index >= 0; index--)
	{
		const struct sprite_entry *sprite = &screen->sprite[sorted[index]];
		uint32_t behind = 0;

		for (int at = 0; at < LAYERS; at++)
			if (sprite->depth > depth[at])
				behind |= LAYER_MARK(at);
		draw_sprite(screen, sprite, behind);
	}
}

/* ---- the picture ---- */

void view_draw(const struct screen *screen)
{
	int order[LAYERS], depth[LAYERS];
	uint32_t background;
	int count;

	g_wide = g_asked.left || g_asked.right ? g_asked : k_arcade;
	g_width = SCREEN_WIDTH + g_wide.left + g_wide.right;
	g_left = g_wide.left;
	count = g_width * SCREEN_HEIGHT;
	make_colours(screen);

	for (int number = 0; number < LAYERS; number++)
	{
		order[number] = number;
		depth[number] = screen->layer[number].depth;
	}
	/* the farthest first */
	for (int one = 0; one < LAYERS - 1; one++)
		for (int other = one + 1; other < LAYERS; other++)
			if (depth[one] < depth[other])
			{
				const int swapped = depth[one], number = order[one];

				depth[one] = depth[other];
				depth[other] = swapped;
				order[one] = order[other];
				order[other] = number;
			}

	background = g_colours[512 * screen->background_colours];
	for (int index = 0; index < count; index++)
		g_pixels[index] = background;
	for (int at = 0; at < LAYERS; at++)
		draw_layer(screen, order[at], LAYER_MARK(at));
	draw_sprites(screen, depth);
	for (int index = 0; index < count; index++)
		g_pixels[index] &= COLOUR_PART;
}

struct view_picture view_picture(void)
{
	const struct view_picture picture = { g_pixels, g_width, g_left };

	return picture;
}

void view_reset(void)
{
	g_asked = k_arcade;
	g_width = SCREEN_WIDTH;
	g_left = 0;
	memset(g_pixels, 0, sizeof(g_pixels));
	view_set_recolouring(NULL);
}

/* ---- what the ports ask for ---- */

void view_set_wide(int left, int right)
{
	const int most = VIEW_MAX_MORE + VIEW_MAX_LESS;

	g_asked.left = left < -VIEW_MAX_LESS ? -VIEW_MAX_LESS : left > most ? most : left;
	g_asked.right = right < -VIEW_MAX_LESS ? -VIEW_MAX_LESS : right;
	if (g_asked.left + g_asked.right > VIEW_MAX_MORE)
		g_asked.right = VIEW_MAX_MORE - g_asked.left;
	if (g_asked.left + g_asked.right < 0)
		g_asked.left = g_asked.right = 0;    /* (never narrower than the arcade's) */
}

void view_set_layer_window(int layer, int first, int last)
{
	if (layer == LAYER_A || layer == LAYER_B)
	{
		g_asked.layer[layer].first = first;
		g_asked.layer[layer].last = last;
	}
}

void view_set_text(int across, int first, int last)
{
	g_asked.text_across = across;
	g_asked.layer[LAYER_TEXT].first = first;
	g_asked.layer[LAYER_TEXT].last = last;
}

void view_state(simpsons_state *state)
{
	simpsons_state_bytes(state, &g_asked, sizeof(g_asked));
}

void view_set_recolouring(const struct view_recolouring *recolouring)
{
	if (recolouring && recolouring->colour)
		g_recolouring = *recolouring;
	else
		memset(&g_recolouring, 0, sizeof(g_recolouring));
	g_colours_made = false;    /* (all of them again) */
}
