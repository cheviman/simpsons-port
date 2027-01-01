/**
 *    Name:        view.h
 *    Description: the ports' drawing of the game's screen: the same picture as screen_draw's, made for slow computers, and
 *                 with WIDE and the recolouring the console version asks for
 *    Version:     0.1.0
 *    Created:     01-01-2027
 *    Modified:    01-01-2027
 *    Author:      Sebastian Toyos
 *
 *    license:BSD-3-Clause
 *    The decompilation's own drawing (game/screen.h, runtime/src/screen.c) is the reference: with no WIDE and no
 *    recolouring the picture is the same pixel for pixel (tools/check_plays.py compares it with the recordings, and
 *    simpsons_game_headless --check-view with screen_draw itself, frame by frame). What is asked here holds from the
 *    next frame drawn on.
 */
#ifndef GAME_VIEW_H
#define GAME_VIEW_H

#include "game/screen.h"
#include "simpsons/state.h"

#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* The most columns WIDE adds to the arcade's 320, both sides together; and how many less than none a side may have (the
   other the more: a picture that ends where the arcade's black edges did) */
#define VIEW_MAX_MORE   176
#define VIEW_MAX_LESS   32
#define VIEW_MAX_WIDTH  (SCREEN_WIDTH + VIEW_MAX_MORE)

/* A layer's window with no ends */
#define VIEW_NO_FIRST   (-0x10000)
#define VIEW_NO_LAST    0x10000

/* The last picture drawn: 0x00RRGGBB, 'width' by SCREEN_HEIGHT with its rows one after another. The arcade's column 0 is
   its column 'left' */
struct view_picture
{
	const uint32_t *pixels;
	int width, left;
};

/* As when the program starts: an empty picture, no WIDE, no recolouring */
void view_reset(void);

void view_draw(const struct screen *screen);
struct view_picture view_picture(void);

/* ---- WIDE ---- */

/* So many columns more at each side: the layers' maps go on there (they are 512 pixels wide, a ring), and the sprites
   (their places go round every 1024) */
void view_set_wide(int left, int right);

/* Layer A or B shows its map from the arcade's column 'first' to 'last' alone: past them its ring holds the columns of
   another place. Only with a wider picture */
void view_set_layer_window(int layer, int first, int last);

/* The text's columns 'first' to 'last' alone, drawn 'across' columns further right: the players' boxes stay in the middle
   of a picture whose sides differ. Only with a wider picture */
void view_set_text(int across, int first, int last);

/* ---- the recolouring: some colours of some sprites' cells and of some tiles shown as others (Bart's shirt) ----

   The functions are of a colour as the screen has it (blue, green, red, 5 bits each) and of it alone: a colour is asked
   for once and kept until the recolouring is set again. The tables are the caller's and stay as it leaves them */

typedef uint16_t (*view_recolour)(uint16_t colour);

/* In the cells of a layer's map from one corner to the other, the tiles 'first_tile' to 'last_tile' (their whole
   numbers): their colours 'colours' (bit n: colour n of the 16) */
struct view_tile_rule
{
	uint8_t layer;
	uint8_t first_column, first_row, last_column, last_row;
	uint16_t first_tile, last_tile;
	uint16_t colours;
};

/* A cell's 16 x 16 pixels, a bit each: bit n of a row's byte n / 8 is its pixel n */
typedef uint8_t view_cell_mask[32];

struct view_recolouring
{
	view_recolour colour;               /* what a recoloured colour becomes */
	const uint16_t *cell_colours;       /* which of its 16 colours, for each of the SPRITE_CELL_NUMBERS cells (bit n), */
	const uint32_t *cell_palettes;      /* only in the sprites that have these palettes (bit n: the sprites' palette n) */
	const uint16_t *cell_shades;        /* the cell's pixels in the shade: 0 none, else one more than its mask's place, */
	const view_cell_mask *shade_masks;
	const uint16_t *cell_keeps;         /* and the ones left as they are (another figure's, in the same colours) */
	const view_cell_mask *keep_masks;
	int shade_number;                   /* the shade is 'shade' of this colour of the sprite's palette */
	view_recolour shade;
	const struct view_tile_rule *tiles;
	int tile_rules;
};

/* NULL turns it off */
void view_set_recolouring(const struct view_recolouring *recolouring);

/* The sides, the layers' columns and the text's, in a save state (simpsons/state.h): its next frame is drawn as they were */
void view_state(simpsons_state *state);

#ifdef __cplusplus
}
#endif

#endif
