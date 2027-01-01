/**
 *    Name:        support.h
 *    Description: what the game (src/) uses besides its own C: its data from the assets, its screen, its cabinet, its
 *                 sound and its frames
 *    Version:     0.2.0
 *    Created:     06-11-2026
 *    Modified:    01-01-2027
 *    Author:      Sebastian Toyos
 *
 *    license:BSD-3-Clause
 *    The game's state is struct game (the generated state.h), a plain C structure: its fields are where the compiler puts them,
 *    so nothing depends on the order of the computer's bytes.
 *
 *    The game's data is game/program_data.h's: tables and records by name, with pointers where one leads to another.
 *
 *    The screen is game/screen.h's: the game puts a tile, a colour, a scroll on it by the numbers it knows them by.
 */
#ifndef GAME_SUPPORT_H
#define GAME_SUPPORT_H

#include "game/cabinet.h"
#include "game/data_names.h"
#include "game/game_stop.h"
#include "game/program_data.h"
#include "game/rules.h"
#include "game/screen.h"
#include "game/settings.h"

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <string.h>

#ifdef __cplusplus
extern "C" {
#endif

/* The cells of a row of a map, in each of the strips it goes over from the screen's left edge on */
struct map_row
{
	const uint16_t *cells[3];
};

/* ---- the screen (game/screen.h) ---- */

/* The scrolls: 9 bits of an x, 8 of a y. Layer A's x is its first line's when it does not scroll by lines */
static inline void set_line_scroll(uint32_t line, uint32_t x)
{
	game_screen.line_scroll[line & (LAYER_LINES - 1u)] = (uint16_t)(x & 0x1FFu);
}

static inline void scroll_layer_a(uint32_t x, uint32_t y)
{
	set_line_scroll(0u, x);
	game_screen.layer[LAYER_A].scroll_y = (uint16_t)(y & 0xFFu);
}

static inline void scroll_layer_b(uint32_t x, uint32_t y)
{
	game_screen.layer[LAYER_B].scroll_x = (uint16_t)(x & 0x1FFu);
	game_screen.layer[LAYER_B].scroll_y = (uint16_t)(y & 0xFFu);
}

static inline void scroll_layer_a_by_lines(bool on)
{
	game_screen.scroll_by_lines = on;
}

/* The picture turned round */
static inline void flip_layers(bool on)
{
	game_screen.flipped = on;
}

static inline void flip_sprites(bool on)
{
	game_screen.sprites_flipped = on;
}

/* Where the sprites' 0, 0 is */
static inline void place_sprites_x(uint32_t x)
{
	game_screen.sprites_x = (int16_t)x;
}

static inline void place_sprites_y(uint32_t y)
{
	game_screen.sprites_y = (int16_t)y;
}

/* The four tile pages a tile's colour picks from, a nibble each, the first the low one */
static inline void set_tile_pages(uint32_t first_two, uint32_t last_two)
{
	game_screen.tile_page[0] = first_two & 0x0Fu;
	game_screen.tile_page[1] = first_two >> 4 & 0x0Fu;
	game_screen.tile_page[2] = last_two & 0x0Fu;
	game_screen.tile_page[3] = last_two >> 4 & 0x0Fu;
}

/* The smaller, the nearer */
static inline void set_layer_depths(uint32_t text, uint32_t a, uint32_t b)
{
	game_screen.layer[LAYER_TEXT].depth = text & 0x3Fu;
	game_screen.layer[LAYER_A].depth = a & 0x3Fu;
	game_screen.layer[LAYER_B].depth = b & 0x3Fu;
}

/* Which palettes everything takes its colours from (screen_choose_colours) */
static inline void set_screen_colours(uint32_t background_sprites_text, uint32_t layers)
{
	screen_choose_colours(&game_screen, (uint8_t)background_sprites_text, (uint8_t)layers);
}

/* Everything in colours that are all black, and back */
static inline void blank_screen(void)
{
	set_screen_colours(0x3Fu, 0x36u);
}

static inline void show_screen(void)
{
	set_screen_colours(0x13u, 0x2Cu);
}

/* ---- the cabinet (game/cabinet.h) ---- */

/* The coins' switches, and a player's (0 to 3): a bit 0 while it is pressed (game/controls.h) */
uint32_t coin_switches(void);
uint32_t player_switches(uint32_t player);
/* 1 while the test mode's switch is on, else 0 */
uint32_t test_switch_held(void);
/* Bits 0 and 1: the coin counters */
void set_cabinet_outputs(uint32_t outputs);

/* ---- the sound ---- */

/* Plays a sound: its number in the high byte, its argument in the low one */
void play_sound(uint32_t sound);

/* ---- the frames ---- */

/* The game has nothing to do until its next frame: the screen is drawn, the frame's sprites are taken, the port does
   its part, and the game's own code of each frame runs; then it comes back */
void next_frame(void);

/* From here on each frame runs the game's frame routine, or does not */
void start_frames(void);
void stop_frames(void);

/* What the runtime calls (src/table.c) */
void boot(void);                    /* the start, and the game: it comes back when it is to start again (the options were left) */
void run_frame(void);               /* each frame's, from start_frames to stop_frames */
void sprites_taken(void);           /* each time the screen has taken the sprites */


/* ---- the screen's edges, as an object's x reads them ----
   The arcade shows objects with x 0040-017F (SCREEN_LEFT up to SCREEN_RIGHT); an object is put in a little past a
   side and taken away, stopped or turned back a little past one. The code's numbers for those places are written
   by the edge and how far past it they are (symbols.txt constant and window lines), so that a port with a wider
   screen moves them: SCREEN_MORE_LEFT and SCREEN_MORE_RIGHT are how much more it shows at each side (a port's
   console build, SIMPSONS_CONSOLE, sets screen_more_left and screen_more_right every frame), 0 on the arcade's. */
#define SCREEN_LEFT  0x40
#define SCREEN_RIGHT 0x180
#ifdef SIMPSONS_CONSOLE
extern int screen_more_left, screen_more_right;
#define SCREEN_MORE_LEFT  screen_more_left
#define SCREEN_MORE_RIGHT screen_more_right
#else
#define SCREEN_MORE_LEFT  0
#define SCREEN_MORE_RIGHT 0
#endif
/* The x 'margin' past the left edge (to its left) and past the right edge (the first x right of it); a negative
   margin is inside the screen */
#define PAST_LEFT(margin)  (SCREEN_LEFT - SCREEN_MORE_LEFT - (margin))
#define PAST_RIGHT(margin) (SCREEN_RIGHT + SCREEN_MORE_RIGHT + (margin))
/* How many x there are from PAST_LEFT(left_margin) up to PAST_RIGHT(right_margin): what the code compares an x less
   PAST_LEFT(left_margin) with, unsigned, to tell whether it is in between */
#define SCREEN_SPAN(left_margin, right_margin) (PAST_RIGHT(right_margin) - PAST_LEFT(left_margin))
/* Whether x is 'from' or right of it and left of 'to': x less 'from' below the range's length,
   unsigned in 16 bits (an x left of 0 is right of every other, as FFxx) */
#define X_BETWEEN(x, from, to) ((uint16_t)((x) - (from)) < (uint16_t)((to) - (from)))

#ifdef __cplusplus
}
#endif

/* where the C never goes: past a switch whose every case returns (C23's unreachable()) */
#ifndef unreachable
#if defined(_MSC_VER)
#define unreachable() __assume(0)
#else
#define unreachable() __builtin_unreachable()
#endif
#endif

#endif
