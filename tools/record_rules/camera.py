# license:BSD-3-Clause
# copyright-holders:Sebastian Toyos
"""The camera, the stages, the engine and the props: what keeps their data, and their work RAM, by address.

LEFTOVERS goes before what no one reads is taken out (leftovers.py), so that a value no one needs any more takes its
parameter or its result with it; FUNCTIONS right before records.py."""

# (the check's x and y records, two each, and the scroll's that follows them: an entry's data)
_CAMERA_DATA = "CAMERA_ENTRY(ram.stage_record_entry)->data"

_CAMERA_FLAGS_OLD = (
    "entry_data = camera_scroll_layers(entry_data); "
    "ram.layer_a_edges_on = CAMERA_SCROLL(entry_data)->main_layer; "
    "layer_b_edges_at = entry_data + 1u; "
    "ram.layer_b_edges_on = CAMERA_SCROLL(layer_b_edges_at)->main_layer; "
    "columns_at = layer_b_edges_at + 1u; "
    "ram.layer_columns_on = CAMERA_SCROLL(columns_at)->main_layer; "
    "rows_at = columns_at + 1u; "
    "entry_data = rows_at + 1u; "
    "ram.layer_rows_on = CAMERA_SCROLL(rows_at)->main_layer; "
    "ram.stage_scrolls_on = CAMERA_SCROLL(entry_data - 0x1u)->ratio;")

_CAMERA_FLAGS_NEW = (
    f"uint16_t scroll = 0; scroll = {_CAMERA_DATA} + 12u; camera_scroll_layers(scroll); "
    "ram.layer_a_edges_on = CAMERA_SCROLL(scroll)->layer_a_edges; "
    "ram.layer_b_edges_on = CAMERA_SCROLL(scroll)->layer_b_edges; "
    "ram.layer_columns_on = CAMERA_SCROLL(scroll)->columns; "
    "ram.layer_rows_on = CAMERA_SCROLL(scroll)->rows; "
    "ram.stage_scrolls_on = CAMERA_SCROLL(scroll)->scrolls;")

# (the loop that clears an object's words one by one, counting them down in the memory, to 0)
_CLEAR_LIST = [
    ("do { WORD_VARIABLE(ADDRESS(object_place))->value = 0u; object_place = OBJECT(ADDRESS(object_place) + 2u); "
     "words_left = ram.cleared_object_words_left; ram.cleared_object_words_left = words_left - 1u; } "
     "while (words_left != 1u);",
     "fill_words(ADDRESS(object_place), 0u, 0x30u); ram.cleared_object_words_left = 0u;", "the object's words"),
    ("AFTER(object_place, -1)->sprites = ADDRESS(saved_sprites);",
     "object_place->sprites = ADDRESS(saved_sprites); object_place = AFTER(object_place, 1);", ""),
]

LEFTOVERS = {
    # (the list is the table of the doors' lists, given by its place: not an object)
    "params": {"door_let_out_list": {"lists": "uint16_t"}},
    "functions": {
        # ---- the camera: the record's entry is the state's, the data it points at read from there
        "camera_update": [
            ("entry_data = CAMERA_ENTRY(entry)->data;", f"uint16_t checks = 0; checks = {_CAMERA_DATA};",
             "the entry is the state's"),
            ("entry_data = camera_check_x(entry, entry_data); entry_data = camera_check_y(entry_data);",
             f"camera_check_x(entry, checks); checks = {_CAMERA_DATA}; camera_check_y(checks + 6u);",
             "the x check may move on to the next entry: its data, the y checks after the two of x"),
            (_CAMERA_FLAGS_OLD, _CAMERA_FLAGS_NEW, "the scroll's record, after the four checks"),
            ("return entry_data;", "return 0u;", "no one reads it"),
        ],
        "camera_next_entry_at_x": [
            ("CAMERA_ENTRY(entry)->x", "CAMERA_ENTRY(ram.stage_record_entry)->x", "the state's entry"),
        ],
        "camera_next_entry": [
            ("entry += 4u; ram.stage_record_entry = entry;",
             "ram.stage_record_entry += 4u; entry = ram.stage_record_entry;", "the state's entry is what moves on"),
        ],
        "camera_scroll_layers": [
            ("main_layer = CAMERA_SCROLL(entry_data)->main_layer; entry_data++;",
             "main_layer = CAMERA_SCROLL(entry_data)->main_layer;", "the record's fields by name"),
            ("ratio = CAMERA_SCROLL(entry_data)->main_layer; entry_data++;",
             "ratio = CAMERA_SCROLL(entry_data)->ratio;", ""),
            # (the two records' places are the words before the records themselves)
            ("LAYER_SCROLL(layer_scrolls_ADDRESS + (int8_t)(main_layer << 1) - 0x4u)->x",
             "layer_scroll_records[(int8_t)(main_layer << 1) / 2]", "the layer's record"),
            ("LAYER_SCROLL(layer_scrolls_ADDRESS + (uint8_t)(((ram.camera_main_layer + 1u) & 1u) << 1) - 0x4u)->x",
             "layer_scroll_records[(ram.camera_main_layer + 1u) & 1u]", "the other layer's"),
            ("return entry_data;", "return 0u;", "no one reads it"),
        ],
        "cemetery_scroll_up": [
            ("step_word = offset_record + 2u;",
             "uint16_t offset_y = 0; offset_y = LAYER_OFFSET_STEP(offset_record)->offset_y;", "the step's offset"),
            ("step_word += 2u;", "offset_y = LAYER_OFFSET_STEP(offset_record + 4u)->until;",
             "past the step: the next record's first word"),
            ("LAYER_STEP_WORD(step_word)", "offset_y", ""),
        ],
        "cemetery_scroll_slow_down": [
            ("tile = FLOOR_MAP_CELL(0x4460u);", "tile = FLOOR_MAP_CELL(ADDRESS(&ram.floor_map) + 0x460u);",
             "a cell of the floor map"),
            ("tile = FLOOR_MAP_CELL(ADDRESS(tile) + 1u);", "tile = AFTER(tile, 1);", "the next cell"),
        ],
        # ---- the spawns: the state's place moves on by itself, the records read go by pointer
        "enemy_waves_spawn": [
            ("spawn += 8u;", "spawn += 8u; object->enemy_waves.spawns += 8u;", "the state's place moves with it"),
            ("object->enemy_waves.spawns = spawn;", "", ""),
        ],
        # ---- the doors and props
        "door_let_out_list": [
            ("DOOR_SPAWN_LIST(ADDRESS(lists) + (int8_t)(object->door.spawn_list << 1))",
             "DOOR_SPAWN_LIST(lists + (int8_t)(object->door.spawn_list << 1))", "the list is its place"),
            ("vector_spawn_child(object, &spawn, &lists, &ignored16, &slot_found);",
             "struct object *child = NULL; vector_spawn_child(object, &spawn, &child, &ignored16, &slot_found);",
             "the child is not the list"),
            ("return ADDRESS(lists);", "return 0u;", "no one reads it", 2),
        ],
        "car_doors_let_out_enemies": [
            ("vector_spawn_child(object, &spawn, &lists, &ignored16, &slot_found);",
             "struct object *child = NULL; vector_spawn_child(object, &spawn, &child, &ignored16, &slot_found);",
             "it is a child"),
            ("return ADDRESS(lists);", "return 0u;", "no one reads it"),
        ],
        "door_glass_let_out_enemies": [
            ("OBJECT(door_glass_enemy_lists_ADDRESS)", "door_glass_enemy_lists_ADDRESS", "a table of lists")],
        "door_shop_let_out_enemies": [
            ("OBJECT(door_shop_enemy_lists_ADDRESS)", "door_shop_enemy_lists_ADDRESS", "a table of lists")],
        "door_street_let_out_enemies": [
            ("OBJECT(door_street_enemy_lists_ADDRESS)", "door_street_enemy_lists_ADDRESS", "a table of lists")],
        "krustyland_door_start": [
            ("DOOR_RELEASE(door_release - 0x2u)", "DOOR_RELEASE(object->krustyland_door.release - 0x2u)",
             "the word before the list, from the state's place", 2),
        ],
        "krustyland_door_open": [
            ("DOOR_RELEASE(release)", "DOOR_RELEASE(object->krustyland_door.release)", "the state's place in the list", 2),
            ("object->krustyland_door.release = release;", "object->krustyland_door.release += 2u;", ""),
        ],
        "poster_pair_start": [
            ("pair = OBJECT(poster_pair_setup_ADDRESS); vector_object_setup(object, ADDRESS(pair));",
             "vector_object_setup(object, poster_pair_setup_ADDRESS);", "a setup record, not the pair"),
        ],
        "moes_street_scenery_dropper_start": [
            ("vector_object_setup(object, floor_start);",
             "vector_object_setup(object, moes_street_scenery_dropper_setup_ADDRESS);",
             "the setup record by name: the variable is the floor's place from then on"),
        ],
        "bystander_start": [
            ("BYSTANDER_ANIMATION_SET(bystander_animation_set)",
             "BYSTANDER_ANIMATION_SET(object->bystander.animations)", "the set the state keeps"),
        ],
        "start_object_from_setup": [
            ("set_hit_box(object, box);", "set_hit_box(object, object->hit_box);", "the box the state keeps"),
        ],
        "food_jump_out_start": [
            # (the four words before food_moves are food_move_choices)
            ("chosen_move = ((FOOD_MOVE(food_moves_ADDRESS + (uint8_t)((object->parameter & 3u) << 1) - 0x8u)->animation "
             "<< 8) | FOOD_MOVE(food_moves_ADDRESS + (uint8_t)((object->parameter & 3u) << 1) - 0x8u)->hit_kind);",
             "chosen_move = food_move_choices[object->parameter & 3u];", "the move chosen by the spawn's state"),
        ],
        # ---- the engine
        "clear_objects": [
            ("object_place = ADDRESS(OBJECT_NUMBER(0));",
             "struct object *object = NULL; object = OBJECT_NUMBER(0);", "the objects, one by one"),
            ("do { WORD_VARIABLE(object_place)->value = 0u; object_place += 2u; words_left = ram.cleared_words_left; "
             "ram.cleared_words_left = words_left - 1u; } while (words_left != 1u);",
             "fill_words(ADDRESS(object), 0u, 0x30u); ram.cleared_words_left = 0u;", "an object's words"),
            ("OBJECT(object_place - 0x60u)->sprites = sprite_place;",
             "object->sprites = sprite_place; object = AFTER(object, 1);", ""),
            ("object_place != 0x56A0u", "object != OBJECT_NUMBER(33)", "past the last object"),
            ("*p_object_place = object_place;", "", "where it ends, which no one reads"),
        ],
        "clear_enemy_objects": _CLEAR_LIST,
        "clear_list_1_objects": _CLEAR_LIST,
        "floor_cell_at": [
            ("FLOOR_CELL(*p_cell_address)", "FLOOR_CELL(ADDRESS(&ram.floor_map) + cell_offset)",
             "the cell of the floor map"),
        ],
        "obstacle_raise_floor": [
            ("floor_place = object->obstacle.floor_row + column;",
             "struct floor_cell *cell = NULL; cell = FLOOR_CELL(object->obstacle.floor_row + column);",
             "the cell, by pointer", 2),
            ("FLOOR_CELL(floor_place + 0x40u)", "AFTER(cell, 64)", "the row under it"),
            ("FLOOR_CELL(floor_place)", "cell", "", 2),
            ("*p_floor_place = floor_place;", "", "where it ends, which no one reads"),
        ],
    },
}

FUNCTIONS = {
    # the record is taken once the bank is chosen: a pointer to it lasts
    "spawn_stage_objects": [
        ("spawn = ram.spawn_next;", "const struct spawn *record = NULL; record = SPAWN(ram.spawn_next);",
         "the state's next spawn"),
        ("SPAWN(spawn)", "record", "", 12),
        ("ram.spawn_next = spawn + 8u;", "ram.spawn_next += 8u;", "", 4),
    ],
}
