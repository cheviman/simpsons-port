# license:BSD-3-Clause
# copyright-holders:Sebastian Toyos
"""
Name:        plain_rules/declared.py
Description: what only the game can tell decompiler/declared.py
Version:     0.1.0
Created:     30-12-2026
Modified:    30-12-2026
Author:      Sebastian Toyos
"""
import runpy
from pathlib import Path

# the runtime's functions that write nothing of the game's memory, and its macros that read the data by the bank chosen
CALM, BANKS = (runpy.run_path(str(Path(__file__).with_name("loops.py")))[name] for name in ("CALM", "BANKS"))

# what a variable is called where nothing it is read from or goes to says it, or says it badly: {(function, variable): name}
NAMES = {
    # (each is one of the players' objects, which they go through)
    ("wrestler_surrounded", "object_2"): "player",
    ("find_nearest_player", "object_2"): "player",
    ("enemy_target_nearest_player", "object_2"): "player",
    # (the field's value, against the way to the target)
    ("stage_7_boss_charging", "charge_direction"): "direction",
    ("stage_7_boss_charging", "charge_direction_2"): "charge_direction",
    ("stage_7_end_slow_down", "z_speed_2"): "old_z_speed",
    ("stage_7_end_take_off", "object_2"): "placed_object",
    ("stage_7_title_second_picture", "object_2"): "picture",
    ("stage_7_boss_approach", "object_2"): "target",
    # (the two bytes of the path's next address, which is kept right after)
    ("dreamland_boss_chain_head_follow_path", "direction_2"): "path_high",
    ("dreamland_boss_chain_head_follow_path", "speed"): "path_low",
    ("dreamland_boss_put_out_chain", "object_2"): "chain",
    ("fireman_goon_put_in_missile", "ignored16"): "missile",
    # (the floor's cell that is read, as the other half of the program calls it)
    **{(one, "floor_value"): "cell" for one in (
        "stage_8_boss_move", "stage_boss_follow_floor", "goon_descent_float", "goon_from_front_reach_floor", "goon_reach_floor_level",
        "goon_follow_floor", "goon_walk_forward_reach_floor", "umbrella_goon_float_down_set_up", "ninja_drop_land", "ninja_leap_find_floor",
        "ninja_fall_in", "bluebird_take_floor", "throwable_rebound", "robot_scrap_drop", "running_animal_knocked_away", "scripted_object",
        "player_check_motion", "player_floor_at_next_place", "player_check_screen_edges", "player_start_drop_in", "player_second_sprite_fly_level")},
    ("player_check_motion", "floor_cell"): "floor_z",
    # (what a pointer points at, and not that it is one)
    ("continue_time_over", "countdown_address"): "countdown",
    ("continue_shorten_countdowns", "countdown_address"): "countdown",
    ("continue_screen", "countdown_address"): "countdown",
    ("game_finish", "score_address"): "score",
    ("name_entry_rank_players", "score_addresses"): "scores",
    ("high_score_rank", "high_score_address"): "high_score",
    ("rescued_maggie_sound", "phase_then_sound"): "frame_of_sixteen",
    # (what the variable holds, not the register it was in)
    ("fat_goon_grab", "action_or_floor"): "floor_z",
    ("player_team_go_on", "action"): "frames_left",
    ("add_score", "high_halfword"): "sum",
    ("scripted_object_play_sound", "sound_word"): "sound",
    ("bear_boulder", "word"): "z_speed",
    ("draw_map_row", "map_word"): "map_entry",
    ("fill_floor_map_row", "map_word"): "map_entry",
    ("story_actor_line_up_players", "offset_low"): "place_in_line",
    ("player_ground_attack", "state_value"): "state",
    ("player_lose_life", "timer_value"): "frames_left",
    ("run_list_1_objects", "type_high_bit"): "on_screen",
    ("bonus_results_count_points", "points_and_kept_b"): "points",
    ("bonus_results_type_text", "text_byte"): "letter",
    ("test_options_open", "setting_byte_2"): "difficulty",
    ("enemy_find_attack_range", "distance_high"): "ranges_left",
    ("player_set_animation", "offset_or_facing"): "held_offset",
    ("stage_8_boss_run", "random_or_vitality"): "countdown_value",
    # (one of the players, or by the original's fault what is after a list: stage_7_boss_set_hit_box had moved the register)
    ("stage_7_boss_charging", "target_or_box_end"): "aimed_at",
}

# the things one variable held, in the order they come: {(function, variable): (name, ...)}
PARTS = {
    ("hurry_up_go_to_player", "edge_or_direction"): ("right_edge", "far_edge"),
    ("test_options_open", "setting_byte"): ("upside_down", "stereo"),
}
