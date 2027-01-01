# license:BSD-3-Clause
# copyright-holders:Sebastian Toyos
"""The rules of video/*.c (decompiler/records.py): {function: [(old, new, why[, times])]}"""

# The records of a tile layer, of a scene's area, of a tile picture's place and of a palette load are in the program that is
# always there (07ECA1, 07ECD1-07EF54, 07EFB7, 07E9E7): the pointer to one reads the same whatever bank is chosen.

# (a map's block is read a byte at a time by all that draw it: its colour, its floor pattern, its 16 tiles)
BYTES = ("layer_block",)


def layer_map(assignment, times):
    """The layer's record, read by pointer"""
    return [(assignment, assignment.replace("layer_map =", "const struct layer_map *map = NULL; map = LAYER_MAP(")
             .replace("( ", "(")[:-1] + ");", "the layer's record"),
            ("LAYER_MAP(layer_map)", "map", "the layer's record", times)]


def scene_area(kind, lists, chosen, times):
    """The area's record of a scene, read by pointer; 'chosen': the statement that follows it"""
    value = f"SCENE_AREA_LIST({lists} + (int8_t)(scene_number << 1)) + (int8_t)(ram.map_area << 2)"
    return [(f"scene_area = {value}; {chosen}",
             f"const struct scene_area *{kind} = NULL; {kind} = SCENE_AREA({value}); {chosen}", "the area's record"),
            ("SCENE_AREA(scene_area)", kind, "the area's record", times)]


def draw_block(column):
    """A map block: its colour's byte, its floor pattern's and its tiles'"""
    return [(f"colour = LAYER_BLOCK(block)->colour; tile_cell = block + 2u + (int8_t){column};",
             f"colour = BLOCK_TILE(block); tile_cell = block + 2u + (int8_t){column};", "a block is read a byte at a time")]


def column_cell():
    """The map's cell, read by the address the game keeps of it"""
    return [("map_word = LAYER_MAP_CELL(map_cell); ram.column_map_cell = map_cell;",
             "ram.column_map_cell = map_cell; map_word = LAYER_MAP_CELL(ram.column_map_cell);", "the cell the game keeps")]


def palette_effect():
    """An effect's header, then its steps: the record is read where it starts"""
    return [("extra_colours_at = TABLE16(palette_effects, effect_offset) + 2u; "
             "palette_job->effect.extra_colours = PALETTE_EFFECT(extra_colours_at)->stop; delay_at = extra_colours_at + 1u; "
             "delay = PALETTE_EFFECT(delay_at)->stop; palette_job->effect.frames_waited = delay; "
             "palette_job->effect.delay = delay; palette_job->effect.step = delay_at + 1u;",
             "const struct palette_effect *effect = NULL; uint16_t effect_at = 0; "
             "effect_at = TABLE16(palette_effects, effect_offset); effect = PALETTE_EFFECT(effect_at); "
             "palette_job->effect.extra_colours = effect->extra_colours; delay = effect->delay; "
             "palette_job->effect.frames_waited = delay; palette_job->effect.delay = delay; "
             "palette_job->effect.step = effect_at + 4u;", "the effect's header")]


STEP = "palette_job->effect.step"

FUNCTIONS = {
    "draw_object": [
        ("set_offset = ((index_high << 8) | (kind & 0x7Fu)) << 1; high_set_record = animation_sets_high_ADDRESS + set_offset; "
         "ram.window_bank = ANIMATION_SET(high_set_record)->bank; select_data_bank(ram.window_bank); "
         "index = ANIMATION_SET(high_set_record)->index;",
         "ram.window_bank = animation_sets_high[kind & 0x7Fu].bank; select_data_bank(ram.window_bank); "
         "index = animation_sets_high[kind & 0x7Fu].index;", "the kind's set of animations"),
        ("high_set_offset = (uint32_t)((index_high << 8) | kind) << 1; set_record = animation_sets_ADDRESS + high_set_offset; "
         "ram.window_bank = ANIMATION_SET(set_record)->bank; select_data_bank(ram.window_bank); "
         "index = ANIMATION_SET(set_record)->index;",
         "ram.window_bank = animation_sets[kind].bank; select_data_bank(ram.window_bank); index = animation_sets[kind].index;",
         "the kind's set of animations"),
        ("index_high = 0u;", "", "a high byte that is always 0"),
        ("frame_list_offset = (uint32_t)((index_high << 8) | animation) << 1; "
         "frame_at = ANIMATION_TABLE(animations + frame_list_offset) + (int8_t)(object->frame << 2);",
         "frame_at = ANIMATION_TABLE(animations + animation * 2u) + (int8_t)(object->frame << 2);",
         "the animation's frames"),
        ("frame_record = frame_at + 1u; frame_head = ANIMATION_FRAME(frame_at)->sprites;",
         "frame_record = frame_at; frame_head = ANIMATION_FRAME(frame_record)->sprites;", "the frame's record"),
        # (the address is a frame's or, with bit 7 of its first byte, the animation's end's: the same number read as each)
        ("if ((frame_head & 1u) != 0u) { object->frame = ANIMATION_END(frame_record - 0x1u)->argument; "
         "frame_record = ANIMATION_END(frame_record - 0x1u)->address; } else { object->frame = 0u; "
         "object->animation = ANIMATION_END(frame_record - 0x1u)->argument; "
         "frame_record = ANIMATION_END(frame_record - 0x1u)->address; }",
         "const struct animation_end *end = NULL; end = ANIMATION_END(frame_at); "
         "if ((frame_head & 1u) != 0u) object->frame = end->argument; else { object->frame = 0u; "
         "object->animation = end->argument; } frame_record = end->address;", "the animation's end"),
        ("new_frame_time_at = frame_record + 1u; frame_record = new_frame_time_at + 1u; "
         "object->frame_time = ANIMATION_FRAME(new_frame_time_at - 0x1u)->time;",
         "object->frame_time = ANIMATION_FRAME(frame_record)->time;", "the frame's record"),
        ("time = ANIMATION_FRAME(frame_record - 0x1u)->time; frame_record++;",
         "time = ANIMATION_FRAME(frame_record)->time;", "the frame's record"),
        ("list = ANIMATION_FRAME(frame_record - 0x2u)->list;", "list = ANIMATION_FRAME(frame_record)->list;",
         "the frame's record"),
    ],
    # a sprite of a frame's list is 6 bytes, read whole and then passed
    "write_object_sprites": [
        ("list += 2u;", "", "one sprite of the list a turn"),
        ("list++;", "", "one sprite of the list a turn", 7),
        ("LISTED_SPRITE(list - $offset)", "LISTED_SPRITE(list)", "one sprite of the list a turn", 6),
        ("sprites_left_was = ram.frame_sprites_left - 1u;", "list += 6u; sprites_left_was = ram.frame_sprites_left - 1u;",
         "the next sprite of the list"),
        ("step_offset_x = zoom_x << 1; listed_offset = ram.zoom_offset; "
         "zoomed_product_x = (uint32_t)ZOOM_STEP_VALUE(step_table + step_offset_x) * listed_offset;",
         "listed_offset = ram.zoom_offset; "
         "zoomed_product_x = (uint32_t)ZOOM_STEP_VALUE(step_table + zoom_x * 2u) * listed_offset;", "a step by the zoom"),
        ("step_offset_y = zoom_y << 1; listed_offset_2 = ram.zoom_offset; "
         "zoomed_product_y = (uint32_t)ZOOM_STEP_VALUE(step_table + step_offset_y) * listed_offset_2;",
         "listed_offset_2 = ram.zoom_offset; "
         "zoomed_product_y = (uint32_t)ZOOM_STEP_VALUE(step_table + zoom_y * 2u) * listed_offset_2;", "a step by the zoom"),
    ],
    "sort_objects_by_depth": [
        ("next_linked = DEPTH_ROW(0x3000u + object_row)->first; if (next_linked == 0u) "
         "DEPTH_ROW(0x3000u + object_row)->first = ADDRESS(object); else { do { last_in_row = OBJECT(next_linked); "
         "next_linked = last_in_row->draw_next; } while (next_linked != 0u); last_in_row->draw_next = ADDRESS(object); }",
         "row_place = AFTER(DEPTH_ROW(MEMORY_DEPTH_ROWS), object_row / 2u); if (row_place->first == 0u) "
         "row_place->first = ADDRESS(object); else { last_in_row = OBJECT(row_place->first); "
         "while (last_in_row->draw_next != 0u) last_in_row = OBJECT(last_in_row->draw_next); "
         "last_in_row->draw_next = ADDRESS(object); }", "the row of the object's y"),
        ("row_place = DEPTH_ROW(0x3000u);", "row_place = DEPTH_ROW(MEMORY_DEPTH_ROWS);", "the first row"),
    ],
    "draw_layer_columns": layer_map("layer_map = layer_maps[layer & 0x7Fu];", 3),
    "draw_layer_columns_with_floor_map": layer_map("layer_map = layer_maps[layer & 0x7Fu];", 5),
    "find_layer_column": layer_map("layer_map = layer_maps[(int8_t)(layer << 1) / 2];", 14)
    + scene_area("area", "area_lists", "ram.map_bank = SCENE_AREA(scene_area)->bank;", 3),
    "find_layer_row": layer_map("layer_map = layer_maps[(int8_t)(layer << 1) / 2];", 13)
    + scene_area("area", "area_lists", "ram.map_bank = SCENE_AREA(scene_area)->bank;", 3),
    "find_layer_a_block": scene_area("area", "scene_lists", "ram.window_bank = SCENE_AREA(scene_area)->bank;", 2),
    "find_layer_b_block": scene_area("area", "scene_lists", "ram.window_bank = SCENE_AREA(scene_area)->bank;", 2),
    "draw_tile_picture": [
        ("tile_picture_entry = TILE_PICTURE_ENTRY(places + (picture_number & 0x7Fu) * 0x2u); "
         "ram.window_bank = TILE_PICTURE_PLACE(tile_picture_entry)->bank; select_data_bank(ram.window_bank); "
         "place_at = tile_picture_entry + 1u; place = TILE_PICTURE_PLACE(place_at - 0x1u)->tiles; "
         "width_at = TILE_PICTURE_PLACE(place_at - 0x1u)->picture; ram.picture_width = TILE_PICTURE(width_at)->width; "
         "height_at = width_at + 1u; ram.picture_rows_left = TILE_PICTURE(height_at - 0x1u)->height; "
         "colour_at = height_at + 1u; tile_bytes = colour_at + 1u; "
         "ram.picture_colour = TILE_PICTURE(colour_at - 0x2u)->colour;",
         "const struct tile_picture_place *picture_place = NULL; const struct tile_picture *picture = NULL; "
         "picture_place = TILE_PICTURE_PLACE(TILE_PICTURE_ENTRY(places + (picture_number & 0x7Fu) * 0x2u)); "
         "ram.window_bank = picture_place->bank; select_data_bank(ram.window_bank); place = picture_place->tiles; "
         "picture = TILE_PICTURE(picture_place->picture); ram.picture_width = picture->width; "
         "ram.picture_rows_left = picture->height; tile_bytes = picture_place->picture + 3u; "
         "ram.picture_colour = picture->colour;", "the picture's place, then the picture and its tiles"),
    ],
    "draw_block_column": draw_block("block_column"),
    "draw_block_row": draw_block("block_row"),
    "copy_block_floor_row": [("floor_place = FLOOR_MAP_CELL(ADDRESS(floor_place) + 1u);",
                              "floor_place = AFTER(floor_place, 1);", "the next cell of the floor map")],
    "draw_map_column": column_cell(),
    "fill_floor_map_column": column_cell() + [
        ("floor_place = ram.floor_map_place; block_column_2 = ram.block_tile_column; "
         "floor_place = copy_block_floor_column(block, FLOOR_MAP_CELL(floor_place), block_column_2);",
         "block_column_2 = ram.block_tile_column; "
         "floor_place = copy_block_floor_column(block, FLOOR_MAP_CELL(ram.floor_map_place), block_column_2);",
         "the cell the game keeps")],
    "fill_floor_map_row": [("floor_place = ram.floor_map_place; "
                            "floor_place = copy_block_floor_row(block, FLOOR_MAP_CELL(floor_place));",
                            "floor_place = copy_block_floor_row(block, FLOOR_MAP_CELL(ram.floor_map_place));",
                            "the cell the game keeps")],
    "request_palette_effect": palette_effect(),
    "request_palette_effect_in_slot": palette_effect(),
    "palette_job_effect": [("step_mark = (uint8_t)(PALETTE_EFFECT_STEP(step)->address >> 8);",
                            f"step_mark = (uint8_t)(PALETTE_EFFECT_STEP({STEP})->address >> 8);",
                            "the step the job keeps")],
    # the steps are read by the address the job keeps, which the routine moves on
    "palette_effect_forward": [
        (f"{STEP} = step;", "", "the job's step goes on as the routine does"),
        ("ram.palette_effect_colours_left = palette_job->effect.extra_colours;",
         f"ram.palette_effect_colours_left = palette_job->effect.extra_colours; {STEP} = step;", "from the step given"),
        ("colour_place = PALETTE_EFFECT_STEP(step)->address; colour_at = step + 2u; step = colour_at + 2u; "
         "colour = PALETTE_EFFECT_STEP(colour_at - 0x2u)->colour;",
         f"colour_place = PALETTE_EFFECT_STEP({STEP})->address; colour = PALETTE_EFFECT_STEP({STEP})->colour; "
         f"{STEP} += 4u;", "the step the job keeps"),
    ],
    "palette_effect_backward": [
        (f"{STEP} = step;", "", "the job's step goes on as the routine does"),
        ("ram.palette_effect_colours_left = palette_job->effect.extra_colours;",
         f"ram.palette_effect_colours_left = palette_job->effect.extra_colours; {STEP} = step;", "from the step given"),
        ("colour_place = PALETTE_EFFECT_STEP(step)->address; colour_at = step + 2u; step = colour_at + 2u; "
         "colour = PALETTE_EFFECT_STEP(colour_at - 0x2u)->colour;",
         f"colour_place = PALETTE_EFFECT_STEP({STEP})->address; colour = PALETTE_EFFECT_STEP({STEP})->colour; "
         f"{STEP} += 4u;", "the step the job keeps"),
        ("step -= 8u;", f"{STEP} -= 8u;", "the step the job keeps", 2),
        ("PALETTE_EFFECT_STEP(step)", f"PALETTE_EFFECT_STEP({STEP})", "the step the job keeps"),
        ("step += 4u;", f"{STEP} += 4u;", "the step the job keeps"),
    ],
    "palette_effect_repeat": [
        ("repeat_count = PALETTE_EFFECT_REPEAT_STEP(step)->repeats;",
         "const struct palette_effect_repeat_step *repeat_step = NULL; "
         "repeat_step = PALETTE_EFFECT_REPEAT_STEP(*p_step); repeat_count = repeat_step->repeats;", "the command's record"),
        ("PALETTE_EFFECT_REPEAT_STEP(step)", "repeat_step", "the command's record", 2),
    ],
    # the bank's palettes, gone through a colour at a time
    "load_palettes": [
        ("ram.palettes_to_load = palette_count;",
         "const uint16_t *colours = NULL; ram.palettes_to_load = palette_count; colours = DATA_LIST(uint16_t, source);",
         "the colours in bank 2D"),
        ("colour = ROM_PALETTE_COLOUR(source); source += 2u;", "colour = *colours; colours++;", "the next colour"),
    ],
}
