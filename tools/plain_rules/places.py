# license:BSD-3-Clause
# copyright-holders:Sebastian Toyos
"""
Name:        plain_rules/places.py
Description: what only the game can tell decompiler/places.py
Version:     0.2.0
Created:     30-12-2026
Modified:    30-12-2026
Author:      Sebastian Toyos
"""
# ---- the kinds of place ----

LAYERS = ("TEXT_AT", "LAYER_A_AT", "LAYER_B_AT")
OBJECTS = 33
# (the cells of the EEPROM the test mode chooses, 68 to 77, by the variables eeprom_load_settings leaves them in)
SETTINGS = {0x69: "COIN", 0x6C: "DIFFICULTY", 0x6D: "LIVES", 0x6E: "ATTRACT_SOUND", 0x6F: "SCREEN_FLIP", 0x70: "COIN_SLOTS",
            0x71: "SOUND_OUTPUT", 0x72: "FIRST_CREDIT_COINS"}


def tile(place):
    """A tile's place, by its layer, its column and its row (the end of them all: the row below the last one)"""
    layer, at = divmod(place - 0x2000, 0x800)
    if layer == len(LAYERS):
        return "LAYER_B_AT(0, LAYER_ROWS)"
    return f"{LAYERS[layer]}({at % 64}, {at // 64})"


def palette(place):
    return f"PALETTE_AT({place // 0x20})" if place % 0x20 == 0 else None


def game_object(place):
    number, off = divmod(place - 0x4A40, 0x60)
    return None if off else f"ADDRESS(OBJECT_NUMBER({number}))"


def setting(place):
    return f"{SETTINGS[place - 0x59F0]}_SETTING_CELL"


KINDS = {
    "tile": {"first": 0x2000, "end": 0x3800, "form": tile, "row": ("LAYER_COLUMNS", 0x40), "all": ("LAYER_TILES", 0x800)},
    "colour": {"first": 0, "end": 0x1800, "form": None, "row": ("LAYER_COLUMNS", 0x40), "all": ("LAYER_TILES", 0x800),
               "to": ("tile", 0x2000, "TILE_TO_COLOUR")},
    # (the floor's map has a cell a tile of a layer)
    "floor": {"form": None, "row": ("LAYER_COLUMNS", 0x40), "all": ("LAYER_TILES", 0x800)},
    "palette": {"first": 0, "end": 0xFFF, "form": palette},
    "sprite": {"first": 0x2000, "end": 0x2000, "form": lambda place: "MEMORY_SPRITES",
               "row": ("OBJECT_SPRITES", 0x80)},
    "setting": {"first": 0x5A59, "end": 0x5A62, "form": setting},
    "object": {"first": 0x4A40, "end": 0x4A40 + OBJECTS * 0x60, "form": game_object},
    # (the kind and the animation, a byte each, of a player's second sprite: the program's places it is left with, below)
    "look": {"names": {"player_state_handlers_ADDRESS": "LOOK_LEFT_BY_STATE",
                       "player_use_held_by_kind_ADDRESS": "LOOK_LEFT_BY_HELD",
                       "hit_spark_height_ADDRESS": "LOOK_LEFT_BY_HIT",
                       "team_move_animation_offsets_ADDRESS": "LOOK_LEFT_BY_TEAM"}},
}

TAKES = {
    **{name: {0: "tile"} for name in (
        "put_tile", "put_two_tiles", "tile_at", "tile_colour_at", "put_tile_colour", "two_tile_colours_at",
        "put_two_tile_colours", "fill_tiles", "copy_tiles")},
    **{name: {0: "palette"} for name in (
        "set_palette_colour", "set_palette_byte", "palette_colour_at", "palette_byte_at", "copy_palette", "clear_palette")},
    "put_sprite_word": {0: "sprite"},
    "FLOOR_MAP_CELL": {0: "floor"},
    **{name: {0: "setting"} for name in ("test_read_setting", "test_write_setting", "test_choose_setting")},
    "player_start_effect": {0: "look"},
}
FIELDS = {"sprites": "sprite"}
VARIABLES = {"bonus_results_start": {"parent": "tile"}}      # (object->parent is there the place its number is printed at)
RECORDS = {"struct object": "object"}
NAMES = {"look": "effect_look"}
MACROS = {"OBJECT": "struct object", "OBJECT_NUMBER": "struct object"}

# ---- the program's data the state keeps the place of ----

DATA = {"behaviour": "uint8_t", "cage_part_offsets": "struct cage_part_offset", "path": "uint16_t"}
FIXED, BANK, WINDOW, PLACES = (0x78000, 0x8000), 0x2000, 0x6000, 0x100000
LOADED = {**{f"palette_sets_0_{load}": "uint16_t" for load in range(4)},
          **{f"bonus_result_{what}": "uint8_t" for what in ("text", "player_text", "no_points_text")},
          "krusty_balloon_knocked_up_actions": "uint8_t", "krusty_balloon_volley_actions": "uint8_t"}

# ---- what no general step can tell ----

_HALF = "words_left = 0x400u;", "words_left = LAYER_TILES / 2u;", "two tiles at a time"

FUNCTIONS = {
    "boot": [
        ("fill_bytes(ADDRESS(&ram.floor_map), 0u, 0x2000u);",
         "fill_bytes(MEMORY_VARIABLES, 0u, MEMORY_DATA - MEMORY_VARIABLES);", "all of the variables"),
        ("fill_bytes(0x2000u, 0u, 0x2000u);", "fill_bytes(MEMORY_SPRITES, 0u, MEMORY_VARIABLES - MEMORY_SPRITES);",
         "the sprites' memory, up to the variables"),
        ("clear_palette(0u, 0x1000u);", "clear_palette(PALETTE_AT(0), PALETTE_PLACES);", "all of the palette"),
        # (load_palettes chooses bank 2D before it reads: 71E0 there is 05B1E0)
        ("load_palettes(0u, boot_table_ADDRESS, 0xFu);", "load_palettes(PALETTE_AT(0), palette_sets_0_3, 0xFu);",
         "the palettes of the set 0, by name"),
        ("load_palettes(0x400u, 0x6F00u, palette_count);", "load_palettes(PALETTE_AT(32), palette_sets_0_0, palette_count);",
         "the same"),
        ("load_palettes(0x800u, 0x6000u, palette_count);", "load_palettes(PALETTE_AT(64), palette_sets_0_1, palette_count);",
         "the same"),
        ("load_palettes(0xA00u, 0x6860u, palette_count);", "load_palettes(PALETTE_AT(80), palette_sets_0_2, palette_count);",
         "the same")],
    "load_palettes": [
        ("colours = DATA_LIST(uint16_t, source);", "", "it is given them"),
        ("colour = *colours;", "colour = *source;", "it is given them"),
        ("colours++;", "source++;", "it is given them")],
    "palette_job_load_sets": [
        ("source = palette_load->source;", "", "the colours that are there"),
        ("load_palettes(destination, source, palettes);",
         "load_palettes(destination, DATA_LIST(uint16_t, palette_load->source), palettes);", "the colours that are there")],
    "clear_layer_a": [_HALF],
    "clear_layer_b": [_HALF],
    "clear_sprites": [("bytes_left = 0x1000u;", "bytes_left = MEMORY_SPRITES_SIZE;", "all of the sprites")],
    "stage_3_cemetery_begin": [
        ("copy_bytes(0x4001u, ADDRESS(&ram.floor_map), 0x7FFu);",
         "copy_bytes(ADDRESS(&ram.floor_map) + 1u, ADDRESS(&ram.floor_map), LAYER_TILES - 1u);",
         "the first cell of the floor's map over all of it")],
    "cemetery_scroll_slow_down": [
        ("FLOOR_MAP_CELL(ADDRESS(&ram.floor_map) + 0x460u)", "FLOOR_MAP_CELL(FLOOR_AT(32, 17))", "the cell, by where it is")],
    # (the next row, after the columns done of this one)
    "game_start_draw_portraits": [("tile += 0x37u;", "tile += LAYER_COLUMNS - 9u;", "the row is 9 columns")],
    "draw_boot_pattern": [("place += 0x1Cu;", "place += LAYER_COLUMNS - 36u;", "the row is 18 pairs", 2)],
    "test_write_setting": [
        ("(int16_t)setting < 0x5A58 || setting > 0x5A67u", "setting < FIRST_SETTING_CELL || setting > LAST_SETTING_CELL",
         "one that is not the EEPROM's"),
        ("setting - 0x59F0u", "setting", "the cell")],
    "test_read_setting": [
        ("(int16_t)setting < 0x5A58 || setting > 0x5A67u", "setting < FIRST_SETTING_CELL || setting > LAST_SETTING_CELL",
         "one that is not the EEPROM's"),
        ("setting - 0x59F0u", "setting", "the cell")],
    "bonus_results_draw_box": [
        ("tiles = box_start - 0x2000u;", "tiles = box_start;", "the same tiles"),
        ("fill_bytes(tiles, colour, 8u);", "for (column = 0u; column < 8u; column++) put_tile_colour(tiles + column, colour);",
         "their colours")],
    "bonus_results_place_next": [
        ("box_text = bonus_result_player_text_ADDRESS;", "const uint8_t *text = NULL; text = bonus_result_player_text;",
         "the text by name"),
        ("box_text = bonus_result_no_points_text_ADDRESS;", "text = bonus_result_no_points_text;", "the text by name"),
        ("box_text = bonus_result_text_ADDRESS;", "text = bonus_result_text;", "the text by name"),
        ("box->bonus_results.text = box_text;", "box->bonus_results.text = data_place(text);", "where it is, for the state")],
    # (with no player left the balloon drops toward what the program has there, read as an object's place)
    "krusty_balloon_knocked_up": [
        ("krusty_balloon_knocked_up_stomp(object, krusty_balloon_knocked_up_actions_ADDRESS);",
         "krusty_balloon_knocked_up_stomp(object);", "said where it is used")],
    "krusty_balloon_knocked_up_stomp": [
        ("krusty_balloon_stomp(object, OBJECT(step_handlers));",
         "krusty_balloon_stomp(object, OBJECT(data_place(krusty_balloon_knocked_up_actions)));", "by name")],
    "krusty_balloon_volley": [
        ("krusty_balloon_volley_shrink(object, krusty_balloon_volley_actions_ADDRESS);",
         "krusty_balloon_volley_shrink(object);", "said where it is used")],
    "krusty_balloon_volley_shrink": [
        ("krusty_balloon_stomp(object, OBJECT(step_handlers));",
         "krusty_balloon_stomp(object, OBJECT(data_place(krusty_balloon_volley_actions)));", "by name")],
    # (on its marked frame the boss turns toward what follows its hit box in the program, read as an object's place)
    "stage_7_boss_set_hit_box": [
        ("OBJECT(stage_7_boss_hit_boxes_ADDRESS + (box_number + 1u) * 8u)",
         "OBJECT(data_place(box_record + 1))", "what follows the box, by the box")],
    "stage_7_boss_order_ninja": [
        ("OBJECT_VARIABLE(object + (uint8_t)((door_number << 1) + 0x33u))",
         "AFTER(OBJECT_VARIABLE(ADDRESS(&object->stage_7_boss.door_3)), door_number)", "one of its four doors")],
    "robot_advance_shock_sparks": [
        ("CHILD_OBJECT(spark_record)", "DATA_LIST(struct child_object, spark_record)", "the record itself")],
    "robot_far_shock_sparks": [
        ("CHILD_OBJECT(spark_record)", "DATA_LIST(struct child_object, spark_record)", "the record itself")],
    "robot_near_shock_sparks": [
        ("CHILD_OBJECT(spark_record)", "DATA_LIST(struct child_object, spark_record)", "the record itself")],
    "scene_put_placement": [("OBJECT(default_object)", "default_object", "it is given the object")],
    "stage_7_scene_new_object": [("return ADDRESS(free_slot);", "return free_slot;", "the object itself")],
    "stage_7_scene_put_chain": [
        ("new_object = stage_7_scene_new_object();", "struct object *slot = NULL; slot = stage_7_scene_new_object();",
         "the object itself", 3),
        ("stage_7_scene_put_link(new_object, $record)", "stage_7_scene_put_link(slot, $record)", "the object itself", 2),
        ("ram.chain_lead_link = new_object;", "ram.chain_lead_link = ADDRESS(slot);", "where it is"),
        ("ram.chain_end_link = new_object;", "ram.chain_end_link = ADDRESS(slot);", "where it is"),
        ("ram.chain_last_link = new_object;", "ram.chain_last_link = ADDRESS(slot);", "where it is")],
    # (a list of children, each after the number of players it is for)
    "car_doors_let_out_enemies": [
        ("spawn = door_spawn_lists[$which];",
         "const uint8_t *record = NULL; record = DATA_LIST(uint8_t, door_spawn_lists[$which]);", "the list itself"),
        ("DOOR_SPAWN(spawn)->players", "*record", "the list itself"),
        ("spawn++;", "record++;", "the list itself"),
        ("CHILD_OBJECT(spawn)", "DATA_AT(struct child_object, record)", "the list itself"),
        ("spawn += 8u;", "record += 8;", "the list itself")],
    "door_let_out_list": [
        ("first_spawn_record = lists[$which]; spawn = first_spawn_record + 1u; "
         "fewest_players = DOOR_SPAWN(first_spawn_record)->players;",
         "const uint8_t *record = NULL; record = DATA_LIST(uint8_t, lists[$which]); fewest_players = *record; record++;",
         "the list itself"),
        ("DOOR_SPAWN(spawn)->players", "*record", "the list itself"),
        ("spawn++;", "record++;", "the list itself"),
        ("CHILD_OBJECT(spawn)", "DATA_AT(struct child_object, record)", "the list itself"),
        ("spawn += 8u;", "record += 8;", "the list itself")],
    "police_car_door_open": [
        ("release = police_car_door_lists[$which];",
         "const uint8_t *record = NULL; record = DATA_LIST(uint8_t, police_car_door_lists[$which]);", "the list itself"),
        ("CAR_DOOR_RELEASE(release)->players", "*record", "the list itself"),
        ("release++;", "record++;", "the list itself"),
        ("CHILD_OBJECT(release)", "DATA_AT(struct child_object, record)", "the list itself"),
        ("release += 8u;", "record += 8;", "the list itself")],
    # the players' second sprite: what is left in it is the place of the data just read
    "player_steer": [
        ("player_walk_velocities[(joystick & JOYSTICK)].x_speed", "steered->x_speed", "the record"),
        ("&player_walk_velocities[(joystick & JOYSTICK)]", "steered", "the record", 2),
        ("velocity = player_walk_velocities_ADDRESS + ((joystick & JOYSTICK) << 2) + 2u;",
         "const struct velocity *steered = NULL; steered = &player_walk_velocities[joystick & JOYSTICK];", "the record"),
        ("return velocity;", "return data_place(steered) + 2u;", "where it is", 2)],
    "player_walk": [
        ("velocity_record = velocities + (uint8_t)(joystick << 2);",
         "const struct velocity *velocity = NULL; velocity = &velocities[joystick];", "the record (a joystick has 4 bits)"),
        ("VELOCITY(velocity_record)->x_speed", "velocity->x_speed", "the record"),
        ("VELOCITY(velocity_record)", "velocity", "the record"),
        ("velocity_record + 2u", "data_place(velocity) + 2u", "where it is")],
    "player_team_walk": [
        ("player_team_stand(walk_velocities, player);", "player_team_stand(data_place(walk_velocities), player);",
         "where it is", 2)],
    "player_team_move": [
        ("player_team_stand(player_walk_velocities_ADDRESS, player);",
         "player_team_stand(data_place(player_walk_velocities), player);", "where it is")],
    "player_set_animation": [
        ("player_take_touches(carry_offsets, player);", "player_take_touches(data_place(carry_offsets), player);", "where it is", 3),
        ("kind_offsets = carry_offsets + (int8_t)(animation_offset + player->kind + player->kind);", "", "the record"),
        ("offset = XZ_OFFSET(kind_offsets);",
         "offset = &carry_offsets[(int8_t)(animation_offset + player->kind + player->kind) / 2];", "the record"),
        ("kind_offsets + 1u", "data_place(offset) + 1u", "where it is")],
    "player_place_carried": [
        ("kind_offsets = offsets + (int8_t)(player->kind << 1);", "", "the record"),
        ("offset = CARRIED_OFFSET(kind_offsets);", "offset = &offsets[player->kind];", "the player's record (kinds 0 to 3)"),
        ("return kind_offsets + 1u;", "return data_place(offset) + 1u;", "where it is")],
    "player_show_hit_spark": [
        ("HIT_SPARK_HEIGHT(spark_height)", "*spark_height", "the height"),
        ("return spark_height;", "return data_place(spark_height);", "where it is")],
    "player_ground_attack": [
        ("spark_height = player_show_hit_spark(spark_height, player);",
         "spark_height = player_show_hit_spark(hit_spark_height, player);", "every caller hands that one")],
    "player_take_touches": [
        ("team_move_record = team_moves_by_characters_ADDRESS + (uint8_t)((uint32_t)((player->kind << 2) + other->kind) << 3);",
         "", "the record"),
        ("team_move_record + 2u", "data_place(move_record) + 2u", "where it is (team_moves is a record further on)")],
    "stage_8_boss_reel": [
        ("stage_8_boss_hit_limits_address[0] + (int8_t)players + 0x2000u",
         "TEXT_AT(0, 0) + stage_8_boss_hit_limits_address[0] + (int8_t)players",
         "the limits' first two bytes (05 0A) taken as a place, which is that of a text's tile's colour")],
}
HEADS = {
    "scene_put_placement": {"uint16_t default_object": "struct object *default_object"},
    "stage_7_scene_new_object": {"return": "struct object *"},
    "stage_7_scene_put_link": {"uint16_t new_object": "struct object *new_object"},
    "stage_7_boss_order_ninja": {"uint16_t object": "struct object *object"},
    "load_palettes": {"uint16_t source": "const uint16_t *source"},
    "krusty_balloon_knocked_up_stomp": {"uint16_t step_handlers": None},
    "krusty_balloon_volley_shrink": {"uint16_t step_handlers": None},
    "player_walk": {"uint16_t velocities": "const struct velocity *velocities"},
    "player_team_walk": {"uint16_t walk_velocities": "const struct velocity *walk_velocities"},
    "player_set_animation": {"uint16_t carry_offsets": "const struct xz_offset *carry_offsets"},
    "player_place_carried": {"uint16_t offsets": "const struct carried_offset *offsets"},
    "player_release_throw": {"uint16_t offsets": "const struct carried_offset *offsets"},
    "player_show_hit_spark": {"uint16_t spark_height": "const uint8_t *spark_height"},
}

# ---- the header's names ----

NUMBERS = [
    "/* A tile's place, by its column and its row, in each of the three layers */\n"
    "#define TEXT_AT(column, row)    (TILE_PLACES + (row) * LAYER_COLUMNS + (column))",
    "#define LAYER_A_AT(column, row) (TEXT_AT(column, row) + LAYER_TILES)",
    "#define LAYER_B_AT(column, row) (TEXT_AT(column, row) + 2 * LAYER_TILES)",
    "#define FLOOR_AT(column, row)   (ADDRESS(&ram.floor_map) + (row) * LAYER_COLUMNS + (column))    /* a cell of the floor's map */",
    "/* The place of a palette's first colour: two places a colour, 16 colours a palette */\n"
    "#define PALETTE_AT(palette) ((palette) * 2u * 16u)",
    "/* The places an object's 8 sprites take */\n"
    "#define OBJECT_SPRITES 0x80u",
    "/* The test mode knows a setting the EEPROM keeps by its cell there: from the first to the last of them */\n"
    "#define FIRST_SETTING_CELL 0x68u",
    "#define LAST_SETTING_CELL 0x77u",
    "/* What a player's second sprite (its effects') is left with as its kind and its animation, a byte each, when it goes off:\n"
    "   the original left there the place of its program it was at, by the way the player came. Where that is a record just\n"
    "   read, data_place() says it; these are the others (LOOK_LEFT_BY_HELD is the hit of a throw in the air too) */\n"
    "#define LOOK_LEFT_BY_STATE 0x7D51u",
    "#define LOOK_LEFT_BY_STATE 0x7D51u",
    "#define LOOK_LEFT_BY_HELD 0x7DE1u",
    "#define LOOK_LEFT_BY_HIT 0x7E3Bu",
    "#define LOOK_LEFT_BY_TEAM 0x7E3Du",
    *(f"#define {name}_SETTING_CELL 0x{cell:X}u" for cell, name in SETTINGS.items()),
]
