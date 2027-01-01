# license:BSD-3-Clause
# copyright-holders:Sebastian Toyos
"""
Name:        plain_rules/board.py
Description: what only the game can tell decompiler/board.py
Version:     0.1.0
Created:     30-12-2026
Modified:    30-12-2026
Author:      Sebastian Toyos

decompiler/board.py says what each of these is for.
"""
import re

# The bank of the program's data the 053248 saw at 6000-7FFF. No read asks for it any more (plain_rules/banks.py)
KEPT = {
    "variable": "ram.window_bank", "start": "start_frames",
    "apart": {"struct palette_job": "the palettes' jobs are at 3C00-3DFF, apart from the variables at 48E8-48FF"},
    "never": {"unused_goon_update": (("run_list_1_objects",), "no list of the data puts in the types of list 1 that run it")},
}

# ---- the screen (runtime/include/game/support.h) ----

_ROW, _ALL = "LAYER_COLUMNS", "LAYER_TILES"
SCREEN = {
    # (a function without any of these draws nothing)
    "ASKS": re.compile(r"\b(?:put_(?:two_)?tile(?:_colour)?s?|fill_tiles|set_palette_colour|scroll_layer_[ab]|set_line_scroll)\("),
    "LAYERS": {"TEXT_AT": 0x2000, "LAYER_A_AT": 0x2800, "LAYER_B_AT": 0x3000}, "PLACES": {"PALETTE_AT": 0x20},
    "COLUMNS": 64, "NUMBERS_OF_A_ROW": _ROW, "ROWS": (32, "LAYER_ROWS"),
    "NUMBERS": {64: _ROW, 0x800: _ALL, 32: "LAYER_ROWS"},
    # how many cells -> the function that writes their tiles, the one that writes their colours
    "HALVES": {1: ("put_tile", "put_tile_colour"), 2: ("put_two_tiles", "put_two_tile_colours")},
    # a cell, a run of them
    "DRAW": ("draw_tile", "repeat_tile"), "ERASE": ("erase_tile", "erase_tiles"),
    # what the game leaves where there is nothing: the texts, the layers and the numbers' first digits
    "BLANK": (0x10, "BLANK_TILE"),
    # function -> (how far on the next one is, the function that does a run of them, True if it does one already)
    "RUNS": {"draw_tile": (1, "repeat_tile", False), "repeat_tile": (1, "repeat_tile", True),
             "erase_tile": (1, "erase_tiles", False), "erase_tiles": (1, "erase_tiles", True),
             "set_palette_colour": (2, "fill_palette", False)},
    # the variable that counts the rows
    "ROW": "row",
    # function -> {argument: the bits of it the runtime takes}
    "MASKS": {"scroll_layer_a": {0: 0x1FF, 1: 0xFF}, "scroll_layer_b": {0: 0x1FF, 1: 0xFF}, "set_line_scroll": {1: 0x1FF}},
    # function -> which of its arguments is a tile
    "TILES": {"put_tile": 1, "fill_tiles": 1, "draw_tile": 1},
    # the widths of the pictures in the program's data: from 1 to 36 columns, less than the 64 of a row
    "WIDTHS": ("block_width", "columns_wide", "part_width", "ram.blank_width", "ram.picture_width"),
}

# ---- the memory ----

# The stretches the game clears together: (where, of what, how many). The first five are symbols.txt's own; the others start
# at a variable with another name
VARIABLES = {
    "object_run_variables": (0x1860, "u8", 0x80),
    "floor_map": (0x4000, "u8", 0x800),
    "play_variables": (0x4860, "u8", 0xA0),
    "stage_variables": (0x4870, "u8", 0x90),
    "test_mode_variables": (0x5900, "u8", 0xF0),
    "stage_run_variables": (0x1840, "u8", 0x20),
    "scene_variables": (0x18E0, "u8", 0x20),
    "name_entry_variables": (0x3840, "u8", 0x30),
    "palette_job_slots": (0x3C00, ("struct", "palette_job"), 64),
    "demo_variables": (0x5800, "u8", 0x100),
    # (as the other three players', of which it is the first: struct player_values)
    "marge_lives": (0x49D0, "u16", None),
}
MEMORY = {"PLACES": {"palette_jobs": 0x3C00}, "LINKS": {"partner": "object"}}

# ---- what no general step can tell ----

NUMBERS = ["/* the colour of an object's sprites, in its attributes, when OBJECT_OWN_COLOUR says it has one */\n"
           "#define OBJECT_COLOUR 0x0Fu"]
_COLOUR = ("object->attributes & ~0xFu", "object->attributes & ~OBJECT_COLOUR", "its colour, by its name")
_STORY = ("fill_words(ADDRESS(object) + 0x28u, 0u, 0x18u); object->story_actor.script_number = script_number; "
          "set_parent(object, parent); object->story_actor.child_actor_11 &= 0xFF00u;",
          "CLEAR_FIELDS(object, action, story_actor.child_actor_11); object->story_actor.script_number = script_number; "
          "set_parent(object, parent);", "child_actor_11's second byte is cleared after the first", 2)

FUNCTIONS = {
    # (1A00-1FFF, that it did not clear, is no one's: game/memory.h)
    "boot": [("fill_bytes(MEMORY_VARIABLES, 0u, MEMORY_DATA - MEMORY_VARIABLES); "
              "fill_bytes(ADDRESS(&ram.bonus_2_state_and_timer), 0u, 0x1C0u); "
              "fill_bytes(ADDRESS(&ram.name_entry_state), 0u, 0x1C0u); fill_bytes(palette_jobs, 0u, 0x400u); "
              "fill_bytes(MEMORY_SPRITES, 0u, MEMORY_VARIABLES - MEMORY_SPRITES);", "memset(&ram, 0, sizeof(ram));",
              "all of the memory the game keeps things in")],
    "stage_3_cemetery_begin": [
        ("ram.floor_map = 0xFFu; copy_bytes(ADDRESS(&ram.floor_map) + 1u, ADDRESS(&ram.floor_map), LAYER_TILES - 1u);",
         "memset(ram.floor_map, 0xFF, sizeof(ram.floor_map));", "the first cell spread over all of them")],
    # (a place's column and its colour's are the same: the row's first cell, and 15 to its right)
    "test_colour_row": [
        (("row_colours = row - TILE_TO_COLOUR; colour_place = (row_colours & ~0xFFu) | ((row_colours & 0xC0u) + 0xFu);",
          "row_colours = row - TILE_TO_COLOUR; colour_place = (row_colours & 0xFFC0u) + 0xFu;"),    # (after the bytes pass)
         "uint16_t place = 0; place = (row & ~(LAYER_COLUMNS - 1u)) + 15u;", "from the row's column 15"),
        ("colour_place += 0x11u;", "place += 17u;", "the same place"),
        ("fill_bytes(colour_place, colour, count);", "colour_tiles(place, colour, count);", "the colour of the row's cells")],
    "story_actor_run": [_STORY],
    "story_clear_player": [("fill_bytes(ADDRESS(player) + 0x28u, 0u, 0x2Fu);", "CLEAR_FIELDS(player, action, per_kind_56);", "its fields by name")],
    "clear_sprites": [
        ("place = MEMORY_SPRITES; bytes_left = MEMORY_SPRITES_SIZE; do { for (words_left = 8u; words_left != 0u; words_left--) "
         "{ put_sprite_word(place, 0u); place += 2u; } bytes_left -= 0x10u; } while (bytes_left != 0u);",
         "struct sprite_entry *sprite = NULL; uint16_t sprites_left = 0; sprite = SPRITE_ENTRY(MEMORY_SPRITES); "
         "for (sprites_left = MEMORY_SPRITES_SIZE / sizeof(*sprite); sprites_left != 0u; sprites_left--) "
         "{ memset(sprite, 0, sizeof(*sprite)); sprite = AFTER(sprite, 1); }", "a sprite at a time")],
    "stage_7_scene_lift": [("row_offset = ($row) * LAYER_COLUMNS; tile = LAYER_B_AT(0, 0) + row_offset;",
                            "tile = LAYER_B_AT(0, $row);", "the row by its number")],
    "bonus_results_draw_box": [
        ("for (column = 0u; column < 8u; column++) put_tile_colour(tiles + column, colour);", "colour_tiles(tiles, colour, 8u);",
         "the colour of a row of the box"),
        ("tiles = (screen_x >> 3) + TEXT_AT(0, 11);", "tiles = TEXT_AT(screen_x >> 3, 11);",
                                "the column the x is in")],
    "hat_goon_brawler_set_up": [_COLOUR], "goon_striker_set_up": [_COLOUR], "robot_setup": [_COLOUR],
    "teacup_goon_knocked": [_COLOUR],
    "find_layer_column": [("0x40u * ((ram.map_draw_scroll & 0xE0u) >> 3)", "LAYER_COLUMNS * ((ram.map_draw_scroll & 0xE0u) >> 3)",
                           "so many rows down")],
    "find_layer_row": [("0x40u * ((uint8_t)$y >> 3)", "LAYER_COLUMNS * ((uint8_t)$y >> 3)", "so many rows down")],
    "floor_cell_at": [("0x40u * ((uint8_t)$y >> 3)", "LAYER_COLUMNS * ((uint8_t)$y >> 3)", "so many rows down")],
    # (what goes past the layer's last cell is at its first ones)
    "game_start_draw_portraits": [("(tile & 0x7FFu) | 0x2800u", "LAYER_A_AT(0, 0) + tile % LAYER_TILES", "round the layer", 2)],
    # (a command of a voice ends in 28 at most, and the players are 0 to 4: nothing to carry)
    "player_play_voice": [("command = (command & ~0xFFu) | (uint8_t)(command + player->kind); vector_queue_sound(command);",
                           "vector_queue_sound(command + player->kind);", "each player has its own, one after another")],
    # (every place in the test mode's texts is a row from 1 to 26 and a column from 2 to 30: nothing to carry)
    "test_print": [("place_row_offset = (uint8_t)(tile + 0x30u) << 6; "
                    "tiles = ((place_row_offset & ~0xFFu) | (uint8_t)(place_row_offset + *text)) + TEXT_AT(12, 2);",
                    "tiles = TEXT_AT(12 + *text, 2 + character);", "a row and a column, as the text has them")],
    # (its two bytes: the placement, 14 to 17, and how many are left)
    "stage_7_scene_set_up": [
        ("record_and_count = 0x1404u; do { record_number = record_and_count >> 8; $a; $b; $c; $d; record_and_count += 0x100u; "
         "placements_left = record_and_count; record_and_count = (record_and_count & ~0xFFu) | (uint8_t)(placements_left - 1u); "
         "} while (placements_left != 1u);",
         "for (record_number = 0x14u; record_number < 0x18u; record_number++) { $a; $b; $c; $d; }", "four of them")],
}
HEADS = {}
