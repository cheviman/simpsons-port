/**
 *    Name:        table.c
 *    Description: the tables that the game loads by name
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    01-01-2027
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (Konami, 1991), decompiled into C by tools/decompile.py with the names of
 *    symbols.txt.
 */
#include "game.h"

const void *bonus_intro_sounds_data;
const void *bonus_1_player_records_data;
const void *bonus_placements_data;
const void *bonus_2_side_object_x_offsets_data;
const void *bonus_2_shake_x_offsets_data;
const void *bonus_2_squash_zooms_x_data;
const void *bonus_2_squash_zooms_y_data;
const void *bonus_2_level_object_x_moves_data;
const void *bonus_2_level_object_offsets_data;
const void *bonus_2_player_x_data;
const void *bonus_results_hop_speeds_data;
const void *bonus_result_text_data;
const void *bonus_result_player_text_data;
const void *bonus_result_no_points_text_data;
const void *bonus_result_box_tiles_data;
const void *wrestler_beaten_health_by_players_data;
const void *wrestler_shade_step_by_players_data;
const void *wrestler_animations_data;
const void *wrestler_hit_boxes_data;
const void *wrestler_jump_chances_by_rank_data;
const void *wrestler_quick_attack_chances_by_players_data;
const void *wrestler_guard_chances_by_players_data;
const void *wrestler_speeds_by_rank_data;
const void *place_suffixes_data;
const void *name_entry_player_records_data;
const void *name_entry_cursor_zooms_data;
const void *name_entry_pictures_data;
const void *name_entry_columns_data;
const void *sprite_font_code_high_data;
const void *sprite_font_codes_data;
const void *high_score_icons_data;
const void *ending_family_waits_data;
const void *ending_placements_data;
const void *staff_roll_titles_data;
const void *staff_roll_names_data;
const void *stage_7_boss_beaten_health_by_players_data;
const void *stage_7_boss_gauge_piece_health_by_players_data;
const void *stage_7_boss_animations_data;
const void *stage_7_boss_hit_boxes_data;
const void *stage_7_boss_charge_waits_by_players_data;
const void *stage_7_boss_quick_attack_chances_by_players_data;
const void *stage_7_boss_jump_away_chances_by_players_data;
const void *stage_7_boss_speeds_by_rank_data;
const void *stage_7_boss_door_open_times_by_rank_data;
const void *stage_7_boss_door_starts_data;
const void *stage_7_boss_door_ninja_child_data;
const void *stage_7_boss_door_speeds_data;
const void *stage_7_boss_door_distances_data;
const void *scene_placements_data;
const void *stage_end_exit_waits_data;
const void *stage_end_exit_speeds_data;
const void *absent_player_blanks_data;
const void *wave_cosines_data;
const void *game_texts_data;
const void *stage_slots_data;
const void *stage_5_scroll_parts_data;
const void *screen_shake_steps_data;
const void *screen_shake_lengths_data;
const void *stage_3_part_2_layer_offsets_data;
const void *krusty_balloon_beaten_health_by_players_data;
const void *krusty_balloon_gauge_piece_health_by_players_data;
const void *krusty_balloon_animations_data;
const void *krusty_balloon_hit_boxes_data;
const void *krusty_balloon_hit_limits_by_players_data;
const void *krusty_balloon_quick_attack_chances_by_players_data;
const void *krusty_balloon_fly_off_chances_by_rank_data;
const void *krusty_balloon_speeds_by_rank_data;
const void *krusty_balloon_throw_y_speeds_data;
const void *stage_1_title_text_data;
const void *stage_2_title_text_data;
const void *stage_3_title_text_data;
const void *stage_4_title_text_data;
const void *stage_5_title_text_data;
const void *stage_6_title_text_data;
const void *stage_7_title_text_data;
const void *stage_8_title_text_data;
const void *stage_title_placements_data;
const void *story_1_marge_start_data;
const void *story_1_homer_start_data;
const void *story_1_bart_start_data;
const void *story_1_lisa_start_data;
const void *story_1_text_start_data;
const void *story_1_smithers_start_data;
const void *story_1_first_goon_start_data;
const void *story_1_second_goon_start_data;
const void *story_1_street_object_start_1_data;
const void *story_1_street_object_start_2_data;
const void *story_1_street_text_start_data;
const void *story_1_redraw_text_start_data;
const void *story_1_pan_text_start_data;
const void *story_1_last_view_text_start_data;
const void *story_1_smithers_drop_start_data;
const void *goon_close_grabber_set_up_enemy_behaviour_data;
const void *goon_striker_set_up_enemy_behaviour_data;
const void *goon_keeps_away_set_up_enemy_behaviour_data;
const void *hat_goon_brawler_set_up_enemy_behaviour_data;
const void *goon_base_object_setup_data;
const void *goon_entrance_body_box_data;
const void *hat_goon_entrance_box_data;
const void *shovel_goon_rush_in_swing_box_data;
const void *goon_balloon_setup_data;
const void *goon_descent_child_data;
const void *goon_descent_starts_data;
const void *goon_from_front_xs_data;
const void *waiting_hat_goon_starts_data;
const void *goon_walk_in_setup_data;
const void *goon_walk_in_starts_data;
const void *delayed_goon_starts_data;
const void *goon_entrances_data;
const void *goon_side_entries_data;
const void *goon_run_in_starts_data;
const void *hat_goon_jump_in_starts_data;
const void *goon_drop_xs_data;
const void *umbrella_goon_xs_data;
const void *goon_strike_hit_box_data;
const void *goon_action_body_box_data;
const void *goon_quick_strike_hit_box_data;
const void *goon_other_quick_strike_hit_box_data;
const void *goon_jump_attack_fall_box_data;
const void *goon_dash_strike_hit_box_data;
const void *goon_approach_strike_hit_box_data;
const void *unused_goon_waits_by_rank_data;
const void *goon_strike_waits_by_players_data;
const void *goon_jump_attack_chances_by_rank_data;
const void *goon_hold_animations_data;
const void *bomb_goon_set_up_enemy_behaviour_data;
const void *hat_goon_set_up_enemy_behaviour_data;
const void *umbrella_goon_set_up_enemy_behaviour_data;
const void *shovel_goon_set_up_enemy_behaviour_data;
const void *bomb_goon_setup_data;
const void *hat_goon_setup_data;
const void *umbrella_goon_setup_data;
const void *shovel_goon_setup_data;
const void *armed_goon_body_box_data;
const void *shovel_goon_close_hit_box_data;
const void *shovel_goon_hit_box_data;
const void *shovel_goon_far_hit_box_data;
const void *goon_strike_and_run_hit_box_data;
const void *umbrella_goon_hit_box_data;
const void *umbrella_goon_charge_hit_box_data;
const void *umbrella_goon_quick_hit_box_data;
const void *umbrella_goon_long_hit_box_data;
const void *bomb_goon_throw_release_child_data;
const void *shovel_goon_near_strike_waits_by_players_data;
const void *shovel_goon_far_strike_waits_by_players_data;
const void *hat_goon_throw_release_child_data;
const void *goon_bomb_burst_box_data;
const void *goon_bomb_setup_data;
const void *goon_bomb_run_in_throw_child_data;
const void *goon_from_below_body_box_data;
const void *goon_from_below_entrance_box_data;
const void *goon_jump_in_xs_data;
const void *goon_from_below_xs_data;
const void *cemetery_umbrella_goon_xs_data;
const void *fat_goon_behaviour_data;
const void *fat_goon_object_setup_data;
const void *fat_goon_grabber_setup_enemy_behaviour_data;
const void *fat_goon_puncher_setup_enemy_behaviour_data;
const void *fat_goon_jumper_setup_enemy_behaviour_data;
const void *mallet_goon_setup_enemy_behaviour_data;
const void *fat_goon_base_object_setup_data;
const void *fat_goon_drop_routes_data;
const void *fat_goon_entrances_data;
const void *fat_goon_from_front_xs_data;
const void *fat_goon_thrower_pick_up_child_data;
const void *delayed_fat_goon_starts_data;
const void *fat_goon_descent_child_data;
const void *fat_goon_descent_starts_data;
const void *descent_balloon_setup_data;
const void *fat_goon_body_box_data;
const void *fat_goon_bump_move_box_data;
const void *fat_goon_walk_up_hit_box_data;
const void *fat_goon_body_slam_fall_box_data;
const void *fat_goon_strike_hit_box_data;
const void *fat_goon_reach_strike_hit_box_data;
const void *fat_goon_heavy_strike_hit_box_data;
const void *fat_goon_strike_waits_by_players_data;
const void *fat_goon_hold_animations_data;
const void *fat_goon_jump_in_xs_data;
const void *fat_goon_from_below_xs_data;
const void *cleared_wave_child_1_data;
const void *cleared_wave_child_2_data;
const void *cleared_wave_child_3_data;
const void *cleared_wave_child_4_data;
const void *enemy_waves_end_enemies_data;
const void *enemy_wave_spawn_lists_data;
const void *enemy_waves_next_wave_enemies_data;
const void *moe_spawner_setup_data;
const void *moe_spawner_object_child_data;
const void *burger_eater_setup_data;
const void *burger_eater_drop_food_child_data;
const void *drink_vendor_setup_data;
const void *drink_vendor_let_out_child_data;
const void *krustyland_door_setup_data;
const void *krustyland_doors_data;
const void *caged_gorilla_leaper_child_data;
const void *caged_gorilla_leaper_setup_data;
const void *prop_setup_data;
const void *props_data;
const void *poster_setup_data;
const void *poster_pair_setup_data;
const void *poster_pair_child_data;
const void *bleeding_gums_murphy_setup_data;
const void *dream_ball_fling_setup_data;
const void *dream_ball_flings_data;
const void *cemetery_pieces_data;
const void *cemetery_piece_setup_data;
const void *floor_blocker_setup_data;
const void *floor_blocker_shape_1_data;
const void *floor_blocker_shape_2_data;
const void *floor_blocker_shape_3_data;
const void *goon_hat_throw_setup_data;
const void *police_car_setup_data;
const void *police_car_arrivals_data;
const void *obstacle_settle_box_data;
const void *obstacle_knocked_box_data;
const void *carried_obstacle_fly_box_data;
const void *throwable_throw_box_data;
const void *throwable_rebound_box_data;
const void *timed_throwable_throw_box_data;
const void *obstacle_smash_box_data;
const void *platform_scenery_launch_box_data;
const void *running_animal_thrown_box_data;
const void *bouncing_throwable_throw_box_data;
const void *cemetery_obstacle_break_child_data;
const void *cemetery_obstacle_xs_data;
const void *cemetery_obstacle_food_data;
const void *cemetery_obstacle_setup_data;
const void *moes_street_scenery_riser_setup_data;
const void *moes_street_scenery_dropper_setup_data;
const void *moes_street_scenery_floor_edge_flags_data;
const void *moes_street_scenery_edge_floor_cells_data;
const void *moes_street_scenery_floor_cells_data;
const void *police_car_door_setup_data;
const void *police_car_doors_data;
const void *police_car_door_lists_data;
const void *carried_obstacle_setup_data;
const void *throwable_setup_data;
const void *platform_scenery_setup_data;
const void *platform_scenery_shape_1_data;
const void *platform_scenery_shape_2_data;
const void *platform_scenery_shape_3_data;
const void *platform_scenery_shape_4_data;
const void *platform_scenery_shape_5_data;
const void *platform_scenery_crash_debris_1_data;
const void *platform_scenery_crash_debris_2_data;
const void *scenery_debris_setup_data;
const void *charging_scenery_shape_1_data;
const void *charging_scenery_shape_2_data;
const void *charging_scenery_shape_3_data;
const void *plain_floor_shape_data;
const void *charging_scenery_setup_data;
const void *charging_scenery_goon_left_data;
const void *charging_scenery_goon_right_data;
const void *obstacle_heights_data;
const void *obstacle_setup_data;
const void *solid_scenery_setup_data;
const void *boulder_setup_data;
const void *boulder_drops_data;
const void *gorge_rock_setup_data;
const void *shaken_bit_setup_data;
const void *shaken_object_setup_data;
const void *shaken_object_land_child_data;
const void *shaking_scenery_flags_data;
const void *shaking_scenery_kinds_data;
const void *shaking_scenery_child_1_data;
const void *shaking_scenery_child_2_data;
const void *shaking_scenery_child_3_data;
const void *shaking_scenery_child_4_data;
const void *shaking_scenery_animation_runs_data;
const void *shaking_scenery_setup_data;
const void *shaking_scenery_bit_1_data;
const void *shaking_scenery_bit_2_data;
const void *shaking_scenery_drop_food_child_data;
const void *running_animals_data;
const void *running_animal_timings_data;
const void *running_animal_setup_data;
const void *bouncing_throwable_setup_data;
const void *dreamland_obstacle_setup_data;
const void *dreamland_obstacle_drops_data;
const void *bird_item_setup_data;
const void *woman_in_apron_device_body_box_data;
const void *woman_in_apron_device_strike_box_data;
const void *rising_scenery_camera_xs_data;
const void *rising_scenery_setup_data;
const void *woman_in_apron_device_setup_data;
const void *woman_in_apron_child_data;
const void *woman_in_apron_setup_data;
const void *rabbit_setup_data;
const void *looping_scenery_setup_data;
const void *looping_scenery_moves_data;
const void *unused_walking_donut_setup_data;
const void *unused_obstacle_setup_data;
const void *item_setups_data;
const void *food_jump_out_setup_data;
const void *food_move_choices_data;
const void *food_hit_kinds_data;
const void *food_setup_data;
const void *girl_with_food_setup_data;
const void *girl_with_food_partners_data;
const void *girl_with_food_food_drops_data;
const void *sideshow_bob_setup_data;
const void *sideshow_bob_drop_food_child_data;
const void *item_carrier_setups_data;
const void *carried_item_setup_data;
const void *item_carrier_items_data;
const void *carried_item_kinds_data;
const void *bystanders_data;
const void *bystander_setup_data;
const void *fireman_goon_setup_enemy_behaviour_data;
const void *fireman_goon_object_setup_data;
const void *fireman_goon_starts_data;
const void *fireman_goon_put_in_missile_child_data;
const void *fireman_goon_missile_setup_data;
const void *kent_brockman_setup_data;
const void *kent_brockman_damage_animations_data;
const void *one_eared_rabbit_body_box_data;
const void *one_eared_rabbit_strike_hit_box_data;
const void *clown_on_ball_body_box_data;
const void *clown_on_ball_strike_box_data;
const void *teacup_goon_body_box_data;
const void *teacup_goon_leap_off_box_data;
const void *one_eared_rabbit_behaviour_data;
const void *clown_on_ball_start_enemy_behaviour_data;
const void *krustyland_child_limits_by_players_data;
const void *teacup_goon_ride_put_in_arms_child_data;
const void *teacup_goon_ride_end_child_data;
const void *teacup_goon_ride_setup_data;
const void *teacup_goon_ride_arm_put_in_riders_child_data;
const void *teacup_goon_piece_setup_data;
const void *teacup_goon_beaten_child_data;
const void *teacup_goon_attributes_by_health_data;
const void *teacup_goon_setup_data;
const void *one_eared_rabbit_setup_data;
const void *clown_ball_setup_data;
const void *clown_on_ball_setup_data;
const void *clown_on_ball_poses_data;
const void *clown_on_ball_pause_waits_by_rank_data;
const void *orbit_cosines_data;
const void *caged_gorilla_body_box_data;
const void *caged_gorilla_hit_box_data;
const void *krustyland_bear_setup_data;
const void *caged_gorilla_setup_data;
const void *caged_gorilla_idle_animations_data;
const void *buzzing_chaser_setup_data;
const void *bluebird_setup_data;
const void *bluebird_entries_data;
const void *bluebird_launches_data;
const void *random_pose_figure_setup_data;
const void *random_pose_figures_data;
const void *unused_homer_object_setup_data;
const void *cloud_devil_drop_bolt_child_data;
const void *zombie_body_box_data;
const void *zombie_swipe_hit_box_data;
const void *zombie_leap_fall_box_data;
const void *ghost_on_rope_body_box_data;
const void *ghost_on_rope_drop_box_data;
const void *zombie_behaviour_data;
const void *wandering_zombie_object_setup_data;
const void *wandering_zombie_moves_data;
const void *zombie_object_setup_data;
const void *zombie_behaviours_data;
const void *ghost_on_rope_object_setup_data;
const void *ghost_on_rope_drop_starts_data;
const void *rising_zombie_appearances_data;
const void *rising_zombie_object_setup_data;
const void *grabbing_zombie_behaviour_data;
const void *grabbing_zombie_object_setup_data;
const void *grabbing_zombie_entrances_data;
const void *grabbing_zombie_hold_animations_data;
const void *lumberjack_body_box_data;
const void *lumberjack_axe_swing_box_data;
const void *gorilla_body_box_data;
const void *gorilla_punch_hit_box_data;
const void *gorilla_leap_box_data;
const void *lumberjack_behaviour_data;
const void *gorilla_behaviour_data;
const void *lumberjack_object_setup_data;
const void *lumberjack_pause_loops_by_players_data;
const void *gorilla_object_setup_data;
const void *gorilla_entrances_data;
const void *gorilla_leap_speeds_data;
const void *knight_body_box_data;
const void *knight_strike_hit_box_data;
const void *knight_behaviour_data;
const void *knight_fall_child_data;
const void *knight_object_setup_data;
const void *knight_entrances_data;
const void *knight_entrance_styles_data;
const void *lightning_bolt_object_setup_data;
const void *cloud_devil_sweep_ways_data;
const void *cloud_devil_headings_data;
const void *cloud_devil_sweep_rates_data;
const void *cloud_devil_start_x_data;
const void *cloud_devil_object_setup_data;
const void *cloud_devil_hurt_shakes_data;
const void *cloud_devil_bob_up_data;
const void *cloud_devil_bob_down_data;
const void *cloud_devil_shot_waits_data;
const void *cloud_devil_slow_velocities_data;
const void *cloud_devil_fast_velocities_data;
const void *spark_shot_object_setup_data;
const void *belly_dancer_thrower_object_setup_data;
const void *belly_dancer_thrower_throw_child_data;
const void *walking_woman_in_apron_object_setup_data;
const void *moe_object_setup_data;
const void *belly_dancer_poses_data;
const void *belly_dancer_watcher_object_setup_data;
const void *barney_bystander_object_setup_data;
const void *barney_animations_data;
const void *woman_in_green_carrier_object_setup_data;
const void *woman_in_green_carrier_pick_up_child_data;
const void *bouncing_prop_bounce_off_edge_box_data;
const void *bouncing_prop_bounce_start_box_data;
const void *bouncing_prop_object_setup_data;
const void *ninja_body_box_data;
const void *ninja_hop_strike_and_slash_hit_box_data;
const void *ninja_jump_attack_dive_box_data;
const void *ninja_crouch_strike_hit_box_data;
const void *ninja_fighter_behaviour_data;
const void *ninja_behaviour_data;
const void *ninja_thrower_behaviour_data;
const void *ninja_object_setup_data;
const void *ninja_entrance_steps_data;
const void *ninja_split_child_data;
const void *ninja_throw_release_child_data;
const void *ninja_star_object_setup_data;
const void *ninja_attack_delays_by_players_data;
const void *robot_scrap_throw_box_data;
const void *robot_piece_object_setup_data;
const void *robot_pieces_data;
const void *robot_body_box_data;
const void *robot_punch_first_hit_box_data;
const void *robot_punch_second_hit_box_data;
const void *robot_behaviour_data;
const void *hit_spark_times_data;
const void *robot_spark_object_setup_data;
const void *robot_object_setup_data;
const void *robot_advance_shock_sparks_by_frame_data;
const void *robot_near_shock_sparks_by_frame_data;
const void *robot_far_shock_sparks_by_frame_data;
const void *robot_actions_after_hit_data;
const void *robot_status_after_hit_data;
const void *robot_piece_children_data;
const void *robot_launch_part_release_child_data;
const void *robot_part_object_setup_data;
const void *robot_part_zooms_data;
const void *goon_lift_object_setup_data;
const void *goon_lift_part_child_1_data;
const void *goon_lift_part_child_2_data;
const void *goon_lift_goon_1_data;
const void *goon_lift_goon_2_data;
const void *goon_lift_part_object_setup_data;
const void *goon_lift_part_starts_data;
const void *donut_body_box_data;
const void *donut_roll_go_box_data;
const void *donut_behaviour_data;
const void *donut_object_setup_data;
const void *walking_donut_entrances_data;
const void *donut_throw_release_child_data;
const void *donut_shot_object_setup_data;
const void *flying_saxophone_sweep_ways_data;
const void *flying_saxophone_headings_data;
const void *flying_saxophone_sweep_rates_data;
const void *flying_saxophone_descent_slowdowns_data;
const void *flying_saxophone_descent_y_speeds_data;
const void *flying_saxophone_object_setup_data;
const void *flying_saxophone_volley_shots_data;
const void *flying_saxophone_single_shots_data;
const void *flying_saxophone_hurt_shakes_data;
const void *flying_saxophone_bob_up_data;
const void *flying_saxophone_bob_down_data;
const void *flying_saxophone_shot_waits_data;
const void *flying_saxophone_velocities_data;
const void *flying_saxophone_shot_object_setup_data;
const void *flying_saxophone_shot_animations_data;
const void *flying_saxophone_shot_speeds_data;
const void *unused_debug_tile_places_data;
const void *dreamland_boss_body_box_data;
const void *dreamland_boss_attack_box_data;
const void *dreamland_boss_defeat_burst_box_data;
const void *boss_ball_land_box_data;
const void *dreamland_boss_next_states_data;
const void *dreamland_boss_states_after_data;
const void *dreamland_boss_vitality_level_rows_data;
const void *dreamland_boss_object_setup_data;
const void *dreamland_boss_chase_leg_times_data;
const void *dreamland_boss_second_change_flash_child_data;
const void *dreamland_boss_bounce_animations_data;
const void *dreamland_boss_pose_times_data;
const void *dreamland_boss_pose_animations_data;
const void *dreamland_boss_leap_speeds_data;
const void *dreamland_boss_leap_heights_data;
const void *dreamland_boss_spit_ball_child_data;
const void *dreamland_boss_repeat_animations_data;
const void *dreamland_boss_put_out_chain_child_data;
const void *dreamland_boss_approach_times_data;
const void *dreamland_boss_released_objects_data;
const void *dreamland_boss_launches_data;
const void *boss_ball_object_setup_data;
const void *boss_ball_fly_out_child_data;
const void *boss_ball_trail_object_setup_data;
const void *dreamland_boss_shadow_object_setup_data;
const void *chain_holder_put_out_chain_child_data;
const void *chain_holder_object_setup_data;
const void *dreamland_boss_chain_object_setup_data;
const void *dreamland_boss_chain_link_parameters_data;
const void *dreamland_boss_chain_links_data;
const void *dreamland_boss_chain_head_object_setup_data;
const void *dreamland_boss_lash_choices_data;
const void *dreamland_boss_lash_paths_data;
const void *dreamland_boss_lash_sound_times_data;
const void *dreamland_boss_first_swing_path_data;
const void *dreamland_boss_beaten_path_data;
const void *dreamland_boss_sines_data;
const void *kid_in_sunglasses_setup_data;
const void *car_doors_setup_data;
const void *door_spawn_lists_data;
const void *door_glass_setup_data;
const void *door_glass_openings_data;
const void *door_glass_enemy_lists_data;
const void *door_shop_setup_data;
const void *door_shop_openings_data;
const void *door_shop_enemy_lists_data;
const void *door_street_setup_data;
const void *door_street_openings_data;
const void *door_street_enemy_lists_data;
const void *team_move_attack_states_data;
const void *carry_offsets_picking_up_data;
const void *player_combo_next_moves_data;
const void *player_combo_moves_data;
const void *player_jump_attack_settings_data;
const void *carry_offsets_throwing_data;
const void *throw_release_offsets_data;
const void *hit_spark_height_data;
const void *hit_spark_height_in_air_data;
const void *team_move_animation_offsets_data;
const void *carry_offsets_still_data;
const void *carry_offsets_walking_data;
const void *pickup_vitality_data;
const void *team_moves_data;
const void *player_walk_velocities_data;
const void *team_attack_move_velocities_data;
const void *player_attack_boxes_data;
const void *team_move_box_widths_data;
const void *stage_8_boss_state_starts_data;
const void *stage_8_boss_speak_child_data;
const void *stage_8_boss_throw_child_1_data;
const void *stage_8_boss_throw_child_2_data;
const void *stage_8_boss_throw_child_3_data;
const void *stage_8_boss_box_data;
const void *stage_8_boss_wind_up_box_data;
const void *stage_8_boss_stop_throwing_chances_by_players_data;
const void *stage_8_boss_bombs_by_players_data;
const void *stage_8_boss_run_speeds_by_players_data;
const void *stage_8_boss_invulnerable_times_by_players_data;
const void *stage_8_boss_run_skip_attack_chances_by_players_data;
const void *stage_8_boss_beaten_healths_by_players_data;
const void *stage_8_boss_retreat_speeds_by_players_data;
const void *stage_8_boss_walk_speeds_by_players_data;
const void *stage_8_boss_jump_speeds_by_players_data;
const void *stage_8_boss_dash_speeds_by_players_data;
const void *stage_8_boss_jump_bomb_player_limits_data;
const void *stage_8_boss_bomb_blast_box_data;
const void *burns_robot_volleys_by_players_data;
const void *burns_robot_shot_y_speeds_data;
const void *burns_robot_healths_data;
const void *burns_robot_beaten_healths_data;
const void *burns_robot_second_attack_chances_by_players_data;
const void *burns_robot_shot_times_data;
const void *burns_robot_held_part_times_data;
const void *burns_robot_quick_attack_chances_data;
const void *burns_robot_animations_data;
const void *burns_robot_hit_boxes_data;
const void *burns_robot_walk_speeds_data;
const void *burns_robot_part_records_data;
const void *zoom_steps_data;
const void *scripted_object_scripts_data;
const void *football_player_child_data;
const void *football_player_box_data;
const void *football_player_attack_delays_by_players_data;
const void *football_player_speed_ranges_by_rank_data;
const void *football_player_beaten_vitality_data;
const void *football_player_gauge_healths_data;
const void *football_player_throw_child_data;
const void *football_player_charge_child_data;
const void *football_box_data;
const void *football_line_piece_box_data;
const void *football_player_line_pieces_data;
const void *football_line_piece_child_data;
const void *bear_start_child_1_data;
const void *bear_start_child_2_data;
const void *bear_start_child_3_data;
const void *bear_part_offsets_data;
const void *bear_box_data;
const void *bear_boulder_child_1_data;
const void *bear_boulder_child_2_data;
const void *bear_attack_delays_by_players_data;
const void *bear_beaten_vitality_data;
const void *bear_gauge_healths_data;
const void *bear_walk_speeds_data;
const void *bear_charge_speeds_by_rank_data;
const void *bear_charge_box_data;
const void *bear_change_child_data;
const void *bear_part_flights_data;
const void *stage_3_boss_child_data;
const void *stage_3_boss_arrive_child_data;
const void *stage_3_boss_box_data;
const void *stage_3_boss_attack_box_data;
const void *stage_3_bosses_joined_box_data;
const void *stage_3_boss_strike_box_data;
const void *stage_3_boss_slow_attack_chances_by_players_data;
const void *stage_3_boss_follow_up_chances_by_players_data;
const void *stage_3_boss_beaten_vitality_data;
const void *stage_3_boss_walk_speeds_1_data;
const void *stage_3_boss_walk_speeds_2_data;
const void *marge_cloud_state_starts_data;
const void *marge_cloud_box_data;
const void *marge_cloud_attack_box_data;
const void *marge_cloud_beaten_vitality_data;
const void *player_line_up_orders_data;
const void *story_player_place_offsets_data;
const void *story_scripts_data;
const void *player_overhead_heights_data;
const void *player_throw_heights_data;
const void *player_balloon_animations_data;
const void *pair_balloon_players_data;
const void *player_state_classes_data;
const void *story_scene_settings_data;
const void *attract_opening_picture_data;
const void *attract_bart_scene_picture_data;
const void *attract_homer_scene_picture_data;
const void *attract_lisa_scene_picture_1_data;
const void *attract_lisa_scene_picture_2_data;
const void *attract_marge_scene_picture_2_data;
const void *attract_marge_scene_picture_1_data;
const void *attract_marge_scene_moving_picture_data;
const void *attract_leap_picture_2_data;
const void *attract_marge_scene_picture_3_data;
const void *attract_marge_scene_picture_4_data;
const void *attract_leap_picture_1_data;
const void *attract_leap_picture_3_data;
const void *attract_bart_profile_pictures_data;
const void *attract_homer_profile_pictures_data;
const void *attract_lisa_profile_pictures_data;
const void *attract_marge_profile_pictures_data;
const void *attract_maggie_profile_pictures_data;
const void *profile_moves_data;
const void *profile_texts_data;
const void *gauge_player_records_data;
const void *gauge_step_tiles_data;
const void *gauge_player_columns_data;
const void *gauge_pictures_data;
const void *continue_digit_pictures_data;
const void *continue_count_blank_picture_data;
const void *continue_picture_data;
const void *game_over_picture_data;
const void *credit_picture_data;
const void *big_digits_data;
const void *rank_base_data;
const void *rank_by_players_data;
const void *rank_by_scene_data;
const void *rank_step_times_data;
const void *palette_sets_0_1_data;
const void *palette_sets_0_2_data;
const void *palette_sets_0_0_data;
const void *palette_sets_0_3_data;
const void *palette_effects_data;
const void *test_menu_cursor_steps_data;
const void *test_mode_hex_digit_tiles_data;
const void *test_mode_texts_data;
const void *test_mode_words_data;
const void *test_text_player_data;
const void *test_text_coin_data;
const void *test_text_credit_data;
const void *test_text_normal_data;
const void *test_text_monaural_data;
const void *test_text_stereo_data;
const void *test_text_factory_setting_data;
const void *test_text_upside_down_data;
const void *test_text_on_data;
const void *test_text_off_data;
const void *test_mode_palettes_data;
const void *portrait_records_data;
const void *portrait_areas_data;
const void *default_high_scores_data;
const void *coinages_data;
const void *hex_digit_tiles_data;
const void *score_additions_data;
const void *hurt_effect_rows_data;
const void *step_sprite_priorities_data;
const void *shadow_sprites_data;
const void *animation_sets_data;
const void *animation_sets_high_data;
const void *demos_data;
const void *player_records_data;
const void *step_scenes_data;
const void *stage_music_lists_data;
const void *resumed_stage_music_lists_data;
const void *fade_ranges_data;
const void *palette_clears_data;
const void *palette_sets_data;
const void *palette_sets_high_data;
const void *layer_maps_data;
const void *block_scenes_a_data;
const void *block_scenes_b_data;
const void *block_scenes_a_high_data;
const void *block_scenes_b_high_data;
const void *layer_modes_data;
const void *layer_modes_high_data;
const void *tile_pictures_data;
const void *spawn_list_places_data;
const void *enemy_speeds_by_rank_data;
const void *object_list_sizes_data;
const void *object_lists_data;
const void *enemy_limits_by_difficulty_data;
const void *extra_enemies_by_scene_data;
const void *cemetery_enemy_limits_by_players_data;
const void *attackers_per_player_data;
const void *sines_data;
const void *walk_sines_data;
const void *arctangents_data;
const void *climb_speeds_data;
const void *goon_behaviour_data;
const void *goon_setup_data;
const void *beaten_enemy_effect_setup_data;
const void *beaten_enemy_effect_child_data;
const void *hit_animations_data;
const void *block_tile_flags_data;
const void *stage_8_end_crowd_records_data;
const void *vital_bonus_box_tiles_data;
const void *bonus_time_box_rows_data;
const void *bonus_time_box_tiles_data;
const void *bonus_time_text_data;
const void *stage_7_boss_guard_chances_by_players_data;
const void *released_item_records_data;
const void *released_item_pickup_parameters_data;
const void *hidden_item_uses_sparks_data;
const void *scenery_item_object_setup_data;
const void *hidden_item_released_child_data;
const void *scenery_dropper_popped_foods_data;
const void *scenery_dropper_released_obstacle_data;
const void *popped_food_object_setup_data;
const void *popped_food_animations_data;
const void *bomb_setup_data;
const void *bomb_explosion_box_data;
const void *bomb_blast_box_data;
const void *food_rock_object_setup_data;
const void *food_rock_thrown_box_data;
const void *food_rock_released_food_data;
const void *tossed_obstacle_food_child_object_data;
const void *platform_scenery_launch_child_object_data;
const void *food_set_hit_kind_box_data;
const void *stage_8_boss_defeat_blast_child_object_data;
const void *stage_8_boss_defeat_blast_child_object_2_data;
const void *food_jump_out_start_table_data;
const void *timed_throwable_fall_box_data;

/* what the data are made of (game/data_lists.h): the kinds of record, each with its fields by the names the files have for
   them, where the C has each and what it is */
enum
{
	DATA_U8,
	DATA_S8,
	DATA_U16,
	DATA_S16,
	LIST_BONUS_PLAYER,
	LIST_PLACEMENT,
	DATA_XZ_OFFSET,
	DATA_STORY_KIND_OPERANDS,
	DATA_HIT_BOX,
	DATA_PLACE_SUFFIX,
	LIST_NAME_ENTRY_PLAYER,
	LIST_U8,
	DATA_NAME_ENTRY_COLUMN,
	DATA_PLACEMENT,
	DATA_DOOR_START,
	DATA_CHILD_OBJECT,
	DATA_EXIT_SPEED,
	DATA_STAGE_SLOT,
	DATA_SHAKE_STEP,
	DATA_LAYER_OFFSET_STEP,
	DATA_STORY_OBJECT_START,
	DATA_ENEMY_BEHAVIOUR,
	DATA_OBJECT_SETUP,
	DATA_DESCENT_START,
	DATA_WAITING_HAT_GOON_START,
	DATA_GOON_WALK_IN_START,
	DATA_DELAYED_START,
	DATA_GOON_ENTRANCE,
	DATA_GOON_SIDE_ENTRY,
	DATA_GOON_RUN_IN_START,
	DATA_HAT_GOON_JUMP_IN_START,
	DATA_FAT_GOON_DROP_ROUTE,
	LIST_TIMED_SPAWN,
	DATA_KRUSTYLAND_DOOR,
	DATA_PROP,
	DATA_DREAM_BALL_FLING,
	DATA_CEMETERY_PIECE,
	DATA_POLICE_CAR_ARRIVAL,
	DATA_FLOOR_COLUMN,
	DATA_POLICE_CAR_DOOR,
	LIST_LET_OUT,
	DATA_BOULDER_DROP,
	DATA_PATTERN_START,
	DATA_SHAKING_SCENERY_ANIMATION_RUN,
	DATA_RUNNING_ANIMAL,
	DATA_RUNNING_ANIMAL_TIMING,
	DATA_OBSTACLE_DROP,
	DATA_LOOPING_SCENERY_MOVE,
	LIST_OBJECT_SETUP,
	LIST_FOOD_MOVE,
	LIST_CHILD_OBJECT,
	DATA_BYSTANDER,
	DATA_FIREMAN_GOON_START,
	DATA_CLOWN_POSE,
	DATA_BLUEBIRD_ENTRY,
	DATA_BLUEBIRD_LAUNCH,
	DATA_RANDOM_POSE_FIGURE,
	DATA_TIMED_MOVE,
	DATA_BEHAVIOUR_CHOICE,
	DATA_DROP_START,
	DATA_APPEARANCE,
	DATA_TIMED_SPOT,
	DATA_GORILLA_ENTRANCE,
	DATA_KNIGHT_ENTRANCE,
	DATA_KNIGHT_ENTRANCE_STYLE,
	DATA_VELOCITY,
	DATA_POSE,
	DATA_ROBOT_PIECE,
	DATA_GOON_LIFT_PART_START,
	DATA_TIMED_STEP,
	DATA_LAUNCH,
	DATA_CHAIN_LINK,
	DATA_PATH_START,
	DATA_PATH_STEP,
	DATA_DOOR_OPENING,
	DATA_CARRIED_OFFSET,
	DATA_PLAYER_MOVE,
	DATA_TEAM_MOVE,
	DATA_ATTACK_BOX,
	DATA_STATE_START,
	DATA_BOSS_BOX,
	LIST_HIT_BOX,
	DATA_PART,
	DATA_LINE_PIECE,
	DATA_CAGE_PART_OFFSET,
	DATA_PART_FLIGHT,
	DATA_STORY_PLAYER_OFFSET,
	DATA_ATTRACT_PICTURE,
	LIST_PROFILE_MOVE,
	LIST_GAUGE_PLAYER,
	DATA_GAUGE_STEP,
	DATA_GAUGE_COLUMN,
	DATA_BIG_DIGIT,
	LIST_PALETTE_EFFECT,
	DATA_TEST_PALETTE,
	LIST_PORTRAIT_RECORD,
	DATA_PORTRAIT_AREA,
	DATA_SCORE_ADDITION,
	LIST_U16,
	DATA_SHADOW_SPRITE,
	LIST_LIST_ANIMATION_FRAME,
	LIST_DEMO,
	LIST_PLAYER,
	DATA_FADE_RANGE,
	DATA_PALETTE_CLEAR,
	LIST_PALETTE_LOAD,
	LIST_LAYER_MAP,
	LIST_BLOCK_AREA,
	LIST_LAYER_MODE,
	LIST_TILE_PICTURE_PLACE,
	LIST_LIST_SPAWN,
	DATA_STAGE_8_END_CROWD_RECORD,
	DATA_RELEASED_ITEM_RECORD,
	DATA_BONUS_PLAYER,
	DATA_NAME_ENTRY_PLAYER,
	DATA_CAMERA_ENTRY,
	DATA_ATTACK_RANGE,
	DATA_TIMED_SPAWN,
	DATA_DOOR_RELEASE,
	DATA_LET_OUT,
	DATA_FOOD_MOVE,
	DATA_BYSTANDER_ANIMATION_SET,
	DATA_PROFILE_MOVE,
	DATA_GAUGE_PLAYER,
	DATA_PALETTE_EFFECT,
	DATA_PORTRAIT_RECORD,
	LIST_ANIMATION_FRAME,
	DATA_DEMO,
	DATA_PLAYER,
	DATA_PALETTE_LOAD,
	DATA_LAYER_MAP,
	DATA_BLOCK_AREA,
	DATA_LAYER_MODE,
	DATA_TILE_PICTURE_PLACE,
	LIST_SPAWN,
	DATA_CAMERA_CHECK,
	DATA_CAMERA_SCROLL,
	DATA_PALETTE_EFFECT_STEP,
	DATA_ANIMATION_FRAME,
	DATA_DEMO_INPUT,
	LIST_MAP_AREA,
	DATA_TILE_PICTURE,
	DATA_SPAWN,
	DATA_LISTED_SPRITE,
	DATA_MAP_AREA,
	DATA_MAP_STRIP,
};

static const game_field data_u8_fields[] = { { "", 0, VALUE_U8, 1, 0 } };
static const game_field data_s8_fields[] = { { "", 0, VALUE_S8, 1, 0 } };
static const game_field data_u16_fields[] = { { "", 0, VALUE_U16, 1, 0 } };
static const game_field data_s16_fields[] = { { "", 0, VALUE_S16, 1, 0 } };
static const game_field list_bonus_player_fields[] = { { "", 0, VALUE_LINK, 1, DATA_BONUS_PLAYER } };
static const game_field list_placement_fields[] = { { "", 0, VALUE_LINK, 1, DATA_PLACEMENT } };
static const game_field data_xz_offset_fields[] =
{
	{ "dx", offsetof(struct xz_offset, dx), VALUE_S8, 1, 0 },
	{ "dz", offsetof(struct xz_offset, dz), VALUE_S8, 1, 0 },
};
static const game_field data_story_kind_operands_fields[] =
{
	{ "kind", offsetof(struct story_kind_operands, kind), VALUE_U8, 1, 0 },
	{ "animation", offsetof(struct story_kind_operands, animation), VALUE_U8, 1, 0 },
};
static const game_field data_hit_box_fields[] =
{
	{ "damage", offsetof(struct hit_box, damage), VALUE_U8, 1, 0 },
	{ "attack", offsetof(struct hit_box, attack), VALUE_U8, 1, 0 },
	{ "box_width", offsetof(struct hit_box, box_width), VALUE_U8, 1, 0 },
	{ "box_depth", offsetof(struct hit_box, box_depth), VALUE_U8, 1, 0 },
	{ "box_height", offsetof(struct hit_box, box_height), VALUE_U8, 1, 0 },
	{ "box_dx", offsetof(struct hit_box, box_dx), VALUE_S8, 1, 0 },
	{ "box_dy", offsetof(struct hit_box, box_dy), VALUE_S8, 1, 0 },
	{ "box_dz", offsetof(struct hit_box, box_dz), VALUE_U8, 1, 0 },
};
static const game_field data_place_suffix_fields[] =
{
	{ "first", offsetof(struct place_suffix, first), VALUE_U8, 1, 0 },
	{ "second", offsetof(struct place_suffix, second), VALUE_U8, 1, 0 },
};
static const game_field list_name_entry_player_fields[] = { { "", 0, VALUE_LINK, 1, DATA_NAME_ENTRY_PLAYER } };
static const game_field list_u8_fields[] = { { "", 0, VALUE_LINK, 1, DATA_U8 } };
static const game_field data_name_entry_column_fields[] =
{
	{ "column", offsetof(struct name_entry_column, column), VALUE_S8, 1, 0 },
	{ "palette", offsetof(struct name_entry_column, palette), VALUE_U8, 1, 0 },
};
static const game_field data_placement_fields[] =
{
	{ "object", offsetof(struct placement, object), VALUE_U16, 1, 0 },
	{ "kind", offsetof(struct placement, kind), VALUE_U8, 1, 0 },
	{ "animation", offsetof(struct placement, animation), VALUE_U8, 1, 0 },
	{ "x", offsetof(struct placement, x), VALUE_U16, 1, 0 },
	{ "z", offsetof(struct placement, z), VALUE_S16, 1, 0 },
};
static const game_field data_door_start_fields[] =
{
	{ "animation", offsetof(struct door_start, animation), VALUE_U8, 1, 0 },
	{ "x", offsetof(struct door_start, x), VALUE_U16, 1, 0 },
	{ "slot", offsetof(struct door_start, slot), VALUE_U8, 1, 0 },
};
static const game_field data_child_object_fields[] =
{
	{ "dx", offsetof(struct child_object, dx), VALUE_S16, 1, 0 },
	{ "dy", offsetof(struct child_object, dy), VALUE_S16, 1, 0 },
	{ "dz", offsetof(struct child_object, dz), VALUE_U8, 1, 0 },
	{ "list", offsetof(struct child_object, list), VALUE_U8, 1, 0 },
	{ "state", offsetof(struct child_object, state), VALUE_U8, 1, 0 },
	{ "type", offsetof(struct child_object, type), VALUE_S8, 1, 0 },
};
static const game_field data_exit_speed_fields[] =
{
	{ "x_speed", offsetof(struct exit_speed, x_speed), VALUE_S16, 1, 0 },
	{ "z_speed", offsetof(struct exit_speed, z_speed), VALUE_S16, 1, 0 },
};
static const game_field data_stage_slot_fields[] = { { "entries", offsetof(struct stage_slot, entries), VALUE_LINK, 1, DATA_CAMERA_ENTRY } };
static const game_field data_shake_step_fields[] =
{
	{ "pixels", offsetof(struct shake_step, pixels), VALUE_S8, 1, 0 },
	{ "fraction", offsetof(struct shake_step, fraction), VALUE_U8, 1, 0 },
};
static const game_field data_layer_offset_step_fields[] =
{
	{ "until", offsetof(struct layer_offset_step, until), VALUE_S16, 1, 0 },
	{ "offset_y", offsetof(struct layer_offset_step, offset_y), VALUE_S16, 1, 0 },
};
static const game_field data_story_object_start_fields[] =
{
	{ "object", offsetof(struct story_object_start, object), VALUE_U16, 1, 0 },
	{ "kind", offsetof(struct story_object_start, kind), VALUE_U8, 1, 0 },
	{ "animation", offsetof(struct story_object_start, animation), VALUE_U8, 1, 0 },
	{ "x", offsetof(struct story_object_start, x), VALUE_U16, 1, 0 },
	{ "y", offsetof(struct story_object_start, y), VALUE_S16, 1, 0 },
	{ "z", offsetof(struct story_object_start, z), VALUE_S16, 1, 0 },
};
static const game_field data_enemy_behaviour_fields[] =
{
	{ "moves", offsetof(struct enemy_behaviour, moves), VALUE_U8, 40, 0 },
	{ "ranges", offsetof(struct enemy_behaviour, ranges), VALUE_RECORD, 4, DATA_ATTACK_RANGE },
};
static const game_field data_object_setup_fields[] =
{
	{ "kind", offsetof(struct object_setup, kind), VALUE_U8, 1, 0 },
	{ "animation", offsetof(struct object_setup, animation), VALUE_U8, 1, 0 },
	{ "box", offsetof(struct object_setup, box), VALUE_LINK, 1, DATA_HIT_BOX },
	{ "life", offsetof(struct object_setup, life), VALUE_U8, 1, 0 },
	{ "points", offsetof(struct object_setup, points), VALUE_U8, 1, 0 },
};
static const game_field data_descent_start_fields[] =
{
	{ "x", offsetof(struct descent_start, x), VALUE_U16, 1, 0 },
	{ "x_speed", offsetof(struct descent_start, x_speed), VALUE_S16, 1, 0 },
};
static const game_field data_waiting_hat_goon_start_fields[] =
{
	{ "trigger_x", offsetof(struct waiting_hat_goon_start, trigger_x), VALUE_U16, 1, 0 },
	{ "attributes", offsetof(struct waiting_hat_goon_start, attributes), VALUE_U8, 1, 0 },
	{ "flags", offsetof(struct waiting_hat_goon_start, flags), VALUE_U8, 1, 0 },
};
static const game_field data_goon_walk_in_start_fields[] =
{
	{ "flags", offsetof(struct goon_walk_in_start, flags), VALUE_U8, 1, 0 },
	{ "trigger_x", offsetof(struct goon_walk_in_start, trigger_x), VALUE_U8, 1, 0 },
	{ "wait", offsetof(struct goon_walk_in_start, wait), VALUE_U8, 1, 0 },
	{ "floor_wait", offsetof(struct goon_walk_in_start, floor_wait), VALUE_U8, 1, 0 },
};
static const game_field data_delayed_start_fields[] =
{
	{ "wait", offsetof(struct delayed_start, wait), VALUE_U8, 1, 0 },
	{ "floor_wait", offsetof(struct delayed_start, floor_wait), VALUE_U8, 1, 0 },
	{ "direction", offsetof(struct delayed_start, direction), VALUE_U8, 1, 0 },
	{ "speed", offsetof(struct delayed_start, speed), VALUE_U8, 1, 0 },
};
static const game_field data_goon_entrance_fields[] =
{
	{ "wait", offsetof(struct goon_entrance, wait), VALUE_U8, 1, 0 },
	{ "attributes", offsetof(struct goon_entrance, attributes), VALUE_U8, 1, 0 },
};
static const game_field data_goon_side_entry_fields[] =
{
	{ "attributes", offsetof(struct goon_side_entry, attributes), VALUE_U8, 1, 0 },
	{ "floor_wait", offsetof(struct goon_side_entry, floor_wait), VALUE_U8, 1, 0 },
};
static const game_field data_goon_run_in_start_fields[] =
{
	{ "trigger_x", offsetof(struct goon_run_in_start, trigger_x), VALUE_U8, 1, 0 },
	{ "floor_wait", offsetof(struct goon_run_in_start, floor_wait), VALUE_U8, 1, 0 },
};
static const game_field data_hat_goon_jump_in_start_fields[] =
{
	{ "trigger_x", offsetof(struct hat_goon_jump_in_start, trigger_x), VALUE_U16, 1, 0 },
	{ "wait", offsetof(struct hat_goon_jump_in_start, wait), VALUE_U8, 1, 0 },
};
static const game_field data_fat_goon_drop_route_fields[] =
{
	{ "next_step", offsetof(struct fat_goon_drop_route, next_step), VALUE_U8, 1, 0 },
	{ "floor", offsetof(struct fat_goon_drop_route, floor), VALUE_U8, 1, 0 },
	{ "wait", offsetof(struct fat_goon_drop_route, wait), VALUE_U8, 1, 0 },
};
static const game_field list_timed_spawn_fields[] = { { "", 0, VALUE_LINK, 1, DATA_TIMED_SPAWN } };
static const game_field data_krustyland_door_fields[] =
{
	{ "wait", offsetof(struct krustyland_door, wait), VALUE_U8, 1, 0 },
	{ "unused_x", offsetof(struct krustyland_door, unused_x), VALUE_U8, 1, 0 },
	{ "releases", offsetof(struct krustyland_door, releases), VALUE_LINK, 1, DATA_DOOR_RELEASE },
	{ "released_object", offsetof(struct krustyland_door, released_object), VALUE_LINK, 1, LIST_CHILD_OBJECT },
};
static const game_field data_prop_fields[] =
{
	{ "kind", offsetof(struct prop, kind), VALUE_U8, 1, 0 },
	{ "animation", offsetof(struct prop, animation), VALUE_U8, 1, 0 },
	{ "attributes", offsetof(struct prop, attributes), VALUE_U8, 1, 0 },
	{ "leave_x", offsetof(struct prop, leave_x), VALUE_U8, 1, 0 },
};
static const game_field data_dream_ball_fling_fields[] =
{
	{ "x_speed", offsetof(struct dream_ball_fling, x_speed), VALUE_S16, 1, 0 },
	{ "z_speed", offsetof(struct dream_ball_fling, z_speed), VALUE_S16, 1, 0 },
};
static const game_field data_cemetery_piece_fields[] =
{
	{ "z", offsetof(struct cemetery_piece, z), VALUE_S16, 1, 0 },
	{ "animation", offsetof(struct cemetery_piece, animation), VALUE_U8, 1, 0 },
};
static const game_field data_police_car_arrival_fields[] =
{
	{ "x_speed", offsetof(struct police_car_arrival, x_speed), VALUE_S16, 1, 0 },
	{ "frames", offsetof(struct police_car_arrival, frames), VALUE_U8, 1, 0 },
	{ "kind", offsetof(struct police_car_arrival, kind), VALUE_U8, 1, 0 },
};
static const game_field data_floor_column_fields[] =
{
	{ "row_0", offsetof(struct floor_column, row_0), VALUE_U8, 1, 0 },
	{ "row_1", offsetof(struct floor_column, row_1), VALUE_U8, 1, 0 },
	{ "row_2", offsetof(struct floor_column, row_2), VALUE_U8, 1, 0 },
	{ "row_3", offsetof(struct floor_column, row_3), VALUE_U8, 1, 0 },
	{ "row_4", offsetof(struct floor_column, row_4), VALUE_U8, 1, 0 },
	{ "row_5", offsetof(struct floor_column, row_5), VALUE_U8, 1, 0 },
};
static const game_field data_police_car_door_fields[] =
{
	{ "players", offsetof(struct police_car_door, players), VALUE_U8, 1, 0 },
	{ "unused_x", offsetof(struct police_car_door, unused_x), VALUE_U8, 1, 0 },
	{ "wait", offsetof(struct police_car_door, wait), VALUE_U8, 1, 0 },
	{ "releases", offsetof(struct police_car_door, releases), VALUE_U8, 1, 0 },
};
static const game_field list_let_out_fields[] = { { "", 0, VALUE_LINK, 1, DATA_LET_OUT } };
static const game_field data_boulder_drop_fields[] =
{
	{ "bounces", offsetof(struct boulder_drop, bounces), VALUE_U8, 1, 0 },
	{ "floor", offsetof(struct boulder_drop, floor), VALUE_U8, 1, 0 },
	{ "wait", offsetof(struct boulder_drop, wait), VALUE_U8, 1, 0 },
};
static const game_field data_pattern_start_fields[] =
{
	{ "pattern", offsetof(struct pattern_start, pattern), VALUE_LINK, 1, DATA_U8 },
	{ "kind", offsetof(struct pattern_start, kind), VALUE_U8, 1, 0 },
	{ "animation", offsetof(struct pattern_start, animation), VALUE_U8, 1, 0 },
};
static const game_field data_shaking_scenery_animation_run_fields[] =
{
	{ "first", offsetof(struct shaking_scenery_animation_run, first), VALUE_U8, 1, 0 },
	{ "second", offsetof(struct shaking_scenery_animation_run, second), VALUE_U8, 1, 0 },
	{ "third", offsetof(struct shaking_scenery_animation_run, third), VALUE_U8, 1, 0 },
	{ "fourth", offsetof(struct shaking_scenery_animation_run, fourth), VALUE_U8, 1, 0 },
};
static const game_field data_running_animal_fields[] =
{
	{ "kind", offsetof(struct running_animal, kind), VALUE_U8, 1, 0 },
	{ "animation", offsetof(struct running_animal, animation), VALUE_U8, 1, 0 },
	{ "attributes", offsetof(struct running_animal, attributes), VALUE_U8, 1, 0 },
	{ "quiet", offsetof(struct running_animal, quiet), VALUE_U8, 1, 0 },
};
static const game_field data_running_animal_timing_fields[] =
{
	{ "wait", offsetof(struct running_animal_timing, wait), VALUE_U8, 1, 0 },
	{ "fast", offsetof(struct running_animal_timing, fast), VALUE_U8, 1, 0 },
};
static const game_field data_obstacle_drop_fields[] =
{
	{ "animation", offsetof(struct obstacle_drop, animation), VALUE_U8, 1, 0 },
	{ "wait", offsetof(struct obstacle_drop, wait), VALUE_U8, 1, 0 },
	{ "x", offsetof(struct obstacle_drop, x), VALUE_U16, 1, 0 },
};
static const game_field data_looping_scenery_move_fields[] =
{
	{ "x_speed", offsetof(struct looping_scenery_move, x_speed), VALUE_S16, 1, 0 },
	{ "animation", offsetof(struct looping_scenery_move, animation), VALUE_U8, 1, 0 },
	{ "attributes", offsetof(struct looping_scenery_move, attributes), VALUE_U8, 1, 0 },
};
static const game_field list_object_setup_fields[] = { { "", 0, VALUE_LINK, 1, DATA_OBJECT_SETUP } };
static const game_field list_food_move_fields[] = { { "", 0, VALUE_LINK, 1, DATA_FOOD_MOVE } };
static const game_field list_child_object_fields[] = { { "", 0, VALUE_LINK, 1, DATA_CHILD_OBJECT } };
static const game_field data_bystander_fields[] =
{
	{ "kind", offsetof(struct bystander, kind), VALUE_U8, 1, 0 },
	{ "place", offsetof(struct bystander, place), VALUE_U8, 1, 0 },
	{ "animations", offsetof(struct bystander, animations), VALUE_LINK, 1, DATA_BYSTANDER_ANIMATION_SET },
};
static const game_field data_fireman_goon_start_fields[] =
{
	{ "x", offsetof(struct fireman_goon_start, x), VALUE_U16, 1, 0 },
	{ "wait", offsetof(struct fireman_goon_start, wait), VALUE_U8, 1, 0 },
	{ "throws", offsetof(struct fireman_goon_start, throws), VALUE_U8, 1, 0 },
};
static const game_field data_clown_pose_fields[] =
{
	{ "animation", offsetof(struct clown_pose, animation), VALUE_U8, 1, 0 },
	{ "attributes", offsetof(struct clown_pose, attributes), VALUE_U8, 1, 0 },
};
static const game_field data_bluebird_entry_fields[] =
{
	{ "z_speed", offsetof(struct bluebird_entry, z_speed), VALUE_S16, 1, 0 },
	{ "x_speed", offsetof(struct bluebird_entry, x_speed), VALUE_S16, 1, 0 },
	{ "x", offsetof(struct bluebird_entry, x), VALUE_U16, 1, 0 },
	{ "frames", offsetof(struct bluebird_entry, frames), VALUE_U8, 1, 0 },
};
static const game_field data_bluebird_launch_fields[] =
{
	{ "x_speed", offsetof(struct bluebird_launch, x_speed), VALUE_S16, 1, 0 },
	{ "y_speed", offsetof(struct bluebird_launch, y_speed), VALUE_S16, 1, 0 },
	{ "z_speed", offsetof(struct bluebird_launch, z_speed), VALUE_S16, 1, 0 },
	{ "parent_x", offsetof(struct bluebird_launch, parent_x), VALUE_U16, 1, 0 },
};
static const game_field data_random_pose_figure_fields[] =
{
	{ "kind", offsetof(struct random_pose_figure, kind), VALUE_U8, 1, 0 },
	{ "attributes", offsetof(struct random_pose_figure, attributes), VALUE_U8, 1, 0 },
	{ "poses", offsetof(struct random_pose_figure, poses), VALUE_LINK, 1, DATA_U8 },
};
static const game_field data_timed_move_fields[] =
{
	{ "delay", offsetof(struct timed_move, delay), VALUE_U8, 1, 0 },
	{ "travel", offsetof(struct timed_move, travel), VALUE_U8, 1, 0 },
	{ "direction", offsetof(struct timed_move, direction), VALUE_U8, 1, 0 },
	{ "animation", offsetof(struct timed_move, animation), VALUE_U8, 1, 0 },
};
static const game_field data_behaviour_choice_fields[] =
{
	{ "state", offsetof(struct behaviour_choice, state), VALUE_U8, 1, 0 },
	{ "flags", offsetof(struct behaviour_choice, flags), VALUE_U8, 1, 0 },
	{ "behaviour", offsetof(struct behaviour_choice, behaviour), VALUE_LINK, 1, DATA_ENEMY_BEHAVIOUR },
};
static const game_field data_drop_start_fields[] =
{
	{ "x_offset", offsetof(struct drop_start, x_offset), VALUE_S16, 1, 0 },
	{ "unused", offsetof(struct drop_start, unused), VALUE_U8, 1, 0 },
	{ "mode", offsetof(struct drop_start, mode), VALUE_U8, 1, 0 },
};
static const game_field data_appearance_fields[] =
{
	{ "wait", offsetof(struct appearance, wait), VALUE_U8, 1, 0 },
	{ "flags", offsetof(struct appearance, flags), VALUE_U8, 1, 0 },
	{ "step", offsetof(struct appearance, step), VALUE_U8, 1, 0 },
};
static const game_field data_timed_spot_fields[] =
{
	{ "wait", offsetof(struct timed_spot, wait), VALUE_U8, 1, 0 },
	{ "x", offsetof(struct timed_spot, x), VALUE_U8, 1, 0 },
};
static const game_field data_gorilla_entrance_fields[] =
{
	{ "flags", offsetof(struct gorilla_entrance, flags), VALUE_U8, 1, 0 },
	{ "x", offsetof(struct gorilla_entrance, x), VALUE_U8, 1, 0 },
	{ "step", offsetof(struct gorilla_entrance, step), VALUE_U8, 1, 0 },
	{ "animation", offsetof(struct gorilla_entrance, animation), VALUE_U8, 1, 0 },
};
static const game_field data_knight_entrance_fields[] =
{
	{ "wait", offsetof(struct knight_entrance, wait), VALUE_U8, 1, 0 },
	{ "first_form_kind", offsetof(struct knight_entrance, first_form_kind), VALUE_U8, 1, 0 },
	{ "second_form_kind", offsetof(struct knight_entrance, second_form_kind), VALUE_U8, 1, 0 },
	{ "x", offsetof(struct knight_entrance, x), VALUE_U8, 1, 0 },
};
static const game_field data_knight_entrance_style_fields[] =
{
	{ "step", offsetof(struct knight_entrance_style, step), VALUE_U8, 1, 0 },
	{ "slowdown", offsetof(struct knight_entrance_style, slowdown), VALUE_U8, 1, 0 },
};
static const game_field data_velocity_fields[] =
{
	{ "x_speed", offsetof(struct velocity, x_speed), VALUE_S16, 1, 0 },
	{ "y_speed", offsetof(struct velocity, y_speed), VALUE_S16, 1, 0 },
};
static const game_field data_pose_fields[] =
{
	{ "flags", offsetof(struct pose, flags), VALUE_U8, 1, 0 },
	{ "animation", offsetof(struct pose, animation), VALUE_U8, 1, 0 },
};
static const game_field data_robot_piece_fields[] =
{
	{ "rise", offsetof(struct robot_piece, rise), VALUE_U8, 1, 0 },
	{ "wait", offsetof(struct robot_piece, wait), VALUE_U8, 1, 0 },
	{ "animation", offsetof(struct robot_piece, animation), VALUE_U8, 1, 0 },
	{ "direction", offsetof(struct robot_piece, direction), VALUE_U8, 1, 0 },
};
static const game_field data_goon_lift_part_start_fields[] =
{
	{ "parent_step", offsetof(struct goon_lift_part_start, parent_step), VALUE_U8, 1, 0 },
	{ "wait", offsetof(struct goon_lift_part_start, wait), VALUE_U8, 1, 0 },
	{ "height", offsetof(struct goon_lift_part_start, height), VALUE_U8, 1, 0 },
};
static const game_field data_timed_step_fields[] =
{
	{ "wait", offsetof(struct timed_step, wait), VALUE_U8, 1, 0 },
	{ "step", offsetof(struct timed_step, step), VALUE_U8, 1, 0 },
};
static const game_field data_launch_fields[] =
{
	{ "speed", offsetof(struct launch, speed), VALUE_U8, 1, 0 },
	{ "time", offsetof(struct launch, time), VALUE_U8, 1, 0 },
};
static const game_field data_chain_link_fields[] =
{
	{ "animation", offsetof(struct chain_link, animation), VALUE_U8, 1, 0 },
	{ "box_y_offset", offsetof(struct chain_link, box_y_offset), VALUE_S8, 1, 0 },
};
static const game_field data_path_start_fields[] =
{
	{ "path", offsetof(struct path_start, path), VALUE_LINK, 1, DATA_PATH_STEP },
	{ "wait", offsetof(struct path_start, wait), VALUE_U8, 1, 0 },
	{ "lash_time", offsetof(struct path_start, lash_time), VALUE_U8, 1, 0 },
};
static const game_field data_path_step_fields[] =
{
	{ "direction", offsetof(struct path_step, direction), VALUE_S8, 1, 0 },
	{ "speed", offsetof(struct path_step, speed), VALUE_U8, 1, 0 },
	{ "path", offsetof(struct path_step, path), VALUE_LINK, 1, DATA_PATH_STEP },
};
static const game_field data_door_opening_fields[] =
{
	{ "x", offsetof(struct door_opening, x), VALUE_U16, 1, 0 },
	{ "wait", offsetof(struct door_opening, wait), VALUE_U8, 1, 0 },
	{ "list", offsetof(struct door_opening, list), VALUE_U8, 1, 0 },
};
static const game_field data_carried_offset_fields[] =
{
	{ "x", offsetof(struct carried_offset, x), VALUE_S8, 1, 0 },
	{ "height", offsetof(struct carried_offset, height), VALUE_S8, 1, 0 },
};
static const game_field data_player_move_fields[] =
{
	{ "state", offsetof(struct player_move, state), VALUE_U8, 1, 0 },
	{ "animation", offsetof(struct player_move, animation), VALUE_U8, 1, 0 },
	{ "hit", offsetof(struct player_move, hit), VALUE_U16, 1, 0 },
};
static const game_field data_team_move_fields[] =
{
	{ "move", offsetof(struct team_move, move), VALUE_S8, 1, 0 },
	{ "first_object", offsetof(struct team_move, first_object), VALUE_U8, 1, 0 },
	{ "lead", offsetof(struct team_move, lead), VALUE_S8, 1, 0 },
	{ "second_object", offsetof(struct team_move, second_object), VALUE_U8, 1, 0 },
	{ "sound", offsetof(struct team_move, sound), VALUE_U16, 1, 0 },
	{ "facing_second_right", offsetof(struct team_move, facing_second_right), VALUE_U8, 1, 0 },
	{ "facing_second_left", offsetof(struct team_move, facing_second_left), VALUE_U8, 1, 0 },
};
static const game_field data_attack_box_fields[] =
{
	{ "width", offsetof(struct attack_box, width), VALUE_U8, 1, 0 },
	{ "x_offset", offsetof(struct attack_box, x_offset), VALUE_S8, 1, 0 },
};
static const game_field data_state_start_fields[] =
{
	{ "wait", offsetof(struct state_start, wait), VALUE_U8, 1, 0 },
	{ "animation", offsetof(struct state_start, animation), VALUE_U8, 1, 0 },
};
static const game_field data_boss_box_fields[] =
{
	{ "width", offsetof(struct boss_box, width), VALUE_U8, 1, 0 },
	{ "depth", offsetof(struct boss_box, depth), VALUE_U8, 1, 0 },
	{ "height", offsetof(struct boss_box, height), VALUE_U8, 1, 0 },
	{ "dx", offsetof(struct boss_box, dx), VALUE_S8, 1, 0 },
};
static const game_field list_hit_box_fields[] = { { "", 0, VALUE_LINK, 1, DATA_HIT_BOX } };
static const game_field data_part_fields[] =
{
	{ "dx", offsetof(struct part, dx), VALUE_U8, 1, 0 },
	{ "dy", offsetof(struct part, dy), VALUE_S8, 1, 0 },
	{ "dz", offsetof(struct part, dz), VALUE_S8, 1, 0 },
	{ "type", offsetof(struct part, type), VALUE_S8, 1, 0 },
	{ "kind", offsetof(struct part, kind), VALUE_U8, 1, 0 },
	{ "animation", offsetof(struct part, animation), VALUE_U8, 1, 0 },
};
static const game_field data_line_piece_fields[] =
{
	{ "animation", offsetof(struct line_piece, animation), VALUE_U8, 1, 0 },
	{ "dx", offsetof(struct line_piece, dx), VALUE_S8, 1, 0 },
};
static const game_field data_cage_part_offset_fields[] =
{
	{ "dx", offsetof(struct cage_part_offset, dx), VALUE_S8, 1, 0 },
	{ "dy", offsetof(struct cage_part_offset, dy), VALUE_S8, 1, 0 },
	{ "dz", offsetof(struct cage_part_offset, dz), VALUE_S8, 1, 0 },
};
static const game_field data_part_flight_fields[] =
{
	{ "speed_x", offsetof(struct part_flight, speed_x), VALUE_S16, 1, 0 },
	{ "speed_y", offsetof(struct part_flight, speed_y), VALUE_S8, 1, 0 },
	{ "speed_z", offsetof(struct part_flight, speed_z), VALUE_U8, 1, 0 },
};
static const game_field data_story_player_offset_fields[] =
{
	{ "x", offsetof(struct story_player_offset, x), VALUE_U16, 1, 0 },
	{ "y", offsetof(struct story_player_offset, y), VALUE_U16, 1, 0 },
};
static const game_field data_attract_picture_fields[] =
{
	{ "animation", offsetof(struct attract_picture, animation), VALUE_U8, 1, 0 },
	{ "x", offsetof(struct attract_picture, x), VALUE_U16, 1, 0 },
	{ "y", offsetof(struct attract_picture, y), VALUE_S16, 1, 0 },
};
static const game_field list_profile_move_fields[] = { { "", 0, VALUE_LINK, 1, DATA_PROFILE_MOVE } };
static const game_field list_gauge_player_fields[] = { { "", 0, VALUE_LINK, 1, DATA_GAUGE_PLAYER } };
static const game_field data_gauge_step_fields[] =
{
	{ "top", offsetof(struct gauge_step, top), VALUE_U8, 1, 0 },
	{ "bottom", offsetof(struct gauge_step, bottom), VALUE_U8, 1, 0 },
};
static const game_field data_gauge_column_fields[] =
{
	{ "column", offsetof(struct gauge_column, column), VALUE_S8, 1, 0 },
	{ "colour", offsetof(struct gauge_column, colour), VALUE_U8, 1, 0 },
};
static const game_field data_big_digit_fields[] =
{
	{ "attribute", offsetof(struct big_digit, attribute), VALUE_U8, 1, 0 },
	{ "top", offsetof(struct big_digit, top), VALUE_U8, 1, 0 },
	{ "bottom", offsetof(struct big_digit, bottom), VALUE_U8, 1, 0 },
};
static const game_field list_palette_effect_fields[] = { { "", 0, VALUE_LINK, 1, DATA_PALETTE_EFFECT } };
static const game_field data_test_palette_fields[] =
{
	{ "palette", offsetof(struct test_palette, palette), VALUE_U8, 1, 0 },
	{ "colours", offsetof(struct test_palette, colours), VALUE_U16, 16, 0 },
};
static const game_field list_portrait_record_fields[] = { { "", 0, VALUE_LINK, 1, DATA_PORTRAIT_RECORD } };
static const game_field data_portrait_area_fields[] =
{
	{ "tiles", offsetof(struct portrait_area, tiles), VALUE_U16, 1, 0 },
	{ "colour", offsetof(struct portrait_area, colour), VALUE_U8, 1, 0 },
};
static const game_field data_score_addition_fields[] =
{
	{ "high", offsetof(struct score_addition, high), VALUE_U8, 1, 0 },
	{ "low", offsetof(struct score_addition, low), VALUE_U8, 1, 0 },
};
static const game_field list_u16_fields[] = { { "", 0, VALUE_LINK, 1, DATA_U16 } };
static const game_field data_shadow_sprite_fields[] =
{
	{ "attributes", offsetof(struct shadow_sprite, attributes), VALUE_U8, 1, 0 },
	{ "code", offsetof(struct shadow_sprite, code), VALUE_U16, 1, 0 },
};
static const game_field list_list_animation_frame_fields[] = { { "", 0, VALUE_LINK, 1, LIST_ANIMATION_FRAME } };
static const game_field list_demo_fields[] = { { "", 0, VALUE_LINK, 1, DATA_DEMO } };
static const game_field list_player_fields[] = { { "", 0, VALUE_LINK, 1, DATA_PLAYER } };
static const game_field data_fade_range_fields[] =
{
	{ "colours", offsetof(struct fade_range, colours), VALUE_U8, 1, 0 },
	{ "palette", offsetof(struct fade_range, palette), VALUE_U8, 1, 0 },
	{ "number", offsetof(struct fade_range, number), VALUE_U8, 1, 0 },
};
static const game_field data_palette_clear_fields[] =
{
	{ "palettes", offsetof(struct palette_clear, palettes), VALUE_U8, 1, 0 },
	{ "palette", offsetof(struct palette_clear, palette), VALUE_U8, 1, 0 },
};
static const game_field list_palette_load_fields[] = { { "", 0, VALUE_LINK, 1, DATA_PALETTE_LOAD } };
static const game_field list_layer_map_fields[] = { { "", 0, VALUE_LINK, 1, DATA_LAYER_MAP } };
static const game_field list_block_area_fields[] = { { "", 0, VALUE_LINK, 1, DATA_BLOCK_AREA } };
static const game_field list_layer_mode_fields[] = { { "", 0, VALUE_LINK, 1, DATA_LAYER_MODE } };
static const game_field list_tile_picture_place_fields[] = { { "", 0, VALUE_LINK, 1, DATA_TILE_PICTURE_PLACE } };
static const game_field list_list_spawn_fields[] = { { "", 0, VALUE_LINK, 1, LIST_SPAWN } };
static const game_field data_stage_8_end_crowd_record_fields[] =
{
	{ "kind", offsetof(struct stage_8_end_crowd_record, kind), VALUE_U8, 1, 0 },
	{ "animation", offsetof(struct stage_8_end_crowd_record, animation), VALUE_U8, 1, 0 },
	{ "resting_animation", offsetof(struct stage_8_end_crowd_record, resting_animation), VALUE_U8, 1, 0 },
	{ "x_offset", offsetof(struct stage_8_end_crowd_record, x_offset), VALUE_U16, 1, 0 },
	{ "y_offset", offsetof(struct stage_8_end_crowd_record, y_offset), VALUE_U16, 1, 0 },
	{ "wait", offsetof(struct stage_8_end_crowd_record, wait), VALUE_U8, 1, 0 },
	{ "walk_frames", offsetof(struct stage_8_end_crowd_record, walk_frames), VALUE_U8, 1, 0 },
};
static const game_field data_released_item_record_fields[] =
{
	{ "kind", offsetof(struct released_item_record, kind), VALUE_U8, 1, 0 },
	{ "animation", offsetof(struct released_item_record, animation), VALUE_U8, 1, 0 },
	{ "landed_type", offsetof(struct released_item_record, landed_type), VALUE_S8, 1, 0 },
	{ "attributes", offsetof(struct released_item_record, attributes), VALUE_U8, 1, 0 },
};
static const game_field data_bonus_player_fields[] = { { "bit", offsetof(struct bonus_player, bit), VALUE_U8, 1, 0 } };
static const game_field data_name_entry_player_fields[] =
{
	{ "place_x", offsetof(struct name_entry_player, place_x), VALUE_U16, 1, 0 },
	{ "place_y", offsetof(struct name_entry_player, place_y), VALUE_U16, 1, 0 },
	{ "score_x", offsetof(struct name_entry_player, score_x), VALUE_U16, 1, 0 },
	{ "score_y", offsetof(struct name_entry_player, score_y), VALUE_U16, 1, 0 },
	{ "colour", offsetof(struct name_entry_player, colour), VALUE_U8, 1, 0 },
};
static const game_field data_camera_entry_fields[] =
{
	{ "x", offsetof(struct camera_entry, x), VALUE_U16, 1, 0 },
	{ "checks", offsetof(struct camera_entry, checks), VALUE_LINK, 1, DATA_CAMERA_CHECK },
	{ "scroll", offsetof(struct camera_entry, scroll), VALUE_LINK, 1, DATA_CAMERA_SCROLL },
};
static const game_field data_attack_range_fields[] =
{
	{ "most_dy", offsetof(struct attack_range, most_dy), VALUE_U8, 1, 0 },
	{ "least_dx", offsetof(struct attack_range, least_dx), VALUE_U8, 1, 0 },
	{ "most_dx", offsetof(struct attack_range, most_dx), VALUE_U8, 1, 0 },
	{ "chance", offsetof(struct attack_range, chance), VALUE_U8, 1, 0 },
	{ "actions", offsetof(struct attack_range, actions), VALUE_U8, 4, 0 },
	{ "action_chances", offsetof(struct attack_range, action_chances), VALUE_U8, 4, 0 },
};
static const game_field data_timed_spawn_fields[] =
{
	{ "wave", offsetof(struct timed_spawn, wave), VALUE_U8, 1, 0 },
	{ "x", offsetof(struct timed_spawn, x), VALUE_U8, 1, 0 },
	{ "y", offsetof(struct timed_spawn, y), VALUE_U8, 1, 0 },
	{ "z", offsetof(struct timed_spawn, z), VALUE_U8, 1, 0 },
	{ "players", offsetof(struct timed_spawn, players), VALUE_U8, 1, 0 },
	{ "flags", offsetof(struct timed_spawn, flags), VALUE_U8, 1, 0 },
	{ "state", offsetof(struct timed_spawn, state), VALUE_U8, 1, 0 },
	{ "type", offsetof(struct timed_spawn, type), VALUE_S8, 1, 0 },
};
static const game_field data_door_release_fields[] =
{
	{ "players", offsetof(struct door_release, players), VALUE_U8, 1, 0 },
	{ "wait", offsetof(struct door_release, wait), VALUE_U8, 1, 0 },
};
static const game_field data_let_out_fields[] =
{
	{ "players", offsetof(struct let_out, players), VALUE_U8, 1, 0 },
	{ "child", offsetof(struct let_out, child), VALUE_RECORD, 1, DATA_CHILD_OBJECT },
};
static const game_field data_food_move_fields[] =
{
	{ "animation", offsetof(struct food_move, animation), VALUE_U8, 1, 0 },
	{ "hit_kind", offsetof(struct food_move, hit_kind), VALUE_U8, 1, 0 },
	{ "gravity", offsetof(struct food_move, gravity), VALUE_U16, 1, 0 },
	{ "x_speed", offsetof(struct food_move, x_speed), VALUE_S16, 1, 0 },
	{ "z_speed", offsetof(struct food_move, z_speed), VALUE_S16, 1, 0 },
};
static const game_field data_bystander_animation_set_fields[] =
{
	{ "waiting", offsetof(struct bystander_animation_set, waiting), VALUE_U8, 1, 0 },
	{ "startled", offsetof(struct bystander_animation_set, startled), VALUE_U8, 1, 0 },
	{ "fleeing", offsetof(struct bystander_animation_set, fleeing), VALUE_U8, 1, 0 },
};
static const game_field data_profile_move_fields[] =
{
	{ "speed_x", offsetof(struct profile_move, speed_x), VALUE_S16, 1, 0 },
	{ "speed_y", offsetof(struct profile_move, speed_y), VALUE_S16, 1, 0 },
	{ "frames", offsetof(struct profile_move, frames), VALUE_U8, 1, 0 },
};
static const game_field data_gauge_player_fields[] =
{
	{ "number", offsetof(struct gauge_player, number), VALUE_U8, 1, 0 },
	{ "lives_tiles", offsetof(struct gauge_player, lives_tiles), VALUE_U16, 1, 0 },
	{ "continue_tiles", offsetof(struct gauge_player, continue_tiles), VALUE_U16, 1, 0 },
	{ "gauge_tiles", offsetof(struct gauge_player, gauge_tiles), VALUE_U16, 1, 0 },
	{ "score_tiles", offsetof(struct gauge_player, score_tiles), VALUE_U16, 1, 0 },
};
static const game_field data_palette_effect_fields[] =
{
	{ "extra_colours", offsetof(struct palette_effect, extra_colours), VALUE_U8, 1, 0 },
	{ "delay", offsetof(struct palette_effect, delay), VALUE_U8, 1, 0 },
	{ "steps", offsetof(struct palette_effect, steps), VALUE_LINK, 1, DATA_PALETTE_EFFECT_STEP },
};
static const game_field data_portrait_record_fields[] =
{
	{ "kind", offsetof(struct portrait_record, kind), VALUE_U8, 1, 0 },
	{ "animation", offsetof(struct portrait_record, animation), VALUE_U8, 1, 0 },
	{ "x", offsetof(struct portrait_record, x), VALUE_U16, 1, 0 },
	{ "z", offsetof(struct portrait_record, z), VALUE_S16, 1, 0 },
	{ "shadow_kind", offsetof(struct portrait_record, shadow_kind), VALUE_U8, 1, 0 },
	{ "shadow_animation", offsetof(struct portrait_record, shadow_animation), VALUE_U8, 1, 0 },
	{ "shadow_x", offsetof(struct portrait_record, shadow_x), VALUE_U16, 1, 0 },
	{ "palette_set", offsetof(struct portrait_record, palette_set), VALUE_U8, 1, 0 },
	{ "palette_effect", offsetof(struct portrait_record, palette_effect), VALUE_U16, 1, 0 },
	{ "sound", offsetof(struct portrait_record, sound), VALUE_U16, 1, 0 },
	{ "player_bit", offsetof(struct portrait_record, player_bit), VALUE_U8, 1, 0 },
};
static const game_field list_animation_frame_fields[] = { { "", 0, VALUE_LINK, 1, DATA_ANIMATION_FRAME } };
static const game_field data_demo_fields[] =
{
	{ "players", offsetof(struct demo, players), VALUE_U8, 1, 0 },
	{ "frames", offsetof(struct demo, frames), VALUE_U16, 1, 0 },
	{ "step", offsetof(struct demo, step), VALUE_U8, 1, 0 },
	{ "inputs", offsetof(struct demo, inputs), VALUE_LINK, 4, DATA_DEMO_INPUT },
};
static const game_field data_player_fields[] =
{
	{ "bit", offsetof(struct player, bit), VALUE_U8, 1, 0 },
	{ "initial_1", offsetof(struct player, initial_1), VALUE_U8, 1, 0 },
	{ "initial_2", offsetof(struct player, initial_2), VALUE_U8, 1, 0 },
	{ "initial_3", offsetof(struct player, initial_3), VALUE_U8, 1, 0 },
	{ "number", offsetof(struct player, number), VALUE_U8, 1, 0 },
};
static const game_field data_palette_load_fields[] =
{
	{ "colours", offsetof(struct palette_load, colours), VALUE_LINK, 1, DATA_U16 },
	{ "palette", offsetof(struct palette_load, palette), VALUE_U8, 1, 0 },
	{ "palettes", offsetof(struct palette_load, palettes), VALUE_U8, 1, 0 },
};
static const game_field data_layer_map_fields[] =
{
	{ "maps", offsetof(struct layer_map, maps), VALUE_LINK, 1, LIST_MAP_AREA },
	{ "maps_high", offsetof(struct layer_map, maps_high), VALUE_LINK, 1, LIST_MAP_AREA },
};
static const game_field data_block_area_fields[] = { { "blocks", offsetof(struct block_area, blocks), VALUE_LINK, 1, DATA_U8 } };
static const game_field data_layer_mode_fields[] =
{
	{ "tile_banks_01", offsetof(struct layer_mode, tile_banks_01), VALUE_U8, 1, 0 },
	{ "tile_banks_23", offsetof(struct layer_mode, tile_banks_23), VALUE_U8, 1, 0 },
};
static const game_field data_tile_picture_place_fields[] =
{
	{ "tiles", offsetof(struct tile_picture_place, tiles), VALUE_U16, 1, 0 },
	{ "picture", offsetof(struct tile_picture_place, picture), VALUE_LINK, 1, DATA_TILE_PICTURE },
	{ "cells", offsetof(struct tile_picture_place, cells), VALUE_LINK, 1, DATA_U8 },
};
static const game_field list_spawn_fields[] = { { "", 0, VALUE_LINK, 1, DATA_SPAWN } };
static const game_field data_camera_check_fields[] =
{
	{ "kind", offsetof(struct camera_check, kind), VALUE_U8, 1, 0 },
	{ "place", offsetof(struct camera_check, place), VALUE_S16, 1, 0 },
	{ "ratio", offsetof(struct camera_check, ratio), VALUE_U8, 1, 0 },
};
static const game_field data_camera_scroll_fields[] =
{
	{ "main_layer", offsetof(struct camera_scroll, main_layer), VALUE_U8, 1, 0 },
	{ "ratio", offsetof(struct camera_scroll, ratio), VALUE_U8, 1, 0 },
	{ "layer_a_edges", offsetof(struct camera_scroll, layer_a_edges), VALUE_U8, 1, 0 },
	{ "layer_b_edges", offsetof(struct camera_scroll, layer_b_edges), VALUE_U8, 1, 0 },
	{ "columns", offsetof(struct camera_scroll, columns), VALUE_U8, 1, 0 },
	{ "rows", offsetof(struct camera_scroll, rows), VALUE_U8, 1, 0 },
	{ "scrolls", offsetof(struct camera_scroll, scrolls), VALUE_U8, 1, 0 },
};
static const game_field data_palette_effect_step_fields[] =
{
	{ "does", offsetof(struct palette_effect_step, does), VALUE_U8, 1, 0 },
	{ "palette", offsetof(struct palette_effect_step, palette), VALUE_U8, 1, 0 },
	{ "number", offsetof(struct palette_effect_step, number), VALUE_U8, 1, 0 },
	{ "colour", offsetof(struct palette_effect_step, colour), VALUE_U16, 1, 0 },
	{ "repeats", offsetof(struct palette_effect_step, repeats), VALUE_U8, 1, 0 },
	{ "again", offsetof(struct palette_effect_step, again), VALUE_LINK, 1, DATA_PALETTE_EFFECT_STEP },
};
static const game_field data_animation_frame_fields[] =
{
	{ "sprites", offsetof(struct animation_frame, sprites), VALUE_U8, 1, 0 },
	{ "time", offsetof(struct animation_frame, time), VALUE_U8, 1, 0 },
	{ "list", offsetof(struct animation_frame, list), VALUE_LINK, 1, DATA_LISTED_SPRITE },
	{ "next", offsetof(struct animation_frame, next), VALUE_LINK, 1, DATA_ANIMATION_FRAME },
};
static const game_field data_demo_input_fields[] =
{
	{ "controls", offsetof(struct demo_input, controls), VALUE_U8, 1, 0 },
	{ "frames", offsetof(struct demo_input, frames), VALUE_U8, 1, 0 },
};
static const game_field list_map_area_fields[] = { { "", 0, VALUE_LINK, 1, DATA_MAP_AREA } };
static const game_field data_tile_picture_fields[] =
{
	{ "width", offsetof(struct tile_picture, width), VALUE_U8, 1, 0 },
	{ "height", offsetof(struct tile_picture, height), VALUE_U8, 1, 0 },
	{ "colour", offsetof(struct tile_picture, colour), VALUE_U8, 1, 0 },
};
static const game_field data_spawn_fields[] =
{
	{ "x", offsetof(struct spawn, x), VALUE_U16, 1, 0 },
	{ "y", offsetof(struct spawn, y), VALUE_S8, 1, 0 },
	{ "depth", offsetof(struct spawn, depth), VALUE_U8, 1, 0 },
	{ "flags", offsetof(struct spawn, flags), VALUE_U8, 1, 0 },
	{ "state", offsetof(struct spawn, state), VALUE_U8, 1, 0 },
	{ "level", offsetof(struct spawn, level), VALUE_U8, 1, 0 },
	{ "kind", offsetof(struct spawn, kind), VALUE_S8, 1, 0 },
};
static const game_field data_listed_sprite_fields[] =
{
	{ "code", offsetof(struct listed_sprite, code), VALUE_S16, 1, 0 },
	{ "colour", offsetof(struct listed_sprite, colour), VALUE_U8, 1, 0 },
	{ "attributes", offsetof(struct listed_sprite, attributes), VALUE_U8, 1, 0 },
	{ "x", offsetof(struct listed_sprite, x), VALUE_S8, 1, 0 },
	{ "y", offsetof(struct listed_sprite, y), VALUE_S8, 1, 0 },
};
static const game_field data_map_area_fields[] = { { "strips", offsetof(struct map_area, strips), VALUE_LINK, 1, DATA_MAP_STRIP } };
static const game_field data_map_strip_fields[] =
{
	{ "cells", offsetof(struct map_strip, cells), VALUE_LINK, 1, DATA_U16 },
	{ "text_cell", offsetof(struct map_strip, text_cell), VALUE_U16, 1, 0 },
};

const game_record game_records[] =
{
	{ "u8", sizeof(uint8_t), data_u8_fields, 1 },
	{ "s8", sizeof(int8_t), data_s8_fields, 1 },
	{ "u16", sizeof(uint16_t), data_u16_fields, 1 },
	{ "s16", sizeof(int16_t), data_s16_fields, 1 },
	{ "list of bonus_player", sizeof(const void *), list_bonus_player_fields, 1 },
	{ "list of placement", sizeof(const void *), list_placement_fields, 1 },
	{ "xz_offset", sizeof(struct xz_offset), data_xz_offset_fields, 2 },
	{ "story_kind_operands", sizeof(struct story_kind_operands), data_story_kind_operands_fields, 2 },
	{ "hit_box", sizeof(struct hit_box), data_hit_box_fields, 8 },
	{ "place_suffix", sizeof(struct place_suffix), data_place_suffix_fields, 2 },
	{ "list of name_entry_player", sizeof(const void *), list_name_entry_player_fields, 1 },
	{ "list of u8", sizeof(const void *), list_u8_fields, 1 },
	{ "name_entry_column", sizeof(struct name_entry_column), data_name_entry_column_fields, 2 },
	{ "placement", sizeof(struct placement), data_placement_fields, 5 },
	{ "door_start", sizeof(struct door_start), data_door_start_fields, 3 },
	{ "child_object", sizeof(struct child_object), data_child_object_fields, 6 },
	{ "exit_speed", sizeof(struct exit_speed), data_exit_speed_fields, 2 },
	{ "stage_slot", sizeof(struct stage_slot), data_stage_slot_fields, 1 },
	{ "shake_step", sizeof(struct shake_step), data_shake_step_fields, 2 },
	{ "layer_offset_step", sizeof(struct layer_offset_step), data_layer_offset_step_fields, 2 },
	{ "story_object_start", sizeof(struct story_object_start), data_story_object_start_fields, 6 },
	{ "enemy_behaviour", sizeof(struct enemy_behaviour), data_enemy_behaviour_fields, 2 },
	{ "object_setup", sizeof(struct object_setup), data_object_setup_fields, 5 },
	{ "descent_start", sizeof(struct descent_start), data_descent_start_fields, 2 },
	{ "waiting_hat_goon_start", sizeof(struct waiting_hat_goon_start), data_waiting_hat_goon_start_fields, 3 },
	{ "goon_walk_in_start", sizeof(struct goon_walk_in_start), data_goon_walk_in_start_fields, 4 },
	{ "delayed_start", sizeof(struct delayed_start), data_delayed_start_fields, 4 },
	{ "goon_entrance", sizeof(struct goon_entrance), data_goon_entrance_fields, 2 },
	{ "goon_side_entry", sizeof(struct goon_side_entry), data_goon_side_entry_fields, 2 },
	{ "goon_run_in_start", sizeof(struct goon_run_in_start), data_goon_run_in_start_fields, 2 },
	{ "hat_goon_jump_in_start", sizeof(struct hat_goon_jump_in_start), data_hat_goon_jump_in_start_fields, 2 },
	{ "fat_goon_drop_route", sizeof(struct fat_goon_drop_route), data_fat_goon_drop_route_fields, 3 },
	{ "list of timed_spawn", sizeof(const void *), list_timed_spawn_fields, 1 },
	{ "krustyland_door", sizeof(struct krustyland_door), data_krustyland_door_fields, 4 },
	{ "prop", sizeof(struct prop), data_prop_fields, 4 },
	{ "dream_ball_fling", sizeof(struct dream_ball_fling), data_dream_ball_fling_fields, 2 },
	{ "cemetery_piece", sizeof(struct cemetery_piece), data_cemetery_piece_fields, 2 },
	{ "police_car_arrival", sizeof(struct police_car_arrival), data_police_car_arrival_fields, 3 },
	{ "floor_column", sizeof(struct floor_column), data_floor_column_fields, 6 },
	{ "police_car_door", sizeof(struct police_car_door), data_police_car_door_fields, 4 },
	{ "list of let_out", sizeof(const void *), list_let_out_fields, 1 },
	{ "boulder_drop", sizeof(struct boulder_drop), data_boulder_drop_fields, 3 },
	{ "pattern_start", sizeof(struct pattern_start), data_pattern_start_fields, 3 },
	{ "shaking_scenery_animation_run", sizeof(struct shaking_scenery_animation_run), data_shaking_scenery_animation_run_fields, 4 },
	{ "running_animal", sizeof(struct running_animal), data_running_animal_fields, 4 },
	{ "running_animal_timing", sizeof(struct running_animal_timing), data_running_animal_timing_fields, 2 },
	{ "obstacle_drop", sizeof(struct obstacle_drop), data_obstacle_drop_fields, 3 },
	{ "looping_scenery_move", sizeof(struct looping_scenery_move), data_looping_scenery_move_fields, 3 },
	{ "list of object_setup", sizeof(const void *), list_object_setup_fields, 1 },
	{ "list of food_move", sizeof(const void *), list_food_move_fields, 1 },
	{ "list of child_object", sizeof(const void *), list_child_object_fields, 1 },
	{ "bystander", sizeof(struct bystander), data_bystander_fields, 3 },
	{ "fireman_goon_start", sizeof(struct fireman_goon_start), data_fireman_goon_start_fields, 3 },
	{ "clown_pose", sizeof(struct clown_pose), data_clown_pose_fields, 2 },
	{ "bluebird_entry", sizeof(struct bluebird_entry), data_bluebird_entry_fields, 4 },
	{ "bluebird_launch", sizeof(struct bluebird_launch), data_bluebird_launch_fields, 4 },
	{ "random_pose_figure", sizeof(struct random_pose_figure), data_random_pose_figure_fields, 3 },
	{ "timed_move", sizeof(struct timed_move), data_timed_move_fields, 4 },
	{ "behaviour_choice", sizeof(struct behaviour_choice), data_behaviour_choice_fields, 3 },
	{ "drop_start", sizeof(struct drop_start), data_drop_start_fields, 3 },
	{ "appearance", sizeof(struct appearance), data_appearance_fields, 3 },
	{ "timed_spot", sizeof(struct timed_spot), data_timed_spot_fields, 2 },
	{ "gorilla_entrance", sizeof(struct gorilla_entrance), data_gorilla_entrance_fields, 4 },
	{ "knight_entrance", sizeof(struct knight_entrance), data_knight_entrance_fields, 4 },
	{ "knight_entrance_style", sizeof(struct knight_entrance_style), data_knight_entrance_style_fields, 2 },
	{ "velocity", sizeof(struct velocity), data_velocity_fields, 2 },
	{ "pose", sizeof(struct pose), data_pose_fields, 2 },
	{ "robot_piece", sizeof(struct robot_piece), data_robot_piece_fields, 4 },
	{ "goon_lift_part_start", sizeof(struct goon_lift_part_start), data_goon_lift_part_start_fields, 3 },
	{ "timed_step", sizeof(struct timed_step), data_timed_step_fields, 2 },
	{ "launch", sizeof(struct launch), data_launch_fields, 2 },
	{ "chain_link", sizeof(struct chain_link), data_chain_link_fields, 2 },
	{ "path_start", sizeof(struct path_start), data_path_start_fields, 3 },
	{ "path_step", sizeof(struct path_step), data_path_step_fields, 3 },
	{ "door_opening", sizeof(struct door_opening), data_door_opening_fields, 3 },
	{ "carried_offset", sizeof(struct carried_offset), data_carried_offset_fields, 2 },
	{ "player_move", sizeof(struct player_move), data_player_move_fields, 3 },
	{ "team_move", sizeof(struct team_move), data_team_move_fields, 7 },
	{ "attack_box", sizeof(struct attack_box), data_attack_box_fields, 2 },
	{ "state_start", sizeof(struct state_start), data_state_start_fields, 2 },
	{ "boss_box", sizeof(struct boss_box), data_boss_box_fields, 4 },
	{ "list of hit_box", sizeof(const void *), list_hit_box_fields, 1 },
	{ "part", sizeof(struct part), data_part_fields, 6 },
	{ "line_piece", sizeof(struct line_piece), data_line_piece_fields, 2 },
	{ "cage_part_offset", sizeof(struct cage_part_offset), data_cage_part_offset_fields, 3 },
	{ "part_flight", sizeof(struct part_flight), data_part_flight_fields, 3 },
	{ "story_player_offset", sizeof(struct story_player_offset), data_story_player_offset_fields, 2 },
	{ "attract_picture", sizeof(struct attract_picture), data_attract_picture_fields, 3 },
	{ "list of profile_move", sizeof(const void *), list_profile_move_fields, 1 },
	{ "list of gauge_player", sizeof(const void *), list_gauge_player_fields, 1 },
	{ "gauge_step", sizeof(struct gauge_step), data_gauge_step_fields, 2 },
	{ "gauge_column", sizeof(struct gauge_column), data_gauge_column_fields, 2 },
	{ "big_digit", sizeof(struct big_digit), data_big_digit_fields, 3 },
	{ "list of palette_effect", sizeof(const void *), list_palette_effect_fields, 1 },
	{ "test_palette", sizeof(struct test_palette), data_test_palette_fields, 2 },
	{ "list of portrait_record", sizeof(const void *), list_portrait_record_fields, 1 },
	{ "portrait_area", sizeof(struct portrait_area), data_portrait_area_fields, 2 },
	{ "score_addition", sizeof(struct score_addition), data_score_addition_fields, 2 },
	{ "list of u16", sizeof(const void *), list_u16_fields, 1 },
	{ "shadow_sprite", sizeof(struct shadow_sprite), data_shadow_sprite_fields, 2 },
	{ "list of list of animation_frame", sizeof(const void *), list_list_animation_frame_fields, 1 },
	{ "list of demo", sizeof(const void *), list_demo_fields, 1 },
	{ "list of player", sizeof(const void *), list_player_fields, 1 },
	{ "fade_range", sizeof(struct fade_range), data_fade_range_fields, 3 },
	{ "palette_clear", sizeof(struct palette_clear), data_palette_clear_fields, 2 },
	{ "list of palette_load", sizeof(const void *), list_palette_load_fields, 1 },
	{ "list of layer_map", sizeof(const void *), list_layer_map_fields, 1 },
	{ "list of block_area", sizeof(const void *), list_block_area_fields, 1 },
	{ "list of layer_mode", sizeof(const void *), list_layer_mode_fields, 1 },
	{ "list of tile_picture_place", sizeof(const void *), list_tile_picture_place_fields, 1 },
	{ "list of list of spawn", sizeof(const void *), list_list_spawn_fields, 1 },
	{ "stage_8_end_crowd_record", sizeof(struct stage_8_end_crowd_record), data_stage_8_end_crowd_record_fields, 7 },
	{ "released_item_record", sizeof(struct released_item_record), data_released_item_record_fields, 4 },
	{ "bonus_player", sizeof(struct bonus_player), data_bonus_player_fields, 1 },
	{ "name_entry_player", sizeof(struct name_entry_player), data_name_entry_player_fields, 5 },
	{ "camera_entry", sizeof(struct camera_entry), data_camera_entry_fields, 3 },
	{ "attack_range", sizeof(struct attack_range), data_attack_range_fields, 6 },
	{ "timed_spawn", sizeof(struct timed_spawn), data_timed_spawn_fields, 8 },
	{ "door_release", sizeof(struct door_release), data_door_release_fields, 2 },
	{ "let_out", sizeof(struct let_out), data_let_out_fields, 2 },
	{ "food_move", sizeof(struct food_move), data_food_move_fields, 5 },
	{ "bystander_animation_set", sizeof(struct bystander_animation_set), data_bystander_animation_set_fields, 3 },
	{ "profile_move", sizeof(struct profile_move), data_profile_move_fields, 3 },
	{ "gauge_player", sizeof(struct gauge_player), data_gauge_player_fields, 5 },
	{ "palette_effect", sizeof(struct palette_effect), data_palette_effect_fields, 3 },
	{ "portrait_record", sizeof(struct portrait_record), data_portrait_record_fields, 11 },
	{ "list of animation_frame", sizeof(const void *), list_animation_frame_fields, 1 },
	{ "demo", sizeof(struct demo), data_demo_fields, 4 },
	{ "player", sizeof(struct player), data_player_fields, 5 },
	{ "palette_load", sizeof(struct palette_load), data_palette_load_fields, 3 },
	{ "layer_map", sizeof(struct layer_map), data_layer_map_fields, 2 },
	{ "block_area", sizeof(struct block_area), data_block_area_fields, 1 },
	{ "layer_mode", sizeof(struct layer_mode), data_layer_mode_fields, 2 },
	{ "tile_picture_place", sizeof(struct tile_picture_place), data_tile_picture_place_fields, 3 },
	{ "list of spawn", sizeof(const void *), list_spawn_fields, 1 },
	{ "camera_check", sizeof(struct camera_check), data_camera_check_fields, 3 },
	{ "camera_scroll", sizeof(struct camera_scroll), data_camera_scroll_fields, 7 },
	{ "palette_effect_step", sizeof(struct palette_effect_step), data_palette_effect_step_fields, 6 },
	{ "animation_frame", sizeof(struct animation_frame), data_animation_frame_fields, 4 },
	{ "demo_input", sizeof(struct demo_input), data_demo_input_fields, 2 },
	{ "list of map_area", sizeof(const void *), list_map_area_fields, 1 },
	{ "tile_picture", sizeof(struct tile_picture), data_tile_picture_fields, 3 },
	{ "spawn", sizeof(struct spawn), data_spawn_fields, 7 },
	{ "listed_sprite", sizeof(struct listed_sprite), data_listed_sprite_fields, 5 },
	{ "map_area", sizeof(struct map_area), data_map_area_fields, 1 },
	{ "map_strip", sizeof(struct map_strip), data_map_strip_fields, 2 },
};

const size_t game_record_count = 146;

/* the tables the C reads, by name: the loader points each to its data */
const game_table game_tables[] =
{
	{ "bonus_intro_sounds", &bonus_intro_sounds_data, DATA_U16 },
	{ "bonus_1_player_records", &bonus_1_player_records_data, LIST_BONUS_PLAYER },
	{ "bonus_placements", &bonus_placements_data, LIST_PLACEMENT },
	{ "bonus_2_side_object_x_offsets", &bonus_2_side_object_x_offsets_data, DATA_S8 },
	{ "bonus_2_shake_x_offsets", &bonus_2_shake_x_offsets_data, DATA_S8 },
	{ "bonus_2_squash_zooms_x", &bonus_2_squash_zooms_x_data, DATA_U8 },
	{ "bonus_2_squash_zooms_y", &bonus_2_squash_zooms_y_data, DATA_U8 },
	{ "bonus_2_level_object_x_moves", &bonus_2_level_object_x_moves_data, DATA_S8 },
	{ "bonus_2_level_object_offsets", &bonus_2_level_object_offsets_data, DATA_XZ_OFFSET },
	{ "bonus_2_player_x", &bonus_2_player_x_data, DATA_U16 },
	{ "bonus_results_hop_speeds", &bonus_results_hop_speeds_data, DATA_S8 },
	{ "bonus_result_text", &bonus_result_text_data, DATA_U8 },
	{ "bonus_result_player_text", &bonus_result_player_text_data, DATA_U8 },
	{ "bonus_result_no_points_text", &bonus_result_no_points_text_data, DATA_U8 },
	{ "bonus_result_box_tiles", &bonus_result_box_tiles_data, DATA_U8 },
	{ "wrestler_beaten_health_by_players", &wrestler_beaten_health_by_players_data, DATA_U8 },
	{ "wrestler_shade_step_by_players", &wrestler_shade_step_by_players_data, DATA_U8 },
	{ "wrestler_animations", &wrestler_animations_data, DATA_STORY_KIND_OPERANDS },
	{ "wrestler_hit_boxes", &wrestler_hit_boxes_data, DATA_HIT_BOX },
	{ "wrestler_jump_chances_by_rank", &wrestler_jump_chances_by_rank_data, DATA_U8 },
	{ "wrestler_quick_attack_chances_by_players", &wrestler_quick_attack_chances_by_players_data, DATA_U8 },
	{ "wrestler_guard_chances_by_players", &wrestler_guard_chances_by_players_data, DATA_U8 },
	{ "wrestler_speeds_by_rank", &wrestler_speeds_by_rank_data, DATA_U8 },
	{ "place_suffixes", &place_suffixes_data, DATA_PLACE_SUFFIX },
	{ "name_entry_player_records", &name_entry_player_records_data, LIST_NAME_ENTRY_PLAYER },
	{ "name_entry_cursor_zooms", &name_entry_cursor_zooms_data, DATA_U8 },
	{ "name_entry_pictures", &name_entry_pictures_data, LIST_U8 },
	{ "name_entry_columns", &name_entry_columns_data, DATA_NAME_ENTRY_COLUMN },
	{ "sprite_font_code_high", &sprite_font_code_high_data, DATA_U8 },
	{ "sprite_font_codes", &sprite_font_codes_data, DATA_U8 },
	{ "high_score_icons", &high_score_icons_data, DATA_U8 },
	{ "ending_family_waits", &ending_family_waits_data, DATA_U16 },
	{ "ending_placements", &ending_placements_data, DATA_PLACEMENT },
	{ "staff_roll_titles", &staff_roll_titles_data, LIST_U8 },
	{ "staff_roll_names", &staff_roll_names_data, LIST_U8 },
	{ "stage_7_boss_beaten_health_by_players", &stage_7_boss_beaten_health_by_players_data, DATA_U8 },
	{ "stage_7_boss_gauge_piece_health_by_players", &stage_7_boss_gauge_piece_health_by_players_data, DATA_U8 },
	{ "stage_7_boss_animations", &stage_7_boss_animations_data, DATA_STORY_KIND_OPERANDS },
	{ "stage_7_boss_hit_boxes", &stage_7_boss_hit_boxes_data, DATA_HIT_BOX },
	{ "stage_7_boss_charge_waits_by_players", &stage_7_boss_charge_waits_by_players_data, DATA_S16 },
	{ "stage_7_boss_quick_attack_chances_by_players", &stage_7_boss_quick_attack_chances_by_players_data, DATA_U8 },
	{ "stage_7_boss_jump_away_chances_by_players", &stage_7_boss_jump_away_chances_by_players_data, DATA_U8 },
	{ "stage_7_boss_speeds_by_rank", &stage_7_boss_speeds_by_rank_data, DATA_U8 },
	{ "stage_7_boss_door_open_times_by_rank", &stage_7_boss_door_open_times_by_rank_data, DATA_S16 },
	{ "stage_7_boss_door_starts", &stage_7_boss_door_starts_data, DATA_DOOR_START },
	{ "stage_7_boss_door_ninja_child", &stage_7_boss_door_ninja_child_data, DATA_CHILD_OBJECT },
	{ "stage_7_boss_door_speeds", &stage_7_boss_door_speeds_data, DATA_S16 },
	{ "stage_7_boss_door_distances", &stage_7_boss_door_distances_data, DATA_U16 },
	{ "scene_placements", &scene_placements_data, DATA_PLACEMENT },
	{ "stage_end_exit_waits", &stage_end_exit_waits_data, DATA_U8 },
	{ "stage_end_exit_speeds", &stage_end_exit_speeds_data, DATA_EXIT_SPEED },
	{ "absent_player_blanks", &absent_player_blanks_data, LIST_U8 },
	{ "wave_cosines", &wave_cosines_data, DATA_U8 },
	{ "game_texts", &game_texts_data, LIST_U8 },
	{ "stage_slots", &stage_slots_data, DATA_STAGE_SLOT },
	{ "stage_5_scroll_parts", &stage_5_scroll_parts_data, DATA_U16 },
	{ "screen_shake_steps", &screen_shake_steps_data, DATA_SHAKE_STEP },
	{ "screen_shake_lengths", &screen_shake_lengths_data, DATA_U8 },
	{ "stage_3_part_2_layer_offsets", &stage_3_part_2_layer_offsets_data, DATA_LAYER_OFFSET_STEP },
	{ "krusty_balloon_beaten_health_by_players", &krusty_balloon_beaten_health_by_players_data, DATA_U8 },
	{ "krusty_balloon_gauge_piece_health_by_players", &krusty_balloon_gauge_piece_health_by_players_data, DATA_U8 },
	{ "krusty_balloon_animations", &krusty_balloon_animations_data, DATA_STORY_KIND_OPERANDS },
	{ "krusty_balloon_hit_boxes", &krusty_balloon_hit_boxes_data, DATA_HIT_BOX },
	{ "krusty_balloon_hit_limits_by_players", &krusty_balloon_hit_limits_by_players_data, DATA_U8 },
	{ "krusty_balloon_quick_attack_chances_by_players", &krusty_balloon_quick_attack_chances_by_players_data, DATA_U8 },
	{ "krusty_balloon_fly_off_chances_by_rank", &krusty_balloon_fly_off_chances_by_rank_data, DATA_U8 },
	{ "krusty_balloon_speeds_by_rank", &krusty_balloon_speeds_by_rank_data, DATA_U8 },
	{ "krusty_balloon_throw_y_speeds", &krusty_balloon_throw_y_speeds_data, DATA_U16 },
	{ "stage_1_title_text", &stage_1_title_text_data, DATA_U8 },
	{ "stage_2_title_text", &stage_2_title_text_data, DATA_U8 },
	{ "stage_3_title_text", &stage_3_title_text_data, DATA_U8 },
	{ "stage_4_title_text", &stage_4_title_text_data, DATA_U8 },
	{ "stage_5_title_text", &stage_5_title_text_data, DATA_U8 },
	{ "stage_6_title_text", &stage_6_title_text_data, DATA_U8 },
	{ "stage_7_title_text", &stage_7_title_text_data, DATA_U8 },
	{ "stage_8_title_text", &stage_8_title_text_data, DATA_U8 },
	{ "stage_title_placements", &stage_title_placements_data, DATA_PLACEMENT },
	{ "story_1_marge_start", &story_1_marge_start_data, DATA_STORY_OBJECT_START },
	{ "story_1_homer_start", &story_1_homer_start_data, DATA_STORY_OBJECT_START },
	{ "story_1_bart_start", &story_1_bart_start_data, DATA_STORY_OBJECT_START },
	{ "story_1_lisa_start", &story_1_lisa_start_data, DATA_STORY_OBJECT_START },
	{ "story_1_text_start", &story_1_text_start_data, DATA_STORY_OBJECT_START },
	{ "story_1_smithers_start", &story_1_smithers_start_data, DATA_STORY_OBJECT_START },
	{ "story_1_first_goon_start", &story_1_first_goon_start_data, DATA_STORY_OBJECT_START },
	{ "story_1_second_goon_start", &story_1_second_goon_start_data, DATA_STORY_OBJECT_START },
	{ "story_1_street_object_start_1", &story_1_street_object_start_1_data, DATA_STORY_OBJECT_START },
	{ "story_1_street_object_start_2", &story_1_street_object_start_2_data, DATA_STORY_OBJECT_START },
	{ "story_1_street_text_start", &story_1_street_text_start_data, DATA_STORY_OBJECT_START },
	{ "story_1_redraw_text_start", &story_1_redraw_text_start_data, DATA_STORY_OBJECT_START },
	{ "story_1_pan_text_start", &story_1_pan_text_start_data, DATA_STORY_OBJECT_START },
	{ "story_1_last_view_text_start", &story_1_last_view_text_start_data, DATA_STORY_OBJECT_START },
	{ "story_1_smithers_drop_start", &story_1_smithers_drop_start_data, DATA_STORY_OBJECT_START },
	{ "goon_close_grabber_set_up_enemy_behaviour", &goon_close_grabber_set_up_enemy_behaviour_data, DATA_ENEMY_BEHAVIOUR },
	{ "goon_striker_set_up_enemy_behaviour", &goon_striker_set_up_enemy_behaviour_data, DATA_ENEMY_BEHAVIOUR },
	{ "goon_keeps_away_set_up_enemy_behaviour", &goon_keeps_away_set_up_enemy_behaviour_data, DATA_ENEMY_BEHAVIOUR },
	{ "hat_goon_brawler_set_up_enemy_behaviour", &hat_goon_brawler_set_up_enemy_behaviour_data, DATA_ENEMY_BEHAVIOUR },
	{ "goon_base_object_setup", &goon_base_object_setup_data, DATA_OBJECT_SETUP },
	{ "goon_entrance_body_box", &goon_entrance_body_box_data, DATA_HIT_BOX },
	{ "hat_goon_entrance_box", &hat_goon_entrance_box_data, DATA_HIT_BOX },
	{ "shovel_goon_rush_in_swing_box", &shovel_goon_rush_in_swing_box_data, DATA_HIT_BOX },
	{ "goon_balloon_setup", &goon_balloon_setup_data, DATA_OBJECT_SETUP },
	{ "goon_descent_child", &goon_descent_child_data, DATA_CHILD_OBJECT },
	{ "goon_descent_starts", &goon_descent_starts_data, DATA_DESCENT_START },
	{ "goon_from_front_xs", &goon_from_front_xs_data, DATA_U16 },
	{ "waiting_hat_goon_starts", &waiting_hat_goon_starts_data, DATA_WAITING_HAT_GOON_START },
	{ "goon_walk_in_setup", &goon_walk_in_setup_data, DATA_OBJECT_SETUP },
	{ "goon_walk_in_starts", &goon_walk_in_starts_data, DATA_GOON_WALK_IN_START },
	{ "delayed_goon_starts", &delayed_goon_starts_data, DATA_DELAYED_START },
	{ "goon_entrances", &goon_entrances_data, DATA_GOON_ENTRANCE },
	{ "goon_side_entries", &goon_side_entries_data, DATA_GOON_SIDE_ENTRY },
	{ "goon_run_in_starts", &goon_run_in_starts_data, DATA_GOON_RUN_IN_START },
	{ "hat_goon_jump_in_starts", &hat_goon_jump_in_starts_data, DATA_HAT_GOON_JUMP_IN_START },
	{ "goon_drop_xs", &goon_drop_xs_data, DATA_U16 },
	{ "umbrella_goon_xs", &umbrella_goon_xs_data, DATA_U16 },
	{ "goon_strike_hit_box", &goon_strike_hit_box_data, DATA_HIT_BOX },
	{ "goon_action_body_box", &goon_action_body_box_data, DATA_HIT_BOX },
	{ "goon_quick_strike_hit_box", &goon_quick_strike_hit_box_data, DATA_HIT_BOX },
	{ "goon_other_quick_strike_hit_box", &goon_other_quick_strike_hit_box_data, DATA_HIT_BOX },
	{ "goon_jump_attack_fall_box", &goon_jump_attack_fall_box_data, DATA_HIT_BOX },
	{ "goon_dash_strike_hit_box", &goon_dash_strike_hit_box_data, DATA_HIT_BOX },
	{ "goon_approach_strike_hit_box", &goon_approach_strike_hit_box_data, DATA_HIT_BOX },
	{ "unused_goon_waits_by_rank", &unused_goon_waits_by_rank_data, DATA_U8 },
	{ "goon_strike_waits_by_players", &goon_strike_waits_by_players_data, DATA_U8 },
	{ "goon_jump_attack_chances_by_rank", &goon_jump_attack_chances_by_rank_data, DATA_U8 },
	{ "goon_hold_animations", &goon_hold_animations_data, DATA_U8 },
	{ "bomb_goon_set_up_enemy_behaviour", &bomb_goon_set_up_enemy_behaviour_data, DATA_ENEMY_BEHAVIOUR },
	{ "hat_goon_set_up_enemy_behaviour", &hat_goon_set_up_enemy_behaviour_data, DATA_ENEMY_BEHAVIOUR },
	{ "umbrella_goon_set_up_enemy_behaviour", &umbrella_goon_set_up_enemy_behaviour_data, DATA_ENEMY_BEHAVIOUR },
	{ "shovel_goon_set_up_enemy_behaviour", &shovel_goon_set_up_enemy_behaviour_data, DATA_ENEMY_BEHAVIOUR },
	{ "bomb_goon_setup", &bomb_goon_setup_data, DATA_OBJECT_SETUP },
	{ "hat_goon_setup", &hat_goon_setup_data, DATA_OBJECT_SETUP },
	{ "umbrella_goon_setup", &umbrella_goon_setup_data, DATA_OBJECT_SETUP },
	{ "shovel_goon_setup", &shovel_goon_setup_data, DATA_OBJECT_SETUP },
	{ "armed_goon_body_box", &armed_goon_body_box_data, DATA_HIT_BOX },
	{ "shovel_goon_close_hit_box", &shovel_goon_close_hit_box_data, DATA_HIT_BOX },
	{ "shovel_goon_hit_box", &shovel_goon_hit_box_data, DATA_HIT_BOX },
	{ "shovel_goon_far_hit_box", &shovel_goon_far_hit_box_data, DATA_HIT_BOX },
	{ "goon_strike_and_run_hit_box", &goon_strike_and_run_hit_box_data, DATA_HIT_BOX },
	{ "umbrella_goon_hit_box", &umbrella_goon_hit_box_data, DATA_HIT_BOX },
	{ "umbrella_goon_charge_hit_box", &umbrella_goon_charge_hit_box_data, DATA_HIT_BOX },
	{ "umbrella_goon_quick_hit_box", &umbrella_goon_quick_hit_box_data, DATA_HIT_BOX },
	{ "umbrella_goon_long_hit_box", &umbrella_goon_long_hit_box_data, DATA_HIT_BOX },
	{ "bomb_goon_throw_release_child", &bomb_goon_throw_release_child_data, DATA_CHILD_OBJECT },
	{ "shovel_goon_near_strike_waits_by_players", &shovel_goon_near_strike_waits_by_players_data, DATA_U8 },
	{ "shovel_goon_far_strike_waits_by_players", &shovel_goon_far_strike_waits_by_players_data, DATA_U8 },
	{ "hat_goon_throw_release_child", &hat_goon_throw_release_child_data, DATA_CHILD_OBJECT },
	{ "goon_bomb_burst_box", &goon_bomb_burst_box_data, DATA_HIT_BOX },
	{ "goon_bomb_setup", &goon_bomb_setup_data, DATA_OBJECT_SETUP },
	{ "goon_bomb_run_in_throw_child", &goon_bomb_run_in_throw_child_data, DATA_CHILD_OBJECT },
	{ "goon_from_below_body_box", &goon_from_below_body_box_data, DATA_HIT_BOX },
	{ "goon_from_below_entrance_box", &goon_from_below_entrance_box_data, DATA_HIT_BOX },
	{ "goon_jump_in_xs", &goon_jump_in_xs_data, DATA_U16 },
	{ "goon_from_below_xs", &goon_from_below_xs_data, DATA_U16 },
	{ "cemetery_umbrella_goon_xs", &cemetery_umbrella_goon_xs_data, DATA_U16 },
	{ "fat_goon_behaviour", &fat_goon_behaviour_data, DATA_ENEMY_BEHAVIOUR },
	{ "fat_goon_object_setup", &fat_goon_object_setup_data, DATA_OBJECT_SETUP },
	{ "fat_goon_grabber_setup_enemy_behaviour", &fat_goon_grabber_setup_enemy_behaviour_data, DATA_ENEMY_BEHAVIOUR },
	{ "fat_goon_puncher_setup_enemy_behaviour", &fat_goon_puncher_setup_enemy_behaviour_data, DATA_ENEMY_BEHAVIOUR },
	{ "fat_goon_jumper_setup_enemy_behaviour", &fat_goon_jumper_setup_enemy_behaviour_data, DATA_ENEMY_BEHAVIOUR },
	{ "mallet_goon_setup_enemy_behaviour", &mallet_goon_setup_enemy_behaviour_data, DATA_ENEMY_BEHAVIOUR },
	{ "fat_goon_base_object_setup", &fat_goon_base_object_setup_data, DATA_OBJECT_SETUP },
	{ "fat_goon_drop_routes", &fat_goon_drop_routes_data, DATA_FAT_GOON_DROP_ROUTE },
	{ "fat_goon_entrances", &fat_goon_entrances_data, DATA_GOON_ENTRANCE },
	{ "fat_goon_from_front_xs", &fat_goon_from_front_xs_data, DATA_U16 },
	{ "fat_goon_thrower_pick_up_child", &fat_goon_thrower_pick_up_child_data, DATA_CHILD_OBJECT },
	{ "delayed_fat_goon_starts", &delayed_fat_goon_starts_data, DATA_DELAYED_START },
	{ "fat_goon_descent_child", &fat_goon_descent_child_data, DATA_CHILD_OBJECT },
	{ "fat_goon_descent_starts", &fat_goon_descent_starts_data, DATA_DESCENT_START },
	{ "descent_balloon_setup", &descent_balloon_setup_data, DATA_OBJECT_SETUP },
	{ "fat_goon_body_box", &fat_goon_body_box_data, DATA_HIT_BOX },
	{ "fat_goon_bump_move_box", &fat_goon_bump_move_box_data, DATA_HIT_BOX },
	{ "fat_goon_walk_up_hit_box", &fat_goon_walk_up_hit_box_data, DATA_HIT_BOX },
	{ "fat_goon_body_slam_fall_box", &fat_goon_body_slam_fall_box_data, DATA_HIT_BOX },
	{ "fat_goon_strike_hit_box", &fat_goon_strike_hit_box_data, DATA_HIT_BOX },
	{ "fat_goon_reach_strike_hit_box", &fat_goon_reach_strike_hit_box_data, DATA_HIT_BOX },
	{ "fat_goon_heavy_strike_hit_box", &fat_goon_heavy_strike_hit_box_data, DATA_HIT_BOX },
	{ "fat_goon_strike_waits_by_players", &fat_goon_strike_waits_by_players_data, DATA_U8 },
	{ "fat_goon_hold_animations", &fat_goon_hold_animations_data, DATA_U8 },
	{ "fat_goon_jump_in_xs", &fat_goon_jump_in_xs_data, DATA_U16 },
	{ "fat_goon_from_below_xs", &fat_goon_from_below_xs_data, DATA_U16 },
	{ "cleared_wave_child_1", &cleared_wave_child_1_data, DATA_CHILD_OBJECT },
	{ "cleared_wave_child_2", &cleared_wave_child_2_data, DATA_CHILD_OBJECT },
	{ "cleared_wave_child_3", &cleared_wave_child_3_data, DATA_CHILD_OBJECT },
	{ "cleared_wave_child_4", &cleared_wave_child_4_data, DATA_CHILD_OBJECT },
	{ "enemy_waves_end_enemies", &enemy_waves_end_enemies_data, DATA_U8 },
	{ "enemy_wave_spawn_lists", &enemy_wave_spawn_lists_data, LIST_TIMED_SPAWN },
	{ "enemy_waves_next_wave_enemies", &enemy_waves_next_wave_enemies_data, DATA_U8 },
	{ "moe_spawner_setup", &moe_spawner_setup_data, DATA_OBJECT_SETUP },
	{ "moe_spawner_object_child", &moe_spawner_object_child_data, DATA_CHILD_OBJECT },
	{ "burger_eater_setup", &burger_eater_setup_data, DATA_OBJECT_SETUP },
	{ "burger_eater_drop_food_child", &burger_eater_drop_food_child_data, DATA_CHILD_OBJECT },
	{ "drink_vendor_setup", &drink_vendor_setup_data, DATA_OBJECT_SETUP },
	{ "drink_vendor_let_out_child", &drink_vendor_let_out_child_data, DATA_CHILD_OBJECT },
	{ "krustyland_door_setup", &krustyland_door_setup_data, DATA_OBJECT_SETUP },
	{ "krustyland_doors", &krustyland_doors_data, DATA_KRUSTYLAND_DOOR },
	{ "caged_gorilla_leaper_child", &caged_gorilla_leaper_child_data, DATA_CHILD_OBJECT },
	{ "caged_gorilla_leaper_setup", &caged_gorilla_leaper_setup_data, DATA_OBJECT_SETUP },
	{ "prop_setup", &prop_setup_data, DATA_OBJECT_SETUP },
	{ "props", &props_data, DATA_PROP },
	{ "poster_setup", &poster_setup_data, DATA_OBJECT_SETUP },
	{ "poster_pair_setup", &poster_pair_setup_data, DATA_OBJECT_SETUP },
	{ "poster_pair_child", &poster_pair_child_data, DATA_CHILD_OBJECT },
	{ "bleeding_gums_murphy_setup", &bleeding_gums_murphy_setup_data, DATA_OBJECT_SETUP },
	{ "dream_ball_fling_setup", &dream_ball_fling_setup_data, DATA_OBJECT_SETUP },
	{ "dream_ball_flings", &dream_ball_flings_data, DATA_DREAM_BALL_FLING },
	{ "cemetery_pieces", &cemetery_pieces_data, DATA_CEMETERY_PIECE },
	{ "cemetery_piece_setup", &cemetery_piece_setup_data, DATA_OBJECT_SETUP },
	{ "floor_blocker_setup", &floor_blocker_setup_data, DATA_OBJECT_SETUP },
	{ "floor_blocker_shape_1", &floor_blocker_shape_1_data, DATA_U8 },
	{ "floor_blocker_shape_2", &floor_blocker_shape_2_data, DATA_U8 },
	{ "floor_blocker_shape_3", &floor_blocker_shape_3_data, DATA_U8 },
	{ "goon_hat_throw_setup", &goon_hat_throw_setup_data, DATA_OBJECT_SETUP },
	{ "police_car_setup", &police_car_setup_data, DATA_OBJECT_SETUP },
	{ "police_car_arrivals", &police_car_arrivals_data, DATA_POLICE_CAR_ARRIVAL },
	{ "obstacle_settle_box", &obstacle_settle_box_data, DATA_HIT_BOX },
	{ "obstacle_knocked_box", &obstacle_knocked_box_data, DATA_HIT_BOX },
	{ "carried_obstacle_fly_box", &carried_obstacle_fly_box_data, DATA_HIT_BOX },
	{ "throwable_throw_box", &throwable_throw_box_data, DATA_HIT_BOX },
	{ "throwable_rebound_box", &throwable_rebound_box_data, DATA_HIT_BOX },
	{ "timed_throwable_throw_box", &timed_throwable_throw_box_data, DATA_HIT_BOX },
	{ "obstacle_smash_box", &obstacle_smash_box_data, DATA_HIT_BOX },
	{ "platform_scenery_launch_box", &platform_scenery_launch_box_data, DATA_HIT_BOX },
	{ "running_animal_thrown_box", &running_animal_thrown_box_data, DATA_HIT_BOX },
	{ "bouncing_throwable_throw_box", &bouncing_throwable_throw_box_data, DATA_HIT_BOX },
	{ "cemetery_obstacle_break_child", &cemetery_obstacle_break_child_data, DATA_CHILD_OBJECT },
	{ "cemetery_obstacle_xs", &cemetery_obstacle_xs_data, DATA_U16 },
	{ "cemetery_obstacle_food", &cemetery_obstacle_food_data, DATA_U8 },
	{ "cemetery_obstacle_setup", &cemetery_obstacle_setup_data, DATA_OBJECT_SETUP },
	{ "moes_street_scenery_riser_setup", &moes_street_scenery_riser_setup_data, DATA_OBJECT_SETUP },
	{ "moes_street_scenery_dropper_setup", &moes_street_scenery_dropper_setup_data, DATA_OBJECT_SETUP },
	{ "moes_street_scenery_floor_edge_flags", &moes_street_scenery_floor_edge_flags_data, DATA_U8 },
	{ "moes_street_scenery_edge_floor_cells", &moes_street_scenery_edge_floor_cells_data, DATA_FLOOR_COLUMN },
	{ "moes_street_scenery_floor_cells", &moes_street_scenery_floor_cells_data, DATA_FLOOR_COLUMN },
	{ "police_car_door_setup", &police_car_door_setup_data, DATA_OBJECT_SETUP },
	{ "police_car_doors", &police_car_doors_data, DATA_POLICE_CAR_DOOR },
	{ "police_car_door_lists", &police_car_door_lists_data, LIST_LET_OUT },
	{ "carried_obstacle_setup", &carried_obstacle_setup_data, DATA_OBJECT_SETUP },
	{ "throwable_setup", &throwable_setup_data, DATA_OBJECT_SETUP },
	{ "platform_scenery_setup", &platform_scenery_setup_data, DATA_OBJECT_SETUP },
	{ "platform_scenery_shape_1", &platform_scenery_shape_1_data, DATA_U8 },
	{ "platform_scenery_shape_2", &platform_scenery_shape_2_data, DATA_U8 },
	{ "platform_scenery_shape_3", &platform_scenery_shape_3_data, DATA_U8 },
	{ "platform_scenery_shape_4", &platform_scenery_shape_4_data, DATA_U8 },
	{ "platform_scenery_shape_5", &platform_scenery_shape_5_data, DATA_U8 },
	{ "platform_scenery_crash_debris_1", &platform_scenery_crash_debris_1_data, DATA_CHILD_OBJECT },
	{ "platform_scenery_crash_debris_2", &platform_scenery_crash_debris_2_data, DATA_CHILD_OBJECT },
	{ "scenery_debris_setup", &scenery_debris_setup_data, DATA_OBJECT_SETUP },
	{ "charging_scenery_shape_1", &charging_scenery_shape_1_data, DATA_U8 },
	{ "charging_scenery_shape_2", &charging_scenery_shape_2_data, DATA_U8 },
	{ "charging_scenery_shape_3", &charging_scenery_shape_3_data, DATA_U8 },
	{ "plain_floor_shape", &plain_floor_shape_data, DATA_U8 },
	{ "charging_scenery_setup", &charging_scenery_setup_data, DATA_OBJECT_SETUP },
	{ "charging_scenery_goon_left", &charging_scenery_goon_left_data, DATA_CHILD_OBJECT },
	{ "charging_scenery_goon_right", &charging_scenery_goon_right_data, DATA_CHILD_OBJECT },
	{ "obstacle_heights", &obstacle_heights_data, DATA_U8 },
	{ "obstacle_setup", &obstacle_setup_data, DATA_OBJECT_SETUP },
	{ "solid_scenery_setup", &solid_scenery_setup_data, DATA_OBJECT_SETUP },
	{ "boulder_setup", &boulder_setup_data, DATA_OBJECT_SETUP },
	{ "boulder_drops", &boulder_drops_data, DATA_BOULDER_DROP },
	{ "gorge_rock_setup", &gorge_rock_setup_data, DATA_OBJECT_SETUP },
	{ "shaken_bit_setup", &shaken_bit_setup_data, DATA_OBJECT_SETUP },
	{ "shaken_object_setup", &shaken_object_setup_data, DATA_OBJECT_SETUP },
	{ "shaken_object_land_child", &shaken_object_land_child_data, DATA_CHILD_OBJECT },
	{ "shaking_scenery_flags", &shaking_scenery_flags_data, DATA_U8 },
	{ "shaking_scenery_kinds", &shaking_scenery_kinds_data, DATA_PATTERN_START },
	{ "shaking_scenery_child_1", &shaking_scenery_child_1_data, DATA_CHILD_OBJECT },
	{ "shaking_scenery_child_2", &shaking_scenery_child_2_data, DATA_CHILD_OBJECT },
	{ "shaking_scenery_child_3", &shaking_scenery_child_3_data, DATA_CHILD_OBJECT },
	{ "shaking_scenery_child_4", &shaking_scenery_child_4_data, DATA_CHILD_OBJECT },
	{ "shaking_scenery_animation_runs", &shaking_scenery_animation_runs_data, DATA_SHAKING_SCENERY_ANIMATION_RUN },
	{ "shaking_scenery_setup", &shaking_scenery_setup_data, DATA_OBJECT_SETUP },
	{ "shaking_scenery_bit_1", &shaking_scenery_bit_1_data, DATA_CHILD_OBJECT },
	{ "shaking_scenery_bit_2", &shaking_scenery_bit_2_data, DATA_CHILD_OBJECT },
	{ "shaking_scenery_drop_food_child", &shaking_scenery_drop_food_child_data, DATA_CHILD_OBJECT },
	{ "running_animals", &running_animals_data, DATA_RUNNING_ANIMAL },
	{ "running_animal_timings", &running_animal_timings_data, DATA_RUNNING_ANIMAL_TIMING },
	{ "running_animal_setup", &running_animal_setup_data, DATA_OBJECT_SETUP },
	{ "bouncing_throwable_setup", &bouncing_throwable_setup_data, DATA_OBJECT_SETUP },
	{ "dreamland_obstacle_setup", &dreamland_obstacle_setup_data, DATA_OBJECT_SETUP },
	{ "dreamland_obstacle_drops", &dreamland_obstacle_drops_data, DATA_OBSTACLE_DROP },
	{ "bird_item_setup", &bird_item_setup_data, DATA_OBJECT_SETUP },
	{ "woman_in_apron_device_body_box", &woman_in_apron_device_body_box_data, DATA_HIT_BOX },
	{ "woman_in_apron_device_strike_box", &woman_in_apron_device_strike_box_data, DATA_HIT_BOX },
	{ "rising_scenery_camera_xs", &rising_scenery_camera_xs_data, DATA_U16 },
	{ "rising_scenery_setup", &rising_scenery_setup_data, DATA_OBJECT_SETUP },
	{ "woman_in_apron_device_setup", &woman_in_apron_device_setup_data, DATA_OBJECT_SETUP },
	{ "woman_in_apron_child", &woman_in_apron_child_data, DATA_CHILD_OBJECT },
	{ "woman_in_apron_setup", &woman_in_apron_setup_data, DATA_OBJECT_SETUP },
	{ "rabbit_setup", &rabbit_setup_data, DATA_OBJECT_SETUP },
	{ "looping_scenery_setup", &looping_scenery_setup_data, DATA_OBJECT_SETUP },
	{ "looping_scenery_moves", &looping_scenery_moves_data, DATA_LOOPING_SCENERY_MOVE },
	{ "unused_walking_donut_setup", &unused_walking_donut_setup_data, DATA_OBJECT_SETUP },
	{ "unused_obstacle_setup", &unused_obstacle_setup_data, DATA_OBJECT_SETUP },
	{ "item_setups", &item_setups_data, LIST_OBJECT_SETUP },
	{ "food_jump_out_setup", &food_jump_out_setup_data, DATA_OBJECT_SETUP },
	{ "food_move_choices", &food_move_choices_data, LIST_FOOD_MOVE },
	{ "food_hit_kinds", &food_hit_kinds_data, DATA_U8 },
	{ "food_setup", &food_setup_data, DATA_OBJECT_SETUP },
	{ "girl_with_food_setup", &girl_with_food_setup_data, DATA_OBJECT_SETUP },
	{ "girl_with_food_partners", &girl_with_food_partners_data, LIST_CHILD_OBJECT },
	{ "girl_with_food_food_drops", &girl_with_food_food_drops_data, LIST_CHILD_OBJECT },
	{ "sideshow_bob_setup", &sideshow_bob_setup_data, DATA_OBJECT_SETUP },
	{ "sideshow_bob_drop_food_child", &sideshow_bob_drop_food_child_data, DATA_CHILD_OBJECT },
	{ "item_carrier_setups", &item_carrier_setups_data, LIST_OBJECT_SETUP },
	{ "carried_item_setup", &carried_item_setup_data, DATA_OBJECT_SETUP },
	{ "item_carrier_items", &item_carrier_items_data, LIST_CHILD_OBJECT },
	{ "carried_item_kinds", &carried_item_kinds_data, DATA_U8 },
	{ "bystanders", &bystanders_data, DATA_BYSTANDER },
	{ "bystander_setup", &bystander_setup_data, DATA_OBJECT_SETUP },
	{ "fireman_goon_setup_enemy_behaviour", &fireman_goon_setup_enemy_behaviour_data, DATA_ENEMY_BEHAVIOUR },
	{ "fireman_goon_object_setup", &fireman_goon_object_setup_data, DATA_OBJECT_SETUP },
	{ "fireman_goon_starts", &fireman_goon_starts_data, DATA_FIREMAN_GOON_START },
	{ "fireman_goon_put_in_missile_child", &fireman_goon_put_in_missile_child_data, DATA_CHILD_OBJECT },
	{ "fireman_goon_missile_setup", &fireman_goon_missile_setup_data, DATA_OBJECT_SETUP },
	{ "kent_brockman_setup", &kent_brockman_setup_data, DATA_OBJECT_SETUP },
	{ "kent_brockman_damage_animations", &kent_brockman_damage_animations_data, DATA_U8 },
	{ "one_eared_rabbit_body_box", &one_eared_rabbit_body_box_data, DATA_HIT_BOX },
	{ "one_eared_rabbit_strike_hit_box", &one_eared_rabbit_strike_hit_box_data, DATA_HIT_BOX },
	{ "clown_on_ball_body_box", &clown_on_ball_body_box_data, DATA_HIT_BOX },
	{ "clown_on_ball_strike_box", &clown_on_ball_strike_box_data, DATA_HIT_BOX },
	{ "teacup_goon_body_box", &teacup_goon_body_box_data, DATA_HIT_BOX },
	{ "teacup_goon_leap_off_box", &teacup_goon_leap_off_box_data, DATA_HIT_BOX },
	{ "one_eared_rabbit_behaviour", &one_eared_rabbit_behaviour_data, DATA_ENEMY_BEHAVIOUR },
	{ "clown_on_ball_start_enemy_behaviour", &clown_on_ball_start_enemy_behaviour_data, DATA_ENEMY_BEHAVIOUR },
	{ "krustyland_child_limits_by_players", &krustyland_child_limits_by_players_data, DATA_U8 },
	{ "teacup_goon_ride_put_in_arms_child", &teacup_goon_ride_put_in_arms_child_data, DATA_CHILD_OBJECT },
	{ "teacup_goon_ride_end_child", &teacup_goon_ride_end_child_data, DATA_CHILD_OBJECT },
	{ "teacup_goon_ride_setup", &teacup_goon_ride_setup_data, DATA_OBJECT_SETUP },
	{ "teacup_goon_ride_arm_put_in_riders_child", &teacup_goon_ride_arm_put_in_riders_child_data, DATA_CHILD_OBJECT },
	{ "teacup_goon_piece_setup", &teacup_goon_piece_setup_data, DATA_OBJECT_SETUP },
	{ "teacup_goon_beaten_child", &teacup_goon_beaten_child_data, DATA_CHILD_OBJECT },
	{ "teacup_goon_attributes_by_health", &teacup_goon_attributes_by_health_data, DATA_U8 },
	{ "teacup_goon_setup", &teacup_goon_setup_data, DATA_OBJECT_SETUP },
	{ "one_eared_rabbit_setup", &one_eared_rabbit_setup_data, DATA_OBJECT_SETUP },
	{ "clown_ball_setup", &clown_ball_setup_data, DATA_OBJECT_SETUP },
	{ "clown_on_ball_setup", &clown_on_ball_setup_data, DATA_OBJECT_SETUP },
	{ "clown_on_ball_poses", &clown_on_ball_poses_data, DATA_CLOWN_POSE },
	{ "clown_on_ball_pause_waits_by_rank", &clown_on_ball_pause_waits_by_rank_data, DATA_U8 },
	{ "orbit_cosines", &orbit_cosines_data, DATA_U8 },
	{ "caged_gorilla_body_box", &caged_gorilla_body_box_data, DATA_HIT_BOX },
	{ "caged_gorilla_hit_box", &caged_gorilla_hit_box_data, DATA_HIT_BOX },
	{ "krustyland_bear_setup", &krustyland_bear_setup_data, DATA_OBJECT_SETUP },
	{ "caged_gorilla_setup", &caged_gorilla_setup_data, DATA_OBJECT_SETUP },
	{ "caged_gorilla_idle_animations", &caged_gorilla_idle_animations_data, DATA_U8 },
	{ "buzzing_chaser_setup", &buzzing_chaser_setup_data, DATA_OBJECT_SETUP },
	{ "bluebird_setup", &bluebird_setup_data, DATA_OBJECT_SETUP },
	{ "bluebird_entries", &bluebird_entries_data, DATA_BLUEBIRD_ENTRY },
	{ "bluebird_launches", &bluebird_launches_data, DATA_BLUEBIRD_LAUNCH },
	{ "random_pose_figure_setup", &random_pose_figure_setup_data, DATA_OBJECT_SETUP },
	{ "random_pose_figures", &random_pose_figures_data, DATA_RANDOM_POSE_FIGURE },
	{ "unused_homer_object_setup", &unused_homer_object_setup_data, DATA_OBJECT_SETUP },
	{ "cloud_devil_drop_bolt_child", &cloud_devil_drop_bolt_child_data, DATA_CHILD_OBJECT },
	{ "zombie_body_box", &zombie_body_box_data, DATA_HIT_BOX },
	{ "zombie_swipe_hit_box", &zombie_swipe_hit_box_data, DATA_HIT_BOX },
	{ "zombie_leap_fall_box", &zombie_leap_fall_box_data, DATA_HIT_BOX },
	{ "ghost_on_rope_body_box", &ghost_on_rope_body_box_data, DATA_HIT_BOX },
	{ "ghost_on_rope_drop_box", &ghost_on_rope_drop_box_data, DATA_HIT_BOX },
	{ "zombie_behaviour", &zombie_behaviour_data, DATA_ENEMY_BEHAVIOUR },
	{ "wandering_zombie_object_setup", &wandering_zombie_object_setup_data, DATA_OBJECT_SETUP },
	{ "wandering_zombie_moves", &wandering_zombie_moves_data, DATA_TIMED_MOVE },
	{ "zombie_object_setup", &zombie_object_setup_data, DATA_OBJECT_SETUP },
	{ "zombie_behaviours", &zombie_behaviours_data, DATA_BEHAVIOUR_CHOICE },
	{ "ghost_on_rope_object_setup", &ghost_on_rope_object_setup_data, DATA_OBJECT_SETUP },
	{ "ghost_on_rope_drop_starts", &ghost_on_rope_drop_starts_data, DATA_DROP_START },
	{ "rising_zombie_appearances", &rising_zombie_appearances_data, DATA_APPEARANCE },
	{ "rising_zombie_object_setup", &rising_zombie_object_setup_data, DATA_OBJECT_SETUP },
	{ "grabbing_zombie_behaviour", &grabbing_zombie_behaviour_data, DATA_ENEMY_BEHAVIOUR },
	{ "grabbing_zombie_object_setup", &grabbing_zombie_object_setup_data, DATA_OBJECT_SETUP },
	{ "grabbing_zombie_entrances", &grabbing_zombie_entrances_data, DATA_TIMED_SPOT },
	{ "grabbing_zombie_hold_animations", &grabbing_zombie_hold_animations_data, DATA_U8 },
	{ "lumberjack_body_box", &lumberjack_body_box_data, DATA_HIT_BOX },
	{ "lumberjack_axe_swing_box", &lumberjack_axe_swing_box_data, DATA_HIT_BOX },
	{ "gorilla_body_box", &gorilla_body_box_data, DATA_HIT_BOX },
	{ "gorilla_punch_hit_box", &gorilla_punch_hit_box_data, DATA_HIT_BOX },
	{ "gorilla_leap_box", &gorilla_leap_box_data, DATA_HIT_BOX },
	{ "lumberjack_behaviour", &lumberjack_behaviour_data, DATA_ENEMY_BEHAVIOUR },
	{ "gorilla_behaviour", &gorilla_behaviour_data, DATA_ENEMY_BEHAVIOUR },
	{ "lumberjack_object_setup", &lumberjack_object_setup_data, DATA_OBJECT_SETUP },
	{ "lumberjack_pause_loops_by_players", &lumberjack_pause_loops_by_players_data, DATA_U8 },
	{ "gorilla_object_setup", &gorilla_object_setup_data, DATA_OBJECT_SETUP },
	{ "gorilla_entrances", &gorilla_entrances_data, DATA_GORILLA_ENTRANCE },
	{ "gorilla_leap_speeds", &gorilla_leap_speeds_data, DATA_S16 },
	{ "knight_body_box", &knight_body_box_data, DATA_HIT_BOX },
	{ "knight_strike_hit_box", &knight_strike_hit_box_data, DATA_HIT_BOX },
	{ "knight_behaviour", &knight_behaviour_data, DATA_ENEMY_BEHAVIOUR },
	{ "knight_fall_child", &knight_fall_child_data, DATA_CHILD_OBJECT },
	{ "knight_object_setup", &knight_object_setup_data, DATA_OBJECT_SETUP },
	{ "knight_entrances", &knight_entrances_data, DATA_KNIGHT_ENTRANCE },
	{ "knight_entrance_styles", &knight_entrance_styles_data, DATA_KNIGHT_ENTRANCE_STYLE },
	{ "lightning_bolt_object_setup", &lightning_bolt_object_setup_data, DATA_OBJECT_SETUP },
	{ "cloud_devil_sweep_ways", &cloud_devil_sweep_ways_data, DATA_U8 },
	{ "cloud_devil_headings", &cloud_devil_headings_data, DATA_U8 },
	{ "cloud_devil_sweep_rates", &cloud_devil_sweep_rates_data, DATA_U8 },
	{ "cloud_devil_start_x", &cloud_devil_start_x_data, DATA_U16 },
	{ "cloud_devil_object_setup", &cloud_devil_object_setup_data, DATA_OBJECT_SETUP },
	{ "cloud_devil_hurt_shakes", &cloud_devil_hurt_shakes_data, DATA_U8 },
	{ "cloud_devil_bob_up", &cloud_devil_bob_up_data, DATA_S8 },
	{ "cloud_devil_bob_down", &cloud_devil_bob_down_data, DATA_S8 },
	{ "cloud_devil_shot_waits", &cloud_devil_shot_waits_data, DATA_U8 },
	{ "cloud_devil_slow_velocities", &cloud_devil_slow_velocities_data, DATA_VELOCITY },
	{ "cloud_devil_fast_velocities", &cloud_devil_fast_velocities_data, DATA_VELOCITY },
	{ "spark_shot_object_setup", &spark_shot_object_setup_data, DATA_OBJECT_SETUP },
	{ "belly_dancer_thrower_object_setup", &belly_dancer_thrower_object_setup_data, DATA_OBJECT_SETUP },
	{ "belly_dancer_thrower_throw_child", &belly_dancer_thrower_throw_child_data, DATA_CHILD_OBJECT },
	{ "walking_woman_in_apron_object_setup", &walking_woman_in_apron_object_setup_data, DATA_OBJECT_SETUP },
	{ "moe_object_setup", &moe_object_setup_data, DATA_OBJECT_SETUP },
	{ "belly_dancer_poses", &belly_dancer_poses_data, DATA_POSE },
	{ "belly_dancer_watcher_object_setup", &belly_dancer_watcher_object_setup_data, DATA_OBJECT_SETUP },
	{ "barney_bystander_object_setup", &barney_bystander_object_setup_data, DATA_OBJECT_SETUP },
	{ "barney_animations", &barney_animations_data, DATA_U8 },
	{ "woman_in_green_carrier_object_setup", &woman_in_green_carrier_object_setup_data, DATA_OBJECT_SETUP },
	{ "woman_in_green_carrier_pick_up_child", &woman_in_green_carrier_pick_up_child_data, DATA_CHILD_OBJECT },
	{ "bouncing_prop_bounce_off_edge_box", &bouncing_prop_bounce_off_edge_box_data, DATA_HIT_BOX },
	{ "bouncing_prop_bounce_start_box", &bouncing_prop_bounce_start_box_data, DATA_HIT_BOX },
	{ "bouncing_prop_object_setup", &bouncing_prop_object_setup_data, DATA_OBJECT_SETUP },
	{ "ninja_body_box", &ninja_body_box_data, DATA_HIT_BOX },
	{ "ninja_hop_strike_and_slash_hit_box", &ninja_hop_strike_and_slash_hit_box_data, DATA_HIT_BOX },
	{ "ninja_jump_attack_dive_box", &ninja_jump_attack_dive_box_data, DATA_HIT_BOX },
	{ "ninja_crouch_strike_hit_box", &ninja_crouch_strike_hit_box_data, DATA_HIT_BOX },
	{ "ninja_fighter_behaviour", &ninja_fighter_behaviour_data, DATA_ENEMY_BEHAVIOUR },
	{ "ninja_behaviour", &ninja_behaviour_data, DATA_ENEMY_BEHAVIOUR },
	{ "ninja_thrower_behaviour", &ninja_thrower_behaviour_data, DATA_ENEMY_BEHAVIOUR },
	{ "ninja_object_setup", &ninja_object_setup_data, DATA_OBJECT_SETUP },
	{ "ninja_entrance_steps", &ninja_entrance_steps_data, DATA_U8 },
	{ "ninja_split_child", &ninja_split_child_data, DATA_CHILD_OBJECT },
	{ "ninja_throw_release_child", &ninja_throw_release_child_data, DATA_CHILD_OBJECT },
	{ "ninja_star_object_setup", &ninja_star_object_setup_data, DATA_OBJECT_SETUP },
	{ "ninja_attack_delays_by_players", &ninja_attack_delays_by_players_data, DATA_U8 },
	{ "robot_scrap_throw_box", &robot_scrap_throw_box_data, DATA_HIT_BOX },
	{ "robot_piece_object_setup", &robot_piece_object_setup_data, DATA_OBJECT_SETUP },
	{ "robot_pieces", &robot_pieces_data, DATA_ROBOT_PIECE },
	{ "robot_body_box", &robot_body_box_data, DATA_HIT_BOX },
	{ "robot_punch_first_hit_box", &robot_punch_first_hit_box_data, DATA_HIT_BOX },
	{ "robot_punch_second_hit_box", &robot_punch_second_hit_box_data, DATA_HIT_BOX },
	{ "robot_behaviour", &robot_behaviour_data, DATA_ENEMY_BEHAVIOUR },
	{ "hit_spark_times", &hit_spark_times_data, DATA_U8 },
	{ "robot_spark_object_setup", &robot_spark_object_setup_data, DATA_OBJECT_SETUP },
	{ "robot_object_setup", &robot_object_setup_data, DATA_OBJECT_SETUP },
	{ "robot_advance_shock_sparks_by_frame", &robot_advance_shock_sparks_by_frame_data, LIST_CHILD_OBJECT },
	{ "robot_near_shock_sparks_by_frame", &robot_near_shock_sparks_by_frame_data, LIST_CHILD_OBJECT },
	{ "robot_far_shock_sparks_by_frame", &robot_far_shock_sparks_by_frame_data, LIST_CHILD_OBJECT },
	{ "robot_actions_after_hit", &robot_actions_after_hit_data, DATA_U8 },
	{ "robot_status_after_hit", &robot_status_after_hit_data, DATA_U8 },
	{ "robot_piece_children", &robot_piece_children_data, DATA_CHILD_OBJECT },
	{ "robot_launch_part_release_child", &robot_launch_part_release_child_data, DATA_CHILD_OBJECT },
	{ "robot_part_object_setup", &robot_part_object_setup_data, DATA_OBJECT_SETUP },
	{ "robot_part_zooms", &robot_part_zooms_data, DATA_U8 },
	{ "goon_lift_object_setup", &goon_lift_object_setup_data, DATA_OBJECT_SETUP },
	{ "goon_lift_part_child_1", &goon_lift_part_child_1_data, DATA_CHILD_OBJECT },
	{ "goon_lift_part_child_2", &goon_lift_part_child_2_data, DATA_CHILD_OBJECT },
	{ "goon_lift_goon_1", &goon_lift_goon_1_data, DATA_CHILD_OBJECT },
	{ "goon_lift_goon_2", &goon_lift_goon_2_data, DATA_CHILD_OBJECT },
	{ "goon_lift_part_object_setup", &goon_lift_part_object_setup_data, DATA_OBJECT_SETUP },
	{ "goon_lift_part_starts", &goon_lift_part_starts_data, DATA_GOON_LIFT_PART_START },
	{ "donut_body_box", &donut_body_box_data, DATA_HIT_BOX },
	{ "donut_roll_go_box", &donut_roll_go_box_data, DATA_HIT_BOX },
	{ "donut_behaviour", &donut_behaviour_data, DATA_ENEMY_BEHAVIOUR },
	{ "donut_object_setup", &donut_object_setup_data, DATA_OBJECT_SETUP },
	{ "walking_donut_entrances", &walking_donut_entrances_data, DATA_TIMED_STEP },
	{ "donut_throw_release_child", &donut_throw_release_child_data, DATA_CHILD_OBJECT },
	{ "donut_shot_object_setup", &donut_shot_object_setup_data, DATA_OBJECT_SETUP },
	{ "flying_saxophone_sweep_ways", &flying_saxophone_sweep_ways_data, DATA_U8 },
	{ "flying_saxophone_headings", &flying_saxophone_headings_data, DATA_U8 },
	{ "flying_saxophone_sweep_rates", &flying_saxophone_sweep_rates_data, DATA_U8 },
	{ "flying_saxophone_descent_slowdowns", &flying_saxophone_descent_slowdowns_data, DATA_U16 },
	{ "flying_saxophone_descent_y_speeds", &flying_saxophone_descent_y_speeds_data, DATA_S16 },
	{ "flying_saxophone_object_setup", &flying_saxophone_object_setup_data, DATA_OBJECT_SETUP },
	{ "flying_saxophone_volley_shots", &flying_saxophone_volley_shots_data, LIST_CHILD_OBJECT },
	{ "flying_saxophone_single_shots", &flying_saxophone_single_shots_data, LIST_CHILD_OBJECT },
	{ "flying_saxophone_hurt_shakes", &flying_saxophone_hurt_shakes_data, DATA_U8 },
	{ "flying_saxophone_bob_up", &flying_saxophone_bob_up_data, DATA_S8 },
	{ "flying_saxophone_bob_down", &flying_saxophone_bob_down_data, DATA_S8 },
	{ "flying_saxophone_shot_waits", &flying_saxophone_shot_waits_data, DATA_U8 },
	{ "flying_saxophone_velocities", &flying_saxophone_velocities_data, DATA_VELOCITY },
	{ "flying_saxophone_shot_object_setup", &flying_saxophone_shot_object_setup_data, DATA_OBJECT_SETUP },
	{ "flying_saxophone_shot_animations", &flying_saxophone_shot_animations_data, DATA_U8 },
	{ "flying_saxophone_shot_speeds", &flying_saxophone_shot_speeds_data, DATA_S16 },
	{ "unused_debug_tile_places", &unused_debug_tile_places_data, DATA_U16 },
	{ "dreamland_boss_body_box", &dreamland_boss_body_box_data, DATA_HIT_BOX },
	{ "dreamland_boss_attack_box", &dreamland_boss_attack_box_data, DATA_HIT_BOX },
	{ "dreamland_boss_defeat_burst_box", &dreamland_boss_defeat_burst_box_data, DATA_HIT_BOX },
	{ "boss_ball_land_box", &boss_ball_land_box_data, DATA_HIT_BOX },
	{ "dreamland_boss_next_states", &dreamland_boss_next_states_data, DATA_U8 },
	{ "dreamland_boss_states_after", &dreamland_boss_states_after_data, DATA_U8 },
	{ "dreamland_boss_vitality_level_rows", &dreamland_boss_vitality_level_rows_data, LIST_U8 },
	{ "dreamland_boss_object_setup", &dreamland_boss_object_setup_data, DATA_OBJECT_SETUP },
	{ "dreamland_boss_chase_leg_times", &dreamland_boss_chase_leg_times_data, DATA_U8 },
	{ "dreamland_boss_second_change_flash_child", &dreamland_boss_second_change_flash_child_data, DATA_CHILD_OBJECT },
	{ "dreamland_boss_bounce_animations", &dreamland_boss_bounce_animations_data, DATA_U8 },
	{ "dreamland_boss_pose_times", &dreamland_boss_pose_times_data, DATA_S8 },
	{ "dreamland_boss_pose_animations", &dreamland_boss_pose_animations_data, DATA_U8 },
	{ "dreamland_boss_leap_speeds", &dreamland_boss_leap_speeds_data, DATA_U8 },
	{ "dreamland_boss_leap_heights", &dreamland_boss_leap_heights_data, DATA_U8 },
	{ "dreamland_boss_spit_ball_child", &dreamland_boss_spit_ball_child_data, DATA_CHILD_OBJECT },
	{ "dreamland_boss_repeat_animations", &dreamland_boss_repeat_animations_data, DATA_U8 },
	{ "dreamland_boss_put_out_chain_child", &dreamland_boss_put_out_chain_child_data, DATA_CHILD_OBJECT },
	{ "dreamland_boss_approach_times", &dreamland_boss_approach_times_data, DATA_U8 },
	{ "dreamland_boss_released_objects", &dreamland_boss_released_objects_data, LIST_CHILD_OBJECT },
	{ "dreamland_boss_launches", &dreamland_boss_launches_data, DATA_LAUNCH },
	{ "boss_ball_object_setup", &boss_ball_object_setup_data, DATA_OBJECT_SETUP },
	{ "boss_ball_fly_out_child", &boss_ball_fly_out_child_data, DATA_CHILD_OBJECT },
	{ "boss_ball_trail_object_setup", &boss_ball_trail_object_setup_data, DATA_OBJECT_SETUP },
	{ "dreamland_boss_shadow_object_setup", &dreamland_boss_shadow_object_setup_data, DATA_OBJECT_SETUP },
	{ "chain_holder_put_out_chain_child", &chain_holder_put_out_chain_child_data, DATA_CHILD_OBJECT },
	{ "chain_holder_object_setup", &chain_holder_object_setup_data, DATA_OBJECT_SETUP },
	{ "dreamland_boss_chain_object_setup", &dreamland_boss_chain_object_setup_data, DATA_OBJECT_SETUP },
	{ "dreamland_boss_chain_link_parameters", &dreamland_boss_chain_link_parameters_data, DATA_U8 },
	{ "dreamland_boss_chain_links", &dreamland_boss_chain_links_data, DATA_CHAIN_LINK },
	{ "dreamland_boss_chain_head_object_setup", &dreamland_boss_chain_head_object_setup_data, DATA_OBJECT_SETUP },
	{ "dreamland_boss_lash_choices", &dreamland_boss_lash_choices_data, DATA_U8 },
	{ "dreamland_boss_lash_paths", &dreamland_boss_lash_paths_data, DATA_PATH_START },
	{ "dreamland_boss_lash_sound_times", &dreamland_boss_lash_sound_times_data, DATA_U8 },
	{ "dreamland_boss_first_swing_path", &dreamland_boss_first_swing_path_data, DATA_PATH_STEP },
	{ "dreamland_boss_beaten_path", &dreamland_boss_beaten_path_data, DATA_PATH_STEP },
	{ "dreamland_boss_sines", &dreamland_boss_sines_data, DATA_U8 },
	{ "kid_in_sunglasses_setup", &kid_in_sunglasses_setup_data, DATA_OBJECT_SETUP },
	{ "car_doors_setup", &car_doors_setup_data, DATA_OBJECT_SETUP },
	{ "door_spawn_lists", &door_spawn_lists_data, LIST_LET_OUT },
	{ "door_glass_setup", &door_glass_setup_data, DATA_OBJECT_SETUP },
	{ "door_glass_openings", &door_glass_openings_data, DATA_DOOR_OPENING },
	{ "door_glass_enemy_lists", &door_glass_enemy_lists_data, LIST_LET_OUT },
	{ "door_shop_setup", &door_shop_setup_data, DATA_OBJECT_SETUP },
	{ "door_shop_openings", &door_shop_openings_data, DATA_DOOR_OPENING },
	{ "door_shop_enemy_lists", &door_shop_enemy_lists_data, LIST_LET_OUT },
	{ "door_street_setup", &door_street_setup_data, DATA_OBJECT_SETUP },
	{ "door_street_openings", &door_street_openings_data, DATA_DOOR_OPENING },
	{ "door_street_enemy_lists", &door_street_enemy_lists_data, LIST_LET_OUT },
	{ "team_move_attack_states", &team_move_attack_states_data, DATA_U8 },
	{ "carry_offsets_picking_up", &carry_offsets_picking_up_data, DATA_CARRIED_OFFSET },
	{ "player_combo_next_moves", &player_combo_next_moves_data, DATA_U8 },
	{ "player_combo_moves", &player_combo_moves_data, DATA_PLAYER_MOVE },
	{ "player_jump_attack_settings", &player_jump_attack_settings_data, DATA_U16 },
	{ "carry_offsets_throwing", &carry_offsets_throwing_data, DATA_CARRIED_OFFSET },
	{ "throw_release_offsets", &throw_release_offsets_data, DATA_CARRIED_OFFSET },
	{ "hit_spark_height", &hit_spark_height_data, DATA_U8 },
	{ "hit_spark_height_in_air", &hit_spark_height_in_air_data, DATA_U8 },
	{ "team_move_animation_offsets", &team_move_animation_offsets_data, DATA_S8 },
	{ "carry_offsets_still", &carry_offsets_still_data, DATA_XZ_OFFSET },
	{ "carry_offsets_walking", &carry_offsets_walking_data, DATA_XZ_OFFSET },
	{ "pickup_vitality", &pickup_vitality_data, DATA_U8 },
	{ "team_moves", &team_moves_data, DATA_TEAM_MOVE },
	{ "player_walk_velocities", &player_walk_velocities_data, DATA_VELOCITY },
	{ "team_attack_move_velocities", &team_attack_move_velocities_data, DATA_VELOCITY },
	{ "player_attack_boxes", &player_attack_boxes_data, DATA_ATTACK_BOX },
	{ "team_move_box_widths", &team_move_box_widths_data, DATA_U8 },
	{ "stage_8_boss_state_starts", &stage_8_boss_state_starts_data, DATA_STATE_START },
	{ "stage_8_boss_speak_child", &stage_8_boss_speak_child_data, DATA_CHILD_OBJECT },
	{ "stage_8_boss_throw_child_1", &stage_8_boss_throw_child_1_data, DATA_CHILD_OBJECT },
	{ "stage_8_boss_throw_child_2", &stage_8_boss_throw_child_2_data, DATA_CHILD_OBJECT },
	{ "stage_8_boss_throw_child_3", &stage_8_boss_throw_child_3_data, DATA_CHILD_OBJECT },
	{ "stage_8_boss_box", &stage_8_boss_box_data, DATA_BOSS_BOX },
	{ "stage_8_boss_wind_up_box", &stage_8_boss_wind_up_box_data, DATA_BOSS_BOX },
	{ "stage_8_boss_stop_throwing_chances_by_players", &stage_8_boss_stop_throwing_chances_by_players_data, DATA_S8 },
	{ "stage_8_boss_bombs_by_players", &stage_8_boss_bombs_by_players_data, DATA_U8 },
	{ "stage_8_boss_run_speeds_by_players", &stage_8_boss_run_speeds_by_players_data, DATA_U8 },
	{ "stage_8_boss_invulnerable_times_by_players", &stage_8_boss_invulnerable_times_by_players_data, DATA_U8 },
	{ "stage_8_boss_run_skip_attack_chances_by_players", &stage_8_boss_run_skip_attack_chances_by_players_data, DATA_U8 },
	{ "stage_8_boss_beaten_healths_by_players", &stage_8_boss_beaten_healths_by_players_data, DATA_U8 },
	{ "stage_8_boss_retreat_speeds_by_players", &stage_8_boss_retreat_speeds_by_players_data, DATA_U8 },
	{ "stage_8_boss_walk_speeds_by_players", &stage_8_boss_walk_speeds_by_players_data, DATA_U8 },
	{ "stage_8_boss_jump_speeds_by_players", &stage_8_boss_jump_speeds_by_players_data, DATA_U8 },
	{ "stage_8_boss_dash_speeds_by_players", &stage_8_boss_dash_speeds_by_players_data, DATA_U8 },
	{ "stage_8_boss_jump_bomb_player_limits", &stage_8_boss_jump_bomb_player_limits_data, DATA_S8 },
	{ "stage_8_boss_bomb_blast_box", &stage_8_boss_bomb_blast_box_data, DATA_BOSS_BOX },
	{ "burns_robot_volleys_by_players", &burns_robot_volleys_by_players_data, DATA_U8 },
	{ "burns_robot_shot_y_speeds", &burns_robot_shot_y_speeds_data, DATA_S16 },
	{ "burns_robot_healths", &burns_robot_healths_data, DATA_U8 },
	{ "burns_robot_beaten_healths", &burns_robot_beaten_healths_data, LIST_U8 },
	{ "burns_robot_second_attack_chances_by_players", &burns_robot_second_attack_chances_by_players_data, DATA_U8 },
	{ "burns_robot_shot_times", &burns_robot_shot_times_data, DATA_S16 },
	{ "burns_robot_held_part_times", &burns_robot_held_part_times_data, DATA_S16 },
	{ "burns_robot_quick_attack_chances", &burns_robot_quick_attack_chances_data, LIST_U8 },
	{ "burns_robot_animations", &burns_robot_animations_data, DATA_STORY_KIND_OPERANDS },
	{ "burns_robot_hit_boxes", &burns_robot_hit_boxes_data, LIST_HIT_BOX },
	{ "burns_robot_walk_speeds", &burns_robot_walk_speeds_data, LIST_U8 },
	{ "burns_robot_part_records", &burns_robot_part_records_data, DATA_PART },
	{ "zoom_steps", &zoom_steps_data, DATA_U16 },
	{ "scripted_object_scripts", &scripted_object_scripts_data, LIST_U8 },
	{ "football_player_child", &football_player_child_data, DATA_CHILD_OBJECT },
	{ "football_player_box", &football_player_box_data, DATA_BOSS_BOX },
	{ "football_player_attack_delays_by_players", &football_player_attack_delays_by_players_data, DATA_U8 },
	{ "football_player_speed_ranges_by_rank", &football_player_speed_ranges_by_rank_data, DATA_S8 },
	{ "football_player_beaten_vitality", &football_player_beaten_vitality_data, DATA_U8 },
	{ "football_player_gauge_healths", &football_player_gauge_healths_data, DATA_U8 },
	{ "football_player_throw_child", &football_player_throw_child_data, DATA_CHILD_OBJECT },
	{ "football_player_charge_child", &football_player_charge_child_data, DATA_CHILD_OBJECT },
	{ "football_box", &football_box_data, DATA_BOSS_BOX },
	{ "football_line_piece_box", &football_line_piece_box_data, DATA_BOSS_BOX },
	{ "football_player_line_pieces", &football_player_line_pieces_data, DATA_LINE_PIECE },
	{ "football_line_piece_child", &football_line_piece_child_data, DATA_CHILD_OBJECT },
	{ "bear_start_child_1", &bear_start_child_1_data, DATA_CHILD_OBJECT },
	{ "bear_start_child_2", &bear_start_child_2_data, DATA_CHILD_OBJECT },
	{ "bear_start_child_3", &bear_start_child_3_data, DATA_CHILD_OBJECT },
	{ "bear_part_offsets", &bear_part_offsets_data, DATA_CAGE_PART_OFFSET },
	{ "bear_box", &bear_box_data, DATA_BOSS_BOX },
	{ "bear_boulder_child_1", &bear_boulder_child_1_data, DATA_CHILD_OBJECT },
	{ "bear_boulder_child_2", &bear_boulder_child_2_data, DATA_CHILD_OBJECT },
	{ "bear_attack_delays_by_players", &bear_attack_delays_by_players_data, DATA_U8 },
	{ "bear_beaten_vitality", &bear_beaten_vitality_data, DATA_U8 },
	{ "bear_gauge_healths", &bear_gauge_healths_data, DATA_U8 },
	{ "bear_walk_speeds", &bear_walk_speeds_data, DATA_U8 },
	{ "bear_charge_speeds_by_rank", &bear_charge_speeds_by_rank_data, DATA_U16 },
	{ "bear_charge_box", &bear_charge_box_data, DATA_BOSS_BOX },
	{ "bear_change_child", &bear_change_child_data, DATA_CHILD_OBJECT },
	{ "bear_part_flights", &bear_part_flights_data, DATA_PART_FLIGHT },
	{ "stage_3_boss_child", &stage_3_boss_child_data, DATA_CHILD_OBJECT },
	{ "stage_3_boss_arrive_child", &stage_3_boss_arrive_child_data, DATA_CHILD_OBJECT },
	{ "stage_3_boss_box", &stage_3_boss_box_data, DATA_BOSS_BOX },
	{ "stage_3_boss_attack_box", &stage_3_boss_attack_box_data, DATA_BOSS_BOX },
	{ "stage_3_bosses_joined_box", &stage_3_bosses_joined_box_data, DATA_BOSS_BOX },
	{ "stage_3_boss_strike_box", &stage_3_boss_strike_box_data, DATA_BOSS_BOX },
	{ "stage_3_boss_slow_attack_chances_by_players", &stage_3_boss_slow_attack_chances_by_players_data, DATA_U8 },
	{ "stage_3_boss_follow_up_chances_by_players", &stage_3_boss_follow_up_chances_by_players_data, DATA_U8 },
	{ "stage_3_boss_beaten_vitality", &stage_3_boss_beaten_vitality_data, DATA_U8 },
	{ "stage_3_boss_walk_speeds_1", &stage_3_boss_walk_speeds_1_data, DATA_U8 },
	{ "stage_3_boss_walk_speeds_2", &stage_3_boss_walk_speeds_2_data, DATA_U8 },
	{ "marge_cloud_state_starts", &marge_cloud_state_starts_data, DATA_STATE_START },
	{ "marge_cloud_box", &marge_cloud_box_data, DATA_BOSS_BOX },
	{ "marge_cloud_attack_box", &marge_cloud_attack_box_data, DATA_BOSS_BOX },
	{ "marge_cloud_beaten_vitality", &marge_cloud_beaten_vitality_data, DATA_U8 },
	{ "player_line_up_orders", &player_line_up_orders_data, DATA_U8 },
	{ "story_player_place_offsets", &story_player_place_offsets_data, DATA_STORY_PLAYER_OFFSET },
	{ "story_scripts", &story_scripts_data, LIST_U8 },
	{ "player_overhead_heights", &player_overhead_heights_data, DATA_S8 },
	{ "player_throw_heights", &player_throw_heights_data, DATA_S8 },
	{ "player_balloon_animations", &player_balloon_animations_data, DATA_U8 },
	{ "pair_balloon_players", &pair_balloon_players_data, DATA_U8 },
	{ "player_state_classes", &player_state_classes_data, DATA_S8 },
	{ "story_scene_settings", &story_scene_settings_data, DATA_U8 },
	{ "attract_opening_picture", &attract_opening_picture_data, DATA_ATTRACT_PICTURE },
	{ "attract_bart_scene_picture", &attract_bart_scene_picture_data, DATA_ATTRACT_PICTURE },
	{ "attract_homer_scene_picture", &attract_homer_scene_picture_data, DATA_ATTRACT_PICTURE },
	{ "attract_lisa_scene_picture_1", &attract_lisa_scene_picture_1_data, DATA_ATTRACT_PICTURE },
	{ "attract_lisa_scene_picture_2", &attract_lisa_scene_picture_2_data, DATA_ATTRACT_PICTURE },
	{ "attract_marge_scene_picture_2", &attract_marge_scene_picture_2_data, DATA_ATTRACT_PICTURE },
	{ "attract_marge_scene_picture_1", &attract_marge_scene_picture_1_data, DATA_ATTRACT_PICTURE },
	{ "attract_marge_scene_moving_picture", &attract_marge_scene_moving_picture_data, DATA_ATTRACT_PICTURE },
	{ "attract_leap_picture_2", &attract_leap_picture_2_data, DATA_ATTRACT_PICTURE },
	{ "attract_marge_scene_picture_3", &attract_marge_scene_picture_3_data, DATA_ATTRACT_PICTURE },
	{ "attract_marge_scene_picture_4", &attract_marge_scene_picture_4_data, DATA_ATTRACT_PICTURE },
	{ "attract_leap_picture_1", &attract_leap_picture_1_data, DATA_ATTRACT_PICTURE },
	{ "attract_leap_picture_3", &attract_leap_picture_3_data, DATA_ATTRACT_PICTURE },
	{ "attract_bart_profile_pictures", &attract_bart_profile_pictures_data, DATA_ATTRACT_PICTURE },
	{ "attract_homer_profile_pictures", &attract_homer_profile_pictures_data, DATA_ATTRACT_PICTURE },
	{ "attract_lisa_profile_pictures", &attract_lisa_profile_pictures_data, DATA_ATTRACT_PICTURE },
	{ "attract_marge_profile_pictures", &attract_marge_profile_pictures_data, DATA_ATTRACT_PICTURE },
	{ "attract_maggie_profile_pictures", &attract_maggie_profile_pictures_data, DATA_ATTRACT_PICTURE },
	{ "profile_moves", &profile_moves_data, LIST_PROFILE_MOVE },
	{ "profile_texts", &profile_texts_data, LIST_U8 },
	{ "gauge_player_records", &gauge_player_records_data, LIST_GAUGE_PLAYER },
	{ "gauge_step_tiles", &gauge_step_tiles_data, DATA_GAUGE_STEP },
	{ "gauge_player_columns", &gauge_player_columns_data, DATA_GAUGE_COLUMN },
	{ "gauge_pictures", &gauge_pictures_data, LIST_U8 },
	{ "continue_digit_pictures", &continue_digit_pictures_data, LIST_U8 },
	{ "continue_count_blank_picture", &continue_count_blank_picture_data, DATA_U8 },
	{ "continue_picture", &continue_picture_data, DATA_U8 },
	{ "game_over_picture", &game_over_picture_data, DATA_U8 },
	{ "credit_picture", &credit_picture_data, DATA_U8 },
	{ "big_digits", &big_digits_data, DATA_BIG_DIGIT },
	{ "rank_base", &rank_base_data, DATA_U8 },
	{ "rank_by_players", &rank_by_players_data, DATA_U8 },
	{ "rank_by_scene", &rank_by_scene_data, DATA_U8 },
	{ "rank_step_times", &rank_step_times_data, DATA_U16 },
	{ "palette_sets_0_1", &palette_sets_0_1_data, DATA_U16 },
	{ "palette_sets_0_2", &palette_sets_0_2_data, DATA_U16 },
	{ "palette_sets_0_0", &palette_sets_0_0_data, DATA_U16 },
	{ "palette_sets_0_3", &palette_sets_0_3_data, DATA_U16 },
	{ "palette_effects", &palette_effects_data, LIST_PALETTE_EFFECT },
	{ "test_menu_cursor_steps", &test_menu_cursor_steps_data, DATA_S8 },
	{ "test_mode_hex_digit_tiles", &test_mode_hex_digit_tiles_data, DATA_U8 },
	{ "test_mode_texts", &test_mode_texts_data, LIST_U8 },
	{ "test_mode_words", &test_mode_words_data, LIST_U8 },
	{ "test_text_player", &test_text_player_data, DATA_U8 },
	{ "test_text_coin", &test_text_coin_data, DATA_U8 },
	{ "test_text_credit", &test_text_credit_data, DATA_U8 },
	{ "test_text_normal", &test_text_normal_data, DATA_U8 },
	{ "test_text_monaural", &test_text_monaural_data, DATA_U8 },
	{ "test_text_stereo", &test_text_stereo_data, DATA_U8 },
	{ "test_text_factory_setting", &test_text_factory_setting_data, DATA_U8 },
	{ "test_text_upside_down", &test_text_upside_down_data, DATA_U8 },
	{ "test_text_on", &test_text_on_data, DATA_U8 },
	{ "test_text_off", &test_text_off_data, DATA_U8 },
	{ "test_mode_palettes", &test_mode_palettes_data, DATA_TEST_PALETTE },
	{ "portrait_records", &portrait_records_data, LIST_PORTRAIT_RECORD },
	{ "portrait_areas", &portrait_areas_data, DATA_PORTRAIT_AREA },
	{ "default_high_scores", &default_high_scores_data, DATA_U8 },
	{ "coinages", &coinages_data, DATA_U8 },
	{ "hex_digit_tiles", &hex_digit_tiles_data, DATA_U8 },
	{ "score_additions", &score_additions_data, DATA_SCORE_ADDITION },
	{ "hurt_effect_rows", &hurt_effect_rows_data, LIST_U16 },
	{ "step_sprite_priorities", &step_sprite_priorities_data, DATA_U8 },
	{ "shadow_sprites", &shadow_sprites_data, DATA_SHADOW_SPRITE },
	{ "animation_sets", &animation_sets_data, LIST_LIST_ANIMATION_FRAME },
	{ "animation_sets_high", &animation_sets_high_data, LIST_LIST_ANIMATION_FRAME },
	{ "demos", &demos_data, LIST_DEMO },
	{ "player_records", &player_records_data, LIST_PLAYER },
	{ "step_scenes", &step_scenes_data, DATA_U8 },
	{ "stage_music_lists", &stage_music_lists_data, LIST_U16 },
	{ "resumed_stage_music_lists", &resumed_stage_music_lists_data, LIST_U16 },
	{ "fade_ranges", &fade_ranges_data, DATA_FADE_RANGE },
	{ "palette_clears", &palette_clears_data, DATA_PALETTE_CLEAR },
	{ "palette_sets", &palette_sets_data, LIST_PALETTE_LOAD },
	{ "palette_sets_high", &palette_sets_high_data, LIST_PALETTE_LOAD },
	{ "layer_maps", &layer_maps_data, LIST_LAYER_MAP },
	{ "block_scenes_a", &block_scenes_a_data, LIST_BLOCK_AREA },
	{ "block_scenes_b", &block_scenes_b_data, LIST_BLOCK_AREA },
	{ "block_scenes_a_high", &block_scenes_a_high_data, LIST_BLOCK_AREA },
	{ "block_scenes_b_high", &block_scenes_b_high_data, LIST_BLOCK_AREA },
	{ "layer_modes", &layer_modes_data, LIST_LAYER_MODE },
	{ "layer_modes_high", &layer_modes_high_data, LIST_LAYER_MODE },
	{ "tile_pictures", &tile_pictures_data, LIST_TILE_PICTURE_PLACE },
	{ "spawn_list_places", &spawn_list_places_data, LIST_LIST_SPAWN },
	{ "enemy_speeds_by_rank", &enemy_speeds_by_rank_data, DATA_U8 },
	{ "object_list_sizes", &object_list_sizes_data, DATA_U8 },
	{ "object_lists", &object_lists_data, DATA_U16 },
	{ "enemy_limits_by_difficulty", &enemy_limits_by_difficulty_data, DATA_U8 },
	{ "extra_enemies_by_scene", &extra_enemies_by_scene_data, DATA_U8 },
	{ "cemetery_enemy_limits_by_players", &cemetery_enemy_limits_by_players_data, DATA_U8 },
	{ "attackers_per_player", &attackers_per_player_data, DATA_U8 },
	{ "sines", &sines_data, DATA_U8 },
	{ "walk_sines", &walk_sines_data, DATA_U8 },
	{ "arctangents", &arctangents_data, DATA_U8 },
	{ "climb_speeds", &climb_speeds_data, DATA_U8 },
	{ "goon_behaviour", &goon_behaviour_data, DATA_ENEMY_BEHAVIOUR },
	{ "goon_setup", &goon_setup_data, DATA_OBJECT_SETUP },
	{ "beaten_enemy_effect_setup", &beaten_enemy_effect_setup_data, DATA_OBJECT_SETUP },
	{ "beaten_enemy_effect_child", &beaten_enemy_effect_child_data, DATA_CHILD_OBJECT },
	{ "hit_animations", &hit_animations_data, DATA_U8 },
	{ "block_tile_flags", &block_tile_flags_data, DATA_U8 },
	{ "stage_8_end_crowd_records", &stage_8_end_crowd_records_data, DATA_STAGE_8_END_CROWD_RECORD },
	{ "vital_bonus_box_tiles", &vital_bonus_box_tiles_data, DATA_U8 },
	{ "bonus_time_box_rows", &bonus_time_box_rows_data, DATA_U8 },
	{ "bonus_time_box_tiles", &bonus_time_box_tiles_data, DATA_U8 },
	{ "bonus_time_text", &bonus_time_text_data, DATA_U8 },
	{ "stage_7_boss_guard_chances_by_players", &stage_7_boss_guard_chances_by_players_data, DATA_U8 },
	{ "released_item_records", &released_item_records_data, DATA_RELEASED_ITEM_RECORD },
	{ "released_item_pickup_parameters", &released_item_pickup_parameters_data, DATA_U8 },
	{ "hidden_item_uses_sparks", &hidden_item_uses_sparks_data, DATA_U8 },
	{ "scenery_item_object_setup", &scenery_item_object_setup_data, DATA_OBJECT_SETUP },
	{ "hidden_item_released_child", &hidden_item_released_child_data, DATA_CHILD_OBJECT },
	{ "scenery_dropper_popped_foods", &scenery_dropper_popped_foods_data, DATA_CHILD_OBJECT },
	{ "scenery_dropper_released_obstacle", &scenery_dropper_released_obstacle_data, DATA_CHILD_OBJECT },
	{ "popped_food_object_setup", &popped_food_object_setup_data, DATA_OBJECT_SETUP },
	{ "popped_food_animations", &popped_food_animations_data, DATA_U8 },
	{ "bomb_setup", &bomb_setup_data, DATA_OBJECT_SETUP },
	{ "bomb_explosion_box", &bomb_explosion_box_data, DATA_HIT_BOX },
	{ "bomb_blast_box", &bomb_blast_box_data, DATA_HIT_BOX },
	{ "food_rock_object_setup", &food_rock_object_setup_data, DATA_OBJECT_SETUP },
	{ "food_rock_thrown_box", &food_rock_thrown_box_data, DATA_HIT_BOX },
	{ "food_rock_released_food", &food_rock_released_food_data, DATA_CHILD_OBJECT },
	{ "tossed_obstacle_food_child_object", &tossed_obstacle_food_child_object_data, DATA_CHILD_OBJECT },
	{ "platform_scenery_launch_child_object", &platform_scenery_launch_child_object_data, DATA_CHILD_OBJECT },
	{ "food_set_hit_kind_box", &food_set_hit_kind_box_data, DATA_HIT_BOX },
	{ "stage_8_boss_defeat_blast_child_object", &stage_8_boss_defeat_blast_child_object_data, DATA_CHILD_OBJECT },
	{ "stage_8_boss_defeat_blast_child_object_2", &stage_8_boss_defeat_blast_child_object_2_data, DATA_CHILD_OBJECT },
	{ "food_jump_out_start_table", &food_jump_out_start_table_data, DATA_S16 },
	{ "timed_throwable_fall_box", &timed_throwable_fall_box_data, DATA_HIT_BOX },
};

const size_t game_table_count = sizeof(game_tables) / sizeof(game_tables[0]);

/* the tables that a rule takes from another version's data (game/rules.h) */
const game_rule_table game_rule_tables[] =
{
	{ "animation_sets", offsetof(struct game_rules, choose_character), offsetof(struct game_rules, choose_character), 1 },
	{ "animation_sets_high", offsetof(struct game_rules, choose_character), offsetof(struct game_rules, choose_character), 1 },
	{ "big_digits", offsetof(struct game_rules, choose_character), offsetof(struct game_rules, choose_character), 1 },
	{ "demos", offsetof(struct game_rules, choose_character), offsetof(struct game_rules, choose_character), 1 },
	{ "game_texts", offsetof(struct game_rules, choose_character), offsetof(struct game_rules, choose_character), 1 },
	{ "gauge_pictures", offsetof(struct game_rules, choose_character), offsetof(struct game_rules, choose_character), 1 },
	{ "name_entry_pictures", offsetof(struct game_rules, choose_character), offsetof(struct game_rules, choose_character), 1 },
	{ "palette_effects", offsetof(struct game_rules, choose_character), offsetof(struct game_rules, choose_character), 1 },
	{ "palette_sets", offsetof(struct game_rules, choose_character), offsetof(struct game_rules, choose_character), 1 },
	{ "palette_sets_high", offsetof(struct game_rules, choose_character), offsetof(struct game_rules, choose_character), 1 },
	{ "player_throw_heights", offsetof(struct game_rules, later_fixes), offsetof(struct game_rules, later_fixes), 1 },
	{ "screen_shake_steps", offsetof(struct game_rules, later_fixes), offsetof(struct game_rules, later_fixes), 1 },
	{ "story_scene_settings", offsetof(struct game_rules, later_fixes), offsetof(struct game_rules, later_fixes), 1 },
	{ "football_player_attack_delays_by_players", offsetof(struct game_rules, boss_balance), offsetof(struct game_rules, boss_balance), 2 },
	{ "football_player_beaten_vitality", offsetof(struct game_rules, boss_balance), offsetof(struct game_rules, boss_balance), 2 },
	{ "football_player_gauge_healths", offsetof(struct game_rules, boss_balance), offsetof(struct game_rules, boss_balance), 2 },
	{ "krusty_balloon_hit_boxes", offsetof(struct game_rules, boss_balance), offsetof(struct game_rules, boss_balance), 2 },
	{ "krusty_balloon_hit_limits_by_players", offsetof(struct game_rules, boss_balance), offsetof(struct game_rules, boss_balance), 2 },
	{ "stage_3_boss_beaten_vitality", offsetof(struct game_rules, boss_balance), offsetof(struct game_rules, boss_balance), 2 },
	{ "stage_3_boss_follow_up_chances_by_players", offsetof(struct game_rules, boss_balance), offsetof(struct game_rules, boss_balance), 2 },
	{ "stage_3_boss_slow_attack_chances_by_players", offsetof(struct game_rules, boss_balance), offsetof(struct game_rules, boss_balance), 2 },
	{ "stage_7_boss_hit_boxes", offsetof(struct game_rules, boss_balance), offsetof(struct game_rules, boss_balance), 2 },
	{ "stage_7_boss_quick_attack_chances_by_players", offsetof(struct game_rules, boss_balance), offsetof(struct game_rules, boss_balance), 2 },
	{ "stage_8_boss_invulnerable_times_by_players", offsetof(struct game_rules, boss_balance), offsetof(struct game_rules, boss_balance), 2 },
	{ "stage_8_boss_run_skip_attack_chances_by_players", offsetof(struct game_rules, boss_balance), offsetof(struct game_rules, boss_balance), 2 },
	{ "burns_robot_held_part_times", offsetof(struct game_rules, boss_balance), offsetof(struct game_rules, boss_balance), 2 },
	{ "burns_robot_quick_attack_chances", offsetof(struct game_rules, boss_balance), offsetof(struct game_rules, boss_balance), 2 },
	{ "burns_robot_hit_boxes", offsetof(struct game_rules, boss_balance), offsetof(struct game_rules, boss_balance), 2 },
	{ "boss_ball_land_box", offsetof(struct game_rules, boss_balance), offsetof(struct game_rules, boss_balance), 2 },
	{ "dreamland_boss_vitality_level_rows", offsetof(struct game_rules, boss_balance), offsetof(struct game_rules, boss_balance), 2 },
	{ "dreamland_boss_leap_heights", offsetof(struct game_rules, boss_balance), offsetof(struct game_rules, boss_balance), 2 },
	{ "boss_ball_object_setup", offsetof(struct game_rules, boss_balance), offsetof(struct game_rules, boss_balance), 2 },
	{ "boss_ball_trail_object_setup", offsetof(struct game_rules, boss_balance), offsetof(struct game_rules, boss_balance), 2 },
	{ "dreamland_boss_shadow_object_setup", offsetof(struct game_rules, boss_balance), offsetof(struct game_rules, boss_balance), 2 },
	{ "wrestler_guard_chances_by_players", offsetof(struct game_rules, boss_balance), offsetof(struct game_rules, boss_balance), 2 },
	{ "wrestler_jump_chances_by_rank", offsetof(struct game_rules, boss_balance), offsetof(struct game_rules, boss_balance), 2 },
	{ "wrestler_quick_attack_chances_by_players", offsetof(struct game_rules, boss_balance), offsetof(struct game_rules, boss_balance), 2 },
	{ "wrestler_speeds_by_rank", offsetof(struct game_rules, boss_balance), offsetof(struct game_rules, boss_balance), 2 },
	{ "stage_7_boss_guard_chances_by_players", offsetof(struct game_rules, open_bosses), offsetof(struct game_rules, open_bosses), 2 },
	{ "animation_sets", offsetof(struct game_rules, enemy_balance), offsetof(struct game_rules, enemy_balance), 2 },
	{ "animation_sets_high", offsetof(struct game_rules, enemy_balance), offsetof(struct game_rules, enemy_balance), 2 },
	{ "goon_behaviour", offsetof(struct game_rules, enemy_balance), offsetof(struct game_rules, enemy_balance), 2 },
	{ "goon_close_grabber_set_up_enemy_behaviour", offsetof(struct game_rules, enemy_balance), offsetof(struct game_rules, enemy_balance), 2 },
	{ "goon_striker_set_up_enemy_behaviour", offsetof(struct game_rules, enemy_balance), offsetof(struct game_rules, enemy_balance), 2 },
	{ "goon_keeps_away_set_up_enemy_behaviour", offsetof(struct game_rules, enemy_balance), offsetof(struct game_rules, enemy_balance), 2 },
	{ "hat_goon_brawler_set_up_enemy_behaviour", offsetof(struct game_rules, enemy_balance), offsetof(struct game_rules, enemy_balance), 2 },
	{ "goon_bomb_burst_box", offsetof(struct game_rules, enemy_balance), offsetof(struct game_rules, enemy_balance), 2 },
	{ "fat_goon_behaviour", offsetof(struct game_rules, enemy_balance), offsetof(struct game_rules, enemy_balance), 2 },
	{ "fat_goon_grabber_setup_enemy_behaviour", offsetof(struct game_rules, enemy_balance), offsetof(struct game_rules, enemy_balance), 2 },
	{ "fat_goon_jumper_setup_enemy_behaviour", offsetof(struct game_rules, enemy_balance), offsetof(struct game_rules, enemy_balance), 2 },
	{ "mallet_goon_setup_enemy_behaviour", offsetof(struct game_rules, enemy_balance), offsetof(struct game_rules, enemy_balance), 2 },
	{ "robot_behaviour", offsetof(struct game_rules, enemy_balance), offsetof(struct game_rules, enemy_balance), 2 },
	{ "robot_actions_after_hit", offsetof(struct game_rules, enemy_balance), offsetof(struct game_rules, enemy_balance), 2 },
	{ "robot_status_after_hit", offsetof(struct game_rules, enemy_balance), offsetof(struct game_rules, enemy_balance), 2 },
	{ "goon_strike_waits_by_players", offsetof(struct game_rules, enemy_balance), offsetof(struct game_rules, enemy_balance), 2 },
	{ "shovel_goon_near_strike_waits_by_players", offsetof(struct game_rules, enemy_balance), offsetof(struct game_rules, enemy_balance), 2 },
	{ "shovel_goon_far_strike_waits_by_players", offsetof(struct game_rules, enemy_balance), offsetof(struct game_rules, enemy_balance), 2 },
	{ "fat_goon_strike_waits_by_players", offsetof(struct game_rules, enemy_balance), offsetof(struct game_rules, enemy_balance), 2 },
	{ "ninja_attack_delays_by_players", offsetof(struct game_rules, enemy_balance), offsetof(struct game_rules, enemy_balance), 2 },
	{ "unused_goon_waits_by_rank", offsetof(struct game_rules, enemy_balance), offsetof(struct game_rules, enemy_balance), 2 },
	{ "enemy_waves_end_enemies", offsetof(struct game_rules, enemy_balance), offsetof(struct game_rules, enemy_balance), 2 },
	{ "enemy_wave_spawn_lists", offsetof(struct game_rules, enemy_balance), offsetof(struct game_rules, enemy_balance), 2 },
	{ "enemy_waves_next_wave_enemies", offsetof(struct game_rules, enemy_balance), offsetof(struct game_rules, enemy_balance), 2 },
	{ "knight_entrances", offsetof(struct game_rules, enemy_balance), offsetof(struct game_rules, enemy_balance), 2 },
	{ "score_additions", offsetof(struct game_rules, score_by_enemy), offsetof(struct game_rules, score_by_enemy), 2 },
	{ "bomb_goon_setup", offsetof(struct game_rules, score_by_enemy), offsetof(struct game_rules, score_by_enemy), 2 },
	{ "hat_goon_setup", offsetof(struct game_rules, score_by_enemy), offsetof(struct game_rules, score_by_enemy), 2 },
	{ "umbrella_goon_setup", offsetof(struct game_rules, score_by_enemy), offsetof(struct game_rules, score_by_enemy), 2 },
	{ "shovel_goon_setup", offsetof(struct game_rules, score_by_enemy), offsetof(struct game_rules, score_by_enemy), 2 },
	{ "fat_goon_object_setup", offsetof(struct game_rules, score_by_enemy), offsetof(struct game_rules, score_by_enemy), 2 },
	{ "fat_goon_base_object_setup", offsetof(struct game_rules, score_by_enemy), offsetof(struct game_rules, score_by_enemy), 2 },
	{ "police_car_setup", offsetof(struct game_rules, score_by_enemy), offsetof(struct game_rules, score_by_enemy), 2 },
	{ "fireman_goon_object_setup", offsetof(struct game_rules, score_by_enemy), offsetof(struct game_rules, score_by_enemy), 2 },
	{ "teacup_goon_setup", offsetof(struct game_rules, score_by_enemy), offsetof(struct game_rules, score_by_enemy), 2 },
	{ "one_eared_rabbit_setup", offsetof(struct game_rules, score_by_enemy), offsetof(struct game_rules, score_by_enemy), 2 },
	{ "clown_on_ball_setup", offsetof(struct game_rules, score_by_enemy), offsetof(struct game_rules, score_by_enemy), 2 },
	{ "unused_homer_object_setup", offsetof(struct game_rules, score_by_enemy), offsetof(struct game_rules, score_by_enemy), 2 },
	{ "wandering_zombie_object_setup", offsetof(struct game_rules, score_by_enemy), offsetof(struct game_rules, score_by_enemy), 2 },
	{ "zombie_object_setup", offsetof(struct game_rules, score_by_enemy), offsetof(struct game_rules, score_by_enemy), 2 },
	{ "ghost_on_rope_object_setup", offsetof(struct game_rules, score_by_enemy), offsetof(struct game_rules, score_by_enemy), 2 },
	{ "grabbing_zombie_object_setup", offsetof(struct game_rules, score_by_enemy), offsetof(struct game_rules, score_by_enemy), 2 },
	{ "lumberjack_object_setup", offsetof(struct game_rules, score_by_enemy), offsetof(struct game_rules, score_by_enemy), 2 },
	{ "gorilla_object_setup", offsetof(struct game_rules, score_by_enemy), offsetof(struct game_rules, score_by_enemy), 2 },
	{ "knight_object_setup", offsetof(struct game_rules, score_by_enemy), offsetof(struct game_rules, score_by_enemy), 2 },
	{ "cloud_devil_object_setup", offsetof(struct game_rules, score_by_enemy), offsetof(struct game_rules, score_by_enemy), 2 },
	{ "spark_shot_object_setup", offsetof(struct game_rules, score_by_enemy), offsetof(struct game_rules, score_by_enemy), 2 },
	{ "belly_dancer_thrower_object_setup", offsetof(struct game_rules, score_by_enemy), offsetof(struct game_rules, score_by_enemy), 2 },
	{ "walking_woman_in_apron_object_setup", offsetof(struct game_rules, score_by_enemy), offsetof(struct game_rules, score_by_enemy), 2 },
	{ "moe_object_setup", offsetof(struct game_rules, score_by_enemy), offsetof(struct game_rules, score_by_enemy), 2 },
	{ "belly_dancer_watcher_object_setup", offsetof(struct game_rules, score_by_enemy), offsetof(struct game_rules, score_by_enemy), 2 },
	{ "barney_bystander_object_setup", offsetof(struct game_rules, score_by_enemy), offsetof(struct game_rules, score_by_enemy), 2 },
	{ "woman_in_green_carrier_object_setup", offsetof(struct game_rules, score_by_enemy), offsetof(struct game_rules, score_by_enemy), 2 },
	{ "ninja_object_setup", offsetof(struct game_rules, score_by_enemy), offsetof(struct game_rules, score_by_enemy), 2 },
	{ "robot_object_setup", offsetof(struct game_rules, score_by_enemy), offsetof(struct game_rules, score_by_enemy), 2 },
	{ "donut_object_setup", offsetof(struct game_rules, score_by_enemy), offsetof(struct game_rules, score_by_enemy), 2 },
	{ "flying_saxophone_object_setup", offsetof(struct game_rules, score_by_enemy), offsetof(struct game_rules, score_by_enemy), 2 },
	{ "flying_saxophone_shot_object_setup", offsetof(struct game_rules, score_by_enemy), offsetof(struct game_rules, score_by_enemy), 2 },
	{ "dreamland_boss_object_setup", offsetof(struct game_rules, score_by_enemy), offsetof(struct game_rules, score_by_enemy), 2 },
	{ "hit_animations", offsetof(struct game_rules, knock_far), offsetof(struct game_rules, knock_far), 2 },
	{ "obstacle_smash_box", offsetof(struct game_rules, knock_far), offsetof(struct game_rules, knock_far), 2 },
	{ "timed_throwable_fall_box", offsetof(struct game_rules, knock_far), offsetof(struct game_rules, knock_far), 2 },
	{ "animation_sets", offsetof(struct game_rules, longer_ending), offsetof(struct game_rules, longer_ending), 2 },
	{ "animation_sets_high", offsetof(struct game_rules, longer_ending), offsetof(struct game_rules, longer_ending), 2 },
	{ "stage_8_end_crowd_records", offsetof(struct game_rules, longer_ending), offsetof(struct game_rules, longer_ending), 2 },
	{ "animation_sets", offsetof(struct game_rules, player_balance), offsetof(struct game_rules, player_balance), 2 },
	{ "animation_sets_high", offsetof(struct game_rules, player_balance), offsetof(struct game_rules, player_balance), 2 },
	{ "player_state_classes", offsetof(struct game_rules, player_balance), offsetof(struct game_rules, player_balance), 2 },
	{ "carry_offsets_walking", offsetof(struct game_rules, player_balance), offsetof(struct game_rules, player_balance), 2 },
	{ "food_jump_out_start_table", offsetof(struct game_rules, hidden_items), offsetof(struct game_rules, hidden_items), 2 },
	{ "animation_sets", offsetof(struct game_rules, hidden_items), offsetof(struct game_rules, hidden_items), 2 },
	{ "animation_sets_high", offsetof(struct game_rules, hidden_items), offsetof(struct game_rules, hidden_items), 2 },
	{ "spawn_list_places", offsetof(struct game_rules, hidden_items), offsetof(struct game_rules, hidden_items), 2 },
	{ "cemetery_obstacle_food", offsetof(struct game_rules, hidden_items), offsetof(struct game_rules, hidden_items), 2 },
	{ "obstacle_heights", offsetof(struct game_rules, hidden_items), offsetof(struct game_rules, hidden_items), 2 },
	{ "released_item_records", offsetof(struct game_rules, hidden_items), offsetof(struct game_rules, hidden_items), 2 },
	{ "released_item_pickup_parameters", offsetof(struct game_rules, hidden_items), offsetof(struct game_rules, hidden_items), 2 },
	{ "hidden_item_uses_sparks", offsetof(struct game_rules, hidden_items), offsetof(struct game_rules, hidden_items), 2 },
	{ "scenery_item_object_setup", offsetof(struct game_rules, hidden_items), offsetof(struct game_rules, hidden_items), 2 },
	{ "hidden_item_released_child", offsetof(struct game_rules, hidden_items), offsetof(struct game_rules, hidden_items), 2 },
	{ "scenery_dropper_popped_foods", offsetof(struct game_rules, hidden_items), offsetof(struct game_rules, hidden_items), 2 },
	{ "scenery_dropper_released_obstacle", offsetof(struct game_rules, hidden_items), offsetof(struct game_rules, hidden_items), 2 },
	{ "popped_food_object_setup", offsetof(struct game_rules, hidden_items), offsetof(struct game_rules, hidden_items), 2 },
	{ "popped_food_animations", offsetof(struct game_rules, hidden_items), offsetof(struct game_rules, hidden_items), 2 },
	{ "bomb_setup", offsetof(struct game_rules, hidden_items), offsetof(struct game_rules, hidden_items), 2 },
	{ "bomb_explosion_box", offsetof(struct game_rules, hidden_items), offsetof(struct game_rules, hidden_items), 2 },
	{ "bomb_blast_box", offsetof(struct game_rules, hidden_items), offsetof(struct game_rules, hidden_items), 2 },
	{ "food_rock_object_setup", offsetof(struct game_rules, hidden_items), offsetof(struct game_rules, hidden_items), 2 },
	{ "food_rock_thrown_box", offsetof(struct game_rules, hidden_items), offsetof(struct game_rules, hidden_items), 2 },
	{ "food_rock_released_food", offsetof(struct game_rules, hidden_items), offsetof(struct game_rules, hidden_items), 2 },
	{ "tossed_obstacle_food_child_object", offsetof(struct game_rules, hidden_items), offsetof(struct game_rules, hidden_items), 2 },
	{ "platform_scenery_launch_child_object", offsetof(struct game_rules, hidden_items), offsetof(struct game_rules, hidden_items), 2 },
	{ "food_set_hit_kind_box", offsetof(struct game_rules, hidden_items), offsetof(struct game_rules, hidden_items), 2 },
	{ "stage_8_boss_defeat_blast_child_object", offsetof(struct game_rules, hidden_items), offsetof(struct game_rules, hidden_items), 2 },
	{ "stage_8_boss_defeat_blast_child_object_2", offsetof(struct game_rules, hidden_items), offsetof(struct game_rules, hidden_items), 2 },
	{ "animation_sets", offsetof(struct game_rules, object_details), offsetof(struct game_rules, object_details), 2 },
	{ "animation_sets_high", offsetof(struct game_rules, object_details), offsetof(struct game_rules, object_details), 2 },
	{ "burns_robot_animations", offsetof(struct game_rules, object_details), offsetof(struct game_rules, object_details), 2 },
	{ "food_jump_out_start_table", offsetof(struct game_rules, object_details), offsetof(struct game_rules, object_details), 2 },
	{ "food_jump_out_setup", offsetof(struct game_rules, object_details), offsetof(struct game_rules, object_details), 2 },
	{ "food_setup", offsetof(struct game_rules, object_details), offsetof(struct game_rules, object_details), 2 },
	{ "car_doors_setup", offsetof(struct game_rules, object_details), offsetof(struct game_rules, object_details), 2 },
	{ "rising_scenery_setup", offsetof(struct game_rules, object_details), offsetof(struct game_rules, object_details), 2 },
	{ "rabbit_setup", offsetof(struct game_rules, object_details), offsetof(struct game_rules, object_details), 2 },
	{ "kid_in_sunglasses_setup", offsetof(struct game_rules, object_details), offsetof(struct game_rules, object_details), 2 },
	{ "woman_in_apron_setup", offsetof(struct game_rules, object_details), offsetof(struct game_rules, object_details), 2 },
	{ "palette_sets", offsetof(struct game_rules, hidden_items), offsetof(struct game_rules, choose_character), 2 },
	{ "palette_sets_high", offsetof(struct game_rules, hidden_items), offsetof(struct game_rules, choose_character), 2 },
	{ "bonus_result_box_tiles", offsetof(struct game_rules, bonus_details), offsetof(struct game_rules, bonus_details), 2 },
	{ "bonus_results_hop_speeds", offsetof(struct game_rules, bonus_details), offsetof(struct game_rules, bonus_details), 2 },
	{ "bonus_time_box_rows", offsetof(struct game_rules, bonus_details), offsetof(struct game_rules, bonus_details), 2 },
	{ "bonus_time_box_tiles", offsetof(struct game_rules, bonus_details), offsetof(struct game_rules, bonus_details), 2 },
	{ "bonus_time_text", offsetof(struct game_rules, bonus_details), offsetof(struct game_rules, bonus_details), 2 },
	{ "palette_effects", offsetof(struct game_rules, bonus_details), offsetof(struct game_rules, choose_character), 2 },
	{ "demos", offsetof(struct game_rules, four_demos), offsetof(struct game_rules, choose_character), 2 },
	{ "game_texts", offsetof(struct game_rules, four_demos), offsetof(struct game_rules, choose_character), 2 },
	{ "pickup_vitality", offsetof(struct game_rules, vital_bonus), offsetof(struct game_rules, vital_bonus), 2 },
	{ "food_hit_kinds", offsetof(struct game_rules, vital_bonus), offsetof(struct game_rules, vital_bonus), 2 },
	{ "food_move_choices", offsetof(struct game_rules, vital_bonus), offsetof(struct game_rules, vital_bonus), 2 },
	{ "story_scripts", offsetof(struct game_rules, vital_bonus), offsetof(struct game_rules, vital_bonus), 2 },
	{ "vital_bonus_box_tiles", offsetof(struct game_rules, vital_bonus), offsetof(struct game_rules, vital_bonus), 2 },
};

const size_t game_rule_table_count = 160;
