/**
 *    Name:        video/background_maps.c
 *    Description: the tile layers' maps: the edges drawn as they scroll, whole layers, the floor map, tile pictures, the tile banks
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    01-01-2027
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (Konami, 1991), decompiled into C by tools/decompile.py with the names of
 *    symbols.txt.
 */
#include "game.h"

/* Marks to draw a column of each tile layer when its scroll x crossed 8 pixels since last frame, and a row
   when its scroll y did; and the floor map's, from the floor layer. */
static void mark_scrolled_layer_edges(void)
{
	if (game.layer_a_edges_on)
	{
		if (game.layer_columns_on && ((game.layer_a_last_scroll_x == 0 && game.layer_a_scroll_x != 0) || ((game.layer_a_scroll_x ^ game.layer_a_last_scroll_x) & 8)))
		{
			game.layer_columns_to_draw |= 2;
			if (game.camera_main_layer == 0)
				game.layer_columns_to_draw |= 4;
		}
		if (game.layer_rows_on && ((game.layer_a_last_scroll_y == 0 && game.layer_a_scroll_y != 0) || ((game.layer_a_scroll_y ^ game.layer_a_last_scroll_y) & 8)))
		{
			game.layer_rows_to_draw |= 2;
			if (game.camera_main_layer == 0)
				game.layer_rows_to_draw |= 4;
		}
	}
	if (game.layer_b_edges_on)
	{
		if (game.layer_columns_on && ((game.layer_b_last_scroll_x == 0 && game.layer_b_scroll_x != 0) || ((game.layer_b_scroll_x ^ game.layer_b_last_scroll_x) & 8)))
		{
			game.layer_columns_to_draw |= 1;
			if (game.camera_main_layer != 0)
				game.layer_columns_to_draw |= 4;
		}
		if (game.layer_rows_on && ((game.layer_b_last_scroll_y == 0 && game.layer_b_scroll_y != 0) || ((game.layer_b_scroll_y ^ game.layer_b_last_scroll_y) & 8)))
		{
			game.layer_rows_to_draw |= 1;
			if (game.camera_main_layer != 0)
				game.layer_rows_to_draw |= 4;
		}
	}
}

/* Draws the marked columns, one a frame unless draw_all_layer_edges is set. */
static void draw_marked_layer_columns(void)
{
	uint8_t edge_bit = 4;

	for (uint8_t edge_number = 3; edge_number != 0; edge_number--)
	{
		if (edge_bit & game.layer_columns_to_draw)
		{
			switch (edge_number)
			{
			case DRAW_FLOOR_MAP_COLUMN:
			case DRAW_FLOOR_MAP_COLUMN_2:
				draw_floor_map_column();
				break;
			case DRAW_LAYER_B_COLUMN:
				draw_layer_b_column();
				break;
			case DRAW_LAYER_A_COLUMN:
				draw_layer_a_column();
				break;
			}
			game.layer_columns_to_draw &= ~edge_bit;
			if (!game.draw_all_layer_edges)
				break;
		}
		edge_bit >>= 1;
	}
}

/* Draws the marked rows, one a frame unless draw_all_layer_edges is set. */
static void draw_marked_layer_rows(void)
{
	uint8_t edge_bit = 4;

	for (uint8_t edge_number = 3; edge_number != 0; edge_number--)
	{
		if (edge_bit & game.layer_rows_to_draw)
		{
			switch (edge_number)
			{
			case DRAW_FLOOR_MAP_ROW:
			case DRAW_FLOOR_MAP_ROW_2:
				draw_floor_map_row();
				break;
			case DRAW_LAYER_B_ROW:
				draw_layer_b_row();
				break;
			case DRAW_LAYER_A_ROW:
				draw_layer_a_row();
				break;
			}
			game.layer_rows_to_draw &= ~edge_bit;
			if (!game.draw_all_layer_edges)
				break;
		}
		edge_bit >>= 1;
	}
}

/* At each frame: marks a column of each tile layer to draw when its scroll x crossed 8 pixels since last
   frame, a row when its scroll y did (and the floor map's, from the floor layer), then draws the marked
   ones, one column and one row a frame unless draw_all_layer_edges is set. */
void draw_scrolled_layer_edges(void)
{
	mark_scrolled_layer_edges();
	draw_marked_layer_columns();
	draw_marked_layer_rows();
}

/* Fills the floor map's column at the floor layer's scroll x from its map's blocks. */
void draw_floor_map_column(void)
{
	const uint16_t *map_cell;
	uint8_t block_column;

	find_layer_column(game.camera_main_layer, &map_cell, NULL, NULL, &block_column);
	fill_floor_map_column(block_column, map_cell);
}

/* Fills the floor map's row at the floor layer's scroll y from its map's blocks. */
void draw_floor_map_row(void)
{
	struct map_row map_row;
	uint8_t block_row;

	find_layer_row(game.camera_main_layer, &map_row, NULL, NULL, &block_row);
	fill_floor_map_row(&map_row, block_row);
}

/* Draws layer A's column of tiles at its scroll x from its map. */
void draw_layer_a_column(void)
{
	const uint16_t *map_cell;
	uint8_t column, row, block_column;

	find_layer_column(0, &map_cell, &column, &row, &block_column);
	draw_map_column(LAYER_A, column, row, block_column, map_cell);
}

/* Draws layer B's column of tiles at its scroll x from its map. */
void draw_layer_b_column(void)
{
	const uint16_t *map_cell;
	uint8_t column, row, block_column;

	find_layer_column(1, &map_cell, &column, &row, &block_column);
	draw_map_column(LAYER_B, column, row, block_column, map_cell);
}

/* Draws layer A's row of tiles at its scroll y from its map. */
void draw_layer_a_row(void)
{
	struct map_row map_row;
	uint8_t column, row, block_row;

	find_layer_row(0, &map_row, &column, &row, &block_row);
	draw_map_row(&map_row, LAYER_A, column, row, block_row);
}

/* Draws layer B's row of tiles at its scroll y from its map. */
void draw_layer_b_row(void)
{
	struct map_row map_row;
	uint8_t column, row, block_row;

	find_layer_row(1, &map_row, &column, &row, &block_row);
	draw_map_row(&map_row, LAYER_B, column, row, block_row);
}

/* Draws a number of columns of a tile layer (0 A, 1 B) from its scroll x on, 8 pixels apart (38 for the
   whole screen), then puts its x offset back to 0. */
void CONSOLE_ORIGINAL(draw_layer_columns)(uint8_t layer, uint8_t columns)
{
	uint8_t columns_to_go = columns;

	do
	{
		const uint16_t *map_cell;
		uint8_t column, row, block_column;

		find_layer_column(layer, &map_cell, &column, &row, &block_column);
		draw_map_column(LAYER_A + layer, column, row, block_column, map_cell);
		*layer_offset_x(layer) += 8;
		columns_to_go--;
	} while (columns_to_go != 0);
	*layer_offset_x(layer) = 0;
}

/* Draws a number of columns of a tile layer from its scroll x on and fills the floor map's same columns
   from its map, then puts its x offset back to 0. */
void CONSOLE_ORIGINAL(draw_layer_columns_with_floor_map)(uint8_t layer, uint8_t columns)
{
	uint8_t columns_to_go = columns;

	*layer_offset_x(layer) = 0;
	*layer_offset_y(layer) = 0;
	do
	{
		const uint16_t *map_cell;
		uint8_t column, row, block_column;

		find_layer_column(layer, &map_cell, &column, &row, &block_column);
		draw_map_column(LAYER_A + layer, column, row, block_column, map_cell);
		find_layer_column(layer, &map_cell, NULL, NULL, &block_column);
		fill_floor_map_column(block_column, map_cell);
		*layer_offset_x(layer) += 8;
		columns_to_go--;
	} while (columns_to_go != 0);
	*layer_offset_x(layer) = 0;
}

/* Draws a picture of tiles (tile_pictures) in the text layer in its colour, or, with 128 added to the
   number, blank tiles over the place of the first picture. */
void draw_tile_picture(uint8_t picture_number)
{
	bool picture_blank = picture_number & 0x80;

	if (picture_blank)
		picture_number = 0;
	const struct tile_picture_place *picture_place = tile_pictures[picture_number];
	uint8_t column = cell_column(picture_place->tiles);
	uint8_t row = cell_row(picture_place->tiles);
	const struct tile_picture *picture = picture_place->picture;
	uint8_t picture_width = picture->width;
	uint8_t picture_rows_left = picture->height;
	const uint8_t *tile_bytes = picture_place->cells;
	uint8_t picture_colour = picture->colour;
	do
	{
		uint8_t picture_columns_left = picture_width;

		do
		{
			uint8_t tile = *tile_bytes;

			tile_bytes++;
			if (picture_blank)
				tile = 1;
			draw_cell(LAYER_TEXT, column, row, tile, picture_colour);
			column++;
			picture_columns_left--;
		} while (picture_columns_left != 0);
		column -= picture_width;
		row++;
		picture_rows_left--;
	} while (picture_rows_left != 0);
}

/* Finds the strips of a tile layer's map for the scene's area. */
static const struct map_strip *find_map_strips(const struct layer_map *map)
{
	const struct map_area **area_lists = map->maps;
	uint8_t scene_number = game.map_scene;

	if (scene_number & 0x80)
	{
		area_lists = map->maps_high;
		scene_number &= 0x7F;
	}
	return area_lists[scene_number][game.map_area].strips;
}

/* For a tile layer's column at its scroll x: its first cell, the floor map's column, the map's cell at
   that x and the scroll y, and the tile's column in the block. */
void find_layer_column(uint8_t layer, const uint16_t **p_map_cell, uint8_t *p_column, uint8_t *p_row, uint8_t *p_block_column)
{
	game.map_layer = layer;
	uint16_t tile_edge_x = layer_scroll_x(layer) + *layer_offset_x(layer);
	game.map_draw_scroll = layer_scroll_y(layer);
	if (p_column != NULL && p_row != NULL)
	{
		*p_column = (tile_edge_x >> 3) & 0x3F;
		*p_row = (game.map_draw_scroll & 0xE0) >> 3;
	}
	uint16_t floor_edge_x = layer_scroll_x(layer) + *layer_offset_x(layer);
	game.floor_map_column = (floor_edge_x >> 3) & 0x3F;
	game.floor_map_row = 0;
	const struct map_strip *map_strips = find_map_strips(layer_maps[layer]);
	uint16_t map_edge_x = layer_scroll_x(layer) + *layer_offset_x(layer);
	int8_t strip_index = (map_edge_x >> 8) * 2;
	uint8_t strip_column = (map_edge_x >> 4) & 0xE;
	game.map_draw_scroll = layer_scroll_y(layer);
	int16_t view_y = game.map_draw_scroll + *layer_offset_y2(layer);
	int16_t cell_offset = ((view_y >> 1) & ~0xF) + strip_column;
	const uint16_t *map_cell = map_strip_cells(&map_strips[strip_index / 2], cell_offset / 2);
	*p_block_column = ((layer_scroll_x(layer) + *layer_offset_x(layer)) >> 3) & 3;
	*p_map_cell = map_cell;
}

/* For a tile layer's row at its scroll y: its first cell, the floor map's row, the map's cell at that
   y and the scroll x, in each of the strips it goes over, and the tile's row in the block. */
void find_layer_row(uint8_t layer, struct map_row *map_row, uint8_t *p_column, uint8_t *p_row, uint8_t *p_block_row)
{
	game.map_layer = layer;
	game.map_draw_scroll = layer_scroll_x(layer);
	uint16_t map_place_offset = ((game.map_draw_scroll & ~0x1F) >> 3) & 0x3F;
	uint8_t edge_y = layer_scroll_y(layer) + *layer_offset_y(layer);
	if (p_column != NULL && p_row != NULL)
	{
		*p_column = map_place_offset;
		*p_row = edge_y / 8;
	}
	game.floor_map_column = map_place_offset;
	game.floor_map_row = edge_y / 8;
	const struct map_strip *map_strips = find_map_strips(layer_maps[layer]);
	uint16_t map_scroll_x = layer_scroll_x(layer);
	int8_t strip_index = (map_scroll_x >> 8) * 2;
	uint8_t scroll_x_low = map_scroll_x;
	const struct map_strip *strip = &map_strips[strip_index / 2];
	map_place_offset = (scroll_x_low >> 4) & 0xE;
	uint16_t map_view_y = layer_scroll_y(layer) + *layer_offset_y(layer);
	int16_t view_y = map_view_y + *layer_offset_y2(layer);
	int16_t row_in_strip = (view_y >> 1) & ~0xF;
	map_row->cells[0] = map_strip_cells(strip, (row_in_strip + map_place_offset) / 2);
	map_row->cells[1] = map_strip_cells(strip + 1, row_in_strip / 2);
	map_row->cells[2] = map_strip_cells(strip + 2, row_in_strip / 2);
	uint16_t row_view_y = layer_scroll_y(layer) + *layer_offset_y(layer);
	*p_block_row = ((row_view_y + *layer_offset_y2(layer)) >> 1) & 0xC;
}

/* Draws a column of a map block's 4 x 4 tiles down a layer, with the block's colour. */
void draw_block_column(const uint8_t *block, uint8_t layer, uint8_t column, uint8_t row, uint8_t block_column)
{
	uint8_t colour = *block;
	const uint8_t *tile_cell = block + block_column + 2;

	for (game.block_cells_left = 4; game.block_cells_left != 0; game.block_cells_left--)
	{
		draw_cell(layer, column, row, *tile_cell, colour);
		tile_cell += 4;
		row++;
	}
}

/* Draws a row of a map block's 4 x 4 tiles across a layer, with the block's colour. */
void draw_block_row(const uint8_t *block, uint8_t layer, uint8_t column, uint8_t row, uint8_t block_row)
{
	uint8_t colour = *block;
	const uint8_t *tile_cell = block + block_row + 2;

	for (game.block_cells_left = 4; game.block_cells_left != 0; game.block_cells_left--)
	{
		uint8_t tile = *tile_cell;

		tile_cell++;
		draw_cell(layer, column, row, tile, colour);
		column++;
	}
}

/* Copies a column of a map block's floor pattern (block_tile_flags) down the floor map, keeping the
   column in floor_pattern_offset. */
void copy_block_floor_column(const uint8_t *block, uint8_t column, uint8_t row, int8_t block_column)
{
	game.floor_pattern_offset = block_column;
	game.floor_pattern = block[1];
	uint8_t pattern_cell = game.floor_pattern_offset;
	for (game.block_cells_left = 4; game.block_cells_left != 0; game.block_cells_left--)
	{
		if (row < LAYER_ROWS)
			FLOOR_CELL_AT(column, row) = floor_pattern_cell(block_tile_flags, game.floor_pattern, pattern_cell);
		pattern_cell += 4;
		row++;
	}
}

/* Copies 4 cells of a map block's floor pattern across the floor map, from the offset the last column
   copy left in floor_pattern_offset (not the row its caller asks for). */
void copy_block_floor_row(const uint8_t *block, uint8_t column, uint8_t row)
{
	game.floor_pattern = block[1];
	uint8_t pattern_cell = game.floor_pattern_offset;
	for (game.block_cells_left = 4; game.block_cells_left != 0; game.block_cells_left--)
	{
		FLOOR_CELL_AT(column, row) = floor_pattern_cell(block_tile_flags, game.floor_pattern, pattern_cell);
		column++;
		pattern_cell++;
	}
}

/* Draws a column of 8 map blocks (256 pixels) of tiles down a layer from the map's cells. */
void draw_map_column(uint8_t layer, uint8_t column, uint8_t row, uint8_t block_column, const uint16_t *map_cell)
{
	for (uint8_t map_column_blocks_left = 8; map_column_blocks_left != 0; map_column_blocks_left--)
	{
		draw_block_column(find_map_block(*map_cell & 0x3FF), layer, column, row, block_column);
		row += 4;
		uint16_t next_scroll = game.map_draw_scroll + 32;
		uint8_t wrapped = (next_scroll >> 8) ^ (game.map_draw_scroll >> 8);
		game.map_draw_scroll = (wrapped << 8) | (next_scroll & 0xFF);
		map_cell += 8;
	}
}

/* Fills a column of the floor map from 8 map blocks' floor patterns (256 pixels), from its
   first row on whatever the scroll is: the blocks after the scroll wraps are above the map, and nothing
   is put. */
void fill_floor_map_column(uint8_t block_column, const uint16_t *map_cell)
{
	uint8_t column = game.floor_map_column;
	uint8_t row = game.floor_map_row;

	for (uint8_t map_column_blocks_left = 8; map_column_blocks_left != 0; map_column_blocks_left--)
	{
		copy_block_floor_column(find_map_block(*map_cell), column, row, block_column);
		row += 4;
		uint16_t next_scroll = game.map_draw_scroll + 32;
		uint8_t wrapped = (next_scroll >> 8) ^ (game.map_draw_scroll >> 8);
		if (wrapped & 1)
			row -= LAYER_ROWS;
		game.map_draw_scroll = (wrapped << 8) | (next_scroll & 0xFF);
		map_cell += 8;
	}
}

/* Draws a row of 12 map blocks of tiles across a layer from the map's cells, going on into the next
   strip of the map. */
void draw_map_row(const struct map_row *map_row, uint8_t layer, uint8_t column, uint8_t row, uint8_t block_row)
{
	const uint16_t *map_cell = map_row->cells[0];
	uint8_t strip = 0;

	for (uint8_t map_row_blocks_left = 12; map_row_blocks_left != 0; map_row_blocks_left--)
	{
		uint16_t map_entry = *map_cell;

		map_cell++;
		draw_block_row(find_map_block(map_entry & 0x3FF), layer, column, row, block_row);
		column += 4;
		uint16_t map_next_scroll = game.map_draw_scroll + 32;
		uint8_t wrapped = map_next_scroll >> 8;
		wrapped ^= game.map_draw_scroll >> 8;
		if (wrapped & 1)
		{
			strip++;
			map_cell = map_row->cells[strip];
		}
		game.map_draw_scroll = map_next_scroll;
	}
}

/* Fills a row of the floor map from 11 map blocks' floor patterns, going on into the next strip of the
   map. */
void fill_floor_map_row(const struct map_row *map_row, uint8_t block_row)
{
	const uint16_t *map_cell = map_row->cells[0];
	uint8_t column = game.floor_map_column;
	uint8_t row = game.floor_map_row;
	uint8_t strip = 0;

	for (uint8_t map_row_blocks_left = 11; map_row_blocks_left != 0; map_row_blocks_left--)
	{
		uint16_t map_entry = *map_cell;

		map_cell++;
		copy_block_floor_row(find_map_block(map_entry), column, row);
		column += 4;
		uint16_t map_next_scroll = game.map_draw_scroll + 32;
		uint8_t wrapped = map_next_scroll >> 8;
		wrapped ^= game.map_draw_scroll >> 8;
		if (wrapped & 1)
		{
			strip++;
			map_cell = map_row->cells[strip];
		}
		game.map_draw_scroll = map_next_scroll;
	}
	game.floor_map_column = cell_column(column);
	game.floor_map_row = row;
}

/* A map block by its number, among those of the layer the map is being drawn for. */
const uint8_t *find_map_block(uint16_t block_number)
{
	game.map_block = block_number;
	switch (game.map_layer)
	{
	case FIND_LAYER_A_BLOCK:
		return find_layer_a_block();
	case FIND_LAYER_B_BLOCK:
		return find_layer_b_block();
	}
	unreachable();
}

/* Finds one of the map blocks (18 bytes each) of the scene's area. */
static const uint8_t *find_area_block(const struct block_area **scene_lists, uint8_t scene_number)
{
	uint16_t block_number = game.map_block;

	game.map_block = block_number * 2;
	uint16_t block_place = block_number * 18;
	return &scene_lists[scene_number][game.map_area].blocks[block_place];
}

/* One of layer A's map blocks, of the scene's area (block_scenes_a). */
const uint8_t *find_layer_a_block(void)
{
	const struct block_area **scene_lists = block_scenes_a;
	uint8_t scene_number = game.map_scene;

	if (scene_number & 0x80)
	{
		scene_lists = block_scenes_a_high;
		scene_number &= 0x7F;
	}
	return find_area_block(scene_lists, scene_number);
}

/* One of layer B's map blocks, of the scene's area (block_scenes_b). */
const uint8_t *find_layer_b_block(void)
{
	const struct block_area **scene_lists = block_scenes_b;
	uint8_t scene_number = game.map_scene;

	if (scene_number & 0x80)
	{
		scene_lists = block_scenes_b_high;
		scene_number &= 0x7F;
	}
	return find_area_block(scene_lists, scene_number);
}

/* Sets the pages the layers' tiles are of for the map's scene and area (layer_modes). */
void set_area_tile_banks(void)
{
	const struct layer_mode **mode_lists = layer_modes;
	uint8_t scene_number = game.map_scene;

	if (scene_number & 0x80)
	{
		mode_lists = layer_modes_high;
		scene_number &= 0x7F;
	}
	const struct layer_mode *area_mode = &mode_lists[scene_number][game.map_area];
	set_tile_pages(area_mode->tile_banks_01, area_mode->tile_banks_23);
}
