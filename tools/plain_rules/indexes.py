# license:BSD-3-Clause
# copyright-holders:Sebastian Toyos
"""
Name:        plain_rules/indexes.py
Description: what only the game can tell decompiler/indexes.py
Version:     0.1.0
Created:     30-12-2026
Modified:    30-12-2026
Author:      Sebastian Toyos
"""

# what a variable holds wherever it is read: (least, most, why)
HOLDS = {
    "ram.player_count": (0, 4, "count_players_in_game: how many of the four bits of players_playing are set, and 1 for none"),
    "ram.rank": (0, 0x1F, "rank_update ends with no more than 0x1F, and nothing reads it on the way there"),
    "ram.scene": (0, 11, "set_step_scene: a value of step_scenes, 0 to 11"),
    "ram.difficulty": (0, 6, "set_spawn_level: the players less 1, and the difficulty's setting, one of four"),
    "ram.bonus_1_intro_player": (0, 3, "bonus_1_intro_set_up: a player's number, of a loop of four"),
    "ram.blowing_player_number": (0, 4, "bonus_1_blow_all: the count of a loop of four"),
    "ram.bonus_2_player_number": (0, 4, "the number of the player bonus 2 works on, or the count of a loop of four"),
    "ram.staff_roll_line": (0, 23, "the titles and names of the staff are 24"),
    "ram.ending_family_step": (0, 7, "ending_family_waits has 7: the last one's animation does not end"),
    "ram.boss_door_number": (0, 4, "stage_7_boss_put_in: the count of a loop of four"),
    "ram.jumper_order": (0, 4, "stage_end_put_jumpers: how many of the four players have been put"),
    "ram.wave_sine_quarter": (0, 0x3F, "wave_sine: the angle's low 6 bits"),
    "ram.orbit_quarter_angle": (0, 0x3F, "orbit_offset: the angle's low 6 bits"),
    "ram.chain_quarter_direction": (0, 0x3F, "chain_link_offset: the direction's low 6 bits"),
    "ram.cemetery_layer_offset_step": (0, 7, "stage_3_part_2_layer_offsets has 8, and the scroll ends before the last"),
    "object.burns_robot.form_base": (0, 2, "forms 0 and 1 broken go on to the next, and no other does"),
    "object.burns_robot.form_extra": (0, 2, "forms 2 and 3 shed go on to the next, and no other does"),
    "ram.floor_columns_left": (0, 0x20, "it starts at 20, and goes down"),
    "ram.portrait_number": (0, 4, "game_start_draw_portraits: the count of a loop of four"),
    "ram.difficulty_setting": (0, 3, "the test mode has four, and rank_base as many"),
    "ram.coin_setting": (0, 15, "the test mode's and coinages' are 16"),
    "ram.skip_player": (0, 4, "check_skip: the count of a loop of four"),
    "ram.demo_number": (0, 3, "demo_play: at 3 it goes back to 0"),
    "ram.continue_player": (0, 3, "player_playing: a player's number"),
    "name_entry_rank.player": (0, 3, "name_entry_rank_players puts the four players' numbers, and only changes their order"),
    "ram.palette_clear_range": (0, 4, "palette_job_clear: the count of a loop of four"),
}

# the tables read by TABLE8 and TABLE16 that have elements as wide, by symbols.txt
TABLES = {
    "enemy_waves_next_wave_enemies": ("uint8_t", "a row of 4 for each wave, one for each count of players"),
    "enemy_wave_spawn_lists": ("uint16_t", "the list of each wave"),
    "attackers_per_player": ("uint8_t", "a row of 16 for each count of players from 2 on, one for each count of enemies"),
    "cemetery_obstacle_food": ("uint8_t", "a row of 8 for the scores' low bits, one for each obstacle"),
    "palette_effects": ("uint16_t", "the address of each effect"),
}

# an object's parameter is the state byte of the record that makes it (spawn, timed_spawn, child_object, door_spawn): for these
# kinds the number of an entry of the kind's table. The most is that of the records the data has for the kind (assets/data:
# spawns.txt, objects.txt, tables.txt). Four kinds are not here because no record makes one, so nothing shows their range:
# goon_walk_in_set_up, goon_drop_set_up, wandering_zombie_setup and rising_zombie_setup, that keep the original's mask
MADE = "the records that make an object of this kind have no greater state"
MOST = {
    "goon_descent_set_up": 6, "goon_from_front_place": 2, "goon_delayed_set_up": 2,
    "shovel_goon_step_out_set_up": 11, "goon_run_in_set_up": 3,
    "hat_goon_jump_in_set_up": 3, "umbrella_goon_float_down_set_up": 3, "goon_from_below_set_up": 1,
    "fat_goon_drop_take_route": 1, "fat_goon_entrance_start": 8, "fat_goon_from_front_place": 3, "fat_goon_delayed_start": 3,
    "fat_goon_descent_start": 0, "fat_goon_from_below_start": 1, "krustyland_door_start": 2, "prop_start": 11,
    "cemetery_piece_start": 5, "police_car_start": 1, "cemetery_obstacle_start": 6, "police_car_door_start": 2,
    "police_car_door_open": 2, "running_animal_start": 2, "dreamland_obstacle_start": 7, "rising_scenery_start": 1,
    "looping_scenery_start": 7, "item_start": 2, "item_carrier_start": 2, "item_carrier_put_down": 2, "carried_item_start": 2,
    "bystander_start": 1, "fireman_goon_setup": 2, "random_pose_figure_start": 0, "ghost_on_rope_setup": 1,
    "grabbing_zombie_place": 4, "gorilla_entrance_setup": 4, "cloud_devil_setup": 5, "belly_dancer_watcher_setup": 2,
    "ninja_choose_entrance": 10, "robot_piece_setup": 7, "robot_spark_setup": 3, "goon_lift_part_setup": 1,
    "flying_saxophone_setup": 6, "flying_saxophone_shot_setup": 5,
}
# the kinds whose records have 80 in the state as well: a flag of the kind's own, that the doubling of the number loses. The two of
# the first line have no record with it, but their code asks for it: they keep the original's mask
FLAGGED = {
    "hat_goon_waiting_set_up": 2, "goon_from_side_place": 0,
    "goon_take_entrance_pose": 9, "goon_jump_in_place": 1, "cemetery_umbrella_goon_set_up": 3, "fat_goon_jump_in_start": 1, "girl_with_food_drop_food": 3,
    "knight_choose_entrance": 14, "donut_choose_entrance": 11, "scripted_object": 9, "zombie_setup": 4,
    "bluebird_start": 3, "dreamland_boss_chain_link_setup": 23,
    "dreamland_boss_chain_head_setup": 23,
}
STARTED = "bluebird_start leaves the number less 1, with no flag"
JUMPER = "stage_end_put_jumpers and the scene that puts in Maggie: the jumper's number, 0 to 4"
KIND = "a player's object is of the kind of the player's number"
PLAYER = "a player's number"
MOVE = "the moves of team_moves are 0 to 3"
FLOOR = "a level of a floor's cell is 4 bits"
LAYER = "one of the two layers"
MAPPED = "the scenes with a map have 80 and a number up to 0x0E, or are 0 to 3 (every value put in ram.map_scene)"
DOOR = "the door's list: the state of the record that makes it, or the list of its opening"
LIST = "one of the four lists of objects"
IN = {
    **{function: {"object->parameter": (0, most, MADE)} for function, most in MOST.items()},
    **{function: {"object->parameter": (0, most, MADE, 0x80)} for function, most in FLAGGED.items()},
    "shaking_scenery_start": {"object->parameter": (0, 5, MADE, 0x80), "variant": (0, 5, MADE, 0x80)},
    "bluebird_wait_launch": {"object->parameter": (0, 2, STARTED)},
    "stage_end_jumper_wait": {"object->parameter": (0, 4, JUMPER)},
    "boulder_start": {"drop_number": (0, 3, "boulder_drops has no more records")},
    "bonus_2_place_meter": {"player->kind": (0x0A, 0x0D, "the four players of bonus 2 are of the kinds 0A to 0D")},
    "player_ground_attack": {"player->kind": (0, 3, KIND),
                             "state_value": (6, 12, "the attacks' states; player_attack_boxes has seven of four players")},
    "player_team_set_animation": {"player->kind": (0, 3, KIND), "player->player.team_move_number": (0, 3, MOVE)},
    "player_team_start_attack": {"player->player.team_move_number": (0, 3, MOVE)},
    "player_take_touches": {"player->player.team_move_number": (0, 3, MOVE)},
    "player_second_sprite_overhead": {"object->kind": (0, 3, KIND)},
    "player_second_sprite_throw": {"object->kind": (0, 3, KIND)},
    "player_second_sprite_start_balloon": {"partner->kind": (0, 3, KIND), "player->kind": (0, 3, KIND),
                                           "balloon": (0, 4, "player_balloon_animations has no more balloons")},
    "player_second_sprite_balloon": {"team_partner->kind": (0, 3, KIND), "player->kind": (0, 3, KIND)},
    "player_update_class": {"player->player.player_state": (0, 71, "player_state_classes has a class for each state")},
    "player_choose_attack": {"combo_index": (0, 11, "the 12th step of player_combo_next_moves is FF, which starts again"),
                             "move_number": (0, 3, "the moves of player_combo_next_moves are 0 to 3")},
    "player_eat_food": {"food_kind": (0xF9, 0xFC, "the touches player_take_touches takes for food")},
    "name_entry_set_up": {"entry->place": (0, 9, "a place of the ten of the high scores, or FF, tested before"),
                          "ram.entry_player": (0, 3, PLAYER), "ranked->player": (0, 3, PLAYER)},
    "name_entry_type_initials": {"ram.entry_player": (0, 3, PLAYER)},
    "name_entry_draw_picture": {"column_number": (0, 3, PLAYER),
                                "picture": (0, 7, "name_entry_set_up: the player's number, or it and 4")},
    "high_scores_print_entries": {"kept_icon": (0, 3, "a player's number, and default_high_scores' are 0 to 3")},
    "print_sprite_letter": {"letter": (0x30, 0x80, "the font's characters are 30 to 80")},
    "bonus_1_put_players": {"ram.balloon_part": (0, 2, "the count of a loop of three")},
    "stage_7_boss_put_in": {"door_start_record->slot": (0x33, 0x39, "the values stage_7_boss_door_starts has")},
    "blank_absent_player": {"ram.blank_player": (0, 3, PLAYER)},
    "floor_blocker_write_cells": {"object->floor_blocker.part": (0, 2, "the parts of floor_blocker_steps, one after the other")},
    "story_actor_player_speaks": {"player->kind": (0, 3, KIND)},
    "test_mark_line": {"line_offset": (0, 0x7D, "3 bytes for each line of the page, whose length is a byte with its sign")},
    "draw_block_column": {"block_column": (0, 3, "a block of the map is 4 tiles wide and 4 high")},
    "draw_block_row": {"block_row": (0, 0xC, "a block of the map is 4 tiles wide and 4 high")},
    "request_palette_effect": {"effect_number": (0, 72, "palette_effects has no more")},
    "request_palette_effect_in_slot": {"effect_number": (0, 72, "palette_effects has no more")},
    "share_out_attackers": {"other_players": (1, 3, "the players in the stage, less 1, with one alone tested before")},
    "run_stage_event": {"object_type": (0, 4, "the events there are, and stage_event_banks has no more")},
    "clown_on_ball_start": {"parameter": (0, 1, MADE, 0x80)},
    "knight_setup": {"object->parameter": (0, 14, MADE, 0x80), "parameter": (0, 14, MADE, 0x80)},
    "cloud_devil_set_speeds": {"object->cloud_devil.heading": (0, 0xFFF, "cloud_devil_steer keeps 4 bits of the whole part, "
                                                                "and cloud_devil_headings are 9 to 0x0F")},
    "player_run_state": {"player->player.player_state": (0, 71, "the states are 72: player_state_classes has a class for each")},
    "test_options_open": {"setting_byte": (0, 3, "the test mode has four difficulties, and their texts are from 31 on")},
    "unused_print_sprite_code": {"ram.sprite_code_index": (0, 0x3F, "nothing calls the function, nor writes it")},
    "bonus_results_animate": {"hop": (0, 0x1F, "bonus_results_place_next starts it at 1F, and it goes down")},
    "bonus_put_placement": {"record_number": (0, 27, "bonus_placements has no more records, and every caller's is one")},
    "scene_put_placement": {"record_number": (0, 50, "scene_placements has no more records")},
    "stage_7_boss_door_start_move": {"object->state": (1, 6, "stage_7_boss_door_speeds has six moves, from state 1 on")},
    "stage_7_boss_door_moving": {"object->state": (1, 6, "stage_7_boss_door_speeds has six moves, from state 1 on")},
    "stage_5_scroll": {"ram.stage_scroll_step": (0, 8, "the stage's scroll has 9 parts, and the last one leaves it there")},
    "camera_scroll_layers": {"main_layer": (0, 1, LAYER)},
    "krusty_balloon_set_animation": {"animation_number": (0, 12, "krusty_balloon_animations has no more")},
    "enemy_waves_start": {"wave": (0, 12, "the values of enemy_waves_next_wave_enemies")},
    "kent_brockman_wait_hit": {"object->kent_brockman.hits_left": (0, 6, "kent_brockman_start puts 6, and it goes down to 0")},
    "robot_advance_shock_sparks": {"object->frame": (0, 15, "the table has one for each frame of its animation")},
    "robot_near_shock_sparks": {"object->frame": (0, 9, "the table has one for each frame of its animation")},
    "robot_far_shock_sparks": {"object->frame": (0, 9, "the table has one for each frame of its animation")},
    "robot_part_fly_away": {"object->timer": (0, 0x30, "robot_part_launch starts it at 30, and it goes down")},
    "flying_saxophone_bob_in": {"object->flying_saxophone.bob_phase": (0, 0x1F, "it goes up by 1 and 1F, the wave's length")},
    "cloud_devil_bob_in": {"object->cloud_devil.bob_phase": (0, 0x1F, "it goes up by 1 and 1F, the wave's length")},
    "flying_saxophone_set_speeds": {"object->flying_saxophone.heading":
                                    (0, 0x1FFF, "flying_saxophone_steer leaves 0 to F in its high half; the table has 32")},
    "dreamland_boss_beaten": {"object->dreamland_boss.phase": (0, 4, "every value put in it")},
    "dreamland_boss_hit": {"object->dreamland_boss.phase": (0, 4, "every value put in it")},
    "dreamland_boss_chase_leg": {"object->dreamland_boss.count": (0, 8, "it starts at 8 or 4, and goes down to 0")},
    "dreamland_boss_leap_take_off": {"object->dreamland_boss.holder_attributes_seen": (0, 0xF, "set from 4 bits, above")},
    "dreamland_boss_chain_head_choose_lash": {"path_choice": (0, 2, "the values of dreamland_boss_lash_choices"),
                                              "ram.lash_number": (0, 2, "the values of dreamland_boss_lash_choices")},
    "car_doors_let_out_enemies": {"object->car_doors.spawn_list": (0, 1, "door_spawn_lists has two lists")},
    "door_glass_start": {"object->door.spawn_list": (0, 3, DOOR)},
    "door_shop_start": {"object->door.spawn_list": (0, 2, DOOR)},
    "door_street_start": {"object->door.spawn_list": (0, 3, DOOR)},
    "door_let_out_list": {"object->door.spawn_list": (0, 3, DOOR)},
    "stage_8_boss_start_state": {"new_phase": (0, 30, "the phases of stage_8_boss_state_starts")},
    "stage_8_boss_jump": {"boss->stage_8_boss.count_down":
                          (0, 6, "the byte 6 after the limits' start is negative, less than any count of players: it starts again")},
    "burns_robot_volley_next": {"players_index": (0, 3, "the players in the game, less 1")},
    "burns_robot_lob_throw": {"robot->burns_robot.bombs_lobbed": (0, 2, "at 3 burns_robot_lob_done stops")},
    "burns_robot_set_look": {"look": (0, 53, "burns_robot_animations has no more, and the callers' reach 34")},
    "burns_robot_set_box": {"box_number": (0, 16, "burns_robot_hit_boxes has no more, and the callers' reach 10")},
    "burns_robot_place_part": {"part_code": (0, 14, "burns_robot_part_records has no more, and the callers' reach 0E")},
    "gauges_count_delays": {"player_index": (0, 3, PLAYER)},
    "gauge_print_count": {"gauge_player->number": (0, 3, PLAYER)},
    "gauge_draw_picture": {"quarter_number": (0, 3, PLAYER),
                           "picture": (0, 10, "the callers': 0 to 5, a player's number and 6, and 0A")},
    "football_line_piece": {"ram.object_group_count": (0, 7, "football_player_charge stops at 7")},
    "bear_part": {"object->bear_part.number": (0, 11, "bear_put_parts stops at 0B")},
    "test_menu_update": {"BYTE_VARIABLE(ram.test_menu_cursor_variable)->value":
                         (0, 0x7D, "it stays below the length of the page's lines, a byte with its sign")},
    "test_open_page": {"text_number": (0, 23, "test_mode_texts has no more, and the callers' reach 17")},
    "test_print": {"command": (0, 0x38, "a character from C7 on, and 39")},
    "boss_shade_by_vitality": {"ram.shade_effect_row": (0, 4, "hurt_effect_rows has 5"),
                               "ram.shade_new_level": (0, 5, "at 5 the function returns, above")},
    "add_score": {"addition": (0, 1, "score_additions has two")},
    "set_step_sprite_priority": {"ram.game_step": (0, 16, "the last step of the game, the ending, is 16")},
    "set_step_scene": {"ram.game_step": (0, 16, "the last step of the game, the ending, is 16")},
    "demo_start": {"ram.demo_player": (0, 3, PLAYER)},
    "demo_play": {"ram.demo_player": (0, 3, PLAYER)},
    "palette_job_load_sets": {"set_number": (0, 18, "palette_sets has 14 and palette_sets_high 19")},
    "palette_job_fade": {"palette_job->fade.range": (0, 15, "at 10 it starts again, above")},
    # (the scroll is no number from 0 on: a layer goes some pixels left of its map's first strip, and what is read there is drawn)
    "find_layer_column": {"layer": (0, 1, LAYER), "scene_number": (0, 14, MAPPED)},
    "find_layer_row": {"layer": (0, 1, LAYER), "scene_number": (0, 14, MAPPED)},
    "find_layer_a_block": {"scene_number": (0, 14, MAPPED)},
    "find_layer_b_block": {"scene_number": (0, 14, MAPPED)},
    "set_area_tile_banks": {"scene_number": (0, 14, MAPPED)},
    "take_free_object": {"list_number": (0, 3, LIST)},
    "set_climb_speed": {"target_level": (0, 15, FLOOR)},
    "enemy_pick_move": {"object->parameter": (0, 4, "a behaviour has five rows of 8 before its ranges, and enemy_think's are 0 to 3")},
    "play_scene_music": {"part_offset": (0, 0x7E, "a stage has fewer than 16 parts, and scene 6 has two sounds for each")},
    "enemy_attack": {"attack": (0, 62, "action_banks has no more, nor the attacks below")},
    "enemy_hurt_start": {"reaction": (0, 9, "enemy_hits.c: the reactions to a hit are 0 to 9")},
}
