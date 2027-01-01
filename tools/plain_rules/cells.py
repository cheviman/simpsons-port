# license:BSD-3-Clause
# copyright-holders:Sebastian Toyos
"""
Name:        plain_rules/cells.py
Description: what only the game can tell decompiler/cells.py: its functions that draw, by columns, rows, palettes and sprites
Version:     0.1.0
Created:     30-12-2026
Modified:    31-12-2026
Author:      Sebastian Toyos

decompiler/cells.py says what each of these is for. A count of the work RAM that a loop goes by stays one (ram.*_left): it is
in the state that is compared with the original's.
"""

FUNCTIONS, HEADS, CELLS, PALETTES = {}, {}, {}, {}

# ======== the texts (video/text.c) ========

HEADS.update({
    "print_digit_or_blank": ("static uint16_t print_digit_or_blank(uint16_t place, uint8_t digit)",
                        "static void print_digit_or_blank(uint8_t column, uint8_t row, uint8_t digit)"),
    "print_two_digits": ("void print_two_digits(uint16_t place, uint8_t bcd_byte)",
                       "void print_two_digits(uint8_t column, uint8_t row, uint8_t bcd_byte)"),
    "print_four_digits": ("void print_four_digits(uint16_t place, uint16_t value)",
                       "void print_four_digits(uint8_t column, uint8_t row, uint16_t value)"),
    "print_hex_byte": ("void print_hex_byte(uint16_t place, uint8_t printed_byte, uint8_t colour)",
                       "void print_hex_byte(uint8_t column, uint8_t row, uint8_t printed_byte, uint8_t colour)"),
})
CELLS.update({"print_two_digits": 0, "print_four_digits": 0, "print_hex_byte": 0})

_TEXT_CELL = ("uint16_t place = data_word(text);",
              """
              uint8_t column = cell_column(data_word(text));
              uint8_t row = cell_row(data_word(text));
              """, "a text starts with its cell")
FUNCTIONS.update({
    "print_digit_or_blank": [
        ("Prints a digit at a tile, a blank for a 0, and gives the tile after it.",
         "Prints a digit of the text layer, a blank for a 0.", "its comment"),
        ("draw_tile(place, digit, 0); place++; return place;", "draw_cell(LAYER_TEXT, column, row, digit, 0);", "one cell")],
    "print_two_digits": [
        ("as two tiles at place in the given colour, with a blank for a leading zero.",
         "as two tiles of the text layer, with a blank for a\n   leading zero.", "its comment"),
        ("draw_tile(print_digit_or_blank(place, bcd_byte >> 4), bcd_byte & 0xF, 0);",
         """
         print_digit_or_blank(column, row, bcd_byte >> 4);
         draw_cell(LAYER_TEXT, column + 1, row, bcd_byte & 0xF, 0);
         """, "two cells")],
    "print_four_digits": [
        ("as tiles at place, with blanks", "as tiles of the text layer, with blanks", "its comment"),
        ("place = print_digit_or_blank(print_digit_or_blank(place, high_byte >> 4), high_byte & 0xF);",
         """
         print_digit_or_blank(column, row, high_byte >> 4);
         print_digit_or_blank(column + 1, row, high_byte & 0xF);
         """, "the first two"),
        ("draw_tile(place, digit, 0); place++; draw_tile(place, low_byte & 0xF, 0);",
         """
         draw_cell(LAYER_TEXT, column + 2, row, digit, 0);
         draw_cell(LAYER_TEXT, column + 3, row, low_byte & 0xF, 0);
         """, "the other two")],
    "print_big_text": [
        ("the text gives its screen place, '/' starts a new place and a hash ends it.",
         "the text gives its cell, '/' starts a new cell and\n   a hash ends it.", "its comment"),
        _TEXT_CELL,
        ("draw_tile(place, character, colour); character++; draw_tile(place + 1, character, colour); character++; "
         "draw_tile(place + LAYER_COLUMNS, character, colour); draw_tile(place + LAYER_COLUMNS + 1, character + 1, colour); "
         "place += 2;",
         """
         draw_cell(LAYER_TEXT, column, row, character, colour);
         draw_cell(LAYER_TEXT, column + 1, row, character + 1, colour);
         draw_cell(LAYER_TEXT, column, row + 1, character + 2, colour);
         draw_cell(LAYER_TEXT, column + 1, row + 1, character + 3, colour);
         column += 2;
         """, "a letter's four tiles")],
    "erase_big_text": [
        _TEXT_CELL,
        ("erase_tile(place); erase_tile(place + 1); erase_tile(place + LAYER_COLUMNS); erase_tile(place + LAYER_COLUMNS + 1); "
         "place += 2;",
         """
         erase_cells(LAYER_TEXT, column, row, 2, 2);
         column += 2;
         """, "a letter's four tiles")],
    "print_text": [
        ("in the given colour: a screen place, then characters, one tile each; '/' starts a new place and a hash ends it.",
         "in the given colour: a cell, then characters, one tile each; '/' starts a new cell and a hash\n   ends it.", "its comment"),
        _TEXT_CELL,
        ("draw_tile(place, character - '0', colour); place++;",
         """
         draw_cell(LAYER_TEXT, column, row, character - '0', colour);
         column++;
         """, "a letter")],
    "erase_text": [
        _TEXT_CELL,
        ("erase_tile(place); place++;",
         """
         erase_cell(LAYER_TEXT, column, row);
         column++;
         """, "a letter")],
    "print_hex_byte": [
        ("Prints A as two hex digits at the tile X in colour B.", "Prints a byte as two hex digits of the text layer.", "its comment"),
        ("draw_tile(place, hex_digit_tiles[printed_byte >> 4], colour); place++; "
         "draw_tile(place, hex_digit_tiles[printed_byte & 0xF], colour);",
         """
         draw_cell(LAYER_TEXT, column, row, hex_digit_tiles[printed_byte >> 4], colour);
         draw_cell(LAYER_TEXT, column + 1, row, hex_digit_tiles[printed_byte & 0xF], colour);
         """, "two cells")],
})

# (what types a profile a letter at a time keeps where it is in the state)
FUNCTIONS["attract_type_profile_text"] = [
    ("ram.profile_count_address = data_word(profile_text);",
     """
     ram.profile_count_address = data_word(profile_text);
     uint8_t column = cell_column(ram.profile_letter_place);
     uint8_t row = cell_row(ram.profile_letter_place);
     """, "the cell the state keeps"),
    ("ram.profile_letter_place++;", "column++;", "the next one"),
    ("if (letter == 0xFF) return;",
     """
     if (letter == 0xFF)
     {
     	ram.profile_letter_place = cell_number(LAYER_TEXT, column, row);
     	return;
     }
     """, "and kept"),
    ("ram.profile_letter_place = data_word(text);",
     """
     column = cell_column(data_word(text));
     row = cell_row(data_word(text));
     """, "a line's cell, as the text has it"),
    ("draw_tile(ram.profile_letter_place, letter - 0x30, ram.profile_letter_colour);",
     """
     ram.profile_letter_place = cell_number(LAYER_TEXT, column, row);
     draw_cell(LAYER_TEXT, column, row, letter - '0', ram.profile_letter_colour);
     """, "the letter")]

# ======== the layers, all of one or most of it (video/clear.c, system/boot.c) ========

FUNCTIONS.update({
    "attract_opening_start": [
        ("erase_tiles(LAYER_A_AT(0, 0), LAYER_TILES); erase_tiles(LAYER_B_AT(0, 0), LAYER_TILES);",
         """
         erase_layer(LAYER_A);
         erase_layer(LAYER_B);
         """, "both layers")],
    "clear_layer_a": [("erase_tiles(LAYER_A_AT(0, 0), LAYER_TILES);", "erase_layer(LAYER_A);", "all of it")],
    "clear_layer_b": [("erase_tiles(LAYER_B_AT(0, 0), LAYER_TILES);", "erase_layer(LAYER_B);", "all of it")],
    "clear_text_layer": [
        ("for (uint8_t row = 0; row < LAYER_ROWS; row++) erase_tiles(TEXT_AT(14, row), 36); "
         "for (uint8_t row = 0; row < LAYER_ROWS; row++) { repeat_tile(TEXT_AT(12, row), 0x3F, 0, 2); "
         "repeat_tile(TEXT_AT(50, row), 0x3F, 0, 2); }",
         """
         erase_cells(LAYER_TEXT, 14, 0, 36, LAYER_ROWS);
         fill_cells(LAYER_TEXT, 12, 0, 2, LAYER_ROWS, 0x3F, 0);
         fill_cells(LAYER_TEXT, 50, 0, 2, LAYER_ROWS, 0x3F, 0);
         """, "three stretches of all the rows")],
    "draw_boot_pattern": [
        ("uint16_t place = TEXT_AT(14, 0); for (uint8_t rows_left = 16; rows_left != 0; rows_left--) { "
         "for (uint8_t pairs_left = 18; pairs_left != 0; pairs_left--) { put_two_tiles(place, 0x2F2E); place += 2; } "
         "place += LAYER_COLUMNS - 36; "
         "for (uint8_t pairs_left = 18; pairs_left != 0; pairs_left--) { put_two_tiles(place, 0x2D2C); place += 2; } "
         "place += LAYER_COLUMNS - 36; }",
         """
         for (uint8_t row = 0; row < LAYER_ROWS; row += 2)
         	for (uint8_t column = 14; column < 14 + 36; column += 2)
         	{
         		set_cell_tile(LAYER_TEXT, column, row, 0x2F);
         		set_cell_tile(LAYER_TEXT, column + 1, row, 0x2E);
         		set_cell_tile(LAYER_TEXT, column, row + 1, 0x2D);
         		set_cell_tile(LAYER_TEXT, column + 1, row + 1, 0x2C);
         	}
         """, "the four tiles together")],
})

# ======== the gauges and the pictures of tiles (players/gauges.c, game/name_entry.c) ========

HEADS.update({
    "gauge_print_count": ("void gauge_print_count(const struct gauge_player *gauge_player, uint16_t tiles, uint8_t count)",
                          "void gauge_print_count(const struct gauge_player *gauge_player, uint8_t column, uint8_t row, uint8_t count)"),
    "gauges_put_picture": ("void gauges_put_picture(uint16_t tiles, const uint8_t *picture, bool blank)",
                           "void gauges_put_picture(uint8_t column, uint8_t row, const uint8_t *picture, bool blank)"),
})
CELLS.update({"gauge_print_count": 1, "gauges_put_picture": 0})
FUNCTIONS.update({
    "gauge_draw_steps": [
        ("uint16_t gauge_tile = gauge_player->gauge_tiles; for (uint8_t tiles_to_draw = 0; tiles_to_draw < 4; tiles_to_draw++)",
         """
         uint8_t column = cell_column(gauge_player->gauge_tiles);
         uint8_t row = cell_row(gauge_player->gauge_tiles);

         for (uint8_t tiles_to_draw = 0; tiles_to_draw < 4; tiles_to_draw++)
         """, "where the gauge starts"),
        ("draw_tile(gauge_tile, 0x8D, 0xC0); draw_tile(gauge_tile + LAYER_COLUMNS, 0x9D, 0xC0);",
         """
         draw_cell(LAYER_TEXT, column, row, 0x8D, 0xC0);
         draw_cell(LAYER_TEXT, column, row + 1, 0x9D, 0xC0);
         """, "empty"),
        ("draw_tile(gauge_tile, 0x85, 0xC0); draw_tile(gauge_tile + LAYER_COLUMNS, 0x95, 0xC0);",
         """
         draw_cell(LAYER_TEXT, column, row, 0x85, 0xC0);
         draw_cell(LAYER_TEXT, column, row + 1, 0x95, 0xC0);
         """, "full"),
        ("draw_tile(gauge_tile, step_record->top, 0xC0); draw_tile(gauge_tile + LAYER_COLUMNS, step_record->bottom, 0xC0);",
         """
         draw_cell(LAYER_TEXT, column, row, step_record->top, 0xC0);
         draw_cell(LAYER_TEXT, column, row + 1, step_record->bottom, 0xC0);
         """, "in between"),
        ("gauge_tile++;", "column++;", "the next one")],
    "gauge_print_count": [
        ("draw_tile(tiles, digit->top, digit_attribute); draw_tile(tiles + LAYER_COLUMNS, digit->bottom, digit_attribute); tiles++;",
         """
         draw_cell(LAYER_TEXT, column, row, digit->top, digit_attribute);
         draw_cell(LAYER_TEXT, column, row + 1, digit->bottom, digit_attribute);
         """, "the tens"),
        ("draw_tile(tiles, digit->top, digit_attribute); draw_tile(tiles + LAYER_COLUMNS, digit->bottom, digit_attribute);",
         """
         draw_cell(LAYER_TEXT, column + 1, row, digit->top, digit_attribute);
         draw_cell(LAYER_TEXT, column + 1, row + 1, digit->bottom, digit_attribute);
         """, "the units")],
    "gauges_put_picture": [
        ("Draws a picture of tiles at the given place in the gauges", "Draws a picture of tiles in the text layer", "its comment"),
        ("""uint8_t rows_left = picture[1]; uint8_t columns_wide = picture[0]; const uint8_t *cursor = picture + 3;
            uint8_t tile_colour = picture[2]; do { uint8_t columns_left = columns_wide; if (blank) { do { erase_tile(tiles);
            tiles++; columns_left--; } while (columns_left != 0); } else { do { draw_tile(tiles, *cursor, tile_colour); tiles++;
            cursor++; columns_left--; } while (columns_left != 0); } tiles += LAYER_COLUMNS - columns_wide; rows_left--; }
            while (rows_left != 0);""",
         """
         uint8_t columns = picture[0];
         uint8_t rows = picture[1];

         if (blank)
         	erase_cells(LAYER_TEXT, column, row, columns, rows);
         else
         	draw_cells(LAYER_TEXT, column, row, columns, rows, picture + 3, picture[2]);
         """, "a picture, or nothing")],
    "draw_player_picture": [
        ("""const uint8_t *tile_cursor; do { uint16_t tile = data_word(block) + column; uint8_t part_width = block[2];
            uint8_t rows_left = block[3]; tile_cursor = block + 5; uint8_t part_colour = block[4] | palette;""",
         """
         const uint8_t *after;

         do
         {
         	uint8_t part_column = cell_column(data_word(block)) + column;
         	uint8_t part_row = cell_row(data_word(block));
         	uint8_t columns = block[2];
         	uint8_t rows = block[3];
         	uint8_t part_colour = block[4] | palette;

         """, "a part's cell, in the player's column"),
        ("""do { uint8_t columns_left = part_width; do { draw_tile(tile, *tile_cursor, part_colour); tile++; tile_cursor++;
            columns_left--; } while (columns_left != 0); tile += LAYER_COLUMNS - part_width; rows_left--; } while (rows_left != 0);""",
         """
         draw_cells(LAYER_TEXT, part_column, part_row, columns, rows, block + 5, part_colour);
         after = block + 5 + columns * rows;
         """, "its tiles"),
        ("block = tile_cursor + 1;", "block = after + 1;", "the part after them"),
        ("} while (*tile_cursor == 0);", "} while (*after == 0);", "if another one follows")],
})

# ======== the layers' maps (video/background_maps.c) ========

HEADS.update({
    "find_layer_column": (
        "void find_layer_column(uint8_t layer, uint16_t *p_map_cell, uint16_t *p_tile_place, uint8_t *p_block_column)",
        "void find_layer_column(uint8_t layer, uint16_t *p_map_cell, uint8_t *p_column, uint8_t *p_row, uint8_t *p_block_column)"),
    "find_layer_row": (
        "void find_layer_row(uint8_t layer, uint16_t *p_map_cell, uint16_t *p_tile_place, uint8_t *p_block_row)",
        "void find_layer_row(uint8_t layer, uint16_t *p_map_cell, uint8_t *p_column, uint8_t *p_row, uint8_t *p_block_row)"),
    "draw_block_column": (
        "uint16_t draw_block_column(const uint8_t *block, uint16_t tile_place, uint8_t block_column)",
        "void draw_block_column(const uint8_t *block, uint8_t layer, uint8_t column, uint8_t row, uint8_t block_column)"),
    "draw_block_row": (
        "uint16_t draw_block_row(const uint8_t *block, uint16_t tile_place, uint8_t block_row)",
        "void draw_block_row(const uint8_t *block, uint8_t layer, uint8_t column, uint8_t row, uint8_t block_row)"),
    "draw_map_column": (
        "void draw_map_column(uint16_t tile_place, uint8_t block_column, uint16_t map_cell)",
        "void draw_map_column(uint8_t layer, uint8_t column, uint8_t row, uint8_t block_column, uint16_t map_cell)"),
    "draw_map_row": (
        "void draw_map_row(uint16_t map_cell, uint16_t tile_place, uint8_t block_row)",
        "void draw_map_row(uint16_t map_cell, uint8_t layer, uint8_t column, uint8_t row, uint8_t block_row)"),
})


def _edge(find, layer, draw, block, drawn):
    """An edge of a layer: where it is and what draws it"""
    return [("uint16_t tile_place = 0;", "", "no place of a tile"),
            (f"uint8_t {block};", f"uint8_t column, row, {block};", "but its cell"),
            (f"{find}({layer}, &map_cell, &tile_place, &{block});", f"{find}({layer}, &map_cell, &column, &row, &{block});", "found"),
            (draw, drawn, "and drawn")]


def _of_block(step):
    """A map block's cells, four of them"""
    return ("draw_tile(tile_place, *tile_cell, colour); tile_cell += 4; tile_place += LAYER_COLUMNS;" if step == "row" else
            "draw_tile(tile_place, tile, colour); tile_place++;",
            """
            draw_cell(layer, column, row, *tile_cell, colour);
            tile_cell += 4;
            row++;
            """ if step == "row" else
            """
            draw_cell(layer, column, row, tile, colour);
            column++;
            """, "a cell")


_COLUMN_DRAWN = "draw_map_column(tile_place, block_column, map_cell);"
_ROW_DRAWN = "draw_map_row(map_cell, tile_place, block_row);"
_FLOOR_ONLY = [("&map_cell, NULL,", "&map_cell, NULL, NULL,", "the floor map's cell is another")]
FUNCTIONS.update({
    "draw_floor_map_column": _FLOOR_ONLY,
    "draw_floor_map_row": _FLOOR_ONLY,
    "draw_layer_a_column": _edge("find_layer_column", 0, _COLUMN_DRAWN, "block_column",
                                 "draw_map_column(LAYER_A, column, row, block_column, map_cell);"),
    "draw_layer_b_column": _edge("find_layer_column", 1, _COLUMN_DRAWN, "block_column",
                                 "draw_map_column(LAYER_B, column, row, block_column, map_cell);"),
    "draw_layer_a_row": _edge("find_layer_row", 0, _ROW_DRAWN, "block_row", "draw_map_row(map_cell, LAYER_A, column, row, block_row);"),
    "draw_layer_b_row": _edge("find_layer_row", 1, _ROW_DRAWN, "block_row", "draw_map_row(map_cell, LAYER_B, column, row, block_row);"),
    "draw_layer_columns": _edge("find_layer_column", "layer", _COLUMN_DRAWN, "block_column",
                                "draw_map_column(LAYER_A + layer, column, row, block_column, map_cell);"),
    "draw_layer_columns_with_floor_map": [
        *_edge("find_layer_column", "layer", _COLUMN_DRAWN, "block_column",
               "draw_map_column(LAYER_A + layer, column, row, block_column, map_cell);"),
        *_FLOOR_ONLY],
    "draw_tile_picture": [
        ("Draws a picture of tiles (tile_pictures) into the tiles in its colour", "Draws a picture of tiles (tile_pictures) in the text layer in its colour",
         "its comment"),
        ("uint16_t place = picture_place->tiles;",
         """
         uint8_t column = cell_column(picture_place->tiles);
         uint8_t row = cell_row(picture_place->tiles);
         """, "where it is"),
        ("draw_tile(place, tile, colour); place++;",
         """
         draw_cell(LAYER_TEXT, column, row, tile, colour);
         column++;
         """, "a cell"),
        ("place += LAYER_COLUMNS - ram.picture_width;",
         """
         column -= ram.picture_width;
         row++;
         """, "the next row")],
    "find_layer_column": [
        ("its tiles' place, the floor map's column,", "its first cell, the floor map's column,", "its comment"),
        ("uint16_t row_offset = LAYER_COLUMNS * ((ram.map_draw_scroll & 0xE0) >> 3); if (p_tile_place != NULL) "
         "*p_tile_place = map->tiles + row_offset + ram.map_place_offset;",
         """
         if (p_column != NULL && p_row != NULL)
         {
         	*p_column = ram.map_place_offset;
         	*p_row = (ram.map_draw_scroll & 0xE0) >> 3;
         }
         """, "its cell")],
    "find_layer_row": [
        ("its tiles' place, the floor map's row,", "its first cell, the floor map's row,", "its comment"),
        ("uint16_t row_offset = LAYER_COLUMNS * (edge_y / 8); uint16_t tile_offset = row_offset + ram.map_place_offset; "
         "if (p_tile_place != NULL) *p_tile_place = map->tiles + tile_offset; set_floor_map_place(FLOOR_MAP_CELL_NUMBER(tile_offset));",
         """
         if (p_column != NULL && p_row != NULL)
         {
         	*p_column = ram.map_place_offset;
         	*p_row = edge_y / 8;
         }
         set_floor_map_place(FLOOR_MAP_CELL_NUMBER(LAYER_COLUMNS * (edge_y / 8) + ram.map_place_offset));
         """, "its cell, and the floor map's")],
    "draw_block_column": [
        ("4 x 4 tiles down the tiles,", "4 x 4 tiles down a layer,", "its comment"), _of_block("row"),
        ("return tile_place;", "", "its caller counts it")],
    "draw_block_row": [
        ("4 x 4 tiles across the tiles,", "4 x 4 tiles across a layer,", "its comment"), _of_block("column"),
        ("return tile_place;", "", "its caller counts it")],
    "draw_map_column": [
        ("of tiles down the tiles from the map's cells, wrapping at the layer's bottom.", "of tiles down a layer from the map's cells.", "its comment"),
        ("tile_place = draw_block_column(block, tile_place, ram.block_tile_column);",
         """
         draw_block_column(block, layer, column, row, ram.block_tile_column);
         row += 4;
         """, "a block"),
        ("if (wrapped & 1) tile_place -= LAYER_TILES;", "", "a layer goes round")],
    "draw_map_row": [
        ("Draws a row of 12 map blocks of tiles across the tiles from the map's cells, wrapping at its right edge and going on into the next strip of the map.",
         "Draws a row of 12 map blocks of tiles across a layer from the map's cells, going on into the next\n   strip of the map.", "its comment"),
        ("const uint8_t *block = find_map_block(map_entry & 0x3FF); tile_place = draw_block_row(block, tile_place, ram.block_tile_row);",
         """
         draw_block_row(find_map_block(map_entry & 0x3FF), layer, column, row, ram.block_tile_row);
         column += 4;
         """, "a block"),
        ("if (wrapped & 2) tile_place -= LAYER_COLUMNS;", "", "a layer goes round")],
})

# ======== the scenes, the bosses and the bonus (scenes/, bosses/, bonus/results.c, players/states.c) ========

FUNCTIONS.update({
    "game_start_draw_portraits": [
        ("uint16_t tile = area_record->tiles;",
         """
         uint8_t column = cell_column(area_record->tiles);
         uint8_t row = cell_row(area_record->tiles);
         """, "a portrait's place"),
        ("put_tile_colour(tile, area_record->colour); tile++; tile = LAYER_A_AT(0, 0) + tile % LAYER_TILES;",
         """
         set_cell_colours(LAYER_A, column, row, area_record->colour);
         column++;
         """, "a cell"),
        ("tile += LAYER_COLUMNS - 9; tile = LAYER_A_AT(0, 0) + tile % LAYER_TILES;",
         """
         column -= 9;
         row++;
         """, "the next row")],
    "blank_absent_player": [
        ("uint16_t place = data_word(blank + ram.blank_player * 2 + 4);",
         """
         uint16_t cell = data_word(blank + ram.blank_player * 2 + 4);
         uint8_t column = cell_column(cell);
         uint8_t row = cell_row(cell);
         """, "the player's place"),
        ("draw_tile(place, tile, colour); place++;",
         """
         draw_cell(LAYER_B, column, row, tile, colour);
         column++;
         """, "a cell"),
        ("place += LAYER_COLUMNS - ram.blank_width;",
         """
         column -= ram.blank_width;
         row++;
         """, "the next row")],
    "stage_7_scene_lift": [
        ("uint16_t tile = LAYER_B_AT(0, (ram.layer_b_scroll_y / 8 + 28) & 0x1F); "
         "for (ram.lift_items_left = 64; ram.lift_items_left != 0; ram.lift_items_left--) { erase_tile(tile); tile++; }",
         "erase_cells(LAYER_B, 0, ram.layer_b_scroll_y / 8 + 28, LAYER_COLUMNS, 1);", "a row, the count at 0 as the loop before leaves it")],
    "burns_breakout_break_wall": [
        ("uint16_t tile = LAYER_B_AT(44, 2);", "uint8_t row = 2;", "the wall's top"),
        ("uint16_t row_start_tile = tile;", "uint8_t column = 44;", "its left"),
        ("erase_tile(tile); tile++;",
         """
         /* past the layer's last column the original goes on in the row below */
         erase_cell(LAYER_B, column % LAYER_COLUMNS, row + column / LAYER_COLUMNS);
         column++;
         """, "a cell"),
        ("tile = row_start_tile + LAYER_COLUMNS;", "row++;", "the next row")],
    "football_player_start_rest": [
        ("put_tile_colour(TEXT_AT(60, 0), 0x1E);", "set_cell_colours(LAYER_TEXT, 60, 0, 0x1E);", "a cell out of sight")],
    "bear_break_out": [("tile_colour_at(TEXT_AT(0, 3))", "cell_colours(LAYER_TEXT, 0, 3)", "a cell's colours by mistake")],
    "bear_change": [
        ("tile_colour_at(TEXT_AT(47, 0))", "cell_colours(LAYER_TEXT, 47, 0)", "a cell out of sight", 2),
        ("put_tile_colour(TEXT_AT(47, 0), wait_before - 1);", "set_cell_colours(LAYER_TEXT, 47, 0, wait_before - 1);", "the same")],
    "player_throw_throwable": [("tile_colour_at(TEXT_AT(49, 0))", "cell_colours(LAYER_TEXT, 49, 0)", "a cell's colours")],
    "stage_8_boss_reel": [
        ("uint8_t players = ram.player_count;",
         """
         uint8_t players = ram.player_count;
         /* the original has the table's place for a cell's, and takes its limit from the colours that are there */
         uint16_t limits_cell = CELL_NUMBERS + stage_8_boss_hit_limits_address[0];
         """, "what the original takes for the table is a place of the cells' colours"),
        ("tile_colour_at(TEXT_AT(0, 0) + stage_8_boss_hit_limits_address[0] + players)",
         "cell_colours(LAYER_TEXT, cell_column(limits_cell) + players, cell_row(limits_cell))", "a cell for each number of players")],
    "bonus_results_start": [
        ("uint16_t parent = TEXT_AT(16, 12); ram.results_print_place = TEXT_AT(16, 12);",
         """
         uint8_t column = 16;
         ram.results_print_place = cell_number(LAYER_TEXT, 16, 12);
         """, "the first box's text"),
        ("object->parent = parent; parent += 9;",
         """
         object->bonus_results.text_cursor = cell_number(LAYER_TEXT, column, 12);
         column += 9;
         """, "and each other's")],
    "bonus_results_count_points": [
        ("ram.results_print_place = TEXT_AT(17, 16);",
         """
         uint8_t column = 17;
         ram.results_print_place = cell_number(LAYER_TEXT, column, 16);
         """, "the first box's points"),
        ("ram.results_print_place += 9;",
         """
         column += 9;
         ram.results_print_place = cell_number(LAYER_TEXT, column, 16);
         """, "and each other's")],
    "bonus_results_type_text": [
        ("uint16_t cursor_move = *DATA_OF(BONUS_DATA, uint16_t, box->bonus_results.text + 1); box->bonus_results.text += 3; "
         "box->bonus_results.text_cursor += cursor_move;",
         """
         uint16_t cursor_move = *DATA_OF(BONUS_DATA, uint16_t, box->bonus_results.text + 1);
         uint8_t column = cell_column(box->bonus_results.text_cursor) + cells_across(cursor_move);
         uint8_t row = cell_row(box->bonus_results.text_cursor) + cells_down(cursor_move);
         box->bonus_results.text += 3;
         box->bonus_results.text_cursor = cell_number(LAYER_TEXT, column, row);
         """, "to another line"),
        ("uint16_t tile_place = box->bonus_results.text_cursor;",
         """
         uint8_t column = cell_column(box->bonus_results.text_cursor);
         uint8_t row = cell_row(box->bonus_results.text_cursor);
         """, "where it is"),
        ("put_tile(tile_place, letter - 0x30); box->bonus_results.text_cursor = tile_place + 1;",
         """
         set_cell_tile(LAYER_TEXT, column, row, letter - '0');
         box->bonus_results.text_cursor = cell_number(LAYER_TEXT, column + 1, row);
         """, "a letter")],
    "bonus_results_print_number": [
        ("uint16_t place = ram.results_print_place + 1;",
         """
         uint8_t column = cell_column(ram.results_print_place) + 1;
         uint8_t row = cell_row(ram.results_print_place);
         """, "where it is"),
        ("put_tile(place, number); return;",
         """
         set_cell_tile(LAYER_TEXT, column, row, number);
         return;
         """, "one digit"),
        ("put_tile(place, hundreds); place++;",
         """
         set_cell_tile(LAYER_TEXT, column, row, hundreds);
         column++;
         """, "the hundreds"),
        ("put_tile(place, tens); place++; put_tile(place, number);",
         """
         set_cell_tile(LAYER_TEXT, column, row, tens);
         set_cell_tile(LAYER_TEXT, column + 1, row, number);
         """, "the other two")],
    "bonus_results_draw_box": [
        ("uint16_t screen_x = box_x - two_tile_colours_at(TEXT_AT(32, 2)); uint16_t tiles = TEXT_AT(screen_x / 8, 11);",
         """
         /* the original takes the colours of two of the gauges' cells from its x */
         uint16_t screen_x = box_x - (cell_colours(LAYER_TEXT, 32, 2) << 8 | cell_colours(LAYER_TEXT, 33, 2));
         """, "its x"),
        ("""uint8_t rows_left = rows; const uint8_t *box_tiles = bonus_result_box_tiles; uint16_t box_start = tiles; do {
            for (uint8_t column = 0; column < 8; column++) put_tile(tiles + column, box_tiles[column]); box_tiles += 8;
            tiles += LAYER_COLUMNS; rows_left--; } while (rows_left != 0); tiles = box_start; rows_left = rows; do {
            colour_tiles(tiles, colour, 8); tiles += LAYER_COLUMNS; rows_left--; } while (rows_left != 0);""",
         "draw_cells(LAYER_TEXT, screen_x / 8, 11, 8, rows, bonus_result_box_tiles, colour);", "8 columns of it")],
})

# ======== the test mode's pages (test_mode/) ========

HEADS.update({
    "test_colour_row": ("void test_colour_row(uint16_t row, uint8_t colour)", "void test_colour_row(uint8_t row, uint8_t colour)"),
    "test_print": ("const uint8_t *test_print(uint8_t colour, uint16_t *p_tiles, const uint8_t *text)",
                   "const uint8_t *test_print(uint8_t colour, uint8_t *p_column, uint8_t *p_row, const uint8_t *text)"),
    "test_put_tile": ("uint16_t test_put_tile(uint16_t tiles, uint8_t tile, uint8_t colour)",
                      "void test_put_tile(uint8_t column, uint8_t row, uint8_t tile, uint8_t colour)"),
    "test_print_hex": ("uint16_t test_print_hex(uint16_t tiles, uint8_t printed_byte)",
                       "void test_print_hex(uint8_t column, uint8_t row, uint8_t printed_byte)"),
    "test_print_plural": ("uint16_t test_print_plural(uint16_t tiles, uint8_t count)",
                          "uint8_t test_print_plural(uint8_t column, uint8_t row, uint8_t count)"),
    "test_print_coinage": ("void test_print_coinage(uint16_t tiles)", "void test_print_coinage(uint8_t column, uint8_t row)"),
    "test_print_off_on": ("void test_print_off_on(uint16_t tiles, uint8_t value)",
                          "void test_print_off_on(uint8_t column, uint8_t row, uint8_t value)"),
})
CELLS.update({"test_print_coinage": 0, "test_print_off_on": 0})

_NEW_LINE = """\
column = line_column;
row = line_row;
ram.test_print_down = 0;
continue;
"""
_BIG_STEP = """\
if (ram.test_print_down)
	line_column += {0};
else
	line_row += {0};
"""
FUNCTIONS.update({
    "test_menu_update": [
        ("uint16_t cursor_place = DATA_OF(TEST_MODE_DATA, struct test_menu_line, menu_lines->value + old_cursor)->cursor; "
         "put_tile(cursor_place, BLANK_TILE); test_colour_row(cursor_place, 0);",
         """
         uint16_t old_cell = DATA_OF(TEST_MODE_DATA, struct test_menu_line, menu_lines->value + old_cursor)->cursor;
         set_cell_tile(LAYER_TEXT, cell_column(old_cell), cell_row(old_cell), BLANK_TILE);
         test_colour_row(cell_row(old_cell), 0);
         """, "the line it leaves"),
        ("uint16_t cursor_place = line_record->cursor; put_tile(cursor_place, 0xA0); test_colour_row(cursor_place, 0x40);",
         """
         uint8_t column = cell_column(line_record->cursor);
         uint8_t row = cell_row(line_record->cursor);
         set_cell_tile(LAYER_TEXT, column, row, 0xA0);
         test_colour_row(row, 0x40);
         """, "the line it is at"),
        ("put_tile(cursor_place, BLANK_TILE);", "set_cell_tile(LAYER_TEXT, column, row, BLANK_TILE);", "chosen")],
    "test_mark_line": [
        ("test_colour_row(DATA_OF(TEST_MODE_DATA, struct test_menu_line, ram.test_menu_lines + line_offset)->cursor, colour);",
         "test_colour_row(cell_row(DATA_OF(TEST_MODE_DATA, struct test_menu_line, ram.test_menu_lines + line_offset)->cursor), colour);",
         "its row")],
    "test_colour_row": [
        ("uint16_t place = (row & ~(LAYER_COLUMNS - 1)) + 15;", "uint8_t column = 15;", "where the menus start"),
        ("place += 17;", "column += 17;", "the page with two of them"),
        ("uint16_t count = 36;", "uint8_t columns = 36;", "how wide"),
        ("count = 18;", "columns = 18;", "half of it"),
        ("colour_tiles(place, colour, count);", "colour_cells(LAYER_TEXT, column, row, columns, 1, colour);", "all of them")],
    "test_open_page": [
        ("uint16_t place = 0; const uint8_t *text = test_print(0, &place, text_start);",
         """
         uint8_t column = 0;
         uint8_t row = 0;
         const uint8_t *text = test_print(0, &column, &row, text_start);
         """, "each page's text starts with its cell")],
    "test_factory_setting_apply": [
        ("uint16_t place = 0; test_print(0, &place, test_text_factory_setting);",
         """
         uint8_t column = 0;
         uint8_t row = 0;

         test_print(0, &column, &row, test_text_factory_setting);
         """, "and this one")],
    "test_print": [
        ("handles letters, screen places, new lines,", "handles letters, cells to go to, new lines,", "its comment"),
        ("uint16_t tiles = *p_tiles; uint16_t line_start = tiles;",
         """
         uint8_t column = *p_column;
         uint8_t row = *p_row;
         uint8_t line_column = column;
         uint8_t line_row = row;
         """, "where it is, and where its line starts"),
        ("tiles = TEXT_AT(12 + *text, 2 + character); text++; line_start = tiles;",
         """
         column = 12 + *text;
         row = 2 + character;
         text++;
         line_column = column;
         line_row = row;
         """, "a cell to go to"),
        ("tiles = test_put_tile(tiles, character - '0', colour); if (!ram.test_print_down) continue; tiles += LAYER_COLUMNS - 1; continue;",
         """
         test_put_tile(column, row, character - '0', colour);
         if (ram.test_print_down)
         	row++;
         else
         	column++;
         continue;
         """, "a letter, and on across or down"),
        ("test_print(colour, &tiles, test_mode_words[command]);", "test_print(colour, &column, &row, test_mode_words[command]);", "a word"),
        ("tiles = line_start + LAYER_COLUMNS; line_start = tiles; ram.test_print_down = 0; continue;", "line_row++;\n" + _NEW_LINE, "the next line"),
        ("tiles = line_start + 2 * LAYER_COLUMNS; line_start = tiles; ram.test_print_down = 0; continue;", "line_row += 2;\n" + _NEW_LINE, "the one after it"),
        ("tiles = line_start; if (ram.test_print_down) tiles += 3; else tiles += 3 * LAYER_COLUMNS; line_start = tiles; ram.test_print_down = 0; continue;",
         _BIG_STEP.format(3) + _NEW_LINE, "three on"),
        ("tiles = line_start; if (ram.test_print_down) tiles += 4; else tiles += 4 * LAYER_COLUMNS; line_start = tiles; ram.test_print_down = 0; continue;",
         _BIG_STEP.format(4) + _NEW_LINE, "four on"),
        ("tiles = test_print_hex(tiles, shown_variable->value);",
         """
         test_print_hex(column, row, shown_variable->value);
         column += 2;
         """, "two digits"),
        ("*p_tiles = tiles;",
         """
         *p_column = column;
         *p_row = row;
         """, "where it ended")],
    "test_put_tile": [
        ("Puts a tile in its colour at the place and returns the next place.", "Puts a tile in its colour in a cell of the text layer.", "its comment"),
        ("draw_tile(tiles, tile, colour); tiles++; return tiles;", "draw_cell(LAYER_TEXT, column, row, tile, colour);", "one cell")],
    "test_print_hex": [
        ("Prints a byte as two hex digits at the place and moves the place on.", "Prints a byte as two hex digits of the text layer.", "its comment"),
        ("put_tile(tiles, test_mode_hex_digit_tiles[printed_byte >> 4]); uint16_t low_digit_place = tiles + 1; "
         "put_tile(low_digit_place, test_mode_hex_digit_tiles[printed_byte & 0xF]); return low_digit_place + 1;",
         """
         set_cell_tile(LAYER_TEXT, column, row, test_mode_hex_digit_tiles[printed_byte >> 4]);
         set_cell_tile(LAYER_TEXT, column + 1, row, test_mode_hex_digit_tiles[printed_byte & 0xF]);
         """, "two cells")],
    "test_print_plural": [
        ("Prints an S unless the count was 1", "Prints an S unless the count was 1; gives the column after what is there", "its comment"),
        ("return tiles;", "return column;", "nothing"),
        ("return test_put_tile(tiles, 0x23, 0);",
         """
         test_put_tile(column, row, 0x23, 0);
         return column + 1;
         """, "an S")],
    "test_print_coinage": [
        ("tiles = test_put_tile(tiles, coins, 0); tiles++; test_print(colour, &tiles, test_text_coin); "
         "tiles = test_print_plural(tiles, coins); tiles++;",
         """
         test_put_tile(column, row, coins, 0);
         column += 2;
         test_print(colour, &column, &row, test_text_coin);
         column = test_print_plural(column, row, coins) + 1;
         """, "the coins"),
        ("tiles = test_put_tile(tiles, credits_digit, colour); test_print(colour, &tiles, test_text_credit); "
         "test_print_plural(tiles, credits_digit);",
         """
         test_put_tile(column, row, credits_digit, colour);
         column++;
         test_print(colour, &column, &row, test_text_credit);
         test_print_plural(column, row, credits_digit);
         """, "the credits")],
    "test_options_open": [
        ("uint16_t tiles = test_put_tile(TEXT_AT(31, 10), players_digit, 0); test_print(0, &tiles, test_text_player); "
         "test_print_plural(tiles, players_digit);",
         """
         uint8_t column = 31;
         uint8_t row = 10;
         test_put_tile(column, row, players_digit, 0);
         column++;
         test_print(0, &column, &row, test_text_player);
         test_print_plural(column, row, players_digit);
         """, "the players"),
        ("tiles = TEXT_AT(31, 13);",
         """
         column = 31;
         row = 13;
         """, "the difficulty"),
        ("tiles = TEXT_AT(31, 19);",
         """
         column = 31;
         row = 19;
         """, "the screen"),
        ("tiles = TEXT_AT(31, 22);",
         """
         column = 31;
         row = 22;
         """, "the sound"),
        ("test_print(colour, &tiles,", "test_print(colour, &column, &row,", "each one's word", 3)],
    "test_print_off_on": [("test_print(0, &tiles, text);", "test_print(0, &column, &row, text);", "the word")],
    "test_premium_start_page": [
        ("fill_tiles(TEXT_AT(12, 11), BLANK_TILE, 1536);",
         """
         tile_cells(LAYER_TEXT, 12, 11, LAYER_COLUMNS - 12, 1, BLANK_TILE);
         tile_cells(LAYER_TEXT, 0, 12, LAYER_COLUMNS, LAYER_ROWS - 12, BLANK_TILE);
         """, "the rest of the page; the original goes on into layer A, which is blank in the test mode")],
})

# ======== the palettes (video/palette.c, system/boot.c, test_mode/menu.c) ========

HEADS.update({
    "load_palettes": ("void load_palettes(uint16_t destination, const uint16_t *source, uint8_t palette_count)",
                      "void load_palettes(uint8_t palette, const uint16_t *source, uint8_t palette_count)"),
    "darken_colour": ("void darken_colour(uint16_t colour_place)", "void darken_colour(uint8_t palette, uint8_t number)"),
    "brighten_colour": ("void brighten_colour(uint16_t colour_place)", "void brighten_colour(uint8_t palette, uint8_t number)"),
})
PALETTES.update({"load_palettes": 0})

_EFFECT_COLOUR = ("set_palette_colour(colour_place, colour);", "set_colour(colour_palette(colour_number), colour_in_palette(colour_number), colour);",
                  "the colour, as the data say it")
FUNCTIONS.update({
    "boot": [("clear_palette(PALETTE_AT(0), PALETTE_PLACES);", "fill_palettes(0, SCREEN_PALETTES, 0);", "all of them")],
    "request_white_flash": [("fill_palette(PALETTE_AT(96), 0xFFFF, 256);", "fill_palettes(96, 16, 0xFFFF);", "the white ones")],
    "palette_job_white_flash": [("fill_palette(PALETTE_AT(96), 0, 256);", "fill_palettes(96, 16, 0);", "the white ones")],
    "palette_job_background_colour": [
        ("set_palette_colour(PALETTE_AT(96), palette_job->background.colour);", "set_colour(96, 0, palette_job->background.colour);", "its first one")],
    "palette_effect_forward": [("uint16_t colour_place", "uint16_t colour_number", "a colour of the screen's"), _EFFECT_COLOUR],
    "palette_effect_backward": [("uint16_t colour_place", "uint16_t colour_number", "a colour of the screen's"), _EFFECT_COLOUR],
    "palette_job_clear": [
        ("clear_palette(clear_record->address, clear_record->extra_bytes + 1);",
         "fill_palettes(colour_palette(clear_record->address), (clear_record->extra_bytes + 1) / (2 * PALETTE_COLOURS), 0);", "whole ones, in the data")],
    "palette_job_fade": [
        ("uint16_t colour_place = range_record->address;",
         """
         uint8_t palette = colour_palette(range_record->address);
         uint8_t number = colour_in_palette(range_record->address);
         """, "the range's first colour"),
        ("darken_colour(colour_place);", "darken_colour(palette, number);", "one of them"),
        ("brighten_colour(colour_place);", "brighten_colour(palette, number);", "one of them"),
        ("colour_place += 2;", "number++;", "the next, of the next palette past 15")],
    "load_palettes": [
        ("for (ram.palette_colours_left = 16; ram.palette_colours_left != 0; ram.palette_colours_left--) { uint16_t colour = *source; "
         "source++; set_palette_colour(destination, colour); destination += 2; }",
         """
         uint8_t number = 0;

         for (ram.palette_colours_left = 16; ram.palette_colours_left != 0; ram.palette_colours_left--)
         {
         	set_colour(palette, number, *source);
         	source++;
         	number++;
         }
         palette++;
         """, "a palette's 16")],
    "darken_colour": [
        ("palette_colour_at(colour_place)", "colour_of(palette, number)", "the colour"),
        ("set_palette_colour(colour_place, darker_colour);", "set_colour(palette, number, darker_colour);", "darker")],
    "brighten_colour": [
        ("palette_colour_at(colour_place)", "colour_of(palette, number)", "the colour"),
        ("set_palette_colour(colour_place, brighter_colour);", "set_colour(palette, number, brighter_colour);", "brighter")],
    "test_menu_open": [
        ("for (uint8_t palette = 0; palette < 8; palette++) { uint16_t colour_place = test_mode_palettes[palette].destination;",
         """
         for (uint8_t loaded = 0; loaded < 8; loaded++)
         {
         	uint8_t palette = colour_palette(test_mode_palettes[loaded].destination);
         """, "each one's place"),
        ("set_palette_colour(colour_place + 2 * colour, LIST_OF(TEST_MODE_DATA, uint16_t, test_mode_palettes_ADDRESS)[palette * 17 + 1 + colour]);",
         "set_colour(palette, colour, LIST_OF(TEST_MODE_DATA, uint16_t, test_mode_palettes_ADDRESS)[loaded * 17 + 1 + colour]);", "its colours")],
})

# ======== the sprites (video/sprites.c, video/clear.c, engine/objects.c, attract/high_scores.c, game/name_entry.c) ========

_TAKEN_OFF = ("sprite->flags = 0; sprite->depth = 0;", "take_sprite_off(sprite);", "one less")
_WHILE_ON = ("while (sprite->flags != 0)", "while (sprite_is_on(sprite))", "to the last one of them")
FUNCTIONS.update({
    "put_sprite": [
        ("sprite->flags = (colour >> 8) | 0x80; sprite->priority_and_colour = colour | 0x20; sprite->code = ram.sprite_text_code; "
         "sprite->x = ram.sprite_text_x; sprite->y = ram.sprite_text_y; sprite->zoom_y_word = NORMAL_SIZE; sprite->zoom_x_word = NORMAL_SIZE;",
         """
         set_sprite_picture(sprite, ram.sprite_text_code, (colour >> 8) | SPRITE_SHOWN);
         set_sprite_colours(sprite, colour | 0x20, colour >> 8);
         place_sprite(sprite, ram.sprite_text_x, ram.sprite_text_y);
         set_sprite_width(sprite, NORMAL_SIZE);
         set_sprite_height(sprite, NORMAL_SIZE);
         """, "all of it")],
    "name_entry_print_tall_letter": [
        ("AFTER(sprite, -1)->zoom_y_word = (NORMAL_SIZE * 3) / 4;", "set_sprite_height(AFTER(sprite, -1), (NORMAL_SIZE * 3) / 4);", "the letter it put")],
    "name_entry_edit_initials": [
        ("AFTER(sprite, -1)->zoom_y = name_entry_cursor_zooms[(ram.frame_count & 0x1F) / 2];",
         "set_sprite_height(AFTER(sprite, -1), name_entry_cursor_zooms[(ram.frame_count & 0x1F) / 2]);", "the letter it put")],
    "high_scores_wave_out": [
        ("wobbles its sprites' height", "wobbles its sprites' width", "its comment: the sizes are the ones across"),
        _WHILE_ON,
        ("sprite->zoom_x = 13 * ram.table_wave_offset; if (sprite->zoom_x < (NORMAL_SIZE * 3) / 4) sprite->zoom_x = (NORMAL_SIZE * 3) / 4;",
         """
         uint8_t width = 13 * ram.table_wave_offset;

         if (width < (NORMAL_SIZE * 3) / 4)
         	width = (NORMAL_SIZE * 3) / 4;
         set_sprite_width(sprite, width);
         """, "its width")],
    "high_scores_print_entries": [
        ("(ADDRESS(sprite) / 8 + ram.frame_count)", "(2 * sprite_number(sprite) + ram.frame_count)", "each row's icon turns at its own time")],
    "reserve_objects_for_sprites": [("sprite_place->depth = order;", "set_sprite_order(sprite_place, order);", "its order")],
    "clear_sprites": [
        ("struct sprite_entry *sprite = SPRITE_ENTRY(MEMORY_SPRITES); for (uint16_t sprites_left = MEMORY_SPRITES_SIZE / sizeof(*sprite); "
         "sprites_left != 0; sprites_left--) { memset(sprite, 0, sizeof(*sprite)); sprite = AFTER(sprite, 1); }",
         """
         for (uint16_t number = 0; number < SCREEN_SPRITES; number++)
         	clear_sprite(SPRITE_ENTRY_NUMBER(number));
         """, "all of them")],
    "clear_objects": [
        ("uint16_t sprite_place = MEMORY_SPRITES;", "struct sprite_entry *sprites = SPRITE_ENTRY_NUMBER(0);", "the first object's"),
        ("object->sprites = sprite_place; sprite_place += OBJECT_SPRITES;",
         """
         set_sprites(object, sprites);
         sprites = AFTER(sprites, 8);
         """, "eight for each")],
    "clear_object_sprites": [_WHILE_ON, _TAKEN_OFF],
    "clear_sprites_left_over": [("if (sprite->flags == 0)", "if (!sprite_is_on(sprite))", "no more of them"), _TAKEN_OFF],
    "number_sprites_by_depth": [_WHILE_ON, ("sprite->depth = sprite_order;", "set_sprite_order(sprite, sprite_order);", "its order")],
    "shift_sprites_across": [_WHILE_ON, ("sprite->x += ram.sprite_move;", "move_sprite(sprite, ram.sprite_move, 0);", "to the side")],
    "shift_sprites_along_y": [
        _WHILE_ON, ("if (sprite->priority_and_colour & 0x8000)", "if (sprite_is_shadow(sprite))", "the shadow goes apart"),
        ("sprite->y += sprite_step;", "move_sprite(sprite, 0, sprite_step);", "up or down")],
    "draw_object": [
        ("ram.frame_attributes = 0xC0;", "ram.frame_attributes = SPRITE_SHOWN | SPRITE_ONE_SIZE;", "its sprites' form"),
        ("ram.frame_attributes |= 0x10;", "ram.frame_attributes |= SPRITE_TURNED;", "to the left")],
    "write_object_sprites": [
        ("int16_t listed_code = list->code; if (listed_code >= 0) sprite->code = listed_code; else { sprite->code = listed_code & 0x7FFF; "
         "ram.sprite_flipped = 0x10; }",
         """
         uint16_t picture = list->code;
         if (picture & 0x8000)
         {
         	picture &= 0x7FFF;
         	ram.sprite_flipped = SPRITE_TURNED;
         }
         """, "its picture, turned round or not"),
        ("sprite->priority_and_colour = (ram.object_sprite_priority << 8) | colour_bits; "
         "sprite->flags = (ram.frame_attributes ^ ram.sprite_flipped) | list->attributes;",
         """
         set_sprite_colours(sprite, colour_bits, ram.object_sprite_priority);
         set_sprite_picture(sprite, picture, (ram.frame_attributes ^ ram.sprite_flipped) | list->attributes);
         """, "what it shows"),
        ("if (ram.frame_attributes & 0x10)", "if (ram.frame_attributes & SPRITE_TURNED)", "to the left"),
        ("sprite->x = plain_offset + object->x; sprite->y = list->y + object->y + object->z; sprite->zoom_y = NORMAL_SIZE;",
         """
         place_sprite(sprite, plain_offset + object->x, list->y + object->y + object->z);
         set_sprite_size(sprite, NORMAL_SIZE);
         """, "where, and its own size")],
    "write_shadow_sprite": [
        ("""sprite->y = object->floor_z + object->y; sprite->x = object->x;
            const struct shadow_sprite *shadow_record = &shadow_sprites[object->shadow_player & SHADOW];
            sprite->flags = shadow_record->attributes; set_object_priority(object);
            sprite->priority_and_colour = (ram.object_sprite_priority | 0x80) << 8; sprite->code = shadow_record->code;
            sprite->zoom_y = NORMAL_SIZE;""",
         """
         const struct shadow_sprite *shadow_record = &shadow_sprites[object->shadow_player & SHADOW];

         set_object_priority(object);
         set_sprite_picture(sprite, shadow_record->code, shadow_record->attributes);
         set_sprite_colours(sprite, 0, ram.object_sprite_priority | SPRITE_SHADOW);
         place_sprite(sprite, object->x, object->floor_z + object->y);
         set_sprite_size(sprite, NORMAL_SIZE);
         """, "all of it")],
    "write_zoomed_sprite": [
        ("sprite->flags &= 0xBF; uint8_t zoom_x = object->zoom_x;", "uint8_t zoom_x = object->zoom_x;", "said with its sizes"),
        ("sprite->zoom_x = zoom_x; zoom_x -= NORMAL_SIZE / 4;",
         """
         uint8_t width = zoom_x;
         zoom_x -= NORMAL_SIZE / 4;
         """, "its width"),
        ("if (offset_size_x == 0) sprite->x = object->x;",
         """
         int16_t new_x;
         if (offset_size_x == 0)
         	new_x = object->x;
         """, "its x"),
        ("if ((ram.frame_attributes ^ ram.zoom_offset_negative) & 0x10) sprite->x = object->x - ram.zoomed_offset; "
         "else sprite->x = object->x + ram.zoomed_offset;",
         """
         if ((ram.frame_attributes ^ ram.zoom_offset_negative) & SPRITE_TURNED)
         	new_x = object->x - ram.zoomed_offset;
         else
         	new_x = object->x + ram.zoomed_offset;
         """, "its x"),
        ("sprite->zoom_y = zoom_y; zoom_y -= NORMAL_SIZE / 4;",
         """
         set_sprite_sizes(sprite, width, zoom_y);
         zoom_y -= NORMAL_SIZE / 4;
         """, "both sizes"),
        ("sprite->y = new_y + object->z;", "place_sprite(sprite, new_x, new_y + object->z);", "its place")],
})

# ======== the floor's map (engine/floor.c, video/background_maps.c, objects/, bosses/, stages/scroll.c) ========

NUMBERS = [
    "/* A cell of the floor's map (see floor_at_offset), by its column and its row, going round the map's edges */\n"
    "#define FLOOR_CELL_AT(column, row) ELEMENT(ram.floor_map, screen_cell((column), (row)))",
]
HEADS.update({
    "floor_cell_at": ("uint16_t floor_cell_at(struct object *object)", "uint8_t floor_cell_at(struct object *object)"),
    "floor_cell_under": ("uint16_t floor_cell_under(struct object *object)", "uint8_t floor_cell_under(struct object *object)"),
    "copy_block_floor_column": (
        "struct floor_map_cell *copy_block_floor_column(const uint8_t *block, struct floor_map_cell *floor_place, int8_t block_column)",
        "void copy_block_floor_column(const uint8_t *block, uint8_t column, uint8_t row, int8_t block_column)"),
    "copy_block_floor_row": (
        "struct floor_map_cell *copy_block_floor_row(const uint8_t *block, struct floor_map_cell *floor_place)",
        "void copy_block_floor_row(const uint8_t *block, uint8_t column, uint8_t row)"),
})
_FLOOR_THERE = ("return FLOOR_CELL(floor_cell_at(object))->value;",
                """
                uint8_t row = floor_cell_at(object);
                return FLOOR_CELL_AT(ram.floor_cell_column, row);
                """, "the cell")


def _floor_under(was, more=()):
    """What an object keeps of the cell under it: its value, and where it is as the object's record has it, by numbers"""
    return [(was, "uint8_t row = floor_cell_under(object);", "its row"), *more]


def _floor_cells(record, cells, first="floor_column"):
    """Cells of three rows about the row the object keeps, a column at a time"""
    above, here, below = cells
    return [("floor_column &= 0x3F; " + f"struct floor_cell *place = FLOOR_CELL(object->{record}.floor_row + floor_column); "
             f"AFTER(place, -64)->value = {above}; place->value = {here}; AFTER(place, 64)->value = {below};",
             f"""
             FLOOR_CELL_AT(floor_column, row - 1) = {above};
             FLOOR_CELL_AT(floor_column, row) = {here};
             FLOOR_CELL_AT(floor_column, row + 1) = {below};
             """, "three rows of the column")]


def _start_two_before(record):
    """The scenery that keeps the cell two columns before the one under it"""
    return _floor_under("uint16_t cell_place = floor_cell_under(object);", [
        (f"FLOOR_CELL(cell_place)->value; ram.scenery_floor_column = cell_place; object->{record}.floor_row = cell_place & 0xFFC0; "
         "ram.scenery_floor_column = (ram.scenery_floor_column - 2) & 0x3F; "
         f"object->{record}.floor_start = object->{record}.floor_row | ram.scenery_floor_column;",
         f"""
         FLOOR_CELL_AT(ram.floor_cell_column, row);
         object->{record}.floor_row = FLOOR_AT(0, row);
         ram.scenery_floor_column = cell_column(ram.floor_cell_column - 2);
         object->{record}.floor_start = FLOOR_AT(ram.scenery_floor_column, row);
         """, "and its cells")])


FUNCTIONS.update({
    "floor_cell_at": [
        ("Gives the place of the floor map's cell (64 cells of 8 pixels a row) at the object's place moved by floor_offset_x and floor_offset_y.",
         "Gives the row of the floor map's cell (64 cells of 8 pixels a row) at the object's place moved by\n   floor_offset_x and floor_offset_y; "
         "its column is left in floor_cell_column.", "its comment"),
        ("uint16_t row_offset = LAYER_COLUMNS * (map_y / 8); return ADDRESS(&ram.floor_map) + (row_offset + ram.floor_cell_column);",
         "return map_y / 8;", "its row")],
    "floor_cell_under": [
        ("Gives the place of the floor map's cell under the object.",
         "Gives the row of the floor map's cell under the object; its column is left in floor_cell_column.", "its comment")],
    "floor_at_scratch_offset": [_FLOOR_THERE], "floor_at_offset": [_FLOOR_THERE], "floor_ahead_x": [_FLOOR_THERE],
    "floor_ahead_y": [_FLOOR_THERE], "floor_ahead": [_FLOOR_THERE],
    "stage_8_boss_phase_2": [
        ("uint16_t cell_address = floor_cell_at(boss); uint8_t cell_ahead = FLOOR_CELL(cell_address)->value;",
         """
         uint8_t row = floor_cell_at(boss);
         uint8_t cell_ahead = FLOOR_CELL_AT(ram.floor_cell_column, row);
         """, "the cell ahead"),
        ("(uint8_t)cell_address", "(uint8_t)FLOOR_AT(ram.floor_cell_column, row)", "the original leaves the cell's number in the speed's fraction")],
    "bear_break_out": FUNCTIONS["bear_break_out"] + [
        ("uint16_t cell_place = floor_cell_under(object); "
         "fill_bytes(cell_place & (0xFF00 | cell_colours(LAYER_TEXT, 0, 3)), 0, 256);",
         """
         uint8_t row = floor_cell_under(object);
         uint16_t first = FLOOR_AT(ram.floor_cell_column, row) & (0xFF00 | cell_colours(LAYER_TEXT, 0, 3));
         for (uint16_t cell = 0; cell < 256; cell++)
         	FLOOR_CELL_AT(cell_column(first + cell), cell_row(first + cell)) = 0;
         """, "256 cells from one the original finds with a text's colour: the number of the cell is what it changes")],
    "cemetery_scroll_slow_down": [
        ("struct floor_map_cell *tile = FLOOR_MAP_CELL(FLOOR_AT(32, 17));", "uint8_t row = 17;", "its first row"),
        ("struct floor_map_cell *row_start = tile;", "uint8_t column = 32;", "its first column"),
        ("tile->value = 0x10; tile = AFTER(tile, 1);",
         """
         FLOOR_CELL_AT(column, row) = 0x10;
         column++;
         """, "a cell"),
        ("tile = AFTER(row_start, 64);", "row++;", "the next row")],
    "floor_blocker_start": _floor_under("uint16_t cell_address = floor_cell_under(object);", [
        ("FLOOR_CELL(cell_address)->value; object->floor_blocker.floor_start = cell_address; object->floor_blocker.floor_row = cell_address & ~0x3F;",
         """
         FLOOR_CELL_AT(ram.floor_cell_column, row);
         object->floor_blocker.floor_start = FLOOR_AT(ram.floor_cell_column, row);
         object->floor_blocker.floor_row = FLOOR_AT(0, row);
         """, "and its cells")]),
    "platform_scenery_start": _start_two_before("platform_scenery"),
    "charging_scenery_start": _start_two_before("charging_scenery"),
    "floor_blocker_write_cells": [
        ("floor_column -= 3;", "floor_column -= 3;\nuint8_t row = cell_row(object->floor_blocker.floor_row);", "its row"),
        *_floor_cells("floor_blocker", ("*cells", "cells[4]", "cells[8]"))],
    "platform_scenery_write_cells": [
        ("floor_column -= 3;", "floor_column -= 3;\nuint8_t row = cell_row(object->platform_scenery.floor_row);", "its row"),
        *_floor_cells("platform_scenery", ("*cells", "cells[4]", "cells[8]"))],
    "platform_scenery_clear_floor": [
        ("floor_column -= 7;", "floor_column -= 7;\nuint8_t row = cell_row(object->platform_scenery.floor_row);", "its row"),
        *_floor_cells("platform_scenery", ("stood_cell",) * 3)],
    "moes_street_scenery_dropper_start": [
        ("uint16_t floor_start = floor_cell_under(object); uint8_t floor_cell = FLOOR_CELL(floor_start)->value;",
         """
         uint8_t row = floor_cell_under(object);
         uint8_t floor_cell = FLOOR_CELL_AT(ram.floor_cell_column, row);
         uint16_t floor_start = FLOOR_AT(ram.floor_cell_column, row);
         """, "the cell under it"),
        ("floor_start & 0xFFC0", "FLOOR_AT(0, row)", "its row")],
    "moes_street_scenery_dropper_write_floor": [
        ("floor_column -= 5;", "floor_column -= 5;\nuint8_t row = cell_row(object->moes_street_scenery_dropper.floor_row);", "its row"),
        ("floor_column &= 0x3F; struct floor_cell *floor_place = FLOOR_CELL(object->moes_street_scenery_dropper.floor_row + floor_column); "
         "floor_place->value = column->row_0; AFTER(floor_place, 64)->value = column->row_1; AFTER(floor_place, 128)->value = column->row_2; "
         "AFTER(floor_place, 192)->value = column->row_3; AFTER(floor_place, 256)->value = column->row_4; AFTER(floor_place, 320)->value = column->row_5;",
         """
         FLOOR_CELL_AT(floor_column, row) = column->row_0;
         FLOOR_CELL_AT(floor_column, row + 1) = column->row_1;
         FLOOR_CELL_AT(floor_column, row + 2) = column->row_2;
         FLOOR_CELL_AT(floor_column, row + 3) = column->row_3;
         FLOOR_CELL_AT(floor_column, row + 4) = column->row_4;
         FLOOR_CELL_AT(floor_column, row + 5) = column->row_5;
         """, "six rows of the column")],
    "obstacle_raise_floor": _floor_under("uint16_t floor_place = floor_cell_under(object);", [
        ("FLOOR_CELL(floor_place)->value; object->obstacle.floor_column = floor_place; object->obstacle.floor_row = floor_place & 0xFFC0;",
         """
         FLOOR_CELL_AT(ram.floor_cell_column, row);
         object->obstacle.floor_column = FLOOR_AT(ram.floor_cell_column, row);
         object->obstacle.floor_row = FLOOR_AT(0, row);
         """, "and where"),
        ("column &= 0x3F; struct floor_cell *cell = FLOOR_CELL(object->obstacle.floor_row + column); "
         "if (cell->value != object->obstacle.floor_cell || AFTER(cell, 64)->value != object->obstacle.floor_cell)",
         "if (FLOOR_CELL_AT(column, row) != object->obstacle.floor_cell || FLOOR_CELL_AT(column, row + 1) != object->obstacle.floor_cell)",
         "two rows of the column"),
        ("column &= 0x3F; FLOOR_CELL(object->obstacle.floor_row + column)->value = raised_cell;", "FLOOR_CELL_AT(column, row) = raised_cell;", "a cell")]),
    "obstacle_restore_floor": [
        ("uint8_t old_cell = object->obstacle.floor_cell;",
         "uint8_t row = cell_row(object->obstacle.floor_row);\nuint8_t old_cell = object->obstacle.floor_cell;", "its row"),
        ("their old value back.",
         "their old value back. One that never took them has no\n   place for it: the original's is 0 then, where the colours of the text layer's first row are, out of sight.",
         "its comment"),
        ("column &= 0x3F; FLOOR_CELL(object->obstacle.floor_row + column)->value = old_cell;",
         """
         if (object->obstacle.floor_row != 0)
         	FLOOR_CELL_AT(column, row) = old_cell;
         else
         	set_cell_colours(LAYER_TEXT, column, 0, old_cell);
         """, "a cell, or what the original has at its place 0")],
    "scenery_block_floor": _floor_under("uint16_t cell_address = floor_cell_under(object);", [
        ("FLOOR_CELL(cell_address)->value; object->scenery.floor_start = cell_address; object->scenery.floor_column = cell_address; "
         "object->scenery.floor_row = cell_address & 0xFFC0;",
         """
         FLOOR_CELL_AT(ram.floor_cell_column, row);
         object->scenery.floor_start = FLOOR_AT(ram.floor_cell_column, row);
         object->scenery.floor_column = object->scenery.floor_start;
         object->scenery.floor_row = FLOOR_AT(0, row);
         """, "and where"),
        ("column &= 0x3F; FLOOR_CELL(object->scenery.floor_row + column)->value = 0xFF;", "FLOOR_CELL_AT(column, row) = 0xFF;", "a cell")]),
    "find_layer_column": FUNCTIONS["find_layer_column"] + [
        ("set_floor_map_place(FLOOR_MAP_CELL_NUMBER((floor_edge_x >> 3) & 0x3F));",
         "ram.floor_map_place = FLOOR_AT((floor_edge_x >> 3) & 0x3F, 0);", "the floor map's column")],
    "find_layer_row": [
        (old, new.replace("set_floor_map_place(FLOOR_MAP_CELL_NUMBER(LAYER_COLUMNS * (edge_y / 8) + ram.map_place_offset));",
                          "ram.floor_map_place = FLOOR_AT(ram.map_place_offset, edge_y / 8);"),
         why) for old, new, why in FUNCTIONS["find_layer_row"]],
    "copy_block_floor_column": [
        ("floor_place->value = *pattern_cell; pattern_cell += 4; floor_place = AFTER(floor_place, 64);",
         """
         if (row < LAYER_ROWS)
         	FLOOR_CELL_AT(column, row) = *pattern_cell;
         pattern_cell += 4;
         row++;
         """, "a cell, or one above the map, where the original writes and nothing reads"),
        ("return floor_place;", "", "its caller counts it")],
    "copy_block_floor_row": [
        ("floor_place->value = *pattern_cell; floor_place = AFTER(floor_place, 1); pattern_cell++;",
         """
         FLOOR_CELL_AT(column, row) = *pattern_cell;
         column++;
         pattern_cell++;
         """, "a cell"),
        ("return floor_place;", "", "its caller counts it")],
    "fill_floor_map_column": [
        ("(256 pixels), wrapping at its 32nd row.",
         "(256 pixels), from its\n   first row on whatever the scroll is: the blocks after the scroll wraps are above the map, and nothing\n   is put.",
         "its comment"),
        ("ram.block_tile_column = block_column;",
         """
         ram.block_tile_column = block_column;
         uint8_t column = cell_column(ram.floor_map_place);
         uint8_t row = cell_row(ram.floor_map_place);
         """, "where find_layer_column found it"),
        ("set_floor_map_place(copy_block_floor_column(block, floor_map_place(), ram.block_tile_column));",
         """
         copy_block_floor_column(block, column, row, ram.block_tile_column);
         row += 4;
         """, "a block"),
        ("if (wrapped & 1) set_floor_map_place(AFTER(floor_map_place(), -LAYER_TILES));", """
         if (wrapped & 1)
         	row -= LAYER_ROWS;
         """,
         "not round the map: its first row is 0 whatever the scroll, so what comes after is above it")],
    "fill_floor_map_row": [
        ("wrapping at its right edge and going on into the next strip of the map.", "going on into the next strip of the\n   map.", "its comment"),
        ("ram.block_tile_row = block_row;",
         """
         ram.block_tile_row = block_row;
         uint8_t column = cell_column(ram.floor_map_place);
         uint8_t row = cell_row(ram.floor_map_place);
         """, "where find_layer_row found it"),
        ("for (ram.map_row_blocks_left = 11; ram.map_row_blocks_left != 0; ram.map_row_blocks_left--) { "
         "uint16_t map_entry = *DATA_OF(ram.map_bank, uint16_t, map_cell); map_cell += 2; const uint8_t *block = find_map_block(map_entry); "
         "set_floor_map_place(copy_block_floor_row(block, floor_map_place())); ram.map_next_scroll = ram.map_draw_scroll + 32; "
         "uint8_t wrapped = ram.map_next_scroll >> 8; wrapped ^= ram.map_draw_scroll >> 8; "
         "if (wrapped & 2) set_floor_map_place(AFTER(floor_map_place(), -LAYER_COLUMNS)); "
         "if (wrapped & 1) map_cell += ram.map_strip_step; ram.map_draw_scroll = ram.map_next_scroll; }",
         """
         for (ram.map_row_blocks_left = 11; ram.map_row_blocks_left != 0; ram.map_row_blocks_left--)
         {
         	uint16_t map_entry = *DATA_OF(ram.map_bank, uint16_t, map_cell);

         	map_cell += 2;
         	copy_block_floor_row(find_map_block(map_entry), column, row);
         	column += 4;
         	ram.map_next_scroll = ram.map_draw_scroll + 32;
         	uint8_t wrapped = ram.map_next_scroll >> 8;
         	wrapped ^= ram.map_draw_scroll >> 8;
         	if (wrapped & 1)
         		map_cell += ram.map_strip_step;
         	ram.map_draw_scroll = ram.map_next_scroll;
         }
         ram.floor_map_place = FLOOR_AT(cell_column(column), row);
         """, "its blocks: the map goes round")],
})

# ======== what is left ========

# a cell, a colour or a sprite said by its place in the board's memory, or by a number that says a cell
LEFT = (r"\b(?:TEXT_AT|LAYER_[AB]_AT|PALETTE_AT|FLOOR_AT|TILE_PLACES|CELL_NUMBERS|cell_number|tile_byte|tile_at|put_tile|put_two_tiles|fill_tiles|copy_tiles|"
        r"tile_colour_at|put_tile_colour|two_tile_colours_at|put_two_tile_colours|draw_tile|erase_tiles?|repeat_tile|colour_tiles|"
        r"set_palette_byte|palette_byte_at|set_palette_colour|palette_colour_at|copy_palette|clear_palette|fill_palette|put_sprite_word|"
        r"game_screen|game_memory|MEMORY_SPRITES|SPRITE_ENTRY|FLOOR_CELL|FLOOR_MAP_CELL|FLOOR_MAP_CELL_NUMBER|set_floor_map_place|floor_map_place\(\)|"
        r"cell_(?:column|row)\(first)\b")
_IN_THE_BOX = "the box's record keeps where its text goes on as the cell's number (bonus_results.text_cursor)"
_IN_THE_OBJECT = "the object's record keeps the floor's cell and its row's first one as numbers (floor_start, floor_row)"
_IN_THE_VARIABLES = "floor_map_place keeps the cell as a number, for what fills the floor's map next"
KEPT = {
    "bonus_results_start": _IN_THE_BOX, "bonus_results_count_points": _IN_THE_BOX, "bonus_results_type_text": _IN_THE_BOX,
    "attract_type_profile_text": "profile_letter_place keeps the last letter's cell as a number, from one frame to the next",
    "stage_8_boss_reel": "the original reads its limit in the colours of a text's cell, whose number is two bytes of a table of others",
    "stage_8_boss_phase_2": "the original leaves the low byte of the floor's cell's number in the fraction of the speed",
    "bear_break_out": "the original finds the first cell with a text's colour over the low byte of the cell's number",
    "find_layer_column": _IN_THE_VARIABLES, "find_layer_row": _IN_THE_VARIABLES, "fill_floor_map_row": _IN_THE_VARIABLES,
    "floor_blocker_start": _IN_THE_OBJECT, "platform_scenery_start": _IN_THE_OBJECT, "charging_scenery_start": _IN_THE_OBJECT,
    "moes_street_scenery_dropper_start": _IN_THE_OBJECT, "obstacle_raise_floor": _IN_THE_OBJECT, "scenery_block_floor": _IN_THE_OBJECT,
}
# the header's names of the board's places, with no use in the C any more
GONE = ("TEXT_AT", "LAYER_A_AT", "LAYER_B_AT", "PALETTE_AT", "OBJECT_SPRITES", "FLOOR_MAP_CELL_NUMBER")
