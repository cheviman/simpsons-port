# license:BSD-3-Clause
# copyright-holders:Sebastian Toyos
"""
Name:        plain_rules/scratch.py
Description: what only the game can tell decompiler/scratch.py
Version:     0.1.0
Created:     31-12-2026
Modified:    31-12-2026
Author:      Sebastian Toyos
"""
import runpy
from pathlib import Path

# the bytes of the work RAM any routine takes for what it is doing
PLACES = (0x48E8, 0x48FF)
# the stretches they are in that a new game and a new stage clear
CLEARS = ("play_variables", "stage_variables")

# the names whose place is taken, and the bytes that are read from there on
REACH = {
    "results_places": 4,         # bonus_1_results: the four players' places, which bonus_results_read_places writes by their names
    "new_high_score": 6,         # insert_high_score: a row of the high scores: three initials, the player and the points
}

# what the texts typed in a profile are sure to say: {(function, name): why it is always set before it is read}
SET = {
    ("attract_type_profile_text", "profile_letter_place"): "every one of the 9 profile_texts starts, after its counter's place, with an FE",
    ("attract_type_profile_text", "profile_letter_colour"): "the FE sets it too",
    ("draw_tile_picture", "layer_move_y"): "its two callers are the frame of stage 3's forest, which moves the layers before (camera_scroll_layers); "
                                           "only a player who joins in between with a score to insert writes the byte again",
}

# a value written or read by its two bytes, as the value: {function: [(what its C says, what to write for it, how many times if not 1)]};
# where the C before may say a function in two ways, {a stretch only one has: its list, None: the other's}
TEXTS = {
    # (the byte that says whether the tiles are blank is nobody's: what the last to use it left there, which is the camera's move)
    "draw_tile_picture": [
        ("void draw_tile_picture(uint8_t picture_number)\n{\n",
         "void draw_tile_picture(uint8_t picture_number)\n{\n\tuint8_t picture_blank = ram.layer_move_y >> 8;\n"),
        ("   number, blank tiles over the place of the first picture. */",
         "   number, blank tiles over the place of the first picture. Nobody clears the byte that says so: it has what the camera's move left\n   in it. */"),
        ("ram.picture_blank", "picture_blank", 2)],
    # (the old target is the one the function is given, all along)
    "enemy_choose_target_again": [
        ("\tobject->retarget_time = 16;\n\tset_previous_target(target_player);\n",
         "\tstruct object *target = NULL;\n\n\tobject->retarget_time = 16;\n"),
        ("\ttarget_player = enemy_target_nearest_player(object);\n",
         "\ttarget = enemy_target_nearest_player(object);\n"),
        ("target_player->player.attackers)\n", "target->player.attackers)\n"),
        ("target_player = least_attacked_player();\n\t\tset_target(object, target_player);",
         "target = least_attacked_player();\n\t\tset_target(object, target);"),
        ("\ttarget_player->player.attackers++;\n\tif (target_player != previous_target())\n",
         "\ttarget->player.attackers++;\n\tif (target != target_player)\n"),
        ("previous_target()", "target_player"), ("target_player = target_of(object);", "target = target_of(object);"),
        ("return target_player;", "return target;")],
    "attract_type_profile_text": [
        ("ram.profile_count_address = data_word(profile_text);", "set_profile_count_address(BYTE_VARIABLE(data_word(profile_text)));")],
    "wave_sine": [
        ("ram.wave_sine_low = ", "ram.wave_sine_value = ", 2),
        ("\tram.wave_sine_high = 0;\n", "")],
    "orbit_offset": [
        (("\tram.orbit_angle_and_radius = (angle_2 << 8) | radius;\n", None), "\tram.orbit_angle = angle_2;\n\tram.orbit_radius = radius;\n"),
        ("ram.orbit_x_offset_low", "ram.orbit_x_offset", 3),
        ("ram.orbit_y_offset_low", "ram.orbit_y_offset", 3),
        ("\tram.orbit_x_offset_high = 0;\n\tram.orbit_y_offset_high = 0;\n", "")],
    "chain_link_offset": [
        (("\tram.chain_direction_and_distance = (direction_2 << 8) | distance_2;\n", None),
         "\tram.chain_direction = direction_2;\n\tram.chain_distance = distance_2;\n"),
        ("ram.chain_link_dx_low", "ram.chain_link_dx", 3),
        ("ram.chain_link_dz_low", "ram.chain_link_dz", 3),
        ("\tram.chain_link_dx_high = 0;\n\tram.chain_link_dz_high = 0;\n", "")],
    "boss_shade_by_vitality": [
        (("\tram.shade_arguments = (step << 8) | row;\n", None), "\tram.shade_vitality_step = step;\n\tram.shade_effect_row = row;\n")],
    # (the offset's sign, and the column's high byte, are of one place)
    "floor_cell_at": [
        (("\tint16_t x_offset_read = 0, y_offset_read = 0;\n", None), ""),
        (["\tram.floor_offset_x_sign = 0;\n\t" + declared + "x_offset_read = ram.floor_offset_x;\n\tif (x_offset_read < 0)\n"
          "\t\tram.floor_offset_x_sign = ~ram.floor_offset_x_sign;\n" for declared in ("", "int16_t ")], ""),
        (("((ram.floor_offset_x_sign << 16) | (uint16_t)x_offset_read) + ", None), "ram.floor_offset_x + "),
        ((" + x_offset_read;", None), " + ram.floor_offset_x;"),
        ("\tram.floor_offset_x_sign = 0;\n\tram.floor_cell_column_low = ", "\tram.floor_cell_column = "),
        (["\tram.floor_offset_y_sign = 0;\n\t" + declared + "y_offset_read = ram.floor_offset_y;\n\tif (y_offset_read < 0)\n"
          "\t\tram.floor_offset_y_sign = ~ram.floor_offset_y_sign;\n" for declared in ("", "int16_t ")], ""),
        (("((ram.floor_offset_y_sign << 16) | (uint16_t)y_offset_read) + ", None), "ram.floor_offset_y + "),
        ((" + y_offset_read;", None), " + ram.floor_offset_y;")],
    "floor_at_offset": [
        ("\tram.floor_offset_x_pixels = x_offset;\n\tram.floor_offset_x_fraction = 0;\n\tram.floor_offset_y_pixels = 0;\n"
         "\tram.floor_offset_y_fraction = 0;\n", "\tram.floor_offset_x = x_offset << 8;\n\tram.floor_offset_y = 0;\n")],
    "request_palette_fade": {"ram.palette_request_word = request;": [
        ("\tram.palette_request_word = request;\n", ""),
        ("ram.palette_request_argument", "request & 0xFF"),
        ("if (ram.palette_request_bits & 0x10)\n\t\tram.palette_fade_ranges_high = 0x40;",
         "if (request & 0x1000)\n\t\tram.palette_fade_ranges = 0x4000;"),
        ("if (ram.palette_request_bits & 8)\n\t{\n\t\tram.palette_fade_ranges_high |= 0x3F;\n\t\tram.palette_fade_ranges_low = 0xC0;\n\t}\n",
         "if (request & 0x800)\n\t\tram.palette_fade_ranges |= 0x3FC0;\n"),
        ("ram.palette_request_bits & 4", "request & 0x400"),
        ("ram.palette_request_bits & 2", "request & 0x200"),
        ("ram.palette_request_bits & 1", "request & 0x100"),
        ("ram.palette_fade_ranges_low |= ", "ram.palette_fade_ranges |= ", 3)], None: [
        ("\tram.palette_request_bits = ranges;\n\tram.palette_request_argument = frames;\n", ""),
        ("ram.palette_request_argument", "frames"),
        ("if (ram.palette_request_bits & 0x10)\n\t\tram.palette_fade_ranges_high = 0x40;",
         "if (ranges & 0x10)\n\t\tram.palette_fade_ranges = 0x4000;"),
        ("if (ram.palette_request_bits & 8)\n\t{\n\t\tram.palette_fade_ranges_high |= 0x3F;\n\t\tram.palette_fade_ranges_low = 0xC0;\n\t}\n",
         "if (ranges & 8)\n\t\tram.palette_fade_ranges |= 0x3FC0;\n"),
        ("ram.palette_request_bits & ", "ranges & ", 3), ("ram.palette_fade_ranges_low |= ", "ram.palette_fade_ranges |= ", 3)]},
    "request_white_flash": {"ram.palette_request_word = request;": [
        ("\tram.palette_request_word = request;\n", ""),
        (("uint16_t flash_request = 0, flash_priorities = 0;", None), "uint16_t flash_request = 0;"),
        ("\tram.white_flash_priorities = 0;\n", ""),
        ("layer_bits = ram.palette_request_bits;", "layer_bits = request >> 8;"),
        ("flash_request = ram.palette_request_word;", "flash_request = request;"),
        (("\tflash_priorities = ram.white_flash_priorities;\n", "\tuint16_t flash_priorities = ram.white_flash_priorities;\n"), ""),
        ("flash_priorities >> 8;", "ram.white_flash_priorities_high;"),
        ("layers_a_b = flash_priorities;", "layers_a_b = ram.white_flash_priorities_low;")], None: [
        ("\tram.palette_request_bits = flash_layers;\n\tram.palette_request_argument = frames;\n", ""),
        ("\tram.white_flash_priorities = 0;\n", ""), ("layer_bits = ram.palette_request_bits;", "layer_bits = flash_layers;"),
        ("flash_layers = ram.palette_request_bits;", "flash_layers = flash_layers;"),
        ("frames_left = ram.palette_request_argument;", "frames_left = frames;")]},
    "request_palette_sets": {"ram.palette_request_word = request;": [
        ("\tram.palette_request_word = request;\n", ""), ("loads_and_set = ram.palette_request_word;", "loads_and_set = request;")], None: [
        ("\tram.palette_request_bits = loads;\n\tram.palette_request_argument = set;\n", ""),
        ("ram.palette_request_bits;", "loads;"), ("ram.palette_request_argument;", "set;")]},
    "request_background_colour": [
        ("\tram.palette_request_word = request;\n", ""), ("colour = ram.palette_request_word;", "colour = request;")],
    "darken_colour": [
        (("\tuint8_t colour_high = 0;\n", None), ""),
        (("\tcolour_high = ram.fade_colour >> 8;\n\tif (colour_high & ~7)\n\t\tram.fade_steps_high = 8;\n",
          "\tif ((ram.fade_colour >> 8) & ~7)\n\t\tram.fade_steps_high = 8;\n"),
         "\tif (ram.fade_colour & 0xF800)\n\t\tram.fade_steps = 0x800;\n"),
        ("if ((ram.fade_colour_high & 3) || (ram.fade_colour_low & 0xC0))\n\t\tram.fade_steps_low = 0x40;",
         "if (ram.fade_colour & 0x3C0)\n\t\tram.fade_steps |= 0x40;"),
        ("if (ram.fade_colour_low & 0x1E)\n\t\tram.fade_steps_low |= 2;", "if (ram.fade_colour & 0x1E)\n\t\tram.fade_steps |= 2;")],
    "brighten_colour": [
        (("\tuint8_t colour_high = 0;\n", None), ""),
        (("\tcolour_high = ram.fade_colour >> 8;\n\tif ((colour_high & 0x78) != 0x78)\n\t\tram.fade_steps_high = 4;\n",
          "\tif (((ram.fade_colour >> 8) & 0x78) != 0x78)\n\t\tram.fade_steps_high = 4;\n"),
         "\tif ((ram.fade_colour & 0x7800) != 0x7800)\n\t\tram.fade_steps = 0x400;\n"),
        ("if ((ram.fade_colour_high & 3) != 3 || (ram.fade_colour_low & 0xC0) != 0xC0)\n\t\tram.fade_steps_low = 0x20;",
         "if ((ram.fade_colour & 0x3C0) != 0x3C0)\n\t\tram.fade_steps |= 0x20;"),
        ("if ((ram.fade_colour_low & 0x1E) != 0x1E)\n\t\tram.fade_steps_low |= 1;",
         "if ((ram.fade_colour & 0x1E) != 0x1E)\n\t\tram.fade_steps |= 1;")],
    "unused_show_debug_values": [
        ("ram.debug_value_high", "ram.debug_value >> 8", 2), ("ram.debug_value_low", "ram.debug_value", 2)],
    "direction_by_x_distance": [
        ("ram.direction_dy_high != 0", "ram.direction_dy >= 256"), ("ram.direction_dx_high != 0", "ram.direction_dx >= 256"),
        (("ram.direction_dy_low", None), "ram.direction_dy"), ("ram.direction_dx_low == 0 ? 0 : ram.direction_dy / ram.direction_dx_low", "ram.direction_dx == 0 ? 0 : ram.direction_dy / ram.direction_dx")],
    "stage_7_boss_keep_in_y": [
        ("\t\tram.area_next_y_low = moved_y;\n", ""),
        ("ram.area_next_y_low = y_low_and_fraction - camera_y_low_and_fraction;",
         "ram.area_next_y_pixels = (y_low_and_fraction - camera_y_low_and_fraction) >> 8;")],
    "eeprom_write_sum": [
        ("0x7E00 | ram.eeprom_total_high", "0x7E00 | (ram.eeprom_total >> 8)"),
        ("| ram.eeprom_total_low", "| (ram.eeprom_total & 0xFF)")],
    "find_nearest_player": [
        ("ram.nearest_player_distance_high < 0x7F;", "ram.nearest_player_distance < 0x7F00;")],
    "burns_robot_place_part": [
        ("\tram.part_dx &= 0xFF;\n", ""), ("ram.part_dx_low = part_record->dx;", "ram.part_dx = part_record->dx;")],
}
# what loops.py is told of the runtime's functions
LOOPS = {name: runpy.run_path(str(Path(__file__).with_name("loops.py")))[name] for name in ("CALM", "BANKS")}
# and declared.py, where it goes before this
DECLARED = {name: runpy.run_path(str(Path(__file__).with_name("declared.py")))[name] for name in ("CALM", "BANKS", "NAMES")}
