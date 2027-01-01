# license:BSD-3-Clause
# copyright-holders:Sebastian Toyos
"""
Name:        plain_rules/halves.py
Description: what only the game can tell decompiler/halves.py
Version:     0.1.0
Created:     30-12-2026
Modified:    30-12-2026
Author:      Sebastian Toyos
"""

FUNCTIONS = {
    # its one caller, player_find_entry_floor, leaves at a wall without looking at the floor
    "player_floor_at_next_place": [
        ("floor_cell = ((uint8_t)~floor_value << 8) | floor_low;", "floor_cell = 0u;", "what is there at a wall is read by no one")],
    # the only routine that uses the low byte of the place of the cell ahead, as the fraction of its speed: it looks for the
    # cell itself, which is all vector_floor_ahead does
    "stage_8_boss_phase_2": [
        ("vector_floor_ahead(boss, &floor_cell, &no_floor); cell_ahead = (uint8_t)(floor_cell >> 8); "
         "floor_low = (uint8_t)floor_cell;",
         "uint16_t cell_address = 0; ram.floor_offset_x = boss->x_speed; ram.floor_offset_y = boss->y_speed; "
         "floor_cell_at(boss, &cell_address, &floor_cell, &no_floor); cell_ahead = (uint8_t)(floor_cell >> 8); "
         "floor_low = (uint8_t)cell_address;",
         "the floor map starts at a multiple of 100h: the low byte of the place is the cell's")],
}

# (function, variable): what its high byte is and what its low one is
NAMES = {
    # "Puts the job A with its argument B in the main loop's queue"
    ("queue_job", "job"): ("job", "argument"),
    ("vector_queue_job", "job"): ("job", "argument"),
    ("award_enemy_points", "job"): ("job", "points_won"),
    # "Prints the BCD byte in A ... in colour B", "Prints A as two hex digits ... in colour B"
    ("print_two_digits", "value"): ("bcd_byte", "colour"),
    ("gauges_draw", "value"): ("bcd_byte", "colour"),
    ("print_hex_byte", "value"): ("printed_byte", "colour"),
    ("unused_vector_print_hex_byte", "value"): ("printed_byte", "colour"),
    ("unused_show_debug_values", "value"): ("printed_byte", "colour"),
    ("test_print_hex", "value_2"): ("printed_byte", "colour"),
    ("print_game_text", "text_number"): ("colour", "text_number"),
    # "The floor map's cell at the object's place moved A pixels across and B on the floor"; it leaves the cell
    ("floor_at_offset", "offsets"): ("x_offset", "y_offset"),
    ("floor_at_offset", "p_offsets"): ("floor_cell", "cell_place_low"),
    ("vector_floor_at_offset", "offsets"): ("x_offset", "y_offset"),
    ("vector_floor_at_offset", "p_offsets"): ("floor_cell", "cell_place_low"),
    # the byte goes in, its BCD comes out
    ("gauges_at_most_99", "p_value"): ("bcd", "bits_left"),
    # the nearest distance's high byte, and the low one of the last player's looked at
    ("find_nearest_player", "nearest_result"): ("distance_high", "distance_low"),
    ("find_nearest_player", "p_nearest_result"): ("distance_high", "distance_low"),
    # the boss's gauge and how much a step of it stands for
    ("stage_boss_set_gauge", "gauge_number"): ("vitality_step", "gauge_number"),
}

# what reads no better in two
WHOLE = {
    # the player's kind is added to the command's high byte, and the command queued
    "unused_player_play_character_sound": ("command",),
}
