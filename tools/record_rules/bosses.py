# license:BSD-3-Clause
# copyright-holders:Sebastian Toyos
"""What the bosses' C still reaches by a number of its own (decompiler/records.py's RECORDS["functions"])"""

FUNCTIONS = {
    # a player's object is one of the object table's: every other one from the first
    "stage_boss_pick_random_player": [
        ("player_offset = (ram.random_number & 3u) * 0xC0u; player = OBJECT(player_offset + ADDRESS(OBJECT_NUMBER(0)));",
         "player = OBJECT_NUMBER((ram.random_number & 3u) * 2u);", "a player by its number")],
    "bear_choose_target": [
        ("player_offset = (roll & 3u) * 0xC0u; chosen_target = OBJECT(player_offset + ADDRESS(OBJECT_NUMBER(0)));",
         "chosen_target = OBJECT_NUMBER((roll & 3u) * 2u);", "a player by its number")],
    "stage_8_boss_pick_player": [
        ("player_offset = (ram.random_number & 3u) * 0xC0u; *p_slot = player_offset + ADDRESS(OBJECT_NUMBER(0)); "
         "start_player = *p_slot; *p_player = OBJECT(start_player);",
         "*p_player = OBJECT_NUMBER((ram.random_number & 3u) * 2u); *p_slot = ADDRESS(*p_player);",
         "a player by its number")],

    # what goes through the wall's tiles is a tile's place, not an object's
    "burns_breakout_break_wall": [
        ("piece = OBJECT(0x30ACu);", "uint16_t tile = 0, row_start_tile = 0; tile = 0x30ACu;", "the wall's first tile"),
        ("row_start = piece;", "row_start_tile = tile;", "a tile's place"),
        ("put_tile_colour(ADDRESS(piece), $colour); put_tile(ADDRESS(piece), $number); "
         "piece = OBJECT(ADDRESS(piece) + 1u);",
         "put_tile_colour(tile, $colour); put_tile(tile, $number); tile++;", "a tile's place"),
        ("piece = OBJECT(ADDRESS(row_start) + 0x40u);", "tile = row_start_tile + 0x40u;", "the next row of tiles")],

    # the waits are a list of words by players
    "stage_7_boss_approach": [
        ("CHARGE_WAIT(ADDRESS(object_2))",
         "CHARGE_WAIT(stage_7_boss_charge_waits_by_players_ADDRESS + (int8_t)((ram.player_count - 1u) << 1))",
         "the wait by players"),
        ("object_2 = OBJECT(stage_7_boss_charge_waits_by_players_ADDRESS + $offset);", "",
         "the list's address left in X, which the hit box's call takes over")],
    # the box by its number; what the original leaves in X after it is where the charge aims next: the game reads the
    # data there as an object, so that one stays the program's address
    "stage_7_boss_set_hit_box": [
        ("box_record = stage_7_boss_hit_boxes_ADDRESS + (uint8_t)(box_number << 3);",
         "box_record = stage_7_boss_hit_boxes_ADDRESS + box_number * 8u;", "the box by its number"),
        ("*p_box_end = OBJECT(box_cursor_3 + 2u);",
         "*p_box_end = OBJECT(stage_7_boss_hit_boxes_ADDRESS + (box_number + 1u) * 8u);",
         "the data after the box, as an object")],

    # the boss's own random number, where it is
    "stage_8_boss_run": [
        ("seed = ADDRESS(boss) + 0x38u; random = stage_8_boss_next_random(WORD_VARIABLE(seed));",
         "random = stage_8_boss_next_random(WORD_VARIABLE(ADDRESS(&boss->stage_8_boss.random)));", "a field by name")],

    # the links' parameters are a list of bytes, not objects (the byte's macro goes: the list is read by a pointer)
    "dreamland_boss_chain_setup": [
        ("piece = OBJECT(dreamland_boss_chain_link_parameters_ADDRESS);",
         "uint16_t link_parameters = 0; link_parameters = dreamland_boss_chain_link_parameters_ADDRESS;",
         "a list of bytes"),
        ("piece->flags", "BEATEN_HEALTH(link_parameters)", "a byte of the list", 2),
        ("piece = OBJECT(ADDRESS(piece) + 1u);", "link_parameters++;", "the next byte")],

    # the head's path by its steps: the state keeps the place in it, so it moves on by a step's two bytes
    "dreamland_boss_chain_head_follow_path": [
        ("step_address = object->dreamland_boss_chain_head.path; path_step = step_address + 2u; "
         "step_word = (((uint8_t)PATH_STEP(step_address)->direction << 8) | PATH_STEP(step_address)->speed);",
         "const struct path_step *step = NULL; "
         "step = DATA_LIST(struct path_step, object->dreamland_boss_chain_head.path); "
         "step_word = (((uint8_t)step->direction << 8) | step->speed);", "the path's step"),
        ("loop_path = (((uint8_t)PATH_STEP(path_step)->direction << 8) | PATH_STEP(path_step)->speed);", "loop_path = (((uint8_t)step[1].direction << 8) | step[1].speed);", "the record after the end"),
        ("PATH_STEP(path_step + 0x4u)->direction", "step[3].direction", "the loops of the next part"),
        ("loop_path = (((uint8_t)PATH_STEP(path_step + 0x2u)->direction << 8) | PATH_STEP(path_step + 0x2u)->speed);", "loop_path = (((uint8_t)step[2].direction << 8) | step[2].speed);", "the next part's loop"),
        ("path_step = loop_path + 2u; loop_step_word = (((uint8_t)PATH_STEP(loop_path)->direction << 8) | PATH_STEP(loop_path)->speed);",
         "object->dreamland_boss_chain_head.path = loop_path; "
         "step = PATH_STEP(object->dreamland_boss_chain_head.path); loop_step_word = (((uint8_t)step->direction << 8) | step->speed);",
         "back to the loop's first step"),
        ("object->dreamland_boss_chain_head.path = path_step;", "object->dreamland_boss_chain_head.path += 2u;",
         "on to the next step", 2)],

    # the cage's part offsets, one record a part: the state keeps the place of the next
    "bear_put_parts": [
        ("offset_record = ram.cage_part_offsets; offset_dx = CAGE_PART_OFFSET(offset_record)->dx;",
         "const struct cage_part_offset *offset = NULL; offset = CAGE_PART_OFFSET(ram.cage_part_offsets); "
         "offset_dx = offset->dx;", "the part's offset"),
        ("offset_dy = CAGE_PART_OFFSET(offset_record)->dy;", "offset_dy = offset->dy;", "the same record"),
        ("dz_at = offset_record + 2u; offset_dz = CAGE_PART_OFFSET(dz_at - 0x2u)->dz;", "offset_dz = offset->dz;",
         "the same record"),
        ("ram.cage_part_offsets = dz_at + 1u;", "ram.cage_part_offsets += 3u;", "the next record")],
}
