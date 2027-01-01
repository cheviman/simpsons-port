# The screen

The game says what is on its screen in the screen's own terms, and `runtime/src/screen.c` draws it. All there is to a picture is one
plain structure, `struct screen` (`runtime/include/game/screen.h`):

- **Three layers** of 64 x 32 tiles of 8 x 8 pixels: the text, which stays still, and A and B, which scroll and go round. Each has a
  depth and its first colour.
- **Up to 256 sprites**: a picture of 1, 2, 4 or 8 by as many cells of 16 x 16 pixels about its centre, with a size, turned round or
  mirrored, a depth against the layers and an order among the sprites. The last of a sprite's 16 colours can be a shadow.
- **2048 colours** of 15 bits, in palettes of 16.

The tiles and the cells are the assets' sheets (`runtime/include/game/pictures.h`), each loaded on its own; an index says which sheet
has the one a number names.

## The picture

`screen_draw` makes a picture of 320 x 224, in integers:

1. The background's colour everywhere.
2. The three layers, the farthest first, each without the first of its 16 colours. Every pixel remembers which layers cover it.
3. The sprites, the nearest first. A pixel of a sprite is not drawn where a nearer sprite was, nor over the layers its depth puts it
   behind, but it still hides the farther sprites there. A shadow darkens what is under it, once.
4. The colours become the picture's, the darkened ones at 0.6.

A row of a tile or of a cell is taken whole, and an empty one is passed at once, for the slow computers.

## What the game draws with

| | |
|---|---|
| `draw_cell(layer, column, row, tile, colours)` | a cell: its tile and its colours |
| `set_cell_tile`, `set_cell_colours` | half of one |
| `erase_cell`, `erase_cells`, `erase_layer` | nothing there |
| `draw_cells(layer, column, row, columns, rows, tiles, colours)` | a picture, its tiles row by row |
| `fill_cells`, `colour_cells`, `tile_cells` | the same tile and colours, the same colours, or the same tile, in so many columns and rows |
| `set_colour(palette, number, colour)`, `colour_of`, `fill_palettes`, `set_screen_colours` | the colours, 16 a palette, and which of them each part of the screen takes |
| `set_sprite_picture`, `set_sprite_colours`, `set_sprite_order`, `place_sprite`, `move_sprite`, `set_sprite_size`... | a sprite |
| `scroll_layer_a`, `scroll_layer_b`, `set_line_scroll` | where a layer is; layer A, line by line too |
| `set_layer_depths`, `place_sprites_x`, `flip_layers`... | what goes over what, where the sprites start, the screen turned round |

A layer is `LAYER_TEXT`, `LAYER_A` or `LAYER_B`; a cell, its column (0 to 63) and its row (0 to 31). **Going past an edge is the
layer's business**: column 64 is column 0 of the same row, and row 32 is row 0, so that who draws a map as it scrolls only counts on.

## The floor's map

What an object stands on is a map of its own, `game.floor_map`: 64 x 32 cells of 8 pixels, a byte each (the floor's height, what goes
over the sprites there, and whether there is floor at all). It is filled from the same maps as the layer the camera goes by, a column at
a time as the layer moves across, and `FLOOR_CELL_AT(column, row)` goes round at every edge.

## The frame

When the game has nothing left to do it calls `next_frame`, which, in this order:

1. draws the screen, with the sprites taken at the last frame;
2. takes the sprites the game's state has now (`game.sprites`), for the next one;
3. counts the frame and hands it to the port: the sound of the frame is closed and the controls change;
4. calls `game_sprites_taken` (the game may write sprites again);
5. once `start_frames` has been called, runs the game's own frame (`game_frame_routine`).
