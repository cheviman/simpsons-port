/**
 *    Name:        video/clear.c
 *    Description: clearing the three tile layers and the sprites
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    01-01-2027
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (Konami, 1991), decompiled into C by tools/decompile.py with the names of
 *    symbols.txt.
 */
#include "game.h"

/* Clears the three tile layers. */
void clear_tile_layers(void)
{
	clear_layer_a();
	clear_layer_b();
	clear_text_layer();
}

/* Clears layer A: its tiles blank (16) and its colours 0. */
void clear_layer_a(void)
{
	erase_layer(LAYER_A);
}

/* Clears layer B: its tiles blank (16) and its colours 0. */
void clear_layer_b(void)
{
	erase_layer(LAYER_B);
}

/* Clears the text layer's 36 visible columns of its 32 rows and fills the two columns at each side with
   a border tile. */
void clear_text_layer(void)
{
	erase_cells(LAYER_TEXT, 14, 0, 36, LAYER_ROWS);
	fill_cells(LAYER_TEXT, 12, 0, 2, LAYER_ROWS, 0x3F, 0);
	fill_cells(LAYER_TEXT, 50, 0, 2, LAYER_ROWS, 0x3F, 0);
	/* (a new screen: nothing has been thrown in it) */
	game.last_throw.x = 0;
	game.last_throw.y = 0;
	game.last_throw.z = 0;
}

/* Clears all the sprites. */
void clear_sprites(void)
{
	for (uint16_t number = 0; number < SCREEN_SPRITES; number++)
		clear_sprite(&game.sprites[number]);
}
