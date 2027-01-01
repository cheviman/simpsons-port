# license:BSD-3-Clause
# copyright-holders:Sebastian Toyos
"""
Name:        plain_rules/native_after_cells.py
Description: what native.py's rules are where cells.py has been over the C before: the screen and the floor's map are said by
             columns and rows there, and what kept a cell by its number keeps its column and its row
Version:     0.1.0
Created:     31-12-2026
Modified:    31-12-2026
Author:      Sebastian Toyos
"""
# {function: its rules in place of native.py's}
TEXTS = {name: [] for name in (
    "bonus_results_start", "high_scores_wave_out", "cemetery_scroll_slow_down", "floor_blocker_start", "floor_blocker_write_cells",
    "moes_street_scenery_dropper_start", "moes_street_scenery_dropper_write_floor", "platform_scenery_write_cells", "platform_scenery_start",
    "platform_scenery_clear_floor", "charging_scenery_start", "obstacle_restore_floor", "scenery_block_floor",
    "stage_8_boss_phase_2", "bear_break_out", "floor_cell_under", "floor_cell_at", "clear_sprites", "clear_objects")}
# (the first of the three columns, twice)
TEXTS["obstacle_raise_floor"] = [("\tuint8_t floor_raise_steps = column;\n", ""),
                                 ("column = floor_raise_steps;", "column = object->obstacle.floor_column - 1;"),
                                 ("\tobject->obstacle.floor_row = row;\n",
                                  "\tobject->obstacle.floor_row = row;\n\tobject->obstacle.floor_taken = true;\n")]
TEXTS["obstacle_restore_floor"] = [("object->obstacle.floor_row != 0", "object->obstacle.floor_taken")]
# (the low byte of the number of the cell in hand: the original goes by it at once and nobody reads it again, so that it is not here:
# runtime/include/game/state.h, STATE_UNREAD, and tools/check_shared_bytes.py)
KEPT = {}
for _name, _kind, _back, _of in (("floor_blocker_write_cells", "floor_blocker", 3, " + object->floor_blocker.part * 4"),
                                 ("platform_scenery_write_cells", "platform_scenery", 3, " + object->platform_scenery.part * 4"),
                                 ("moes_street_scenery_dropper_write_floor", "moes_street_scenery_dropper", 5, ""),
                                 ("platform_scenery_clear_floor", "platform_scenery", 7, "")):
    _first, _blank = f"object->{_kind}.floor_start{_of}", "\n" if _back != 7 else ""
    TEXTS[_name] = [(f"{_first};\n{_blank}\tobject->{_kind}.floor_column = floor_column;\n\tfloor_column -= {_back};\n", f"{_first} - {_back};\n")]
TEXTS["scenery_block_floor"] = [("\tobject->scenery.floor_column = object->scenery.floor_start;\n", ""),
                                ("object->scenery.floor_column - 2", "object->scenery.floor_start - 2")]
# (... and what the game does go by of it, by the column and the row)
TEXTS["bear_break_out"] = [
    ("\tuint16_t first = FLOOR_AT(ram.floor_cell_column, row) & (0xFF00 | cell_colours(LAYER_TEXT, 0, 3));\n"
     "\tfor (uint16_t cell = 0; cell < 256; cell++)\n\t\tFLOOR_CELL_AT(cell_column(first + cell), cell_row(first + cell)) = 0;\n",
     "\t/* four rows of cells. (The original takes what it keeps of the column, and of the row in its four, from a tile's colour) */\n"
     "\tuint8_t kept_bits = cell_colours(LAYER_TEXT, 0, 3);\n"
     "\tuint8_t first_column = ram.floor_cell_column & kept_bits;\n"
     "\tuint8_t first_row = row & (0x1C | kept_bits >> 6);\n"
     "\tfor (uint16_t column = first_column; column < first_column + 256; column++)\n"
     "\t\tFLOOR_CELL_AT(column, first_row + column / LAYER_COLUMNS) = 0;\n")]
TEXTS["stage_8_boss_phase_2"] = [("(uint8_t)FLOOR_AT(ram.floor_cell_column, row)", "(uint8_t)(row << 6) | ram.floor_cell_column")]
# (a layer by which one it is, 0 A and 1 B, as those that call have it: the records say it by a cell of theirs and by where its variables are)
_MAP = "\tconst struct layer_map *map = layer_maps[layer];\n"
TEXTS |= {name: [(_MAP, "")] for name in ("draw_layer_columns", "draw_layer_columns_with_floor_map")}
TEXTS |= {name: [(_MAP, ""), ("find_map_strips(map)", "find_map_strips(layer_maps[layer])")] for name in ("find_layer_column", "find_layer_row")}
TEXTS["camera_scroll_layers"] = [
    ("layer_scroll_move(layer_scroll_records[ram.camera_main_layer]);", "layer_scroll_move(ram.camera_main_layer);"),
    ("\tconst struct layer_scroll *scroll = layer_scroll_records[(ram.camera_main_layer + 1) & 1];\n", ""),
    ("layer_scroll_move(scroll);", "layer_scroll_move((ram.camera_main_layer + 1) & 1);")]
TEXTS["layer_scroll_move"] = [
    ("to the two scroll positions its layer_scroll record points to. */", "to its two scroll positions (0 A, 1 B). */"),
    ("(const struct layer_scroll *scroll)", "(uint8_t layer)"),
    *(rule for axis in "xy" for rule in (
        (f"struct scroll_axis *{axis}_variable = layer_scroll_{axis}_of(scroll);",
         f"uint16_t *scroll_{axis} = layer == 0 ? &game.layer_a_scroll_{axis} : &game.layer_b_scroll_{axis};\n"
         f"\tuint8_t *{axis}_fraction = layer == 0 ? &game.layer_a_scroll_{axis}_fraction : &game.layer_b_scroll_{axis}_fraction;"),
        (f"PIXELS({axis}_variable->position) + {axis}_variable->fraction", f"PIXELS(*scroll_{axis}) + *{axis}_fraction"),
        (f"{axis}_variable->position = ", f"*scroll_{axis} = "), (f"{axis}_variable->fraction = ", f"*{axis}_fraction = ")))]
TEXTS["high_scores_print_entries"] = [("BYTE_VARIABLE(ADDRESS(&score_record->initials[0]))", "score_record->initials")]
TEXTS["test_print"] = [("""			uint8_t *shown_variable = BYTE_VARIABLE(data_word(text));

			text += 2;
			test_print_hex(column, row, *shown_variable);
""", """			text += 2;
			test_print_hex(column, row, 0);
""")]

# What keeps a cell: its column and its row, a field each. Where the original has its number, by the column's path (the row's, where
# that says all): its place, what of it is there, and the row's path
_KINDS = ("scenery", "floor_blocker", "platform_scenery", "charging_scenery", "moes_street_scenery_dropper")
CELLS = {"object": {
    "bonus_results.text_column": (0x40, "STATE_TEXT_CELL", "bonus_results.text_row"),
    "bonus_results.text_row": (0x41, None, None),
    **{f"{kind}.floor_start": (0x2A, "STATE_FLOOR_CELL", f"{kind}.floor_row") for kind in _KINDS},
    "obstacle.floor_column": (0x34, "STATE_FLOOR_BYTE", "obstacle.floor_row"),
    **{f"{kind}.floor_row": (0x38, "STATE_FLOOR_ROW", None) for kind in _KINDS},
    # (an obstacle may give its floor back with none taken, and row 0 is one like the others: it says apart whether it has one)
    "obstacle.floor_row": (0x38, "STATE_FLOOR_ROW", "obstacle.floor_taken"),
    "obstacle.floor_taken": (0x39, None, None)}}
# (a column and its row are set together, so that a cell nobody has set is none: an obstacle has the row and no cell at 2A, and its row is
# not the others')
APART = {"object": ("obstacle.floor_row", "obstacle.floor_taken")}
FIELDS = {}
# ... and the variables: {the one that had its number: (its place, what is there, its column, its row)}
CELL_VARIABLES = {"floor_map_place": (0x48FA, "STATE_FLOOR_CELL", "floor_map_column", "floor_map_row"),
                  "results_print_place": (0x48F8, "STATE_TEXT_CELL", "results_print_column", "results_print_row")}
MORE = {name: ("uint8_t", place + at) for place, _, *names in CELL_VARIABLES.values() for at, name in enumerate(names)}
_TEXT, _FLOOR = r"(\w+->bonus_results\.text|ram\.results_print)_(?:cursor|place)", r"(ram\.floor_map)_place"
EVERYWHERE = [
    (rf"cell_(column|row)\({_TEXT}\)", r"\2_\1"), (rf"cell_(column|row)\({_FLOOR}\)", r"\2_\1"),
    (rf"(?m)^(\t+){_TEXT} = cell_number\(LAYER_TEXT, (.+), ([^,\n]+)\);$", r"\1\2_column = \3;\n\1\2_row = \4;"),
    (rf"(?m)^(\t+){_FLOOR} = FLOOR_AT\((.+), ([^,\n]+)\);$", r"\1\2_column = \3;\n\1\2_row = \4;"),
    (rf"(?m)^(\t+){_TEXT} = {_TEXT};$", r"\1\2_column = \3_column;\n\1\2_row = \3_row;"),
    (r"(\.floor_(?:start|column)) = FLOOR_AT\((.+), \w+\);", r"\1 = \2;"), (r"(\.floor_row) = FLOOR_AT\(0, (\w+)\);", r"\1 = \2;"),
    (r"cell_row\((\w+->\w+\.floor_row)\)", r"\1"),
    (r"\blayer_map_(scroll_[xy])_of\(map\)", r"layer_\1(layer)"), (r"\blayer_map_(offset_(?:x|y2?))_of\(map\)", r"layer_\1(layer)"),
    # (the original leaves there the cell of the last letter, which nothing reads)
    (r"(?m)^\t+uint16_t profile_letter_place = cell_number\(LAYER_TEXT, \w+, \w+\);\n", "")]

DROPPED = {"object": ("bonus_results.text_cursor", *(f"{kind}.floor_column" for kind in _KINDS))}

NUMBERS = []

# the structure that is the drawing layer's (runtime/include/game/screen.h), with all its fields
ELSEWHERE = ("sprite_entry",)
# (what a layer's records say it by, that the C has no more: the functions of ram.h that went by it, and the record that says nothing else)
ACCESS = dict.fromkeys(("layer_map_offset_x_of", "layer_map_offset_y_of", "layer_map_offset_y2_of", "layer_map_scroll_x_of",
                        "layer_map_scroll_y_of", "layer_scroll_x_of", "layer_scroll_y_of"), "")
GONE = ("layer_scroll",)
FUNCTIONS = "/* A tile layer's scroll, by which one it is (0 A, 1 B), and what is added to it where its map's columns and rows are looked for */\n" + "\n\n".join(
    f"static inline uint16_t {to}layer_{name}(uint8_t layer)\n{{\n\treturn layer == 0 ? {at}game.layer_a_{name} : {at}game.layer_b_{name};\n}}"
    for name, to, at in (("scroll_x", "", ""), ("scroll_y", "", ""), ("offset_x", "*", "&"), ("offset_y", "*", "&"), ("offset_y2", "*", "&"))) + """

/* which of the 256 a sprite is */
static inline uint32_t sprite_number(const struct sprite_entry *sprite)
{
	return (uint32_t)(sprite - game.sprites);
}

"""
# (nothing asks for a cell's row by a pointer)
NO_FUNCTION = """\
/* The first cell of the row of the floor's map that a cell is in */
static inline uint8_t *floor_map_row(const uint8_t *cell)
{
	return &game.floor_map[(cell - game.floor_map) & ~(LAYER_COLUMNS - 1)];
}

"""
