/**
 *    Name:        system/reset.c
 *    Description: clearing the variables of a stage, of a game, and the scores
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    01-01-2027
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (Konami, 1991), decompiled into C by tools/decompile.py with the names of
 *    symbols.txt.
 */
#include "game.h"

/* Clears the variables of a scene. */
void clear_scene_variables(void)
{
	game.scene_state = 0;
	game.police_car_part_1 = NULL;
	game.scene_substate = 0;
	game.scene_countdown = 0;
	game.scene_wait = 0;
	game.police_car_part_2 = NULL;
	game.scene_short_wait = 0;
	memset(game.bonus_1_flight_waits, 0, sizeof(game.bonus_1_flight_waits));
	game.scene_palette_effect = NULL;
	game.staff_roll_wait = 0;
	game.police_car_part_3 = NULL;
	game.scene_layer_a_speed = 0;
	game.scene_second_palette_effect = NULL;
	game.staff_roll_line = 0;
	game.ending_family_frames = 0;
	game.story_1_palette_effect = NULL;
	memset(game.bonus_1_presses, 0, sizeof(game.bonus_1_presses));
	game.ending_family_step = 0;
	game.dream_wave_line = 0;
	game.dream_wave_phase = 0;
	game.scene_layer_b_speed = 0;
	game.bonus_1_balloons_gone = 0;
	game.bonus_1_press_sound_frames = 0;
	game.bonus_1_intro_player = 0;
	game.chain_spacing = 0;
	game.bonus_title_frames = 0;
	game.chain_lead_link = NULL;
	game.bonus_title_step = 0;
	game.chain_end_link = NULL;
	game.dream_wave_hold_frames = 0;
	game.reunion_spot_x = 0;
	game.reunion_spot_y = 0;
	game.reunion_camera_x = 0;
	game.reunion_camera_y = 0;
	game.maggie_rescuer = 0;
}

/* Clears what the objects of a stage count and share. */
void clear_object_run_variables(void)
{
	game.least_attacked_player = NULL;
	game.nearest_player_found = NULL;
	game.stage_player_count = 0;
	game.enemies_present = 0;
	game.attackers_per_player_limit = 0;
	game.walk_delay_turn = 0;
	game.knockdown_turn = 0;
	game.girl_with_food_drop_count = 0;
	game.girl_with_food_leave_count = 0;
	game.ninjas_dismissed = 0;
	game.rising_scenery_cue = 0;
	game.enemies_present_last_frame = 0;
	game.enemies_entered = 0;
	game.police_car_stop_signal = 0;
	game.enemies_allowed = 0;
	game.enemy_walk_speed = 0;
	game.dreamland_chain_x_offset = 0;
	game.floor_raise_height = 0;
	game.dreamland_boss_phase_vitality = 0;
	game.hold_both_scrolls = 0;
	game.enemy_random_number = 0;
}

/* Clears what a stage has of its own while it runs. */
void clear_stage_run_variables(void)
{
	game.back_scroll_line_y = 0;
	game.bonus_2_state = 0;
	game.bonus_2_timer = 0;
	game.bonus_results_state = 0;
	game.front_scroll_line_y = 0;
	game.bonus_results_timer = 0;
	game.front_others_line_y = 0;
	game.results_last_result = 0;
	game.results_boxes_placed = 0;
	game.back_others_line_y = 0;
	game.results_place = 0;
	memset(game.seats.bonus_places, 0, sizeof(game.seats.bonus_places));
	memset(game.seats.bonus_characters, 0, sizeof(game.seats.bonus_characters));
	game.running_player_values = NULL;
	game.object_group_count = 0;
	game.players_stop_request = 0;
	game.players_idle_count = 0;
	game.heavy_object_workers = 0;
	game.players_all_idle = 0;
	game.stage_8_boss_bomb_random = 0;
	game.stage_kept_object = NULL;
	game.stage_8_door_order = 0;
	game.stage_kept_object_2 = NULL;
	game.player_drop_x = 0;
	game.player_balloons_off = 0;
}

/* Clears a stage's variables: its map, its camera and its layers. */
void clear_stage_variables(void)
{
	game.text_colour = 0;
	game.scene_running = 0;
	game.spawn_next = NULL;
	game.map_scene = 0;
	game.map_area = 0;
	game.title_card_step = 0;
	game.skip_wait = 0;
	game.objects_frozen = 0;
	game.bonus_seconds = 0;
	game.bonus_frames = 0;
	game.boss_arrived = 0;
	game.boss_beaten = 0;
	game.palette_request_kind = 0;
	game.palette_jobs_left = 0;
	game.stage_part = 0;
	game.stage_cue = 0;
	game.stage_cue_timer = 0;
	game.profile_typed = 0;
	game.profile_alias_typed = 0;
	game.players_present = 0;
	game.sprite_scroll_x = 0;
	game.sprite_scroll_y = 0;
	game.in_cemetery = 0;
	game.cemetery_layer_offset_step = 0;
	game.hurry_up_out = 0;
	game.hurry_up_object = NULL;
	game.stage_scrolls_on = 0;
	game.hurry_up_frames = 0;
	game.screen_shake_frame = 0;
	game.screen_shake_step = 0;
	game.screen_shake_on = 0;
	game.screen_shake_kind = 0;
	game.draw_all_layer_edges = 0;
	game.layer_columns_to_draw = 0;
	game.layer_rows_to_draw = 0;
	game.layer_columns_on = 0;
	game.layer_rows_on = 0;
	game.floor_pattern_offset = 0;
	game.floor_pattern = 0;
	game.block_cells_left = 0;
	game.stage_record_entry = NULL;
	game.camera_main_layer = 0;
	game.camera_x_held = 0;
	game.camera_y_held = 0;
	game.layer_a_edges_on = 0;
	game.layer_b_edges_on = 0;
	game.stage_scroll_step = 0;
	game.camera_x = 0;
	game.camera_x_fraction = 0;
	game.last_stage_scroll_x = 0;
	game.camera_y = 0;
	game.camera_y_fraction = 0;
	game.last_stage_scroll_y = 0;
	game.cemetery_scroll = 0;
	game.cemetery_scroll_fraction = 0;
	game.layer_a_scroll_x = 0;
	game.layer_a_scroll_x_fraction = 0;
	game.layer_a_last_scroll_x = 0;
	game.layer_a_offset_x = 0;
	game.layer_a_scroll_y = 0;
	game.layer_a_scroll_y_fraction = 0;
	game.layer_a_last_scroll_y = 0;
	game.layer_a_offset_y = 0;
	game.layer_a_offset_y2 = 0;
	game.layer_b_scroll_x = 0;
	game.layer_b_scroll_x_fraction = 0;
	game.layer_b_last_scroll_x = 0;
	game.layer_b_offset_x = 0;
	game.layer_b_scroll_y = 0;
	game.layer_b_scroll_y_fraction = 0;
	game.layer_b_last_scroll_y = 0;
	game.layer_b_offset_y = 0;
	game.layer_b_offset_y2 = 0;
	game.camera_x_speed = 0;
	game.camera_y_speed = 0;
	game.cemetery_scroll_speed = 0;
	game.players_push_x = 0;
	game.players_push_y = 0;
}

/* Clears a play's variables, and a stage's. */
void clear_play_variables(void)
{
	game.rank = 0;
	game.rank_time_step = 0;
	game.rank_frames = 0;
	game.scene = 0;
	game.gauges_shown = 0;
	game.difficulty = 0;
	clear_stage_variables();
}

/* Clears the variables of the entry of the names. */
void clear_name_entry_variables(void)
{
	game.name_entry_state = 0;
	memset(game.name_entry_records, 0, sizeof(game.name_entry_records));
	memset(game.name_entry_initials, 0, sizeof(game.name_entry_initials));
	game.name_entry_time = 0;
	memset(game.name_entry_ranking, 0, sizeof(game.name_entry_ranking));
	memset(game.name_entry_repeat_waits, 0, sizeof(game.name_entry_repeat_waits));
}

/* Clears the test mode's variables. */
void clear_test_mode_variables(void)
{
	game.test_page = 0;
	game.test_page_step = 0;
	game.test_menu_length = 0;
	game.test_menu_cursor_variable = NULL;
	game.test_menu_lines = NULL;
	game.test_menu_cursor = 0;
	game.test_options_cursor = 0;
	game.test_check_cursor = 0;
	game.test_cursor = 0;
	game.test_cursor_repeat = 0;
	game.test_print_down = 0;
}

/* Clears the stage's variables, then places the sprites and clears the objects and their variables. */
void reset_for_stage(void)
{
	clear_stage_variables();
	reset_sprites_and_objects();
}

/* Places the sprites for the flip setting and clears the objects, the scene and object variables, the
   palette jobs and each player's entry status. */
void reset_sprites_and_objects(void)
{
	if (game_settings.flip_screen)
	{
		place_sprites_x(0x255);
		game.sprite_scroll_x = 0x255;
		place_sprites_y(0x71);
		game.sprite_scroll_y = 0x71;
	}
	else
	{
		place_sprites_x(0x15);
		game.sprite_scroll_x = 0x15;
		place_sprites_y(0x261);
		game.sprite_scroll_y = 0x261;
	}
	clear_objects();
	clear_scene_variables();
	clear_object_run_variables();
	clear_stage_run_variables();
	clear_objects();
	memset(game.palette_job_slots, 0, sizeof(game.palette_job_slots));
	game.player_variables[0].entry_status = 0;
	game.player_variables[1].entry_status = 0;
	game.player_variables[2].entry_status = 0;
	game.player_variables[3].entry_status = 0;
}

/* Clears the four players' scores, then the game's variables. */
void reset_for_game(void)
{
	if (game_rules.later_fixes)
	{
		fill_palettes(96, 16, 0);
		show_screen();
	}
	game.player_variables[0].score = 0;
	game.player_variables[1].score = 0;
	game.player_variables[2].score = 0;
	game.player_variables[3].score = 0;
	reset_for_play();
}

/* Clears the game's variables, name entry, grab hints and gauges, then places the sprites and clears the
   objects and their variables. */
void reset_for_play(void)
{
	clear_play_variables();
	clear_name_entry_variables();
	game.player_variables[0].grab_hints = 0;
	game.player_variables[1].grab_hints = 0;
	game.player_variables[2].grab_hints = 0;
	game.player_variables[3].grab_hints = 0;
	game.player_gauges[0].gauge_step = 0;
	game.player_gauges[0].gauge_delay = 0;
	game.player_gauges[1].gauge_step = 0;
	game.player_gauges[1].gauge_delay = 0;
	game.player_gauges[2].gauge_step = 0;
	game.player_gauges[2].gauge_delay = 0;
	game.player_gauges[3].gauge_step = 0;
	game.player_gauges[3].gauge_delay = 0;
	reset_sprites_and_objects();
}
