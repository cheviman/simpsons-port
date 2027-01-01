# license:BSD-3-Clause
# copyright-holders:Sebastian Toyos
"""
Name:        plain_rules/masks.py
Description: what only the game can tell decompiler/masks.py
Version:     0.1.0
Created:     30-12-2026
Modified:    30-12-2026
Author:      Sebastian Toyos

The values of the tables are the data's (assets/data/tables.txt), read whole; tools/check_masks.py reads them again.
"""

# the functions the board starts: at power-on, at each frame, when the sprites have been taken, at the other interrupts
ENTRIES = ("boot", "run_frame", "sprites_taken", "ignore_interrupt")

# {a function that runs each object it goes over by the handler of its own kind, or only the objects of its scene: why}
HANDLERS = "each object of the list by its type's handler; one given out is cleared first (take_free_object)"
OWN = "the scene's own objects, all cleared (clear_objects) before the scene and before the next step's objects"
PLAYERS = "the four players' objects and their second sprites, which no list has"
UNLISTED = (OWN, PLAYERS)
RUNS = {
    "run_enemies": HANDLERS, "run_list_1_objects": HANDLERS, "run_child_objects": HANDLERS, "run_stage_event": HANDLERS,
    "player_run_all": PLAYERS, "players_update_second_sprites": PLAYERS, "player_break_team": PLAYERS,
    "attract_opening_zoom": OWN, "attract_opening_end_start": OWN, "attract_opening_end_scroll": OWN,
    "attract_lisa_scene_animate": OWN, "attract_marge_scene_animate": OWN, "ending_tossed_rise": OWN,
    "stage_8_start_show": OWN, "stage_8_start_run_players": OWN, "title_card_count_frames": OWN,
    "story_1_family": OWN, "story_1_runners": OWN, "story_1_text": OWN, "story_1_second_goon_appears": OWN,
    "bonus_show_go": OWN,
    "bonus_1_blow_until_done": OWN, "stage_8_end_run_family": OWN, "bonus_show_player_portraits": OWN,
    "bonus_results_place_next": OWN, "bonus_2_set_up": OWN, "bonus_2_intro_set_up": OWN,
    "bonus_2_intro_try": OWN, "bonus_1_fly_away": OWN, "bonus_2_all_players": OWN,
    "attract_type_profile": OWN, "attract_marge_profile_type": OWN, "game_start_run_portraits": OWN, "story_1_dropped_object": OWN, "story_put_players_in": PLAYERS,
}

# {a function that gives out an object of a list, for any of the list's kinds: how}
CAMERA = "the 21 entries of the nine records of the stages, gone over"
GIVEN = "a free object of a list, cleared, for whatever its record says"
FRESH = {"spawn_child_object": GIVEN, "spawn_list_2_child": GIVEN, "spawn_stage_objects": GIVEN, "enemy_waves_spawn": GIVEN,
         "dreamland_boss_chain_set_links": "the pieces of its chain, each given out by spawn_list_2_child",
         "story_actor_put_in": GIVEN, "fat_goon_thrower_pick_up": GIVEN, "shaking_scenery_drop_food": GIVEN,
         **dict.fromkeys(("burns_breakout_wait", "burns_robot_fire_shot", "burns_robot_let_burns_out", "burns_robot_lob_throw",
                          "burns_robot_part_attack_hold", "burns_robot_throw_piece", "burns_robot_throw_piece_3",
                          "burns_robot_toss_part"), GIVEN)}

# {a field only the data has: (the values it has there, how they were read)}
DATA = {"camera_check.kind": ((0, 1, 2), CAMERA)}

# {a field whose top bit is a mark of its own: which}
MARKED = {"object.parameter": "the top bit of what an object is started with is a mark of its own, and the data has it"}

# {a field with other names for its bytes, which it does not share while it is switched on: why}
RIGHT_BEFORE = "a value for the function that is called next: its callers put it, and nothing runs between"
OWN_NAME = {
    "work_ram.bonus_2_state": "bonus_clear_for_setup clears it (reset_for_stage) before the bonus stage, and the other name is a story's",
    "work_ram.dream_wave_step": "a scene's own: reset_sprites_and_objects clears the scenes' variables before the fifth stage",
    "work_ram.palette_fade_brightens": RIGHT_BEFORE,
    "work_ram.map_layer": RIGHT_BEFORE,
    "palette_job.effect.direction": "start_palette_effect puts 0 in it as the effect starts; the other names are other kinds of job's",
}

# {what is put, as the C says it: (the values it can be, why)}
MOVES = "the first four bytes of the five rows of each of the 27 behaviours the enemies have"
ATTACKS = "bytes 4 to 7 of the four rows of ranges of each of the 27 behaviours the enemies have"
CHECKS = "none of the 84 checks of the camera's entries is of this kind"
PUTS = {
    "ninja_choose_entrance: object->action_step = ninja_entrance_steps[object->parameter]":
        ((1, 3, 5, 8, 0xC, 0x11, 0x15, 0x16, 0x19, 0x1B), "the table"),
    "knight_choose_entrance: object->action_step = knight_entrance_styles[object->parameter & 0x7Fu].step":
        ((1, 4, 7, 0xA), "the table"),
    "donut_choose_entrance: object->action_step = walking_donut_entrances[object->parameter & 0x7Fu].step":
        ((1, 4, 7), "the table"),
    "fat_goon_drop_take_route: object->action_step = fat_goon_drop_route->next_step": ((0, 4), "the table"),
    "gorilla_entrance_setup: object->action_step = entrance->step":
        ((1, 4, 8), "the table has 1, 0x84 and 0x88, and the lines after it take the top bit out"),
    "gorilla_entrance_setup: object->action_step &= 0x7Fu": ((4, 8), "what the table's 0x84 and 0x88 leave"),
    "rising_zombie_setup: object->state = start->step": ((1, 0xA), "the table"),
    "robot_hit_choose_action: object->action = robot_actions_after_hit[hit_index]":
        ((0x23, 0x24, 0x25, 0x28, 0x2A), "the table"),
    "dreamland_boss_beaten: object->state = dreamland_boss_next_states[object->dreamland_boss.phase]":
        ((2, 6, 0xA, 0xE, 0x13), "the table"),
    "dreamland_boss_hit: object->state = dreamland_boss_next_states[object->dreamland_boss.phase]":
        ((2, 6, 0xA, 0xE, 0x13), "the table"),
    "dreamland_boss_hit: object->state = dreamland_boss_states_after[object->dreamland_boss.phase]":
        ((2, 5, 9, 0xD, 0x12), "the table"),
    "set_step_scene: ram.scene = step_scenes[ram.game_step]": (tuple(range(12)), "the table"),
    "enemy_pick_move: object->action = state_record[choice]": (tuple(range(13)), MOVES),
    "enemy_pick_attack: object->action = range_bytes[3u + choice]": (tuple(range(63)), ATTACKS),
    "test_menu_update: page = line_bytes[test_menu_cursor_variable()->value + 2]":
        ((*range(18), 32), "the lines of the test mode's 24 pages, whose third byte is the page they go to"),
    "burns_robot_start_walking: robot->state = 1u + robot->burns_robot.form_base": ((1, 2, 3), "form_base is 0 to 2"),
    "burns_robot_start_attack: robot->state = (robot->burns_robot.form_base << 1) + robot->burns_robot.attack_choice + 6u":
        (tuple(range(6, 12)), "form_base is 0 to 2, and the attack one of two"),
    "burns_robot_take_hit: robot->state = 0xFEu - robot->burns_robot.form_base - robot->burns_robot.form_extra":
        ((0xFA, 0xFB, 0xFC, 0xFD, 0xFE), "form_base and form_extra are 0 to 2"),
    "player_update_class: player->state = player_state_classes[player->player.player_state]": ((0, 1, 0xFF, 0xFE), "the table"),
    "stage_8_boss_start_music: new_phase = boss->stage_8_boss.phase + 1u": ((6,), "in the case of state 5"),
    "camera_scroll_layers: ram.camera_main_layer = entry_data->main_layer": ((0, 1), CAMERA),
    "camera_scroll_layers: ratio = entry_data->ratio": ((0, 1), CAMERA),
    "camera_x_follows_y_down: camera_scale_move(check->ratio)": ((), CHECKS),
    "camera_x_follows_y_up: camera_scale_move(check->ratio)": ((), CHECKS),
    "stage_end_put_jumpers: jumper->parameter = ram.jumper_order": (tuple(range(4)), "counted from 0, once for each of the four players"),
    "stage_end_put_jumpers: jumper->stage_end_jumper.jumper_player = ram.scene_player": (tuple(range(4)), "the count of its loop"),
    "demo_start: ram.game_step = demo->step": ((2, 6, 9), "the three demos"),
    "stage_8_boss_next_state: new_phase = boss->stage_8_boss.phase + 1u":
        (tuple(range(1, 0x20)), "it runs in the cases of the switch on the phase, whose greatest is 30"),
    "bluebird_start: object->parameter = masked_parameter - 1u":
        (tuple(range(0x7F)), "a number cut to seven bits that is not 0, less one"),
    "test_print: command += 7u": (tuple(range(7)), "a letter from 0xC0 to 0xC6, which is all that comes here, less 0xC0"),
    "test_print: command = character + 0x39u":
        ((*range(0x40), *range(0xF9, 0x100)), "a letter from 0xC0 on; the switch comes after 7 more are added"),
    "story_actor_next_operation: operation = *script":
        ((*range(0x28), 0xFF), "tools/data_walk.py goes over every story script by its operations, and each is of the table's"),
}

# {a step that is not in a case of a switch on the same place: why what it leaves has no top bit}
PUT_IN = "in the first of its two or three states, which puts its own object in and goes on to the next"
STEPS = {
    "story_1_marge_walks_in: object->type++": PUT_IN,
    "story_1_homer_walks_in: object->type++": PUT_IN,
    "story_1_bart_walks_in: object->type++": PUT_IN,
    "story_1_lisa_walks_in: object->type++": PUT_IN,
    "story_1_smithers_runs_in: object->type++": PUT_IN,
    "story_1_first_goon_appears: object->type++": PUT_IN,
    "story_1_text_appears: object->type++": PUT_IN,
    "attract_run_scene: ram.mode_step++": "two lines after it, it is set to ATTRACT_COIN_TITLE",
    "bonus_results_show_place: ram.results_boxes_placed++": "one for each of the four boxes",
    "obstacle_start: object->action++": "from 0 to 1: where it is not 0 the function does the other thing",
    "charging_scenery_clear_floor: object->charging_scenery.part++": "three times from CHARGING_SCENERY_FIRST_PART, set at its top",
    "krusty_balloon_volley_throw: object->krusty_balloon.throw_side++": "at 3 it goes back to KRUSTY_BALLOON_THROW_RIGHT",
    "stage_8_boss_run: boss->stage_8_boss.phases_left--": "it starts at 2 and no longer goes down at 0, STAGE_8_BOSS_PHASE_3",
    "dreamland_scroll: ram.stage_scroll_step++":
        "in the dreamland it counts frames and nothing is switched on it; reset_for_stage clears it before the next stage",
    "mr_burns_release_maggie: rescued->state++": "once: the line after it leaves the state it is done in",
    "player_second_sprite_throw: AFTER(object, 1)->parameter--": "from PLAYER_SECOND_SPRITE_THROW_FAST to PLAYER_SECOND_SPRITE_FLY",
    "story_1: ram.scene_state++": "after the switch on it, once",
}

# {what is put again before anything is switched on it: how}
UNSEEN = {}

# {a mask of what the function has just seen to have no top bit: how}
COUNT = "the count of its loop"
SEEN = {
    "enemy_react_to_heavy_hit: object->hit": "it comes after enemy_take_hit, which returns for all hits but 0x11 to 0x14",
    "scripted_object_do_command: command":
        "the ten scripts, gone over command by command: each ends where the next begins, and has 0 to 15",
    "bonus_pan: ram.step_subphase": "the step before each bonus stage ends by setting it to 0, and only the pan counts in it there",
    "game_start_portraits: ram.step_subphase": "the start of a game sets it to 0, and only the portraits count in it there",
    "update_players: player_state_of(player)->value": "PLAYER_OUT to PLAYER_GAME_OVER: all the program puts by player_state_of()",
    "draw_tile_picture: picture_number": "it is 0 where it had the top bit: the lines before",
    "story_1_family: family_member": COUNT, "story_1_runners: runner_number": COUNT,
    "draw_marked_layer_columns: edge_number": COUNT, "draw_marked_layer_rows: edge_number": COUNT,
    "run_jobs: job_kind": "a word with the top bit is no job: the lines before",
    "bonus_title_show: bonus_index": "which of the two bonus stages, kept before the number of its title is made",
    "continue_draw_count: seconds": "the high four bits of the count, moved down on the line before",
}

# {a mask that says something: what}
KEPT = {
    "story_actor_start_script: script_number": "it is the object's parameter, whose top bit is a mark of its own, and the data puts it",
    "player_use_held: held_kind": "the kind of what is held, less 4: the top bit of a kind says which table it is in",
    "draw_object: kind": "the top bit of a kind says which of the two tables it is in",
    "palette_effect_command: step_mark": "the top bit is what makes it a command and not a place of colours; the rest, which",
    "run_enemies: object_type": "the top bit of a type is a mark of its own",
    "run_list_1_objects: object_type": "the top bit of a type is a mark of its own: the object stays when it is off the screen",
    "run_child_objects: object_type": "the top bit of a type is a mark of its own",
}
