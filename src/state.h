/**
 *    Name:        state.h
 *    Description: the game's state, its objects, its records and its numbers by name
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    01-01-2027
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (Konami, 1991), decompiled into C by tools/decompile.py with the names of
 *    symbols.txt.
 */
#ifndef SIMPSONS_STATE_H
#define SIMPSONS_STATE_H


/* the program's data the code reads by name, which the game loads from its assets (src/table.c) */
extern const void *bonus_intro_sounds_data;
#define bonus_intro_sounds ((const uint16_t *)bonus_intro_sounds_data)
/* bonus 1's record of each of the four players, by player number, whose bit tells the presses, controls and balloon
   that are theirs */
extern const void *bonus_1_player_records_data;
#define bonus_1_player_records ((const struct bonus_player **)bonus_1_player_records_data)
/* what bonus 1 and 2 put on screen, by number: the balloons and their three parts, the absent players' looks, the
   button hints, the backdrop and the titles */
extern const void *bonus_placements_data;
#define bonus_placements ((const struct placement **)bonus_placements_data)
/* pixels across from a player's level meter to the sign beside it in bonus 2, by player */
extern const void *bonus_2_side_object_x_offsets_data;
#define bonus_2_side_object_x_offsets ((const int8_t *)bonus_2_side_object_x_offsets_data)
/* pixels a player moves aside from its place as it shakes in bonus 2, by half the frames left of the shake */
extern const void *bonus_2_shake_x_offsets_data;
#define bonus_2_shake_x_offsets ((const int8_t *)bonus_2_shake_x_offsets_data)
/* zoom across of a player and its meter as they squash and stretch in bonus 2, by half the frames left; 64 is normal
   size */
extern const void *bonus_2_squash_zooms_x_data;
#define bonus_2_squash_zooms_x ((const uint8_t *)bonus_2_squash_zooms_x_data)
/* zoom upward of a player and its meter as they squash and stretch in bonus 2, by half the frames left; 64 is normal
   size */
extern const void *bonus_2_squash_zooms_y_data;
#define bonus_2_squash_zooms_y ((const uint8_t *)bonus_2_squash_zooms_y_data)
/* pixels the level meter moves aside as it jumps in bonus 2, 8 for each player, by half the frames left of the jump */
extern const void *bonus_2_level_object_x_moves_data;
#define bonus_2_level_object_x_moves ((const int8_t *)bonus_2_level_object_x_moves_data)
/* where across the screen each player stands in bonus 2, in pixels, by player */
extern const void *bonus_2_player_x_data;
#define bonus_2_player_x ((const uint16_t *)bonus_2_player_x_data)
/* speeds upward, in pixels a frame, of the hop of a place's sign as it comes in, by the hop's frames left, 31 to 1;
   the first is never read */
extern const void *bonus_results_hop_speeds_data;
#define bonus_results_hop_speeds ((const int8_t *)bonus_results_hop_speeds_data)
/* health at or below which the wrestler, landing from a knockdown, is beaten, by the players in the game less one */
extern const void *wrestler_beaten_health_by_players_data;
#define wrestler_beaten_health_by_players ((const uint8_t *)wrestler_beaten_health_by_players_data)
/* health each of the five shades of the wrestler's colours stands for as they change with what it has left, by the
   players less one */
extern const void *wrestler_shade_step_by_players_data;
#define wrestler_shade_step_by_players ((const uint8_t *)wrestler_shade_step_by_players_data)
/* chances in 256 that the wrestler, reaching its target, leaps at it instead of punching, by half the game's rank */
extern const void *wrestler_jump_chances_by_rank_data;
#define wrestler_jump_chances_by_rank ((const uint8_t *)wrestler_jump_chances_by_rank_data)
/* chances in 256 that the wrestler, reaching its target, acts at once instead of punching 32 frames later, by the
   players less one */
extern const void *wrestler_quick_attack_chances_by_players_data;
#define wrestler_quick_attack_chances_by_players ((const uint8_t *)wrestler_quick_attack_chances_by_players_data)
/* chances in 256 that the wrestler guards as it acts, alone against one player or with two or more in reach, by the
   players less one */
extern const void *wrestler_guard_chances_by_players_data;
#define wrestler_guard_chances_by_players ((const uint8_t *)wrestler_guard_chances_by_players_data)
/* the wrestler's walking speed toward its target, in 1/32 of a pixel a frame, by half the game's rank */
extern const void *wrestler_speeds_by_rank_data;
#define wrestler_speeds_by_rank ((const uint8_t *)wrestler_speeds_by_rank_data)
/* each player's record for the name entry, by number: where their place and score print and which colour, controls
   and initials are theirs */
extern const void *name_entry_player_records_data;
#define name_entry_player_records ((const struct name_entry_player **)name_entry_player_records_data)
/* the height zoom of the initial being chosen, 16 steps of 2 frames by the frame count: name_entry_edit_initials
   makes it pulse */
extern const void *name_entry_cursor_zooms_data;
#define name_entry_cursor_zooms ((const uint8_t *)name_entry_cursor_zooms_data)
/* the name entry's pictures of tiles, in name_entry_block records: each player's box, 0 to 3, then each player's
   face, 4 to 7 */
extern const void *name_entry_pictures_data;
#define name_entry_pictures ((const uint8_t **)name_entry_pictures_data)
/* the upper 8 bits of the picture number of the sprite font, one value for every letter: print_sprite_letter */
extern const void *sprite_font_code_high_data;
#define sprite_font_code_high ((const uint8_t *)sprite_font_code_high_data)
/* the lower 8 bits of each letter's picture in the sprite font, by its character less '0': print_sprite_letter */
extern const void *sprite_font_codes_data;
#define sprite_font_codes ((const uint8_t *)sprite_font_codes_data)
/* the font character of the first of the 4 frames of each little face in the high score table, by the record's icon */
extern const void *high_score_icons_data;
#define high_score_icons ((const uint8_t *)high_score_icons_data)
/* frames to wait before each of the family's next animations in the ending */
extern const void *ending_family_waits_data;
#define ending_family_waits ((const uint16_t *)ending_family_waits_data)
/* the job titles of the ending's staff roll, in the order they show */
extern const void *staff_roll_titles_data;
#define staff_roll_titles ((const uint8_t **)staff_roll_titles_data)
/* the names of the ending's staff roll, one under each title */
extern const void *staff_roll_names_data;
#define staff_roll_names ((const uint8_t **)staff_roll_names_data)
/* health at or below which the boss of stage 7, landing from a knockdown, is beaten, by the players in the game less
   one */
extern const void *stage_7_boss_beaten_health_by_players_data;
#define stage_7_boss_beaten_health_by_players ((const uint8_t *)stage_7_boss_beaten_health_by_players_data)
/* health each of the five shades of the boss of stage 7's colours stands for as they change with what it has left,
   by players less one */
extern const void *stage_7_boss_gauge_piece_health_by_players_data;
#define stage_7_boss_gauge_piece_health_by_players ((const uint8_t *)stage_7_boss_gauge_piece_health_by_players_data)
/* frames of walking since its last charge before the boss of stage 7 charges a target over 64 pixels across, by the
   players less one */
extern const void *stage_7_boss_charge_waits_by_players_data;
#define stage_7_boss_charge_waits_by_players ((const int16_t *)stage_7_boss_charge_waits_by_players_data)
/* chances in 256 that the boss of stage 7, reaching its target, attacks at once instead of 32 frames later, by the
   players less one */
extern const void *stage_7_boss_quick_attack_chances_by_players_data;
#define stage_7_boss_quick_attack_chances_by_players ((const uint8_t *)stage_7_boss_quick_attack_chances_by_players_data)
/* chances in 256 that the boss of stage 7 leaps away from a heavy blow or a third one instead of being knocked down,
   by players less one */
extern const void *stage_7_boss_jump_away_chances_by_players_data;
#define stage_7_boss_jump_away_chances_by_players ((const uint8_t *)stage_7_boss_jump_away_chances_by_players_data)
/* the walking speed of the boss of stage 7 toward its target, in 1/32 of a pixel a frame, by half the game's rank */
extern const void *stage_7_boss_speeds_by_rank_data;
#define stage_7_boss_speeds_by_rank ((const uint8_t *)stage_7_boss_speeds_by_rank_data)
/* frames between the orders of stage 7's boss to let ninjas in, by half the game's rank */
extern const void *stage_7_boss_door_open_times_by_rank_data;
#define stage_7_boss_door_open_times_by_rank ((const int16_t *)stage_7_boss_door_open_times_by_rank_data)
/* speed across of each of the six moves of the doors of stage 7's boss, in 1/256 of a pixel a frame, by the move's
   state less one */
extern const void *stage_7_boss_door_speeds_data;
#define stage_7_boss_door_speeds ((const int16_t *)stage_7_boss_door_speeds_data)
/* how far each of the six moves of the doors of stage 7's boss goes, in pixels, by the move's state less one */
extern const void *stage_7_boss_door_distances_data;
#define stage_7_boss_door_distances ((const uint16_t *)stage_7_boss_door_distances_data)
/* frames each player waits before jumping in a stage's closing scene, by their order */
extern const void *stage_end_exit_waits_data;
#define stage_end_exit_waits ((const uint8_t *)stage_end_exit_waits_data)
/* the blank tiles a scene puts over the place of a player who is not there: size, tile, colour and each one's cell */
extern const void *absent_player_blanks_data;
#define absent_player_blanks ((const uint8_t **)absent_player_blanks_data)
/* a quarter of a cosine wave in 64 steps, 128 at its top, that wave_sine reads both ways for the dream's wave */
extern const void *wave_cosines_data;
#define wave_cosines ((const uint8_t *)wave_cosines_data)
/* the game's texts by number (INSERT COIN, the copyright...): a cell, characters, '/' and a new cell, a number sign
   ends: print_game_text */
extern const void *game_texts_data;
#define game_texts ((const uint8_t **)game_texts_data)
/* steps a shake of the screen lasts, by its kind */
extern const void *screen_shake_lengths_data;
#define screen_shake_lengths ((const uint8_t *)screen_shake_lengths_data)
/* health at or below which a hit sends the Krusty balloon up to be beaten, by the players in the game less one */
extern const void *krusty_balloon_beaten_health_by_players_data;
#define krusty_balloon_beaten_health_by_players ((const uint8_t *)krusty_balloon_beaten_health_by_players_data)
/* health each of the five shades of the Krusty balloon's colours stands for as they change with what it has left, by
   players less one */
extern const void *krusty_balloon_gauge_piece_health_by_players_data;
#define krusty_balloon_gauge_piece_health_by_players ((const uint8_t *)krusty_balloon_gauge_piece_health_by_players_data)
/* count of hits at which the Krusty balloon stops flinching and flies off or is knocked up, by the players in the
   game less one */
extern const void *krusty_balloon_hit_limits_by_players_data;
#define krusty_balloon_hit_limits_by_players ((const uint8_t *)krusty_balloon_hit_limits_by_players_data)
/* chances in 256 that the Krusty balloon, over its target, attacks at once instead of 32 frames later, by the
   players less one */
extern const void *krusty_balloon_quick_attack_chances_by_players_data;
#define krusty_balloon_quick_attack_chances_by_players ((const uint8_t *)krusty_balloon_quick_attack_chances_by_players_data)
/* chances in 256 that the Krusty balloon, after enough hits, flies off to throw shots instead of being knocked up,
   by half the game's rank */
extern const void *krusty_balloon_fly_off_chances_by_rank_data;
#define krusty_balloon_fly_off_chances_by_rank ((const uint8_t *)krusty_balloon_fly_off_chances_by_rank_data)
/* the Krusty balloon's flying speed toward its target, in 1/32 of a pixel a frame, by half the game's rank */
extern const void *krusty_balloon_speeds_by_rank_data;
#define krusty_balloon_speeds_by_rank ((const uint8_t *)krusty_balloon_speeds_by_rank_data)
/* speeds toward the front, in 1/256 of a pixel a frame, one of which a thrown shot takes at random, up to 255 added */
extern const void *krusty_balloon_throw_y_speeds_data;
#define krusty_balloon_throw_y_speeds ((const uint16_t *)krusty_balloon_throw_y_speeds_data)
/* screen x in pixels where the goons that walk in from the front of the screen come in, by the spawn's parameter */
extern const void *goon_from_front_xs_data;
#define goon_from_front_xs ((const uint16_t *)goon_from_front_xs_data)
/* x the scroll has to bring a waiting goon left of before it drops in, in pixels, by the spawn's parameter */
extern const void *goon_drop_xs_data;
#define goon_drop_xs ((const uint16_t *)goon_drop_xs_data)
/* screen x in pixels where the umbrella goons float down, by the spawn's parameter */
extern const void *umbrella_goon_xs_data;
#define umbrella_goon_xs ((const uint16_t *)umbrella_goon_xs_data)
/* frames a goon stands facing its target, by the game's rank; only an unused action step reads it */
extern const void *unused_goon_waits_by_rank_data;
#define unused_goon_waits_by_rank ((const uint8_t *)unused_goon_waits_by_rank_data)
/* frames a goon stands facing its target before striking one on the floor, by the number of players */
extern const void *goon_strike_waits_by_players_data;
#define goon_strike_waits_by_players ((const uint8_t *)goon_strike_waits_by_players_data)
/* chance out of 256 that a goon crouches for a jump attack instead of running, by the game's rank */
extern const void *goon_jump_attack_chances_by_rank_data;
#define goon_jump_attack_chances_by_rank ((const uint8_t *)goon_jump_attack_chances_by_rank_data)
/* animation a goon takes as it grabs a player, by the character held; the next number is the one of the squeeze */
extern const void *goon_hold_animations_data;
#define goon_hold_animations ((const uint8_t *)goon_hold_animations_data)
/* frames a shovel goon faces a target on the floor before its close and middle strikes, by the number of players */
extern const void *shovel_goon_near_strike_waits_by_players_data;
#define shovel_goon_near_strike_waits_by_players ((const uint8_t *)shovel_goon_near_strike_waits_by_players_data)
/* frames a shovel goon faces its target before its far strike, by the number of players */
extern const void *shovel_goon_far_strike_waits_by_players_data;
#define shovel_goon_far_strike_waits_by_players ((const uint8_t *)shovel_goon_far_strike_waits_by_players_data)
/* screen x in pixels where the goons that run in over the cemetery's ground come in, by the parameter's low 7 bits */
extern const void *goon_jump_in_xs_data;
#define goon_jump_in_xs ((const uint16_t *)goon_jump_in_xs_data)
/* screen x in pixels where the goons come up from under the cemetery's ground, by the spawn's parameter */
extern const void *goon_from_below_xs_data;
#define goon_from_below_xs ((const uint16_t *)goon_from_below_xs_data)
/* screen x in pixels where the umbrella goons float into the cemetery, by the parameter's low 7 bits */
extern const void *cemetery_umbrella_goon_xs_data;
#define cemetery_umbrella_goon_xs ((const uint16_t *)cemetery_umbrella_goon_xs_data)
/* where along the screen, in pixels, the fat goon that walks in from the front of the screen appears, by its spawn's
   state */
extern const void *fat_goon_from_front_xs_data;
#define fat_goon_from_front_xs ((const uint16_t *)fat_goon_from_front_xs_data)
/* frames a fat goon winds up before it strikes, by the players in the game (entry 0 unused) */
extern const void *fat_goon_strike_waits_by_players_data;
#define fat_goon_strike_waits_by_players ((const uint8_t *)fat_goon_strike_waits_by_players_data)
/* the animation a fat goon shows while it holds a player, by the held player's character */
extern const void *fat_goon_hold_animations_data;
#define fat_goon_hold_animations ((const uint8_t *)fat_goon_hold_animations_data)
/* where along the screen the fat goon that jumps in from a side of the cemetery starts, by bits 0-6 of its spawn's
   state */
extern const void *fat_goon_jump_in_xs_data;
#define fat_goon_jump_in_xs ((const uint16_t *)fat_goon_jump_in_xs_data)
/* where along the screen the fat goon that comes up from under the cemetery's floor rises, by its spawn's state */
extern const void *fat_goon_from_below_xs_data;
#define fat_goon_from_below_xs ((const uint16_t *)fat_goon_from_below_xs_data)
/* enemies about at or under which a list of waves is over, by the list's number */
extern const void *enemy_waves_end_enemies_data;
#define enemy_waves_end_enemies ((const uint8_t *)enemy_waves_end_enemies_data)
/* the lists of enemies that come in waves, by number */
extern const void *enemy_wave_spawn_lists_data;
#define enemy_wave_spawn_lists ((const struct timed_spawn **)enemy_wave_spawn_lists_data)
/* enemies left at which the next wave comes: by the list's number, and in each by the number of players */
extern const void *enemy_waves_next_wave_enemies_data;
#define enemy_waves_next_wave_enemies ((const uint8_t *)enemy_waves_next_wave_enemies_data)
/* the screen x of each cemetery obstacle, by its spawn's state */
extern const void *cemetery_obstacle_xs_data;
#define cemetery_obstacle_xs ((const uint16_t *)cemetery_obstacle_xs_data)
/* whether a cemetery obstacle holds food (not 0): a row of 8 by the low 3 bits of the four scores added up, a column
   by the obstacle */
extern const void *cemetery_obstacle_food_data;
#define cemetery_obstacle_food ((const uint8_t *)cemetery_obstacle_food_data)
/* by the columns still to write, 32 down to 1: not 0 takes the edge cells for that column, 0 the plain ones */
extern const void *moes_street_scenery_floor_edge_flags_data;
#define moes_street_scenery_floor_edge_flags ((const uint8_t *)moes_street_scenery_floor_edge_flags_data)
/* the goons each door of the police car lets out, lists ending at players 127, by the door's releases number */
extern const void *police_car_door_lists_data;
#define police_car_door_lists ((const struct let_out **)police_car_door_lists_data)
/* floor steps an obstacle raises the floor under it by, by its animation / 2 */
extern const void *obstacle_heights_data;
#define obstacle_heights ((const uint8_t *)obstacle_heights_data)
/* the state given to the food of the shaking scenery when too few players are in the game for its pattern's one, by
   the scenery's variant */
extern const void *shaking_scenery_flags_data;
#define shaking_scenery_flags ((const uint8_t *)shaking_scenery_flags_data)
/* the camera x, in pixels, the rising scenery waits for before it comes out, by its spawn's state */
extern const void *rising_scenery_camera_xs_data;
#define rising_scenery_camera_xs ((const uint16_t *)rising_scenery_camera_xs_data)
/* how each item lying in a stage is set up, by its spawn's state */
extern const void *item_setups_data;
#define item_setups ((const struct object_setup **)item_setups_data)
/* the four ways food jumps out of the scenery (animation, hit kind, gravity, speeds), by bits 0-1 of its state */
extern const void *food_move_choices_data;
#define food_move_choices ((const struct food_move **)food_move_choices_data)
/* what touching food does (its kind of hit, a touch of food), by its animation / 2 (0 does nothing) */
extern const void *food_hit_kinds_data;
#define food_hit_kinds ((const uint8_t *)food_hit_kinds_data)
/* the second girl who walks in when more than 2 players are present, by bits 0-1 of the first one's state */
extern const void *girl_with_food_partners_data;
#define girl_with_food_partners ((const struct child_object **)girl_with_food_partners_data)
/* the food each girl drops, by bits 0-6 of her state */
extern const void *girl_with_food_food_drops_data;
#define girl_with_food_food_drops ((const struct child_object **)girl_with_food_food_drops_data)
/* how each character who brings an item is set up, by its spawn's state */
extern const void *item_carrier_setups_data;
#define item_carrier_setups ((const struct object_setup **)item_carrier_setups_data)
/* the item each carrier puts down (its list, type, state and offset from the carrier), by its spawn's state */
extern const void *item_carrier_items_data;
#define item_carrier_items ((const struct child_object **)item_carrier_items_data)
/* the kind of object a carrier's item becomes (broom, hammer or slingshot), by its state */
extern const void *carried_item_kinds_data;
#define carried_item_kinds ((const uint8_t *)carried_item_kinds_data)
/* the animation Kent Brockman takes on a hit, by the hits he has left (entry 0 is not used) */
extern const void *kent_brockman_damage_animations_data;
#define kent_brockman_damage_animations ((const uint8_t *)kent_brockman_damage_animations_data)
/* a goon leaps off the teacup ride only while no more than this many are off it, by the number of players */
extern const void *krustyland_child_limits_by_players_data;
#define krustyland_child_limits_by_players ((const uint8_t *)krustyland_child_limits_by_players_data)
/* the sprite attributes of a teacup goon: the first with less than 7 life, the second with more */
extern const void *teacup_goon_attributes_by_health_data;
#define teacup_goon_attributes_by_health ((const uint8_t *)teacup_goon_attributes_by_health_data)
/* frames a clown on a ball pauses, by the game's rank in steps of 8 */
extern const void *clown_on_ball_pause_waits_by_rank_data;
#define clown_on_ball_pause_waits_by_rank ((const uint8_t *)clown_on_ball_pause_waits_by_rank_data)
/* a quarter of a cosine wave in 64 steps, from 128 down to 0, for going round the teacup ride */
extern const void *orbit_cosines_data;
#define orbit_cosines ((const uint8_t *)orbit_cosines_data)
/* the two animations the caged gorilla switches between */
extern const void *caged_gorilla_idle_animations_data;
#define caged_gorilla_idle_animations ((const uint8_t *)caged_gorilla_idle_animations_data)
/* animation the grabbing zombie takes as it holds a player, by the character held */
extern const void *grabbing_zombie_hold_animations_data;
#define grabbing_zombie_hold_animations ((const uint8_t *)grabbing_zombie_hold_animations_data)
/* times the lumberjack's pause animation plays after every two swings, by the number of players */
extern const void *lumberjack_pause_loops_by_players_data;
#define lumberjack_pause_loops_by_players ((const uint8_t *)lumberjack_pause_loops_by_players_data)
/* up speed of the gorilla's leap, in 1/256 of a pixel a frame, by the game's difficulty (players and setting) */
extern const void *gorilla_leap_speeds_data;
#define gorilla_leap_speeds ((const int16_t *)gorilla_leap_speeds_data)
/* which way a cloud devil's heading first turns, by its parameter: 0 adds to the heading, else takes from it */
extern const void *cloud_devil_sweep_ways_data;
#define cloud_devil_sweep_ways ((const uint8_t *)cloud_devil_sweep_ways_data)
/* heading a cloud devil starts with, in 16ths of a turn, by its parameter */
extern const void *cloud_devil_headings_data;
#define cloud_devil_headings ((const uint8_t *)cloud_devil_headings_data)
/* how much a cloud devil's heading turns each frame, in 1/256 of a 16th of a turn, by its parameter */
extern const void *cloud_devil_sweep_rates_data;
#define cloud_devil_sweep_rates ((const uint8_t *)cloud_devil_sweep_rates_data)
/* screen x in pixels where a cloud devil appears, by its parameter */
extern const void *cloud_devil_start_x_data;
#define cloud_devil_start_x ((const uint16_t *)cloud_devil_start_x_data)
/* four offsets in pixels added in turn to a hit cloud devil's height, to make it shake */
extern const void *cloud_devil_hurt_shakes_data;
#define cloud_devil_hurt_shakes ((const uint8_t *)cloud_devil_hurt_shakes_data)
/* 32 heights in pixels, taken from 64 up, a cloud devil bobs through as it appears and for most of its flight */
extern const void *cloud_devil_bob_up_data;
#define cloud_devil_bob_up ((const int8_t *)cloud_devil_bob_up_data)
/* 32 heights in pixels, taken from 64 up, a cloud devil goes through instead in the first 32 frames of every 256 */
extern const void *cloud_devil_bob_down_data;
#define cloud_devil_bob_down ((const int8_t *)cloud_devil_bob_down_data)
/* four waits in frames before a cloud devil's next bolt, one taken at random */
extern const void *cloud_devil_shot_waits_data;
#define cloud_devil_shot_waits ((const uint8_t *)cloud_devil_shot_waits_data)
/* the four animations Barney standing by takes in turn */
extern const void *barney_animations_data;
#define barney_animations ((const uint8_t *)barney_animations_data)
/* step of the ninja's way in it starts at, by the spawn's parameter */
extern const void *ninja_entrance_steps_data;
#define ninja_entrance_steps ((const uint8_t *)ninja_entrance_steps_data)
/* frames a ninja crouches before its low strike, by the number of players */
extern const void *ninja_attack_delays_by_players_data;
#define ninja_attack_delays_by_players ((const uint8_t *)ninja_attack_delays_by_players_data)
/* frames each spark of the robot's shock lasts, by the spark's parameter */
extern const void *hit_spark_times_data;
#define hit_spark_times ((const uint8_t *)hit_spark_times_data)
/* spark put out at each animation frame of the robot's shock as it advances, NULL for none */
extern const void *robot_advance_shock_sparks_by_frame_data;
#define robot_advance_shock_sparks_by_frame ((const struct child_object **)robot_advance_shock_sparks_by_frame_data)
/* spark put out at each animation frame of the robot's near shock, NULL for none */
extern const void *robot_near_shock_sparks_by_frame_data;
#define robot_near_shock_sparks_by_frame ((const struct child_object **)robot_near_shock_sparks_by_frame_data)
/* spark put out at each animation frame of the robot's far shock, NULL for none */
extern const void *robot_far_shock_sparks_by_frame_data;
#define robot_far_shock_sparks_by_frame ((const struct child_object **)robot_far_shock_sparks_by_frame_data)
/* action the robot takes after striking back from a hit, by the low 3 bits of a count taken down at each strike
   back, so from the last entry to the first */
extern const void *robot_actions_after_hit_data;
#define robot_actions_after_hit ((const uint8_t *)robot_actions_after_hit_data)
/* object flags the robot takes with its action after a hit, by the low 3 bits of the same count, taken down at each
   strike back */
extern const void *robot_status_after_hit_data;
#define robot_status_after_hit ((const uint8_t *)robot_status_after_hit_data)
/* zoom of a part the robot launches as it flies toward the front, by the frames it has left */
extern const void *robot_part_zooms_data;
#define robot_part_zooms ((const uint8_t *)robot_part_zooms_data)
/* which way the flying saxophone's heading first turns, by its parameter: 0 adds to the heading, else takes from it */
extern const void *flying_saxophone_sweep_ways_data;
#define flying_saxophone_sweep_ways ((const uint8_t *)flying_saxophone_sweep_ways_data)
/* heading the flying saxophone starts with, in 16ths of a turn, by its parameter */
extern const void *flying_saxophone_headings_data;
#define flying_saxophone_headings ((const uint8_t *)flying_saxophone_headings_data)
/* how much the flying saxophone's heading turns each frame, in 1/256 of a 16th of a turn, by its parameter */
extern const void *flying_saxophone_sweep_rates_data;
#define flying_saxophone_sweep_rates ((const uint8_t *)flying_saxophone_sweep_rates_data)
/* taken off the flying saxophone's x speed each frame as it comes down after its leap in, by its parameter */
extern const void *flying_saxophone_descent_slowdowns_data;
#define flying_saxophone_descent_slowdowns ((const uint16_t *)flying_saxophone_descent_slowdowns_data)
/* y speed the flying saxophone gets once it falls from its leap in, in 1/256 of a pixel, by its parameter */
extern const void *flying_saxophone_descent_y_speeds_data;
#define flying_saxophone_descent_y_speeds ((const int16_t *)flying_saxophone_descent_y_speeds_data)
/* what each shot of the flying saxophone's volley puts out, by the shots left */
extern const void *flying_saxophone_volley_shots_data;
#define flying_saxophone_volley_shots ((const struct child_object **)flying_saxophone_volley_shots_data)
/* what each of the flying saxophone's single throws puts out, by the shots left, even or odd */
extern const void *flying_saxophone_single_shots_data;
#define flying_saxophone_single_shots ((const struct child_object **)flying_saxophone_single_shots_data)
/* four offsets in pixels added in turn to the hit flying saxophone's height, to make it shake */
extern const void *flying_saxophone_hurt_shakes_data;
#define flying_saxophone_hurt_shakes ((const uint8_t *)flying_saxophone_hurt_shakes_data)
/* 32 heights in pixels, taken from 64 up, the saxophone bobs through as it arrives and for most of its flight */
extern const void *flying_saxophone_bob_up_data;
#define flying_saxophone_bob_up ((const int8_t *)flying_saxophone_bob_up_data)
/* 32 heights in pixels, taken from 64 up, the saxophone goes through instead in the first 32 frames of every 256 */
extern const void *flying_saxophone_bob_down_data;
#define flying_saxophone_bob_down ((const int8_t *)flying_saxophone_bob_down_data)
/* four waits in frames before the flying saxophone's next throw, one taken at random */
extern const void *flying_saxophone_shot_waits_data;
#define flying_saxophone_shot_waits ((const uint8_t *)flying_saxophone_shot_waits_data)
/* animation of a thing the flying saxophone throws, by its parameter */
extern const void *flying_saxophone_shot_animations_data;
#define flying_saxophone_shot_animations ((const uint8_t *)flying_saxophone_shot_animations_data)
/* four x speeds, in 1/256 of a pixel a frame, one taken at random for a thing the flying saxophone throws */
extern const void *flying_saxophone_shot_speeds_data;
#define flying_saxophone_shot_speeds ((const int16_t *)flying_saxophone_shot_speeds_data)
/* places of the text layer where a debug display nothing calls prints its values in hex */
extern const void *unused_debug_tile_places_data;
#define unused_debug_tile_places ((const uint16_t *)unused_debug_tile_places_data)
/* the state that ends each form of stage 6's boss, by the form's number: the change to the next form, or its defeat */
extern const void *dreamland_boss_next_states_data;
#define dreamland_boss_next_states ((const uint8_t *)dreamland_boss_next_states_data)
/* the state stage 6's boss takes for a hit that leaves it above its form's level, by the form's number */
extern const void *dreamland_boss_states_after_data;
#define dreamland_boss_states_after ((const uint8_t *)dreamland_boss_states_after_data)
/* by the form of stage 6's boss, the vitality at or below which a hit ends the form, a row by the players in the
   game */
extern const void *dreamland_boss_vitality_level_rows_data;
#define dreamland_boss_vitality_level_rows ((const uint8_t **)dreamland_boss_vitality_level_rows_data)
/* frames each leg of the first form's chase lasts, by the legs left after it */
extern const void *dreamland_boss_chase_leg_times_data;
#define dreamland_boss_chase_leg_times ((const uint8_t *)dreamland_boss_chase_leg_times_data)
/* the four animations the knocked first form of stage 6's boss takes in turn as it bounces */
extern const void *dreamland_boss_bounce_animations_data;
#define dreamland_boss_bounce_animations ((const uint8_t *)dreamland_boss_bounce_animations_data)
/* frames of each of the eight poses of the second form's round, taken in turn; below 0 ends the round */
extern const void *dreamland_boss_pose_times_data;
#define dreamland_boss_pose_times ((const int8_t *)dreamland_boss_pose_times_data)
/* the animation of the pose the second form holds before each leap, 8 taken in turn; where the pose's time is
   negative it leaps at once */
extern const void *dreamland_boss_pose_animations_data;
#define dreamland_boss_pose_animations ((const uint8_t *)dreamland_boss_pose_animations_data)
/* speed of the second form's leap, in 1/32 of a pixel a frame, by how far across its player is, in steps of 16
   pixels */
extern const void *dreamland_boss_leap_speeds_data;
#define dreamland_boss_leap_speeds ((const uint8_t *)dreamland_boss_leap_speeds_data)
/* speed upward of the second form's leap, in pixels a frame, by how far across its player is, in steps of 16 pixels */
extern const void *dreamland_boss_leap_heights_data;
#define dreamland_boss_leap_heights ((const uint8_t *)dreamland_boss_leap_heights_data)
/* the four animations the reeling third form takes in turn, one a time, before it recovers */
extern const void *dreamland_boss_repeat_animations_data;
#define dreamland_boss_repeat_animations ((const uint8_t *)dreamland_boss_repeat_animations_data)
/* frames the last form creeps at the players before it lashes, 16 of them taken in turn */
extern const void *dreamland_boss_approach_times_data;
#define dreamland_boss_approach_times ((const uint8_t *)dreamland_boss_approach_times_data)
/* what the beaten boss of stage 6 lets out, one every 32 frames: three objects, taken in turn from these four */
extern const void *dreamland_boss_released_objects_data;
#define dreamland_boss_released_objects ((const struct child_object **)dreamland_boss_released_objects_data)
/* which of the lash paths each lash of the chain's head takes, 8 taken in turn */
extern const void *dreamland_boss_lash_choices_data;
#define dreamland_boss_lash_choices ((const uint8_t *)dreamland_boss_lash_choices_data)
/* by the lash path, the frames left of the lash when its swing is heard */
extern const void *dreamland_boss_lash_sound_times_data;
#define dreamland_boss_lash_sound_times ((const uint8_t *)dreamland_boss_lash_sound_times_data)
/* a quarter of a sine wave, by 0 to 63, that gives how far across and how far up each piece of the chain is from the
   one before */
extern const void *dreamland_boss_sines_data;
#define dreamland_boss_sines ((const uint8_t *)dreamland_boss_sines_data)
/* who comes out of the doors of the cars, one list for each spawn's state */
extern const void *door_spawn_lists_data;
#define door_spawn_lists ((const struct let_out **)door_spawn_lists_data)
/* player state the team's attack takes, by the number of the team move under way */
extern const void *team_move_attack_states_data;
#define team_move_attack_states ((const uint8_t *)team_move_attack_states_data)
/* move of player_combo_moves that follows each step of a player's combo; bit 7 goes back to the first */
extern const void *player_combo_next_moves_data;
#define player_combo_next_moves ((const uint8_t *)player_combo_next_moves_data)
/* added to a team move's animation, by the move and the character; a negative one leaves the animation */
extern const void *team_move_animation_offsets_data;
#define team_move_animation_offsets ((const int8_t *)team_move_animation_offsets_data)
/* health that food gives back, by its hit number from 249 on; a player's health stops at 40 */
extern const void *pickup_vitality_data;
#define pickup_vitality ((const uint8_t *)pickup_vitality_data)
/* half the width of the box the two players take as they team up, by the number of the player's last team move, read
   before the new one is set */
extern const void *team_move_box_widths_data;
#define team_move_box_widths ((const uint8_t *)team_move_box_widths_data)
/* by the players in the game, what a random byte, read as signed, must be above after a throw for stage 8's first
   boss to throw again at once */
extern const void *stage_8_boss_stop_throwing_chances_by_players_data;
#define stage_8_boss_stop_throwing_chances_by_players ((const int8_t *)stage_8_boss_stop_throwing_chances_by_players_data)
/* bombs stage 8's first boss throws at once, by the players in the game */
extern const void *stage_8_boss_bombs_by_players_data;
#define stage_8_boss_bombs_by_players ((const uint8_t *)stage_8_boss_bombs_by_players_data)
/* speed across of the run of stage 8's first boss in its second phase, in pixels a frame, by the players in the game */
extern const void *stage_8_boss_run_speeds_by_players_data;
#define stage_8_boss_run_speeds_by_players ((const uint8_t *)stage_8_boss_run_speeds_by_players_data)
/* frames stage 8's first boss can not be hurt after too many blows in its second phase, by the players in the game */
extern const void *stage_8_boss_invulnerable_times_by_players_data;
#define stage_8_boss_invulnerable_times_by_players ((const uint8_t *)stage_8_boss_invulnerable_times_by_players_data)
/* chances in 256 that stage 8's first boss, running, does not look for a player to hit that frame, by the players in
   the game */
extern const void *stage_8_boss_run_skip_attack_chances_by_players_data;
#define stage_8_boss_run_skip_attack_chances_by_players ((const uint8_t *)stage_8_boss_run_skip_attack_chances_by_players_data)
/* the health at or below which a blow beats stage 8's first boss, by the players in the game */
extern const void *stage_8_boss_beaten_healths_by_players_data;
#define stage_8_boss_beaten_healths_by_players ((const uint8_t *)stage_8_boss_beaten_healths_by_players_data)
/* speed stage 8's first boss backs away from its player at in its last phase, in 1/32 of a pixel a frame, by the
   players */
extern const void *stage_8_boss_retreat_speeds_by_players_data;
#define stage_8_boss_retreat_speeds_by_players ((const uint8_t *)stage_8_boss_retreat_speeds_by_players_data)
/* walking speed of stage 8's first boss, in 1/32 of a pixel a frame, by the players; across is doubled in its first
   phase */
extern const void *stage_8_boss_walk_speeds_by_players_data;
#define stage_8_boss_walk_speeds_by_players ((const uint8_t *)stage_8_boss_walk_speeds_by_players_data)
/* speed of the jumps of stage 8's first boss at a player, in 1/32 of a pixel a frame, by the players in the game */
extern const void *stage_8_boss_jump_speeds_by_players_data;
#define stage_8_boss_jump_speeds_by_players ((const uint8_t *)stage_8_boss_jump_speeds_by_players_data)
/* speed of the dash of stage 8's first boss at a player, in 1/32 of a pixel a frame, by the players in the game */
extern const void *stage_8_boss_dash_speeds_by_players_data;
#define stage_8_boss_dash_speeds_by_players ((const uint8_t *)stage_8_boss_dash_speeds_by_players_data)
/* by the frames of a jump since its last bomb: stage 8's first boss drops one when the players in the game are more
   than this */
extern const void *stage_8_boss_jump_bomb_player_limits_data;
#define stage_8_boss_jump_bomb_player_limits ((const int8_t *)stage_8_boss_jump_bomb_player_limits_data)
/* shots in a volley of Mr. Burns' robot, by the players in the game less one */
extern const void *burns_robot_volleys_by_players_data;
#define burns_robot_volleys_by_players ((const uint8_t *)burns_robot_volleys_by_players_data)
/* speed in depth of each bomb the robot lobs, by the bombs already lobbed this time, in 1/256 of a pixel a frame */
extern const void *burns_robot_shot_y_speeds_data;
#define burns_robot_shot_y_speeds ((const int16_t *)burns_robot_shot_y_speeds_data)
/* the health each of the robot's five forms begins with */
extern const void *burns_robot_healths_data;
#define burns_robot_healths ((const uint8_t *)burns_robot_healths_data)
/* for each form of the robot, by the players less one, the health at or below which a blow breaks it */
extern const void *burns_robot_beaten_healths_data;
#define burns_robot_beaten_healths ((const uint8_t **)burns_robot_beaten_healths_data)
/* chances in 256 that the robot's first form, its target in reach, takes its second attack, by the players less one */
extern const void *burns_robot_second_attack_chances_by_players_data;
#define burns_robot_second_attack_chances_by_players ((const uint8_t *)burns_robot_second_attack_chances_by_players_data)
/* frames that must pass before the robot lobs bombs again, by half the sum of the game's rank and the form */
extern const void *burns_robot_shot_times_data;
#define burns_robot_shot_times ((const int16_t *)burns_robot_shot_times_data)
/* frames that must pass before the third or fourth form holds out its part again, by half the game's rank, two
   entries further for the fourth */
extern const void *burns_robot_held_part_times_data;
#define burns_robot_held_part_times ((const int16_t *)burns_robot_held_part_times_data)
/* for each form of the robot, by the players less one, chances in 256 that an attack comes at once instead of 32
   frames later */
extern const void *burns_robot_quick_attack_chances_data;
#define burns_robot_quick_attack_chances ((const uint8_t **)burns_robot_quick_attack_chances_data)
/* hit boxes by number: its body 0 to 2, two attacks for each form 3 to 12, Mr. Burns 13, a bomb's blast 14, a shot
   15, the held part 16 */
extern const void *burns_robot_hit_boxes_data;
#define burns_robot_hit_boxes ((const struct hit_box **)burns_robot_hit_boxes_data)
/* for each form of the robot, its walking speed by half the game's rank, in 1/32 of a pixel a frame */
extern const void *burns_robot_walk_speeds_data;
#define burns_robot_walk_speeds ((const uint8_t **)burns_robot_walk_speeds_data)
/* what a zoomed sprite's offset from its object is scaled by, in 1/256, for each zoom from 16 on (64 is its own
   size, less is bigger): sprite_zoom_offset */
extern const void *zoom_steps_data;
#define zoom_steps ((const uint16_t *)zoom_steps_data)
/* the scripts of the objects that act by a script, by number */
extern const void *scripted_object_scripts_data;
#define scripted_object_scripts ((const uint8_t **)scripted_object_scripts_data)
/* frames between a player coming within reach and the tackle of stage 4's boss, by the players less one */
extern const void *football_player_attack_delays_by_players_data;
#define football_player_attack_delays_by_players ((const uint8_t *)football_player_attack_delays_by_players_data)
/* how much above its least the running speed of stage 4's boss is drawn, by half the game's rank; lost health adds
   to it */
extern const void *football_player_speed_ranges_by_rank_data;
#define football_player_speed_ranges_by_rank ((const int8_t *)football_player_speed_ranges_by_rank_data)
/* frames between a player coming within reach and the swipe of stage 5's bear, by the players less one */
extern const void *bear_attack_delays_by_players_data;
#define bear_attack_delays_by_players ((const uint8_t *)bear_attack_delays_by_players_data)
/* speed across of the bear's charge, in 1/256 of a pixel a frame, by a quarter of the game's rank */
extern const void *bear_charge_speeds_by_rank_data;
#define bear_charge_speeds_by_rank ((const uint16_t *)bear_charge_speeds_by_rank_data)
/* the most a random 0 to 15 may be for a stage 3 boss to wait 14 frames before its attack, by the players less one */
extern const void *stage_3_boss_slow_attack_chances_by_players_data;
#define stage_3_boss_slow_attack_chances_by_players ((const uint8_t *)stage_3_boss_slow_attack_chances_by_players_data)
/* the most a random byte may be for the first stage 3 boss to follow a strike with another, by the players in the
   game */
extern const void *stage_3_boss_follow_up_chances_by_players_data;
#define stage_3_boss_follow_up_chances_by_players ((const uint8_t *)stage_3_boss_follow_up_chances_by_players_data)
/* the scripts the story's actors run, by number */
extern const void *story_scripts_data;
#define story_scripts ((const uint8_t **)story_scripts_data)
/* height over the player of what it holds overhead on its second sprite, in pixels, by character, plus 127 */
extern const void *player_overhead_heights_data;
#define player_overhead_heights ((const int8_t *)player_overhead_heights_data)
/* height in pixels at which what a player throws starts, by character */
extern const void *player_throw_heights_data;
#define player_throw_heights ((const int8_t *)player_throw_heights_data)
/* animation of the balloon on a player's second sprite, by the kind of balloon, plus the character */
extern const void *player_balloon_animations_data;
#define player_balloon_animations ((const uint8_t *)player_balloon_animations_data)
/* the player a shared balloon is of, by the partner's and the player's characters (partner times 4, plus player) */
extern const void *pair_balloon_players_data;
#define pair_balloon_players ((const uint8_t *)pair_balloon_players_data)
/* value a player object's state takes for each player_state */
extern const void *player_state_classes_data;
#define player_state_classes ((const int8_t *)player_state_classes_data)
/* how each profile's picture moves after its wait, by the move's number: Bart, Homer, Lisa, Marge and Maggie */
extern const void *profile_moves_data;
#define profile_moves ((const struct profile_move **)profile_moves_data)
/* the profiles' texts typed out letter by letter: which count, the letters, 254 and a cell to go on from, 255 ends:
   attract_type_profile_text */
extern const void *profile_texts_data;
#define profile_texts ((const uint8_t **)profile_texts_data)
/* each player's record for drawing the top line: its number and the screen places of its counters, by player */
extern const void *gauge_player_records_data;
#define gauge_player_records ((const struct gauge_player **)gauge_player_records_data)
/* tile pictures of a player's quarter of the top line: playing, continue countdown, game over, join, the player's
   own and others */
extern const void *gauge_pictures_data;
#define gauge_pictures ((const uint8_t **)gauge_pictures_data)
/* big pictures of the digits of the continue countdown, by digit */
extern const void *continue_digit_pictures_data;
#define continue_digit_pictures ((const uint8_t **)continue_digit_pictures_data)
/* the rank the game starts from, by the difficulty setting */
extern const void *rank_base_data;
#define rank_base ((const uint8_t *)rank_base_data)
/* what the number of players adds to the rank */
extern const void *rank_by_players_data;
#define rank_by_players ((const uint8_t *)rank_by_players_data)
/* what each scene adds to the rank */
extern const void *rank_by_scene_data;
#define rank_by_scene ((const uint8_t *)rank_by_scene_data)
/* frames of play after which each scene raises the rank's time step */
extern const void *rank_step_times_data;
#define rank_step_times ((const uint16_t *)rank_step_times_data)
/* the script of each palette effect by the number asked for: request_palette_effect */
extern const void *palette_effects_data;
#define palette_effects ((const struct palette_effect **)palette_effects_data)
/* how far the test menu's cursor moves by the up and down bits of the 1P switches as read (0 is pressed); a line is
   3 */
extern const void *test_menu_cursor_steps_data;
#define test_menu_cursor_steps ((const int8_t *)test_menu_cursor_steps_data)
/* the tile of each hex digit, 0 to F, in the test mode: test_print_hex */
extern const void *test_mode_hex_digit_tiles_data;
#define test_mode_hex_digit_tiles ((const uint8_t *)test_mode_hex_digit_tiles_data)
/* the test mode's pages of text by number, each followed by its menu's length, cursor and lines: test_open_page */
extern const void *test_mode_texts_data;
#define test_mode_texts ((const uint8_t **)test_mode_texts_data)
/* the words the test mode's texts put in by their code less 199, the difficulties' names from 31 on: test_print */
extern const void *test_mode_words_data;
#define test_mode_words ((const uint8_t **)test_mode_words_data)
/* the four players' portraits on the screen of the start of a game */
extern const void *portrait_records_data;
#define portrait_records ((const struct portrait_record **)portrait_records_data)
/* what each coin setting is worth: the coins it takes in the high 4 bits, the credits they give in the low 4:
   apply_settings */
extern const void *coinages_data;
#define coinages ((const uint8_t *)coinages_data)
/* the tile of each hex digit, 0 to F, of the text layer: print_hex_byte */
extern const void *hex_digit_tiles_data;
#define hex_digit_tiles ((const uint8_t *)hex_digit_tiles_data)
/* the colour effects of each boss as it is worn down: the wrestler, the Krusty balloon, the football player, the
   bear and stage 7's boss */
extern const void *hurt_effect_rows_data;
#define hurt_effect_rows ((const uint16_t **)hurt_effect_rows_data)
/* by game_step, the priority against the tile layers of the sprites of the objects that have none of their own */
extern const void *step_sprite_priorities_data;
#define step_sprite_priorities ((const uint8_t *)step_sprite_priorities_data)
/* the attract's three demos by demo_number: who plays, how long, which game_step and each player's recorded inputs */
extern const void *demos_data;
#define demos ((const struct demo **)demos_data)
/* each player's record by number: which of the game's variables are theirs, their bit and their initials */
extern const void *player_records_data;
#define player_records ((const struct player **)player_records_data)
/* the scene of each step of the game */
extern const void *step_scenes_data;
#define step_scenes ((const uint8_t *)step_scenes_data)
/* the loads of palettes of each set below 128, four a set: a request's bits pick which of them palette_job_load_sets
   does */
extern const void *palette_sets_data;
#define palette_sets ((const struct palette_load **)palette_sets_data)
/* the loads of palettes of the sets from 128 on, by the number less 128, four a set */
extern const void *palette_sets_high_data;
#define palette_sets_high ((const struct palette_load **)palette_sets_high_data)
/* the maps of the two scrolling tile layers, A then B: each one's lists of map areas by scene */
extern const void *layer_maps_data;
#define layer_maps ((const struct layer_map **)layer_maps_data)
/* layer A's map blocks of each area of the scenes below 128: by scene, then by area */
extern const void *block_scenes_a_data;
#define block_scenes_a ((const struct block_area **)block_scenes_a_data)
/* layer B's map blocks of each area of the scenes below 128: by scene, then by area */
extern const void *block_scenes_b_data;
#define block_scenes_b ((const struct block_area **)block_scenes_b_data)
/* layer A's map blocks of each area of the scenes from 128 on, by the scene less 128, then by area */
extern const void *block_scenes_a_high_data;
#define block_scenes_a_high ((const struct block_area **)block_scenes_a_high_data)
/* layer B's map blocks of each area of the scenes from 128 on, by the scene less 128, then by area */
extern const void *block_scenes_b_high_data;
#define block_scenes_b_high ((const struct block_area **)block_scenes_b_high_data)
/* which tile pictures the layers' tiles show in each area of the scenes below 128: by scene, then by area */
extern const void *layer_modes_data;
#define layer_modes ((const struct layer_mode **)layer_modes_data)
/* which tile pictures the layers' tiles show in each area of the scenes from 128 on, by the scene less 128, then by
   area */
extern const void *layer_modes_high_data;
#define layer_modes_high ((const struct layer_mode **)layer_modes_high_data)
/* the pictures of tiles draw_tile_picture puts in the text layer, by number: where they go, their size and their
   tiles */
extern const void *tile_pictures_data;
#define tile_pictures ((const struct tile_picture_place **)tile_pictures_data)
/* where each scene's list of spawns begins */
extern const void *spawn_list_places_data;
#define spawn_list_places ((const struct spawn ***)spawn_list_places_data)
/* half the speed, in 1/256 of a pixel a frame, at which enemies line up with their target, in depth or across, by
   the rank */
extern const void *enemy_speeds_by_rank_data;
#define enemy_speeds_by_rank ((const uint8_t *)enemy_speeds_by_rank_data)
/* objects in each of the four lists: enemies, list 1, child objects and stage event */
extern const void *object_list_sizes_data;
#define object_list_sizes ((const uint8_t *)object_list_sizes_data)
/* the number of the first object of each of the four lists */
extern const void *object_lists_data;
#define object_lists ((const uint16_t *)object_lists_data)
/* most enemies at once, by the level of the spawns: the players less one plus the difficulty */
extern const void *enemy_limits_by_difficulty_data;
#define enemy_limits_by_difficulty ((const uint8_t *)enemy_limits_by_difficulty_data)
/* what each scene adds to the most enemies at once */
extern const void *extra_enemies_by_scene_data;
#define extra_enemies_by_scene ((const uint8_t *)extra_enemies_by_scene_data)
/* most enemies at once in the cemetery, by the number of players */
extern const void *cemetery_enemy_limits_by_players_data;
#define cemetery_enemy_limits_by_players ((const uint8_t *)cemetery_enemy_limits_by_players_data)
/* most enemies that go after one player: 16 for each count of 2 to 4 players, by the enemies about */
extern const void *attackers_per_player_data;
#define attackers_per_player ((const uint8_t *)attackers_per_player_data)
/* a quarter of a sine wave in 64 steps, 128 at its top, that speeds are taken from by a direction: scaled_sine */
extern const void *sines_data;
#define sines ((const uint8_t *)sines_data)
/* a quarter of a sine wave in 64 steps, 20 at its top: walk_sine gives it times 16, 1.25 pixels a frame at most */
extern const void *walk_sines_data;
#define walk_sines ((const uint8_t *)walk_sines_data)
/* the angle in 256ths of a turn of each slope from 0 to 64 sixty-fourths, up to an eighth of a turn: direction_to */
extern const void *arctangents_data;
#define arctangents ((const uint8_t *)arctangents_data)
/* the speed up, in 1/16 of a pixel a frame, to jump onto a floor by how many steps of 8 pixels it is above:
   set_climb_speed */
extern const void *climb_speeds_data;
#define climb_speeds ((const uint8_t *)climb_speeds_data)
/* animation of an enemy's reaction to a blow, by the object's action: the first two are flinches, the rest knock it
   up */
extern const void *hit_animations_data;
#define hit_animations ((const uint8_t *)hit_animations_data)
/* the floor under a map block's 4 x 4 tiles, 16 bytes a pattern: height in steps of 8, sprite priority in bits 4-5,
   bit 7 none */
extern const void *block_tile_flags_data;
#define block_tile_flags ((const uint8_t *)block_tile_flags_data)


/* numbers the code uses, by name (symbols.txt constant lines) */
#define JOYSTICK_LEFT 0x1
#define JOYSTICK_UP 0x4
#define JOYSTICK 0xF
#define BUTTON_ATTACK 0x10
#define JOYSTICK_AND_ATTACK 0x1F
#define BUTTON_JUMP 0x20
#define JOYSTICK_AND_JUMP 0x2F
#define BUTTONS_ATTACK_JUMP 0x30
#define BUTTONS_START_JUMP 0xA0
#define BUTTONS_START_ATTACK_JUMP 0xB0
#define ALL_BUT_ATTACK 0xEF
/* the sounds: a song, a sound or a sampled voice, as queue_sound takes them */
enum
{
	SOUND_STOP = 0,
	SOUND_RISE = 0x101,
	SOUND_FALL = 0x301,
	SOUND_CONTINUE_COUNT = 0x501,
	SOUND_WAVE_OUT = 0x700,
	SOUND_RESULTS_COUNT = 0x801,
	SOUND_RESULTS_COUNTED = 0xA01,
	SOUND_SCENERY_SHAKES = 0xC01,
	SOUND_MARGE_CLOUD_WANDERS = 0xE00,
	SOUND_SAXOPHONE_VOLLEY = 0xF00,
	SOUND_MARGE_CLOUD_HIT = 0x1000,
	SOUND_BURNS_ROBOT_RAISES_PART = 0x1100,
	SOUND_MACHINE_MOVES = 0x1300,
	SOUND_BIG_DOOR = 0x1400,
	SOUND_SCENERY_RISES = 0x1500,
	SOUND_PLAYER_COMES_IN = 0x1601,
	SOUND_PLAYER_JUMPS = 0x1800,
	SOUND_THROW = 0x1900,
	SOUND_PLAYER_DIES = 0x1A00,
	SOUND_PLAYER_CRASHES = 0x1B00,
	SOUND_DROP = 0x1C00,
	SOUND_SHOT = 0x1D00,
	SOUND_PLAYER_SWINGS = 0x1E00,
	SOUND_HURRY_UP = 0x1F00,
	SOUND_THUD = 0x2000,
	SOUND_DOOR_VANISHES = 0x2200,
	SOUND_ROBOT_SPARKS = 0x2300,
	SOUND_FOOD_EATEN = 0x2401,
	SOUND_DONUT_THROWN = 0x2600,
	SOUND_ROBOT_MOVES = 0x2700,
	SOUND_NINJA_SPLITS = 0x2800,
	SOUND_BONUS_1_BLOW = 0x2900,
	SOUND_MARGE_CLOUD_IDLE = 0x2A01,
	SOUND_STAGE_4_CARD = 0x2C02,
	SOUND_STAGE_6_CARD = 0x3003,
	SOUND_DREAMLAND_BOSS_LEAPS = 0x3800,
	VOICE_FLUNG = 0x3F00,
	VOICE_STUNNED_HARD = 0x3F04,
	VOICE_MAGGIE_MARGE = 0x3F08,
	VOICE_MAGGIE_HOMER = 0x3F09,
	VOICE_MAGGIE_BART = 0x3F0A,
	VOICE_MAGGIE_LISA = 0x3F0B,
	VOICE_EATS = 0x3F0C,
	VOICE_BORED = 0x3F10,
	VOICE_STORY_MARGE = 0x3F14,
	VOICE_STORY_LISA = 0x3F17,
	VOICE_ATTACK = 0x3F20,
	VOICE_HURT = 0x3F24,
	VOICE_HURT_HOMER = 0x3F25,
	VOICE_STUNNED = 0x3F28,
	VOICE_TEAM_MOVE = 0x3F2A,
	VOICE_TEAM_MOVE_2 = 0x3F2B,
	VOICE_BURNS_SEES_MAGGIE = 0x3F2C,
	VOICE_WRESTLER_SHOUTS = 0x3F2D,
	VOICE_READY = 0x3F32,
	VOICE_GO = 0x3F33,
	VOICE_STAGE_8_BOSS_SPEAKS = 0x3F34,
	VOICE_BOSS_ARRIVES = 0x3F35,
	VOICE_BURNS_SPEAKS = 0x3F36,
	VOICE_BEAR_STEPS_OUT = 0x3F37,
	VOICE_BURNS_GLOATS = 0x3F38,
	VOICE_BURNS_HIT = 0x3F39,
	VOICE_FOOTBALL_PLAYER_OUT = 0x3F3A,
	VOICE_STAGE_7_BOSS_BEATEN = 0x3F3B,
	SOUND_COIN = 0x4002,
	SOUND_MARGE_SCENE = 0x4300,
	SOUND_LETTER_TAKEN = 0x4400,
	SOUND_MAGGIE = 0x4500,
	SOUND_STREET_SCENERY = 0x4600,
	SOUND_STAGE_8_BOSS_MOVES = 0x4700,
	SOUND_SHAKE = 0x4800,
	SOUND_BONUS_2_SHAKE = 0x4900,
	SOUND_CAR = 0x4A00,
	SOUND_CLOUD_DEVIL_FLIES = 0x4B00,
	SOUND_LIGHTNING = 0x4C00,
	SOUND_PLAYERS_LEAP_AWAY = 0x4E00,
	SOUND_WALL_BREAKS = 0x4F00,
	SOUND_GHOST_DROPS = 0x5000,
	SOUND_BOMB_LANDS = 0x5200,
	SOUND_SAXOPHONE_HURT = 0x5300,
	SOUND_STAGE_1_CARD = 0x5400,
	SOUND_STAGE_3_CARD = 0x5500,
	SOUND_STAGE_5_CARD = 0x5600,
	SOUND_STAGE_7_CARD = 0x5700,
	SOUND_STAGE_8_CARD = 0x5800,
	SOUND_STORY_TEXT = 0x5900,
	SOUND_HEAVY_MOVEMENT = 0x5A00,
	SOUND_SCROLL_SLOWS_DOWN = 0x5B00,
	SOUND_GORILLA_LEAPS = 0x5C00,
	SOUND_GORILLA_LANDS = 0x5D00,
	SOUND_PLAYER_STUNNED = 0x5E00,
	SOUND_ANIMAL_THROWN = 0x5F00,
	SOUND_DOOR_OPENS = 0x6000,
	SOUND_FIRE_THROWN = 0x6100,
	SOUND_FOOTBALL_PLAYER_CHARGES = 0x6200,
	SOUND_HIT = 0x6300,
	SOUND_HEAVY_THUD = 0x6400,
	SOUND_CRASH = 0x6500,
	SOUND_KRUSTY_BALLOON_HIT = 0x6501,
	SOUND_BOSS_HIT = 0x6600,
	SOUND_BOSS_CRIES = 0x6700,
	SOUND_BOSS_IDLE = 0x6800,
	SOUND_WRESTLER_HURT = 0x6900,
	SOUND_SWING = 0x6A00,
	SOUND_TEACUP_LANDS = 0x6B00,
	SOUND_BURST = 0x6C00,
	SOUND_FOOTBALL_THROWN = 0x6D00,
	SOUND_BREAKS_IN_PIECES = 0x6E00,
	SOUND_EXPLOSION = 0x6F00,
	SOUND_BEAR_BREAKS_OUT = 0x7000,
	SOUND_DREAMLAND_BOSS_BURSTS = 0x7100,
	SOUND_BUZZING = 0x7200,
	SOUND_BEAR_STARTS_OFF = 0x7300,
	SOUND_BEAR_ROARS = 0x7400,
	SOUND_BEAR_WALKS = 0x7500,
	SOUND_CHARGE = 0x7600,
	SOUND_SAXOPHONE_FALLS = 0x7700,
	SOUND_BOSS_LAUGHS = 0x7900,
	SOUND_LIFT = 0x7A00,
	SOUND_ZOMBIE_RISES = 0x7B00,
	SOUND_BURNS_ROBOT_WINDS_UP = 0x7D00,
	SOUND_STAGE_5_END = 0x7E00,
	SOUND_CONTINUE_OVER = 0x7F00,
	SONG_ATTRACT = 0x8000,
	SONG_STAGE_1 = 0x8100,
	SONG_STAGE_2 = 0x8200,
	SONG_AFTER_STAGE_7 = 0x8300,
	SONG_STAGE_3 = 0x8400,
	SONG_STAGE_4 = 0x8500,
	SONG_STAGE_5 = 0x8600,
	SONG_BONUS_START = 0x8700,
	SONG_BONUS_END = 0x8800,
	SONG_BONUS_1 = 0x8900,
	SONG_BONUS_2 = 0x8A00,
	SONG_ENDING = 0x8B00,
	SONG_STAGE_4_BOSS = 0x8C00,
	SONG_STAGE_2_BOSS = 0x8D00,
	SONG_STAGE_5_BOSS = 0x8E00,
	SONG_STAGE_1_BOSS = 0x8F00,
	SONG_NAME_ENTRY = 0x9000,
	SONG_GAME_START = 0x9100,
	SONG_GAME_OVER = 0x9200,
	SONG_STAGE_7 = 0x9300,
	SONG_STAGE_3_PART_1_END = 0x9400,
	SONG_AFTER_STAGES_1_AND_5 = 0x9500,
	SONG_AREA_CLEAR = 0x9600,
	SONG_AFTER_STAGE_4 = 0x9700,
	SONG_BOSS_DEFEATED = 0x9800,
	SONG_STAGE_8_PART_2 = 0x9900,
	SONG_AFTER_STAGE_5 = 0x9A00,
	SONG_STAGE_7_ALIENS = 0x9B00,
	SONG_STAGE_7_BOSS = 0x9C00,
	SONG_STAGE_7_JAPAN = 0x9D00,
	SONG_AFTER_STAGE_2 = 0x9E00,
	SONG_AFTER_BONUS_2 = 0xA000,
	SONG_CONTINUE = 0xA100,
	SONG_STAGE_6 = 0xA400,
	SONG_STAGE_6_BOSS = 0xA500,
	SONG_STAGE_3_PART_2 = 0xA700,
	SONG_STAGE_3_BOSS_AND_STAGE_8 = 0xA800,
	SONG_STAGE_8_BOSS = 0xAA00,
	SONG_AFTER_STAGE_6 = 0xAB00,
	SONG_FINAL_BOSS = 0xAC00,
	SONG_AFTER_BONUS_1 = 0xAD00,
	SOUND_FADE_OUT = 0xFD00,
	SOUND_NONE = 0xFFFF,
};
/* an object's flags */
#define OBJECT_ATTACKING 0x2
#define OBJECT_INVULNERABLE 0x4
#define OBJECT_IN_AIR 0x8
#define OBJECT_ZOOMED 0x10
#define OBJECT_WAS_HIT 0x20
#define OBJECT_HITTABLE 0x40
#define OBJECT_SHOWN 0x80
enum
{
	OBJECT_FREE = 0,
	OBJECT_LENDS_SPRITES = 1,
	OBJECT_HIDDEN = 4,
};
/* how an object's animation goes */
#define ANIMATION_ENDED 0x1
#define ANIMATION_MARK 0x2
#define ANIMATION_HELD 0x40
#define ANIMATION_DRAW_NOW 0x80
/* an object's animation: its number, and whether it starts again */
#define ANIMATION_RESTART 0x80
/* an object's sprite attributes */
#define OBJECT_PRIORITY_1 0x10
#define OBJECT_PRIORITY_2 0x20
#define OBJECT_PRIORITY 0x30
#define OBJECT_PRIORITY_3 0x30
#define OBJECT_FACES_LEFT 0x40
#define OBJECT_OWN_COLOUR 0x80
/* an object's priority, alone */
#define OBJECT_PRIORITY 0x30
/* an enemy's points, and the player who gets them */
#define POINTS_PLAYER 0x30
#define POINTS_FOR_NO_ONE 0x40
#define POINTS_DUE 0x80
/* the shadow of an object, and the player it is of */
#define SHADOW 0xF
#define OF_PLAYER 0x30
#define OF_NO_PLAYER 0x40
/* what is in the way of an enemy */
#define BLOCKED_EVERYWHERE 0x8
#define BLOCKED_BEFORE 0x10
#define BLOCKED_BY_FLOOR 0x20
#define BLOCKED_IN_AIR 0x40
#define BLOCKED_BY_WALL 0x80
/* whose fight an enemy has */
enum
{
	ENEMY_CLASS_NONE = 0,
	ENEMY_CLASS_GOON = 1,
	ENEMY_CLASS_FAT_GOON = 2,
};
/* what an attack does to whom it hits; the touches of what is picked up are negative */
enum
{
	TOUCH_ITEM = -12,
	TOUCH_ITEM_2 = -11,
	TOUCH_WEAPON = -10,
	TOUCH_WEAPON_2 = -9,
	TOUCH_WEAPON_3 = -8,
	TOUCH_FOOD = -7,
	TOUCH_FOOD_2 = -6,
	TOUCH_FOOD_3 = -5,
	TOUCH_FOOD_4 = -4,
	HIT_NONE = 0,
	HIT_BLOW = 1,
	HIT_HEAVY_BLOW = 2,
	HIT_GRAB = 3,
	HIT_STUN = 4,
	HIT_STUN_2 = 5,
	HIT_KNOCK_AWAY = 6,
	HIT_SQUASH = 7,
	HIT_FLING = 8,
	HIT_KNOCK_DOWN = 9,
	HIT_KNOCK_UP = 0xA,
	HIT_POSE = 0xD,
	HIT_BOUNCE_AWAY = 0xE,
	HIT_FLINCH = 0x11,
	HIT_FLINCH_HARD = 0x12,
	HIT_SEND_FLYING = 0x13,
	HIT_KNOCK_BACK = 0x14,
};
/* the kinds of objects: the set of animations each is drawn with */
enum
{
	KIND_MARGE = 0,
	KIND_HOMER = 1,
	KIND_BART = 2,
	KIND_LISA = 3,
	KIND_HIT_SPARKS = 4,
	KIND_OBSTACLES = 5,
	KIND_BROOM = 6,
	KIND_HAMMER = 7,
	KIND_SLINGSHOT = 8,
	KIND_FOOD = 9,
	KIND_MARGE_PORTRAIT = 0xA,
	KIND_HOMER_PORTRAIT = 0xB,
	KIND_BART_PORTRAIT = 0xC,
	KIND_LISA_PORTRAIT = 0xD,
	KIND_SCREEN_PIECES = 0xE,
	KIND_STAGE_SCENERY = 0xF,
	KIND_MOES_AND_GORGE_SCENERY = 0x10,
	KIND_MAGGIE = 0x11,
	KIND_CHANNEL_6_SCENERY = 0x12,
	KIND_BOSS_DOORS_AND_RUBBLE = 0x13,
	KIND_FAMILY = 0x14,
	KIND_GOON = 0x80,
	KIND_FAT_GOON = 0x81,
	KIND_GOON_WITH_UMBRELLA = 0x82,
	KIND_GOON_WITH_SHOVEL = 0x83,
	KIND_GOON_WITH_HAT = 0x84,
	KIND_FAT_GOON_WITH_MALLET = 0x85,
	KIND_DOG = 0x86,
	KIND_WOMAN_IN_APRON = 0x87,
	KIND_FAT_GOON_IN_TEACUP = 0x88,
	KIND_SQUIRREL = 0x89,
	KIND_WOMAN_IN_GREEN = 0x8A,
	KIND_BIRD = 0x8B,
	KIND_BARNEY = 0x8C,
	KIND_LUMBERJACK = 0x8D,
	KIND_BELLY_DANCER = 0x8E,
	KIND_ROBOT = 0x8F,
	KIND_FIREMAN_GOON = 0x90,
	KIND_ZOMBIE = 0x91,
	KIND_FOOTBALL_PLAYER = 0x92,
	KIND_KID_IN_SUNGLASSES = 0x93,
	KIND_WRESTLER = 0x94,
	KIND_RABBIT = 0x95,
	KIND_CLOWN_ON_BALL = 0x96,
	KIND_GRABBING_ZOMBIE = 0x97,
	KIND_ONE_EARED_RABBIT = 0x98,
	KIND_CLOWN_ON_BALL_2 = 0x99,
	KIND_GHOST_ON_ROPE = 0x9A,
	KIND_GHOST = 0x9B,
	KIND_SMITHERS = 0x9C,
	KIND_KRUSTY_BALLOON = 0x9D,
	KIND_MOE = 0x9E,
	KIND_GORILLA = 0x9F,
	KIND_BLUEBIRD = 0xA0,
	KIND_NINJA = 0xA1,
	KIND_BEAR = 0xA2,
	KIND_KABUKI_WARRIOR = 0xA3,
	KIND_KRUSTY_TOYS_HELICOPTER = 0xA4,
	KIND_GIRL_WITH_FOOD = 0xA5,
	KIND_NELSON = 0xA6,
	KIND_MILHOUSE = 0xA7,
	KIND_SKINNER = 0xA8,
	KIND_SIDESHOW_BOB = 0xA9,
	KIND_POSTERS = 0xAA,
	KIND_DRINK_VENDOR = 0xAB,
	KIND_BURGER_EATER = 0xAC,
	KIND_HURRY_UP = 0xAE,
	KIND_BOULDER = 0xAF,
	KIND_SPEECH_BALLOONS = 0xB0,
	KIND_SPEECH_BALLOONS_2 = 0xB1,
	KIND_CAGED_GORILLA = 0xB2,
	KIND_KENT_BROCKMAN = 0xB3,
	KIND_OCTOPUS = 0xB4,
	KIND_SCHOOLBOY_WITH_BOOKS = 0xB5,
	KIND_WALKING_DONUT = 0xB7,
	KIND_FLYING_SAXOPHONE = 0xB8,
	KIND_MARGE_CLOUD = 0xB9,
	KIND_BUBBLES = 0xBA,
	KIND_BUBBLES_2 = 0xBB,
	KIND_KNIGHT = 0xBC,
	KIND_KNIGHT_2 = 0xBD,
	KIND_KNIGHT_3 = 0xBE,
	KIND_KNIGHT_4 = 0xBF,
	KIND_KNIGHT_5 = 0xC0,
	KIND_KNIGHT_6 = 0xC1,
	KIND_GRIM_REAPER = 0xC2,
	KIND_GANGSTER = 0xC3,
	KIND_GANGSTER_2 = 0xC4,
	KIND_DOG_2 = 0xC5,
	KIND_CRYPT_SLAB = 0xC6,
	KIND_CLOUD_DEVIL = 0xC7,
	KIND_POINTING_HAND = 0xC8,
	KIND_PATTY_AND_SELMA = 0xC9,
	KIND_GRANDPA = 0xCA,
	KIND_BLEEDING_GUMS_MURPHY = 0xCB,
	KIND_BURNS_ROBOT = 0xCC,
	KIND_BURNS_ROBOT_2 = 0xCD,
	KIND_BURNS_ROBOT_3 = 0xCE,
	KIND_FROG = 0xCF,
	KIND_BUBBLES_3 = 0xD0,
	KIND_DREAMLAND_BOSS_BALLS = 0xD1,
	KIND_BURNS_ROBOT_4 = 0xD2,
	KIND_MR_BURNS = 0xD3,
	KIND_BURNS_ROBOT_5 = 0xD4,
	KIND_NUMBERS = 0xD5,
	KIND_CRAWLING_MAN = 0xD6,
	KIND_ITCHY_AND_SCRATCHY_HEADS = 0xD7,
};
/* the controls */
#define JOYSTICK_RIGHT 0x2
/* the modes of the program */
enum
{
	MODE_TEST = 0,
	MODE_ATTRACT = 1,
	MODE_GAME = 2,
};
/* whether a player is in the game */
enum
{
	PLAY_STATUS_OUT = 0,
	PLAY_STATUS_CONTINUING = 1,
	PLAY_STATUS_PLAYING = 2,
};
/* the stages' scenes */
enum
{
	SCENE_STAGE_1 = 0,
	SCENE_STAGE_2 = 1,
	SCENE_FOREST = 3,
	SCENE_CEMETERY = 4,
	SCENE_STAGE_4 = 5,
	SCENE_STAGE_5 = 6,
	SCENE_STAGE_6 = 8,
	SCENE_STAGE_7 = 9,
	SCENE_STAGE_8 = 0xB,
};
/* the maps the tile layers are drawn from */
enum
{
	MAP_ATTRACT = 0,
	MAP_HIGH_SCORES = 2,
	MAP_NAME_ENTRY = 3,
	MAP_PORTRAITS = 0x80,
	MAP_STORY_1 = 0x81,
	MAP_STAGE_1 = 0x82,
	MAP_BONUS_1 = 0x83,
	MAP_STAGE_2 = 0x84,
	MAP_FOREST = 0x86,
	MAP_CEMETERY = 0x87,
	MAP_STAGE_4 = 0x88,
	MAP_STAGE_5 = 0x89,
	MAP_STAGE_6 = 0x8A,
	MAP_BONUS_2 = 0x8B,
	MAP_STAGE_7 = 0x8C,
	MAP_STAGE_8 = 0x8D,
	MAP_ENDING = 0x8E,
};
/* what is asked of the palettes */
enum
{
	PALETTE_REQUEST_NONE = 0,
	PALETTE_REQUEST_SETS = 1,
	PALETTE_REQUEST_EFFECT = 2,
	PALETTE_REQUEST_BACKGROUND_COLOUR = 3,
	PALETTE_REQUEST_DARKEN = 4,
	PALETTE_REQUEST_BRIGHTEN = 5,
	PALETTE_REQUEST_WHITE_FLASH = 6,
	PALETTE_REQUEST_CLEAR = 7,
	PALETTE_REQUEST_SHADE = 8,
};
/* the states a hit puts any object in */
enum
{
	OBJECT_BEATEN = 0xFE,
	OBJECT_HURT = 0xFF,
};
/* bonus_1_contest: game.scene_state */
enum
{
	BONUS_1_CONTEST_START = 0,
	BONUS_1_CONTEST_PLAY = 1,
	BONUS_1_FINISH = 2,
};
/* bonus_2_contest: game.bonus_2_state */
enum
{
	BONUS_2_START_MUSIC = 0,
	BONUS_2_INTRO_SET_UP = 1,
	BONUS_2_INTRO_TRY = 2,
	BONUS_2_SET_UP = 3,
	BONUS_2_COUNTDOWN = 4,
	BONUS_2_YELL = 5,
	BONUS_2_RESULTS = 6,
	BONUS_2_END = 7,
};
/* wrestler_update: object.state */
enum
{
	WRESTLER_ENTRANCE = 0,
	WRESTLER_WALK = 1,
	WRESTLER_PUNCH = 2,
	WRESTLER_GUARD = 3,
	WRESTLER_JUMP = 4,
	WRESTLER_JUMP_2 = 5,
	WRESTLER_IDLE = 6,
	WRESTLER_WAIT_TARGET_UP = 7,
	WRESTLER_BEATEN = 253,
	WRESTLER_KNOCKED_DOWN = 254,
	WRESTLER_FLINCH = 255,
};
/* bonus_1_intro: game.scene_state */
enum
{
	BONUS_1_INTRO_PAN = 0,
	BONUS_1_INTRO_SET_UP = 1,
	BONUS_1_INTRO_SHOW_HOW = 2,
};
/* speech_balloon_update: object.state */
enum
{
	SPEECH_BALLOON_START = 0,
	SPEECH_BALLOON_FOLLOW = 1,
};
/* bonus_1_contest_start: game.scene_substate */
enum
{
	BONUS_1_CONTEST_SET_UP = 0,
	BONUS_1_CONTEST_READY = 1,
};
/* bonus_1_contest_play: game.scene_substate */
enum
{
	BONUS_1_START_MUSIC = 0,
	BONUS_1_BLOW_UNTIL_DONE = 1,
};
/* bonus_1_finish: game.scene_substate */
enum
{
	BONUS_1_FINISH_MUSIC = 0,
	BONUS_1_RESULTS = 1,
	BONUS_1_TOP_UP_BALLOONS = 2,
	BONUS_1_FLY_AWAY = 3,
	BONUS_1_END = 4,
};
/* bonus_1_flight: object.bonus_1.flight */
enum
{
	BONUS_1_FLY = 0,
	BONUS_1_POPPED = 1,
};
/* bonus_1_fly: object.bonus_1.flight_step */
enum
{
	BONUS_1_TAKE_OFF = 0,
	BONUS_1_LIFT_OFF = 1,
	BONUS_1_SPEED_UP = 2,
	BONUS_1_RISE = 3,
};
/* bonus_1_popped: object.bonus_1.flight_step */
enum
{
	BONUS_1_POP = 0,
	BONUS_1_FALL = 1,
	BONUS_1_LIE = 2,
	BONUS_1_FALL_DONE = 3,
};
/* bonus_pan: game.step_subphase */
enum
{
	BONUS_PAN_START = 0,
	BONUS_PAN_UP = 1,
};
/* bonus_blink_hints: what it is asked for */
enum
{
	BONUS_HIDE_HINTS = 0,
	BONUS_SHOW_HINTS_1 = 1,
	BONUS_HIDE_HINTS_2 = 2,
	BONUS_SHOW_HINTS_2 = 3,
};
/* bonus_title: game.bonus_title_step */
enum
{
	BONUS_TITLE_WAIT = 0,
	BONUS_TITLE_SHOW = 1,
	BONUS_TITLE_DONE = 2,
};
/* bonus_2_player: object.bonus_2.reaction */
enum
{
	BONUS_2_WAIT_START = 0,
	BONUS_2_LEVEL = 1,
	BONUS_2_NOT_FULL = 2,
	BONUS_2_NOT_FULL_2 = 3,
	BONUS_2_NOT_FULL_3 = 4,
	BONUS_2_NOT_FULL_4 = 5,
	BONUS_2_END_POSE = 6,
	BONUS_2_FULL = 7,
	BONUS_2_SHAKE = 8,
	BONUS_2_SQUASH = 9,
	BONUS_2_METER_JUMPS = 10,
	BONUS_2_BOUNCE = 11,
};
/* bonus_results: game.bonus_results_state */
enum
{
	BONUS_RESULTS_START = 0,
	BONUS_RESULTS_FIRST = 1,
	BONUS_RESULTS_SECOND = 2,
	BONUS_RESULTS_THIRD = 3,
	BONUS_RESULTS_FOURTH = 4,
	BONUS_RESULTS_WAIT = 5,
	BONUS_RESULTS_WAIT_COUNT = 6,
	BONUS_RESULTS_COUNT_POINTS = 7,
};
/* wrestler_beaten: object.action */
enum
{
	WRESTLER_BEATEN_WAIT = 0,
	WRESTLER_BLINK_OUT = 1,
};
/* wrestler_knocked_down: object.action */
enum
{
	WRESTLER_FALL = 0,
	WRESTLER_LIE = 1,
	WRESTLER_GET_UP = 2,
};
/* wrestler_flinch: object.action */
enum
{
	WRESTLER_FLINCH_WAIT = 0,
	WRESTLER_FLINCH_LAND = 1,
};
/* wrestler_entrance: object.action */
enum
{
	WRESTLER_PUT_IN = 0,
	WRESTLER_ENTRANCE_DROP = 1,
	WRESTLER_ENTRANCE_POSE = 2,
	WRESTLER_ENTRANCE_STEP_OUT = 3,
	WRESTLER_ENTRANCE_LAND = 4,
	WRESTLER_ENTRANCE_STAND = 5,
	WRESTLER_ENTRANCE_SHOUT = 6,
	WRESTLER_ENTRANCE_END = 7,
};
/* wrestler_punch: object.action */
enum
{
	WRESTLER_PUNCH_WIND_UP = 0,
	WRESTLER_PUNCH_STRIKE = 1,
	WRESTLER_PUNCH_RECOVER = 2,
};
/* wrestler_jump: object.action */
enum
{
	WRESTLER_JUMP_RISE = 0,
	WRESTLER_JUMP_LAND = 1,
	WRESTLER_JUMP_RECOVER = 2,
	WRESTLER_JUMP_END = 3,
};
/* wrestler_idle: object.action */
enum
{
	WRESTLER_IDLE_LOOK = 0,
	WRESTLER_IDLE_END = 1,
};
/* name_entry: game.name_entry_state */
enum
{
	NAME_ENTRY_SET_UP = 0,
	NAME_ENTRY_TYPE_INITIALS = 1,
	NAME_ENTRY_LINGER = 2,
};
/* ending: game.scene_state */
enum
{
	ENDING_SET_UP = 0,
	ENDING_SHOW_FAMILY = 1,
	ENDING_ROLL_CREDITS = 2,
	ENDING_TOSS = 3,
	ENDING_CATCH = 4,
	ENDING_FADE_START = 5,
	ENDING_FADE = 6,
};
/* stage_7_boss_update: object.state */
enum
{
	STAGE_7_BOSS_ENTRANCE = 0,
	STAGE_7_BOSS_WALK = 1,
	STAGE_7_BOSS_ATTACK = 2,
	STAGE_7_BOSS_CHARGE = 3,
	STAGE_7_BOSS_JUMP_AWAY = 4,
	STAGE_7_BOSS_IDLE = 5,
	STAGE_7_BOSS_WAIT_TARGET_UP = 6,
	STAGE_7_BOSS_BEATEN = 253,
	STAGE_7_BOSS_KNOCKED_DOWN = 254,
	STAGE_7_BOSS_FLINCH = 255,
};
/* stage_7_boss_door_update: object.state */
enum
{
	STAGE_7_BOSS_DOOR_IDLE = 0,
	STAGE_7_BOSS_DOOR_MOVE = 1,
	STAGE_7_BOSS_DOOR_MOVE_2 = 2,
	STAGE_7_BOSS_DOOR_MOVE_3 = 3,
	STAGE_7_BOSS_DOOR_MOVE_4 = 4,
	STAGE_7_BOSS_DOOR_MOVE_5 = 5,
	STAGE_7_BOSS_DOOR_MOVE_6 = 6,
	STAGE_7_BOSS_DOOR_LET_IN = 7,
};
/* stage_7_boss_beaten: object.action */
enum
{
	STAGE_7_BOSS_BEATEN_WAIT = 0,
	STAGE_7_BOSS_BLINK_OUT = 1,
};
/* stage_7_boss_knocked_down: object.action */
enum
{
	STAGE_7_BOSS_FALL = 0,
	STAGE_7_BOSS_LIE = 1,
	STAGE_7_BOSS_GET_UP = 2,
};
/* stage_7_boss_flinch: object.action */
enum
{
	STAGE_7_BOSS_FLINCH_WAIT = 0,
	STAGE_7_BOSS_FLINCH_LAND = 1,
};
/* stage_7_boss_entrance: object.action */
enum
{
	STAGE_7_BOSS_PUT_IN = 0,
	STAGE_7_BOSS_START_ENTRANCE = 1,
	STAGE_7_BOSS_MOVE_DOORS = 2,
	STAGE_7_BOSS_STEP_FORWARD = 3,
	STAGE_7_BOSS_ARRIVE = 4,
	STAGE_7_BOSS_ENTRANCE_POSE = 5,
	STAGE_7_BOSS_ENTRANCE_END = 6,
};
/* stage_7_boss_attack: object.action */
enum
{
	STAGE_7_BOSS_WIND_UP = 0,
	STAGE_7_BOSS_STRIKE = 1,
	STAGE_7_BOSS_RECOVER = 2,
};
/* stage_7_boss_charge: object.action */
enum
{
	STAGE_7_BOSS_CHARGING = 0,
	STAGE_7_BOSS_CHARGE_END = 1,
};
/* stage_7_boss_jump_away: object.action */
enum
{
	STAGE_7_BOSS_JUMP_RISE = 0,
	STAGE_7_BOSS_JUMP_LAND = 1,
	STAGE_7_BOSS_JUMP_END = 2,
};
/* stage_7_boss_door_move: object.action */
enum
{
	STAGE_7_BOSS_DOOR_START_MOVE = 0,
	STAGE_7_BOSS_DOOR_MOVING = 1,
};
/* stage_7_boss_door_let_in: object.action */
enum
{
	STAGE_7_BOSS_DOOR_OPEN = 0,
	STAGE_7_BOSS_DOOR_WAIT_SHUT = 1,
};
/* stage_1_end: game.scene_state */
enum
{
	STAGE_1_END_START = 0,
	STAGE_1_END_PUT_POLICE_CAR = 1,
	STAGE_1_END_MOVE_POLICE_CAR = 2,
	STAGE_1_END_WAIT = 3,
	STAGE_1_END_CAR_SOUND = 4,
};
/* stage_2_end: game.scene_state */
enum
{
	SCENE_CLEAR = 0,
	STAGE_2_END_SET_UP = 1,
	STAGE_END_JUMP_AWAY = 2,
	STAGE_2_END_SHOW_AREA_3 = 3,
	STAGE_2_END_PUT_PLAYERS = 4,
	STAGE_2_END_PLAYERS_SWAY = 5,
	STAGE_2_END_PLAYERS_SWAY_2 = 6,
	SCENE_END = 7,
};
/* stage_5_end: game.scene_state */
enum
{
	STAGE_5_END_SET_UP = 1,
	STAGE_5_END_SHOW_PLAYERS = 3,
	STAGE_5_END_FADE = 4,
	STAGE_5_END_FINISH = 5,
};
/* post_bonus_2_scene: game.scene_state */
enum
{
	POST_BONUS_2_SCENE_SET_UP = 0,
	POST_BONUS_2_SCENE_SHOW = 1,
	POST_BONUS_2_SCENE_WAIT = 2,
	POST_BONUS_2_SCENE_PAN = 3,
	POST_BONUS_2_SCENE_FINISH = 4,
};
/* stage_7_scene: game.scene_state */
enum
{
	STAGE_7_SCENE_SET_UP = 0,
	STAGE_7_SCENE_WAIT_SCROLL = 1,
	STAGE_7_SCENE_WAIT_SIGNAL = 2,
	STAGE_7_SCENE_LIFT = 3,
};
/* stage_7_scene: game.scene_substate */
enum
{
	STAGE_7_SCENE_WAIT_TRAIN = 0,
	STAGE_7_SCENE_PUT_CHAIN = 1,
	STAGE_7_SCENE_MOVE_CHAIN = 2,
	STAGE_7_SCENE_CHAIN_DONE = 3,
};
/* stage_7_end: game.scene_state */
enum
{
	STAGE_7_END_SET_UP = 0,
	STAGE_7_END_SHOW = 1,
	STAGE_7_END_BOARD = 2,
	STAGE_7_END_TAKE_OFF = 3,
	STAGE_7_END_SLOW_DOWN = 4,
	STAGE_7_END_FINISH = 5,
};
/* stage_8_end: game.scene_state */
enum
{
	STAGE_8_END_SET_UP = 0,
	STAGE_8_END_SHOW = 1,
	STAGE_8_END_HOLD = 2,
	STAGE_8_END_SWITCH_VIEW = 3,
	STAGE_8_END_SHOW_RUBBLE = 4,
	STAGE_8_END_REUNION = 5,
	STAGE_8_END_RUN_FAMILY = 6,
	STAGE_8_END_FINISH = 7,
};
/* stage_8_start: game.scene_state */
enum
{
	STAGE_8_START_SET_UP = 0,
	STAGE_8_START_SHOW = 1,
	STAGE_8_START_DESCEND = 2,
	STAGE_8_START_STOP = 3,
	STAGE_8_START_LANDING = 4,
	STAGE_8_START_RUN_OFF = 5,
	STAGE_8_START_WAIT_END = 6,
};
/* stage_6_end: game.scene_state */
enum
{
	STAGE_6_END_START = 0,
	STAGE_6_END_EFFECT = 1,
	STAGE_6_END_FINISH = 2,
};
/* stage_6_wake: game.scene_state */
enum
{
	STAGE_6_WAKE_SET_UP = 0,
	STAGE_6_WAKE_SHOW_PLAYERS = 1,
	STAGE_6_WAKE_START = 2,
	STAGE_6_WAKE_WAVE = 3,
};
/* stage_end_jump_away: game.scene_substate */
enum
{
	STAGE_END_PUT_JUMPERS = 0,
	STAGE_END_RUN_JUMPERS = 1,
};
/* stage_end_run_jumpers: object.type */
enum
{
	STAGE_END_JUMPER_WAIT = 0,
	STAGE_END_JUMPER_FLY = 1,
	STAGE_END_JUMPER_LAST_LEG = 2,
	STAGE_END_JUMPER_VANISH = 3,
};
/* stage_5_end_finish: game.dream_wave_step */
enum
{
	DREAM_WAVE_START = 0,
	DREAM_WAVE_GROW = 1,
	DREAM_WAVE_KEEP = 2,
};
/* stage_8_start_run_players: object.state */
enum
{
	STAGE_8_START_PLAYER_RIDE = 0,
	STAGE_8_START_PLAYER_DROP = 1,
	STAGE_8_START_PLAYER_LOOK = 2,
	STAGE_8_START_PLAYER_TURN = 3,
	STAGE_8_START_PLAYER_RUN = 4,
	STAGE_8_START_PLAYER_GONE = 5,
};
/* stage_8_end_run_family: object.state */
enum
{
	STAGE_8_END_ACTOR_REST = 0,
	STAGE_8_END_WALKER = 1,
	STAGE_8_END_MAGGIE_TAKER = 2,
	STAGE_8_END_EXTRA = 3,
	STAGE_8_END_SLOW_EXTRA = 4,
};
/* stage_8_end_walker: object.action */
enum
{
	STAGE_8_END_ACTOR_START = 0,
	STAGE_8_END_WALKER_GO = 1,
	STAGE_8_END_WALKER_ARRIVE = 2,
	STAGE_8_END_ACTOR_DONE = 3,
};
/* stage_8_end_extra: object.action */
enum
{
	STAGE_8_END_EXTRA_GO = 1,
	STAGE_8_END_EXTRA_ARRIVE = 2,
};
/* stage_8_end_slow_extra: object.action */
enum
{
	STAGE_8_END_SLOW_EXTRA_GO = 1,
};
/* stage_8_end_maggie_taker: object.action */
enum
{
	STAGE_8_END_TAKER_WAIT = 0,
	STAGE_8_END_TAKE_MAGGIE = 1,
	STAGE_8_END_HOLDING_MAGGIE = 2,
	STAGE_8_END_TAKER_DONE = 3,
};
/* dream_wave_fade_out: game.dream_wave_step */
enum
{
	DREAM_WAVE_START_FULL = 0,
	DREAM_WAVE_HOLD = 1,
	DREAM_WAVE_SHRINK = 2,
	DREAM_WAVE_DONE = 3,
};
/* krusty_balloon: object.state */
enum
{
	KRUSTY_BALLOON_COME_IN = 0,
	KRUSTY_BALLOON_CHASE = 1,
	KRUSTY_BALLOON_ATTACK = 2,
	KRUSTY_BALLOON_VOLLEY = 3,
	KRUSTY_BALLOON_STOMPING = 4,
	KRUSTY_BALLOON_WAIT_FOR_TARGET = 5,
	KRUSTY_BALLOON_BEATEN = 253,
	KRUSTY_BALLOON_KNOCKED_UP = 254,
	KRUSTY_BALLOON_FLINCH = 255,
};
/* krusty_balloon_shot: object.state */
enum
{
	KRUSTY_BALLOON_SHOT_FLY = 0,
	KRUSTY_BALLOON_SHOT_DRIFT = 1,
	KRUSTY_BALLOON_SHOT_OPEN = 2,
	KRUSTY_BALLOON_SHOT_FALL = 3,
	KRUSTY_BALLOON_SHOT_VANISH = 255,
};
/* story_1: game.scene_state */
enum
{
	STORY_1_SET_UP_STREET = 0,
	STORY_1_STREET = 1,
	STORY_1_REDRAW = 2,
	STORY_1_RISE = 3,
	STORY_1_PAN = 4,
	STORY_1_END = 5,
};
/* boss_door: object.state */
enum
{
	BOSS_DOOR_SET_UP = 0,
	BOSS_DOOR_CLOSED = 1,
	BOSS_DOOR_OPEN = 2,
};
/* boss_door_stage_8: object.state */
enum
{
	BOSS_DOOR_STAGE_8_SET_UP = 0,
};
/* cemetery_scroll_update: game.stage_scroll_step */
enum
{
	CEMETERY_SCROLL_START = 0,
	CEMETERY_SCROLL_SPEED_UP = 1,
	CEMETERY_SCROLL_CRUISE = 2,
	CEMETERY_SCROLL_SLOW_DOWN = 3,
	CEMETERY_PUT_IN_BOSS = 4,
	CEMETERY_FOLLOW_CAMERA = 5,
};
/* stage_5_scroll: game.stage_scroll_step */
enum
{
	STAGE_5_NEXT_PART = 0,
	STAGE_5_NEXT_PART_2 = 1,
	STAGE_5_NEXT_PART_3 = 2,
	STAGE_5_NEXT_PART_4 = 3,
	STAGE_5_NEXT_PART_5 = 4,
	STAGE_5_NEXT_PART_6 = 5,
	STAGE_5_NEXT_PART_7 = 6,
	STAGE_5_NEXT_PART_8 = 7,
	STAGE_5_SCROLL_END = 8,
};
/* screen_shake: game.screen_shake_on */
enum
{
	SCREEN_SHAKE_NONE = 0,
	SCREEN_SHAKE_BY_KIND = 1,
};
/* camera_check_x: camera_check.kind */
enum
{
	CAMERA_STOP_AT_X_LEFT = 0,
	CAMERA_DROP_PUSH_X = 1,
	CAMERA_X_FREE_LEFT = 2,
	CAMERA_X_FOLLOWS_Y_DOWN = 3,
	CAMERA_X_FOLLOWS_Y_UP = 4,
};
/* camera_check_x: camera_check.kind */
enum
{
	CAMERA_STOP_AT_X = 0,
	CAMERA_NEXT_ENTRY_AT_X = 2,
};
/* camera_check_y: camera_check.kind */
enum
{
	CAMERA_Y_FREE_UP = 0,
	CAMERA_STOP_AT_Y_UP = 1,
	CAMERA_DROP_PUSH_Y = 2,
	CAMERA_Y_FREE = 3,
};
/* camera_check_y: camera_check.kind */
enum
{
	CAMERA_Y_FREE_DOWN = 0,
	CAMERA_STOP_AT_Y = 1,
};
/* camera_next_entry: camera_check.kind */
enum
{
	CAMERA_ENTRY_START_NONE = 0,
	CAMERA_MOVE_TO_LAST_ENTRY_X = 1,
	CAMERA_ENTRY_START_NONE_2 = 2,
	CAMERA_ENTRY_START_GOING_UP = 3,
	CAMERA_ENTRY_START_GOING_DOWN = 4,
};
/* camera_scale_move: what it is asked for */
enum
{
	CAMERA_SCALE_NONE = 0,
	CAMERA_SCALE_DOUBLE = 2,
	CAMERA_SCALE_QUADRUPLE = 3,
	CAMERA_SCALE_QUARTER = 253,
	CAMERA_SCALE_HALF = 254,
};
/* krusty_balloon_beaten: object.krusty_balloon.step */
enum
{
	KRUSTY_BALLOON_SWELL = 0,
	KRUSTY_BALLOON_BEATEN_WAIT = 1,
	KRUSTY_BALLOON_WAIT_FOR_PLAYERS = 2,
	KRUSTY_BALLOON_FALL_AND_LAND = 3,
};
/* krusty_balloon_knocked_up: object.krusty_balloon.step */
enum
{
	KRUSTY_BALLOON_FLY_UP = 0,
	KRUSTY_BALLOON_KNOCKED_UP_STOMP = 1,
};
/* krusty_balloon_come_in: object.krusty_balloon.step */
enum
{
	KRUSTY_BALLOON_APPEAR = 0,
	KRUSTY_BALLOON_RISE = 1,
	KRUSTY_BALLOON_DRIFT_AWAY = 2,
	KRUSTY_BALLOON_DRIFT_BACK = 3,
	KRUSTY_BALLOON_LAND = 4,
	KRUSTY_BALLOON_BOUNCE_UP = 5,
};
/* krusty_balloon_bounce_up: object.krusty_balloon.squash_step */
enum
{
	KRUSTY_BALLOON_REBOUND = 0,
	KRUSTY_BALLOON_REBOUND_END = 1,
};
/* krusty_balloon_attack: object.krusty_balloon.step */
enum
{
	KRUSTY_BALLOON_ATTACK_START = 0,
	KRUSTY_BALLOON_ATTACK_HIT = 1,
	KRUSTY_BALLOON_ATTACK_END = 2,
};
/* krusty_balloon_volley: object.krusty_balloon.step */
enum
{
	KRUSTY_BALLOON_VOLLEY_TAKE_POSITION = 0,
	KRUSTY_BALLOON_VOLLEY_THROW = 1,
	KRUSTY_BALLOON_VOLLEY_PAUSE = 2,
	KRUSTY_BALLOON_VOLLEY_WAIT = 3,
	KRUSTY_BALLOON_VOLLEY_SHRINK = 4,
};
/* krusty_balloon_stomping: object.krusty_balloon.step */
enum
{
	KRUSTY_BALLOON_STOMP_LAND = 0,
	KRUSTY_BALLOON_STOMP_BOUNCE = 1,
};
/* krusty_balloon_throw: object.krusty_balloon.throw_side */
enum
{
	KRUSTY_BALLOON_THROW_RIGHT = 0,
	KRUSTY_BALLOON_THROW_SPREAD = 1,
	KRUSTY_BALLOON_THROW_LEFT = 2,
};
/* krusty_balloon_wobble: object.krusty_balloon.squash_step */
enum
{
	KRUSTY_BALLOON_WOBBLE_NARROW = 0,
	KRUSTY_BALLOON_WOBBLE_WIDEN_BACK = 1,
	KRUSTY_BALLOON_WOBBLE_WIDEN = 2,
	KRUSTY_BALLOON_WOBBLE_NARROW_BACK = 3,
};
/* stage_1_title_card: game.title_card_step */
enum
{
	STAGE_1_TITLE_SOUND = 0,
	STAGE_1_TITLE_SHOW = 1,
	TITLE_CARD_COUNT_FRAMES = 2,
};
/* stage_2_title_card: game.title_card_step */
enum
{
	TITLE_CARD_READY_SCREEN = 0,
	STAGE_2_TITLE_SHOW = 1,
	STAGE_2_TITLE_PICTURE_SOUND = 2,
};
/* stage_3_title_card: game.title_card_step */
enum
{
	STAGE_3_TITLE_READY_SCREEN = 0,
	STAGE_3_TITLE_SHOW = 1,
	STAGE_3_TITLE_PICTURE_SOUND = 2,
};
/* stage_4_title_card: game.title_card_step */
enum
{
	STAGE_4_TITLE_SHOW = 1,
	STAGE_4_TITLE_PICTURE_SOUND = 2,
};
/* stage_5_title_card: game.title_card_step */
enum
{
	STAGE_5_TITLE_READY_SCREEN = 0,
	STAGE_5_TITLE_SHOW = 1,
};
/* stage_6_title_card: game.title_card_step */
enum
{
	STAGE_6_TITLE_SOUND = 0,
	STAGE_6_TITLE_SHOW = 1,
};
/* stage_7_title_card: game.title_card_step */
enum
{
	STAGE_7_TITLE_SOUND = 0,
	STAGE_7_TITLE_SHOW = 1,
	STAGE_7_TITLE_SECOND_PICTURE = 2,
	STAGE_7_TITLE_CARD_COUNT_FRAMES = 3,
};
/* stage_8_title_card: game.title_card_step */
enum
{
	STAGE_8_TITLE_SOUND = 0,
	STAGE_8_TITLE_SHOW = 1,
};
/* story_1_rise: game.scene_substate */
enum
{
	STORY_1_RISE_START = 0,
	STORY_1_RISE_SLOW_DOWN = 1,
	STORY_1_RISE_COAST = 2,
};
/* story_1_pan: game.scene_substate */
enum
{
	STORY_1_PAN_RIGHT = 0,
	STORY_1_PAN_WAIT = 1,
};
/* story_1_end: game.scene_substate */
enum
{
	STORY_1_END_START = 0,
	STORY_1_END_SOUNDS = 1,
	STORY_1_HIDE_TEXT = 2,
	STORY_1_SHOW_TEXT = 3,
	STORY_1_HIDE_TEXT_2 = 4,
	STORY_1_SHOW_TEXT_2 = 5,
	STORY_1_HIDE_TEXT_3 = 6,
	STORY_1_SHOW_TEXT_3 = 7,
	STORY_1_HIDE_TEXT_4 = 8,
	STORY_1_SHOW_TEXT_4 = 9,
	STORY_1_FINISH = 10,
};
/* story_1_family: what it is asked for */
enum
{
	STORY_1_MARGE = 0,
	STORY_1_HOMER = 1,
	STORY_1_BART = 2,
	STORY_1_LISA = 3,
};
/* story_1_marge: object.type */
enum
{
	STORY_1_MARGE_WALKS_IN = 0,
};
/* story_1_homer: object.type */
enum
{
	STORY_1_HOMER_WALKS_IN = 0,
};
/* story_1_bart: object.type */
enum
{
	STORY_1_BART_WALKS_IN = 0,
};
/* story_1_lisa: object.type */
enum
{
	STORY_1_LISA_WALKS_IN = 0,
};
/* story_1_runners: what it is asked for */
enum
{
	STORY_1_SMITHERS = 0,
	STORY_1_FIRST_GOON = 1,
	STORY_1_SECOND_GOON = 2,
};
/* story_1_smithers: object.type */
enum
{
	STORY_1_SMITHERS_RUNS_IN = 0,
};
/* story_1_first_goon: object.type */
enum
{
	STORY_1_FIRST_GOON_APPEARS = 0,
};
/* story_1_second_goon: object.type */
enum
{
	STORY_1_SECOND_GOON_APPEARS = 0,
};
/* story_1_text: object.type */
enum
{
	STORY_1_TEXT_APPEARS = 0,
	STORY_1_TEXT_SOUND = 1,
	STORY_1_TEXT_GOES = 2,
	STORY_1_TEXT_GONE = 3,
};
/* story_1_dropped_object: object.type */
enum
{
	STORY_1_DROPPED_OBJECT_FALL = 0,
	STORY_1_DROPPED_OBJECT_GONE = 1,
};
/* stage_7_scroll: game.stage_scroll_step */
enum
{
	STAGE_7_NEXT_PART = 0,
	STAGE_7_SCROLL_END = 1,
};
/* bomb_goon: object.state */
enum
{
	BOMB_GOON_START = 0,
	ENEMY_THINK = 2,
	ENEMY_ACT = 3,
	ENEMY_REACT = 4,
	ENEMY_CLIMB = 5,
};
/* goon_wait_then_strike: object.action_step */
enum
{
	GOON_WAIT_FOR_TARGET_ON_FLOOR = 0,
	GOON_WAIT_THEN_STRIKE_SWING = 1,
	GOON_STRIKE_HIT = 2,
	GOON_STRIKE_RECOVER = 3,
	GOON_ACTION_END = 4,
};
/* goon_wait_then_other_strike: object.action_step */
enum
{
	GOON_WAIT_THEN_OTHER_STRIKE_SWING = 1,
};
/* goon_quick_strike: object.action_step */
enum
{
	GOON_QUICK_STRIKE_SWING = 0,
	GOON_QUICK_STRIKE_HIT = 1,
	GOON_QUICK_STRIKE_RECOVER = 2,
	GOON_QUICK_STRIKE_ACTION_END = 3,
};
/* goon_other_quick_strike: object.action_step */
enum
{
	GOON_OTHER_QUICK_STRIKE_SWING = 0,
	GOON_OTHER_QUICK_STRIKE_HIT = 1,
	GOON_OTHER_QUICK_STRIKE_RECOVER = 2,
	GOON_OTHER_QUICK_STRIKE_ACTION_END = 3,
};
/* goon_jump_attack: object.action_step */
enum
{
	GOON_JUMP_OR_RUN = 0,
	GOON_JUMP_ATTACK_LEAP = 1,
	GOON_JUMP_ATTACK_FALL = 2,
	GOON_JUMP_ATTACK_LAND = 3,
	GOON_JUMP_ATTACK_RUN_END = 4,
};
/* goon_jump_up_or_grab: object.action_step */
enum
{
	GOON_JUMP_UP_LEAP = 1,
	GOON_JUMP_UP_OR_GRAB_APPROACH = 4,
	GOON_JUMP_UP_OR_GRAB_TRY = 5,
	GOON_JUMP_UP_OR_GRAB_HOLD = 6,
	GOON_JUMP_UP_OR_GRAB_SQUEEZE = 7,
};
/* goon_bomb_run_in: object.state */
enum
{
	GOON_BOMB_RUN_IN_SET_UP = 0,
	GOON_BOMB_RUN_IN_STEP = 1,
};
/* goon_bomb: object.state */
enum
{
	GOON_BOMB_SET_UP = 0,
	GOON_BOMB_FLY = 1,
	GOON_BOMB_EXPLODE = 2,
	GOON_BOMB_EXPLOSION_END = 3,
};
/* goon_close_grabber: object.state */
enum
{
	GOON_CLOSE_GRABBER_START = 0,
};
/* goon_striker: object.state */
enum
{
	GOON_STRIKER_START = 0,
};
/* goon_from_timed_list: object.state */
enum
{
	GOON_START = 0,
};
/* goon_descent: object.state */
enum
{
	GOON_DESCENT_SET_UP = 0,
	GOON_DESCENT_STEP = 1,
};
/* goon_rush_in: object.state */
enum
{
	GOON_RUSH_IN_SET_UP = 0,
	GOON_RUSH_IN_STEP = 1,
};
/* goon_from_front: object.state */
enum
{
	GOON_FROM_FRONT_SET_UP = 0,
	GOON_FROM_FRONT_STEP = 1,
};
/* hat_goon_step_out: object.state */
enum
{
	HAT_GOON_STEP_OUT_SET_UP = 0,
	GOON_STEP_OUT_STEP = 1,
};
/* bomb_goon_throw: object.action_step */
enum
{
	BOMB_GOON_THROW_START = 0,
	BOMB_GOON_THROW_RELEASE = 1,
	BOMB_GOON_THROW_ARMED_GOON_ACTION_END = 2,
};
/* shovel_goon_close_strike: object.action_step */
enum
{
	SHOVEL_GOON_WAIT_FOR_TARGET = 0,
	SHOVEL_GOON_CLOSE_SWING = 1,
	SHOVEL_GOON_CLOSE_HIT = 2,
	ARMED_GOON_STRIKE_RECOVER = 3,
	ARMED_GOON_ACTION_END = 4,
};
/* goon_jump_in: object.state */
enum
{
	GOON_JUMP_IN_SET_UP = 0,
	GOON_JUMP_IN_STEP = 1,
};
/* goon_from_below: object.state */
enum
{
	GOON_FROM_BELOW_SET_UP = 0,
	GOON_FROM_BELOW_STEP = 1,
};
/* goon_striker_jump_in: object.state */
enum
{
	GOON_STRIKER_JUMP_IN_SET_UP = 0,
};
/* goon_walk_forward: object.state */
enum
{
	GOON_STEP_OUT_SET_UP = 0,
	GOON_WALK_FORWARD_STEP = 1,
};
/* goon_grab: object.action_step */
enum
{
	GOON_GRAB_APPROACH = 0,
	GOON_GRAB_TRY = 1,
	GOON_GRAB_HOLD = 2,
	GOON_GRAB_SQUEEZE = 3,
};
/* goon_walk_in: object.state */
enum
{
	GOON_WALK_IN_SET_UP = 0,
	GOON_WALK_IN_STEP = 1,
};
/* goon_balloon: object.state */
enum
{
	GOON_BALLOON_SET_UP = 0,
	GOON_BALLOON_CARRIED = 1,
	GOON_BALLOON_LET_GO = 2,
	GOON_BALLOON_RISE = 3,
};
/* goon_run_in: object.state */
enum
{
	GOON_RUN_IN_SET_UP = 0,
	GOON_RUN_IN_STEP = 1,
};
/* hat_goon_jump_in: object.state */
enum
{
	HAT_GOON_JUMP_IN_SET_UP = 0,
	HAT_GOON_JUMP_IN_STEP = 1,
};
/* hat_goon_waiting: object.state */
enum
{
	HAT_GOON_WAITING_SET_UP = 0,
	HAT_GOON_WAITING_STEP = 1,
};
/* goon_delayed: object.state */
enum
{
	GOON_DELAYED_SET_UP = 0,
	GOON_DELAYED_STEP = 1,
};
/* goon_drop: object.state */
enum
{
	GOON_DROP_SET_UP = 0,
	GOON_DROP_STEP = 1,
};
/* goon_keep_distance: object.action_step */
enum
{
	GOON_KEEP_DISTANCE_START = 0,
	GOON_KEEP_DISTANCE_CHECK = 1,
	GOON_KEEP_DISTANCE_CLOSING = 2,
	GOON_KEEP_DISTANCE_BACKING = 3,
};
/* cemetery_umbrella_goon: object.state */
enum
{
	CEMETERY_UMBRELLA_GOON_SET_UP = 0,
	CEMETERY_UMBRELLA_GOON_FLOAT_DOWN = 1,
};
/* goon_keeps_away: object.state */
enum
{
	GOON_KEEPS_AWAY_START = 0,
};
/* umbrella_goon_float_down: object.state */
enum
{
	UMBRELLA_GOON_FLOAT_DOWN_SET_UP = 0,
	UMBRELLA_GOON_FLOAT_DOWN_STEP = 1,
};
/* hat_goon_run_across: object.state */
enum
{
	HAT_GOON_RUN_ACROSS_SET_UP = 0,
	HAT_GOON_RUN_ACROSS_STEP = 1,
};
/* shovel_goon_step_out: object.state */
enum
{
	SHOVEL_GOON_STEP_OUT_SET_UP = 0,
	SHOVEL_GOON_STEP_OUT_STEP = 1,
};
/* goon_striker_rush_in: object.state */
enum
{
	GOON_STRIKER_RUSH_IN_SET_UP = 0,
};
/* hat_goon: object.state */
enum
{
	HAT_GOON_START = 0,
};
/* umbrella_goon: object.state */
enum
{
	UMBRELLA_GOON_START = 0,
};
/* shovel_goon: object.state */
enum
{
	SHOVEL_GOON_START = 0,
};
/* hat_goon_brawler: object.state */
enum
{
	HAT_GOON_BRAWLER_START = 0,
};
/* hat_goon_throw_hat: object.action_step */
enum
{
	HAT_GOON_THROW_START = 0,
	HAT_GOON_THROW_RELEASE = 1,
	HAT_GOON_THROW_WAIT = 2,
	HAT_GOON_THROW_END = 3,
};
/* umbrella_goon_strike: object.action_step */
enum
{
	UMBRELLA_GOON_SWING = 0,
	UMBRELLA_GOON_HIT = 1,
	UMBRELLA_GOON_STRIKE_ARMED_GOON_STRIKE_RECOVER = 2,
	UMBRELLA_GOON_STRIKE_ARMED_GOON_ACTION_END = 3,
};
/* umbrella_goon_charge: object.action_step */
enum
{
	UMBRELLA_GOON_CHARGE_START = 0,
	UMBRELLA_GOON_CHARGE_HIT = 1,
	GOON_RUN_THROUGH_END = 2,
};
/* umbrella_goon_long_strike: object.action_step */
enum
{
	UMBRELLA_GOON_LONG_SWING = 0,
	UMBRELLA_GOON_LONG_HIT = 1,
	UMBRELLA_GOON_LONG_RECOVER = 2,
	UMBRELLA_GOON_LONG_END = 3,
};
/* shovel_goon_strike: object.action_step */
enum
{
	SHOVEL_GOON_SWING = 1,
	SHOVEL_GOON_HIT = 2,
};
/* shovel_goon_far_strike: object.action_step */
enum
{
	SHOVEL_GOON_FAR_WAIT = 0,
	SHOVEL_GOON_FAR_SWING = 1,
	SHOVEL_GOON_FAR_HIT = 2,
};
/* goon_from_side: object.state */
enum
{
	GOON_FROM_SIDE_SET_UP = 0,
	GOON_FROM_SIDE_STEP = 1,
};
/* shovel_goon_rush_in: object.state */
enum
{
	SHOVEL_GOON_RUSH_IN_SET_UP = 0,
	SHOVEL_GOON_RUSH_IN_STEP = 1,
};
/* umbrella_goon_rush_in: object.state */
enum
{
	UMBRELLA_GOON_RUSH_IN_SET_UP = 0,
};
/* goon_striker_from_side: object.state */
enum
{
	GOON_STRIKER_FROM_SIDE_SET_UP = 0,
};
/* goon_back_off: object.action_step */
enum
{
	GOON_BACK_OFF_START = 0,
	GOON_BACK_OFF_WALK = 1,
};
/* goon_strike_and_run: object.action_step */
enum
{
	GOON_STRIKE_AND_RUN_SWING = 0,
	GOON_STRIKE_AND_RUN_HIT = 1,
};
/* umbrella_goon_quick_strike: object.action_step */
enum
{
	UMBRELLA_GOON_QUICK_SWING = 0,
	UMBRELLA_GOON_QUICK_HIT = 1,
	UMBRELLA_GOON_QUICK_STRIKE_ARMED_GOON_STRIKE_RECOVER = 2,
	UMBRELLA_GOON_QUICK_STRIKE_ARMED_GOON_ACTION_END = 3,
};
/* goon_dash_strike: object.action_step */
enum
{
	GOON_DASH_START = 0,
	GOON_DASH_UNTIL_CLOSE = 1,
	GOON_DASH_STRIKE_HIT = 2,
};
/* goon_approach_strike: object.action_step */
enum
{
	GOON_APPROACH_UNTIL_CLOSE = 1,
	GOON_APPROACH_STRIKE_HIT = 2,
	GOON_APPROACH_STRIKE_RECOVER = 3,
	GOON_APPROACH_STRIKE_RECOVER_2 = 4,
	GOON_APPROACH_STRIKE_ACTION_END = 5,
};
/* goon_descent_step: object.action_step */
enum
{
	GOON_DESCENT_FLOAT = 0,
	GOON_DESCENT_LAND = 1,
};
/* hat_goon_run_across_step: object.action_step */
enum
{
	HAT_GOON_RUN_ACROSS_POSE = 0,
	HAT_GOON_RUN_ACROSS_WAIT = 1,
	HAT_GOON_RUN_ACROSS_RUN = 2,
	HAT_GOON_RUN_ACROSS_RUNNING = 3,
};
/* shovel_goon_rush_in_step: object.action_step */
enum
{
	SHOVEL_GOON_RUSH_IN_START = 0,
	SHOVEL_GOON_RUSH_IN_SWING = 1,
};
/* goon_rush_in_step: object.action_step */
enum
{
	GOON_RUSH_IN_START = 0,
	GOON_RUSH_IN_RUN = 1,
};
/* goon_from_front_step: object.action_step */
enum
{
	GOON_FROM_FRONT_PLACE = 0,
	GOON_FROM_FRONT_REACH_FLOOR = 1,
	GOON_FROM_FRONT_WAIT = 2,
};
/* hat_goon_waiting_step: object.action_step */
enum
{
	HAT_GOON_WAITING_SHOW = 0,
	HAT_GOON_WAITING_FOR_SCROLL = 1,
	HAT_GOON_WAITING_STEP_FORWARD = 2,
	HAT_GOON_WAITING_GOON_REACH_FLOOR_LEVEL = 3,
	HAT_GOON_WAITING_GOON_ENTRANCE_END = 4,
};
/* goon_walk_in_step: object.action_step */
enum
{
	GOON_WALK_IN_WAIT_FOR_SCROLL = 0,
	GOON_WALK_IN_GO = 1,
	GOON_REACH_FLOOR_LEVEL = 2,
	GOON_ENTRANCE_END = 3,
};
/* goon_delayed_step: object.action_step */
enum
{
	GOON_DELAYED_START = 0,
	GOON_DELAYED_REACH_FLOOR_LEVEL = 1,
	GOON_DELAYED_ENTRANCE_END = 2,
};
/* shovel_goon_step_out_step: object.action_step */
enum
{
	SHOVEL_GOON_STEP_OUT_SHOW = 0,
	SHOVEL_GOON_STEP_OUT_WALK = 1,
	SHOVEL_GOON_STEP_OUT_PAUSE = 3,
	SHOVEL_GOON_STEP_OUT_ARM = 4,
};
/* goon_step_out_step: object.action_step */
enum
{
	GOON_STEP_OUT_CHECK = 0,
	GOON_STEP_OUT_POSE = 1,
	GOON_STEP_OUT_POSE_END = 2,
	GOON_STEP_OUT_WALK_FORWARD_START = 3,
	GOON_STEP_OUT_REACH_FLOOR_LEVEL = 4,
	GOON_STEP_OUT_ENTRANCE_END = 5,
};
/* goon_walk_forward_step: object.action_step */
enum
{
	GOON_WALK_FORWARD_SHOW = 0,
	GOON_WALK_FORWARD_START = 1,
	GOON_WALK_FORWARD_REACH_FLOOR = 2,
};
/* goon_from_side_step: object.action_step */
enum
{
	GOON_FROM_SIDE_WALK = 0,
	GOON_REACH_FLOOR = 1,
	GOON_WAIT_ON_FLOOR = 2,
};
/* goon_run_in_step: object.action_step */
enum
{
	GOON_RUN_IN_GO = 0,
};
/* hat_goon_jump_in_step: object.action_step */
enum
{
	GOON_WAIT_FOR_SCROLL = 0,
	HAT_GOON_JUMP_IN_SHOW = 1,
	HAT_GOON_JUMP_IN_LEAP = 2,
	HAT_GOON_JUMP_IN_FLY = 3,
	HAT_GOON_JUMP_IN_GOON_STOP_AND_FALL = 4,
	HAT_GOON_JUMP_IN_GOON_FALL_TO_FLOOR = 5,
};
/* goon_drop_step: object.action_step */
enum
{
	GOON_DROP_SHOW = 1,
	GOON_DROP_STOP_AND_FALL = 2,
	GOON_DROP_FALL_TO_FLOOR = 3,
};
/* umbrella_goon_float_down_step: object.action_step */
enum
{
	UMBRELLA_GOON_FLOAT_DOWN_FACE = 0,
	UMBRELLA_GOON_FLOAT_DOWN_FALL = 1,
	UMBRELLA_GOON_FLOAT_DOWN_LAND = 2,
};
/* goon_bomb_broken: object.action_step */
enum
{
	GOON_BOMB_BREAK = 0,
	GOON_BOMB_BREAK_END = 1,
};
/* goon_bomb_run_in_step: object.action_step */
enum
{
	GOON_BOMB_RUN_IN_STOP = 0,
	GOON_BOMB_RUN_IN_THROW = 1,
	GOON_BOMB_RUN_IN_END = 2,
};
/* goon_jump_in_step: object.action_step */
enum
{
	GOON_JUMP_IN_LEAP = 0,
	GOON_JUMP_IN_LAND = 1,
};
/* goon_from_below_step: object.action_step */
enum
{
	GOON_FROM_BELOW_LEAP = 0,
	GOON_FROM_BELOW_LAND = 1,
};
/* fat_goon_grabber_update: object.state */
enum
{
	FAT_GOON_GRABBER_START = 0,
};
/* mallet_goon_update: object.state */
enum
{
	MALLET_GOON_START = 0,
};
/* police_car_update: object.state */
enum
{
	POLICE_CAR_START = 0,
	POLICE_CAR_DRIVE_IN = 1,
	POLICE_CAR_STOPPED = 2,
	POLICE_CAR_WAIT = 3,
	POLICE_CAR_LEAVE = 4,
	POLICE_CAR_DRIVING_OFF = 5,
	POLICE_CAR_HIT_STEPS = 254,
	POLICE_CAR_HIT_STEPS_2 = 255,
};
/* fat_goon_walk_up_strike_update: object.action_step */
enum
{
	FAT_GOON_WALK_UP = 0,
	FAT_GOON_WALK_UP_TO_TARGET = 1,
	FAT_GOON_WALK_UP_SWING = 2,
	FAT_GOON_WALK_UP_HIT = 3,
	FAT_GOON_WALK_UP_STRIKE_RECOVER = 4,
	FAT_GOON_WALK_UP_STRIKE_END = 5,
};
/* fat_goon_body_slam_update: object.action_step */
enum
{
	FAT_GOON_BODY_SLAM_WIND_UP = 0,
	FAT_GOON_BODY_SLAM_JUMP = 1,
	FAT_GOON_BODY_SLAM_FALL = 2,
	FAT_GOON_BODY_SLAM_BOUNCE = 3,
	FAT_GOON_BODY_SLAM_END = 4,
};
/* fat_goon_strike_update: object.action_step */
enum
{
	FAT_GOON_STRIKE_WIND_UP = 0,
	FAT_GOON_STRIKE_SWING = 1,
	FAT_GOON_STRIKE_HIT = 2,
	FAT_GOON_STRIKE_RECOVER = 3,
	FAT_GOON_STRIKE_END = 4,
};
/* fat_goon_reach_strike_update: object.action_step */
enum
{
	FAT_GOON_REACH_STRIKE_SWING = 1,
	FAT_GOON_REACH_STRIKE_HIT = 2,
};
/* fat_goon_thrower_update: object.state */
enum
{
	FAT_GOON_THROWER_START = 0,
	FAT_GOON_THROWER_STEPS = 1,
};
/* fat_goon_descent_update: object.state */
enum
{
	FAT_GOON_DESCENT_START = 0,
	FAT_GOON_DESCENT_STEPS = 1,
};
/* descent_balloon_update: object.state */
enum
{
	DESCENT_BALLOON_START = 0,
	DESCENT_BALLOON_WAIT = 1,
	DESCENT_BALLOON_RELEASE = 2,
	DESCENT_BALLOON_FLY_AWAY = 3,
};
/* fat_goon_walk_in_update: object.state */
enum
{
	FAT_GOON_WALK_IN_START = 0,
	FAT_GOON_WALK_IN_STEPS = 1,
};
/* fat_goon_delayed_update: object.state */
enum
{
	FAT_GOON_DELAYED_START = 0,
	FAT_GOON_DELAYED_STEPS = 1,
};
/* fat_goon_from_front_update: object.state */
enum
{
	FAT_GOON_FROM_FRONT_START = 0,
	FAT_GOON_FROM_FRONT_STEPS = 1,
};
/* fat_goon_bump_update: object.action_step */
enum
{
	FAT_GOON_BUMP_WIND_UP = 0,
	FAT_GOON_BUMP_MOVE = 1,
	FAT_GOON_BUMP_STOP = 2,
	FAT_GOON_BUMP_END = 3,
};
/* fat_goon_heavy_strike_update: object.action_step */
enum
{
	FAT_GOON_HEAVY_STRIKE_SWING = 0,
	FAT_GOON_HEAVY_STRIKE_HIT = 1,
	FAT_GOON_HEAVY_STRIKE_RECOVER = 2,
	FAT_GOON_HEAVY_STRIKE_END = 3,
};
/* fat_goon_entrance_update: object.state */
enum
{
	FAT_GOON_ENTRANCE_START = 0,
	FAT_GOON_ENTRANCE_STEPS = 1,
};
/* fat_goon_drop_update: object.state */
enum
{
	FAT_GOON_DROP_START = 0,
	FAT_GOON_DROP_ROUTE_UPDATE = 1,
};
/* prop_update: object.state */
enum
{
	PROP_START = 0,
	PROP_LEAVE = 1,
};
/* caged_gorilla_leaper_update: object.state */
enum
{
	CAGED_GORILLA_LEAPER_START = 0,
	CAGED_GORILLA_LEAPER_JUMP = 1,
	CAGED_GORILLA_LEAPER_FALL = 2,
	CAGED_GORILLA_LEAPER_CRASH = 3,
	CAGED_GORILLA_LEAPER_WAIT = 4,
	CAGED_GORILLA_LEAPER_VANISH = 5,
	CAGED_GORILLA_LEAPER_IDLE = 6,
};
/* krustyland_door_update: object.state */
enum
{
	KRUSTYLAND_DOOR_START = 0,
	KRUSTYLAND_DOOR_WAIT_CAMERA = 1,
	KRUSTYLAND_DOOR_OPEN = 2,
	KRUSTYLAND_DOOR_OPENED = 3,
	KRUSTYLAND_DOOR_CLOSE = 4,
	KRUSTYLAND_DOOR_CLOSED = 5,
};
/* fat_goon_entrance_to_floor_update: object.state */
enum
{
	FAT_GOON_ENTRANCE_TO_FLOOR_STEPS = 1,
};
/* drink_vendor_update: object.state */
enum
{
	DRINK_VENDOR_START = 0,
	DRINK_VENDOR_WAIT_HIT = 1,
	DRINK_VENDOR_LET_OUT = 2,
	DRINK_VENDOR_WAIT_CHILD = 3,
	DRINK_VENDOR_REST = 4,
	DRINK_VENDOR_DONE = 5,
};
/* burger_eater_update: object.state */
enum
{
	BURGER_EATER_START = 0,
	BURGER_EATER_WAIT = 1,
	BURGER_EATER_DROP_FOOD = 2,
	BURGER_EATER_DONE = 3,
};
/* fat_goon_waiting_update: object.state */
enum
{
	FAT_GOON_WAITING_START = 0,
	FAT_GOON_WAITING = 1,
};
/* fat_goon_grab_update: object.action_step */
enum
{
	FAT_GOON_GRAB_APPROACH = 0,
	FAT_GOON_GRAB = 1,
	FAT_GOON_SQUEEZE = 2,
	FAT_GOON_SQUEEZE_AGAIN = 3,
};
/* fat_goon_puncher_update: object.state */
enum
{
	FAT_GOON_PUNCHER_START = 0,
};
/* fat_goon_update: object.state */
enum
{
	FAT_GOON_START = 0,
};
/* fat_goon_jump_in_update: object.state */
enum
{
	FAT_GOON_JUMP_IN_START = 0,
	FAT_GOON_JUMP_IN_STEPS = 1,
};
/* fat_goon_from_below_update: object.state */
enum
{
	FAT_GOON_FROM_BELOW_START = 0,
	FAT_GOON_FROM_BELOW_STEPS = 1,
};
/* scroll_lock_update: object.state */
enum
{
	SCROLL_LOCK_START = 0,
	SCROLL_LOCK = 1,
};
/* enemy_waves_update: object.state */
enum
{
	ENEMY_WAVES_START = 0,
	ENEMY_WAVES_SPAWN = 1,
	ENEMY_WAVES_NEXT = 2,
	ENEMY_WAVES_END = 3,
};
/* cleared_wave_update: object.state */
enum
{
	CLEARED_WAVE_START = 0,
	CLEARED_WAVE_WAIT = 1,
};
/* cemetery_piece_update: object.state */
enum
{
	CEMETERY_PIECE_START = 0,
	CEMETERY_PIECE_FOLLOW_SCROLL = 1,
};
/* poster_update: object.state */
enum
{
	POSTER_START = 0,
	POSTER_IDLE = 1,
};
/* poster_pair_update: object.state */
enum
{
	POSTER_PAIR_START = 0,
	POSTER_PAIR_LEAVE = 1,
};
/* bleeding_gums_murphy_update: object.state */
enum
{
	BLEEDING_GUMS_MURPHY_START = 0,
	BLEEDING_GUMS_MURPHY_WAIT_HIT = 1,
	BLEEDING_GUMS_MURPHY_HIT_END = 2,
	BLEEDING_GUMS_MURPHY_REST = 3,
	BLEEDING_GUMS_MURPHY_DONE = 4,
};
/* dream_ball_fling_update: object.state */
enum
{
	DREAM_BALL_FLING_START = 0,
	DREAM_BALL_FLING_GROW = 1,
};
/* floor_blocker_update: object.state */
enum
{
	FLOOR_BLOCKER_START = 0,
	FLOOR_BLOCKER_STEPS = 1,
	FLOOR_BLOCKER_WAIT = 2,
};
/* goon_hat_update: object.state */
enum
{
	GOON_HAT_THROW_START = 0,
	GOON_HAT_TURN_BACK = 1,
	GOON_HAT_RETURN = 2,
	GOON_HAT_DONE = 3,
};
/* fat_goon_jumper_update: object.state */
enum
{
	FAT_GOON_JUMPER_START = 0,
};
/* fat_goon_back_off_update: object.action_step */
enum
{
	FAT_GOON_BACK_OFF = 0,
	FAT_GOON_BACK_OFF_END = 1,
};
/* moe_spawner_update: object.state */
enum
{
	MOE_SPAWNER_START = 0,
	MOE_SPAWNER_PUT_IN_OBJECT = 1,
	MOE_SPAWNER_WAIT = 2,
};
/* fat_goon_drop_route_update: object.action_step */
enum
{
	FAT_GOON_DROP_FALL = 0,
	FAT_GOON_DROP_TAKE_ROUTE = 1,
	FAT_GOON_DROP_WALK_FRONT_LEFT = 2,
	FAT_GOON_DROP_WALK_TO_FLOOR = 3,
	FAT_GOON_DROP_WALK_RIGHT = 4,
	FAT_GOON_DROP_STOP = 5,
	FAT_GOON_DROP_FALL_AGAIN = 6,
	FAT_GOON_DROP_WALK_FRONT = 7,
	FAT_GOON_DROP_WALK_TO_FLOOR_2 = 8,
};
/* fat_goon_entrance_to_floor_steps: object.action_step */
enum
{
	FAT_GOON_ENTRANCE_SHOW = 0,
	FAT_GOON_ENTRANCE_TO_FLOOR_WALK_OUT = 1,
	FAT_GOON_REACH_ANY_FLOOR = 2,
	FAT_GOON_ENTRANCE_TO_FLOOR_END = 3,
};
/* fat_goon_entrance_steps: object.action_step */
enum
{
	FAT_GOON_ENTRANCE_APPEAR = 0,
	FAT_GOON_ENTRANCE_POSE = 1,
	FAT_GOON_ENTRANCE_POSE_END = 2,
	FAT_GOON_ENTRANCE_WALK_OUT = 3,
	FAT_GOON_ENTRANCE_REACH_GROUND = 4,
	FAT_GOON_ENTRANCE_END = 5,
};
/* fat_goon_walk_in_steps: object.action_step */
enum
{
	FAT_GOON_WALK_IN_GO = 0,
	FAT_GOON_WALK_IN_END = 1,
};
/* fat_goon_from_front_steps: object.action_step */
enum
{
	FAT_GOON_FROM_FRONT_PLACE = 0,
	FAT_GOON_FROM_FRONT_WALK = 1,
	FAT_GOON_FROM_FRONT_WAIT = 2,
};
/* fat_goon_thrower_steps: object.action_step */
enum
{
	FAT_GOON_THROWER_PICK_UP = 0,
	FAT_GOON_THROWER_CARRY = 1,
	FAT_GOON_THROWER_THROW = 2,
	FAT_GOON_THROWER_END = 3,
};
/* fat_goon_delayed_steps: object.action_step */
enum
{
	FAT_GOON_DELAYED_APPEAR = 0,
	FAT_GOON_DELAYED_REACH_GROUND = 1,
	FAT_GOON_DELAYED_ENTRANCE_END = 2,
};
/* fat_goon_descent_steps: object.action_step */
enum
{
	FAT_GOON_DESCENT_FALL = 0,
	FAT_GOON_DESCENT_LAND = 1,
};
/* fat_goon_jump_in_steps: object.action_step */
enum
{
	FAT_GOON_JUMP_IN_JUMP = 0,
	FAT_GOON_JUMP_IN_LAND = 1,
};
/* fat_goon_from_below_steps: object.action_step */
enum
{
	FAT_GOON_FROM_BELOW_RISE = 0,
	FAT_GOON_FROM_BELOW_LAND = 1,
};
/* floor_blocker_steps: object.floor_blocker.part */
enum
{
	FLOOR_BLOCKER_FIRST_PART = 0,
	FLOOR_BLOCKER_SECOND_PART = 1,
	FLOOR_BLOCKER_LAST_PART = 2,
	FLOOR_BLOCKER_PART_WAIT = 3,
};
/* goon_hat_burst_steps: object.action_step */
enum
{
	GOON_HAT_BURST = 0,
	GOON_HAT_BURST_END = 1,
};
/* police_car_hit_steps: object.action_step */
enum
{
	POLICE_CAR_HIT = 0,
	POLICE_CAR_DRIVE_OFF = 1,
	POLICE_CAR_HIT_WAIT = 2,
};
/* solid_scenery_update: object.state */
enum
{
	SOLID_SCENERY_START = 0,
	SOLID_SCENERY_IDLE = 1,
};
/* police_car_door_update: object.state */
enum
{
	POLICE_CAR_DOOR_START = 0,
	POLICE_CAR_DOOR_WAIT_CAR = 1,
	POLICE_CAR_DOOR_OPEN = 2,
	POLICE_CAR_DOOR_VANISH = 3,
	POLICE_CAR_DOOR_IDLE = 4,
};
/* carried_obstacle_update: object.state */
enum
{
	CARRIED_OBSTACLE_START = 0,
	CARRIED_OBSTACLE_HELD = 1,
	CARRIED_OBSTACLE_THROWN = 2,
	CARRIED_OBSTACLE_FLY = 3,
	CARRIED_OBSTACLE_BOUNCE = 4,
	CARRIED_OBSTACLE_LAND = 5,
	CARRIED_OBSTACLE_SLIDE = 6,
	CARRIED_OBSTACLE_BREAK_STEPS = 7,
	CARRIED_OBSTACLE_DROP_STEPS = 8,
};
/* charging_scenery_update: object.state */
enum
{
	CHARGING_SCENERY_START = 0,
	CHARGING_SCENERY_WAIT_SHAPE = 1,
	CHARGING_SCENERY_WAIT_TARGET = 2,
	CHARGING_SCENERY_CHARGE = 3,
};
/* charging_scenery_update: object.charging_scenery.part */
enum
{
	CHARGING_SCENERY_FIRST_PART = 0,
	CHARGING_SCENERY_SECOND_PART = 1,
	CHARGING_SCENERY_LAST_PART = 2,
	CHARGING_SCENERY_PART_WAIT = 3,
};
/* scenery_debris_update: object.state */
enum
{
	SCENERY_DEBRIS_START = 0,
	SCENERY_DEBRIS_BOUNCE = 1,
	SCENERY_DEBRIS_LAND = 2,
	SCENERY_DEBRIS_IDLE = 3,
};
/* obstacle_update: object.state */
enum
{
	OBSTACLE_START = 0,
	OBSTACLE_SETTLE = 1,
	OBSTACLE_LIE = 2,
	OBSTACLE_PICK_UP = 3,
	OBSTACLE_THROW = 4,
	OBSTACLE_FLY = 5,
	OBSTACLE_REBOUND = 6,
	OBSTACLE_REBOUND_RISE = 7,
	OBSTACLE_REBOUND_FALL = 8,
};
/* throwable_update: object.state */
enum
{
	THROWABLE_START = 0,
	THROWABLE_LIE = 1,
	THROWABLE_LIE_2 = 2,
	THROWABLE_PICK_UP = 3,
	THROWABLE_THROW = 4,
	THROWABLE_HURT_ENEMIES = 5,
	THROWABLE_REBOUND = 6,
	THROWABLE_FALL = 7,
};
/* platform_scenery_update: object.state */
enum
{
	PLATFORM_SCENERY_START = 0,
	PLATFORM_SCENERY_IDLE = 1,
	PLATFORM_SCENERY_REACT = 2,
	PLATFORM_SCENERY_CLEAR_FLOOR = 3,
	PLATFORM_SCENERY_LAUNCH = 4,
	PLATFORM_SCENERY_CRASH = 5,
	PLATFORM_SCENERY_CRASH_WAIT = 6,
	PLATFORM_SCENERY_VANISH = 7,
};
/* platform_scenery_update: object.platform_scenery.part */
enum
{
	PLATFORM_SCENERY_SECOND_PART = 0,
	PLATFORM_SCENERY_THIRD_PART = 1,
	PLATFORM_SCENERY_FOURTH_PART = 2,
	PLATFORM_SCENERY_LAST_PART = 3,
	PLATFORM_SCENERY_PART_WAIT = 4,
	PLATFORM_SCENERY_FIRST_PART = 255,
};
/* shaken_bit_update: object.state */
enum
{
	SHAKEN_BIT_START = 0,
	SHAKEN_BIT_FALL = 1,
};
/* shaking_scenery_update: object.state */
enum
{
	SHAKING_SCENERY_START = 0,
	SHAKING_SCENERY_IDLE = 1,
	SHAKING_SCENERY_HIT_FROM_ABOVE_STEPS = 253,
};
/* heavy_obstacle_update: object.state */
enum
{
	HEAVY_OBSTACLE_START = 0,
	HEAVY_OBSTACLE_IDLE = 1,
	HEAVY_OBSTACLE_HIT_STEPS = 2,
	HEAVY_OBSTACLE_HIT_STEPS_2 = 3,
};
/* woman_in_apron_update: object.state */
enum
{
	WOMAN_IN_APRON_START = 0,
	WOMAN_IN_APRON_STOP = 1,
	WOMAN_IN_APRON_WANDER = 2,
	WOMAN_IN_APRON_RUN_TO_DEVICE = 3,
	WOMAN_IN_APRON_REACH_DEVICE = 4,
	WOMAN_IN_APRON_IN_FRONT_OF_DEVICE = 5,
	WOMAN_IN_APRON_COME_BACK = 6,
	WOMAN_IN_APRON_BACK = 7,
};
/* rabbit_update: object.state */
enum
{
	RABBIT_START = 0,
	RABBIT_STAND = 1,
	RABBIT_WAIT = 253,
};
/* woman_in_apron_device_update: object.state */
enum
{
	WOMAN_IN_APRON_DEVICE_START = 0,
	WOMAN_IN_APRON_DEVICE_WAIT_HIT = 1,
	WOMAN_IN_APRON_DEVICE_IDLE = 2,
	WOMAN_IN_APRON_DEVICE_STRIKE = 3,
	WOMAN_IN_APRON_DEVICE_STRIKE_END = 4,
	WOMAN_IN_APRON_DEVICE_RESET = 5,
	WOMAN_IN_APRON_DEVICE_RESET_END = 6,
	WOMAN_IN_APRON_DEVICE_REST = 7,
};
/* timed_throwable_update: object.state */
enum
{
	TIMED_THROWABLE_WAIT = 1,
	TIMED_THROWABLE_IDLE = 2,
	TIMED_THROWABLE_THROW = 4,
	TIMED_THROWABLE_FALL = 7,
	TIMED_THROWABLE_SMASH_END = 8,
};
/* cemetery_obstacle_update: object.state */
enum
{
	CEMETERY_OBSTACLE_START = 0,
	CEMETERY_OBSTACLE_RAISE_FLOOR = 1,
	CEMETERY_OBSTACLE_WAIT_BOSS = 2,
	CEMETERY_OBSTACLE_IDLE = 3,
};
/* bird_item_update: object.state */
enum
{
	BIRD_ITEM_START = 0,
	BIRD_ITEM_RISE = 1,
	BIRD_ITEM_FLUTTER = 2,
	BIRD_ITEM_LAND = 3,
};
/* rising_scenery_update: object.state */
enum
{
	RISING_SCENERY_START = 0,
	RISING_SCENERY_WAIT_CAMERA = 1,
	RISING_SCENERY_RISE = 2,
};
/* tossed_obstacle_update: object.state */
enum
{
	TOSSED_OBSTACLE_HELD = 1,
	TOSSED_OBSTACLE_TOSS = 2,
};
/* moes_street_scenery_dropper_update: object.state */
enum
{
	MOES_STREET_SCENERY_DROPPER_START = 0,
	MOES_STREET_SCENERY_DROPPER_WAIT = 1,
	MOES_STREET_SCENERY_DROPPER_COME_DOWN = 2,
	MOES_STREET_SCENERY_DROPPER_LAND = 3,
	MOES_STREET_SCENERY_DROPPER_IDLE = 4,
};
/* moes_street_scenery_riser_update: object.state */
enum
{
	MOES_STREET_SCENERY_RISER_START = 0,
	MOES_STREET_SCENERY_RISER_WAIT_BOSS = 1,
	MOES_STREET_SCENERY_RISER_RISE_SLOWLY = 2,
	MOES_STREET_SCENERY_RISER_RISE_FASTER = 3,
	MOES_STREET_SCENERY_RISER_STOP = 4,
	MOES_STREET_SCENERY_RISER_IDLE = 5,
};
/* running_animal_update: object.state */
enum
{
	RUNNING_ANIMAL_START = 0,
	RUNNING_ANIMAL_RUN = 1,
	RUNNING_ANIMAL_STOP = 2,
	RUNNING_ANIMAL_PICKED_UP = 3,
	RUNNING_ANIMAL_THROWN = 4,
	RUNNING_ANIMAL_HURT_ENEMIES = 5,
	RUNNING_ANIMAL_LAND = 6,
	RUNNING_ANIMAL_IDLE = 7,
	RUNNING_ANIMAL_HIT_STEPS = 254,
	RUNNING_ANIMAL_HIT_STEPS_2 = 255,
};
/* gorge_rock_update: object.state */
enum
{
	GORGE_ROCK_START = 0,
	GORGE_ROCK_WAIT_HIT = 1,
	GORGE_ROCK_BREAK_END = 2,
};
/* boulder_update: object.state */
enum
{
	BOULDER_START = 0,
	BOULDER_WAIT = 1,
	BOULDER_FALL = 2,
	BOULDER_BOUNCE = 3,
	BOULDER_FALL_AWAY = 4,
};
/* bouncing_throwable_update: object.state */
enum
{
	BOUNCING_THROWABLE_START = 0,
	BOUNCING_THROWABLE_LIE = 1,
	BOUNCING_THROWABLE_LIE_2 = 2,
	BOUNCING_THROWABLE_PICK_UP = 3,
	BOUNCING_THROWABLE_THROW = 4,
	BOUNCING_THROWABLE_FLY = 5,
};
/* shaken_object_update: object.state */
enum
{
	SHAKEN_OBJECT_START = 0,
	SHAKEN_OBJECT_WAIT = 1,
	SHAKEN_OBJECT_FALL = 2,
	SHAKEN_OBJECT_LAND = 3,
};
/* dreamland_obstacle_update: object.state */
enum
{
	DREAMLAND_OBSTACLE_START = 0,
	DREAMLAND_OBSTACLE_DROP_STEPS = 1,
	DREAMLAND_OBSTACLE_IDLE = 2,
	DREAMLAND_OBSTACLE_PICK_UP = 3,
};
/* cemetery_obstacle_broken_steps: object.action_step */
enum
{
	CEMETERY_OBSTACLE_BREAK = 0,
	CEMETERY_OBSTACLE_VANISH = 1,
	CEMETERY_OBSTACLE_FOOD_FALL = 2,
};
/* heavy_obstacle_hit_steps: object.action */
enum
{
	OBSTACLE_SMASH = 0,
	OBSTACLE_SMASH_END = 1,
};
/* carried_obstacle_break_steps: object.action */
enum
{
	CARRIED_OBSTACLE_BREAK = 0,
	CARRIED_OBSTACLE_BREAK_END = 1,
};
/* carried_obstacle_drop_steps: object.action */
enum
{
	OBSTACLE_FALL_AND_BREAK = 0,
	CARRIED_OBSTACLE_DROP_OBSTACLE_BREAK = 1,
	CARRIED_OBSTACLE_DROP_OBSTACLE_BREAK_END = 2,
};
/* throwable_stop_steps: object.action */
enum
{
	THROWABLE_STOP = 0,
	THROWABLE_STOP_END = 1,
};
/* platform_scenery_react_steps: object.action */
enum
{
	PLATFORM_SCENERY_REACT_IDLE = 0,
	PLATFORM_SCENERY_SETTLE = 1,
	PLATFORM_SCENERY_PRESS = 2,
};
/* obstacle_smashed_steps: object.action_step */
enum
{
	OBSTACLE_SMASHED = 0,
	OBSTACLE_SMASHED_END = 1,
};
/* obstacle_knocked_steps: object.action */
enum
{
	OBSTACLE_KNOCKED = 0,
	OBSTACLE_KNOCKED_FALL = 1,
};
/* shaking_scenery_shake_steps: object.action_step */
enum
{
	SHAKING_SCENERY_SHAKE = 0,
	SHAKING_SCENERY_SHAKE_SECOND = 1,
	SHAKING_SCENERY_SHAKE_THIRD = 2,
	SHAKING_SCENERY_SHAKE_FOURTH = 3,
	SHAKING_SCENERY_SHAKE_END = 4,
};
/* shaking_scenery_hit_from_above_steps: object.action */
enum
{
	SHAKING_SCENERY_DROP_BIT = 0,
	SHAKING_SCENERY_RECOVER = 1,
};
/* shaking_scenery_hit_steps: object.action */
enum
{
	SHAKING_SCENERY_DROP_FOOD = 0,
};
/* running_animal_hit_steps: object.action_step */
enum
{
	RUNNING_ANIMAL_KNOCKED = 0,
	RUNNING_ANIMAL_KNOCKED_AWAY = 1,
	RUNNING_ANIMAL_KNOCKED_BACK = 2,
	RUNNING_ANIMAL_GONE = 3,
};
/* dreamland_obstacle_drop_steps: object.action_step */
enum
{
	DREAMLAND_OBSTACLE_THROW_IN = 0,
	DREAMLAND_OBSTACLE_LAND = 1,
	DREAMLAND_OBSTACLE_SETTLE = 2,
};
/* rabbit_hit_steps: object.action_step */
enum
{
	RABBIT_HIT = 0,
	RABBIT_HIT_END = 1,
};
/* looping_scenery_update: object.state */
enum
{
	LOOPING_SCENERY_START = 0,
	LOOPING_SCENERY_WRAP = 1,
};
/* food_update: object.state */
enum
{
	FOOD_START = 0,
	FOOD_LIE = 1,
	FOOD_EATEN = 2,
	FOOD_EATEN_GROW = 3,
	FOOD_EATEN_VANISH = 4,
};
/* food_jump_out_update: object.state */
enum
{
	FOOD_JUMP_OUT_START = 0,
	FOOD_JUMP_OUT_BOUNCE = 1,
	FOOD_JUMP_OUT_EATEN_GROW = 3,
	FOOD_JUMP_OUT_EATEN_VANISH = 4,
	FOOD_JUMP_OUT_EXPIRE = 5,
	FOOD_JUMP_OUT_VANISH = 6,
};
/* fireman_goon_update: object.state */
enum
{
	FIREMAN_GOON_SETUP = 0,
	FIREMAN_GOON_ENTRANCE_STEPS = 1,
	ENEMY_HURT = 4,
};
/* fireman_goon_throw_update: object.action_step */
enum
{
	FIREMAN_GOON_THROW_WIND_UP = 0,
	FIREMAN_GOON_THROW = 1,
	FIREMAN_GOON_THROW_END = 2,
};
/* fireman_goon_missile_update: object.state */
enum
{
	FIREMAN_GOON_MISSILE_START = 0,
	FIREMAN_GOON_MISSILE_FLY = 1,
	FIREMAN_GOON_MISSILE_SPENT = 2,
	FIREMAN_GOON_MISSILE_END = 3,
};
/* one_eared_rabbit_update: object.state */
enum
{
	ONE_EARED_RABBIT_START = 0,
	ONE_EARED_RABBIT_ENTRANCE_STEPS = 1,
};
/* bystander_update: object.state */
enum
{
	BYSTANDER_START = 0,
	BYSTANDER_WAIT_CAR = 1,
	BYSTANDER_FLEE = 2,
	BYSTANDER_GONE = 3,
};
/* one_eared_rabbit_strike_update: object.action_step */
enum
{
	ONE_EARED_RABBIT_STRIKE_SWING = 0,
	ONE_EARED_RABBIT_STRIKE_HIT = 1,
	ONE_EARED_RABBIT_STRIKE_RECOVER = 2,
	ONE_EARED_RABBIT_STRIKE_END = 3,
};
/* clown_on_ball_update: object.state */
enum
{
	CLOWN_ON_BALL_START = 0,
	CLOWN_ON_BALL_POSE = 1,
};
/* clown_on_ball_strike_update: object.action_step */
enum
{
	CLOWN_ON_BALL_STRIKE_SWING = 0,
	CLOWN_ON_BALL_STRIKE = 1,
};
/* clown_ball_update: object.state */
enum
{
	CLOWN_BALL_START = 0,
	CLOWN_BALL_FALL = 1,
	CLOWN_BALL_FALL_2 = 2,
	CLOWN_BALL_VANISH = 3,
};
/* unused_homer_object_update: object.state */
enum
{
	UNUSED_HOMER_OBJECT_START = 0,
	UNUSED_HOMER_OBJECT_WAIT_NEAR = 1,
	UNUSED_HOMER_OBJECT_WAIT_HIT = 2,
	UNUSED_HOMER_OBJECT_RELEASE = 3,
	UNUSED_HOMER_OBJECT_REST = 4,
	UNUSED_HOMER_OBJECT_HOLD = 5,
};
/* clown_on_ball_jump_update: object.action_step */
enum
{
	CLOWN_ON_BALL_JUMP = 0,
	CLOWN_ON_BALL_JUMP_FALL = 1,
};
/* random_pose_figure_update: object.state */
enum
{
	RANDOM_POSE_FIGURE_START = 0,
	RANDOM_POSE_FIGURE_POSE = 1,
};
/* teacup_goon_update: object.state */
enum
{
	TEACUP_GOON_START = 0,
	TEACUP_GOON_WAIT_RIDE = 1,
	TEACUP_GOON_SHOWN_ON_RIDE = 2,
	TEACUP_GOON_RIDING = 3,
	TEACUP_GOON_LEAP_OFF = 4,
	TEACUP_GOON_LEAP_LAND = 5,
	TEACUP_GOON_READY = 6,
	TEACUP_GOON_READY_WAIT = 7,
	TEACUP_GOON_FIGHT_STEPS = 8,
	TEACUP_GOON_HOP_LAND = 9,
	TEACUP_GOON_HOP_WAIT = 10,
};
/* teacup_goon_ride_update: object.state */
enum
{
	TEACUP_GOON_RIDE_START = 0,
	TEACUP_GOON_RIDE_PUT_IN_ARMS = 1,
	TEACUP_GOON_RIDE_WAIT_SIGNAL = 2,
	TEACUP_GOON_RIDE_WAIT = 3,
	TEACUP_GOON_RIDE_WAIT_ENEMIES = 4,
	TEACUP_GOON_RIDE_END = 5,
};
/* teacup_goon_ride_arm_update: object.state */
enum
{
	TEACUP_GOON_RIDE_ARM_START = 0,
	TEACUP_GOON_RIDE_ARM_WAIT_START = 1,
	TEACUP_GOON_RIDE_ARM_TURN = 2,
	TEACUP_GOON_RIDE_ARM_TURN_FOR_TIME = 3,
	TEACUP_GOON_RIDE_ARM_TURN_UNTIL_EMPTY = 4,
};
/* clown_on_ball_charge_update: object.action_step */
enum
{
	CLOWN_ON_BALL_CHARGE_WIND_UP = 0,
	CLOWN_ON_BALL_CHARGE = 1,
	CLOWN_ON_BALL_CHARGE_TURN = 2,
	CLOWN_ON_BALL_CHARGE_END = 3,
};
/* clown_on_ball_pause_update: object.action_step */
enum
{
	CLOWN_ON_BALL_PAUSE = 0,
	CLOWN_ON_BALL_PAUSE_END = 1,
};
/* teacup_goon_piece_update: object.state */
enum
{
	TEACUP_GOON_PIECE_START = 0,
	TEACUP_GOON_PIECE_FALL = 1,
	TEACUP_GOON_PIECE_BLINK = 2,
};
/* bluebird_update: object.state */
enum
{
	BLUEBIRD_START = 0,
	BLUEBIRD_ENTER = 1,
	BLUEBIRD_LAND = 2,
	BLUEBIRD_SIT = 3,
	BLUEBIRD_SIT_FOR_TIME = 4,
	BLUEBIRD_JUMP = 5,
	BLUEBIRD_RUN_OFF = 6,
	BLUEBIRD_SPEED_UP = 7,
	BLUEBIRD_WAIT_LAUNCH = 8,
	BLUEBIRD_LAUNCH_FLY = 9,
	BLUEBIRD_SIT_ON_SCENERY = 10,
};
/* buzzing_chaser_update: object.state */
enum
{
	BUZZING_CHASER_START = 0,
	BUZZING_CHASER_RISE = 1,
	BUZZING_CHASER_SPIRAL_END = 2,
	BUZZING_CHASER_CHASE = 3,
	BUZZING_CHASER_FLY_OFF = 4,
	BUZZING_CHASER_IDLE = 5,
};
/* dropped_food_update: object.state */
enum
{
	DROPPED_FOOD_START = 0,
	DROPPED_FOOD_EATEN = 1,
	DROPPED_FOOD_EATEN_GROW = 2,
	DROPPED_FOOD_EATEN_VANISH = 3,
};
/* girl_with_food_update: object.state */
enum
{
	GIRL_WITH_FOOD_START = 0,
	GIRL_WITH_FOOD_WALK_IN = 1,
	GIRL_WITH_FOOD_DROP_FOOD = 2,
	GIRL_WITH_FOOD_AFTER_DROP = 3,
	GIRL_WITH_FOOD_WALKING = 4,
	GIRL_WITH_FOOD_TURN = 5,
	GIRL_WITH_FOOD_WAIT = 6,
};
/* caged_gorilla_update: object.state */
enum
{
	CAGED_GORILLA_START = 0,
	CAGED_GORILLA_IDLE = 1,
	CAGED_GORILLA_HIT = 2,
	CAGED_GORILLA_HIT_WAIT = 3,
	CAGED_GORILLA_RECOVER = 4,
	CAGED_GORILLA_RECOVER_END = 5,
};
/* krustyland_bear_update: object.state */
enum
{
	KRUSTYLAND_BEAR_START = 0,
	KRUSTYLAND_BEAR_WAIT_CAMERA = 1,
	KRUSTYLAND_BEAR_WAKE = 2,
	KRUSTYLAND_BEAR_START_OFF = 3,
	KRUSTYLAND_BEAR_RIDE = 4,
	KRUSTYLAND_BEAR_IDLE = 5,
};
/* item_update: object.state */
enum
{
	ITEM_START = 0,
	ITEM_LIE = 1,
	ITEM_LIE_2 = 2,
	ITEM_TAKEN = 3,
};
/* sideshow_bob_update: object.state */
enum
{
	SIDESHOW_BOB_START = 0,
	SIDESHOW_BOB_WALK_IN = 1,
	SIDESHOW_BOB_DROP_FOOD = 2,
	SIDESHOW_BOB_LEAVE = 3,
	SIDESHOW_BOB_WALKING = 4,
	SIDESHOW_BOB_PAUSE = 5,
	SIDESHOW_BOB_PAUSE_END = 6,
};
/* item_carrier_update: object.state */
enum
{
	ITEM_CARRIER_START = 0,
	ITEM_CARRIER_WALK_IN = 1,
	ITEM_CARRIER_PUT_DOWN = 2,
	ITEM_CARRIER_LEAVE = 3,
	ITEM_CARRIER_WALKING = 4,
	ITEM_CARRIER_PAUSE = 5,
	ITEM_CARRIER_PAUSE_END = 6,
};
/* carried_item_update: object.state */
enum
{
	CARRIED_ITEM_START = 0,
	CARRIED_ITEM_POP = 1,
	CARRIED_ITEM_FOOD_EATEN_GROW = 2,
	CARRIED_ITEM_FOOD_EATEN_VANISH = 3,
};
/* clown_on_ball_hop_update: object.action_step */
enum
{
	CLOWN_ON_BALL_HOP_AWAY = 0,
	CLOWN_ON_BALL_HOP = 1,
};
/* one_eared_rabbit_step_forward_update: object.action_step */
enum
{
	ONE_EARED_RABBIT_STEP_FORWARD = 0,
	ONE_EARED_RABBIT_STEP_FORWARD_END = 1,
};
/* looping_scenery_leaving_update: object.state */
enum
{
	LOOPING_SCENERY_WRAP_UNTIL_CAMERA = 1,
	LOOPING_SCENERY_LEAVE = 2,
};
/* unused_walking_donut_update: object.state */
enum
{
	UNUSED_WALKING_DONUT_START = 0,
	UNUSED_WALKING_DONUT_BOUNCE = 1,
	UNUSED_WALKING_DONUT_LAND = 2,
	UNUSED_WALKING_DONUT_SPEED_UP = 3,
};
/* kent_brockman_update: object.state */
enum
{
	KENT_BROCKMAN_START = 0,
	KENT_BROCKMAN_WAIT_HIT = 1,
	KENT_BROCKMAN_HIT_END = 2,
	KENT_BROCKMAN_REST = 3,
	KENT_BROCKMAN_BROKEN = 4,
};
/* unused_obstacle_update: what it is asked for */
enum
{
	UNUSED_OBSTACLE_START = 0,
	UNUSED_OBSTACLE_IDLE = 1,
	UNUSED_OBSTACLE_BREAK_STEPS = 254,
	UNUSED_OBSTACLE_BREAK_STEPS_2 = 255,
};
/* unused_obstacle_break_steps: object.action_step */
enum
{
	UNUSED_OBSTACLE_BREAK = 0,
	UNUSED_OBSTACLE_BREAK_END = 1,
};
/* fireman_goon_entrance_steps: object.action_step */
enum
{
	FIREMAN_GOON_WAIT_CAMERA = 0,
	FIREMAN_GOON_WALK_OUT = 1,
	FIREMAN_GOON_FIND_FLOOR = 2,
	FIREMAN_GOON_LAND = 3,
};
/* teacup_goon_hit_steps: object.action_step */
enum
{
	TEACUP_GOON_KNOCKED = 0,
	TEACUP_GOON_KNOCKED_FALL = 1,
	TEACUP_GOON_KNOCKED_WAIT = 2,
};
/* teacup_goon_fight_steps: object.action_step */
enum
{
	TEACUP_GOON_SWITCH_SIDE = 0,
	TEACUP_GOON_APPROACH = 1,
	TEACUP_GOON_CHARGE = 2,
	TEACUP_GOON_CHARGE_HIT = 3,
};
/* one_eared_rabbit_entrance_steps: object.action_step */
enum
{
	ONE_EARED_RABBIT_ENTRANCE_SHOW = 0,
	ONE_EARED_RABBIT_ENTRANCE_NEXT = 1,
	ONE_EARED_RABBIT_ENTRANCE_WAIT = 2,
	ONE_EARED_RABBIT_ENTRANCE_WALK = 3,
	ONE_EARED_RABBIT_ENTRANCE_REACH_FLOOR = 4,
};
/* clown_ball_burst_steps: object.action */
enum
{
	CLOWN_BALL_BURST = 0,
	CLOWN_BALL_BURST_END = 1,
};
/* barney_bystander_update: object.state */
enum
{
	BARNEY_BYSTANDER_SETUP = 0,
	BARNEY_BYSTANDER_POSE = 1,
	BARNEY_BYSTANDER_LEAVE = 253,
};
/* woman_in_green_carrier_update: object.state */
enum
{
	WOMAN_IN_GREEN_CARRIER_SETUP = 0,
	WOMAN_IN_GREEN_CARRIER_PICK_UP = 1,
	WOMAN_IN_GREEN_CARRIER_CARRY = 2,
	WOMAN_IN_GREEN_CARRIER_SET_DOWN = 3,
	WOMAN_IN_GREEN_CARRIER_STRAIGHTEN = 4,
	WOMAN_IN_GREEN_CARRIER_DONE = 5,
};
/* zombie_update: object.state */
enum
{
	ZOMBIE_SETUP = 0,
	ZOMBIE_COME_OUT = 1,
};
/* ghost_on_rope_update: object.state */
enum
{
	GHOST_ON_ROPE_SETUP = 0,
	GHOST_ON_ROPE_WAIT_MODE = 1,
	GHOST_ON_ROPE_WATCH = 2,
	GHOST_ON_ROPE_DROP = 3,
	GHOST_ON_ROPE_HANG = 4,
	GHOST_ON_ROPE_CLIMB = 5,
};
/* rising_zombie_update: object.state */
enum
{
	RISING_ZOMBIE_SETUP = 0,
	RISING_ZOMBIE_WAIT = 1,
	RISING_ZOMBIE_CLIMB_OUT = 2,
	RISING_ZOMBIE_AIM = 3,
	RISING_ZOMBIE_STAND = 4,
	RISING_ZOMBIE_RISE_UP = 5,
	RISING_ZOMBIE_SET_OFF = 6,
	RISING_ZOMBIE_DRIFT = 7,
	RISING_ZOMBIE_COUNT_DOWN = 8,
	RISING_ZOMBIE_SLOW_DOWN = 9,
	RISING_ZOMBIE_WAIT_2 = 10,
	RISING_ZOMBIE_CLIMB_OUT_2 = 11,
	RISING_ZOMBIE_CLIMB_OUT_AGAIN = 12,
	RISING_ZOMBIE_STAND_AGAIN = 13,
	RISING_ZOMBIE_WALK_OFF = 14,
};
/* zombie_swipe_action: object.action_step */
enum
{
	ZOMBIE_SWIPE_START = 0,
	ZOMBIE_SWIPE_HIT = 1,
	ZOMBIE_SWIPE_RECOVER = 2,
	ZOMBIE_SWIPE_STEP_BACK = 3,
	ZOMBIE_SWIPE_END = 4,
};
/* walking_woman_in_apron_update: object.state */
enum
{
	WALKING_WOMAN_IN_APRON_SETUP = 0,
	WALKING_WOMAN_IN_APRON_WAIT = 1,
	WALKING_WOMAN_IN_APRON_STEP_OUT = 2,
	WALKING_WOMAN_IN_APRON_STOP = 3,
	WALKING_WOMAN_IN_APRON_WALK_OFF = 4,
	WALKING_WOMAN_IN_APRON_RUN_OFF = 5,
	WALKING_WOMAN_IN_APRON_RUNNING = 6,
};
/* belly_dancer_watcher_update: object.state */
enum
{
	BELLY_DANCER_WATCHER_SETUP = 0,
	BELLY_DANCER_WATCHER_STAND = 1,
	BELLY_DANCER_WATCHER_WAIT_SIGNAL = 2,
	BELLY_DANCER_WATCHER_WAIT_HIT = 3,
};
/* moe_update: object.state */
enum
{
	MOE_SETUP = 0,
	MOE_STOP = 1,
	MOE_WAIT_POSE = 2,
	MOE_WAIT_FOR_SCROLL = 3,
	MOE_SHOW_PARENT = 4,
	MOE_WALK_RIGHT = 5,
	MOE_WANDER = 6,
	MOE_PACE = 7,
	MOE_LEAVE = 8,
	MOE_REMOVE_AT_EDGE = 9,
};
/* wandering_zombie_update: object.state */
enum
{
	WANDERING_ZOMBIE_SETUP = 0,
	WANDERING_ZOMBIE_WAIT = 1,
	WANDERING_ZOMBIE_SET_OFF = 2,
	WANDERING_ZOMBIE_WALK = 3,
	WANDERING_ZOMBIE_REMOVE_WHEN_GONE = 4,
};
/* zombie_burrow_action: object.action_step */
enum
{
	ZOMBIE_BURROW_START = 0,
	ZOMBIE_BURROW_MOVE = 1,
	ZOMBIE_BURROW_SURFACE = 2,
	ZOMBIE_BURROW_END = 3,
};
/* belly_dancer_thrower_update: object.state */
enum
{
	BELLY_DANCER_THROWER_SETUP = 0,
	BELLY_DANCER_THROWER_WAIT = 1,
	BELLY_DANCER_THROWER_WIND_UP = 2,
	BELLY_DANCER_THROWER_THROW = 3,
	BELLY_DANCER_THROWER_FOLLOW_THROUGH = 4,
	BELLY_DANCER_THROWER_REPEAT = 5,
	BELLY_DANCER_THROWER_HURT = 255,
};
/* spark_shot_update: object.state */
enum
{
	SPARK_SHOT_SETUP = 0,
	SPARK_SHOT_FLY = 1,
	SPARK_SHOT_BURST = 254,
	SPARK_SHOT_BURST_2 = 255,
};
/* zombie_leap_action: object.action_step */
enum
{
	ZOMBIE_LEAP_START = 0,
	ZOMBIE_LEAP_TAKE_OFF = 1,
	ZOMBIE_LEAP_RISE = 2,
	ZOMBIE_LEAP_FALL = 3,
	ZOMBIE_LEAP_TURN = 4,
	ZOMBIE_LEAP_END = 5,
};
/* lumberjack_update: object.state */
enum
{
	LUMBERJACK_SETUP = 0,
	LUMBERJACK_JUMP_IN = 1,
};
/* lumberjack_axe_action: object.action_step */
enum
{
	LUMBERJACK_AXE_START = 0,
	LUMBERJACK_AXE_SWING = 1,
	LUMBERJACK_AXE_RECOVER = 2,
	ENEMY_END_ACTION_WITH_ANIMATION = 3,
	LUMBERJACK_AXE_REST = 4,
	LUMBERJACK_AXE_PAUSE = 5,
	LUMBERJACK_AXE_WAIT = 6,
};
/* gorilla_update: object.state */
enum
{
	GORILLA_SETUP = 0,
	GORILLA_COME_IN = 1,
};
/* gorilla_punch_action: object.action_step */
enum
{
	GORILLA_PUNCH_START = 0,
	GORILLA_PUNCH_HIT = 1,
	GORILLA_PUNCH_END = 2,
};
/* grabbing_zombie_update: object.state */
enum
{
	GRABBING_ZOMBIE_SETUP = 0,
	GRABBING_ZOMBIE_COME_OUT = 1,
};
/* zombie_grab_action: object.action_step */
enum
{
	ZOMBIE_GRAB_START = 0,
	ZOMBIE_GRAB_REACH = 1,
	ZOMBIE_GRAB_HOLD = 2,
	ZOMBIE_GRAB_HOLD_LOOP = 3,
};
/* gorilla_leap_action: object.action_step */
enum
{
	GORILLA_LEAP_TAKE_OFF = 0,
	GORILLA_LEAP_RISE = 1,
	GORILLA_LEAP_FALL = 2,
};
/* gorilla_back_off_action: object.action_step */
enum
{
	GORILLA_BACK_OFF_START = 0,
	GORILLA_BACK_OFF_END = 1,
};
/* knight_update: object.state */
enum
{
	KNIGHT_SETUP = 0,
	KNIGHT_COME_IN = 1,
	KNIGHT_LOSE_FIRST_FORM = 255,
};
/* knight_strike_action: object.action_step */
enum
{
	KNIGHT_STRIKE_START = 0,
	KNIGHT_STRIKE_HIT = 1,
	KNIGHT_STRIKE_END = 2,
};
/* cloud_devil_update: object.state */
enum
{
	CLOUD_DEVIL_SETUP = 0,
	CLOUD_DEVIL_COME_IN = 1,
	CLOUD_DEVIL_FLY = 2,
	CLOUD_DEVIL_STOP_TO_SHOOT = 3,
	CLOUD_DEVIL_DROP_BOLT = 4,
	CLOUD_DEVIL_RESUME = 5,
};
/* lightning_bolt_update: object.state */
enum
{
	LIGHTNING_BOLT_SETUP = 0,
	LIGHTNING_BOLT_END = 1,
};
/* wandering_zombie_hit: object.action */
enum
{
	WANDERING_ZOMBIE_START_SINKING = 0,
	WANDERING_ZOMBIE_REMOVE_WHEN_SUNK = 1,
};
/* zombie_come_out: object.action */
enum
{
	ZOMBIE_START_COMING_OUT = 0,
	ZOMBIE_FINISH_RISING = 1,
	ZOMBIE_FINISH_CLIMBING = 2,
	ZOMBIE_REMOVE_WHEN_SUNK = 3,
	ZOMBIE_WALK_IN = 4,
};
/* ghost_on_rope_hurt: object.action_step */
enum
{
	GHOST_ON_ROPE_HURT_START = 0,
	GHOST_ON_ROPE_HURT_FLASH = 1,
};
/* grabbing_zombie_come_out: object.action_step */
enum
{
	GRABBING_ZOMBIE_PLACE = 0,
	GRABBING_ZOMBIE_RISE = 1,
	GRABBING_ZOMBIE_JOIN_FIGHT = 2,
};
/* lumberjack_jump_in: object.action_step */
enum
{
	LUMBERJACK_WALK_IN = 0,
	LUMBERJACK_JUMP_DOWN = 1,
	LUMBERJACK_LAND = 2,
};
/* gorilla_come_in: object.action_step */
enum
{
	GORILLA_ENTRANCE_SETUP = 0,
	GORILLA_WAIT_FOR_PLACE = 1,
	GORILLA_STEP_FORWARD = 2,
	GORILLA_REACH_FLOOR = 3,
	GORILLA_WALK_RIGHT_IN = 4,
	GORILLA_STOP = 5,
	GORILLA_TURN_TO_FRONT = 6,
	GORILLA_REACH_FLOOR_2 = 7,
	GORILLA_WALK_LEFT_IN = 8,
	GORILLA_STOP_2 = 9,
	GORILLA_TURN_TO_FRONT_2 = 10,
	GORILLA_REACH_FLOOR_3 = 11,
};
/* knight_lose_first_form: object.action_step */
enum
{
	KNIGHT_FALL = 0,
	KNIGHT_GET_UP = 1,
};
/* knight_come_in: object.action_step */
enum
{
	KNIGHT_CHOOSE_ENTRANCE = 0,
	KNIGHT_JUMP_IN = 1,
	KNIGHT_JUMP_RISE = 2,
	KNIGHT_JUMP_LAND = 3,
	KNIGHT_WALK_IN_START = 4,
	KNIGHT_WALK_IN = 5,
	KNIGHT_WALK_IN_END = 6,
	KNIGHT_JUMP_IN_STRAIGHT = 7,
	KNIGHT_JUMP_RISE_2 = 8,
	KNIGHT_JUMP_LAND_2 = 9,
	KNIGHT_LEAP_IN = 10,
	KNIGHT_LEAP_RISE = 11,
	KNIGHT_LEAP_LAND = 12,
};
/* cloud_devil_come_in: object.action_step */
enum
{
	CLOUD_DEVIL_APPEAR = 0,
	CLOUD_DEVIL_START_FLYING = 1,
	CLOUD_DEVIL_WAIT_TO_FLY = 2,
};
/* cloud_devil_hurt: object.action_step */
enum
{
	CLOUD_DEVIL_HURT_START = 0,
	CLOUD_DEVIL_HURT_SHAKE = 1,
};
/* cloud_devil_die: object.action_step */
enum
{
	CLOUD_DEVIL_DIE_START = 0,
	CLOUD_DEVIL_DIE_FALL = 1,
	CLOUD_DEVIL_DIE_END = 2,
};
/* spark_shot_burst: object.action_step */
enum
{
	SPARK_SHOT_BURST_START = 0,
	SPARK_SHOT_REMOVE = 1,
};
/* belly_dancer_thrower_hurt: object.action_step */
enum
{
	BELLY_DANCER_THROWER_RUN_OFF = 0,
	BELLY_DANCER_THROWER_RUNNING = 1,
};
/* unused_belly_dancer_thrower_run_step: object.action_step */
enum
{
	BELLY_DANCER_THROWER_STAGGER = 0,
	BELLY_DANCER_THROWER_RECOVER = 1,
};
/* barney_bystander_leave: object.action */
enum
{
	BARNEY_BYSTANDER_TURN_AWAY = 0,
	BARNEY_BYSTANDER_WALK_OFF = 1,
	BARNEY_BYSTANDER_WALKING = 2,
};
/* barney_bystander_hurt: object.action */
enum
{
	BARNEY_BYSTANDER_REEL = 0,
};
/* woman_in_green_carrier_hurt: object.action */
enum
{
	WOMAN_IN_GREEN_CARRIER_RUN_OFF = 0,
	WOMAN_IN_GREEN_CARRIER_RUNNING = 1,
};
/* robot_update: object.state */
enum
{
	ROBOT_SETUP = 0,
	ROBOT_HIT_REACTION = 4,
};
/* robot_near_shock_action: object.action_step */
enum
{
	ROBOT_NEAR_SHOCK_START = 0,
	ROBOT_NEAR_SHOCK_SPARKS = 1,
	ROBOT_ATTACK_END = 2,
};
/* robot_far_shock_action: object.action_step */
enum
{
	ROBOT_FAR_SHOCK_START = 0,
	ROBOT_FAR_SHOCK_SPARKS = 1,
};
/* robot_punch_action: object.action_step */
enum
{
	ROBOT_PUNCH_START = 0,
	ROBOT_PUNCH_FIRST_HIT = 1,
	ROBOT_PUNCH_RECOVER = 2,
	ROBOT_PUNCH_SECOND_HIT = 3,
	ROBOT_PUNCH_RECOVER_AGAIN = 4,
	ROBOT_PUNCH_ATTACK_END_WITH_ANIMATION = 5,
};
/* robot_combo_action: object.action_step */
enum
{
	ROBOT_COMBO_WIND_UP = 0,
	ROBOT_COMBO_READY = 1,
	ROBOT_NEAR_SHOCK_BEGIN = 2,
	ROBOT_COMBO_NEAR_SHOCK_SPARKS = 3,
	ROBOT_FAR_SHOCK_BEGIN = 4,
	ROBOT_COMBO_FAR_SHOCK_SPARKS = 5,
	ROBOT_COMBO_PAUSE = 6,
	ROBOT_COMBO_READY_2 = 7,
	ROBOT_COMBO_TURN = 8,
	ROBOT_NEAR_SHOCK_BEGIN_2 = 9,
	ROBOT_COMBO_NEAR_SHOCK_SPARKS_2 = 10,
	ROBOT_FAR_SHOCK_BEGIN_2 = 11,
	ROBOT_COMBO_FAR_SHOCK_SPARKS_2 = 12,
	ROBOT_COMBO_ATTACK_END_WITH_ANIMATION = 13,
};
/* robot_launch_part_action: object.action_step */
enum
{
	ROBOT_LAUNCH_PART_START = 0,
	ROBOT_LAUNCH_PART_RELEASE = 1,
	ROBOT_LAUNCH_PART_WAIT = 2,
	ROBOT_LAUNCH_PART_ATTACK_END_WITH_ANIMATION = 3,
};
/* ninja_update: object.state */
enum
{
	NINJA_SETUP = 0,
	NINJA_COME_IN = 1,
	NINJA_LEAVE = 6,
};
/* ninja_crouch_strike_action: object.action_step */
enum
{
	NINJA_CROUCH = 0,
	NINJA_CROUCH_STRIKE_START = 1,
	NINJA_CROUCH_STRIKE_HIT = 2,
	NINJA_CROUCH_STRIKE_ATTACK_RECOVER = 3,
	NINJA_CROUCH_STRIKE_ATTACK_END = 4,
};
/* robot_part_update: object.state */
enum
{
	ROBOT_PART_SETUP = 0,
	ROBOT_PART_LAUNCH = 1,
	ROBOT_PART_FLY_AWAY = 2,
};
/* ninja_slash_action: object.action_step */
enum
{
	NINJA_SLASH_START = 0,
	NINJA_SLASH_HIT = 1,
	NINJA_ATTACK_RECOVER = 2,
	NINJA_ATTACK_END = 3,
};
/* ninja_throw_action: object.action_step */
enum
{
	NINJA_THROW_START = 0,
	NINJA_THROW_RELEASE = 1,
	NINJA_THROW_ATTACK_END = 2,
};
/* ninja_star_update: object.state */
enum
{
	NINJA_STAR_SETUP = 0,
	NINJA_STAR_FLY = 1,
};
/* robot_piece_update: object.state */
enum
{
	ROBOT_PIECE_SETUP = 0,
	ROBOT_PIECE_WAIT = 1,
	ROBOT_PIECE_FALL = 2,
	ROBOT_PIECE_BOUNCE = 3,
	ROBOT_PIECE_BURST = 4,
};
/* ninja_jump_attack_action: object.action_step */
enum
{
	NINJA_JUMP_ATTACK_START = 0,
	NINJA_JUMP_ATTACK_TAKE_OFF = 1,
	NINJA_JUMP_ATTACK_SPIN = 2,
	NINJA_JUMP_ATTACK_DIVE = 3,
	NINJA_JUMP_ATTACK_FALL = 4,
};
/* ninja_rush_action: object.action_step */
enum
{
	NINJA_RUSH_START = 0,
	NINJA_RUSH_RUN = 1,
	NINJA_RUSH_LEAP = 2,
	NINJA_RUSH_END = 3,
};
/* ninja_hop_strike_action: object.action_step */
enum
{
	NINJA_HOP_STRIKE_START = 0,
	NINJA_HOP_STRIKE_HIT = 1,
};
/* ninja_fighter_update: object.state */
enum
{
	NINJA_FIGHTER_SETUP = 0,
};
/* goon_lift_update: object.state */
enum
{
	GOON_LIFT_SETUP = 0,
	GOON_LIFT_ARRIVE = 1,
	GOON_LIFT_STOP = 2,
	GOON_LIFT_DESCEND = 3,
	GOON_LIFT_SETTLE = 4,
	GOON_LIFT_OPEN = 5,
	GOON_LIFT_RISE = 6,
	GOON_LIFT_REMOVE = 7,
};
/* goon_lift_part_update: object.state */
enum
{
	GOON_LIFT_PART_SETUP = 0,
	GOON_LIFT_PART_WAIT_FOR_LIFT = 1,
	GOON_LIFT_PART_CHANGE = 2,
	GOON_LIFT_PART_IDLE = 3,
};
/* ninja_vanish_action: object.action_step */
enum
{
	NINJA_VANISH_START = 0,
	NINJA_VANISH_PUFF = 1,
	NINJA_VANISH_MOVE = 2,
	NINJA_VANISH_REAPPEAR = 3,
	NINJA_VANISH_SOLID = 4,
	NINJA_VANISH_END = 5,
};
/* bouncing_prop_update: object.state */
enum
{
	BOUNCING_PROP_SETUP = 0,
	BOUNCING_PROP_FOLLOW = 1,
	BOUNCING_PROP_FOLLOW_2 = 2,
	BOUNCING_PROP_STOP = 3,
	BOUNCING_PROP_BOUNCE_START = 4,
	BOUNCING_PROP_BOUNCE = 5,
	BOUNCING_PROP_KNOCKED = 6,
	BOUNCING_PROP_LEAVE = 254,
	BOUNCING_PROP_FALL_IN = 255,
};
/* robot_spark_update: object.state */
enum
{
	ROBOT_SPARK_SETUP = 0,
	ROBOT_SPARK_FADE = 1,
};
/* robot_scrap_update: object.state */
enum
{
	ROBOT_SCRAP_SETUP = 0,
	ROBOT_SCRAP_LIE = 1,
	ROBOT_SCRAP_LIE_2 = 2,
	ROBOT_SCRAP_PICK_UP = 3,
	ROBOT_SCRAP_THROW = 4,
	ROBOT_SCRAP_FLY = 5,
	ROBOT_SCRAP_DROP = 6,
	ROBOT_SCRAP_DROP_LAND = 7,
};
/* ninja_thrower_update: object.state */
enum
{
	NINJA_THROWER_SETUP = 0,
};
/* donut_update: object.state */
enum
{
	DONUT_SETUP = 0,
	DONUT_COME_IN = 1,
};
/* flying_saxophone_update: object.state */
enum
{
	FLYING_SAXOPHONE_SETUP = 0,
	FLYING_SAXOPHONE_COME_IN = 1,
	FLYING_SAXOPHONE_FLY = 2,
	FLYING_SAXOPHONE_VOLLEY = 3,
	FLYING_SAXOPHONE_SINGLE_THROW = 4,
};
/* robot_advance_shock_action: object.action_step */
enum
{
	ROBOT_ADVANCE_SHOCK_START = 0,
	ROBOT_ADVANCE_SHOCK_SPARKS = 1,
};
/* donut_roll_action: object.action_step */
enum
{
	DONUT_ROLL_START = 0,
	DONUT_ROLL_GO = 1,
	DONUT_ROLL_END = 2,
};
/* donut_throw_action: object.action_step */
enum
{
	DONUT_THROW_START = 0,
	DONUT_THROW_RELEASE = 1,
	DONUT_THROW_END = 2,
};
/* donut_shot_update: object.state */
enum
{
	DONUT_SHOT_SETUP = 0,
	DONUT_SHOT_FLY = 1,
};
/* flying_saxophone_shot_update: object.state */
enum
{
	FLYING_SAXOPHONE_SHOT_SETUP = 0,
	FLYING_SAXOPHONE_SHOT_FALL = 1,
	FLYING_SAXOPHONE_SHOT_BURST = 2,
	FLYING_SAXOPHONE_SHOT_REMOVE = 3,
};
/* bouncing_prop_leave: object.action_step */
enum
{
	BOUNCING_PROP_LEAVE_START = 0,
	BOUNCING_PROP_FLY_AWAY = 1,
	BOUNCING_PROP_SHRINK_AWAY = 2,
	BOUNCING_PROP_RISE_OUT = 3,
};
/* bouncing_prop_bounce: object.action_step */
enum
{
	BOUNCING_PROP_BOUNCE_OFF_EDGE = 0,
	BOUNCING_PROP_LAND = 1,
};
/* ninja_leave: object.action_step */
enum
{
	NINJA_LEAVE_START = 0,
	NINJA_LEAVE_END = 1,
};
/* ninja_come_in: object.action_step */
enum
{
	NINJA_CHOOSE_ENTRANCE = 0,
	NINJA_RUN_IN = 1,
	NINJA_RUN_IN_END = 2,
	NINJA_APPEAR = 3,
	NINJA_APPEAR_END = 4,
	NINJA_RISE_IN = 5,
	NINJA_DROP_FORWARD = 6,
	NINJA_DROP_LAND = 7,
	NINJA_LEAP_IN = 8,
	NINJA_LEAP_FORWARD = 9,
	NINJA_LEAP_STOP_FORWARD = 10,
	NINJA_LEAP_LAND = 11,
	NINJA_RUN_AND_JUMP_IN = 12,
	NINJA_JUMP_ONTO_LEDGE = 13,
	NINJA_JUMP_BACK = 14,
	NINJA_LEAP_STOP_FORWARD_2 = 15,
	NINJA_LEAP_LAND_2 = 16,
	NINJA_APPEAR_2 = 17,
	NINJA_SPLIT = 18,
	NINJA_SPLIT_MOVE = 19,
	NINJA_SPLIT_FLICKER = 20,
	NINJA_SPLIT_COPY = 21,
	NINJA_WAIT_TO_STEP_OUT = 22,
	NINJA_STEP_OUT = 23,
	NINJA_STEP_OUT_END = 24,
	NINJA_DASH_IN = 25,
	NINJA_DASH_IN_END = 26,
	NINJA_FALL_IN = 27,
	NINJA_FALL_IN_LAND = 28,
};
/* robot_scrap_burst: object.action */
enum
{
	ROBOT_SCRAP_BURST_START = 0,
	ROBOT_SCRAP_REMOVE = 1,
};
/* robot_hit_reaction: object.action_step */
enum
{
	ROBOT_HIT_LAND = 0,
	ROBOT_HIT_STRIKE_BACK = 1,
	ROBOT_HIT_STRIKE_BACK_RECOVER = 2,
	ROBOT_HIT_STRIKE_BACK_SECOND = 3,
	ROBOT_HIT_CHOOSE_ACTION = 4,
	ROBOT_BREAK_DOWN = 5,
	ROBOT_EXPLODE = 6,
};
/* donut_come_in: object.action_step */
enum
{
	DONUT_CHOOSE_ENTRANCE = 0,
	DONUT_FALL_IN_START = 1,
	DONUT_FLY_ACROSS = 2,
	DONUT_FLY_UP_AND_GROW = 3,
	DONUT_DROP_DOWN = 4,
	DONUT_DROP_SLOW = 5,
	DONUT_LAND = 6,
	DONUT_WALK_IN = 7,
	DONUT_WALK_IN_END = 8,
};
/* flying_saxophone_come_in: object.action_step */
enum
{
	FLYING_SAXOPHONE_LEAP_IN = 0,
	FLYING_SAXOPHONE_DESCEND = 1,
	FLYING_SAXOPHONE_HOVER = 2,
	FLYING_SAXOPHONE_RISE = 3,
	FLYING_SAXOPHONE_TAKE_OFF = 4,
};
/* flying_saxophone_hurt: object.action_step */
enum
{
	FLYING_SAXOPHONE_HURT_START = 0,
	FLYING_SAXOPHONE_HURT_SHAKE = 1,
};
/* flying_saxophone_die: object.action_step */
enum
{
	FLYING_SAXOPHONE_DIE_START = 0,
	FLYING_SAXOPHONE_DIE_FALL = 1,
	FLYING_SAXOPHONE_DIE_END = 2,
};
/* dreamland_boss_shadow_update: object.state */
enum
{
	DREAMLAND_BOSS_SHADOW_SETUP = 0,
	DREAMLAND_BOSS_SHADOW_FOLLOW = 1,
};
/* dreamland_boss_chain_update: object.state */
enum
{
	DREAMLAND_BOSS_CHAIN_SETUP = 0,
	DREAMLAND_BOSS_CHAIN_LEAD = 1,
	DREAMLAND_BOSS_CHAIN_LINK_SETUP = 2,
	DREAMLAND_BOSS_CHAIN_LINK_STAGGER = 3,
	DREAMLAND_BOSS_CHAIN_LINK_FOLLOW = 4,
	DREAMLAND_BOSS_CHAIN_POP = 254,
	DREAMLAND_BOSS_CHAIN_POP_2 = 255,
};
/* dreamland_boss_chain_head_update: object.state */
enum
{
	DREAMLAND_BOSS_CHAIN_HEAD_SETUP = 0,
	DREAMLAND_BOSS_CHAIN_HEAD_FOLLOW_PATH = 1,
	DREAMLAND_BOSS_CHAIN_HEAD_CHOOSE_LASH = 2,
	DREAMLAND_BOSS_CHAIN_HEAD_LASH = 3,
	DREAMLAND_BOSS_CHAIN_HEAD_WITHDRAW = 4,
	DREAMLAND_BOSS_CHAIN_HEAD_RETRACT = 5,
};
/* chain_holder_update: object.state */
enum
{
	CHAIN_HOLDER_SETUP = 0,
	CHAIN_HOLDER_PUT_OUT_CHAIN = 1,
	CHAIN_HOLDER_WATCH = 2,
};
/* boss_ball_update: object.state */
enum
{
	BOSS_BALL_SETUP = 0,
	BOSS_BALL_FLY_OUT = 1,
	BOSS_BALL_HOME_IN = 2,
	BOSS_BALL_LAND = 3,
	BOSS_BALL_BURST_OUT = 4,
	BOSS_BALL_REMOVE = 5,
	BOSS_BALL_BURST = 6,
	BOSS_BALL_BURST_OUT_2 = 7,
	BOSS_BALL_REMOVE_2 = 8,
};
/* boss_ball_trail_update: object.state */
enum
{
	BOSS_BALL_TRAIL_SETUP = 0,
	BOSS_BALL_TRAIL_FADE = 1,
};
/* dreamland_boss_run_step: object.state */
enum
{
	DREAMLAND_BOSS_SETUP = 0,
	DREAMLAND_BOSS_ENTRANCE = 1,
	DREAMLAND_BOSS_FLINCH = 2,
	DREAMLAND_BOSS_CHASE = 3,
	DREAMLAND_BOSS_CHARGE = 4,
	DREAMLAND_BOSS_FIRST_FORM_HIT = 5,
	DREAMLAND_BOSS_CHANGE_TO_SECOND_FORM = 6,
	DREAMLAND_BOSS_POSE = 7,
	DREAMLAND_BOSS_LEAP = 8,
	DREAMLAND_BOSS_SECOND_FORM_HIT = 9,
	DREAMLAND_BOSS_CHANGE_TO_THIRD_FORM = 10,
	DREAMLAND_BOSS_THIRD_FORM_WALK = 11,
	DREAMLAND_BOSS_SPIT = 12,
	DREAMLAND_BOSS_THIRD_FORM_HIT = 13,
	DREAMLAND_BOSS_CHANGE_TO_LAST_FORM = 14,
	DREAMLAND_BOSS_WOBBLE = 15,
	DREAMLAND_BOSS_CREEP = 16,
	DREAMLAND_BOSS_LASH = 17,
	DREAMLAND_BOSS_FLINCH_2 = 18,
	DREAMLAND_BOSS_DEFEAT = 19,
};
/* dreamland_boss_entrance: object.dreamland_boss.routine_step */
enum
{
	DREAMLAND_BOSS_APPEAR = 0,
	DREAMLAND_BOSS_DROP_IN = 1,
	DREAMLAND_BOSS_BOUNCE_IN = 2,
	DREAMLAND_BOSS_SETTLE = 3,
	DREAMLAND_BOSS_SHRINK = 4,
	DREAMLAND_BOSS_ENTRANCE_POSE = 5,
	DREAMLAND_BOSS_ENTRANCE_POSE_END = 6,
	DREAMLAND_BOSS_START_FIGHT = 7,
};
/* dreamland_boss_flinch: object.action_step */
enum
{
	DREAMLAND_BOSS_FLINCH_START = 0,
	DREAMLAND_BOSS_FLINCH_END = 1,
};
/* dreamland_boss_chase: object.dreamland_boss.routine_step */
enum
{
	DREAMLAND_BOSS_CHASE_START = 0,
	DREAMLAND_BOSS_CHASE_LEG = 1,
	DREAMLAND_BOSS_CHASE_RUN = 2,
	DREAMLAND_BOSS_CHASE_NEXT_LEG = 3,
	DREAMLAND_BOSS_CHASE_REST = 4,
	DREAMLAND_BOSS_CHASE_REST_END = 5,
};
/* dreamland_boss_charge: object.dreamland_boss.routine_step */
enum
{
	DREAMLAND_BOSS_CHARGE_WIND_UP = 0,
	DREAMLAND_BOSS_CHARGE_DASH = 1,
	DREAMLAND_BOSS_CHARGE_END = 2,
};
/* dreamland_boss_change_to_second_form: object.dreamland_boss.change_step */
enum
{
	DREAMLAND_BOSS_SECOND_CHANGE_START = 0,
	DREAMLAND_BOSS_SECOND_CHANGE_FLASH = 1,
	DREAMLAND_BOSS_SECOND_FORM_START = 2,
};
/* dreamland_boss_first_form_hit: object.action_step */
enum
{
	DREAMLAND_BOSS_FIRST_FORM_HIT_START = 0,
	DREAMLAND_BOSS_KNOCKED_UP = 1,
	DREAMLAND_BOSS_KNOCKED_RISE = 2,
	DREAMLAND_BOSS_KNOCKED_FALL = 3,
	DREAMLAND_BOSS_KNOCKED_LAND = 4,
	DREAMLAND_BOSS_KNOCKED_GET_UP = 5,
	DREAMLAND_BOSS_FIRST_FORM_FLASH_END = 254,
	DREAMLAND_BOSS_FIRST_FORM_FLASH_END_CHARGE = 255,
};
/* dreamland_boss_pose: object.dreamland_boss.routine_step */
enum
{
	DREAMLAND_BOSS_NEXT_POSE = 0,
	DREAMLAND_BOSS_HOLD_POSE = 1,
};
/* dreamland_boss_leap: object.dreamland_boss.routine_step */
enum
{
	DREAMLAND_BOSS_LEAP_CROUCH = 0,
	DREAMLAND_BOSS_LEAP_TAKE_OFF = 1,
	DREAMLAND_BOSS_LEAP_RISE = 2,
	DREAMLAND_BOSS_LEAP_FALL = 3,
	DREAMLAND_BOSS_LEAP_REBOUND = 4,
	DREAMLAND_BOSS_LEAP_LAND = 5,
};
/* dreamland_boss_second_form_hit: object.action_step */
enum
{
	DREAMLAND_BOSS_SECOND_FORM_HIT_START = 0,
	DREAMLAND_BOSS_SECOND_FORM_REEL = 1,
	DREAMLAND_BOSS_SECOND_FORM_RECOVER = 2,
	DREAMLAND_BOSS_SECOND_FORM_FLASH_END = 255,
};
/* dreamland_boss_change_to_third_form: object.dreamland_boss.change_step */
enum
{
	DREAMLAND_BOSS_THIRD_CHANGE_START = 0,
	DREAMLAND_BOSS_THIRD_CHANGE_LAND = 1,
	DREAMLAND_BOSS_THIRD_CHANGE_FLASH = 2,
	DREAMLAND_BOSS_THIRD_CHANGE_KIND = 3,
	DREAMLAND_BOSS_THIRD_FORM_START = 4,
};
/* dreamland_boss_third_form_walk: object.dreamland_boss.routine_step */
enum
{
	DREAMLAND_BOSS_THIRD_FORM_WALK_START = 0,
	DREAMLAND_BOSS_THIRD_FORM_APPROACH = 1,
	DREAMLAND_BOSS_THIRD_FORM_CLOSE_IN = 2,
};
/* dreamland_boss_spit: object.dreamland_boss.routine_step */
enum
{
	DREAMLAND_BOSS_SPIT_START = 0,
	DREAMLAND_BOSS_SPIT_BALL = 1,
	DREAMLAND_BOSS_SPIT_END = 2,
};
/* dreamland_boss_third_form_hit: object.action_step */
enum
{
	DREAMLAND_BOSS_THIRD_FORM_HIT_START = 0,
	DREAMLAND_BOSS_THIRD_FORM_REEL = 1,
	DREAMLAND_BOSS_THIRD_FORM_REEL_ON = 2,
	DREAMLAND_BOSS_THIRD_FORM_REEL_MORE = 3,
	DREAMLAND_BOSS_THIRD_FORM_RECOVER = 4,
	DREAMLAND_BOSS_THIRD_FORM_FLASH_END = 254,
	DREAMLAND_BOSS_THIRD_FORM_FLASH_END_SPIT = 255,
};
/* dreamland_boss_change_to_last_form: object.dreamland_boss.change_step */
enum
{
	DREAMLAND_BOSS_LAST_CHANGE_START = 0,
	DREAMLAND_BOSS_LAST_CHANGE_POSE = 1,
	DREAMLAND_BOSS_LAST_CHANGE_KIND = 2,
	DREAMLAND_BOSS_LAST_FORM_START = 3,
};
/* dreamland_boss_wobble: object.dreamland_boss.routine_step */
enum
{
	DREAMLAND_BOSS_WOBBLE_START = 0,
	DREAMLAND_BOSS_SQUASH_SHORT = 1,
	DREAMLAND_BOSS_STRETCH_BACK_UP = 2,
	DREAMLAND_BOSS_SQUEEZE_NARROW = 3,
	DREAMLAND_BOSS_WIDEN_BACK = 4,
	DREAMLAND_BOSS_WOBBLE_WAIT = 5,
	DREAMLAND_BOSS_PUT_OUT_CHAIN = 6,
	DREAMLAND_BOSS_LAST_FORM_FIGHT = 7,
};
/* dreamland_boss_creep: object.dreamland_boss.routine_step */
enum
{
	DREAMLAND_BOSS_CREEP_START = 0,
	DREAMLAND_BOSS_CREEP_END = 1,
};
/* dreamland_boss_lash: object.dreamland_boss.routine_step */
enum
{
	DREAMLAND_BOSS_LASH_START = 0,
	DREAMLAND_BOSS_LASH_END = 1,
};
/* dreamland_boss_defeat: object.action_step */
enum
{
	DREAMLAND_BOSS_DEFEAT_START = 0,
	DREAMLAND_BOSS_DEFEAT_REACH_MIDDLE = 1,
	DREAMLAND_BOSS_DEFEAT_POP_CHAIN = 2,
	DREAMLAND_BOSS_DEFEAT_BURST = 3,
	DREAMLAND_BOSS_DEFEAT_RELEASE = 4,
	DREAMLAND_BOSS_DEFEAT_BOUNCE = 5,
	DREAMLAND_BOSS_DEFEAT_LAND = 6,
	DREAMLAND_BOSS_DEFEAT_VANISH = 7,
};
/* dreamland_boss_chain_pop: object.action_step */
enum
{
	DREAMLAND_BOSS_CHAIN_POP_START = 0,
	DREAMLAND_BOSS_CHAIN_POP_NEXT = 1,
	DREAMLAND_BOSS_CHAIN_POP_END = 2,
};
/* door_street_run: object.state */
enum
{
	STREET_DOOR_START = 0,
	DOOR_WAIT_FOR_PLACE = 1,
	STREET_DOOR_OPEN = 2,
	STREET_DOOR_LET_OUT_ENEMIES = 3,
	DOOR_WAIT_FOR_ANIMATION = 4,
	STREET_DOOR_CLOSE = 5,
	DOOR_IDLE = 6,
};
/* door_shop_run: object.state */
enum
{
	SHOP_DOOR_START = 0,
	SHOP_DOOR_OPEN = 2,
	SHOP_DOOR_LET_OUT_ENEMIES = 3,
	SHOP_DOOR_FINISH = 4,
	SHOP_DOOR_IDLE = 5,
};
/* door_glass_run: object.state */
enum
{
	GLASS_DOOR_START = 0,
	GLASS_DOOR_OPEN = 2,
	GLASS_DOOR_LET_OUT_ENEMIES = 3,
	GLASS_DOOR_CLOSE = 5,
};
/* kid_in_sunglasses_run: object.state */
enum
{
	KID_IN_SUNGLASSES_START = 0,
	KID_IN_SUNGLASSES_WAIT_FOR_SCROLL = 1,
	KID_IN_SUNGLASSES_RUN_IN = 2,
	KID_IN_SUNGLASSES_TURN_AWAY = 3,
	KID_IN_SUNGLASSES_WAIT_FOR_FLOOR = 4,
	KID_IN_SUNGLASSES_WALK_BACK_RIGHT = 5,
	KID_IN_SUNGLASSES_STOP = 6,
	KID_IN_SUNGLASSES_WALK_LEFT = 7,
	KID_IN_SUNGLASSES_DASH_LEFT = 8,
	KID_IN_SUNGLASSES_STAND = 9,
	KID_IN_SUNGLASSES_WALK_LEFT_2 = 10,
	KID_IN_SUNGLASSES_IDLE = 11,
};
/* car_doors_run: object.state */
enum
{
	CAR_DOORS_START = 0,
	CAR_DOORS_WAIT_FOR_SCROLL = 1,
	CAR_DOORS_WAIT = 2,
	CAR_DOORS_OPEN = 3,
	CAR_DOORS_HOLD_OPEN = 4,
	CAR_DOORS_WAIT_FOR_ANIMATION = 5,
	CAR_DOORS_SHAKE_AND_UNLOAD = 6,
	CAR_DOORS_CLOSE = 7,
	CAR_DOORS_CLOSED = 8,
	CAR_DOORS_WAIT_FOR_ANIMATION_2 = 9,
	CAR_DOORS_SHAKE = 10,
	CAR_DOORS_IDLE = 11,
};
/* player_run_state: object.player.player_state */
enum
{
	PLAYER_STAND = 0,
	PLAYER_HOLDS_BALLOON = 1,
	PLAYER_JUMP = 2,
	PLAYER_FALL = 3,
	PLAYER_THROW_THROWABLE = 4,
	PLAYER_THROW_OBSTACLE = 5,
	PLAYER_BROOM_SWING = 6,
	PLAYER_HAMMER_SWING = 7,
	PLAYER_SLINGSHOT_SHOT = 8,
	PLAYER_ATTACK_1 = 9,
	PLAYER_ATTACK_2 = 10,
	PLAYER_ATTACK_3 = 11,
	PLAYER_ATTACK_FINISH = 12,
	PLAYER_JUMP_KICK = 13,
	PLAYER_DROP_AFTER_CRASH = 14,
	PLAYER_FLUNG_AT_SCREEN = 15,
	PLAYER_WAIT_FOR_ANIMATION = 16,
	PLAYER_SQUASHED = 17,
	PLAYER_WAIT_FOR_ANIMATION_2 = 18,
	PLAYER_WAIT_FOR_ANIMATION_3 = 19,
	PLAYER_KNOCKED_FLYING = 20,
	PLAYER_KNOCKED_DOWN = 21,
	PLAYER_LYING_DOWN = 22,
	PLAYER_CRASHED = 23,
	PLAYER_KNOCKED_UP = 24,
	PLAYER_KNOCKED_UP_2 = 25,
	PLAYER_STUNNED = 26,
	PLAYER_STUNNED_2 = 27,
	PLAYER_HELD = 28,
	PLAYER_PICKS_UP = 29,
	PLAYER_WAIT_FOR_ANIMATION_4 = 30,
	PLAYER_LOSE_LIFE = 31,
	PLAYER_GAME_OVER_START = 32,
	PLAYER_GAME_OVER_RISE = 33,
	PLAYER_GAME_OVER_END = 34,
	PLAYER_WAIT_FOR_ANIMATION_5 = 35,
	PLAYER_WAIT_FOR_ANIMATION_6 = 36,
	PLAYER_IDLE = 37,
	PLAYER_JUMP_IN = 38,
	PLAYER_DROP_IN = 39,
	PLAYER_DROP_AFTER_CRASH_2 = 40,
	PLAYER_CHOOSE_ATTACK = 41,
	PLAYER_HOLD_POSE = 42,
	PLAYER_THROW_WEAPON_AWAY = 43,
	PLAYER_WORK_HEAVY_OBJECT = 44,
	PLAYER_HEAVE_HEAVY_OBJECT = 45,
	PLAYER_KEEP_LIFE = 46,
	PLAYER_END_ON_ANIMATION = 47,
	PLAYER_TEAM_READY = 48,
	PLAYER_TEAM_START = 49,
	PLAYER_TEAM_MOVE = 50,
	PLAYER_TEAM_JUMP = 51,
	PLAYER_TEAM_FALL = 52,
	PLAYER_ATTACK_FALL = 53,
	PLAYER_ATTACK_FALL_2 = 54,
	PLAYER_TEAM_THROWN = 55,
	PLAYER_TEAM_ATTACK_HOMER = 56,
	PLAYER_KEEP_LIFE_2 = 57,
	PLAYER_GRABBED_AND_HIT = 58,
	PLAYER_ESCAPE = 59,
	PLAYER_STUCK_ON_SCREEN = 60,
	PLAYER_SLIDE_DOWN_SCREEN = 61,
	PLAYER_PEEL_OFF_SCREEN = 62,
	PLAYER_KEEP_LIFE_3 = 63,
	PLAYER_NEXT_STATE_AT_ANIMATION_END = 64,
	PLAYER_LAND_AT_ANIMATION_END = 65,
};
/* player_use_held: what it is asked for */
enum
{
	PLAYER_START_THROW_THROWABLE = 0,
	PLAYER_START_THROW = 1,
	PLAYER_START_BROOM_SWING = 2,
	PLAYER_START_SWING = 3,
	PLAYER_START_SLINGSHOT_SHOT = 4,
};
/* stage_8_boss_run: object.stage_8_boss.phase */
enum
{
	STAGE_8_BOSS_START = 0,
	STAGE_8_BOSS_WAIT_TO_ENTER = 1,
	STAGE_8_BOSS_TIMED_STATE = 2,
	STAGE_8_BOSS_SPEAK = 3,
	STAGE_8_BOSS_SPEAK_2 = 4,
	STAGE_8_BOSS_START_MUSIC = 5,
	STAGE_8_BOSS_TIMED_STATE_2 = 6,
	STAGE_8_BOSS_OPENING_THROW = 7,
	STAGE_8_BOSS_TIMED_STATE_3 = 8,
	STAGE_8_BOSS_FIGHT = 9,
	STAGE_8_BOSS_IDLE = 10,
	STAGE_8_BOSS_THROW = 11,
	STAGE_8_BOSS_THROW_2 = 12,
	STAGE_8_BOSS_RUN_AROUND = 13,
	STAGE_8_BOSS_WALK_AND_BOMB = 14,
	STAGE_8_BOSS_KEEP_AWAY = 15,
	STAGE_8_BOSS_JUMP = 16,
	STAGE_8_BOSS_ATTACK = 17,
	STAGE_8_BOSS_ATTACK_2 = 18,
	STAGE_8_BOSS_LAUGH = 19,
	STAGE_8_BOSS_DASH = 20,
	STAGE_8_BOSS_REEL = 21,
	STAGE_8_BOSS_FALL_DOWN = 22,
	STAGE_8_BOSS_TIMED_STATE_4 = 23,
	STAGE_8_BOSS_TIMED_STATE_5 = 24,
	STAGE_8_BOSS_DEFEAT_BLAST = 25,
	STAGE_8_BOSS_DEFEAT_BLAST_2 = 26,
	STAGE_8_BOSS_DEFEAT_WAIT = 27,
	STAGE_8_BOSS_VANISH = 28,
	STAGE_8_BOSS_ATTACK_WIND_UP = 29,
	STAGE_8_BOSS_REEL_2 = 30,
};
/* stage_8_boss_bomb_run: object.stage_8_boss_bomb.phase */
enum
{
	STAGE_8_BOSS_BOMB_THROW = 0,
	STAGE_8_BOSS_BOMB_FLY = 1,
	STAGE_8_BOSS_BOMB_BLAST = 2,
	STAGE_8_BOSS_BOMB_BOUNCE = 3,
};
/* burns_robot_run: object.state */
enum
{
	BURNS_ROBOT_ENTRANCE = 0,
	BURNS_ROBOT_WALK_FORM_0 = 1,
	BURNS_ROBOT_WALK_FORM_1 = 2,
	BURNS_ROBOT_WALK_LATE_FORMS = 3,
	BURNS_ROBOT_WALK_LATE_FORMS_2 = 4,
	BURNS_ROBOT_WALK_LATE_FORMS_3 = 5,
	BURNS_ROBOT_SWING = 6,
	BURNS_ROBOT_SWING_2 = 7,
	BURNS_ROBOT_SWING_3 = 8,
	BURNS_ROBOT_VOLLEY = 9,
	BURNS_ROBOT_LUNGE = 10,
	BURNS_ROBOT_PART_ATTACK = 11,
	BURNS_ROBOT_LOB_BOMBS = 12,
	BURNS_ROBOT_GLOAT = 13,
	BURNS_ROBOT_FINAL_DEFEAT = 250,
	BURNS_ROBOT_FORM_3_BROKEN = 251,
	BURNS_ROBOT_FORM_2_BROKEN = 252,
	BURNS_ROBOT_FORM_1_BROKEN = 253,
	BURNS_ROBOT_FORM_0_BROKEN = 254,
	BURNS_ROBOT_HURT = 255,
};
/* burns_breakout_run: object.state */
enum
{
	BURNS_BREAKOUT_START = 0,
	BURNS_BREAKOUT_WAIT = 1,
	BURNS_BREAKOUT_BREAK_WALL = 2,
	BURNS_BREAKOUT_END = 3,
};
/* burns_tossed_part_run: object.state */
enum
{
	BURNS_TOSSED_PART_LAUNCH = 0,
	BURNS_TOSSED_PART_FLY = 1,
};
/* burns_debris_run: object.state */
enum
{
	BURNS_DEBRIS_BOUNCE = 0,
	BURNS_DEBRIS_BOUNCE_2 = 1,
	BURNS_DEBRIS_BOUNCE_3 = 2,
	BURNS_DEBRIS_BLINK = 3,
};
/* rescued_maggie_run: object.state */
enum
{
	RESCUED_MAGGIE_WAIT = 0,
	RESCUED_MAGGIE_DROP = 1,
	RESCUED_MAGGIE_FALL = 2,
	RESCUED_MAGGIE_BOUNCE = 3,
	RESCUED_MAGGIE_BOUNCE_2 = 4,
	RESCUED_MAGGIE_BOUNCE_3 = 5,
	RESCUED_MAGGIE_BOUNCE_4 = 6,
	RESCUED_MAGGIE_STOP = 7,
	RESCUED_MAGGIE_POSE = 8,
	RESCUED_MAGGIE_POSE_2_B = 9,
	RESCUED_MAGGIE_CRAWL = 10,
	RESCUED_MAGGIE_SOUND_THEN_STOP = 11,
	RESCUED_MAGGIE_POSE_2 = 12,
	RESCUED_MAGGIE_POSE_2_C = 13,
	RESCUED_MAGGIE_CRAWL_2 = 14,
	RESCUED_MAGGIE_CRAWL_TO_BURNS = 15,
	RESCUED_MAGGIE_FINISH = 16,
};
/* burns_bomb_run: object.state */
enum
{
	BURNS_BOMB_FALL = 0,
	BURNS_BOMB_FUSE = 1,
	BURNS_BOMB_BLAST = 2,
};
/* burns_shot_run: object.state */
enum
{
	BURNS_SHOT_ARM = 0,
	BURNS_SHOT_FLY = 1,
	BURNS_PART_VANISH = 255,
};
/* mr_burns_run: object.state */
enum
{
	MR_BURNS_APPEAR = 0,
	MR_BURNS_WAIT_FOR_BLOW = 1,
	MR_BURNS_BEATEN = 2,
	MR_BURNS_RELEASE_MAGGIE = 3,
	MR_BURNS_SEE_MAGGIE = 4,
	MR_BURNS_DONE = 5,
};
/* stage_8_boss_fight: object.stage_8_boss.phases_left */
enum
{
	STAGE_8_BOSS_PHASE_3 = 0,
	STAGE_8_BOSS_PHASE_2 = 1,
	STAGE_8_BOSS_PHASE_1 = 2,
};
/* burns_robot_final_defeat: object.burns_robot.step */
enum
{
	BURNS_ROBOT_DROP_MAGGIE = 0,
	BURNS_ROBOT_WALK_TO_MAGGIE = 1,
	BURNS_ROBOT_STOP_AT_MAGGIE = 2,
	BURNS_ROBOT_LET_BURNS_OUT = 3,
	BURNS_ROBOT_LEAVE = 4,
};
/* burns_robot_form_3_broken: object.burns_robot.step */
enum
{
	BURNS_ROBOT_START_BREAKING = 0,
	BURNS_ROBOT_SHED_FORM_3 = 1,
};
/* burns_robot_form_2_broken: object.burns_robot.step */
enum
{
	BURNS_ROBOT_SHED_FORM_2 = 1,
};
/* burns_robot_form_1_broken: object.burns_robot.step */
enum
{
	BURNS_ROBOT_BROKEN_SHAKE = 0,
	BURNS_ROBOT_BROKEN_CRY = 1,
	BURNS_ROBOT_SHED_FORM_1 = 2,
	BURNS_ROBOT_FALL_DOWN = 3,
	BURNS_ROBOT_LIE_BROKEN = 4,
	BURNS_ROBOT_RISE_AS_NEXT_FORM = 5,
	BURNS_ROBOT_START_FORM = 6,
};
/* burns_robot_form_0_broken: object.burns_robot.step */
enum
{
	BURNS_ROBOT_SHED_FORM_0 = 2,
};
/* burns_robot_hurt: object.burns_robot.step */
enum
{
	BURNS_ROBOT_HURT_FLASH = 0,
	BURNS_ROBOT_HURT_END = 1,
};
/* burns_robot_entrance: object.burns_robot.step */
enum
{
	BURNS_ROBOT_PLACE = 0,
	BURNS_ROBOT_WAIT_FOR_STORY = 1,
	BURNS_ROBOT_APPEAR = 2,
	BURNS_ROBOT_STEP_FORWARD = 3,
	BURNS_ROBOT_SPEAK = 4,
	BURNS_ROBOT_TOSS_PART = 5,
	BURNS_ROBOT_START_FIGHT = 6,
	BURNS_ROBOT_READY = 7,
};
/* burns_robot_swing: object.burns_robot.step */
enum
{
	BURNS_ROBOT_STOP_AND_WIND_UP = 0,
	BURNS_ROBOT_SWING_HIT = 1,
	BURNS_ROBOT_SWING_WALK_ON = 2,
};
/* burns_robot_volley: object.burns_robot.step */
enum
{
	BURNS_ROBOT_FIRE_SHOT = 1,
	BURNS_ROBOT_VOLLEY_NEXT = 2,
	BURNS_ROBOT_VOLLEY_END = 3,
};
/* burns_robot_lunge: object.burns_robot.step */
enum
{
	BURNS_ROBOT_SLOW_DOWN_STEP = 0,
	BURNS_ROBOT_WIND_UP = 1,
	BURNS_ROBOT_LUNGE_SWING_HIT = 2,
	BURNS_ROBOT_LUNGE_WALK_ON = 3,
};
/* burns_robot_part_attack: object.burns_robot.step */
enum
{
	BURNS_ROBOT_PART_ATTACK_START = 0,
	BURNS_ROBOT_PART_ATTACK_RAISE = 1,
	BURNS_ROBOT_PART_ATTACK_HOLD = 2,
	BURNS_ROBOT_PART_ATTACK_CARRY = 3,
};
/* burns_robot_lob_bombs: object.burns_robot.step */
enum
{
	BURNS_ROBOT_LOB_AIM = 0,
	BURNS_ROBOT_LOB_THROW = 1,
	BURNS_ROBOT_LOB_RECOVER = 2,
	BURNS_ROBOT_LOB_END = 3,
};
/* burns_robot_gloat: object.burns_robot.step */
enum
{
	BURNS_ROBOT_GLOAT_UNTIL_PLAYER = 0,
	BURNS_ROBOT_GLOAT_END = 1,
};
/* football_player: object.football_player.phase */
enum
{
	FOOTBALL_PLAYER_START = 0,
	FOOTBALL_PLAYER_WAIT_CUE = 1,
	FOOTBALL_PLAYER_STAND = 2,
	FOOTBALL_PLAYER_RUN_AT_TARGET = 3,
	FOOTBALL_PLAYER_WANDER = 4,
	FOOTBALL_PLAYER_APPEAR = 5,
	FOOTBALL_PLAYER_READY = 6,
	FOOTBALL_PLAYER_TACKLE = 7,
	FOOTBALL_PLAYER_REST = 8,
	FOOTBALL_PLAYER_THROW = 9,
	FOOTBALL_PLAYER_THROWING = 10,
	FOOTBALL_PLAYER_CHARGE_WINDUP = 11,
	FOOTBALL_PLAYER_CHARGE = 12,
	FOOTBALL_PLAYER_HURT_POSE = 13,
	FOOTBALL_PLAYER_HURT_POSE_WAIT = 14,
	FOOTBALL_PLAYER_FLINCH = 15,
	FOOTBALL_PLAYER_KNOCKED_BACK = 16,
	FOOTBALL_PLAYER_KNOCKED_OUT = 17,
	FOOTBALL_PLAYER_DEFEATED = 18,
	FOOTBALL_PLAYER_STAND_2 = 19,
	FOOTBALL_PLAYER_START_TACKLE = 20,
};
/* bear: object.bear.phase */
enum
{
	BEAR_START = 0,
	BEAR_WAIT_ENTRANCE = 1,
	BEAR_STIR = 2,
	BEAR_BREAK_OUT = 3,
	BEAR_STEP_OUT = 4,
	BEAR_ROAR = 5,
	BEAR_CHOOSE_TARGET = 6,
	BEAR_WALK = 7,
	BEAR_SWIPE = 8,
	BEAR_START_CHARGE = 9,
	BEAR_CHARGE = 10,
	BEAR_RECOVER = 11,
	BEAR_KNOCKED_DOWN = 12,
	BEAR_CHANGE = 13,
	BEAR_CHANGED = 14,
	BEAR_LONG_GET_UP = 15,
	BEAR_GET_UP = 16,
	BEAR_ATTACK_WAIT = 17,
	BEAR_RECOVER_2 = 18,
	BEAR_DEFEATED = 19,
};
/* hurry_up: object.hurry_up.step */
enum
{
	HURRY_UP_ENTER = 0,
	HURRY_UP_ENTER_2 = 1,
	HURRY_UP_ENTER_3 = 2,
	HURRY_UP_NEXT_PLAYER = 3,
	HURRY_UP_NEXT_PLAYER_2 = 4,
	HURRY_UP_GO_TO_PLAYER = 5,
	HURRY_UP_HIT = 6,
	HURRY_UP_VANISH = 7,
};
/* stage_3_boss: object.stage_3_boss.phase */
enum
{
	STAGE_3_BOSS_START = 0,
	STAGE_3_BOSS_ENTER = 1,
	STAGE_3_BOSS_ARRIVE = 2,
	STAGE_3_BOSS_WAIT = 3,
	STAGE_3_BOSS_WALK = 4,
	STAGE_3_BOSS_LEAP = 5,
	STAGE_3_BOSS_ATTACK = 6,
	STAGE_3_BOSS_STRIKE = 7,
	STAGE_3_BOSS_FOLLOW_UP = 8,
	STAGE_3_BOSS_REACH_PARTNER = 9,
	STAGE_3_BOSS_FOLLOW_PARTNER = 10,
	STAGE_3_BOSS_JOIN = 11,
	STAGE_3_BOSS_JUMP_ON = 12,
	STAGE_3_BOSS_TOGETHER = 13,
	STAGE_3_BOSS_STRIKE_2 = 14,
	STAGE_3_BOSS_PARTNER_READY = 15,
	STAGE_3_BOSS_PAUSE = 16,
	STAGE_3_BOSS_FLINCH = 17,
	STAGE_3_BOSS_KNOCKED = 18,
	STAGE_3_BOSS_DOWN = 19,
	STAGE_3_BOSS_DEFEATED = 20,
	STAGE_3_BOSS_PUSH = 21,
};
/* marge_cloud: object.marge_cloud.phase */
enum
{
	MARGE_CLOUD_START = 0,
	MARGE_CLOUD_WAIT_FOR_PLAYER = 1,
	MARGE_CLOUD_WANDER = 2,
	MARGE_CLOUD_APPEAR = 3,
	MARGE_CLOUD_WAIT = 4,
	MARGE_CLOUD_WAIT_2 = 5,
	MARGE_CLOUD_LOOK = 6,
	MARGE_CLOUD_WINDUP = 7,
	MARGE_CLOUD_ATTACK = 8,
	MARGE_CLOUD_IDLE = 9,
	MARGE_CLOUD_ACT = 10,
	MARGE_CLOUD_LEAVE = 11,
	MARGE_CLOUD_FLINCH = 12,
	MARGE_CLOUD_VANISH = 13,
	MARGE_CLOUD_WANDER_2 = 14,
};
/* scripted_object_run_script: what it is asked for */
enum
{
	SCRIPTED_OBJECT_SET_ATTRIBUTES = 0,
	SCRIPTED_OBJECT_WAIT = 1,
	SCRIPTED_OBJECT_END = 2,
	SCRIPTED_OBJECT_SET_KIND = 3,
	SCRIPTED_OBJECT_SET_ANIMATION = 4,
	SCRIPTED_OBJECT_SET_PLACE = 5,
	SCRIPTED_OBJECT_SET_SPEEDS = 6,
	SCRIPTED_OBJECT_SET_ACCELERATIONS = 7,
	SCRIPTED_OBJECT_TOGGLE_AIRBORNE = 8,
	SCRIPTED_OBJECT_SET_SHADOW = 9,
	SCRIPTED_OBJECT_WAIT_LANDING = 10,
	SCRIPTED_OBJECT_PLAY_SOUND = 11,
	SCRIPTED_OBJECT_SET_ZOOM = 12,
	SCRIPTED_OBJECT_SET_ZOOM_STEP = 13,
	SCRIPTED_OBJECT_STOP = 14,
	SCRIPTED_OBJECT_WAIT_X = 15,
};
/* story_actor_next_operation: what it is asked for */
enum
{
	STORY_ACTOR_SET_KIND = 0,
	STORY_ACTOR_SET_ANIMATION = 1,
	STORY_ACTOR_SET_PLACE = 2,
	STORY_ACTOR_SET_SPEEDS = 3,
	STORY_ACTOR_SET_ACCELERATIONS = 4,
	STORY_ACTOR_WALK_TO = 5,
	STORY_ACTOR_PUT_IN = 6,
	STORY_ACTOR_WAIT = 7,
	STORY_ACTOR_SET_ACCELERATIONS_XY = 8,
	STORY_ACTOR_LINE_UP_PLAYERS = 9,
	STORY_ACTOR_SET_HIT_BOX = 10,
	STORY_ACTOR_PLAY_SOUND = 11,
	STORY_ACTOR_HALT = 12,
	STORY_ACTOR_SET_ATTRIBUTES = 13,
	STORY_ACTOR_TOGGLE_AIRBORNE = 14,
	STORY_ACTOR_WALK_TO_PARTNER = 15,
	STORY_ACTOR_WAIT_FOR_OBJECT = 16,
	STORY_ACTOR_WAIT_FOR_PLAYERS = 17,
	STORY_ACTOR_RANDOM_PLAYER_FACES = 18,
	STORY_ACTOR_SET_PLAYERS_ANIMATION = 19,
	STORY_ACTOR_FACE_OBJECT = 20,
	STORY_ACTOR_WAIT_FOR_HEIGHT = 21,
	STORY_ACTOR_PUT_IN_CHILD = 22,
	STORY_ACTOR_WAIT_FOR_CAMERA = 23,
	STORY_ACTOR_SET_VARIABLE = 24,
	STORY_ACTOR_DROP_PLAYERS_HELD = 25,
	STORY_ACTOR_WALK_TO_WITHOUT_TURNING = 26,
	STORY_ACTOR_WAIT_FOR_X = 27,
	STORY_ACTOR_PLACE_PLAYERS = 28,
	STORY_ACTOR_START_ABSENT_PLAYERS = 29,
	STORY_ACTOR_PLAY_KIND_SOUND = 30,
	STORY_ACTOR_WAIT_FOR_FLOOR = 31,
	STORY_ACTOR_PLAY_SOUND_IF_PLAYER = 32,
	STORY_ACTOR_PLAYER_SPEAKS = 33,
	STORY_ACTOR_TOGGLE_REPEAT_SOUND = 34,
	STORY_ACTOR_TOGGLE_FLAG = 35,
	STORY_ACTOR_WAIT_OR_PRESSES = 36,
	STORY_ACTOR_STOP = 37,
};
/* player_second_sprite_run: object.parameter */
enum
{
	PLAYER_UPDATE_CLASS = 0,
	PLAYER_SECOND_SPRITE_BALLOON = 1,
	PLAYER_SECOND_SPRITE_START_BALLOON = 2,
	PLAYER_SECOND_SPRITE_BLINK = 3,
	PLAYER_SECOND_SPRITE_PROMPT = 4,
	PLAYER_SECOND_SPRITE_START_PROMPT = 5,
	PLAYER_SECOND_SPRITE_WAIT_ANIMATION = 6,
	PLAYER_SECOND_SPRITE_FLY = 7,
	PLAYER_SECOND_SPRITE_THROW_FAST = 8,
	PLAYER_SECOND_SPRITE_FLY_LEVEL = 9,
	PLAYER_SECOND_SPRITE_THROW_SLOW = 10,
	PLAYER_UPDATE_CLASS_2 = 11,
	PLAYER_SECOND_SPRITE_OVERHEAD = 12,
	PLAYER_SECOND_SPRITE_OFF = 13,
};
/* attract_opening: game.step_phase */
enum
{
	ATTRACT_OPENING_START = 0,
	ATTRACT_OPENING_ZOOM = 1,
};
/* attract_opening_end: game.step_phase */
enum
{
	ATTRACT_OPENING_END_START = 0,
	ATTRACT_OPENING_END_SCROLL = 1,
	ATTRACT_OPENING_END_WAIT = 2,
};
/* attract_bart: game.step_phase */
enum
{
	ATTRACT_BART_SCENE_START = 0,
	ATTRACT_BART_SCENE_MOVE = 1,
	ATTRACT_BART_SCENE_WAIT = 2,
	ATTRACT_BART_PROFILE_START = 3,
	ATTRACT_BART_PROFILE_TYPE = 4,
	ATTRACT_BART_PROFILE_END = 5,
};
/* attract_homer: game.step_phase */
enum
{
	ATTRACT_HOMER_SCENE_START = 0,
	ATTRACT_HOMER_SCENE_WAIT = 1,
	ATTRACT_HOMER_SCENE_END = 2,
	ATTRACT_HOMER_PROFILE_START = 3,
	ATTRACT_HOMER_PROFILE_TYPE = 4,
	ATTRACT_HOMER_PROFILE_END = 5,
};
/* attract_lisa: game.step_phase */
enum
{
	ATTRACT_LISA_SCENE_START = 0,
	ATTRACT_LISA_SCENE_WALK = 1,
	ATTRACT_LISA_SCENE_PLAY = 2,
	ATTRACT_LISA_PROFILE_START = 3,
	ATTRACT_LISA_PROFILE_TYPE = 4,
	ATTRACT_LISA_PROFILE_END = 5,
};
/* attract_marge: game.step_phase */
enum
{
	ATTRACT_MARGE_SCENE_START = 0,
	ATTRACT_MARGE_SCENE_WAIT = 1,
	ATTRACT_MARGE_SCENE_POSE = 2,
	ATTRACT_MARGE_SCENE_END = 3,
	ATTRACT_MARGE_PROFILE_START = 4,
	ATTRACT_MARGE_PROFILE_TYPE = 5,
	ATTRACT_MARGE_PROFILE_END = 6,
};
/* attract_leap: game.step_phase */
enum
{
	ATTRACT_LEAP_START = 0,
	ATTRACT_LEAP_RISE = 1,
	ATTRACT_LEAP_FALL = 2,
	ATTRACT_LEAP_LAND = 3,
	ATTRACT_LEAP_END = 4,
};
/* attract_last_screen: game.step_phase */
enum
{
	ATTRACT_LAST_SCREEN_START = 0,
	ATTRACT_LAST_SCREEN_WAIT = 1,
};
/* attract_profile_move: object.attract_profile.move_step */
enum
{
	ATTRACT_PROFILE_MOVE_OUT = 0,
	ATTRACT_PROFILE_MOVE_STOP = 1,
	ATTRACT_PROFILE_MOVE_PAUSE = 2,
	ATTRACT_PROFILE_MOVE_BACK = 3,
	ATTRACT_PROFILE_MOVE_STOP_2 = 4,
	ATTRACT_PROFILE_MOVE_DONE = 5,
};
/* test_run_page: game.test_page */
enum
{
	TEST_EXIT = 0,
	TEST_OPTIONS_PAGE = 8,
	TEST_EXIT_2 = 9,
	TEST_COIN_SETTING_PAGE = 10,
	TEST_PLAYERS_PAGE = 11,
	TEST_PLAYERS_PAGE_2 = 12,
	TEST_DIFFICULTY_PAGE = 13,
	TEST_ATTRACT_SOUND_PAGE = 14,
	TEST_SCREEN_FLIP_PAGE = 15,
	TEST_SOUND_OUTPUT_PAGE = 16,
	TEST_FACTORY_SETTING_PAGE = 17,
	TEST_PREMIUM_START_PAGE = 18,
	TEST_COINAGE_PAGE = 19,
	TEST_PREMIUM_COINS_PAGE = 20,
	TEST_PREMIUM_COINAGE_PAGE = 21,
	TEST_MENU_OPEN = 22,
};
/* game_start_portraits: game.step_subphase */
enum
{
	GAME_START_DRAW_PORTRAITS = 0,
	GAME_START_RUN_PORTRAITS = 1,
};
/* test_options_page: game.test_page_step */
enum
{
	TEST_OPTIONS_OPEN = 0,
	TEST_MENU_UPDATE = 1,
};
/* test_choose_setting: game.test_page_step */
enum
{
	TEST_CHOOSE_SETTING_OPEN = 0,
	TEST_CHOOSE_SETTING_RUN = 1,
};
/* test_factory_setting_page: game.test_page_step */
enum
{
	TEST_FACTORY_SETTING_APPLY = 0,
	TEST_FACTORY_SETTING_WAIT = 1,
};
/* portrait_run: object.portrait.step */
enum
{
	PORTRAIT_START = 0,
	PORTRAIT_WAIT_JOIN = 1,
	PORTRAIT_WAIT = 2,
	PORTRAIT_COME_ALIVE = 3,
	PORTRAIT_BLINK_NOW_AND_THEN = 4,
	PORTRAIT_WAIT_ANIMATION = 5,
};
/* enemy_react_with_pits: object.action */
enum
{
	ENEMY_FLINCH_FROM_BEHIND = 0,
	ENEMY_FLINCH_HARD = 1,
	ENEMY_KNOCKED_FORWARD = 2,
	ENEMY_KNOCKED_BACK = 3,
	ENEMY_GET_UP = 4,
	ENEMY_DIE = 5,
	ENEMY_DROP = 6,
	ENEMY_SENT_FLYING = 7,
	ENEMY_SPIN_BACKWARD = 8,
	ENEMY_FLINCH = 9,
	ENEMY_DEFEATED_FORWARD = 10,
	ENEMY_DEFEATED_BACKWARD = 11,
	ENEMY_PIT = 12,
};
/* enemy_hurt: object.action_step */
enum
{
	ENEMY_HURT_START = 0,
	ENEMY_HURT_RECOVER = 1,
	ENEMY_HURT_FALL_DEFEATED = 2,
	ENEMY_HURT_LIE_DEFEATED = 3,
	ENEMY_HURT_VANISH = 4,
	ENEMY_HURT_FALL = 5,
	ENEMY_HURT_GET_UP = 6,
};
/* boot: queued_job.kind */
enum
{
	JOB_CLEAR_SCREEN = 0,
	JOB_PRINT_GAME_TEXT = 1,
	JOB_SET_TEXT_COLOUR = 2,
	JOB_ADD_MARGE_SCORE = 3,
	JOB_ADD_HOMER_SCORE = 4,
	JOB_ADD_BART_SCORE = 5,
	JOB_ADD_LISA_SCORE = 6,
	JOB_NONE = 7,
	JOB_NONE_2 = 8,
	JOB_NONE_3 = 9,
	JOB_NONE_4 = 10,
	JOB_NONE_5 = 11,
	JOB_NONE_6 = 12,
	JOB_NONE_7 = 13,
	JOB_NONE_8 = 14,
	JOB_NONE_9 = 15,
};
/* test_mode: game.mode_step */
enum
{
	TEST_MODE_START = 0,
	TEST_MODE_RUN = 1,
};
/* job_clear_screen: queued_job.argument */
enum
{
	JOB_CLEAR_ALL_LAYERS = 0,
	JOB_CLEAR_TEXT_LAYER = 1,
	JOB_CLEAR_LAYER_A = 2,
	JOB_CLEAR_LAYER_B = 3,
};
/* attract: game.mode_step */
enum
{
	ATTRACT_OPENING_SCENE = 0,
	ATTRACT_DEMO = 1,
	ATTRACT_TITLE = 2,
	ATTRACT_HIGH_SCORES = 3,
	ATTRACT_WARNING = 4,
	ATTRACT_COIN_TITLE = 5,
};
/* attract_opening_scene: game.mode_phase */
enum
{
	ATTRACT_CLEAR_SCREEN = 0,
	ATTRACT_WAIT_CLEAR = 1,
	ATTRACT_OPENING_RUN = 2,
	ATTRACT_NEXT_SCENE = 3,
};
/* attract_opening_run: game.game_step */
enum
{
	ATTRACT_OPENING = 0,
	ATTRACT_OPENING_END = 1,
	ATTRACT_BART = 2,
	ATTRACT_HOMER = 3,
	ATTRACT_LISA = 4,
	ATTRACT_MARGE = 5,
	ATTRACT_LEAP = 6,
	ATTRACT_LAST_SCREEN = 7,
};
/* attract_title: game.mode_phase */
enum
{
	ATTRACT_TITLE_CLEAR = 0,
	ATTRACT_TITLE_WAIT = 1,
	TITLE_SHOW_NOTICES = 2,
	TITLE_END = 3,
};
/* attract_demo: game.mode_phase */
enum
{
	DEMO_START = 0,
	DEMO_PLAY = 1,
};
/* attract_high_scores: game.mode_phase */
enum
{
	HIGH_SCORES_START = 0,
	HIGH_SCORES_DRAW_BACKGROUND = 1,
	HIGH_SCORES_SHOW = 2,
	HIGH_SCORES_CLOSE = 3,
};
/* high_scores_show: game.game_step */
enum
{
	HIGH_SCORES_SET_UP = 0,
	HIGH_SCORES_SHOW_FIRST = 1,
	HIGH_SCORES_WAVE_OUT = 2,
	HIGH_SCORES_RESERVE_SPRITES = 3,
	HIGH_SCORES_SHOW_SECOND = 4,
	HIGH_SCORES_WAVE_OUT_2 = 5,
	HIGH_SCORES_CLEAR_BACKGROUND = 6,
	HIGH_SCORES_END = 7,
};
/* attract_warning: game.mode_phase */
enum
{
	WARNING_SKIP = 0,
	WARNING_FIRST_PAGE = 1,
	WARNING_SECOND_PAGE = 2,
	WARNING_END = 3,
};
/* attract_coin_title: game.mode_phase */
enum
{
	COIN_TITLE_START = 0,
	COIN_TITLE_DRAW = 1,
	COIN_TITLE_BLINK = 2,
};
/* game_mode_frame: game.mode_phase */
enum
{
	GAME_START_PHASE = 0,
	GAME_RUN_STEP = 1,
	GAME_CONTINUE_PHASE = 2,
	GAME_OVER_PHASE = 3,
	NAME_ENTRY_PHASE = 4,
};
/* game_start_phase: game.game_step */
enum
{
	GAME_START_CLEAR = 0,
	GAME_START_PALETTES = 1,
};
/* stage_scroll: game.game_step */
enum
{
	STEP_PORTRAITS = 0,
	STEP_STORY_1 = 1,
	STEP_STAGE_1 = 2,
	STEP_BONUS_1 = 3,
	STEP_STAGE_2 = 4,
	STEP_STORY_2 = 5,
	STEP_STAGE_3_FOREST = 6,
	STEP_STAGE_3_CEMETERY = 7,
	STEP_STAGE_4 = 8,
	STEP_STAGE_5 = 9,
	STEP_STORY_3 = 10,
	STEP_STAGE_6 = 11,
	STEP_BONUS_2 = 12,
	STEP_STAGE_7 = 13,
	STEP_STORY_4 = 14,
	STEP_STAGE_8 = 15,
	STEP_ENDING = 16,
};
/* step_portraits: game.step_phase */
enum
{
	PORTRAITS_START = 0,
	PORTRAITS_RUN = 1,
	PORTRAITS_WAIT = 2,
};
/* step_story_1: game.step_phase */
enum
{
	STORY_1_START = 0,
	STORY_1_WAIT_LAYERS = 1,
	STORY_1_RUN = 2,
};
/* step_stage_1: game.step_phase */
enum
{
	STAGE_1_SETUP = 0,
	STAGE_1_TITLE = 1,
	STAGE_1_BEGIN = 2,
	STAGE_1_OPENING = 3,
	STAGE_1_PLAY = 4,
	STAGE_1_OVER = 5,
	STAGE_1_EXIT = 6,
	STAGE_1_END_PHASE = 7,
};
/* step_bonus_1: game.step_phase */
enum
{
	BONUS_1_SETUP = 0,
	BONUS_1_DRAW = 1,
	BONUS_1_INTRO_PHASE = 2,
	BONUS_1_RUN = 3,
	BONUS_1_END_PHASE = 4,
};
/* step_stage_2: game.step_phase */
enum
{
	STAGE_2_SETUP = 0,
	STAGE_2_TITLE = 1,
	STAGE_2_BEGIN = 2,
	STAGE_2_OPENING = 3,
	STAGE_2_PLAY = 4,
	STAGE_2_AFTER_BOSS = 5,
	STAGE_2_CLOSING_SCENE = 6,
	STAGE_2_END_PHASE = 7,
};
/* step_stage_3_forest: game.step_phase */
enum
{
	STAGE_3_FOREST_SETUP = 0,
	STAGE_3_FOREST_TITLE = 1,
	STAGE_3_FOREST_BEGIN = 2,
	STAGE_3_FOREST_OPENING = 3,
	STAGE_3_FOREST_PLAY = 4,
	STAGE_3_FOREST_CLEARED = 5,
	STAGE_3_FOREST_OVER = 6,
	STAGE_3_FOREST_EXIT = 7,
	STAGE_3_FOREST_END_PHASE = 8,
};
/* step_stage_3_cemetery: game.step_phase */
enum
{
	STAGE_3_CEMETERY_SETUP = 0,
	STAGE_3_CEMETERY_BEGIN = 1,
	STAGE_3_CEMETERY_OPENING = 2,
	STAGE_3_CEMETERY_PLAY = 3,
	STAGE_3_CEMETERY_OVER = 4,
	STAGE_3_CEMETERY_EXIT = 5,
	STAGE_3_CEMETERY_END_PHASE = 6,
};
/* step_stage_4: game.step_phase */
enum
{
	STAGE_4_SETUP = 0,
	STAGE_4_TITLE = 1,
	STAGE_4_BEGIN = 2,
	STAGE_4_OPENING = 3,
	STAGE_4_PLAY = 4,
	STAGE_4_OVER = 5,
	STAGE_4_EXIT = 6,
	STAGE_4_END_PHASE = 7,
};
/* step_stage_5: game.step_phase */
enum
{
	STAGE_5_SETUP = 0,
	STAGE_5_TITLE = 1,
	STAGE_5_BEGIN = 2,
	STAGE_5_OPENING = 3,
	STAGE_5_PLAY = 4,
	STAGE_5_OVER = 5,
	STAGE_5_EXIT = 6,
	STAGE_5_CLOSING_SCENE = 7,
	STAGE_5_END_PHASE = 8,
};
/* step_stage_6: game.step_phase */
enum
{
	STAGE_6_SETUP = 0,
	STAGE_6_TITLE = 1,
	STAGE_6_BEGIN = 2,
	STAGE_6_OPENING = 3,
	STAGE_6_PLAY = 4,
	STAGE_6_OVER = 5,
	STAGE_6_EXIT = 6,
	STAGE_6_CLOSING_SCENE = 7,
	STAGE_6_END_PHASE = 8,
};
/* step_bonus_2: game.step_phase */
enum
{
	BONUS_2_SETUP = 0,
	BONUS_2_DRAW = 1,
	BONUS_2_INTRO_PHASE = 2,
	BONUS_2_RUN = 3,
	BONUS_2_WAIT = 4,
	BONUS_2_END_PHASE = 5,
};
/* step_stage_7: game.step_phase */
enum
{
	STAGE_7_SETUP = 0,
	STAGE_7_TITLE = 1,
	STAGE_7_BEGIN = 2,
	STAGE_7_OPENING = 3,
	STAGE_7_PLAY = 4,
	STAGE_7_OVER = 5,
	STAGE_7_EXIT = 6,
	STAGE_7_CLOSING_SCENE = 7,
	STAGE_7_END_PHASE = 8,
};
/* step_stage_8: game.step_phase */
enum
{
	STAGE_8_SETUP = 0,
	STAGE_8_TITLE = 1,
	STAGE_8_ENTRANCE = 2,
	STAGE_8_BEGIN = 3,
	STAGE_8_OPENING = 4,
	STAGE_8_PLAY = 5,
	STAGE_8_FIRST_PART_EXIT = 6,
	STAGE_8_STORY = 7,
	STAGE_8_ROBOT_ENTRANCE = 8,
	STAGE_8_FINAL_FIGHT = 9,
	STAGE_8_OVER = 10,
	STAGE_8_EXIT = 11,
	STAGE_8_CLOSING_SCENE = 12,
	STAGE_8_OBJECTS_WAIT = 13,
	STAGE_8_END_PHASE = 14,
};
/* step_ending: game.step_phase */
enum
{
	ENDING_SETUP = 0,
	ENDING_RUN = 1,
	ENDING_END = 2,
};
/* game_over_phase: game.game_step */
enum
{
	GAME_OVER_START = 0,
	GAME_OVER_SHOW = 1,
	GAME_OVER_WAIT = 2,
};
/* name_entry_phase: game.game_step */
enum
{
	NAME_ENTRY_START = 0,
	NAME_ENTRY_RUN = 1,
	NAME_ENTRY_END = 2,
};
/* update_players: byte_variable.value */
enum
{
	PLAYER_OUT = 0,
	PLAYER_JOIN = 1,
	PLAYER_PLAYING = 2,
	PLAYER_CONTINUE_COUNTDOWN = 3,
	PLAYER_GAME_OVER = 4,
	PLAYER_JOIN_AGAIN = 5,
};
/* run_palette_jobs: palette_job.kind */
enum
{
	PALETTE_JOB_NONE = 0,
	PALETTE_JOB_LOAD_SETS = 1,
	PALETTE_JOB_EFFECT = 2,
	PALETTE_JOB_BACKGROUND_COLOUR = 3,
	PALETTE_JOB_DARKEN = 4,
	PALETTE_JOB_BRIGHTEN = 5,
	PALETTE_JOB_WHITE_FLASH = 6,
	PALETTE_JOB_CLEAR = 7,
};
/* palette_job_effect: palette_job.effect.direction */
enum
{
	PALETTE_EFFECT_FORWARD = 0,
	PALETTE_EFFECT_BACKWARD = 1,
};
/* palette_effect_step.does: what a step of an effect does */
enum
{
	PALETTE_EFFECT_SET = 0,
	PALETTE_EFFECT_STOP = 1,
	PALETTE_EFFECT_REVERSE = 2,
	PALETTE_EFFECT_REPEAT = 3,
};
/* palette_job_fade: game.palette_fade_brightens */
enum
{
	DARKEN_COLOUR = 0,
	BRIGHTEN_COLOUR = 1,
};
/* draw_scrolled_layer_edges: what it is asked for */
enum
{
	DRAW_FLOOR_MAP_COLUMN = 0,
	DRAW_LAYER_B_COLUMN = 1,
	DRAW_LAYER_A_COLUMN = 2,
	DRAW_FLOOR_MAP_COLUMN_2 = 3,
};
/* draw_scrolled_layer_edges: what it is asked for */
enum
{
	DRAW_FLOOR_MAP_ROW = 0,
	DRAW_LAYER_B_ROW = 1,
	DRAW_LAYER_A_ROW = 2,
	DRAW_FLOOR_MAP_ROW_2 = 3,
};
/* find_map_block: game.map_layer */
enum
{
	FIND_LAYER_A_BLOCK = 0,
	FIND_LAYER_B_BLOCK = 1,
};
/* run_enemies: object.type */
enum
{
	ENEMY_TYPE_GOON = 0,
	ENEMY_TYPE_HAT_GOON = 1,
	ENEMY_TYPE_FIREMAN_GOON = 2,
	ENEMY_TYPE_GOON_CLOSE_GRABBER = 3,
	ENEMY_TYPE_NOTHING = 4,
	ENEMY_TYPE_KRUSTY_BALLOON = 5,
	ENEMY_TYPE_HAT_GOON_WAITING = 6,
	ENEMY_TYPE_ONE_EARED_RABBIT = 7,
	ENEMY_TYPE_UMBRELLA_GOON_FLOAT_DOWN = 8,
	ENEMY_TYPE_CLOWN_ON_BALL = 9,
	ENEMY_TYPE_UMBRELLA_GOON = 10,
	ENEMY_TYPE_BEAR_PART = 11,
	ENEMY_TYPE_GOON_STRIKER = 12,
	ENEMY_TYPE_SHOVEL_GOON = 13,
	ENEMY_TYPE_FAT_GOON = 14,
	ENEMY_TYPE_MALLET_GOON = 15,
	ENEMY_TYPE_ZOMBIE = 16,
	ENEMY_TYPE_GHOST_ON_ROPE = 17,
	ENEMY_TYPE_FAT_GOON_THROWER = 18,
	ENEMY_TYPE_FAT_GOON_DROP = 19,
	ENEMY_TYPE_GRABBING_ZOMBIE = 20,
	ENEMY_TYPE_GOON_WALK_IN = 21,
	ENEMY_TYPE_GOON_STEP_OUT = 22,
	ENEMY_TYPE_GOON_RUN_IN = 23,
	ENEMY_TYPE_HAT_GOON_JUMP_IN = 24,
	ENEMY_TYPE_FOOTBALL_PLAYER = 25,
	ENEMY_TYPE_TEACUP_GOON = 26,
	ENEMY_TYPE_SHOVEL_GOON_STEP_OUT = 27,
	ENEMY_TYPE_GOON_FROM_TIMED_LIST = 28,
	ENEMY_TYPE_GOON_DELAYED = 29,
	ENEMY_TYPE_GOON_DROP = 30,
	ENEMY_TYPE_WRESTLER = 31,
	ENEMY_TYPE_BEAR = 32,
	ENEMY_TYPE_WOMAN_IN_GREEN_CARRIER = 33,
	ENEMY_TYPE_BARNEY_BYSTANDER = 34,
	ENEMY_TYPE_WANDERING_ZOMBIE = 35,
	ENEMY_TYPE_BELLY_DANCER_THROWER = 36,
	ENEMY_TYPE_GOON_RUSH_IN = 37,
	ENEMY_TYPE_GOON_FROM_FRONT = 38,
	ENEMY_TYPE_HAT_GOON_RUN_ACROSS = 39,
	ENEMY_TYPE_FAT_GOON_WALK_IN = 40,
	ENEMY_TYPE_SHOVEL_GOON_RUSH_IN = 41,
	ENEMY_TYPE_UMBRELLA_GOON_RUSH_IN = 42,
	ENEMY_TYPE_GOON_DESCENT = 43,
	ENEMY_TYPE_FAT_GOON_DELAYED = 44,
	ENEMY_TYPE_FAT_GOON_FROM_FRONT = 45,
	ENEMY_TYPE_GOON_BOMB_RUN_IN = 46,
	ENEMY_TYPE_LUMBERJACK = 47,
	ENEMY_TYPE_ROBOT = 48,
	ENEMY_TYPE_GORILLA = 49,
	ENEMY_TYPE_NINJA = 50,
	ENEMY_TYPE_NINJA_FIGHTER = 51,
	ENEMY_TYPE_GOON_STRIKER_RUSH_IN = 52,
	ENEMY_TYPE_FAT_GOON_DESCENT = 53,
	ENEMY_TYPE_FAT_GOON_ENTRANCE = 54,
	ENEMY_TYPE_STAGE_7_BOSS = 55,
	ENEMY_TYPE_FAT_GOON_ENTRANCE_TO_FLOOR = 56,
	ENEMY_TYPE_GOON_WALK_FORWARD = 57,
	ENEMY_TYPE_FAT_GOON_WAITING = 58,
	ENEMY_TYPE_BOMB_GOON = 59,
	ENEMY_TYPE_HAT_GOON_STEP_OUT = 60,
	ENEMY_TYPE_NINJA_THROWER = 61,
	ENEMY_TYPE_STAGE_3_BOSS = 62,
	ENEMY_TYPE_GOON_FROM_SIDE = 63,
	ENEMY_TYPE_UNUSED_WALKING_DONUT = 101,
	ENEMY_TYPE_FAT_GOON_JUMPER = 102,
	ENEMY_TYPE_HAT_GOON_BRAWLER = 103,
	ENEMY_TYPE_SCRIPTED_OBJECT = 104,
	ENEMY_TYPE_POLICE_CAR = 105,
	ENEMY_TYPE_BURNS_HELD_PART = 106,
	ENEMY_TYPE_GOON_KEEPS_AWAY = 107,
	ENEMY_TYPE_BURNS_ROBOT = 108,
	ENEMY_TYPE_CEMETERY_UMBRELLA_GOON = 109,
	ENEMY_TYPE_GOON_STRIKER_JUMP_IN = 110,
	ENEMY_TYPE_FAT_GOON_JUMP_IN = 111,
	ENEMY_TYPE_FAT_GOON_FROM_BELOW = 112,
	ENEMY_TYPE_GOON_FROM_BELOW = 113,
	ENEMY_TYPE_CLOUD_DEVIL = 114,
	ENEMY_TYPE_GOON_JUMP_IN = 115,
	ENEMY_TYPE_GOON_STRIKER_FROM_SIDE = 116,
	ENEMY_TYPE_KNIGHT = 117,
	ENEMY_TYPE_STAGE_8_BOSS = 118,
	ENEMY_TYPE_CHAIN_HOLDER = 119,
	ENEMY_TYPE_DREAMLAND_BOSS = 120,
	ENEMY_TYPE_MARGE_CLOUD = 121,
	ENEMY_TYPE_FAT_GOON_PUNCHER = 122,
	ENEMY_TYPE_FAT_GOON_GRABBER = 123,
	ENEMY_TYPE_FLYING_SAXOPHONE = 124,
	ENEMY_TYPE_DONUT = 125,
	ENEMY_TYPE_DREAMLAND_BOSS_CHAIN_HEAD = 126,
	ENEMY_TYPE_DREAMLAND_BOSS_CHAIN = 127,
};
/* run_list_1_objects: object.type */
enum
{
	OBJECT_TYPE_OBSTACLE = 0,
	OBJECT_TYPE_THROWABLE = 1,
	OBJECT_TYPE_UNUSED_HOMER_OBJECT = 2,
	OBJECT_TYPE_RUNNING_ANIMAL = 3,
	OBJECT_TYPE_BEATEN_ENEMY_EFFECT = 4,
	OBJECT_TYPE_PLATFORM_SCENERY = 5,
	OBJECT_TYPE_SHAKING_SCENERY = 6,
	OBJECT_TYPE_FLOOR_BLOCKER = 7,
	OBJECT_TYPE_WOMAN_IN_APRON = 8,
	OBJECT_TYPE_RABBIT = 9,
	OBJECT_TYPE_NOTHING = 10,
	OBJECT_TYPE_SHOP_DOOR = 11,
	OBJECT_TYPE_STREET_DOOR = 12,
	OBJECT_TYPE_GOON_BALLOON = 13,
	OBJECT_TYPE_BEAR_PART = 14,
	OBJECT_TYPE_TEACUP_GOON_RIDE = 15,
	OBJECT_TYPE_SOLID_SCENERY = 17,
	OBJECT_TYPE_CAR_DOORS = 18,
	OBJECT_TYPE_NOTHING_2 = 19,
	OBJECT_TYPE_NOTHING_3 = 20,
	OBJECT_TYPE_RANDOM_POSE_FIGURE = 21,
	OBJECT_TYPE_RISING_SCENERY = 22,
	OBJECT_TYPE_TOSSED_OBSTACLE = 23,
	OBJECT_TYPE_RISING_ZOMBIE = 24,
	OBJECT_TYPE_NOTHING_4 = 25,
	OBJECT_TYPE_POLICE_CAR_DOOR = 26,
	OBJECT_TYPE_CHARGING_SCENERY = 27,
	OBJECT_TYPE_BLUEBIRD = 28,
	OBJECT_TYPE_WALKING_WOMAN_IN_APRON = 29,
	OBJECT_TYPE_STORY_MARKER = 30,
	OBJECT_TYPE_MOES_STREET_SCENERY_DROPPER = 31,
	OBJECT_TYPE_BELLY_DANCER_WATCHER = 32,
	OBJECT_TYPE_MOES_STREET_SCENERY_RISER = 33,
	OBJECT_TYPE_MOE = 34,
	OBJECT_TYPE_SHAKEN_BIT = 35,
	OBJECT_TYPE_NOTHING_5 = 36,
	OBJECT_TYPE_LOOPING_SCENERY = 37,
	OBJECT_TYPE_WOMAN_IN_APRON_DEVICE = 38,
	OBJECT_TYPE_FOOD = 39,
	OBJECT_TYPE_CARRIED_OBSTACLE = 40,
	OBJECT_TYPE_BYSTANDER = 41,
	OBJECT_TYPE_KID_IN_SUNGLASSES = 42,
	OBJECT_TYPE_GORGE_ROCK = 43,
	OBJECT_TYPE_BOULDER = 44,
	OBJECT_TYPE_BOUNCING_THROWABLE = 45,
	OBJECT_TYPE_BIRD_ITEM = 46,
	OBJECT_TYPE_SHAKEN_OBJECT = 47,
	OBJECT_TYPE_GIRL_WITH_FOOD = 48,
	OBJECT_TYPE_KRUSTY_BALLOON_SHOT = 49,
	OBJECT_TYPE_KENT_BROCKMAN = 50,
	OBJECT_TYPE_ROBOT_PIECE = 51,
	OBJECT_TYPE_DESCENT_BALLOON = 52,
	OBJECT_TYPE_BEAR_BOULDER = 53,
	OBJECT_TYPE_BEAR_CHANGE_EFFECT = 54,
	OBJECT_TYPE_STAGE_7_BOSS_DOOR = 55,
	OBJECT_TYPE_GLASS_DOOR = 56,
	OBJECT_TYPE_GOON_LIFT = 57,
	OBJECT_TYPE_GOON_LIFT_PART = 58,
	OBJECT_TYPE_UNUSED_GOON = 59,
	OBJECT_TYPE_CAGED_GORILLA = 60,
	OBJECT_TYPE_PROP = 61,
	OBJECT_TYPE_CAGED_GORILLA_LEAPER = 62,
	OBJECT_TYPE_KRUSTYLAND_BEAR = 63,
	OBJECT_TYPE_MOE_SPAWNER = 93,
	OBJECT_TYPE_DONUT_SHOT = 94,
	OBJECT_TYPE_CEMETERY_OBSTACLE = 95,
	OBJECT_TYPE_HEAVY_OBSTACLE = 96,
	OBJECT_TYPE_TIMED_THROWABLE = 97,
	OBJECT_TYPE_MR_BURNS = 98,
	OBJECT_TYPE_DREAMLAND_BOSS_SHADOW = 99,
	OBJECT_TYPE_BURNS_TOSSED_PART = 100,
	OBJECT_TYPE_BURNS_DEBRIS = 101,
	OBJECT_TYPE_BURNS_DEBRIS_2 = 102,
	OBJECT_TYPE_RESCUED_MAGGIE = 103,
	OBJECT_TYPE_LOOPING_SCENERY_LEAVING = 104,
	OBJECT_TYPE_SCRIPTED_OBJECT = 105,
	OBJECT_TYPE_BOSS_BALL_TRAIL = 106,
	OBJECT_TYPE_BLEEDING_GUMS_MURPHY = 107,
	OBJECT_TYPE_POLICE_CAR = 108,
	OBJECT_TYPE_BOSS_DOOR = 109,
	OBJECT_TYPE_POSTER_PAIR = 110,
	OBJECT_TYPE_POSTER = 111,
	OBJECT_TYPE_CEMETERY_PIECE = 112,
	OBJECT_TYPE_STAGE_8_BOSS_BOMB = 113,
	OBJECT_TYPE_DREAMLAND_OBSTACLE = 114,
	OBJECT_TYPE_FLYING_SAXOPHONE_SHOT = 115,
	OBJECT_TYPE_NOTHING_6 = 116,
	OBJECT_TYPE_ROBOT_SCRAP = 117,
	OBJECT_TYPE_ROBOT_SPARK = 118,
	OBJECT_TYPE_BURGER_EATER = 119,
	OBJECT_TYPE_DRINK_VENDOR = 120,
	OBJECT_TYPE_ITEM_CARRIER = 121,
	OBJECT_TYPE_SIDESHOW_BOB = 122,
	OBJECT_TYPE_BOUNCING_PROP = 123,
	OBJECT_TYPE_ITEM = 124,
	OBJECT_TYPE_KRUSTYLAND_DOOR = 125,
	OBJECT_TYPE_DREAMLAND_BOSS_CHAIN_HEAD = 126,
	OBJECT_TYPE_DREAMLAND_BOSS_CHAIN = 127,
};
/* run_child_objects: object.type */
enum
{
	CHILD_TYPE_NOTHING = 0,
	CHILD_TYPE_BEAR_PART = 1,
	CHILD_TYPE_GOON_HAT = 2,
	CHILD_TYPE_NOTHING_5 = 3,
	CHILD_TYPE_NOTHING_6 = 4,
	CHILD_TYPE_FOOTBALL_THROWN = 5,
	CHILD_TYPE_FOOTBALL_LINE_PIECE = 6,
	CHILD_TYPE_STORY_EXTRA_ACTOR = 7,
	CHILD_TYPE_HURRY_UP = 8,
	CHILD_TYPE_CLOWN_BALL = 9,
	CHILD_TYPE_FIREMAN_GOON_MISSILE = 10,
	CHILD_TYPE_TEACUP_GOON_PIECE = 11,
	CHILD_TYPE_STORY_NOTED_ACTOR = 12,
	CHILD_TYPE_SCENERY_DEBRIS = 13,
	CHILD_TYPE_FOOD_JUMP_OUT = 14,
	CHILD_TYPE_STORY_FOLLOWER = 15,
	CHILD_TYPE_KRUSTY_BALLOON_SHOT = 16,
	CHILD_TYPE_SPARK_SHOT = 17,
	CHILD_TYPE_DROPPED_FOOD = 18,
	CHILD_TYPE_BEATEN_ENEMY_EFFECT = 19,
	CHILD_TYPE_STORY_EXTRA_ACTOR_2 = 20,
	CHILD_TYPE_STORY_EXTRA_ACTOR_3 = 21,
	CHILD_TYPE_GOON_BOMB = 22,
	CHILD_TYPE_ROBOT_PART = 23,
	CHILD_TYPE_BUZZING_CHASER = 24,
	CHILD_TYPE_NINJA_STAR = 25,
	CHILD_TYPE_CARRIED_ITEM = 26,
	CHILD_TYPE_BOSS_SPEECH_BALLOON = 28,
	CHILD_TYPE_STAGE_8_BOSS_BOMB = 29,
	CHILD_TYPE_TEACUP_GOON_RIDE_ARM = 30,
	CHILD_TYPE_BOSS_DOOR_STAGE_8 = 31,
	CHILD_TYPE_BOSS_BALL = 32,
	CHILD_TYPE_BURNS_BREAKOUT = 33,
	CHILD_TYPE_NOTHING_2 = 34,
	CHILD_TYPE_NOTHING_3 = 35,
	CHILD_TYPE_NOTHING_4 = 36,
	CHILD_TYPE_BURNS_SHOT = 37,
	CHILD_TYPE_BURNS_BOMB = 38,
	CHILD_TYPE_DREAM_BALL_FLING = 39,
	CHILD_TYPE_LIGHTNING_BOLT = 40,
	CHILD_TYPE_SPEECH_BALLOON = 41,
	CHILD_TYPE_SCRIPTED_OBJECT = 42,
	CHILD_TYPE_DREAMLAND_BOSS_CHAIN_HEAD = 126,
	CHILD_TYPE_DREAMLAND_BOSS_CHAIN = 127,
};
/* run_stage_event: object.type */
enum
{
	STAGE_EVENT_SCROLL_LOCK = 0,
	STAGE_EVENT_ENEMY_WAVES = 1,
	STAGE_EVENT_NOTHING = 2,
	STAGE_EVENT_ACTOR = 3,
	STAGE_EVENT_CLEARED_WAVE = 4,
};
/* enemy_goon_run: object.state */
enum
{
	ENEMY_GOON_ENTER = 0,
	ENEMY_ATTACK = 3,
};
/* enemy_do_move: object.action */
enum
{
	ENEMY_WALK_TO_TARGET = 0,
	ENEMY_LINE_UP_WITH_TARGET = 1,
	ENEMY_KEEP_DISTANCE = 2,
	ENEMY_BACK_OFF = 3,
	ENEMY_STAND_STILL = 4,
	ENEMY_STEP_TOWARD_TARGET = 5,
	ENEMY_CIRCLE_TARGET = 6,
	ENEMY_RUSH_AT_TARGET = 7,
	ENEMY_LINE_UP_AND_PACE = 8,
	ENEMY_WAIT_WHILE_TARGET_DOWN = 9,
	ENEMY_LINE_UP_NEAR_TARGET = 10,
	ENEMY_WANDER = 11,
	ENEMY_WALK_TO_TARGET_SIDE = 12,
	ENEMY_GET_AROUND = 13,
};
/* enemy_attack: object.action */
enum
{
	ATTACK_GOON_WAIT_THEN_STRIKE = 0,
	ATTACK_GOON_WAIT_THEN_OTHER_STRIKE = 1,
	ATTACK_GOON_QUICK_STRIKE = 2,
	ATTACK_GOON_OTHER_QUICK_STRIKE = 3,
	ATTACK_GOON_JUMP_ATTACK = 4,
	ATTACK_GOON_JUMP_UP_OR_GRAB = 5,
	ATTACK_HAT_GOON_THROW_HAT = 6,
	ATTACK_GOON_STRIKE_AND_RUN = 7,
	ATTACK_FIREMAN_GOON_THROW = 8,
	ATTACK_FAT_GOON_WALK_UP_STRIKE = 9,
	ATTACK_FAT_GOON_BODY_SLAM = 10,
	ATTACK_FAT_GOON_STRIKE = 11,
	ATTACK_FAT_GOON_REACH_STRIKE = 12,
	ATTACK_FAT_GOON_IDLE_ACTION = 13,
	ATTACK_FAT_GOON_HEAVY_STRIKE = 14,
	ATTACK_GOON_GRAB = 15,
	ATTACK_ONE_EARED_RABBIT_STRIKE = 16,
	ATTACK_UMBRELLA_GOON_STRIKE = 17,
	ATTACK_UMBRELLA_GOON_CHARGE = 18,
	ATTACK_UMBRELLA_GOON_LONG_STRIKE = 19,
	ATTACK_SHOVEL_GOON_STRIKE = 20,
	ATTACK_SHOVEL_GOON_FAR_STRIKE = 21,
	ATTACK_UMBRELLA_GOON_QUICK_STRIKE = 22,
	ATTACK_GOON_DASH_STRIKE = 23,
	ATTACK_GOON_KEEP_DISTANCE = 24,
	ATTACK_NOTHING = 25,
	ATTACK_ZOMBIE_SWIPE = 26,
	ATTACK_BOMB_GOON_THROW = 27,
	ATTACK_CLOWN_ON_BALL_STRIKE = 28,
	ATTACK_ZOMBIE_BURROW = 29,
	ATTACK_CLOWN_ON_BALL_JUMP = 30,
	ATTACK_CLOWN_ON_BALL_CHARGE = 31,
	ATTACK_CLOWN_ON_BALL_PAUSE = 32,
	ATTACK_ZOMBIE_LEAP = 33,
	ATTACK_LUMBERJACK_AXE = 34,
	ATTACK_ROBOT_NEAR_SHOCK = 35,
	ATTACK_ROBOT_FAR_SHOCK = 36,
	ATTACK_ROBOT_PUNCH = 37,
	ATTACK_GORILLA_PUNCH = 38,
	ATTACK_GOON_APPROACH_STRIKE = 39,
	ATTACK_ROBOT_COMBO = 40,
	ATTACK_FAT_GOON_BUMP = 41,
	ATTACK_ROBOT_LAUNCH_PART = 42,
	ATTACK_NINJA_SLASH = 43,
	ATTACK_GORILLA_LEAP = 44,
	ATTACK_NINJA_THROW = 45,
	ATTACK_NINJA_JUMP_ATTACK = 46,
	ATTACK_NINJA_RUSH = 47,
	ATTACK_NINJA_HOP_STRIKE = 48,
	ATTACK_ZOMBIE_GRAB = 49,
	ATTACK_NINJA_VANISH = 50,
	ATTACK_SHOVEL_GOON_CLOSE_STRIKE = 51,
	ATTACK_CLOWN_ON_BALL_HOP = 52,
	ATTACK_GORILLA_BACK_OFF = 53,
	ATTACK_ONE_EARED_RABBIT_STEP_FORWARD = 54,
	ATTACK_NINJA_CROUCH_STRIKE = 55,
	ATTACK_FAT_GOON_GRAB = 56,
	ATTACK_ROBOT_ADVANCE_SHOCK = 57,
	ATTACK_DONUT_ROLL = 58,
	ATTACK_DONUT_THROW = 59,
	ATTACK_KNIGHT_STRIKE = 60,
	ATTACK_GOON_BACK_OFF = 61,
	ATTACK_FAT_GOON_BACK_OFF = 62,
};
/* enemy_climb: object.action */
enum
{
	ENEMY_CLIMB_UP_FRONT = 0,
	ENEMY_CLIMB_UP_BACK = 1,
	ENEMY_CLIMB_UP_LEFT = 2,
	ENEMY_CLIMB_UP_RIGHT = 3,
	ENEMY_HOP_DOWN_FRONT = 4,
	ENEMY_HOP_DOWN_BACK = 5,
	ENEMY_HOP_DOWN_LEFT = 6,
	ENEMY_HOP_DOWN_RIGHT = 7,
};
/* enemy_climb_up_front: object.action_step */
enum
{
	ENEMY_CLIMB_UP_FRONT_START = 0,
	ENEMY_MOVE_FRONT_UNTIL_LANDED = 1,
	ENEMY_BACK_TO_THINKING_AFTER_WAIT = 2,
};
/* enemy_climb_up_back: object.action_step */
enum
{
	ENEMY_CLIMB_UP_BACK_START = 0,
	ENEMY_MOVE_BACK_UNTIL_LANDED = 1,
};
/* enemy_climb_up_left: object.action_step */
enum
{
	ENEMY_CLIMB_UP_LEFT_START = 0,
	ENEMY_MOVE_LEFT_UNTIL_LANDED = 1,
};
/* enemy_climb_up_right: object.action_step */
enum
{
	ENEMY_CLIMB_UP_RIGHT_START = 0,
	ENEMY_MOVE_RIGHT_UNTIL_LANDED = 1,
};
/* enemy_hop_down_front: object.action_step */
enum
{
	ENEMY_HOP_START = 0,
};
/* enemy_hop_down_back: object.action_step */
enum
{
	ENEMY_HOP_BACK_START = 0,
};
/* enemy_get_around: object.action_step */
enum
{
	ENEMY_GET_AROUND_START = 0,
	ENEMY_GET_AROUND_STEP = 1,
	ENEMY_GO_STRAIGHT = 2,
};
/* enemy_walk_to_target_side: object.action_step */
enum
{
	ENEMY_WALK_START_IN_TURN = 0,
	ENEMY_WALK_TO_TARGET_SIDE_STEP = 1,
};
/* enemy_line_up_near_target: object.action_step */
enum
{
	ENEMY_LINE_UP_NEAR_START = 0,
	ENEMY_LINE_UP_NEAR_IN_DEPTH = 1,
	ENEMY_LINE_UP_NEAR_IN_X = 2,
};
/* enemy_walk_to_target: object.action_step */
enum
{
	ENEMY_WALK_TO_TARGET_STEP = 1,
	ENEMY_WALK_TO_TARGET_LINE_UP_START = 2,
	ENEMY_WALK_TO_TARGET_LINE_UP_IN_DEPTH = 3,
	ENEMY_WALK_TO_TARGET_LINE_UP_IN_X = 4,
	ENEMY_WALK_TO_TARGET_KEEP_DISTANCE_START = 5,
	ENEMY_WALK_TO_TARGET_KEEP_DISTANCE_STEP = 6,
	ENEMY_WALK_TO_TARGET_KEEP_DISTANCE_BACK_OFF = 7,
	ENEMY_WALK_TO_TARGET_KEEP_DISTANCE_CLOSE_IN = 8,
	ENEMY_WALK_TO_TARGET_WAIT_START = 9,
	ENEMY_WALK_TO_TARGET_WAIT_FOR_TARGET_TO_STAND = 10,
	ENEMY_WALK_TO_TARGET_BACK_OFF_START = 11,
	ENEMY_WALK_TO_TARGET_BACK_OFF_STEP = 12,
	ENEMY_WALK_TO_TARGET_WAIT_FOR_TARGET_TO_STAND_2 = 13,
};
/* enemy_line_up_with_target: object.action_step */
enum
{
	ENEMY_LINE_UP_START = 0,
	ENEMY_LINE_UP_IN_DEPTH = 1,
	ENEMY_LINE_UP_WITH_TARGET_IN_X = 2,
};
/* enemy_keep_distance: object.action_step */
enum
{
	ENEMY_KEEP_DISTANCE_START = 0,
	ENEMY_KEEP_DISTANCE_STEP = 1,
	ENEMY_KEEP_DISTANCE_BACK_OFF = 2,
	ENEMY_KEEP_DISTANCE_CLOSE_IN = 3,
};
/* enemy_wait_while_target_down: object.action_step */
enum
{
	ENEMY_WAIT_WHILE_TARGET_DOWN_START = 0,
	ENEMY_WAIT_WHILE_TARGET_DOWN_FOR_TARGET_TO_STAND = 1,
};
/* enemy_back_off: object.action_step */
enum
{
	ENEMY_BACK_OFF_START = 0,
	ENEMY_BACK_OFF_STEP = 1,
	ENEMY_BACK_OFF_WAIT_FOR_TARGET_TO_STAND = 2,
};
/* enemy_step_toward_target: object.action_step */
enum
{
	ENEMY_STEP_TOWARD_TARGET_START = 0,
	ENEMY_STEP_TOWARD_TARGET_STEP = 1,
};
/* enemy_circle_target: object.action_step */
enum
{
	ENEMY_CIRCLE_TARGET_START = 0,
	ENEMY_CIRCLE_TARGET_STEP = 1,
};
/* enemy_wander: object.action_step */
enum
{
	ENEMY_WANDER_START = 0,
	ENEMY_WANDER_WALK = 1,
	ENEMY_WANDER_REST = 2,
};
/* enemy_rush_at_target: object.action_step */
enum
{
	ENEMY_RUSH_START = 0,
	ENEMY_RUSH_STEP = 1,
	ENEMY_RUSH_SLOW_DOWN = 2,
};
/* enemy_line_up_and_pace: object.action_step */
enum
{
	ENEMY_PACE_START = 2,
	ENEMY_PACE_STEP = 3,
	ENEMY_PACE_END = 4,
};
/* enemy_flinch_from_behind: object.action_step */
enum
{
	ENEMY_FLINCH_FROM_BEHIND_START = 0,
	ENEMY_BACK_TO_THINKING_AFTER_ANIMATION = 1,
};
/* enemy_flinch_from_third_move: object.action_step */
enum
{
	ENEMY_FLINCH_HARD_START = 0,
};
/* enemy_flinch_from_first_move: object.action_step */
enum
{
	ENEMY_FLINCH_START = 0,
};
/* enemy_knocked_forward: object.action_step */
enum
{
	ENEMY_KNOCKED_FORWARD_START = 0,
	ENEMY_KNOCKED_FALL = 1,
};
/* enemy_knocked_back: object.action_step */
enum
{
	ENEMY_KNOCKED_BACK_START = 0,
	ENEMY_KNOCKED_BACK_FALL = 1,
	ENEMY_LIE_THEN_GET_UP = 2,
};
/* enemy_get_up: object.action_step */
enum
{
	ENEMY_GET_UP_START = 0,
};
/* enemy_die: object.action_step */
enum
{
	ENEMY_DIE_BLINK = 1,
};
/* enemy_sent_flying: object.action_step */
enum
{
	ENEMY_SENT_FLYING_START = 0,
	ENEMY_SENT_FLYING_STEP = 1,
	ENEMY_SPIN_LAND = 2,
};
/* enemy_spin_backward: object.action_step */
enum
{
	ENEMY_SPIN_BACKWARD_START = 0,
};
/* enemy_defeated_forward: object.action_step */
enum
{
	ENEMY_DEFEATED_SHRINK = 2,
};
/* enemy_pit: object.action_step */
enum
{
	ENEMY_PIT_FALL = 1,
};
/* beaten_enemy_effect: object.state */
enum
{
	BEATEN_ENEMY_EFFECT_START = 0,
	BEATEN_ENEMY_EFFECT_WAIT = 1,
};
/* the colour of an object's sprites, in its attributes, when OBJECT_OWN_COLOUR says it has one */
#define OBJECT_COLOUR 0x0F
/* so many pixels in a speed or in a place with its fraction: they count 256ths of a pixel */
#define PIXELS(n) ((n) * 256)
/* ... and what such a number has after its whole pixels */
#define PART_OF_PIXEL(n) ((n) & 0xFF)
/* so many half pixels a frame in a speed given with its direction: it counts 32nds of a pixel */
#define WALK_HALF_PIXELS(n) ((n) * 16)
/* a whole turn, in the directions: 0 is to the right */
#define TURN 256
/* the zoom of what is drawn as big as its picture */
#define NORMAL_SIZE 64
/* A cell of the floor's map (see floor_at_offset), by its column and its row, going round the map's edges */
#define FLOOR_CELL_AT(column, row) game.floor_map[screen_cell((column), (row))]

/* the game's structures */
/* the sprite of a shadow: shadow_sprites has them and write_shadow_sprite puts one on the floor under its object */
struct shadow_sprite
{
	uint8_t attributes;  /* the sprite's form: shown, turned, one size for width and height */
	uint16_t code;       /* the picture of the shadow, a number of the sprites' sheets */
};

/* one entry of a scene's spawn list: what comes into the stage, where and when; the list ends at an x of 65280 or
   more */
struct spawn
{
	uint16_t x;     /* stage x in pixels; put in once the camera comes within 336 of it, in the cemetery once the
	                   climb has scrolled that far */
	int8_t y;       /* depth it comes in at, in steps of 8 pixels: the object's y is the camera's y plus 400, less 8
	                   times this */
	uint8_t depth;  /* height in pixels it comes in at, taken as its floor too */
	uint8_t flags;  /* bit 7 brings it in from the left edge; bits 2-3 name the object list it takes a free object
	                   of, 0 for enemies */
	uint8_t state;  /* what the object gets as its parameter, the number its kind goes by to choose how it behaves */
	uint8_t level;  /* least difficulty (players and setting) at which it is put in */
	int8_t kind;    /* type of the object put in */
};

/* one step of a demo's recorded controls */
struct demo_input
{
	uint8_t controls;  /* joystick and buttons held through the step */
	uint8_t frames;    /* frames the step lasts */
};

/* one player's entry for drawing the top line, with where its counters go on the screen */
struct gauge_player
{
	uint8_t number;           /* the player, 0 to 3: it picks its counters, values, colour and picture */
	uint16_t lives_tiles;     /* screen cell where its number of lives is drawn in big digits */
	uint16_t continue_tiles;  /* screen cell where the seconds of its continue countdown are drawn */
	uint16_t gauge_tiles;     /* screen cell of the first of the four tiles of its health gauge */
	uint16_t score_tiles;     /* screen cell where its score is drawn */
};

/* what a player's portrait on the screen of the start of a game is made of */
struct portrait_record
{
	uint8_t kind;              /* the portrait's kind, which picks its sprites */
	uint8_t animation;         /* the animation it starts with */
	uint16_t x;                /* screen x of the portrait */
	int16_t z;                 /* height on the screen of the portrait */
	uint8_t shadow_kind;       /* the kind of the second piece, shown once the portrait has come alive */
	uint8_t shadow_animation;  /* the second piece's animation */
	uint16_t shadow_x;         /* screen x of the second piece */
	uint8_t palette_set;       /* the palettes loaded once the portrait has come alive */
	uint16_t palette_effect;   /* the palette effect started with them */
	uint16_t sound;            /* the voice it says */
	uint8_t player_bit;        /* the bit of the player in the players who joined */
};

/* what a scene, a title card or a bonus round gives an object: its pictures, its animation and its place */
struct placement
{
	uint16_t object;    /* which object gets it, by its number; CALLERS_OBJECT for the one the caller gives */
	uint8_t kind;       /* the set of pictures the object takes */
	uint8_t animation;  /* the animation it starts */
	uint16_t x;         /* where across it goes, in pixels; 0xFFFF leaves it where it is */
	int16_t z;          /* its height in pixels; -1 leaves it as it is */
};

/* a box in which an object hits or is hit, and what its hit does */
struct hit_box
{
	uint8_t damage;      /* health its hit takes away */
	uint8_t attack;      /* the kind of its hit, one of HIT_ */
	uint8_t box_width;   /* half the box's width across, in pixels */
	uint8_t box_depth;   /* half the box's depth, in pixels */
	uint8_t box_height;  /* half the box's height, in pixels */
	int8_t box_dx;       /* pixels from the object to the box's middle across, toward where it faces */
	int8_t box_dy;       /* pixels in depth from the object to the box's middle */
	uint8_t box_dz;      /* pixels of height from the object to the box's middle */
};

/* one thing Mr. Burns' robot puts in: where it goes from the robot and what it is */
struct part
{
	uint8_t dx;         /* pixels across from the robot, mirrored for one that is turned round */
	int8_t dy;          /* pixels in depth from the robot */
	int8_t dz;          /* pixels of height from the robot */
	int8_t type;        /* the type of object it is, which says what runs it */
	uint8_t kind;       /* the set of pictures it is drawn from, one of KIND_ */
	uint8_t animation;  /* the animation it starts with */
};

/* how bonus 1 finds what belongs to one player */
struct bonus_player
{
	uint8_t bit;                /* the player's bit, 1, 2, 4 or 8, from which its presses, controls and balloon are
	                               found */
};

/* where a thing is held from the player carrying it, for one pose; bonus 2 also places each player's level meter by
   one */
struct xz_offset
{
	int8_t dx;  /* pixels in front of the player, turned over when it faces left */
	int8_t dz;  /* height in pixels over the player, to which the step's bob is added */
};

/* what the name entry knows of each player: where their things print and which are theirs: name_entry_player_records */
struct name_entry_player
{
	uint16_t place_x;           /* where their place in the table (1ST, 2ND...) prints, across the screen, in pixels */
	uint16_t place_y;           /* where their place in the table prints, its y in pixels */
	uint16_t score_x;           /* where their score prints, across the screen, in pixels */
	uint16_t score_y;           /* where their score prints, its y in pixels */
	uint8_t colour;             /* 0 to 3: their controls, initials, score and sprites are taken by it, and their
	                               letters' colour is 10 plus it */
};

/* the two letters after a place in the table (ST, ND, RD, TH): place_suffixes, by the place from 0 */
struct place_suffix
{
	uint8_t first;   /* the letter right after the number, a character of the sprite font */
	uint8_t second;  /* the letter after that one, a character of the sprite font */
};

/* a player's column of the name entry for their pictures of tiles: name_entry_columns */
struct name_entry_column
{
	int8_t column;    /* how many tiles the pictures move right for this player: 0, 9, 18 or 27 */
	uint8_t palette;  /* bits added to the pictures' colour for this player: 0, 0x40, 0x80 or 0xC0 */
};

/* one door of stage 7's boss as it is put in: its animation, its place across and which of the four it is */
struct door_start
{
	uint8_t animation;  /* the animation the door starts with */
	uint16_t x;         /* the door's place across: this plus 2335 pixels along the stage */
	uint8_t slot;       /* which of the boss's doors it is: 0x33 the first, two more for each next one */
};

/* the speeds a player jumps off with in a stage's closing scene */
struct exit_speed
{
	int16_t x_speed;  /* speed across the screen, in 1/256 of a pixel per frame */
	int16_t z_speed;  /* speed upwards it is given, in 1/256 of a pixel per frame */
};

/* one move of the screen's shake */
struct shake_step
{
	int8_t pixels;     /* whole pixels across it moves the two layers, signed; the sprites go as many the other way */
	uint8_t fraction;  /* what is added to them, in 1/256 of a pixel */
};


/* layer A's y offset in one stretch of the cemetery's climb */
struct layer_offset_step
{
	int16_t until;     /* scroll y at which the next step begins */
	int16_t offset_y;  /* y offset of layer A in this stretch */
};

/* how a goon that takes a pose before it fights comes in, by the spawn's parameter */
struct goon_entrance
{
	uint8_t wait;        /* frames before it takes its pose, or before it walks out when it takes none */
	uint8_t attributes;  /* sprite attributes it comes in with: the way it faces and its priority */
};

/* where a goon or fat goon that floats down starts, by its parameter */
struct descent_start
{
	uint16_t x;       /* screen x in pixels */
	int16_t x_speed;  /* x speed as it comes down, in 1/256 of a pixel a frame */
};

/* how a goon with a hat that waits for the scroll starts, by the parameter's low 7 bits */
struct waiting_hat_goon_start
{
	uint16_t trigger_x;  /* it moves on once the scroll brings it left of this screen x, in pixels */
	uint8_t attributes;  /* sprite attributes: the way it faces and its priority */
	uint8_t flags;       /* bit 0 leaves out its pose and hit box while it waits; bit 7, added from the parameter,
	                        shows it at once */
};

/* how a goon that walks in at a slant starts, by the parameter's low 6 bits */
struct goon_walk_in_start
{
	uint8_t flags;       /* its priority, and in bit 7 which way it walks in: 1/8 of a turn, or 7/8 when set */
	uint8_t trigger_x;   /* shows once the scroll brings it left of 16 times this, in pixels; from 16 on it faces
	                        left */
	uint8_t wait;        /* frames from showing until it starts walking */
	uint8_t floor_wait;  /* frames it goes on once on the floor before it starts fighting */
};

/* how a goon that comes in after a wait starts, by its parameter */
struct delayed_start
{
	uint8_t wait;        /* frames it stays hidden */
	uint8_t floor_wait;  /* frames it goes on once on the floor before it starts fighting */
	uint8_t direction;   /* direction it moves in as it shows, 256 to the turn, 0 to the right */
	uint8_t speed;       /* speed it moves in at, in 1/32 of a pixel a frame */
};

/* how a goon that walks in from a side starts, by the parameter's low 7 bits */
struct goon_side_entry
{
	uint8_t attributes;  /* sprite attributes: the way it faces and its priority */
	uint8_t floor_wait;  /* frames it goes on once on the floor before it starts fighting */
};

/* when a goon that runs in from the left comes, by its parameter */
struct goon_run_in_start
{
	uint8_t trigger_x;   /* runs in once the scroll brings it left of 16 times this, in pixels */
	uint8_t floor_wait;  /* frames it runs on once on the floor before it stops and fights */
};

/* when a goon with a hat that leaps in comes, by its parameter */
struct hat_goon_jump_in_start
{
	uint16_t trigger_x;  /* its wait starts once the scroll brings it left of this screen x, in pixels */
	uint8_t wait;        /* frames it stays hidden after that */
};

/* the path of a fat goon that drops in and walks: when and on which floor it moves to the front */
struct fat_goon_drop_route
{
	uint8_t next_step;  /* the action step the goon goes on with once it has landed */
	uint8_t floor;      /* the floor the goon walks on, in pixels of height */
	uint8_t wait;       /* frames of walking before the goon takes the priority of the front */
};

/* one enemy of a wave: which wave, where, what it is and how many players it takes */
struct timed_spawn
{
	uint8_t wave;     /* number of the wave it comes in, from 0; 255 ends the list */
	uint8_t x;        /* screen x, in units of 8 pixels */
	uint8_t y;        /* depth, in units of 8 pixels from the camera's y */
	uint8_t z;        /* pixels of height, which is also its floor */
	uint8_t players;  /* put in only when the stage has more players than this */
	uint8_t flags;    /* bits 2 and 3 pick the object list it takes a free object from */
	uint8_t state;    /* the enemy's parameter, which its own start reads */
	int8_t type;      /* what the enemy is in its list */
};

/* one release of a Krustyland door's list: whether it lets its object out and how long to the next */
struct door_release
{
	uint8_t players;  /* the door lets its object out with more players than this; 0x80 or more ends the list */
	uint8_t wait;     /* frames the door stays shut, once it has closed again, before its next opening */
};

/* a piece of the stage that only stands there, by the spawn's state: its look and where it goes away */
struct prop
{
	uint8_t kind;        /* the object's kind, which picks its sprite sheet */
	uint8_t animation;   /* the animation it shows */
	uint8_t attributes;  /* the sprite attributes it is drawn with: priority, facing and colour */
	uint8_t leave_x;     /* the screen x, in units of 16 pixels, past which the prop is removed */
};

/* the speeds a ball of the dream is flung with, by the spawn's state */
struct dream_ball_fling
{
	int16_t x_speed;  /* speed across the screen, in 1/256 of a pixel per frame */
	int16_t z_speed;  /* speed upwards, in 1/256 of a pixel per frame */
};

/* a piece of the cemetery of stage 3, by the spawn's state: its height and animation */
struct cemetery_piece
{
	int16_t z;          /* height over the floor, in pixels */
	uint8_t animation;  /* the animation it shows */
};

/* how a police car drives in, by the spawn's state: speed, time and which car */
struct police_car_arrival
{
	int16_t x_speed;  /* speed across the screen, in 1/256 of a pixel per frame */
	uint8_t frames;   /* frames it drives before it stops */
	uint8_t kind;     /* which car it is: picks its look */
};

/* a door of a police car that lets goons out: how many players it needs, how long it waits and what comes out */
struct police_car_door
{
	uint8_t players;   /* fewest players in the stage for the door to work */
	uint8_t unused_x;  /* a screen x in units of 16 pixels, copied to the door as it starts and read by nothing */
	uint8_t wait;      /* frames before the door opens */
	uint8_t releases;  /* which of police_car_door_lists comes out of it */
};

/* the floor map cells of one column, the six rows from the back to the front */
struct floor_column
{
	uint8_t row_0;  /* the floor cell of the column in the row at the back */
	uint8_t row_1;  /* the floor cell of the column in the second row */
	uint8_t row_2;  /* the floor cell of the column in the third row */
	uint8_t row_3;  /* the floor cell of the column in the fourth row */
	uint8_t row_4;  /* the floor cell of the column in the fifth row */
	uint8_t row_5;  /* the floor cell of the column in the row at the front */
};

/* how a falling boulder of the gorge behaves, by the spawn's state: bounce, floor and wait */
struct boulder_drop
{
	uint8_t bounces;  /* 0 for a short bounce where it falls, anything else for a long one that carries it off */
	uint8_t floor;    /* height of the floor it falls to, in pixels */
	uint8_t wait;     /* frames before it falls */
};

/* the four animations a shake of the shaking scenery plays one after another */
struct shaking_scenery_animation_run
{
	uint8_t first;   /* the first animation of a shake */
	uint8_t second;  /* the second animation of a shake */
	uint8_t third;   /* the third animation of a shake */
	uint8_t fourth;  /* the fourth animation of a shake */
};

/* the animals that run across the stage, by the spawn's state: kind, look and whether they yelp */
struct running_animal
{
	uint8_t kind;        /* the kind it takes, which picks its sprites */
	uint8_t animation;   /* its animation while carried; thrown or knocked it takes the next one */
	uint8_t attributes;  /* the sprite attributes it is drawn with */
	uint8_t quiet;       /* not 0 makes it give no cry when thrown */
};

/* how one of the running animals stops and is thrown, by its spawn's state */
struct running_animal_timing
{
	uint8_t wait;  /* frames it stops for on its run */
	uint8_t fast;  /* not 0 to fly at its full speed when thrown; else at half */
};

/* one thing thrown into Dreamland: what it looks like, when and where */
struct obstacle_drop
{
	uint8_t animation;  /* the animation it is thrown in with; landing and lying use the next ones */
	uint8_t wait;       /* frames before it is thrown in */
	uint16_t x;         /* screen x where it comes in */
};

/* one way the scenery that loops by moves, by the spawn's state */
struct looping_scenery_move
{
	int16_t x_speed;     /* speed across the screen, in 1/256 of a pixel per frame */
	uint8_t animation;   /* the animation it shows */
	uint8_t attributes;  /* the sprite attributes it is drawn with */
};

/* how a kind of food flies and what a player gets on eating it */
struct food_move
{
	uint8_t animation;  /* the animation of the food */
	uint8_t hit_kind;   /* the attack number the food carries: a touch code of food that says how much life it gives */
	uint16_t gravity;   /* speed upwards lost each frame, in 1/256 of a pixel */
	int16_t x_speed;    /* speed across the screen as it flies, in 1/256 of a pixel per frame */
	int16_t z_speed;    /* speed upwards as it is thrown, in 1/256 of a pixel per frame */
};

/* the three animations of one kind of bystander */
struct bystander_animation_set
{
	uint8_t waiting;   /* the animation while nothing happens */
	uint8_t startled;  /* the animation when a fight frightens them */
	uint8_t fleeing;   /* the animation while they run away */
};

/* where and when a fireman goon starts, and where its count of throws starts */
struct fireman_goon_start
{
	uint16_t x;      /* screen x it starts at */
	uint8_t wait;    /* frames it waits before it acts */
	uint8_t throws;  /* where the goon's count of throws starts, which sets which of its throws is skipped */
};

/* the look a clown on a ball takes when it starts posed */
struct clown_pose
{
	uint8_t animation;   /* the animation it shows */
	uint8_t attributes;  /* the sprite attributes it is drawn with */
};

/* how a bluebird comes in: its speeds, where from and for how long */
struct bluebird_entry
{
	int16_t z_speed;  /* speed upwards, in 1/256 of a pixel per frame */
	int16_t x_speed;  /* speed across the screen, in 1/256 of a pixel per frame */
	uint16_t x;       /* screen x it starts at */
	uint8_t frames;   /* frames it moves across before it stops and comes down */
};

/* how a bluebird is thrown out of the shaking scenery */
struct bluebird_launch
{
	int16_t x_speed;    /* speed across the screen, in 1/256 of a pixel per frame */
	int16_t y_speed;    /* speed in depth, in 1/256 of a pixel per frame */
	int16_t z_speed;    /* speed upwards, in 1/256 of a pixel per frame */
	uint16_t parent_x;  /* screen x the scenery has to come left of for the perched bird to jump off */
};

/* an object another one puts in beside it: where, in which list, and what it is */
struct child_object
{
	int16_t dx;     /* pixels across from the parent, mirrored when the parent faces left */
	int16_t dy;     /* pixels in depth from the parent */
	uint8_t dz;     /* pixels of height over the parent */
	uint8_t list;   /* the object list the child goes into; for the children of list 2 it is their type */
	uint8_t state;  /* the child's parameter, which its own start reads */
	int8_t type;    /* what the child is in its list */
};

/* an x and a y speed together */
struct velocity
{
	int16_t x_speed;  /* in 1/256 of a pixel a frame, to the right when positive */
	int16_t y_speed;  /* in 1/256 of a pixel a frame, up the screen, toward the back, when positive */
};

/* one wandering zombie's walk, by its parameter: how long it waits, where it goes and for how long */
struct timed_move
{
	uint8_t delay;      /* frames it waits hidden before it rises */
	uint8_t travel;     /* frames it walks before it sinks */
	uint8_t direction;  /* direction it walks in, 256 to the turn, 0 to the right */
	uint8_t animation;  /* first of its three animations, to rise, walk and sink, kept as its parameter */
};

/* how one of the ghosts on a rope starts, by its parameter */
struct drop_start
{
	int16_t x_offset;  /* pixels to the side of its place on the stage where it drops; the other side at the next
	                      drop */
	uint8_t unused;    /* kept by the ghost as it starts; nothing reads it */
	uint8_t mode;      /* 0 watches for players to drop on, 1 falls once it comes onto the screen */
};

/* how a zombie that rises out of the ground shows up, by its parameter */
struct appearance
{
	uint8_t wait;    /* frames it stays hidden before it rises */
	uint8_t flags;   /* sprite attributes: the way it faces and its priority */
	uint8_t step;    /* state it starts at */
};

/* where a grabbing zombie's hand comes out and how long it shows before the zombie climbs out, by its parameter */
struct timed_spot
{
	uint8_t wait;  /* frames the hand shows before the zombie climbs out */
	uint8_t x;     /* screen x, in steps of 16 pixels */
};

/* how a gorilla comes in, by its parameter */
struct gorilla_entrance
{
	uint8_t flags;      /* sprite attributes: the way it faces and its priority */
	uint8_t x;          /* screen x, in steps of 16 pixels, that the scroll has to bring it to before it comes on */
	uint8_t step;       /* action step its way in starts at; bit 7 keeps it hidden until then */
	uint8_t animation;  /* animation it starts with */
};

/* what a knight is and how it comes in, by the parameter's low 7 bits */
struct knight_entrance
{
	uint8_t wait;              /* frames it stays hidden before it jumps in; a knight that walks in does not use it */
	uint8_t first_form_kind;   /* object kind a knight that jumps in has, coming in and in its first form */
	uint8_t second_form_kind;  /* object kind it takes once beaten in its first form, to fight its second */
	uint8_t x;                 /* screen x it comes in at, in steps of 16 pixels */
};

/* the way in of a knight, by its parameter's low 7 bits */
struct knight_entrance_style
{
	uint8_t step;      /* action step its way in starts at */
	uint8_t slowdown;  /* taken off its x speed each frame as it lands from its leap */
};

/* a figure's look as it is set up */
struct pose
{
	uint8_t flags;      /* sprite attributes: the way it faces and its priority */
	uint8_t animation;  /* animation it shows */
};

/* how one of the pieces of the burst robot flies off, by its parameter */
struct robot_piece
{
	uint8_t rise;       /* up speed it starts with, in pixels a frame */
	uint8_t wait;       /* frames it stays hidden */
	uint8_t animation;  /* animation of the piece */
	uint8_t direction;  /* direction it flies off in, 256 to the turn, 0 to the right */
};

/* one part of the goon lift of stage 7 */
struct goon_lift_part_start
{
	uint8_t parent_step;  /* the lift's state at which this part changes its look */
	uint8_t wait;         /* frames from that change of look to the part's next one */
	uint8_t height;       /* pixels of height the part is placed at */
};

/* the way in of a walking donut: how long it waits and where its way in starts, by the parameter's low 7 bits */
struct timed_step
{
	uint8_t wait;  /* frames before it starts its way in */
	uint8_t step;  /* action step its way in starts at */
};

/* one start of a spat ball */
struct launch
{
	uint8_t speed;  /* speed across the ball is spat at, in pixels a frame, the way the boss faces */
	uint8_t time;   /* frames the ball flies out before it turns toward its player */
};

/* how one link of the dreamland boss's chain looks, by its parameter's low 7 bits */
struct chain_link
{
	uint8_t animation;    /* the link's animation */
	int8_t box_y_offset;  /* depth offset of the link's hit box from the link, in pixels */
};

/* one door of the stage: where it opens and what comes out */
struct door_opening
{
	uint16_t x;    /* screen x left of which the door opens */
	uint8_t wait;  /* frames before it opens, used by the shop doors only */
	uint8_t list;  /* which of the door's enemy lists comes out */
};

/* one move of a player's combo */
struct player_move
{
	uint8_t state;      /* player state it takes */
	uint8_t animation;  /* the player's animation for it */
	uint16_t hit;       /* what its blow does: the damage in the high byte, the kind of hit in the low one */
};

/* the hit box across of a player's attack, by their state and character: player_attack_boxes */
struct attack_box
{
	uint8_t width;    /* half the box's width across, in pixels */
	int8_t x_offset;  /* how far the box is from the player across, in pixels */
};

/* what two players that touch become as they team up, by the two characters */
struct team_move
{
	int8_t move;                  /* number of the team move: 0 and 1 run together, 2 and 3 attack together */
	uint8_t first_object;         /* the player object that stays shown, by its number */
	int8_t lead;                  /* whose joystick moves the team, as the shown player takes it: -1 both, 1 its own,
	                                 0 the other's; the hidden one gets one less */
	uint8_t second_object;        /* the player object that is hidden, by its number */
	uint16_t sound;               /* sound of the two teaming up */
	uint8_t facing_second_right;  /* sprite attributes the shown one takes when the hidden one is not to its left */
	uint8_t facing_second_left;   /* sprite attributes the shown one takes when the hidden one is to its left */
};

/* how one phase of Marge's cloud or of stage 8's boss starts */
struct state_start
{
	uint8_t wait;       /* frames the phase's count starts at */
	uint8_t animation;  /* the animation the phase starts with */
};

/* one piece of the line the charge of stage 4's boss puts in */
struct line_piece
{
	uint8_t animation;  /* the animation the piece shows */
	int8_t dx;          /* pixels across from the piece before it, negated when it faces left */
};

/* how one part of the bear's cage flies off as it breaks out */
struct part_flight
{
	int16_t speed_x;  /* speed across, in 1/256 of a pixel a frame */
	int8_t speed_y;   /* speed in depth, in pixels a frame */
	uint8_t speed_z;  /* speed upward it leaves with, in pixels a frame */
};

/* how a profile's picture moves: its speeds and for how long, out and, for some, back: profile_moves */
struct profile_move
{
	int16_t speed_x;  /* its speed across, in 1/256 of a pixel a frame */
	int16_t speed_y;  /* its y speed, in 1/256 of a pixel a frame */
	uint8_t frames;   /* how many frames it moves each way */
};

/* a player's quarter of the screen for their gauges and pictures, by their number: gauge_player_columns */
struct gauge_column
{
	int8_t column;   /* how many tiles their gauges and pictures move right: 0, 9, 18 or 27 */
	uint8_t colour;  /* bits added to their colour for this player: 0, 0x40, 0x80 or 0xC0 */
};

/* one digit drawn two tiles high */
struct big_digit
{
	uint8_t attribute;  /* attribute of its tiles, to which the player's colour is added */
	uint8_t top;        /* upper tile */
	uint8_t bottom;     /* lower tile */
};

/* the two tiles of one step of a health gauge's tile */
struct gauge_step
{
	uint8_t top;     /* upper tile */
	uint8_t bottom;  /* lower tile */
};

/* a player's area of the screen of the start of a game, 9 columns by 20 rows */
struct portrait_area
{
	uint16_t tiles;  /* the cell where the area starts */
	uint8_t colour;  /* the colour the area's cells take */
};

/* one player's record: its bit, initials and number are read; its other fields name values found by the number */
struct player
{
	uint8_t bit;            /* the player's bit in players_playing */
	uint8_t initial_1;      /* first letter of the initials the score left at this place goes into the high scores
	                           with as a new player joins, not one who continues */
	uint8_t initial_2;      /* second letter of those initials */
	uint8_t initial_3;      /* third letter of those initials */
	uint8_t number;         /* the player, 0 to 3: it picks its values and its object */
};

/* what a score job adds, in four decimal digits, to a player's score, by its argument: score_additions */
struct score_addition
{
	uint8_t high;  /* the upper two decimal digits */
	uint8_t low;   /* the lower two decimal digits */
};

/* a run of colours that one step of a palette fade darkens or brightens: fade_ranges */
struct fade_range
{
	uint8_t colours;  /* how many colours it has */
	uint8_t palette;  /* the palette of its first colour */
	uint8_t number;   /* the number of its first colour in that palette */
};

/* a run of palettes the palette clear job zeroes, one for each bit of its request: palette_clears */
struct palette_clear
{
	uint8_t palettes;  /* how many palettes */
	uint8_t palette;   /* the first one */
};

/* which pages of tile pictures the layers' tiles show in an area: layer_modes, set_area_tile_banks */
struct layer_mode
{
	uint8_t tile_banks_01;  /* the pages of the first two of the four kinds of tile a colour picks, 4 bits each */
	uint8_t tile_banks_23;  /* the pages of the last two of the four kinds of tile a colour picks, 4 bits each */
};






/* the sizes of a boss's hit box, which leaves its hit and its depth offset as they are */
struct boss_box
{
	uint8_t width;   /* half the box's width across, in pixels */
	uint8_t depth;   /* half the box's depth, in pixels */
	uint8_t height;  /* half the box's height in pixels, and also how far above the boss its middle is */
	int8_t dx;       /* pixels from the boss to the box's middle across, toward where it faces */
};





/* a picture the attract puts on the screen as an object, and where: attract_put_picture */
struct attract_picture
{
	uint8_t animation;  /* the animation of the screen pieces that shows it */
	uint16_t x;         /* where it goes, across the screen, in pixels */
	int16_t y;          /* where it goes, its y in pixels */
};

/* an object a story puts in: which one, its look and its place */
struct story_object_start
{
	uint16_t object;    /* which of the game's objects it takes, by its number */
	uint8_t kind;       /* the kind it takes, which picks its sprites */
	uint8_t animation;  /* the animation it starts with */
	uint16_t x;         /* screen x */
	int16_t y;          /* depth */
	int16_t z;          /* height, in pixels */
};

/* one rule of the camera in a stretch of a stage: what it does and the figure it uses */
struct camera_check
{
	uint8_t kind;   /* which rule it is, numbered per direction: stop at a place, hold that axis, next stretch, follow
	                   the other axis or none; the first also picks how its stretch starts */
	int16_t place;  /* camera x or y at which the move is cut short */
	uint8_t ratio;  /* how x follows the y move: -3 a quarter, -2 a half, 1 all of it, 0 none, 2 double, 3 four
	                   times */
};








/* where a carried thing is for one character, as it is picked up or thrown */
struct carried_offset
{
	int8_t x;       /* pixels in front of the player, turned over when it faces left */
	int8_t height;  /* height in pixels over the player */
};

/* where one part of the bear's cage stands from the bear */
struct cage_part_offset
{
	int8_t dx;  /* pixels across from the bear */
	int8_t dy;  /* pixels in depth from the bear */
	int8_t dz;  /* pixels of height from the bear */
};


/* what follows the story script operation that sets an actor's kind and animation */
struct story_kind_operands
{
	uint8_t kind;       /* object kind the actor takes */
	uint8_t animation;  /* animation it shows */
};



/* where one player stands from the place the script gives */
struct story_player_offset
{
	uint16_t x;  /* pixels across */
	uint16_t y;  /* pixels in depth */
};


/* how the two layers move with the camera in a stretch of a stage */
struct camera_scroll
{
	uint8_t main_layer;     /* the layer that moves as the camera does */
	uint8_t ratio;          /* how much of the move the other layer takes: -3 a quarter, -2 a half, 1 all of it, 0
	                           none, 2 double, 3 four times */
	uint8_t layer_a_edges;  /* not 0 draws layer A's new tiles as it scrolls */
	uint8_t layer_b_edges;  /* not 0 draws layer B's new tiles as it scrolls */
	uint8_t columns;        /* not 0 draws new columns of tiles */
	uint8_t rows;           /* not 0 draws new rows of tiles */
	uint8_t scrolls;        /* not 0 while the stage scrolls on; with 0 no HURRY UP counts */
};





/* one sprite of a frame of an animation: write_object_sprites puts it at its offset from the object */
struct listed_sprite
{
	int16_t code;        /* its picture in the sprites' sheets; bit 15 shows it turned across */
	uint8_t colour;      /* its palette, unless the object has a colour of its own */
	uint8_t attributes;  /* its form bits, added to the frame's */
	int8_t x;            /* its offset across from the object, in pixels, mirrored when the object faces left */
	int8_t y;            /* its offset in y from the object, in pixels */
};


/* the records of the game's data that lead to others, as the loader makes them (runtime/src/program_data.c) */

/* the camera's stretches of one stage */
struct stage_slot
{
	const struct camera_entry *entries;  /* its first stretch; the others follow */
};

/* one stretch of a stage for the camera */
struct camera_entry
{
	uint16_t x;                          /* camera x past which the next stretch begins */
	const struct camera_check *checks;   /* its four rules: for moving right, left, down and up */
	const struct camera_scroll *scroll;  /* how the layers move in it */
};

/* a scrolling tile layer's map: its map areas by scene (layer_maps) */
struct layer_map
{
	const struct map_area **maps;       /* its map areas of the scenes below 128, by scene and area */
	const struct map_area **maps_high;  /* its map areas of the scenes from 128 on, by the scene less 128 and area */
};

/* one area of a scene's map */
struct map_area
{
	const struct map_strip *strips;  /* its strips of 256 pixels each across; there is what the game takes for the
	                                    one before the first and for the two after the last too */
};

/* a strip of a map, 256 pixels across */
struct map_strip
{
	const uint16_t *cells;  /* rows of 8 map block numbers, 32 pixels a row; NULL: it is none of the map's, past its
	                           ends */
	uint16_t text_cell;     /* then, the cell of the text layer from which on it is the colours of that layer's
	                           tiles, two to a block's number */
};

/* the map blocks of one area of a scene */
struct block_area
{
	const uint8_t *blocks;  /* the blocks, 18 bytes each (colour, floor pattern, 16 tiles), by the number the map
	                           gives */
};

/* where one of tile_pictures goes and what it is */
struct tile_picture_place
{
	uint16_t tiles;                      /* the cell of the text layer it starts at */
	const struct tile_picture *picture;  /* its size and its colour */
	const uint8_t *cells;                /* its tiles, one byte each, by rows */
};

/* one load of palettes of a palette set */
struct palette_load
{
	const uint16_t *colours;  /* the colours to load, 16 a palette */
	uint8_t palette;          /* the first palette they load into */
	uint8_t palettes;         /* how many palettes of 16 colours */
};

/* a colour effect: how many colours each step sets, how often, and its steps */
struct palette_effect
{
	uint8_t extra_colours;                    /* colours a step sets, less one */
	uint8_t delay;                            /* frames between its steps */
	const struct palette_effect_step *steps;  /* its steps, each a colour that it sets, or a command */
};

/* one step of a palette effect's script: a colour to set, or a command */
struct palette_effect_step
{
	uint8_t does;                             /* PALETTE_EFFECT_SET sets a colour; or a command: PALETTE_EFFECT_STOP, _REVERSE, _REPEAT */
	uint8_t palette;                          /* the palette of the colour it sets */
	uint8_t number;                           /* and its number there */
	uint16_t colour;                          /* the colour it sets */
	uint8_t repeats;                          /* how many times a repeat command goes back; 255 for ever */
	const struct palette_effect_step *again;  /* a repeat command goes back to the step after this one */
};

/* one frame of an animation, or the record that ends it and says where it goes on */
struct animation_frame
{
	uint8_t sprites;                     /* bits 0-3 its sprites, bit 4 a mark for the object; bit 7 ends the
	                                        animation, bit 0 then stays in it */
	uint8_t time;                        /* frames it lasts; in the ending record, the frame or the animation to go
	                                        to */
	const struct listed_sprite *list;    /* the sprites of the frame */
	const struct animation_frame *next;  /* in the ending record, the frame to show at once */
};

/* what an object starts as */
struct object_setup
{
	uint8_t kind;               /* the object's kind, which picks its sprites */
	uint8_t animation;          /* the animation it starts with */
	const struct hit_box *box;  /* its hit box and what its touch does */
	uint8_t life;               /* its vitality: each hit on it takes the hit box's power from it */
	uint8_t points;             /* the number of the points a player gets for it, in the low 7 bits */
};

/* what a zombie that comes out does, by the parameter's low 7 bits */
struct behaviour_choice
{
	uint8_t state;                            /* parameter it rises with: 2 or more joins at once, 0 climbs and sinks
	                                             back; low bits 11 give 8 health */
	uint8_t flags;                            /* sprite attributes it takes, keeping the priority it had */
	const struct enemy_behaviour *behaviour;  /* moves and attacks it fights with */
};

/* one enemy of a list that comes out of a place, and how many players it takes */
struct let_out
{
	uint8_t players;            /* put in only when the stage has more players than this; 127 ends the list */
	struct child_object child;  /* the enemy and where it is put in */
};

/* one Krustyland door: its first wait, its openings and who comes out */
struct krustyland_door
{
	uint8_t wait;                                 /* frames before it opens */
	uint8_t unused_x;                             /* screen x in units of 16 pixels, copied to the door and read by
	                                                 nothing */
	const struct door_release *releases;          /* its openings: the more players than which someone comes out at
	                                                 each and the frames to the next; the top bit of players ends
	                                                 them */
	const struct child_object **released_object;  /* who the door lets out */
};

/* a bystander that stands there until a fight frightens it away, by the spawn's state */
struct bystander
{
	uint8_t kind;                                      /* which bystander it is: picks its sprites */
	uint8_t place;                                     /* which way it faces, in the top bit, and an x in units of 16
	                                                      pixels that nothing reads */
	const struct bystander_animation_set *animations;  /* its animations for waiting, being startled and fleeing */
};

/* a figure of stage 1 that strikes one of four poses at random */
struct random_pose_figure
{
	uint8_t kind;          /* the object's kind, which picks its sprites */
	uint8_t attributes;    /* the sprite attributes it is drawn with */
	const uint8_t *poses;  /* the four animations it picks among */
};

/* what a variant of the shaking scenery starts with */
struct pattern_start
{
	const uint8_t *pattern;  /* the state of the food each of its shakes gives; a quarter of it is the number of
	                            players there have to be more than */
	uint8_t kind;            /* the object's kind, which picks its sprites */
	uint8_t animation;       /* the animation it stands with */
};

/* one of the lashes of the chain's head */
struct path_start
{
	const struct path_step *path;  /* the path the head follows in this lash */
	uint8_t wait;                  /* frames of the lash before the head can hit */
	uint8_t lash_time;             /* frames the head can then hit for */
};

/* a step of a path of the chain's head: which way the chain goes out and how far apart its pieces are */
struct path_step
{
	int8_t direction;              /* way the chain goes out, in 256ths of a turn, negated as its holder faces right;
	                                  -1 with speed 0xFF ends the path */
	uint8_t speed;                 /* twice the pixels from one piece of the chain to the next at this step */
	const struct path_step *path;  /* in the records after an end: the path gone round again and the one that follows
	                                  it */
};

/* one of the attract's demos: demos */
struct demo
{
	uint8_t players;                     /* a bit for each player who plays it */
	uint16_t frames;                     /* how many frames it lasts */
	uint8_t step;                        /* the game_step it plays */
	const struct demo_input *inputs[4];  /* each player's recorded controls, as pairs of controls and frames */
};

/* one of the test mode's palettes and where it goes: test_mode_palettes */
struct test_palette
{
	uint8_t palette;       /* the palette it loads into */
	uint16_t colours[16];  /* its 16 colours */
};

/* one range of distance to the target and the attacks an enemy may start in it */
struct attack_range
{
	uint8_t most_dy;            /* most pixels in depth to the target; past it no further range is tried */
	uint8_t least_dx;           /* least pixels along the screen to the target */
	uint8_t most_dx;            /* most pixels along the screen to the target */
	uint8_t chance;             /* chance out of 256 that it attacks at all with the target in the range */
	uint8_t actions[4];         /* four actions it may start */
	uint8_t action_chances[4];  /* chance out of 256 of each action, tried from the last; if none comes up it goes on
	                               moving */
};

/* how an enemy of a kind moves and attacks */
struct enemy_behaviour
{
	uint8_t moves[5][8];            /* five sets of moves, picked by the parameter: four actions and their four
	                                   chances; the first is the rest */
	struct attack_range ranges[4];  /* four ranges of distance to the target, each with its attacks */
};

/* the size and colour of one of tile_pictures */
struct tile_picture
{
	uint8_t width;   /* its width in tiles */
	uint8_t height;  /* its height in tiles */
	uint8_t colour;  /* the colour of its tiles */
};


/* the tables of records, by name: name[i].field */
extern const void *bonus_2_level_object_offsets_data;
#define bonus_2_level_object_offsets ((const struct xz_offset *)(bonus_2_level_object_offsets_data))
/* the wrestler's hit boxes, by number: 0 as it stands, 1 punching, 2 hitting back from its guard, 3 landing from a
   leap */
extern const void *wrestler_hit_boxes_data;
#define wrestler_hit_boxes ((const struct hit_box *)(wrestler_hit_boxes_data))
/* the letters after each place of the high score table, 0 to 9: ST, ND, RD and TH for the rest */
extern const void *place_suffixes_data;
#define place_suffixes ((const struct place_suffix *)(place_suffixes_data))
/* the column of each player's pictures in the name entry, by number */
extern const void *name_entry_columns_data;
#define name_entry_columns ((const struct name_entry_column *)(name_entry_columns_data))
/* where the ending shows each of its figures and as what, by number */
extern const void *ending_placements_data;
#define ending_placements ((const struct placement *)(ending_placements_data))
/* the hit boxes of the boss of stage 7, by number: 0 as it stands, 1 attacking, 2 charging */
extern const void *stage_7_boss_hit_boxes_data;
#define stage_7_boss_hit_boxes ((const struct hit_box *)(stage_7_boss_hit_boxes_data))
/* where each of the four doors of stage 7's boss is put at its entrance, and with what animation */
extern const void *stage_7_boss_door_starts_data;
#define stage_7_boss_door_starts ((const struct door_start *)(stage_7_boss_door_starts_data))
/* where the scripted scenes show each of their figures and as what, by number */
extern const void *scene_placements_data;
#define scene_placements ((const struct placement *)(scene_placements_data))
/* the speeds each player jumps off with in a stage's closing scene, by their order */
extern const void *stage_end_exit_speeds_data;
#define stage_end_exit_speeds ((const struct exit_speed *)(stage_end_exit_speeds_data))
/* the camera's stretches of each stage */
extern const void *stage_slots_data;
#define stage_slots ((const struct stage_slot *)stage_slots_data)
/* the eight moves a screen shake takes in turn */
extern const void *screen_shake_steps_data;
#define screen_shake_steps ((const struct shake_step *)(screen_shake_steps_data))
/* layer A's y offset in each stretch of the cemetery's climb */
extern const void *stage_3_part_2_layer_offsets_data;
#define stage_3_part_2_layer_offsets ((const struct layer_offset_step *)(stage_3_part_2_layer_offsets_data))
/* hit boxes by number: the Krusty balloon's 0 flying, 1 striking, 5 dropping on its target; a shot's 2 thrown, 3
   falling; 4 its attack's */
extern const void *krusty_balloon_hit_boxes_data;
#define krusty_balloon_hit_boxes ((const struct hit_box *)(krusty_balloon_hit_boxes_data))
/* the stages' pictures on their title cards, 0 to 8, and the card's own object, 9 */
extern const void *stage_title_placements_data;
#define stage_title_placements ((const struct placement *)(stage_title_placements_data))
/* where each goon that floats down starts and how fast it drifts, by the parameter */
extern const void *goon_descent_starts_data;
#define goon_descent_starts ((const struct descent_start *)(goon_descent_starts_data))
/* how each goon with a hat that waits for the scroll starts, by the parameter's low 7 bits */
extern const void *waiting_hat_goon_starts_data;
#define waiting_hat_goon_starts ((const struct waiting_hat_goon_start *)(waiting_hat_goon_starts_data))
/* how each goon that walks in at a slant starts, by the parameter's low 6 bits */
extern const void *goon_walk_in_starts_data;
#define goon_walk_in_starts ((const struct goon_walk_in_start *)(goon_walk_in_starts_data))
/* waits, direction and speed of each goon that comes in after a wait, by the parameter */
extern const void *delayed_goon_starts_data;
#define delayed_goon_starts ((const struct delayed_start *)(delayed_goon_starts_data))
/* wait and attributes of each goon that takes a pose before it fights, by the parameter */
extern const void *goon_entrances_data;
#define goon_entrances ((const struct goon_entrance *)(goon_entrances_data))
/* attributes and floor wait of each goon that walks in from a side, by the parameter's low 7 bits */
extern const void *goon_side_entries_data;
#define goon_side_entries ((const struct goon_side_entry *)(goon_side_entries_data))
/* when each goon that runs in from the left comes, by the parameter */
extern const void *goon_run_in_starts_data;
#define goon_run_in_starts ((const struct goon_run_in_start *)(goon_run_in_starts_data))
/* when each goon with a hat that leaps in comes, by the parameter */
extern const void *hat_goon_jump_in_starts_data;
#define hat_goon_jump_in_starts ((const struct hat_goon_jump_in_start *)(hat_goon_jump_in_starts_data))
/* where the fat goon that drops in goes after its fall, by its spawn's state */
extern const void *fat_goon_drop_routes_data;
#define fat_goon_drop_routes ((const struct fat_goon_drop_route *)(fat_goon_drop_routes_data))
/* the wait and sprite attributes of the fat goon coming forward into the stage, by its spawn's state (bit 7 of it:
   with a pose first) */
extern const void *fat_goon_entrances_data;
#define fat_goon_entrances ((const struct goon_entrance *)(fat_goon_entrances_data))
/* how the fat goon that appears late comes in (wait, floor wait, direction and speed), by its spawn's state */
extern const void *delayed_fat_goon_starts_data;
#define delayed_fat_goon_starts ((const struct delayed_start *)(delayed_fat_goon_starts_data))
/* x and x speed of the fat goon coming down under the balloon, by its spawn's state */
extern const void *fat_goon_descent_starts_data;
#define fat_goon_descent_starts ((const struct descent_start *)(fat_goon_descent_starts_data))
/* each Krustyland door, by the spawn's state: its first wait, its openings and whom it lets out */
extern const void *krustyland_doors_data;
#define krustyland_doors ((const struct krustyland_door *)krustyland_doors_data)
/* the props standing in the stages: kind, animation, sprite attributes and the x they are taken away at, by their
   spawn's state */
extern const void *props_data;
#define props ((const struct prop *)(props_data))
/* x and z speeds of the four pieces flung off the dreamland boss's balls, by bits 0-1 of the state */
extern const void *dream_ball_flings_data;
#define dream_ball_flings ((const struct dream_ball_fling *)(dream_ball_flings_data))
/* the height and animation of each piece that bobs in the cemetery, by its spawn's state */
extern const void *cemetery_pieces_data;
#define cemetery_pieces ((const struct cemetery_piece *)(cemetery_pieces_data))
/* how the police car drives in (x speed, frames, kind), by its spawn's state */
extern const void *police_car_arrivals_data;
#define police_car_arrivals ((const struct police_car_arrival *)(police_car_arrivals_data))
/* the six floor cells, row by row, written to an edge column when the scenery that comes down lands */
extern const void *moes_street_scenery_edge_floor_cells_data;
#define moes_street_scenery_edge_floor_cells ((const struct floor_column *)(moes_street_scenery_edge_floor_cells_data))
/* the six floor cells, row by row, written to the other columns when the scenery that comes down lands */
extern const void *moes_street_scenery_floor_cells_data;
#define moes_street_scenery_floor_cells ((const struct floor_column *)(moes_street_scenery_floor_cells_data))
/* each door of the police car: the players it takes, its wait and the list it lets out, by its spawn's state */
extern const void *police_car_doors_data;
#define police_car_doors ((const struct police_car_door *)(police_car_doors_data))
/* how each boulder of the gorge falls (bounces away or not, floor height, wait), by its spawn's state */
extern const void *boulder_drops_data;
#define boulder_drops ((const struct boulder_drop *)(boulder_drops_data))
/* each variant of the shaking scenery: its pattern of food, its kind and its standing animation */
extern const void *shaking_scenery_kinds_data;
#define shaking_scenery_kinds ((const struct pattern_start *)shaking_scenery_kinds_data)
/* the four animations of a shake, played one after another, by the scenery's state */
extern const void *shaking_scenery_animation_runs_data;
#define shaking_scenery_animation_runs ((const struct shaking_scenery_animation_run *)(shaking_scenery_animation_runs_data))
/* each animal that runs across a stage: its kind, animation, attributes and whether it is quiet, by its spawn's
   state */
extern const void *running_animals_data;
#define running_animals ((const struct running_animal *)(running_animals_data))
/* how long each animal stops and whether it flies at full speed when thrown, by its spawn's state */
extern const void *running_animal_timings_data;
#define running_animal_timings ((const struct running_animal_timing *)(running_animal_timings_data))
/* each obstacle thrown into Dreamland: its animation, the frames before it is thrown in and its x, by its spawn's
   state */
extern const void *dreamland_obstacle_drops_data;
#define dreamland_obstacle_drops ((const struct obstacle_drop *)(dreamland_obstacle_drops_data))
/* x speed, animation and sprite attributes of each scenery that moves across and comes round again, by its spawn's
   state */
extern const void *looping_scenery_moves_data;
#define looping_scenery_moves ((const struct looping_scenery_move *)(looping_scenery_moves_data))
/* stage 1's bystanders, by the spawn's state: kind, which way they face and their animations */
extern const void *bystanders_data;
#define bystanders ((const struct bystander *)bystanders_data)
/* where and when a fireman goon starts, by its spawn's state: screen x, frames before it walks out, its throw count
   (below difficulty 3 every fourth is skipped) */
extern const void *fireman_goon_starts_data;
#define fireman_goon_starts ((const struct fireman_goon_start *)(fireman_goon_starts_data))
/* the animation and attributes of a clown on a ball that starts posed, by its spawn's state less its top bit */
extern const void *clown_on_ball_poses_data;
#define clown_on_ball_poses ((const struct clown_pose *)(clown_on_ball_poses_data))
/* how a bluebird comes in, by its spawn's state: speeds, screen x and frames until it stops moving across */
extern const void *bluebird_entries_data;
#define bluebird_entries ((const struct bluebird_entry *)(bluebird_entries_data))
/* how a bluebird hidden in the shaking scenery is thrown out, by its number: speeds and the x the scenery passes for
   it to leave its perch */
extern const void *bluebird_launches_data;
#define bluebird_launches ((const struct bluebird_launch *)(bluebird_launches_data))
/* the stage 1 figures that strike poses, by their spawn's state: the figure's kind, attributes and four animations */
extern const void *random_pose_figures_data;
#define random_pose_figures ((const struct random_pose_figure *)random_pose_figures_data)
/* wait and walk of each wandering zombie, by the parameter's low 6 bits */
extern const void *wandering_zombie_moves_data;
#define wandering_zombie_moves ((const struct timed_move *)(wandering_zombie_moves_data))
/* how each zombie that comes out behaves, by the parameter's low 7 bits */
extern const void *zombie_behaviours_data;
#define zombie_behaviours ((const struct behaviour_choice *)zombie_behaviours_data)
/* where and how each ghost on a rope drops, by the parameter */
extern const void *ghost_on_rope_drop_starts_data;
#define ghost_on_rope_drop_starts ((const struct drop_start *)(ghost_on_rope_drop_starts_data))
/* when and how each rising zombie shows up, by the parameter's low 6 bits */
extern const void *rising_zombie_appearances_data;
#define rising_zombie_appearances ((const struct appearance *)(rising_zombie_appearances_data))
/* where and when each grabbing zombie comes out, by the parameter */
extern const void *grabbing_zombie_entrances_data;
#define grabbing_zombie_entrances ((const struct timed_spot *)(grabbing_zombie_entrances_data))
/* how each gorilla comes in, by the parameter */
extern const void *gorilla_entrances_data;
#define gorilla_entrances ((const struct gorilla_entrance *)(gorilla_entrances_data))
/* what each knight is and how it comes in, by the parameter's low 7 bits */
extern const void *knight_entrances_data;
#define knight_entrances ((const struct knight_entrance *)(knight_entrances_data))
/* the way in of a knight and its landing, by the parameter's low 7 bits */
extern const void *knight_entrance_styles_data;
#define knight_entrance_styles ((const struct knight_entrance_style *)(knight_entrance_styles_data))
/* x and y speeds of a flying cloud devil by its heading, 16 directions */
extern const void *cloud_devil_slow_velocities_data;
#define cloud_devil_slow_velocities ((const struct velocity *)(cloud_devil_slow_velocities_data))
/* x and y speeds a cloud devil takes off with, by its heading, 16 directions */
extern const void *cloud_devil_fast_velocities_data;
#define cloud_devil_fast_velocities ((const struct velocity *)(cloud_devil_fast_velocities_data))
/* the sprite attributes and animation of each belly dancer who watches, by the spawn's state */
extern const void *belly_dancer_poses_data;
#define belly_dancer_poses ((const struct pose *)(belly_dancer_poses_data))
/* how each piece of the burst robot flies off, by its parameter */
extern const void *robot_pieces_data;
#define robot_pieces ((const struct robot_piece *)(robot_pieces_data))
/* the eight pieces the beaten robot bursts into, as objects to put in */
extern const void *robot_piece_children_data;
#define robot_piece_children ((const struct child_object *)(robot_piece_children_data))
/* the parts of the goon lift of stage 7: the lift's state each waits for, frames of delay and height */
extern const void *goon_lift_part_starts_data;
#define goon_lift_part_starts ((const struct goon_lift_part_start *)(goon_lift_part_starts_data))
/* wait and way in of each walking donut, by the parameter's low 7 bits */
extern const void *walking_donut_entrances_data;
#define walking_donut_entrances ((const struct timed_step *)(walking_donut_entrances_data))
/* x and y speeds of the flying saxophone by its heading, 16 directions */
extern const void *flying_saxophone_velocities_data;
#define flying_saxophone_velocities ((const struct velocity *)(flying_saxophone_velocities_data))
/* the four starts a spat ball takes at random: its speed across and the frames before it turns toward its player */
extern const void *dreamland_boss_launches_data;
#define dreamland_boss_launches ((const struct launch *)(dreamland_boss_launches_data))
/* the looks of the chain's pieces, by each piece's number: its animation and how far its hit box is in depth */
extern const void *dreamland_boss_chain_links_data;
#define dreamland_boss_chain_links ((const struct chain_link *)(dreamland_boss_chain_links_data))
/* the lashes of the chain's head, by number: each its path, the wait before it can hit and how long it can */
extern const void *dreamland_boss_lash_paths_data;
#define dreamland_boss_lash_paths ((const struct path_start *)dreamland_boss_lash_paths_data)
/* the openings of the glass doors, by the spawn's state: screen x and which of door_glass_enemy_lists comes out */
extern const void *door_glass_openings_data;
#define door_glass_openings ((const struct door_opening *)(door_glass_openings_data))
/* the openings of the shop doors, by the spawn's state: screen x, frames before the door opens and enemy list */
extern const void *door_shop_openings_data;
#define door_shop_openings ((const struct door_opening *)(door_shop_openings_data))
/* the openings of the street doors, by the spawn's state: screen x and which of door_street_enemy_lists comes out */
extern const void *door_street_openings_data;
#define door_street_openings ((const struct door_opening *)(door_street_openings_data))
/* the moves the players' combos are made of */
extern const void *player_combo_moves_data;
#define player_combo_moves ((const struct player_move *)(player_combo_moves_data))
/* what two players that team up become, by their characters: one's times 4 plus the other's, less 1 */
extern const void *team_moves_data;
#define team_moves ((const struct team_move *)(team_moves_data))
/* x and y speeds of a walking player by the joystick's four direction bits */
extern const void *player_walk_velocities_data;
#define player_walk_velocities ((const struct velocity *)(player_walk_velocities_data))
/* half width and x offset of the player's box in each attack on the floor, by the state and the character */
extern const void *player_attack_boxes_data;
#define player_attack_boxes ((const struct attack_box *)(player_attack_boxes_data))
/* by the state of stage 8's first boss, the frames it lasts and the animation it starts with */
extern const void *stage_8_boss_state_starts_data;
#define stage_8_boss_state_starts ((const struct state_start *)(stage_8_boss_state_starts_data))
/* what the robot and the wall it breaks put in, by number: pieces, shots, bombs, the held part and Mr. Burns */
extern const void *burns_robot_part_records_data;
#define burns_robot_part_records ((const struct part *)(burns_robot_part_records_data))
/* the eight pieces of the line the charge of stage 4's boss puts in, in order */
extern const void *football_player_line_pieces_data;
#define football_player_line_pieces ((const struct line_piece *)(football_player_line_pieces_data))
/* where each of the 11 parts of the bear's cage stands, in the order they are put in */
extern const void *bear_part_offsets_data;
#define bear_part_offsets ((const struct cage_part_offset *)bear_part_offsets_data)
/* how each part of the cage flies off, by the part's number */
extern const void *bear_part_flights_data;
#define bear_part_flights ((const struct part_flight *)(bear_part_flights_data))
/* the frames of waiting and the animation each phase of Marge's cloud starts with, by the phase's number */
extern const void *marge_cloud_state_starts_data;
#define marge_cloud_state_starts ((const struct state_start *)(marge_cloud_state_starts_data))
/* the two tiles of a health gauge's tile, by the steps full in it, 1 to 8 */
extern const void *gauge_step_tiles_data;
#define gauge_step_tiles ((const struct gauge_step *)(gauge_step_tiles_data))
/* column of each player's quarter of the top line and its colour, by player */
extern const void *gauge_player_columns_data;
#define gauge_player_columns ((const struct gauge_column *)(gauge_player_columns_data))
/* the two-tile-high digits by digit; the eleventh is the blank of a leading zero */
extern const void *big_digits_data;
#define big_digits ((const struct big_digit *)(big_digits_data))
/* the eight palettes test_menu_open loads for the test mode */
extern const void *test_mode_palettes_data;
#define test_mode_palettes ((const struct test_palette *)(test_mode_palettes_data))
/* the four players' areas of the screen of the start of a game and their colours */
extern const void *portrait_areas_data;
#define portrait_areas ((const struct portrait_area *)(portrait_areas_data))
/* what a score job adds to a player's score, by its argument: add_score */
extern const void *score_additions_data;
#define score_additions ((const struct score_addition *)(score_additions_data))
/* the sprite of each kind of shadow, by the object's shadow_player: write_shadow_sprite */
extern const void *shadow_sprites_data;
#define shadow_sprites ((const struct shadow_sprite *)(shadow_sprites_data))
/* the animations of each kind of object below 128, by kind: draw_object */
extern const void *animation_sets_data;
#define animation_sets ((const struct animation_frame ***)animation_sets_data)
/* the animations of the kinds of object from 128 on, by the kind less 128 */
extern const void *animation_sets_high_data;
#define animation_sets_high ((const struct animation_frame ***)animation_sets_high_data)
/* the runs of colours a palette fade works through, one a frame, in turn: palette_job_fade */
extern const void *fade_ranges_data;
#define fade_ranges ((const struct fade_range *)(fade_ranges_data))
/* the four runs of palettes the palette clear job zeroes, one for each bit of its request */
extern const void *palette_clears_data;
#define palette_clears ((const struct palette_clear *)(palette_clears_data))
/* moves and attacks of a plain goon */
extern const void *goon_behaviour_data;
#define goon_behaviour ((const struct enemy_behaviour *)goon_behaviour_data)
/* what a plain goon is set up with: kind, animation, hit box, health and points */
extern const void *goon_setup_data;
#define goon_setup ((const struct object_setup *)(goon_setup_data))

/* one of the 192 rows of 2 lines of y that sprites are ordered by: sort_objects_by_depth */
struct depth_row
{
	struct object *first;  /* the first object on that row, the next ones by its draw_next; NULL when empty */
};

/* what the name entry keeps of each player while they type: name_entry_records */
struct name_entry_slot
{
	uint8_t place;                 /* their place in the high score table, 0 to 9; 255 if they did not get in or have
	                                  typed all three */
	int8_t initial;                /* which of the three initials they are choosing, 0 to 2 */
};

/* a player's initials in the name entry */
struct name_initials
{
	uint8_t initials[3];  /* three letters, characters of the sprite font: from the at sign (64) to 98, A is 65 */
};

/* one place of the ordering of the four players by score: name_entry_ranking */
struct name_entry_rank
{
	uint8_t player;  /* which player, 0 to 3 */
	int8_t place;    /* their place in the high score table, 0 to 9, or -1 if they did not get in */
};

/* one of 64 jobs that change the palettes over the frames: run_palette_jobs */
struct palette_job
{
	uint8_t kind;  /* what it does (PALETTE_JOB_...): load sets, effect, background colour, darken, brighten, white
	                  flash, clear; 0 free */
	/* what a kind of object has of its own; a place several of them use is the same in all */
	union
	{
		/* what a background colour job keeps. pad_: bytes of the slot a background colour job does not use */
		struct
		{
			uint8_t pad_1[7];
			uint16_t colour;  /* the colour to set as the background */
		} background;
		/* what a clear job keeps */
		struct
		{
			uint8_t ranges;  /* a bit for each of the four palette_clears to zero */
		} clearing;
		/* what a palette effect job keeps. pad_: bytes of the slot an effect job does not use */
		struct
		{
			uint8_t direction;                       /* 0 runs the script forward, 1 backward */
			uint8_t pad_1[2];
			uint8_t frames_waited;                   /* frames counted since its last step */
			uint8_t delay;                           /* frames it waits between steps */
			uint8_t extra_colours;                   /* colours each step sets, less one */
			uint8_t repeats;                         /* times the repeat command it is on has gone back */
			uint16_t pad_2[3];
			const struct palette_effect_step *step;  /* the next step of its script */
		} effect;
		/* what a fade job keeps. pad_: bytes of the slot a fade job does not use */
		struct
		{
			uint8_t pad_1[6];
			uint8_t range;         /* which of fade_ranges this frame works on; at 16 it starts again */
			uint16_t ranges;       /* a bit for each of fade_ranges it works on */
			uint16_t frames_left;  /* frames of fading left; at 0 a darkening job ends */
			uint16_t ranges_left;  /* the bits of ranges not done yet in this round, the next in bit 0 */
		} fade;
		/* what a white flash job keeps */
		struct
		{
			uint8_t frames_left;              /* frames of flashing left */
			uint8_t background_sprites_text;  /* what set_screen_colours takes for the background, the sprites and
			                                     the text on a flashing frame */
			uint8_t layers_a_b;               /* what set_screen_colours takes for layers A and B on a flashing frame */
		} flash;
		/* what a load of palette sets keeps */
		struct
		{
			uint8_t loads;  /* a bit for each of the set's four loads to do */
			uint8_t set;    /* the palette set, from 128 on in palette_sets_high */
		} sets;
	};
};

/* one coin slot: its coins, its coinage and its pulses to the coin counter */
struct coin_slot
{
	uint16_t own_credits;       /* credits of this slot alone, with separate coin slots, until turned into lives */
	uint8_t coins;              /* coins put in toward the next credit */
	uint8_t counter_pulses;     /* pulses still owed to the coin counter */
	uint8_t counter_time;       /* frames of the counter's pulse under way, from 8 */
	uint8_t coins_per_credit;   /* coins a credit takes, from the coinage setting */
	uint8_t credits_per_coins;  /* credits those coins give, from the coinage setting */
	uint8_t credit_given;       /* nonzero once the slot gave its first credit, which can ask extra coins; cleared at
	                               game over */
};

/* one player's stick and buttons, a bit for each */
struct player_input
{
	uint8_t now;      /* what is held down this frame */
	uint8_t last;     /* what was held down the frame before */
	uint8_t pressed;  /* what has just been pressed: down now and not before */
	uint8_t held;     /* what has been down for the last two frames */
};

/* one command waiting in the sound queue */
struct queued_sound
{
	uint16_t command;  /* the sound command to send; FFFF is none */
};

/* one job waiting in the main loop's queue */
struct queued_job
{
	int8_t kind;       /* which job (JOB_...); -1 for an empty entry */
	uint8_t argument;  /* its argument: which layers, which text, which colour or which score addition */
};

/* one line of the high score table */
/* what each player has through a play: player_variables */
struct player_values
{
	uint16_t lives;        /* how many lives they have left */
	uint8_t kept_life;     /* their health as last saved while they played, given back when they are brought back
	                          after a scripted scene (any other way in gives 40, full health) */
	uint8_t entry_status;  /* 0 to bring them into the stage, 1 once in, 2 once the blinking in which nothing hits
	                          them is over; only 0 is ever tested */
	uint16_t score;        /* their score, up to 9999 */
	int8_t grab_hints;     /* how many times a grab has given them its hint, up to 5 */
	uint8_t state;         /* where they are (PLAYER_...): out, joining, playing, counting down to continue, game
	                          over, joining again */
};

/* the counts of one player that its gauge shows and runs by */
struct player_counters
{
	uint8_t seconds;           /* seconds left of its countdown to continue */
	uint8_t game_over_frames;  /* frames gone of its game over, which its gauge shows until they are 192 */
	uint8_t frames;            /* frames gone of the countdown's present second */
	uint8_t gauge_step;        /* the step of the health gauge now drawn, which moves toward the player's health */
	uint8_t gauge_delay;       /* frames before the gauge moves another step, 2 each time */
};

/* one thing in play (player, enemy, boss, prop, shot or effect): how it looks, where it is and what it is doing.
   pad_: bytes with no name for all objects: each family keeps its own things there, under the names of its view */
struct object
{
	/* what it is, where it is and how it looks */
	uint8_t flags;
	int8_t type;                   /* which routine runs it, a number of the list of objects it is in */
	uint8_t state;                 /* the step of its routine; in many enemies and obstacles it also says when they
	                                  are beaten or hurt */
	uint8_t kind;                  /* which character or thing it is, that picks its set of animations; the family's
	                                  four are the lowest numbers */
	uint8_t animation;             /* which animation of its kind's set it shows; bit 7 set starts it again from its
	                                  first frame */
	uint8_t animation_flags;       /* bits: ANIMATION_ENDED, ANIMATION_MARK on its marked frame, ANIMATION_HELD held
	                                  on its frame, ANIMATION_DRAW_NOW its picture is to be drawn again */
	uint8_t frame;                 /* the frame of the animation it is on */
	uint8_t frame_time;            /* frames left on this frame of the animation before the next one */
	uint8_t attributes;            /* how it is drawn: its colour in OBJECT_COLOUR, its priority in OBJECT_PRIORITY,
	                                  OBJECT_FACES_LEFT facing left, OBJECT_OWN_COLOUR its own colour */
	uint8_t zoom_x;                /* its zoom along the screen: 64 its own size, 128 half of it, 32 twice; used when
	                                  its flags say it is zoomed */
	uint8_t zoom_y;                /* its zoom up and down: 64 its own size, 128 half of it, 32 twice; used when its
	                                  flags say it is zoomed */
	uint16_t x;                    /* where it is along the screen, in pixels: 64 is the left edge of the screen and
	                                  383 the right one */
	uint8_t x_fraction;            /* the part of x below a pixel, in 1/256 */
	int16_t x_speed;               /* what x gains each frame, in 1/256 of a pixel */
	int16_t y;                     /* where it stands in depth, in pixels up the screen: more is farther toward the
	                                  back */
	uint8_t y_fraction;            /* the part of y below a pixel, in 1/256 */
	int16_t y_speed;               /* what y gains each frame, in 1/256 of a pixel */
	int16_t z;                     /* its height, in pixels; on the ground it is that of the floor under it */
	uint8_t z_fraction;            /* the part of z below a pixel, in 1/256 */
	int16_t z_speed;               /* what z gains each frame, in 1/256 of a pixel: positive going up */
	uint8_t vitality;              /* its life left; an enemy or a player at 0 is defeated */
	struct sprite_entry *sprites;  /* the entries of the sprite list that draw it */
	uint8_t shadow_player;         /* bits: SHADOW which of the three shadow_sprites is the shadow it casts;
	                                  OF_PLAYER the player it is or scores for, OF_NO_PLAYER scoring for no one */
	int16_t floor_z;               /* height of the floor under it, in pixels, 8 for each level of the floor map */
	struct object *draw_next;      /* the next object of its row of the screen to draw, while the sprites are put in
	                                  order; NULL ends */
	/* what it does: a player who comes in starts with all this, and what is of its kind, at 0 */
	uint8_t damage;
	uint8_t attack;                /* what kind of hit its box deals, a number of the hits; a negative one only
	                                  touches */
	uint8_t hit;                   /* the kind of hit it took, that its reaction goes by */
	uint8_t box_width;             /* half the width of its hit box, in pixels */
	uint8_t box_depth;             /* half the depth of its hit box, in pixels */
	uint8_t box_height;            /* half the height of its hit box, in pixels */
	int8_t box_dx;                 /* where the middle of its hit box is along the screen from x, in pixels, to the
	                                  other side when it faces left */
	int8_t box_dy;                 /* where the middle of its hit box is in depth from y, in pixels */
	uint8_t box_dz;                /* how high the middle of its hit box is above z, in pixels */
	struct object *hit_by;         /* the object whose hit box last touched its own */
	uint8_t points;                /* bits 0-3 which score it is worth, POINTS_PLAYER the player who gets it,
	                                  POINTS_FOR_NO_ONE nobody does, POINTS_DUE it is to be given */
	uint8_t entrance_pending;      /* nonzero while it is still coming in: it is not counted yet among the enemies
	                                  that have entered */
	/* what it is hit by: one a story takes or hands back starts with this, and what is of its kind, at 0 */
	const struct hit_box *hit_box;
	/* what a kind of object has of its own; a place several of them use is the same in all */
	union
	{
		struct
		{
			uint8_t pad_1[1];
			uint8_t action;                           /* what an enemy is doing in its state, an attack, a move or a
			                                             reaction, by number; others keep their own step here */
			uint8_t action_step;                      /* how far into that action it is, from 0 */
			uint8_t pad_2[7];
			uint8_t parameter;                        /* the variant its spawn asked for; in a thinking enemy 1 while
			                                             it holds a side of its target, 2 while both are taken */
			uint8_t blocked;                          /* what stopped its walk: BLOCKED_BY_WALL a step, gap or wall,
			                                             bits 0-1 its side, 4 a step down; BLOCKED_BY_FLOOR its
			                                             target is on another floor or it met the step twice;
			                                             BLOCKED_BEFORE it has met it already, BLOCKED_IN_AIR off the
			                                             ground, BLOCKED_EVERYWHERE no floor ahead */
			uint8_t pad_3[1];
			uint8_t hit_from_behind;                  /* 40 when the hit it took came from behind and pushes it
			                                             forward, 0 when it came from the front */
			uint8_t pad_4[3];
			uint8_t target_direction;                 /* direction from it to its target in eighths of a turn of 256;
			                                             bits 6-7 the quarter, by which side the target is on */
			uint8_t pad_5[6];
			uint8_t retarget_time;                    /* frames before an enemy looks for its target again, 16 each
			                                             time; some bosses count repeats in it, a walk-in goon keeps
			                                             its way in bit 7 */
			uint8_t timer;                            /* frames left of what it is doing */
			uint8_t pad_6[1];
			uint8_t carried;                          /* nonzero while somebody carries it */
			uint8_t pad_7[6];
			int8_t enemy_class;                       /* 1 goon, 2 fat goon, 0 another enemy, -1 one that is not
			                                             counted among the enemies on the stage */
			uint8_t pad_8[3];
			uint8_t floor_cell;                       /* the cell of the floor map under it: bits 0-3 the floor's
			                                             level, 0x30 the sprites' priority there, 0x80 no floor */
			uint8_t next_floor_cell;                  /* the cell of the floor map its speeds take it to, that says
			                                             whether it can walk on */
			uint8_t pad_9[12];
			uint16_t pad_10[4];
			uint16_t target_dx;                       /* how far its target is along the screen, in pixels */
			uint16_t pad_11[1];
			uint16_t target_dy;                       /* how far its target is in depth, in pixels */
			uint16_t pad_12[24];
			void *pad_13[3];
			const struct enemy_behaviour *behaviour;  /* how it fights: the attacks and the moves it picks from, by
			                                             chance and by range */
			void *pad_14[11];
			struct object *target;                    /* the player it goes after */
			void *pad_15[4];
			struct object *parent;                    /* the object that put it in play; on a thing a player has
			                                             picked up it is that player, and on the drink vendor the one
			                                             it has let out */
		};
		/* what the attract keeps in the object of a profile's picture while Marge's and Maggie's profiles show.
		   pad_: bytes of the object the profile's picture does not use for this */
		struct
		{
			uint8_t pad_1[52];
			uint16_t pad_2[31];
			void *pad_3[1];
			struct palette_job *palette_effect_job;  /* the palette job running their profiles' effect, freed as they
			                                            end */
		} attract_marge_profile;
		/* what the attract keeps in the object of a profile's picture while it moves */
		struct
		{
			uint8_t move_step;    /* which step of its move it is on (ATTRACT_PROFILE_MOVE_...): out, stop, pause,
			                         back, stop, done */
			uint8_t move_frames;  /* frames left of the step it is on; 96 as the picture is put in */
		} attract_profile;
		/* what Barney standing by keeps. pad_: the bytes of the object that this view does not name */
		struct
		{
			uint8_t pad_1[26];
			uint8_t pose;  /* counts up every 128 frames; its low two bits pick the animation from barney_animations */
		} barney_bystander;
		/* what stage 5's boss, the bear, keeps while it breaks out, walks, swipes and charges. pad_: bytes between
		   the members the bear keeps, that this view does not name */
		struct
		{
			uint8_t pad_1[8];
			uint8_t phase;                /* what it does, one of BEAR_ */
			uint8_t wait;                 /* frames left of its present step, or in a knock-down the landings left */
			uint8_t pad_2[7];
			uint8_t taunted;              /* counted up as it roars at a player who is down, so as not to roar again;
			                                 cleared as it moves */
			uint8_t pad_3[6];
			uint8_t charge_timer;         /* frames since its last charge, up to 255: it charges at 150 less 16 for
			                                 each player */
			uint8_t pad_4[4];
			uint8_t bounces;              /* knock-downs counted; every fourth, it takes longer to get up */
			uint8_t pad_5[8];
			uint8_t flinch_health;        /* its health when it was last knocked away: more than 12 lower knocks it
			                                 away again */
			uint8_t attack_health;        /* its health at its last quick swipe: with more than 16 lost since, the
			                                 next comes at once */
			uint8_t pad_6[12];
			uint16_t pad_7[31];
			void *pad_8[12];
			struct object *chase_target;  /* the player it walks at */
		} bear;
		/* what a boulder brought down by the bear's steps keeps. pad_: bytes before the boulder's mark, where it
		   keeps nothing */
		struct
		{
			uint8_t pad_1[8];
			uint8_t landed;  /* set once it has come to rest, after which it goes when its animation ends */
		} bear_boulder;
		/* what a part of the bear's cage keeps. pad_: bytes between the members a part of the cage keeps, that this
		   view does not name */
		struct
		{
			uint8_t pad_1[7];
			uint8_t number;       /* its place among the 11 parts, which says where it stands and how it flies off */
			uint8_t phase;        /* 0 while it stands in the cage, 2 once it flies off */
			uint8_t pad_2[43];
			uint16_t pad_3[30];
			int16_t rest_height;  /* the height it stands at in the cage, about which it shakes as the bear stirs */
		} bear_part;
		/* what Bleeding Gums Murphy keeps. pad_: the bytes of the object that this view does not name */
		struct
		{
			uint8_t pad_1[26];
			uint8_t hits_left;  /* hits left that it reacts to, 3 at the start; after the third it stays as it is */
		} bleeding_gums_murphy;
		/* what a bluebird keeps. pad_: the bytes of the object that this view does not name */
		struct
		{
			uint8_t pad_1[52];
			uint16_t pad_2[19];
			uint16_t parent_x;  /* screen x the scenery has to come left of for the perched bird to jump off */
		} bluebird;
		/* what a player's balloon keeps in bonus 1. pad_: bytes between the members a balloon keeps, that this view
		   does not name */
		struct
		{
			uint8_t pad_1[12];
			uint8_t growing;             /* frames left of swelling after a press, 16 each */
			uint8_t pad_2[14];
			uint8_t lift_time;           /* frames left of lifting off before the player rises with it, 32 */
			uint8_t in_game;             /* 1 if its player is in the game, 0 if the balloon is blown by itself */
			uint8_t too_small;           /* set as the contest ends if its size is 352 or less: it is blown on by
			                                itself until it is more */
			uint8_t lie_time;            /* frames left the fallen player lies, 96 */
			uint8_t pad_3[1];
			uint8_t press_wait;          /* frames before an absent player's balloon gets its next press */
			uint8_t pad_4[1];
			uint8_t press_rate;          /* frames between the presses of an absent player's balloon */
			uint8_t flight;              /* what becomes of it after the contest: BONUS_1_FLY or BONUS_1_POPPED */
			uint8_t flight_step;         /* the step of its flight or of its fall once popped */
			uint8_t pad_5[15];
			uint16_t pad_6[1];
			uint16_t width_zoom;         /* its zoom across with 8 more bits, from 64 at its biggest to 176 at its
			                                smallest */
			uint16_t pad_7[1];
			uint16_t height_zoom;        /* its zoom upward with 8 more bits, from 32 to 176, lower for a bigger one */
			uint16_t pad_8[1];
			int16_t growth;              /* how fast its zooms change this frame: positive as it swells, negative as
			                                it empties */
			uint16_t pad_9[1];
			uint16_t size;               /* how big it is, 160 at its smallest to 416 when full: 512 less its two
			                                zooms */
			uint16_t pad_10[23];
			void *pad_11[11];
			struct object *flyer;        /* the player who holds on to the balloon and flies with it */
			void *pad_12[1];
			struct object *middle_part;  /* the piece between the character who blows and the balloon */
			struct object *blower;       /* the character who blows the balloon up */
		} bonus_1;
		/* what a player keeps in bonus 2, yelling to fill its meter. pad_: bytes between the members of bonus 2,
		   that this view does not name */
		struct
		{
			uint8_t pad_1[10];
			uint8_t reaction;             /* what the player is doing, one of BONUS_2_ */
			uint8_t reaction_time;        /* frames left of its shake, squash, jump or bounce, 16 from the start */
			uint8_t pad_2[17];
			uint8_t quiet_frames;         /* frames without a press, up to 15, when its level drops by 176 a frame */
			uint8_t pad_3[5];
			uint8_t sign_kept_animation;  /* the animation its sign had, to put back after a reaction */
			uint8_t pad_4[1];
			uint8_t result_place;         /* its place in the results, read off its result box; the first strikes a
			                                 winning pose */
			uint8_t pad_5[14];
			uint16_t level;               /* how far its yelling has filled its meter: up 384 a press, down 8 a
			                                 frame; its high byte is its result */
		} bonus_2;
		/* what a player of a bonus keeps as its result. pad_: bytes before the result, that this view does not name */
		struct
		{
			uint8_t pad_1[52];
			uint16_t result;  /* in its high byte, the points the player got in the bonus, one more once it is placed */
		} bonus_player;
		/* what a player's spot in the bonus results keeps: its portrait first, then the sign of its place over a box
		   of text. pad_: bytes between the members of a result box, that this view does not name */
		struct
		{
			uint8_t pad_1[8];
			uint8_t counted;       /* set once its points have finished counting up, so the sound is heard once */
			uint8_t look;          /* what stands there: 0 not set yet, 1 a player who joined after the row was set
			                          up, 2 no player, 3 a player */
			uint8_t pad_2[21];
			uint8_t text_column;   /* the column of the screen's cells where the next letter goes */
			uint8_t pad_3[1];
			uint8_t text_row;      /* the row of the screen's cells where the next letter goes */
			int8_t text_wait;      /* frames before the next letter is typed, 4 each; below 0 once the text is done */
			uint8_t pad_4[2];
			uint8_t place;         /* its place in the results, 1 to 4; a player with no points is 4th */
			uint8_t points_shown;  /* the points counted up on the screen so far */
			uint8_t hop;           /* frames left of the hop of the sign as it comes in, 31 from the start */
			uint8_t no_points;     /* true if the player got no points: a smaller box, and no health as a reward */
			uint8_t pad_5[11];
			uint16_t pad_6[31];
			void *pad_7[22];
			const uint8_t *text;   /* the next letter of the box's text */
		} bonus_results;
		/* what a ball spat by stage 6's boss keeps as it flies. pad_: bytes between the members a spat ball keeps,
		   that this view does not name */
		struct
		{
			uint8_t pad_1[28];
			uint8_t heading;  /* the direction it flies in, in 256ths of a turn */
			uint8_t turn;     /* added to its direction each frame as it homes in, an eighth of the angle it had to
			                     turn */
		} boss_ball;
		/* what the door that stage 3's bosses open, and stage 8's door at its start, keeps. pad_: the bytes of the
		   object that this view does not name */
		struct
		{
			uint8_t pad_1[3];
			uint8_t open;               /* set by the boss and the story to open the door, 0 to close it */
			uint8_t pad_2[48];
			uint16_t pad_3[31];
			struct object *other_half;  /* the door's other half, which moves along with it */
		} boss_door;
		/* what a boss keeps to turn its colours as it is worn down. pad_: bytes between the members of the shading,
		   where it keeps nothing */
		struct
		{
			uint8_t pad_1[47];
			uint8_t shade_level;            /* the shade its colours have: 5 as it starts, then 4 down to 1 as its
			                                   health falls, 0 beaten */
			uint8_t pad_2[2];
			uint8_t full_vitality;          /* its health at the first call, from which the steps are counted */
			uint8_t pad_3[1];
			uint16_t pad_4[31];
			void *pad_5[26];
			struct palette_job *shade_job;  /* the palette job of its colour effect, NULL until the first call */
		} boss_shade;
		/* what the speech balloon over stage 8's first boss keeps. pad_: bytes before the balloon's count, where it
		   keeps nothing */
		struct
		{
			uint8_t pad_1[9];
			uint8_t frames_left;  /* frames left before the balloon goes, 96 from the start */
		} boss_speech_balloon;
		/* what a boulder keeps. pad_: the bytes of the object that this view does not name */
		struct
		{
			uint8_t pad_1[27];
			int8_t wait_count;  /* the spawn's state as it starts; with the top bit set it falls past the floor
			                       without bouncing, drawn further back and shrinking */
		} boulder;
		/* what the thing that bounces at the players keeps. pad_: the bytes of the object that this view does not
		   name */
		struct
		{
			uint8_t pad_1[18];
			uint8_t done;          /* set once it has bounced three times or its owner is gone; it then leaves */
			uint8_t pad_2[7];
			uint8_t bounces_left;  /* bounces left before it is done, 3 at the start */
			uint8_t pad_3[24];
			uint8_t carrier_kind;  /* kind of the player who picked it up plus 1, 0 when no one holds it; it does not
			                          move while held */
			uint16_t pad_4[31];
			void *pad_5[2];
			struct object *owner;  /* the object that put it in */
		} bouncing_prop;
		/* what a thrown thing that bounces keeps. pad_: the bytes of the object that this view does not name */
		struct
		{
			uint8_t pad_1[26];
			uint8_t flight_count;  /* bounces left as it flies, 1 as it starts */
			uint8_t pad_2[24];
			uint8_t carrier_kind;  /* kind of the player carrying it plus 1; 2, Homer, keeps it hidden while carried */
		} bouncing_throwable;
		/* what a bomb lobbed by the robot keeps. pad_: bytes before the bomb's fuse, where it keeps nothing */
		struct
		{
			uint8_t pad_1[25];
			uint8_t fuse;  /* frames left of its fuse before it blows up, 32 from its landing */
		} burns_bomb;
		/* what the robot's shape in stage 8's wall keeps. pad_: bytes before the breaking piece's link, where it
		   keeps nothing */
		struct
		{
			uint8_t pad_1[52];
			uint16_t pad_2[31];
			struct object *piece;  /* the breaking piece put over the wall, at whose frame the hole is made */
		} burns_breakout;
		/* what a piece breaking off the robot keeps. pad_: bytes before the piece's count, where it keeps nothing */
		struct
		{
			uint8_t pad_1[1];
			uint8_t blink_frames;  /* frames left of its blinking before it goes, 64 from its third landing */
		} burns_debris;
		/* what the part the robot holds out in front of itself keeps. pad_: bytes before its link to the robot,
		   where it keeps nothing */
		struct
		{
			uint8_t pad_1[52];
			uint16_t pad_2[31];
			void *pad_3[1];
			struct object *robot;  /* the robot that holds it out; the part goes when the robot no longer does */
		} burns_held_part;
		/* what the last boss's robot keeps while it walks, throws and breaks apart. pad_: bytes between the members
		   the robot keeps, where it keeps nothing */
		struct
		{
			uint8_t pad_1[1];
			uint8_t step;                  /* the step of its state */
			uint8_t wait_frames;           /* frames left before its next step; it goes on at 0 */
			uint8_t target_frames;         /* frames left before it takes the nearest player as its target again, 64
			                                  each time */
			uint8_t pad_2[3];
			uint8_t aim;                   /* direction, in 256ths of a turn, to a spot 64 pixels beside its target,
			                                  or to Maggie at the end: where it walks */
			uint8_t target_heading;        /* direction to its target, in 256ths of a turn, by which it faces left or
			                                  right */
			uint8_t health_mark;           /* its health at its last attack without a wait: with more than 12 lost
			                                  since, the next comes at once too */
			uint8_t form_base;             /* which form it is in: 0, 1, then 2 for the others, which form_extra
			                                  tells apart */
			uint8_t walk_direction;        /* direction it walks, in 256ths of a turn, turned toward its aim and back
			                                  at walls */
			uint8_t pad_3[2];
			uint8_t form_extra;            /* 0 to 2: forms past the third, one more each time it sheds pieces after
			                                  that */
			uint8_t pad_4[1];
			uint8_t attack_choice;         /* which of its form's two attacks it makes, 0 or 1 */
			uint8_t pad_5[10];
			uint8_t bombs_lobbed;          /* bombs lobbed this time; the last form lobs three */
			uint8_t pad_6[2];
			uint8_t shots_fired;           /* shots fired of this volley */
			uint8_t pad_7[4];
			uint8_t holding_part;          /* true while it holds out its part, which goes as this clears */
			uint8_t pad_8[16];
			uint16_t pad_9[16];
			int16_t lob_frames;            /* frames since it last lobbed bombs */
			uint16_t pad_10[2];
			int16_t volley_frames;         /* frames since its last volley */
			uint16_t pad_11[2];
			int16_t part_frames;           /* frames since it last held out its part */
			uint16_t pad_12[1];
			uint16_t walk_frames;          /* frames left for it to reach Maggie, after which it goes on anyway */
			uint16_t pad_13[6];
			void *pad_14[4];
			struct object *target_player;  /* the player it goes for */
			void *pad_15[10];
			struct object *maggie;         /* the object that becomes Maggie at the end */
			void *pad_16[7];
			struct object *held_part;      /* the part it is holding out */
		} burns_robot;
		/* what a shot of the robot keeps. pad_: bytes before the shot's count, where it keeps nothing */
		struct
		{
			uint8_t pad_1[2];
			uint8_t arm_frames;  /* frames before the shot can hit, 16 from the start */
		} burns_shot;
		/* what the part the robot tosses away before the fight keeps. pad_: bytes before the tossed part's count,
		   where it keeps nothing */
		struct
		{
			uint8_t pad_1[1];
			uint8_t flight_frames;  /* frames left of its flight, growing as it comes toward the front, 128 from its
			                           launch */
		} burns_tossed_part;
		/* what the buzzing thing keeps as it spirals and chases. pad_: the bytes of the object that this view does
		   not name */
		struct
		{
			uint8_t pad_1[26];
			uint8_t chases_left;  /* times left it picks a player to chase before it flies off, 4 at the start */
			uint8_t speed;        /* speed of its spiral, in 1/32 of a pixel a frame, falling as its turns get
			                         tighter */
			uint8_t direction;    /* the way it flies, 256 a full turn */
			uint8_t turn;         /* what is added to its direction in the spiral, growing each time */
		} buzzing_chaser;
		/* what a bystander keeps. pad_: the bytes of the object that this view does not name */
		struct
		{
			uint8_t pad_1[52];
			uint16_t pad_2[31];
			void *pad_3[3];
			/* its animations for waiting, being startled and fleeing */
			const struct bystander_animation_set *animations;
		} bystander;
		/* what the caged gorilla keeps. pad_: the bytes of the object that this view does not name */
		struct
		{
			uint8_t pad_1[27];
			uint8_t idle_number;     /* counts its changes of idling; the low bit picks between two animations */
			uint8_t pad_2[8];
			uint8_t not_called_yet;  /* not 0 until it has come on screen and called out, or been hit; it switches
			                            idles only after that */
		} caged_gorilla;
		/* what the doors of a car keep as they let enemies out. pad_: the bytes of the object that this view does
		   not name */
		struct
		{
			uint8_t pad_1[10];
			uint8_t spawn_list;  /* which of door_spawn_lists comes out */
			uint8_t pad_2[13];
			uint8_t spawned;     /* enemies let out; 16 frames for each before the doors close */
		} car_doors;
		/* what an obstacle of the cemetery keeps. pad_: the bytes of the object that this view does not name */
		struct
		{
			uint8_t pad_1[36];
			uint8_t holds_food;  /* not 0 when food comes out as it breaks */
		} cemetery_obstacle;
		/* what the scenery that charges in keeps of the floor it writes. pad_: the bytes of the object that this
		   view does not name */
		struct
		{
			uint8_t pad_1[4];
			uint8_t floor_start;  /* where in the floor map its cells are written, two columns left of its own */
			uint8_t pad_2[13];
			uint8_t part;         /* which of its floor shapes it writes next */
			uint8_t pad_3[2];
			uint8_t floor_row;    /* the floor row it is on */
		} charging_scenery;
		/* what a cloud devil keeps while it flies: its bob, its turning heading and how long it stays. pad_: bytes
		   between the members a cloud devil keeps, that this view does not name */
		struct
		{
			uint8_t pad_1[18];
			uint8_t bob_phase;    /* its step in its bob up and down, of 32; bits 5-7 not 0 take the table that goes
			                         up */
			uint8_t pad_2[5];
			uint8_t sweep_rate;   /* how much its heading turns each frame, in 1/256 of a 16th of a turn */
			uint8_t pad_3[2];
			uint8_t sweep_way;    /* 0 its heading turns one way, adding to it; else the other */
			uint8_t pad_4[24];
			uint16_t pad_5[4];
			uint16_t stay_time;   /* frames left before it leaves, 600 as it starts */
			uint16_t pad_6[1];
			uint16_t heading;     /* direction it flies in: 16ths of a turn in the high byte, 1/256 of one in the low */
			uint16_t pad_7[20];
			int16_t kept_height;  /* its height, kept while a hit makes it shake */
		} cloud_devil;
		/* what the clown on a ball keeps. pad_: the bytes of the object that this view does not name */
		struct
		{
			uint8_t pad_1[26];
			uint8_t hops_left;    /* hops left as it hops away, 4 at first */
			uint8_t pad_2[8];
			uint8_t vanishes;     /* 1: beaten, it blinks out rather than get up as a plain goon */
		} clown_on_ball;
		/* what the donut enemy keeps of its own. pad_: bytes before its member, that this view does not name */
		struct
		{
			uint8_t pad_1[35];
			uint8_t vanishes;  /* set to 1 as it starts: beaten, it blinks out instead of getting up as a goon */
		} donut;
		/* what a door that lets enemies out keeps. pad_: the bytes of the object that this view does not name */
		struct
		{
			uint8_t pad_1[10];
			uint8_t spawn_list;  /* which of the door's enemy lists comes out */
			uint8_t pad_2[13];
			uint8_t spawned;     /* enemies let out so far */
			uint8_t pad_3[27];
			uint16_t pad_4[19];
			uint16_t open_x;     /* screen x left of which the door opens */
		} door;
		/* what stage 6's boss keeps: its form, the step of what it does, its hits and its chain. pad_: bytes between
		   the members stage 6's boss keeps, that this view does not name */
		struct
		{
			uint8_t pad_1[11];
			uint8_t phase;                   /* its form, 1 to 4; 0 before the fight and while it changes */
			uint8_t pad_2[6];
			uint8_t side_flip;               /* 0 or 0x80, turned over at the floor's edges and as a walk starts: the
			                                    side the third form comes at its player from */
			uint8_t pad_3[7];
			uint8_t count;                   /* legs left of its chase; strength of a squeeze in its wobble; which
			                                    thing it lets out next once beaten */
			uint8_t pad_4[8];
			uint8_t keeps_acting;            /* not 0 while a hit only makes it flash, its routine going on meanwhile */
			uint8_t holder_attributes_seen;  /* how far across its player is as it leaps, in steps of 16 pixels, 0 to
			                                    15 */
			uint8_t resume_step;             /* the state it goes back to after a hit, and runs while it only flashes */
			uint8_t pad_5[4];
			uint8_t change_step;             /* the step of its change from one form to the next */
			uint8_t hit_count;               /* counted down by hits, poses and creeps: every eighth hit throws it,
			                                    and it picks what comes next */
			uint8_t bounced_across;          /* not 0 once it has turned back across at an edge of the floor, until
			                                    it is off it */
			uint8_t bounced_in_depth;        /* not 0 once it has turned back in depth at an edge of the floor, until
			                                    it is off it */
			uint8_t routine_step;            /* the step of what it does in its state */
			uint8_t flash_time;              /* frames of its flash left */
			uint8_t pad_6[4];
			uint16_t pad_7[31];
			void *pad_8[20];
			struct object *chain;            /* the object that holds its chain of balls, in the last form */
		} dreamland_boss;
		/* what a piece of the chain of balls keeps: its place, its neighbours and the offsets handed down the chain.
		   pad_: bytes between the members a piece of the chain keeps, that this view does not name */
		struct
		{
			uint8_t pad_1[12];
			uint8_t link_index;             /* its place in the chain counted from the head, which is 1: what is
			                                   drawn over what */
			uint8_t pad_2[1];
			uint8_t lead_attributes;        /* the first piece's attributes, kept there for the piece after it to
			                                   take */
			uint8_t pad_3[1];
			int8_t queued_direction;        /* the direction waiting to be its next one */
			uint8_t pad_4[1];
			int8_t direction;               /* direction to the next piece, in 256ths of a turn, 0 upward; only the
			                                   first piece places its neighbour by it */
			uint8_t pad_5[9];
			int8_t next_direction;          /* the direction it takes on the next frame */
			uint8_t next_distance;          /* pixels from the first piece to the next, as the head's path gives them */
			uint8_t pad_6[6];
			int8_t holder_attributes_seen;  /* the attributes of its holder it last saw: on a change the piece takes
			                                   the holder's turn and is drawn again */
			uint8_t pad_7[15];
			uint16_t pad_8[27];
			int16_t next_dx;                /* pixels across from it to the next piece, handed one piece down the
			                                   chain each frame */
			int16_t next_dz;                /* pixels of height from it to the next piece, handed one piece down the
			                                   chain each frame */
			uint16_t pad_9[2];
			void *pad_10[2];
			struct object *chain_base;      /* the chain's first piece, at its holder's mouth, the one the head's
			                                   path steers */
			void *pad_11[2];
			struct object *next_link;       /* the piece after it, toward the head */
			void *pad_12[1];
			struct object *previous_link;   /* the piece before it, toward the first; the holder for the first */
			void *pad_13[12];
			struct object *chain_head;      /* the chain's last piece, its head, whose flags the links take */
		} dreamland_boss_chain;
		/* what the head of the chain keeps: its path and its lashes. pad_: bytes between the members the chain's
		   head keeps, that this view does not name */
		struct
		{
			uint8_t pad_1[13];
			int8_t path_loops;             /* rounds left of the loop of its path */
			uint8_t pad_2[10];
			uint8_t lash_time;             /* frames left in which it can hit, in a lash */
			uint8_t pad_3[1];
			uint8_t path_wait;             /* frames before its path goes on, counted only while its holder's aim is
			                                  0; 4 at its start */
			uint8_t pad_4[16];
			uint8_t sound_time;            /* the frames left of a lash when its swing is heard */
			uint8_t lash_index;            /* counted down to take the next of the 8 lashes */
			uint8_t pad_5[7];
			uint16_t pad_6[31];
			void *pad_7[2];
			struct object *chain_base;     /* the chain's first piece, which it steers by its path */
			void *pad_8[3];
			const struct path_step *path;  /* the step of its path it takes next */
		} dreamland_boss_chain_head;
		/* what a thing thrown into Dreamland keeps. pad_: the bytes of the object that this view does not name */
		struct
		{
			uint8_t pad_1[12];
			uint8_t drop_animation;  /* the animation it is thrown with; landing takes the next and lying the one
			                            after */
		} dreamland_obstacle;
		/* what the drink vendor keeps. pad_: the bytes of the object that this view does not name */
		struct
		{
			uint8_t pad_1[26];
			uint8_t let_outs_left;  /* times left a hit lets someone out, 3 at the start */
			uint8_t child_out;      /* 1 while the one let out has not yet got going */
		} drink_vendor;
		/* what a fighting enemy keeps to walk at its target, take a side of it and go round what stops it. pad_:
		   bytes between the members of a fighting enemy, that this view does not name */
		struct
		{
			uint8_t pad_1[12];
			uint8_t not_behind_target;  /* 0 when it stands close behind a target that faces away, else 0x80 */
			uint8_t pad_2[1];
			uint8_t walk_quarter;       /* quarter of the direction to its target that its walk animation was picked
			                               by */
			uint8_t pad_3[1];
			uint8_t aimed_direction;    /* direction to its target that its move was aimed by; when it changes, the
			                               move aims again */
			uint8_t pad_4[1];
			uint8_t side;               /* 80 while it takes the right side of its target, 0 the left: the side it
			                               walks to and lines up on */
			uint8_t pad_5[7];
			uint8_t count;              /* tries, or turns back, left of the move it is doing */
			uint8_t way_round;          /* 0 or 0xFF, which way it goes round its target; turned over each time it is
			                               stopped */
			uint8_t pad_6[9];
			uint8_t step_level;         /* floor level of the step in its way, that it climbs or hops to */
		} enemy;
		/* what a knocked down enemy goes by while it lies and gets up. pad_: bytes between the members its hurt
		   reaction uses, that this view does not name */
		struct
		{
			uint8_t pad_1[35];
			uint8_t vanishes;         /* nonzero: defeated, it blinks out instead of getting up as a plain goon */
			uint8_t pad_2[16];
			uint16_t pad_3[26];
			uint16_t frame_sound;     /* sound played on the marked frame while it lies defeated, 0 none */
		} enemy_hurt;
		/* what an enemy keeps of its run at its target. pad_: bytes before its member, that this view does not name */
		struct
		{
			uint8_t pad_1[52];
			uint16_t pad_2[19];
			int16_t slow_down;  /* added to its x speed in the last frames of the run, against it, so that it stops */
		} enemy_rush;
		/* what an enemy keeps of its flight after a hit that sends it away. pad_: bytes before its member, that this
		   view does not name */
		struct
		{
			uint8_t pad_1[52];
			uint16_t pad_2[19];
			int16_t flight_x_speed;  /* its x speed in the flight, given back to it when a step stops it */
		} enemy_sent_flying;
		/* what an enemy keeps of its spin backwards after a hit. pad_: bytes before its member, that this view does
		   not name */
		struct
		{
			uint8_t pad_1[52];
			uint16_t pad_2[19];
			int16_t spin_x_speed;  /* its x speed as the spin started, to take it again after a wall */
		} enemy_spin;
		/* what an enemy keeps while it wanders, one stretch after another. pad_: bytes before its members, that this
		   view does not name */
		struct
		{
			uint8_t pad_1[27];
			uint8_t way_round;         /* 0 or 0xFF, which way it turns at each stretch; turned over when it is
			                              stopped */
			uint8_t wander_direction;  /* direction it walks its stretch in, of 256 in a turn */
		} enemy_wander;
		/* what the object that puts in enemies wave by wave keeps. pad_: the bytes of the object that this view does
		   not name */
		struct
		{
			uint8_t pad_1[1];
			uint8_t wave;                      /* number of the wave it is on, from 0 */
			uint8_t pad_2[8];
			uint8_t next_wave_enemies;         /* the spawn's state as it starts, the list's number; then the enemies
			                                      left at which the next wave comes */
			uint8_t pad_3[16];
			uint8_t end_enemies;               /* enemies left at which it goes away once the list has ended */
			uint8_t pad_4[24];
			uint16_t pad_5[31];
			void *pad_6[3];
			const struct timed_spawn *spawns;  /* the next enemy of its list */
		} enemy_waves;
		/* what a fat goon keeps while it grabs, slams or comes down. pad_: the bytes of the object that this view
		   does not name */
		struct
		{
			uint8_t pad_1[28];
			int8_t direction;               /* the way its body slam goes, taken from the jump's speed across */
			uint8_t pad_2[22];
			uint8_t squeeze_step;           /* 0 holding no one, 1 holding, 2 when the held player takes a blow, 3
			                                   while it squeezes again */
			uint16_t pad_3[31];
			void *pad_4[20];
			struct object *carried_object;  /* the balloon it holds as it comes down */
		} fat_goon;
		/* what a fat goon that appears later keeps. pad_: the bytes of the object that this view does not name */
		struct
		{
			uint8_t pad_1[26];
			uint8_t appear_wait;  /* frames before it appears */
			uint8_t pad_2[1];
			uint8_t direction;    /* the way it comes in */
			uint8_t speed;        /* speed it comes in at; its body slam writes over it */
		} fat_goon_delayed;
		/* what a fat goon that drops in and walks keeps. pad_: the bytes of the object that this view does not name */
		struct
		{
			uint8_t pad_1[26];
			uint8_t route_wait;   /* frames of walking before it takes the priority of the front */
			uint8_t route_floor;  /* the floor it walks on, in pixels of height */
		} fat_goon_drop;
		/* what a fat goon that waits to come in keeps. pad_: the bytes of the object that this view does not name */
		struct
		{
			uint8_t pad_1[26];
			uint8_t entrance_wait;  /* frames before it comes in */
		} fat_goon_entrance;
		/* what a fat goon that carries an obstacle to throw keeps. pad_: the bytes of the object that this view does
		   not name */
		struct
		{
			uint8_t pad_1[26];
			uint8_t carry_time;             /* the spawn's state at first, handed to the obstacle as it takes it up;
			                                   then 8, the steps of 16 frames it carries before throwing */
			uint8_t pad_2[10];
			uint8_t start_cell;             /* the floor cell it started on; it stops where the floor ahead differs */
			uint8_t pad_3[14];
			uint16_t pad_4[31];
			void *pad_5[20];
			struct object *carried_object;  /* the obstacle it carries on its head */
		} fat_goon_thrower;
		/* what a fireman goon keeps. pad_: the bytes of the object that this view does not name */
		struct
		{
			uint8_t pad_1[26];
			uint8_t throw_count;  /* under spawn level 3 counts down at each throw, and the throw that brings it to a
			                         multiple of 4 is skipped */
			uint8_t pad_2[8];
			uint8_t vanishes;     /* 1: beaten, it blinks out rather than get up as a plain goon */
			uint8_t pad_3[16];
			uint16_t pad_4[19];
			uint16_t start_x;     /* screen x of its start record; 256 or more makes it face left */
		} fireman_goon;
		/* what the scenery that blocks the floor keeps of the floor it writes. pad_: the bytes of the object that
		   this view does not name */
		struct
		{
			uint8_t pad_1[4];
			uint8_t floor_start;  /* where in the floor map its cells are written */
			uint8_t pad_2[13];
			uint8_t part;         /* which of its floor shapes it writes next */
			uint8_t pad_3[2];
			uint8_t floor_row;    /* the floor row it is on */
		} floor_blocker;
		/* what a flying saxophone keeps: its bob, its heading, its shots and when it leaves. pad_: bytes between the
		   members a flying saxophone keeps, that this view does not name */
		struct
		{
			uint8_t pad_1[18];
			uint8_t bob_phase;          /* its step in its bob up and down */
			uint8_t pad_2[5];
			uint8_t sweep_rate;         /* how much its heading turns each frame, in 1/256 of a 16th of a turn */
			uint8_t pad_3[1];
			uint8_t shots_left;         /* shots left of the throw it is at, 4 as it starts it */
			uint8_t sweep_way;          /* 0 its heading turns one way, adding to it; else the other */
			uint8_t pad_4[24];
			uint16_t pad_5[4];
			uint16_t stay_time;         /* frames left before it leaves, 1200 as it starts */
			uint16_t pad_6[1];
			uint16_t heading;           /* direction it flies in: 16ths of a turn in the high byte, 1/256 of one in
			                               the low */
			uint16_t pad_7[12];
			uint16_t descent_slowdown;  /* what its x speed loses each frame as it comes down to the height it flies
			                               at */
			uint16_t pad_8[5];
			uint8_t throw_count;        /* counts down each throw; when its two low bits are not 0 a volley, else one
			                               shot */
			uint16_t pad_9[1];
			int16_t kept_height;        /* its height, kept while a hit makes it shake */
			int16_t descent_y_speed;    /* the y speed it takes once its leap in starts to fall */
		} flying_saxophone;
		/* what food that jumps out of the scenery keeps. pad_: the bytes of the object that this view does not name */
		struct
		{
			uint8_t pad_1[26];
			uint8_t bounces_left;   /* bounces left before it comes to rest, 3 at the start */
			uint8_t pad_2[9];
			uint8_t over_floor;  /* not 0 until something in the floor's map ahead has stopped it (game_rules.object_details) */
			uint8_t pad_3[15];
			uint16_t pad_4[19];
			uint16_t gravity;       /* its gravity, taken from its speed upwards every frame; the kind of food that
			                           was shaken out sets it */
			uint16_t pad_5[11];
			void *pad_6[2];
			struct object *source;  /* the player whose hit shook it out */
		} food_jump_out;
		/* what a piece of the charge's line keeps. pad_: bytes between the members a piece keeps, where it keeps
		   nothing */
		struct
		{
			uint8_t pad_1[9];
			int8_t steps;         /* frames counted since it came in; at the fifth it puts in the next piece */
			uint8_t pad_2[19];
			uint8_t life_frames;  /* frames left before it goes, 19 from the start */
		} football_line_piece;
		/* what stage 4's boss keeps while it runs, tackles, throws and charges. pad_: bytes between the members
		   stage 4's boss keeps, where it keeps nothing */
		struct
		{
			uint8_t pad_1[8];
			uint8_t phase;                /* what it does, one of FOOTBALL_PLAYER_ */
			uint8_t wait;                 /* frames left of its present step */
			uint8_t pad_2[2];
			uint8_t direction;            /* direction it runs, in 256ths of a turn */
			int8_t turn;                  /* added to its direction each frame it runs, the sign and size of its bend */
			uint8_t pad_3[3];
			uint8_t speed;                /* its running speed, in 1/32 of a pixel a frame, drawn anew now and then */
			uint8_t wrong_way;            /* frames it has moved against the way it faces; at 16 it turns round */
			uint8_t pad_4[7];
			uint8_t runs_to_rest;         /* counted down as it stands or runs; at 0 it rests, and again every 256
			                                 after */
			uint8_t pad_5[1];
			uint8_t hurt_pose;            /* not 0 until its health falls under 96, when it may strike its pose, once */
			uint8_t charge_wait;          /* frames of standing and running left before it charges */
			uint8_t pad_6[2];
			uint8_t throw_wait;           /* frames of running left before it throws a football */
			uint8_t pad_7[4];
			uint8_t flinch_health;        /* its health when a blow last knocked it back: one more than 8 lower
			                                 knocks it back again */
			uint8_t attack_health;        /* its health at its last quick tackle: with 12 or more lost since, the
			                                 next comes at once */
			uint8_t pad_8[13];
			uint16_t pad_9[31];
			void *pad_10[12];
			struct object *chase_target;  /* the player it runs at */
		} football_player;
		/* what the football stage 4's boss throws keeps. pad_: bytes before the football's count, where it keeps
		   nothing */
		struct
		{
			uint8_t pad_1[29];
			uint8_t flight_frames;  /* frames left before the football goes, 21 from its throw */
		} football_thrown;
		/* what a ghost on a rope keeps to drop again and again about one place. pad_: bytes between the members a
		   ghost on a rope keeps, that this view does not name */
		struct
		{
			uint8_t pad_1[52];
			uint16_t pad_2[2];
			uint16_t stage_x;       /* where it was put in along the stage, in pixels: its x plus the scroll */
			uint16_t pad_3[16];
			int16_t drop_x_offset;  /* how far from there it drops, in pixels, to the other side each time */
		} ghost_on_rope;
		/* what the girl with food keeps. pad_: the bytes of the object that this view does not name */
		struct
		{
			uint8_t pad_1[27];
			uint8_t drop_asked;  /* false at the start and set by a player's touch; only then does the girl drop the
			                        food and walk off */
		} girl_with_food;
		/* what a goon keeps of its entrance and of its hold on a player. pad_: bytes between the members a goon
		   keeps, that this view does not name */
		struct
		{
			uint8_t pad_1[12];
			int8_t not_behind_target;  /* 0 when close behind a target that faces away, and it grabs; else 0x80, and
			                              it strikes quickly instead */
			uint8_t pad_2[13];
			uint8_t entrance_wait;     /* frames left before it comes in, or goes on with its entrance */
			uint8_t pad_3[24];
			uint8_t squeeze_step;      /* 1 while it holds a player, 2 when the held player takes a blow, 3 while it
			                              plays the squeeze; 0 free */
			uint16_t pad_4[19];
			uint16_t trigger_x;        /* screen x the scroll has to bring it left of before it comes in, in pixels */
		} goon;
		/* what a goon that comes in after a wait keeps of its entrance. pad_: bytes between the members it keeps,
		   that this view does not name */
		struct
		{
			uint8_t pad_1[26];
			uint8_t entrance_wait;  /* frames left before it comes in */
			uint8_t pad_2[1];
			uint8_t direction;      /* direction it comes in by, of 256 in a turn */
			uint8_t speed;          /* speed it comes in at, in 1/32 of a pixel a frame */
		} goon_delayed;
		/* what a goon that floats down under a balloon keeps of its entrance. pad_: bytes before its member, that
		   this view does not name */
		struct
		{
			uint8_t pad_1[52];
			uint16_t pad_2[31];
			void *pad_3[20];
			struct object *balloon;  /* the balloon it hangs from, told to go as the goon lands */
		} goon_descent;
		/* what a thrown hat keeps. pad_: the bytes of the object that this view does not name */
		struct
		{
			uint8_t pad_1[11];
			uint8_t flight;  /* 32 while the hat flies; 0 once its thrower reacts, which ends the flight */
		} goon_hat;
		/* what a part of the goon lift keeps. pad_: the bytes of the object that this view does not name */
		struct
		{
			uint8_t pad_1[26];
			uint8_t wait;       /* frames from the part's first change of look to its next one */
			uint8_t lift_step;  /* the lift's state at which the part starts to change */
		} goon_lift_part;
		/* what a gorilla keeps of its entrance and its end. pad_: bytes between the members a gorilla keeps, that
		   this view does not name */
		struct
		{
			uint8_t pad_1[35];
			uint8_t vanishes;     /* set to 1 as it starts: beaten, it blinks out instead of getting up as a goon */
			uint8_t pad_2[16];
			uint16_t pad_3[19];
			uint16_t entrance_x;  /* screen x the scroll has to bring it left of before it comes in, in pixels */
		} gorilla;
		/* what a player's routines see and set in whoever holds them: a goon, a fat goon or a zombie. pad_: bytes
		   before its member, that belong to the holder's own view */
		struct
		{
			uint8_t pad_1[51];
			uint8_t squeeze_step;  /* 1 as it gets hold of a player, 2 when the held player takes a blow, 0 when the
			                          player gets free or is beaten */
		} grabber;
		/* what a grabbing zombie keeps of its end. pad_: bytes between the members a grabbing zombie keeps, that
		   this view does not name */
		struct
		{
			uint8_t pad_1[35];
			uint8_t vanishes;      /* set to 1 as it starts: beaten, it blinks out instead of getting up as a goon */
			uint8_t pad_2[16];
			uint16_t pad_3[26];
			uint16_t frame_sound;  /* sound played on the marked frame while it lies defeated */
		} grabbing_zombie;
		/* what a hat goon that jumps in keeps of its entrance. pad_: bytes between the members it keeps, that this
		   view does not name */
		struct
		{
			uint8_t pad_1[26];
			uint8_t entrance_wait;  /* frames left before it comes in */
			uint8_t pad_2[25];
			uint16_t pad_3[19];
			uint16_t trigger_x;     /* screen x the scroll has to bring it left of before it comes in, in pixels */
		} hat_goon;
		/* what a hat goon keeps while its hat flies. pad_: bytes before its member, that this view does not name */
		struct
		{
			uint8_t pad_1[52];
			uint16_t pad_2[31];
			void *pad_3[20];
			struct object *hat;  /* the hat it threw: it catches it 48 frames on, and is done once the hat is gone */
		} hat_goon_throw;
		/* what a hat goon that waits for the players keeps of its entrance. pad_: bytes between the members it
		   keeps, that this view does not name */
		struct
		{
			uint8_t pad_1[27];
			uint8_t start_flags;  /* bits of its start: 0x80 shown at once, 1 no pose before it goes */
			uint8_t pad_2[24];
			uint16_t pad_3[19];
			uint16_t trigger_x;   /* screen x the scroll has to bring it left of before it goes on, in pixels */
		} hat_goon_waiting;
		/* what an item that the stages hide keeps (game_rules.hidden_items). pad_: the bytes of the object that this view does not name */
		struct
		{
			uint8_t pad_1[27];
			uint8_t out_of_sight;  /* not 0 for one that is not seen: it shows a hit's sparks when it is found */
		} hidden_item;
		/* what the HURRY UP that comes for a player who lingers keeps. pad_: the bytes of the object that this view
		   does not name */
		struct
		{
			uint8_t pad_1[1];
			uint8_t tries;          /* players tried so far; at the fifth it vanishes */
			uint8_t pad_2[5];
			uint8_t step;           /* what it is doing: coming in, picking a player, flying at it, hitting or
			                           vanishing */
			uint8_t pad_3[44];
			uint16_t pad_4[1];
			uint16_t scroll_x;      /* camera x as it came out; when the camera moves on it vanishes */
			uint16_t pad_5[4];
			uint16_t time;          /* frames left of the step it is on */
			uint16_t pad_6[2];
			int16_t player_y;       /* its own depth, kept while it hits and put back after */
			uint16_t pad_7[1];
			int16_t player_height;  /* its own height, kept while it hits and put back after */
			uint16_t pad_8[19];
			void *pad_9[4];
			struct object *player;  /* the player it goes for */
		} hurry_up;
		/* what Kent Brockman keeps. pad_: the bytes of the object that this view does not name */
		struct
		{
			uint8_t pad_1[26];
			uint8_t hits_left;  /* hits left before it breaks for good, 6 at the start */
		} kent_brockman;
		/* what a knight keeps: its two forms and its entrance. pad_: bytes between the members a knight keeps, that
		   this view does not name */
		struct
		{
			uint8_t pad_1[35];
			uint8_t vanishes;            /* set to 1 as it starts: beaten in the end, it blinks out instead of
			                                getting up as a goon */
			uint8_t first_form;          /* nonzero in its first form: beaten, it falls and gets up as fighting_kind
			                                with 1 of life */
			uint8_t pad_2[7];
			uint8_t second_form_kind;    /* the kind it takes, for its animations, once its first form is beaten */
			uint8_t pad_3[7];
			uint16_t pad_4[19];
			uint16_t entrance_slowdown;  /* what its x speed loses each frame as it comes in */
		} knight;
		/* what stage 2's boss keeps: its step, its target, the hits it has taken and its throwing. pad_: bytes
		   between the members the Krusty balloon keeps, where it keeps nothing */
		struct
		{
			uint8_t pad_1[1];
			uint8_t step;                  /* the step of what it is doing in its state, 0 as a state starts */
			uint8_t balloon_timer;         /* frames left of its present step */
			uint8_t target_time;           /* frames of chasing left before it takes the nearest player as its target
			                                  again, 64 each time */
			uint8_t pad_2[3];
			uint8_t direction;             /* direction, in 256ths of a turn, to a spot 64 pixels beside its target
			                                  on the balloon's side: the way it chases */
			uint8_t pad_3[1];
			uint8_t last_attack_health;    /* its health the last time it attacked at once: 12 lost since then make
			                                  it attack at once again */
			uint8_t hits;                  /* hits it has taken since it last flew off or was knocked up */
			uint8_t throws;                /* shots it has counted in this throwing: the twelfth ends it */
			uint8_t throw_side;            /* which way the next shot goes: 0 to the right, 1 spread, 2 to the left */
			uint8_t saved_state;           /* the state it was in as it lost its target: a stomp is gone back to,
			                                  anything else starts the chase */
			uint8_t saved_step;            /* the step it was at as it lost its target, taken up again with a stomp */
			uint8_t pad_4[1];
			uint8_t squash_step;           /* the step of its squash as it flinches, or of its rebound off the floor */
			uint8_t pad_5[35];
			uint16_t pad_6[31];
			void *pad_7[4];
			struct object *target;         /* the player's object it goes after */
			void *pad_8[10];
			struct object *attack_object;  /* the object made at its place to strike with while it attacks, freed
			                                  after it; NULL with none */
		} krusty_balloon;
		/* what one of the shots the Krusty balloon throws keeps. pad_: bytes between the members a shot keeps, where
		   it keeps nothing */
		struct
		{
			uint8_t pad_1[1];
			uint8_t shot_timer;      /* frames left of its drifting before it bursts open */
		} krusty_balloon_shot;
		/* what the Krustyland door that lets enemies out keeps. pad_: the bytes of the object that this view does
		   not name */
		struct
		{
			uint8_t pad_1[26];
			uint8_t open_time;                           /* frames the door stays open, 96 */
			uint8_t list_ended;                          /* set when its openings run out; the door then goes away */
			uint8_t pad_2[24];
			uint16_t pad_3[31];
			void *pad_4[3];
			const struct door_release *release;          /* its next opening: the players needed and the frames to
			                                                the one after */
			void *pad_5[12];
			const struct child_object *released_object;  /* who it lets out */
		} krustyland_door;
		/* what a lumberjack keeps of its axe swings. pad_: bytes between the members a lumberjack keeps, that this
		   view does not name */
		struct
		{
			uint8_t pad_1[26];
			uint8_t pause_loops;  /* loops of the pause's animation left after the swings */
			uint8_t swings;       /* counted down at each swing of the axe; when it comes out odd the swing is
			                         followed by a pause */
			uint8_t pad_2[7];
			uint8_t vanishes;     /* set to 1 as it starts: beaten, it blinks out instead of getting up as a goon */
		} lumberjack;
		/* what Marge's cloud keeps. pad_: the bytes of the object that this view does not name */
		struct
		{
			uint8_t pad_1[8];
			uint8_t phase;     /* what it is doing, from waiting for a player to leaving and vanishing */
			uint8_t wait;      /* frames left of its phase */
			uint8_t pad_2[2];
			uint8_t actions;   /* actions made since it appeared; past 3 it leaves */
			uint8_t pad_3[39];
			uint16_t pad_4[10];
			int16_t wander_x;  /* level x it wanders to, in pixels */
		} marge_cloud;
		/* what the piece of Moe's street that drops keeps of the floor it writes. pad_: the bytes of the object that
		   this view does not name */
		struct
		{
			uint8_t pad_1[4];
			uint8_t floor_start;  /* where in the floor map its cells are written */
			uint8_t pad_2[16];
			uint8_t floor_row;    /* the floor row it is on */
		} moes_street_scenery_dropper;
		/* what the piece of Moe's street that rises keeps. pad_: the bytes of the object that this view does not
		   name */
		struct
		{
			uint8_t pad_1[26];
			uint8_t rise_steps;  /* steps left of its rise, 8 of them of 4 frames */
		} moes_street_scenery_riser;
		/* what Mr. Burns keeps once he is out of his beaten robot. pad_: bytes between the members Mr. Burns keeps,
		   where he keeps nothing */
		struct
		{
			uint8_t pad_1[5];
			uint8_t wait_frames;    /* frames left before his next step */
			uint8_t pad_2[18];
			uint8_t maggie_landed;  /* counted up as Maggie drops beside him, which he waits for */
			uint8_t pad_3[27];
			uint16_t pad_4[31];
			void *pad_5[1];
			struct object *maggie;  /* the object that becomes Maggie */
		} mr_burns;
		/* what a ninja keeps of its jumps and runs. pad_: bytes between the members a ninja keeps, that this view
		   does not name */
		struct
		{
			uint8_t pad_1[16];
			uint8_t jump_direction;  /* direction to its target as it crouched, that its jump attack goes in, of 256
			                            in a turn */
			uint8_t pad_2[9];
			uint8_t loops;           /* runs of the animation left: 2 somersaults in the jump attack, 3 runs as it
			                            dashes in */
			uint8_t bounced;         /* nonzero once its leap bounced off the screen's edge, or it started off the
			                            screen: it bounces no more */
			uint8_t pad_3[7];
			uint8_t vanishes;        /* set to 1 as it starts: beaten, it blinks out instead of getting up as a goon */
		} ninja;
		/* what an obstacle that raises the floor keeps. pad_: the bytes of the object that this view does not name */
		struct
		{
			uint8_t pad_1[11];
			uint8_t floor_raised;  /* not 0 from its setup unless it starts carried: as it breaks or is knocked the
			                          floor is then put back, if floor_taken */
			uint8_t pad_2[1];
			uint8_t floor_cell;    /* the floor cell value before it raised it */
			uint8_t pad_3[1];
			uint8_t floor_column;  /* the floor column it is on */
			uint8_t pad_4[4];
			uint8_t floor_row;     /* the floor row it is on */
			uint8_t pad_5[2];
			uint8_t floor_taken;   /* true once it has raised the floor there: only then does it have a floor to put
			                          back */
			uint8_t pad_6[15];
			uint8_t height;        /* steps of height it raises the floor by */
		} obstacle;
		/* what the one-eared rabbit keeps. pad_: the bytes of the object that this view does not name */
		struct
		{
			uint8_t pad_1[35];
			uint8_t vanishes;     /* 1: beaten, it blinks out rather than get up as a plain goon */
		} one_eared_rabbit;
		/* what the scenery that serves as a platform keeps. pad_: the bytes of the object that this view does not
		   name */
		struct
		{
			uint8_t pad_1[4];
			uint8_t floor_start;  /* where in the floor map its cells are written, two columns left of its own */
			uint8_t pad_2[8];
			uint8_t floor_cell;   /* the floor cell it stood on */
			uint8_t pad_3[4];
			uint8_t part;         /* which of its floor shapes it writes next */
			uint8_t pad_4[2];
			uint8_t floor_row;    /* the floor row it is on */
			uint8_t pad_5[5];
			uint8_t held_up;      /* 0x40 as it starts, 0 once launched, when it crashes instead of putting the floor
			                         back */
		} platform_scenery;
		/* what a player keeps to move, fight, hold things, team up and get free. pad_: bytes between the members a
		   player keeps, that this view does not name */
		struct
		{
			uint8_t pad_1[3];
			int8_t blow_landed;           /* counts its blows that touched an enemy or a thing, for the spark to
			                                 show; then cleared */
			uint8_t pad_2[1];
			uint8_t swings;               /* swings in a row: every third plain one is the harder blow; with quick
			                                 joystick presses the eighth finishes */
			int8_t blows_taken;           /* blows taken in a row; the third knocks it down */
			uint8_t attack_facing;        /* how it faced as the attack started, 40 to the left, given back as the
			                                 attack ends */
			uint8_t controls;             /* its joystick and buttons as they are held */
			uint8_t controls_pressed;     /* the joystick and buttons newly pressed this frame */
			uint8_t player_state;         /* what the player is doing, a number of its states */
			int8_t state_timer;           /* frames of its state, counted down or up as the state asks */
			uint8_t pad_3[2];
			uint8_t status;               /* 1 the bob of what it carries, 2 it comes back with its life, blinking,
			                                 0x80 turn round after the reaction */
			uint8_t pad_4[1];
			int8_t team_move_number;      /* which move the team is making; from 2 on the attack button starts an
			                                 attack in it */
			int8_t team_lead;             /* whose joystick moves the team: negative both players', 0 the partner's,
			                                 else this player's */
			uint8_t pad_5[1];
			uint8_t state_frames;         /* frames it has stood, from 1: at 160 it shows it is bored and counts
			                                 again; 0 while it walks */
			uint8_t pad_6[2];
			int8_t teamed;                /* counts to 32 the frames standing still until it offers to team up;
			                                 negative while in a team */
			uint8_t pad_7[3];
			uint8_t attack_started;       /* nonzero once an attack started in this jump or team move, that starts no
			                                 other then */
			uint8_t hold_presses;         /* presses of the button left to get free of who holds it; 255 as it joins
			                                 a team */
			uint8_t blink_frames;         /* frames left blinking, when nothing can hit it: 120 as it comes in */
			uint8_t pad_8[1];
			uint8_t weapon;               /* the kind of weapon it holds, 0 none */
			uint8_t pad_9[1];
			int8_t heavy_object_presses;  /* blows worked on a two player object, 3 counts it as a worker; in the
			                                 second sprite, frames its balloon stays */
			uint8_t pad_10[1];
			uint8_t move_damage;          /* damage of the move it is doing */
			uint8_t move_attack;          /* kind of hit of the move it is doing */
			uint8_t pose_animation;       /* pose it holds when the blow that asks for one hits it on the floor, left
			                                 by the hitter; 0 none */
			int8_t attackers;             /* how many enemies go after this player, held to the share the stage gives
			                                 each */
			uint8_t sides_taken;          /* its sides that enemies hold to attack from: 80 the left one, 40 the
			                                 right one */
			uint8_t pad_11[2];
			uint8_t combo_step;           /* which move of the combo comes next for a swing that touches an enemy */
			uint8_t jump_attack;          /* set as an attack starts: in the air its blow is then live only one frame
			                                 in 8, high enough up, until it lands one */
			int8_t frames_since_press;    /* frames since the joystick was last pressed, counted up to 14 */
			uint8_t quick_presses;        /* joystick presses one right after another, up to 4; with 4 an attack just
			                                 after knocks back */
			uint8_t pad_12[1];
			uint8_t last_life;            /* its life the frame before, to share with its team what it loses */
			uint8_t pad_13[2];
			uint8_t voice_timer;          /* frames left before the team's run can shout again with the attack
			                                 button, 3 */
			uint8_t pad_14[2];
			uint16_t pad_15[29];
			uint16_t attack_gravity;      /* what its z speed loses each frame of a jump attack */
			uint16_t pad_16[1];
			void *pad_17[9];
			struct object *partner;       /* the other player of its team */
			void *pad_18[9];
			struct object *held;          /* the object it carries or works at, NULL none */
			void *pad_19[4];
			struct object *object_hit;    /* the object its last blow touched */
			struct object *holder;        /* the enemy or thing that holds it */
		} player;
		/* what the sprite that goes with a player keeps: its effect, its prompt and its blinking. pad_: bytes
		   between the members it keeps, where it keeps nothing */
		struct
		{
			uint8_t pad_1[10];
			uint8_t player_state;   /* rank of the effect it shows: one of a lower rank is not shown over it */
			uint8_t pad_2[16];
			uint8_t prompt_frames;  /* counts 60 frames again and again, changing the prompt's balloon at 30 */
			uint8_t blink_frames;   /* frames left of its blinking, before it goes away */
		} player_second_sprite;
		/* what a player's portrait keeps as it comes alive at the start of the game. pad_: bytes between the members
		   of a portrait, where nothing is kept */
		struct
		{
			uint8_t step;            /* what it does, one of PORTRAIT_ */
			uint8_t frame_wait;      /* frames left of the present picture as it comes alive, 3 each */
			uint8_t portrait_frame;  /* the animation it shows as it comes alive, from 17 up to 22 */
			uint8_t pad_1[7];
			uint8_t wait;            /* set to 32 as its player joins; counted once before it comes alive */
		} portrait;
		/* what a plain piece of the stage keeps. pad_: the bytes of the object that this view does not name */
		struct
		{
			uint8_t pad_1[52];
			uint16_t pad_2[19];
			uint16_t leave_x;  /* screen x past which it is removed */
		} prop;
		/* what a figure that strikes poses keeps. pad_: the bytes of the object that this view does not name */
		struct
		{
			uint8_t pad_1[52];
			uint16_t pad_2[31];
			void *pad_3[3];
			const uint8_t *poses;  /* the four animations it picks among */
		} random_pose_figure;
		/* what an item that something hit lets out keeps (game_rules.hidden_items). pad_: the bytes of the object that this view does not name */
		struct
		{
			uint8_t pad_1[28];
			uint8_t landed_type;  /* the type of object it turns into where it lands */
		} released_item;
		/* what the thing that falls from the robot and turns into Maggie keeps. pad_: bytes between the members
		   Maggie keeps, where she keeps nothing */
		struct
		{
			uint8_t pad_1[2];
			uint8_t wait_frames;   /* frames left of her present step */
			uint8_t pad_2[49];
			uint16_t pad_3[31];
			void *pad_4[2];
			struct object *burns;  /* the object of Mr. Burns, beside whom she drops and toward whom she crawls */
		} rescued_maggie;
		/* what each one more who comes to the reunion keeps (game_rules.longer_ending). pad_: the bytes of the object that this view does not name */
		struct
		{
			uint8_t pad_1[3];
			uint8_t wait;  /* the frames before it walks in */
			uint8_t pad_2[1];
			uint8_t walk_frames;  /* the frames it has left to walk */
			uint8_t resting_animation;  /* its animation once it stands */
		} reunion_crowd;
		/* what the scenery that rises keeps. pad_: the bytes of the object that this view does not name */
		struct
		{
			uint8_t pad_1[52];
			uint16_t pad_2[19];
			uint16_t trigger_x;  /* camera x it waits for before it rises */
		} rising_scenery;
		/* what a zombie that rises out of the ground keeps to drift toward a thing of the stage. pad_: bytes between
		   the members it keeps, that this view does not name */
		struct
		{
			uint8_t pad_1[28];
			uint8_t direction;            /* direction it drifts in, of 256 in a turn */
			uint8_t pad_2[23];
			uint16_t pad_3[31];
			void *pad_4[20];
			struct object *drift_target;  /* the object the stage keeps that it drifts toward */
		} rising_zombie;
		/* what a robot enemy keeps besides what every enemy does. pad_: bytes between the members a robot keeps,
		   that this view does not name */
		struct
		{
			uint8_t pad_1[27];
			uint8_t hit_round;    /* counted down after each strike back, and picks the robot's next action among 8 */
			uint8_t pad_2[7];
			uint8_t flashing;     /* not 0 while it flashes between its colours, safe from blows */
		} robot;
		/* what a piece of the beaten robot keeps. pad_: the bytes of the object that this view does not name */
		struct
		{
			uint8_t pad_1[11];
			uint8_t lying;  /* not 0 while it lies on its own; then it is not kept to the floor each frame */
		} robot_scrap;
		/* what a running animal keeps. pad_: the bytes of the object that this view does not name */
		struct
		{
			uint8_t pad_1[6];
			uint8_t look_kind;       /* the kind it takes, which picks its sprites */
			uint8_t look_animation;  /* its animation while carried; thrown or knocked it takes the next one */
			uint8_t pad_2[18];
			uint8_t stops_left;      /* times left it stops on its way, 2 at the start */
			uint8_t pad_3[9];
			uint8_t quiet;           /* not 0 makes it give no cry when thrown */
			uint8_t pad_4[7];
			uint8_t stop_frames;     /* frames it stays stopped */
			uint8_t fast;            /* not 0 for a quick one; the others are thrown at half speed */
			uint8_t pad_5[6];
			uint16_t pad_6[19];
			int16_t run_speed;       /* speed it runs at, in 1/256 of a pixel per frame */
		} running_animal;
		/* what a piece of scenery keeps of the floor it writes. pad_: the bytes of the object that this view does
		   not name */
		struct
		{
			uint8_t pad_1[4];
			uint8_t floor_start;  /* where in the floor map its cells are written */
		} scenery;
		/* what an object that acts by a script keeps. pad_: the bytes of the object that this view does not name */
		struct
		{
			uint8_t pad_1[14];
			uint8_t wait;            /* frames before its script goes on */
			uint8_t pad_2[11];
			int8_t landing_floor;    /* height it waits to fall to before its script goes on; -1 when it waits for
			                            none */
			uint8_t zoom_flags;      /* the flag that draws it zoomed, added to its flags while not 0 */
			int8_t zoom_step;        /* added to its zoom each frame while it is drawn zoomed */
			uint8_t pad_3[23];
			uint16_t pad_4[13];
			int16_t acceleration_x;  /* added to its x speed each frame */
			int16_t acceleration_y;  /* added to its y speed each frame */
			int16_t acceleration_z;  /* added to its z speed each frame */
			uint16_t pad_5[7];
			int16_t wait_x;          /* screen x it waits to come left to before its script goes on; 0 for none */
			uint16_t pad_6[7];
			void *pad_7[10];
			const uint8_t *script;   /* where its script goes on */
		} scripted_object;
		/* what the object that holds the scroll keeps. pad_: the bytes of the object that this view does not name */
		struct
		{
			uint8_t pad_1[10];
			uint8_t enemies_left;  /* the scroll is held while more enemies than this are about; it is the spawn's
			                          state */
		} scroll_lock;
		/* what a player's second sprite keeps for the weapon and the balloon. pad_: bytes before its members, where
		   it keeps nothing */
		struct
		{
			uint8_t pad_1[29];
			uint8_t weapon_uses;  /* uses left of the weapon the player holds, 20 as it is picked up */
			uint8_t balloon;      /* which balloon it is to show */
		} second_sprite;
		/* what the scenery that shakes keeps. pad_: the bytes of the object that this view does not name */
		struct
		{
			uint8_t pad_1[26];
			uint8_t food_left;           /* shakes left that can give food, 5 at the start */
			uint8_t standing_animation;  /* the animation it stands with between shakes */
			uint8_t pad_2[11];
			uint8_t food_flags;          /* the state its food takes when there are too few players */
			uint8_t pad_3[4];
			uint8_t shake_animation_1;   /* the animation of its first shake */
			uint8_t shake_animation_2;   /* the animation of its second shake */
			uint8_t shake_animation_3;   /* the animation of its third shake */
			uint8_t shake_animation_4;   /* the animation of its fourth shake */
			uint8_t kept_animation;      /* the animation it started with, taken again after shaking */
			uint8_t pad_4[3];
			uint16_t pad_5[31];
			void *pad_6[18];
			const uint8_t *pattern;      /* the state of the food of each shake, by food_left; a quarter of it is the
			                                number of players there have to be more than */
		} shaking_scenery;
		/* what a shovel goon that steps out keeps of its entrance. pad_: bytes before its member, that this view
		   does not name */
		struct
		{
			uint8_t pad_1[26];
			uint8_t entrance_wait;  /* frames left before it strikes its pose */
		} shovel_goon;
		/* what Sideshow Bob keeps. pad_: the bytes of the object that this view does not name */
		struct
		{
			uint8_t pad_1[27];
			uint8_t drop_asked;  /* set by a player's touch; without it no food is dropped */
		} sideshow_bob;
		/* what a speech balloon keeps. pad_: the bytes of the object that this view does not name */
		struct
		{
			uint8_t pad_1[1];
			uint8_t time;            /* frames left before it goes away */
			uint8_t pad_2[50];
			uint16_t pad_3[31];
			void *pad_4[1];
			struct object *speaker;  /* who is speaking: the balloon goes along above */
		} speech_balloon;
		/* what each of stage 3's two bosses keeps, apart or one carrying the other. pad_: bytes between the members
		   a stage 3 boss keeps, that this view does not name */
		struct
		{
			uint8_t pad_1[8];
			uint8_t phase;                /* what it does, one of STAGE_3_BOSS_ */
			uint8_t wait;                 /* frames left of its present step */
			uint8_t second;               /* 0 for the first of the two, 1 for the second, which the first puts in */
			uint8_t pad_2[1];
			uint8_t direction;            /* direction it walks, in 256ths of a turn, turned toward its target */
			uint8_t pad_3[4];
			uint8_t walk_time;            /* counted down as it walks; at 0, every 256 frames of walking, it stops to
			                                 push */
			uint8_t pad_4[6];
			uint8_t apart_time;           /* frames since the two last went to join, up to 255; they join again after
			                                 100 less twice the rank */
			uint8_t pad_5[5];
			uint8_t join_wait;            /* frames counted down before the first looks to join again, 16 after a
			                                 blow */
			uint8_t pad_6[4];
			uint8_t together;             /* true while one of the two carries the other */
			uint8_t pad_7[16];
			uint16_t pad_8[31];
			void *pad_9[12];
			struct object *chase_target;  /* the player it walks at */
			void *pad_10[8];
			struct object *partner;       /* the other of the two bosses */
		} stage_3_boss;
		/* what stage 7's boss keeps: its target, the blows it has taken, its charge and its four doors. pad_: bytes
		   between the members stage 7's boss keeps, that this view does not name */
		struct
		{
			uint8_t pad_1[3];
			uint8_t target_wait;       /* frames of walking left before it takes the nearest player as its target
			                              again, 64 each time */
			uint8_t pad_2[3];
			uint8_t side_direction;    /* direction, in 256ths of a turn, to a spot 32 pixels beside its target on
			                              the boss's side: the way it walks */
			uint8_t direction;         /* direction from it to its target, in 256ths of a turn: it faces that way and
			                              is flung the other way when knocked down */
			uint8_t last_health;       /* its health the last time it attacked at once: 20 lost since then make it
			                              attack at once again */
			uint8_t hits;              /* hits it has flinched from: after 2 the next one is taken as a heavy one and
			                              the count starts again */
			uint8_t pad_3[1];
			uint8_t charge_direction;  /* direction it charges in, in 256ths of a turn, turning one a frame toward
			                              its target */
			uint8_t pad_4[19];
			uint8_t ninjas_let_in;  /* ninjas it has let in: past 10 no more come (game_rules.boss_balance) */
			uint8_t pad_5[19];
			uint16_t pad_6[16];
			int16_t ninja_wait;        /* frames since it last had ninjas let in */
			uint16_t pad_7[1];
			int16_t walk_time;         /* frames it has walked without reaching its target since its last charge */
			uint16_t pad_8[1];
			uint16_t charge_time;      /* frames left of its charge */
			uint16_t pad_9[10];
			void *pad_10[4];
			struct object *target;     /* the player's object it goes after */
			void *pad_11[22];
			struct object *doors[4];   /* its four doors, which it sets moving at its entrance and has ninjas let in
			                              at as it fights */
		} stage_7_boss;
		/* how far a door of stage 7's boss has gone in its move. pad_: bytes between the members the door keeps,
		   that this view does not name */
		struct
		{
			uint8_t pad_1[5];
			uint8_t distance_fraction;  /* 1/256 of a pixel over the whole pixels gone in its move */
			uint8_t pad_2[46];
			uint16_t pad_3[1];
			uint16_t distance;          /* whole pixels gone in its move, less than 0 going back: at the move's
			                               distance it stops */
		} stage_7_boss_door;
		/* what a link of the chain of stage 7's scene keeps. pad_: the bytes of the object that this view does not
		   name */
		struct
		{
			uint8_t pad_1[52];
			uint16_t pad_2[31];
			struct object *pair;       /* the second object of the link, which moves with it */
			void *pad_3[1];
			struct object *next_link;  /* the next link of the ring of six */
		} stage_7_link;
		/* what stage 8's first boss keeps through its three phases. pad_: bytes between the members stage 8's first
		   boss keeps, that this view does not name */
		struct
		{
			uint8_t pad_1[7];
			uint8_t phases_left;           /* phases to go after this one: one less each time its health falls to 72,
			                                  which gives it 128 again */
			uint8_t phase;                 /* the state it runs, one of STAGE_8_BOSS_ */
			uint8_t state_timer;           /* frames left of its state */
			uint8_t pad_2[2];
			uint8_t count_down;            /* frames before it throws in its first phase, or can be hurt again in its
			                                  second; in a jump, frames since its last bomb */
			uint8_t count;                 /* throws in a row in its first phase, blows taken in its second, times it
			                                  has started to keep away in its last */
			uint8_t steps_left;            /* frames left of its run in the second phase; in the last, the turns of
			                                  64 frames before its next dash */
			uint8_t pad_3[2];
			uint8_t run_speed;             /* speed across of its run, in pixels a frame, negated at a wall */
			uint8_t pad_4[8];
			uint8_t laugh_frames;          /* frames walked since it last looked for a player who is down, to laugh
			                                  at them every 120 */
			uint8_t health_mark;           /* its health the last time a close attack found more than 16 lost since
			                                  this mark; the wind-up's length goes by it */
			uint8_t steps;                 /* counted at the marked frames of its run; the bombs it drops as it runs
			                                  and walks go by it */
			uint8_t pad_5[23];
			uint16_t pad_6[14];
			uint16_t random;               /* its own random number, stepped every frame, which picks the way it
			                                  walks */
			uint16_t pad_7[16];
			void *pad_8[17];
			struct object *marked_player;  /* the player it backs away from in its last phase */
		} stage_8_boss;
		/* what a bomb of stage 8's first boss keeps. pad_: bytes between the members a bomb keeps, where it keeps
		   nothing */
		struct
		{
			uint8_t pad_1[8];
			uint8_t phase;           /* what the bomb does, one of STAGE_8_BOSS_BOMB_: thrown, flying, blast or
			                            bouncing about */
			uint8_t state_timer;     /* frames left of its bouncing about before it blows up, 160 from the start */
			uint8_t pad_2[42];
			uint16_t pad_3[31];
			void *pad_4[20];
			struct object *thrower;  /* the boss that threw it, whose phase and health say whether it bounces */
		} stage_8_boss_bomb;
		/* what a character of the scene after stage 8's last boss keeps. pad_: the bytes of the object that this
		   view does not name */
		struct
		{
			uint8_t pad_1[3];
			uint8_t actor_wait;    /* frames before its next step */
			uint8_t pad_2[3];
			uint8_t actor_player;  /* the number of the player it is, which picks the shout */
			uint8_t pad_3[44];
			uint16_t pad_4[3];
			uint16_t stop_offset;  /* added to its x to tell when it has reached its place by Maggie */
		} stage_8_end;
		/* what the bosses of stages 3, 4 and 5 keep in the same places. pad_: bytes before the boss's phase, where
		   it keeps nothing */
		struct
		{
			uint8_t pad_1[8];
			uint8_t phase;  /* what the boss does, one of its own phases */
			uint8_t wait;   /* frames left of its present step, also of its blinking out */
		} stage_boss;
		/* what a player jumping away in a stage's closing scene keeps. pad_: the bytes of the object that this view
		   does not name */
		struct
		{
			uint8_t pad_1[11];
			uint8_t jump_wait;      /* frames before it jumps */
			uint8_t jumper_player;  /* the number of the player; 4 is Smithers */
			uint8_t legs_flown;     /* times it has flown off into the distance and shown again */
		} stage_end_jumper;
		/* what an actor of a story keeps. pad_: the bytes of the object that this view does not name */
		struct
		{
			uint8_t pad_1[6];
			uint8_t vital_step;  /* the step of the count of the health left, 0 with none (game_rules.vital_bonus) */
			uint8_t wait;                  /* frames before its script goes on; another actor waiting for it goes on
			                                  when it is down to 1 */
			uint8_t pad_2[2];
			uint8_t script_number;         /* which of story_scripts it runs */
			uint8_t pad_3[11];
			int8_t target_x_offset;        /* pixels across from its target at which it stops, right of it when
			                                  positive; the four players instead head for spots this far apart around
			                                  it */
			uint8_t pad_4[1];
			uint8_t walk_speed;            /* speed it walks to its target at */
			uint8_t landing_height;        /* one more than the height it waits to come down to; 0 for none */
			uint8_t pad_5[8];
			uint8_t script_flags;          /* 1 walks without turning, 2 a car's sound every 16 frames, 4 halted, 8
			                                  flipped by scripts and never read, 16 presses count */
			uint8_t pad_6[17];
			uint16_t pad_7[8];
			int16_t acceleration_x;        /* added to its x speed each frame; for the story itself, the push that
			                                  scrolls the view across */
			uint16_t pad_8[1];
			int16_t acceleration_y;        /* added to its y speed each frame; for the story itself, the push that
			                                  scrolls the view up and down */
			uint16_t pad_9[1];
			int16_t acceleration_z;        /* added to its z speed each frame */
			uint16_t pad_10[4];
			int16_t camera_wait;           /* camera x the camera has to pass before its script goes on; 0 for none */
			uint16_t pad_11[1];
			int16_t x_wait;                /* one more than the level x it waits to reach going right; 0 for none */
			uint16_t pad_12[11];
			void *pad_13[2];
			struct object *awaited;        /* the actor whose wait it waits for */
			void *pad_14[5];
			const uint8_t *script;         /* where its script goes on */
			void *pad_15[5];
			struct object *script_target;  /* the object it walks to; NULL when it walks to none */
			void *pad_16[16];
			struct object *children[11];   /* the actors it has put in and keeps, up to 11, which run after it */
		} story_actor;
		/* what a goon riding a teacup keeps. pad_: the bytes of the object that this view does not name */
		struct
		{
			uint8_t pad_1[12];
			uint8_t frame_offset;   /* frames its animation is held back at the start, so that the riders differ */
			uint8_t pad_2[5];
			uint8_t approach_side;  /* which side of its target it comes from, in the top bit, switched before each
			                           approach */
			uint8_t pad_3[8];
			uint8_t leave_turn;     /* 1 or 2; it leaps off once its arm has that few riders or fewer */
			uint8_t angle;          /* where it is round its arm, 256 a full turn */
			uint8_t radius;         /* how far it rides from its arm's middle, in pixels */
			uint8_t pad_4[22];
			uint16_t pad_5[31];
			void *pad_6[2];
			struct object *hub;     /* the hub of the ride, which counts the riders */
		} teacup_goon;
		/* what the teacup under a goon keeps. pad_: the bytes of the object that this view does not name */
		struct
		{
			uint8_t pad_1[27];
			uint8_t second_look;  /* 1 gives it the other of its two looks */
		} teacup_goon_piece;
		/* what the hub of the teacup ride keeps. pad_: the bytes of the object that this view does not name */
		struct
		{
			uint8_t pad_1[11];
			uint8_t riders_out;    /* goons that are off the ride and still alive */
			uint8_t pad_2[12];
			uint8_t arms;          /* arms the ride still has */
			uint8_t pad_3[2];
			uint8_t too_many_out;  /* 1 while more goons are off the ride than the number of players allows */
		} teacup_goon_ride;
		/* what an arm of the teacup ride keeps. pad_: the bytes of the object that this view does not name */
		struct
		{
			uint8_t pad_1[12];
			uint8_t frame_offset;     /* the frame offset its riders count from */
			uint8_t pad_2[11];
			uint8_t riders;           /* goons on it that have not come down yet */
			uint8_t pad_3[1];
			uint8_t turn_time;        /* frames left of the turning it does for a time, 64 */
			uint8_t pad_4[1];
			uint8_t angle;            /* where it is round the hub, 256 a full turn */
			uint8_t radius;           /* how far it is from the hub, in pixels */
			uint8_t pad_5[22];
			uint16_t pad_6[31];
			void *pad_7[15];
			struct object *ride_hub;  /* the hub it turns round */
		} teacup_goon_ride_arm;
		/* what a thing that players pick up and throw keeps. pad_: the bytes of the object that this view does not
		   name */
		struct
		{
			uint8_t pad_1[51];
			uint8_t carrier_kind;  /* kind of the player who picked it up plus 1, 0 while no one has */
		} throwable;
		/* what a player keeps as its health left is counted (game_rules.vital_bonus). pad_: the bytes of the object that this view does not name */
		struct
		{
			uint8_t pad_1[6];
			uint8_t counted;  /* what is counted so far, two decimal digits */
		} vital_bonus;
		/* what a wandering zombie keeps of its hidden wait and its walk. pad_: bytes between the members it keeps,
		   that this view does not name */
		struct
		{
			uint8_t pad_1[26];
			uint8_t wait;       /* frames it waits hidden before it comes up */
			uint8_t pad_2[1];
			uint8_t direction;  /* direction it walks in, of 256 in a turn */
		} wandering_zombie;
		/* what the woman in an apron keeps. pad_: the bytes of the object that this view does not name */
		struct
		{
			uint8_t pad_1[52];
			uint16_t pad_2[19];
			uint16_t home_x;        /* level x she keeps near, in pixels */
			uint16_t pad_3[11];
			void *pad_4[20];
			struct object *device;  /* the device she works */
		} woman_in_apron;
		/* what the apron woman's device keeps. pad_: the bytes of the object that this view does not name */
		struct
		{
			uint8_t pad_1[26];
			uint8_t strikes_left;   /* counts down with each strike; an odd count makes that strike fling */
			uint8_t pad_2[25];
			uint16_t pad_3[31];
			void *pad_4[20];
			struct object *keeper;  /* the woman who works it, called over when a player hits it */
		} woman_in_apron_device;
		/* what the woman in green who carries an obstacle keeps. pad_: the bytes of the object that this view does
		   not name */
		struct
		{
			uint8_t pad_1[52];
			uint16_t pad_2[31];
			void *pad_3[20];
			struct object *carried_obstacle;  /* the obstacle on her back */
		} woman_in_green_carrier;
		/* what stage 1's boss keeps: its target, the way to it, the blows it has taken and what came down with it.
		   pad_: bytes between the members the wrestler keeps, that this view does not name */
		struct
		{
			uint8_t pad_1[3];
			uint8_t target_wait;     /* frames of walking left before it takes the nearest player as its target
			                            again, 64 each time */
			uint8_t pad_2[3];
			uint8_t side_direction;  /* direction, in 256ths of a turn, to a spot 32 pixels beside its target on the
			                            wrestler's side: the way it walks */
			uint8_t direction;       /* direction from it to its target, in 256ths of a turn: it faces that way and
			                            is flung the other way when knocked down */
			uint8_t last_health;     /* its health the last time it did more than wait and punch: 12 lost since then
			                            make it act at once */
			uint8_t hits;            /* blows it has flinched from: after 4 the next one knocks it down and the count
			                            starts again */
			uint8_t pad_3[41];
			uint16_t pad_4[31];
			void *pad_5[4];
			struct object *target;   /* the player's object it goes after */
			void *pad_6[6];
			struct object *partner;  /* the object that comes down with it at its entrance, rises as it is beaten and
			                            goes away with it */
		} wrestler;
		/* what the zombies keep of their end. pad_: bytes before its member, that this view does not name */
		struct
		{
			uint8_t pad_1[35];
			uint8_t vanishes;  /* set to 1 as it starts: beaten, it blinks out instead of getting up as a goon */
		} zombie;
		/* what a zombie keeps of its hold on a player. pad_: bytes before its member, that this view does not name */
		struct
		{
			uint8_t pad_1[51];
			uint8_t squeeze_step;  /* 1 while it holds a player, 2 when the held player takes a blow, 3 while it
			                          squeezes; 0 free */
		} zombie_grab;
	};
};

/* one player's recorded controls as a demo plays them back: demo_playbacks */
struct demo_playback
{
	const struct demo_input *input;  /* the recorded record it is on: controls and how many frames they last */
	uint8_t frames;                  /* frames left of that record */
	uint8_t controls;                /* this frame's recorded controls, a bit for each pressed; inverted before
	                                    update_controls takes them */
};

/* the program's data the game loads by name: records, one or from it on */
extern const void *bonus_result_text_data;
#define bonus_result_text ((const uint8_t *)bonus_result_text_data)
/* the text typed into the result box of a player who got points */
extern const void *bonus_result_player_text_data;
#define bonus_result_player_text ((const uint8_t *)bonus_result_player_text_data)
/* the text typed into the result box of a player who got none */
extern const void *bonus_result_no_points_text_data;
#define bonus_result_no_points_text ((const uint8_t *)bonus_result_no_points_text_data)
/* the tiles of the box under each sign of the results, 8 wide; 7 rows, or the first 4 with no points */
extern const void *bonus_result_box_tiles_data;
#define bonus_result_box_tiles ((const uint8_t *)bonus_result_box_tiles_data)
/* the kind and animation of each of the wrestler's poses, by the pose's number */
extern const void *wrestler_animations_data;
#define wrestler_animations ((const struct story_kind_operands *)wrestler_animations_data)
/* the kind and animation of each of the poses of stage 7's boss, by the pose's number */
extern const void *stage_7_boss_animations_data;
#define stage_7_boss_animations ((const struct story_kind_operands *)stage_7_boss_animations_data)
/* the ninja that comes in at a door of stage 7's boss */
extern const void *stage_7_boss_door_ninja_child_data;
#define stage_7_boss_door_ninja_child ((const struct child_object *)stage_7_boss_door_ninja_child_data)
/* for each part of stage 5, the camera x where it starts and its sound */
extern const void *stage_5_scroll_parts_data;
#define stage_5_scroll_parts ((const uint16_t *)stage_5_scroll_parts_data)
/* the kind and animation of each of the poses of the Krusty balloon and of its shots, by the pose's number */
extern const void *krusty_balloon_animations_data;
#define krusty_balloon_animations ((const struct story_kind_operands *)krusty_balloon_animations_data)
/* the text of stage 1's title card */
extern const void *stage_1_title_text_data;
#define stage_1_title_text ((const uint8_t *)stage_1_title_text_data)
/* the text of stage 2's title card */
extern const void *stage_2_title_text_data;
#define stage_2_title_text ((const uint8_t *)stage_2_title_text_data)
/* the text of stage 3's title card */
extern const void *stage_3_title_text_data;
#define stage_3_title_text ((const uint8_t *)stage_3_title_text_data)
/* the text of stage 4's title card */
extern const void *stage_4_title_text_data;
#define stage_4_title_text ((const uint8_t *)stage_4_title_text_data)
/* the text of stage 5's title card */
extern const void *stage_5_title_text_data;
#define stage_5_title_text ((const uint8_t *)stage_5_title_text_data)
/* the text of stage 6's title card */
extern const void *stage_6_title_text_data;
#define stage_6_title_text ((const uint8_t *)stage_6_title_text_data)
/* the text of stage 7's title card */
extern const void *stage_7_title_text_data;
#define stage_7_title_text ((const uint8_t *)stage_7_title_text_data)
/* the text of stage 8's title card */
extern const void *stage_8_title_text_data;
#define stage_8_title_text ((const uint8_t *)stage_8_title_text_data)
/* how Marge comes into the first story */
extern const void *story_1_marge_start_data;
#define story_1_marge_start ((const struct story_object_start *)story_1_marge_start_data)
/* how Homer comes into the first story */
extern const void *story_1_homer_start_data;
#define story_1_homer_start ((const struct story_object_start *)story_1_homer_start_data)
/* how Bart comes into the first story */
extern const void *story_1_bart_start_data;
#define story_1_bart_start ((const struct story_object_start *)story_1_bart_start_data)
/* how Lisa comes into the first story */
extern const void *story_1_lisa_start_data;
#define story_1_lisa_start ((const struct story_object_start *)story_1_lisa_start_data)
/* the text of the first story that shows with a sound */
extern const void *story_1_text_start_data;
#define story_1_text_start ((const struct story_object_start *)story_1_text_start_data)
/* how Smithers runs into the first story */
extern const void *story_1_smithers_start_data;
#define story_1_smithers_start ((const struct story_object_start *)story_1_smithers_start_data)
/* how the first goon of the first story appears */
extern const void *story_1_first_goon_start_data;
#define story_1_first_goon_start ((const struct story_object_start *)story_1_first_goon_start_data)
/* how the second goon of the first story appears */
extern const void *story_1_second_goon_start_data;
#define story_1_second_goon_start ((const struct story_object_start *)story_1_second_goon_start_data)
/* the first object of the first story's street scene */
extern const void *story_1_street_object_start_1_data;
#define story_1_street_object_start_1 ((const struct story_object_start *)story_1_street_object_start_1_data)
/* the second object of the first story's street scene */
extern const void *story_1_street_object_start_2_data;
#define story_1_street_object_start_2 ((const struct story_object_start *)story_1_street_object_start_2_data)
/* the text shown as the screen shakes in the first story */
extern const void *story_1_street_text_start_data;
#define story_1_street_text_start ((const struct story_object_start *)story_1_street_text_start_data)
/* the text shown after the first story redraws the screen */
extern const void *story_1_redraw_text_start_data;
#define story_1_redraw_text_start ((const struct story_object_start *)story_1_redraw_text_start_data)
/* the text shown while the first story pans */
extern const void *story_1_pan_text_start_data;
#define story_1_pan_text_start ((const struct story_object_start *)story_1_pan_text_start_data)
/* the last text of the first story */
extern const void *story_1_last_view_text_start_data;
#define story_1_last_view_text_start ((const struct story_object_start *)story_1_last_view_text_start_data)
/* what Smithers lets go of in the first story */
extern const void *story_1_smithers_drop_start_data;
#define story_1_smithers_drop_start ((const struct story_object_start *)story_1_smithers_drop_start_data)
/* how the goon that grabs at close range fights: its ranges, attacks and moves */
extern const void *goon_close_grabber_set_up_enemy_behaviour_data;
#define goon_close_grabber_set_up_enemy_behaviour ((const struct enemy_behaviour *)goon_close_grabber_set_up_enemy_behaviour_data)
/* how the goon that never grabs fights: its ranges, attacks and moves */
extern const void *goon_striker_set_up_enemy_behaviour_data;
#define goon_striker_set_up_enemy_behaviour ((const struct enemy_behaviour *)goon_striker_set_up_enemy_behaviour_data)
/* how the goon that keeps its distance fights: its ranges, attacks and moves */
extern const void *goon_keeps_away_set_up_enemy_behaviour_data;
#define goon_keeps_away_set_up_enemy_behaviour ((const struct enemy_behaviour *)goon_keeps_away_set_up_enemy_behaviour_data)
/* how the brawler that looks like the hat goon fights: its ranges, attacks and moves */
extern const void *hat_goon_brawler_set_up_enemy_behaviour_data;
#define hat_goon_brawler_set_up_enemy_behaviour ((const struct enemy_behaviour *)hat_goon_brawler_set_up_enemy_behaviour_data)
/* what the brawler, striker, keeps away and close grabber goons start with: kind, animation, box, life, points */
extern const void *goon_base_object_setup_data;
#define goon_base_object_setup ((const struct object_setup *)goon_base_object_setup_data)
/* a goon's hit box while it makes its entrance */
extern const void *goon_entrance_body_box_data;
#define goon_entrance_body_box ((const struct hit_box *)goon_entrance_body_box_data)
/* the hat goon's hit box while it poses for its entrance */
extern const void *hat_goon_entrance_box_data;
#define hat_goon_entrance_box ((const struct hit_box *)hat_goon_entrance_box_data)
/* the shovel's blow as a goon rushes in, on one frame in four */
extern const void *shovel_goon_rush_in_swing_box_data;
#define shovel_goon_rush_in_swing_box ((const struct hit_box *)shovel_goon_rush_in_swing_box_data)
/* what the balloon that brings a goon down starts with */
extern const void *goon_balloon_setup_data;
#define goon_balloon_setup ((const struct object_setup *)goon_balloon_setup_data)
/* the balloon a goon that floats down puts in play above itself */
extern const void *goon_descent_child_data;
#define goon_descent_child ((const struct child_object *)goon_descent_child_data)
/* what a goon that walks in at a slant starts with */
extern const void *goon_walk_in_setup_data;
#define goon_walk_in_setup ((const struct object_setup *)goon_walk_in_setup_data)
/* the blow of the plain goon's strike */
extern const void *goon_strike_hit_box_data;
#define goon_strike_hit_box ((const struct hit_box *)goon_strike_hit_box_data)
/* the hit box with no blow that the plain goon takes back after its strikes and its jump */
extern const void *goon_action_body_box_data;
#define goon_action_body_box ((const struct hit_box *)goon_action_body_box_data)
/* the blow of a goon's quick strike */
extern const void *goon_quick_strike_hit_box_data;
#define goon_quick_strike_hit_box ((const struct hit_box *)goon_quick_strike_hit_box_data)
/* the blow of a goon's second quick strike */
extern const void *goon_other_quick_strike_hit_box_data;
#define goon_other_quick_strike_hit_box ((const struct hit_box *)goon_other_quick_strike_hit_box_data)
/* the blow of a goon's jump attack while it comes down */
extern const void *goon_jump_attack_fall_box_data;
#define goon_jump_attack_fall_box ((const struct hit_box *)goon_jump_attack_fall_box_data)
/* the blow at the end of a goon's dash */
extern const void *goon_dash_strike_hit_box_data;
#define goon_dash_strike_hit_box ((const struct hit_box *)goon_dash_strike_hit_box_data)
/* the blow of a goon that runs at its target and strikes from within 64 pixels without stopping */
extern const void *goon_approach_strike_hit_box_data;
#define goon_approach_strike_hit_box ((const struct hit_box *)goon_approach_strike_hit_box_data)
/* how the goon with bombs fights: its ranges, attacks and moves */
extern const void *bomb_goon_set_up_enemy_behaviour_data;
#define bomb_goon_set_up_enemy_behaviour ((const struct enemy_behaviour *)bomb_goon_set_up_enemy_behaviour_data)
/* how the hat goon fights: its ranges, attacks and moves */
extern const void *hat_goon_set_up_enemy_behaviour_data;
#define hat_goon_set_up_enemy_behaviour ((const struct enemy_behaviour *)hat_goon_set_up_enemy_behaviour_data)
/* how the umbrella goon fights: its ranges, attacks and moves */
extern const void *umbrella_goon_set_up_enemy_behaviour_data;
#define umbrella_goon_set_up_enemy_behaviour ((const struct enemy_behaviour *)umbrella_goon_set_up_enemy_behaviour_data)
/* how the shovel goon fights: its ranges, attacks and moves */
extern const void *shovel_goon_set_up_enemy_behaviour_data;
#define shovel_goon_set_up_enemy_behaviour ((const struct enemy_behaviour *)shovel_goon_set_up_enemy_behaviour_data)
/* what the goon with bombs starts with: kind, animation, hit box, life and points */
extern const void *bomb_goon_setup_data;
#define bomb_goon_setup ((const struct object_setup *)bomb_goon_setup_data)
/* what the hat goon starts with: kind, animation, hit box, life and points */
extern const void *hat_goon_setup_data;
#define hat_goon_setup ((const struct object_setup *)hat_goon_setup_data)
/* what the umbrella goon starts with: kind, animation, hit box, life and points */
extern const void *umbrella_goon_setup_data;
#define umbrella_goon_setup ((const struct object_setup *)umbrella_goon_setup_data)
/* what the shovel goon starts with: kind, animation, hit box, life and points */
extern const void *shovel_goon_setup_data;
#define shovel_goon_setup ((const struct object_setup *)shovel_goon_setup_data)
/* the hit box with no blow that shovel and umbrella goons take back after their strikes */
extern const void *armed_goon_body_box_data;
#define armed_goon_body_box ((const struct hit_box *)armed_goon_body_box_data)
/* the blow of the shovel at close range */
extern const void *shovel_goon_close_hit_box_data;
#define shovel_goon_close_hit_box ((const struct hit_box *)shovel_goon_close_hit_box_data)
/* the blow of the shovel goon's plain strike */
extern const void *shovel_goon_hit_box_data;
#define shovel_goon_hit_box ((const struct hit_box *)shovel_goon_hit_box_data)
/* the blow of the shovel's long strike */
extern const void *shovel_goon_far_hit_box_data;
#define shovel_goon_far_hit_box ((const struct hit_box *)shovel_goon_far_hit_box_data)
/* the blow of a goon that strikes and runs on */
extern const void *goon_strike_and_run_hit_box_data;
#define goon_strike_and_run_hit_box ((const struct hit_box *)goon_strike_and_run_hit_box_data)
/* the blow of the umbrella goon's plain strike */
extern const void *umbrella_goon_hit_box_data;
#define umbrella_goon_hit_box ((const struct hit_box *)umbrella_goon_hit_box_data)
/* the blow of the umbrella goon's charge */
extern const void *umbrella_goon_charge_hit_box_data;
#define umbrella_goon_charge_hit_box ((const struct hit_box *)umbrella_goon_charge_hit_box_data)
/* the blow of the umbrella goon's quick strike */
extern const void *umbrella_goon_quick_hit_box_data;
#define umbrella_goon_quick_hit_box ((const struct hit_box *)umbrella_goon_quick_hit_box_data)
/* the blow of the umbrella goon's long strike */
extern const void *umbrella_goon_long_hit_box_data;
#define umbrella_goon_long_hit_box ((const struct hit_box *)umbrella_goon_long_hit_box_data)
/* the bomb a goon lets go of as it throws */
extern const void *bomb_goon_throw_release_child_data;
#define bomb_goon_throw_release_child ((const struct child_object *)bomb_goon_throw_release_child_data)
/* the hat a hat goon lets go of as it throws */
extern const void *hat_goon_throw_release_child_data;
#define hat_goon_throw_release_child ((const struct child_object *)hat_goon_throw_release_child_data)
/* the blow of a goon's bomb as it bursts on the ground */
extern const void *goon_bomb_burst_box_data;
#define goon_bomb_burst_box ((const struct hit_box *)goon_bomb_burst_box_data)
/* what a goon's bomb starts with: its look, hit box and life */
extern const void *goon_bomb_setup_data;
#define goon_bomb_setup ((const struct object_setup *)goon_bomb_setup_data)
/* the bomb thrown by a goon that runs in */
extern const void *goon_bomb_run_in_throw_child_data;
#define goon_bomb_run_in_throw_child ((const struct child_object *)goon_bomb_run_in_throw_child_data)
/* a goon's hit box once it lands after coming up from below */
extern const void *goon_from_below_body_box_data;
#define goon_from_below_body_box ((const struct hit_box *)goon_from_below_body_box_data)
/* a goon's hit box while it is still below and comes up */
extern const void *goon_from_below_entrance_box_data;
#define goon_from_below_entrance_box ((const struct hit_box *)goon_from_below_entrance_box_data)
/* how a fat goon acts: the moves it picks among, by the player's distance */
extern const void *fat_goon_behaviour_data;
#define fat_goon_behaviour ((const struct enemy_behaviour *)fat_goon_behaviour_data)
/* what a plain fat goon starts as: kind, animation, hit box, life and points */
extern const void *fat_goon_object_setup_data;
#define fat_goon_object_setup ((const struct object_setup *)fat_goon_object_setup_data)
/* how the fat goon that grabs and squeezes acts: its moves by the player's distance */
extern const void *fat_goon_grabber_setup_enemy_behaviour_data;
#define fat_goon_grabber_setup_enemy_behaviour ((const struct enemy_behaviour *)fat_goon_grabber_setup_enemy_behaviour_data)
/* how the fat goon that punches acts: its moves by the player's distance */
extern const void *fat_goon_puncher_setup_enemy_behaviour_data;
#define fat_goon_puncher_setup_enemy_behaviour ((const struct enemy_behaviour *)fat_goon_puncher_setup_enemy_behaviour_data)
/* how the fat goon that jumps acts: its moves by the player's distance */
extern const void *fat_goon_jumper_setup_enemy_behaviour_data;
#define fat_goon_jumper_setup_enemy_behaviour ((const struct enemy_behaviour *)fat_goon_jumper_setup_enemy_behaviour_data)
/* how the fat goon with a mallet acts: its moves by the player's distance */
extern const void *mallet_goon_setup_enemy_behaviour_data;
#define mallet_goon_setup_enemy_behaviour ((const struct enemy_behaviour *)mallet_goon_setup_enemy_behaviour_data)
/* what the fat goons that grab, punch, jump or swing a mallet start as, before their own setup changes it */
extern const void *fat_goon_base_object_setup_data;
#define fat_goon_base_object_setup ((const struct object_setup *)fat_goon_base_object_setup_data)
/* the obstacle a fat goon that throws takes up, put in over its head */
extern const void *fat_goon_thrower_pick_up_child_data;
#define fat_goon_thrower_pick_up_child ((const struct child_object *)fat_goon_thrower_pick_up_child_data)
/* the balloon that carries a fat goon down, put in with it */
extern const void *fat_goon_descent_child_data;
#define fat_goon_descent_child ((const struct child_object *)fat_goon_descent_child_data)
/* what the balloon a fat goon comes down with starts as */
extern const void *descent_balloon_setup_data;
#define descent_balloon_setup ((const struct object_setup *)descent_balloon_setup_data)
/* hit box of a fat goon's own body, taken back after a bump, a strike or a body slam */
extern const void *fat_goon_body_box_data;
#define fat_goon_body_box ((const struct hit_box *)fat_goon_body_box_data)
/* hit box of a fat goon as it backs into a player to bump them */
extern const void *fat_goon_bump_move_box_data;
#define fat_goon_bump_move_box ((const struct hit_box *)fat_goon_bump_move_box_data)
/* hit box of the blow a fat goon gives on walking up to a player */
extern const void *fat_goon_walk_up_hit_box_data;
#define fat_goon_walk_up_hit_box ((const struct hit_box *)fat_goon_walk_up_hit_box_data)
/* hit box of a fat goon falling in its body slam */
extern const void *fat_goon_body_slam_fall_box_data;
#define fat_goon_body_slam_fall_box ((const struct hit_box *)fat_goon_body_slam_fall_box_data)
/* hit box of a fat goon's plain strike */
extern const void *fat_goon_strike_hit_box_data;
#define fat_goon_strike_hit_box ((const struct hit_box *)fat_goon_strike_hit_box_data)
/* hit box of a fat goon's reach strike: as far across as the plain strike's, and twice as tall */
extern const void *fat_goon_reach_strike_hit_box_data;
#define fat_goon_reach_strike_hit_box ((const struct hit_box *)fat_goon_reach_strike_hit_box_data)
/* hit box of a fat goon's heavy strike */
extern const void *fat_goon_heavy_strike_hit_box_data;
#define fat_goon_heavy_strike_hit_box ((const struct hit_box *)fat_goon_heavy_strike_hit_box_data)
/* the prop dropped in while a wave of enemies has to be cleared: it comes to the players and hits enemies once
   knocked or thrown */
extern const void *cleared_wave_child_1_data;
#define cleared_wave_child_1 ((const struct child_object *)cleared_wave_child_1_data)
/* the second bouncing thing of a wave that has to be cleared, put in from spawn level 3 */
extern const void *cleared_wave_child_2_data;
#define cleared_wave_child_2 ((const struct child_object *)cleared_wave_child_2_data)
/* the first of the two goons put in once the wave is cleared */
extern const void *cleared_wave_child_3_data;
#define cleared_wave_child_3 ((const struct child_object *)cleared_wave_child_3_data)
/* the second of the two goons put in once the wave is cleared */
extern const void *cleared_wave_child_4_data;
#define cleared_wave_child_4 ((const struct child_object *)cleared_wave_child_4_data)
/* what the unseen object that puts Moe in once the camera gets there starts as */
extern const void *moe_spawner_setup_data;
#define moe_spawner_setup ((const struct object_setup *)moe_spawner_setup_data)
/* Moe, put in to the left once the camera reaches 400 pixels */
extern const void *moe_spawner_object_child_data;
#define moe_spawner_object_child ((const struct child_object *)moe_spawner_object_child_data)
/* what the burger eater of the diner starts as */
extern const void *burger_eater_setup_data;
#define burger_eater_setup ((const struct object_setup *)burger_eater_setup_data)
/* the food the burger eater drops once a player has touched it and eaten */
extern const void *burger_eater_drop_food_child_data;
#define burger_eater_drop_food_child ((const struct child_object *)burger_eater_drop_food_child_data)
/* what the drink vendor starts as */
extern const void *drink_vendor_setup_data;
#define drink_vendor_setup ((const struct object_setup *)drink_vendor_setup_data)
/* the thing to pick up and throw that comes out of the drink vendor when it is hit */
extern const void *drink_vendor_let_out_child_data;
#define drink_vendor_let_out_child ((const struct child_object *)drink_vendor_let_out_child_data)
/* what the Krustyland door that lets enemies out starts as */
extern const void *krustyland_door_setup_data;
#define krustyland_door_setup ((const struct object_setup *)krustyland_door_setup_data)
/* the bear put in beside the gorilla, which leaps away when the bear starts off */
extern const void *caged_gorilla_leaper_child_data;
#define caged_gorilla_leaper_child ((const struct child_object *)caged_gorilla_leaper_child_data)
/* what the gorilla that leaps away as its bear starts off starts as */
extern const void *caged_gorilla_leaper_setup_data;
#define caged_gorilla_leaper_setup ((const struct object_setup *)caged_gorilla_leaper_setup_data)
/* what a plain piece of the stage starts as */
extern const void *prop_setup_data;
#define prop_setup ((const struct object_setup *)prop_setup_data)
/* what the poster starts as */
extern const void *poster_setup_data;
#define poster_setup ((const struct object_setup *)poster_setup_data)
/* what each of the two posters put in together starts as */
extern const void *poster_pair_setup_data;
#define poster_pair_setup ((const struct object_setup *)poster_pair_setup_data)
/* the second poster, put in beside the first */
extern const void *poster_pair_child_data;
#define poster_pair_child ((const struct child_object *)poster_pair_child_data)
/* what Bleeding Gums Murphy starts as */
extern const void *bleeding_gums_murphy_setup_data;
#define bleeding_gums_murphy_setup ((const struct object_setup *)bleeding_gums_murphy_setup_data)
/* what a piece flung off the dreamland boss's balls starts as */
extern const void *dream_ball_fling_setup_data;
#define dream_ball_fling_setup ((const struct object_setup *)dream_ball_fling_setup_data)
/* what a piece of the cemetery starts as */
extern const void *cemetery_piece_setup_data;
#define cemetery_piece_setup ((const struct object_setup *)cemetery_piece_setup_data)
/* what the scenery that blocks the floor starts as */
extern const void *floor_blocker_setup_data;
#define floor_blocker_setup ((const struct object_setup *)floor_blocker_setup_data)
/* floor cells the blocking scenery writes first, 4 columns by 3 rows */
extern const void *floor_blocker_shape_1_data;
#define floor_blocker_shape_1 ((const uint8_t *)floor_blocker_shape_1_data)
/* floor cells the blocking scenery writes next, as it comes further left */
extern const void *floor_blocker_shape_2_data;
#define floor_blocker_shape_2 ((const uint8_t *)floor_blocker_shape_2_data)
/* floor cells the blocking scenery writes last, further left still */
extern const void *floor_blocker_shape_3_data;
#define floor_blocker_shape_3 ((const uint8_t *)floor_blocker_shape_3_data)
/* what the hat a goon throws starts as */
extern const void *goon_hat_throw_setup_data;
#define goon_hat_throw_setup ((const struct object_setup *)goon_hat_throw_setup_data)
/* what a police car starts as */
extern const void *police_car_setup_data;
#define police_car_setup ((const struct object_setup *)police_car_setup_data)
/* hit box of an obstacle once it has settled on the floor */
extern const void *obstacle_settle_box_data;
#define obstacle_settle_box ((const struct hit_box *)obstacle_settle_box_data)
/* hit box of an obstacle that was knocked or thrown and flies or bounces */
extern const void *obstacle_knocked_box_data;
#define obstacle_knocked_box ((const struct hit_box *)obstacle_knocked_box_data)
/* hit box of an obstacle flying after a fat goon threw it */
extern const void *carried_obstacle_fly_box_data;
#define carried_obstacle_fly_box ((const struct hit_box *)carried_obstacle_fly_box_data)
/* hit box of a thing a player picked up as it flies */
extern const void *throwable_throw_box_data;
#define throwable_throw_box ((const struct hit_box *)throwable_throw_box_data)
/* hit box of a thrown thing as it rebounds off what it hit */
extern const void *throwable_rebound_box_data;
#define throwable_rebound_box ((const struct hit_box *)throwable_rebound_box_data)
/* hit box of a thrown thing with a time limit as it flies */
extern const void *timed_throwable_throw_box_data;
#define timed_throwable_throw_box ((const struct hit_box *)timed_throwable_throw_box_data)
/* hit box of an obstacle as it smashes to pieces */
extern const void *obstacle_smash_box_data;
#define obstacle_smash_box ((const struct hit_box *)obstacle_smash_box_data)
/* hit box of the platform scenery once it is launched */
extern const void *platform_scenery_launch_box_data;
#define platform_scenery_launch_box ((const struct hit_box *)platform_scenery_launch_box_data)
/* hit box of a running animal thrown by a player */
extern const void *running_animal_thrown_box_data;
#define running_animal_thrown_box ((const struct hit_box *)running_animal_thrown_box_data)
/* hit box of a thrown thing that bounces, as it flies */
extern const void *bouncing_throwable_throw_box_data;
#define bouncing_throwable_throw_box ((const struct hit_box *)bouncing_throwable_throw_box_data)
/* the effect a cemetery obstacle puts out as it breaks, run as the fireman goon's effect is */
extern const void *cemetery_obstacle_break_child_data;
#define cemetery_obstacle_break_child ((const struct child_object *)cemetery_obstacle_break_child_data)
/* what an obstacle of the cemetery starts as */
extern const void *cemetery_obstacle_setup_data;
#define cemetery_obstacle_setup ((const struct object_setup *)cemetery_obstacle_setup_data)
/* what the piece of Moe's street that rises starts as */
extern const void *moes_street_scenery_riser_setup_data;
#define moes_street_scenery_riser_setup ((const struct object_setup *)moes_street_scenery_riser_setup_data)
/* what the piece of Moe's street that drops starts as */
extern const void *moes_street_scenery_dropper_setup_data;
#define moes_street_scenery_dropper_setup ((const struct object_setup *)moes_street_scenery_dropper_setup_data)
/* what the door of a police car starts as */
extern const void *police_car_door_setup_data;
#define police_car_door_setup ((const struct object_setup *)police_car_door_setup_data)
/* what the obstacle a fat goon carries and throws starts as */
extern const void *carried_obstacle_setup_data;
#define carried_obstacle_setup ((const struct object_setup *)carried_obstacle_setup_data)
/* what a thing on the floor that players pick up and throw starts as */
extern const void *throwable_setup_data;
#define throwable_setup ((const struct object_setup *)throwable_setup_data)
/* what the scenery that serves as a platform starts as */
extern const void *platform_scenery_setup_data;
#define platform_scenery_setup ((const struct object_setup *)platform_scenery_setup_data)
/* floor cells the platform scenery writes as it starts, 4 columns by 3 rows */
extern const void *platform_scenery_shape_1_data;
#define platform_scenery_shape_1 ((const uint8_t *)platform_scenery_shape_1_data)
/* floor cells the platform scenery writes on passing screen x 432 */
extern const void *platform_scenery_shape_2_data;
#define platform_scenery_shape_2 ((const uint8_t *)platform_scenery_shape_2_data)
/* floor cells the platform scenery writes on passing screen x 400 */
extern const void *platform_scenery_shape_3_data;
#define platform_scenery_shape_3 ((const uint8_t *)platform_scenery_shape_3_data)
/* floor cells the platform scenery writes on passing screen x 368 */
extern const void *platform_scenery_shape_4_data;
#define platform_scenery_shape_4 ((const uint8_t *)platform_scenery_shape_4_data)
/* floor cells the platform scenery writes on passing screen x 336 */
extern const void *platform_scenery_shape_5_data;
#define platform_scenery_shape_5 ((const uint8_t *)platform_scenery_shape_5_data)
/* the first piece of debris of the platform that crashes */
extern const void *platform_scenery_crash_debris_1_data;
#define platform_scenery_crash_debris_1 ((const struct child_object *)platform_scenery_crash_debris_1_data)
/* the second piece of debris of the platform that crashes */
extern const void *platform_scenery_crash_debris_2_data;
#define platform_scenery_crash_debris_2 ((const struct child_object *)platform_scenery_crash_debris_2_data)
/* what a piece of the crashed platform's debris starts as */
extern const void *scenery_debris_setup_data;
#define scenery_debris_setup ((const struct object_setup *)scenery_debris_setup_data)
/* floor cells the charging scenery writes first, 4 columns by 3 rows */
extern const void *charging_scenery_shape_1_data;
#define charging_scenery_shape_1 ((const uint8_t *)charging_scenery_shape_1_data)
/* floor cells the charging scenery writes next, once left of screen x 384 */
extern const void *charging_scenery_shape_2_data;
#define charging_scenery_shape_2 ((const uint8_t *)charging_scenery_shape_2_data)
/* floor cells the charging scenery writes last, right after the second */
extern const void *charging_scenery_shape_3_data;
#define charging_scenery_shape_3 ((const uint8_t *)charging_scenery_shape_3_data)
/* plain floor, 4 columns by 3 rows, written back over the charging scenery's cells as it leaves */
extern const void *plain_floor_shape_data;
#define plain_floor_shape ((const uint8_t *)plain_floor_shape_data)
/* what the scenery that charges in starts as */
extern const void *charging_scenery_setup_data;
#define charging_scenery_setup ((const struct object_setup *)charging_scenery_setup_data)
/* the goon that comes out on the left of the charging scenery */
extern const void *charging_scenery_goon_left_data;
#define charging_scenery_goon_left ((const struct child_object *)charging_scenery_goon_left_data)
/* the goon that comes out on its right, with more than two players */
extern const void *charging_scenery_goon_right_data;
#define charging_scenery_goon_right ((const struct child_object *)charging_scenery_goon_right_data)
/* what an obstacle that raises the floor under it starts as */
extern const void *obstacle_setup_data;
#define obstacle_setup ((const struct object_setup *)obstacle_setup_data)
/* what a piece of solid scenery starts as */
extern const void *solid_scenery_setup_data;
#define solid_scenery_setup ((const struct object_setup *)solid_scenery_setup_data)
/* what a boulder that falls in the gorge starts as */
extern const void *boulder_setup_data;
#define boulder_setup ((const struct object_setup *)boulder_setup_data)
/* what a rock of the gorge starts as */
extern const void *gorge_rock_setup_data;
#define gorge_rock_setup ((const struct object_setup *)gorge_rock_setup_data)
/* what a bit shaken off the shaking scenery starts as */
extern const void *shaken_bit_setup_data;
#define shaken_bit_setup ((const struct object_setup *)shaken_bit_setup_data)
/* what the thing that falls off the shaking scenery starts as */
extern const void *shaken_object_setup_data;
#define shaken_object_setup ((const struct object_setup *)shaken_object_setup_data)
/* the buzzing chaser let out as the fallen thing lands */
extern const void *shaken_object_land_child_data;
#define shaken_object_land_child ((const struct child_object *)shaken_object_land_child_data)
/* the first of three things put in with a shaking scenery whose spawn's state has the top bit set and 1 in the rest */
extern const void *shaking_scenery_child_1_data;
#define shaking_scenery_child_1 ((const struct child_object *)shaking_scenery_child_1_data)
/* the second of three things put in with a shaking scenery whose spawn's state has the top bit set and 1 in the rest */
extern const void *shaking_scenery_child_2_data;
#define shaking_scenery_child_2 ((const struct child_object *)shaking_scenery_child_2_data)
/* the third of three things put in with a shaking scenery whose spawn's state has the top bit set and 1 in the rest */
extern const void *shaking_scenery_child_3_data;
#define shaking_scenery_child_3 ((const struct child_object *)shaking_scenery_child_3_data)
/* the thing put in with a shaking scenery whose spawn's state has the top bit set and 2 or more in the rest */
extern const void *shaking_scenery_child_4_data;
#define shaking_scenery_child_4 ((const struct child_object *)shaking_scenery_child_4_data)
/* what the scenery that shakes when hit starts as */
extern const void *shaking_scenery_setup_data;
#define shaking_scenery_setup ((const struct object_setup *)shaking_scenery_setup_data)
/* the bit that flies off the shaking scenery of variants 0 to 3 when it is hit from high up */
extern const void *shaking_scenery_bit_1_data;
#define shaking_scenery_bit_1 ((const struct child_object *)shaking_scenery_bit_1_data)
/* the bit that flies off the other things that shake */
extern const void *shaking_scenery_bit_2_data;
#define shaking_scenery_bit_2 ((const struct child_object *)shaking_scenery_bit_2_data)
/* the food the shaking scenery drops */
extern const void *shaking_scenery_drop_food_child_data;
#define shaking_scenery_drop_food_child ((const struct child_object *)shaking_scenery_drop_food_child_data)
/* what a running animal starts as */
extern const void *running_animal_setup_data;
#define running_animal_setup ((const struct object_setup *)running_animal_setup_data)
/* what a thing that bounces and can be thrown starts as */
extern const void *bouncing_throwable_setup_data;
#define bouncing_throwable_setup ((const struct object_setup *)bouncing_throwable_setup_data)
/* what a thing thrown into Dreamland starts as */
extern const void *dreamland_obstacle_setup_data;
#define dreamland_obstacle_setup ((const struct object_setup *)dreamland_obstacle_setup_data)
/* what the bird that comes down as a thing to pick up starts as */
extern const void *bird_item_setup_data;
#define bird_item_setup ((const struct object_setup *)bird_item_setup_data)
/* the hit box the apron woman's device takes back after it strikes */
extern const void *woman_in_apron_device_body_box_data;
#define woman_in_apron_device_body_box ((const struct hit_box *)woman_in_apron_device_body_box_data)
/* hit box of the device as it strikes */
extern const void *woman_in_apron_device_strike_box_data;
#define woman_in_apron_device_strike_box ((const struct hit_box *)woman_in_apron_device_strike_box_data)
/* what the scenery that rises starts as */
extern const void *rising_scenery_setup_data;
#define rising_scenery_setup ((const struct object_setup *)rising_scenery_setup_data)
/* what the device the apron woman works starts as */
extern const void *woman_in_apron_device_setup_data;
#define woman_in_apron_device_setup ((const struct object_setup *)woman_in_apron_device_setup_data)
/* the device put in along with the woman in an apron */
extern const void *woman_in_apron_child_data;
#define woman_in_apron_child ((const struct child_object *)woman_in_apron_child_data)
/* what the woman in an apron starts as */
extern const void *woman_in_apron_setup_data;
#define woman_in_apron_setup ((const struct object_setup *)woman_in_apron_setup_data)
/* what the rabbit of stage 2 starts as */
extern const void *rabbit_setup_data;
#define rabbit_setup ((const struct object_setup *)rabbit_setup_data)
/* what the scenery that loops by starts as */
extern const void *looping_scenery_setup_data;
#define looping_scenery_setup ((const struct object_setup *)looping_scenery_setup_data)
/* what the unused walking donut starts as */
extern const void *unused_walking_donut_setup_data;
#define unused_walking_donut_setup ((const struct object_setup *)unused_walking_donut_setup_data)
/* what the unused obstacle starts as */
extern const void *unused_obstacle_setup_data;
#define unused_obstacle_setup ((const struct object_setup *)unused_obstacle_setup_data)
/* what food that jumps out when the scenery is hit starts as */
extern const void *food_jump_out_setup_data;
#define food_jump_out_setup ((const struct object_setup *)food_jump_out_setup_data)
/* what a piece of food on the floor starts as */
extern const void *food_setup_data;
#define food_setup ((const struct object_setup *)food_setup_data)
/* what the girl with food starts as */
extern const void *girl_with_food_setup_data;
#define girl_with_food_setup ((const struct object_setup *)girl_with_food_setup_data)
/* what Sideshow Bob starts as */
extern const void *sideshow_bob_setup_data;
#define sideshow_bob_setup ((const struct object_setup *)sideshow_bob_setup_data)
/* the food Sideshow Bob drops at a player's touch */
extern const void *sideshow_bob_drop_food_child_data;
#define sideshow_bob_drop_food_child ((const struct child_object *)sideshow_bob_drop_food_child_data)
/* what the item an item carrier holds starts as */
extern const void *carried_item_setup_data;
#define carried_item_setup ((const struct object_setup *)carried_item_setup_data)
/* what a bystander starts as */
extern const void *bystander_setup_data;
#define bystander_setup ((const struct object_setup *)bystander_setup_data)
/* how the fireman goon acts: its moves by the player's distance */
extern const void *fireman_goon_setup_enemy_behaviour_data;
#define fireman_goon_setup_enemy_behaviour ((const struct enemy_behaviour *)fireman_goon_setup_enemy_behaviour_data)
/* what a fireman goon starts as: kind, animation, hit box, life and points */
extern const void *fireman_goon_object_setup_data;
#define fireman_goon_object_setup ((const struct object_setup *)fireman_goon_object_setup_data)
/* the missile a fireman goon puts in to throw */
extern const void *fireman_goon_put_in_missile_child_data;
#define fireman_goon_put_in_missile_child ((const struct child_object *)fireman_goon_put_in_missile_child_data)
/* what a fireman goon's missile starts as */
extern const void *fireman_goon_missile_setup_data;
#define fireman_goon_missile_setup ((const struct object_setup *)fireman_goon_missile_setup_data)
/* what Kent Brockman starts as */
extern const void *kent_brockman_setup_data;
#define kent_brockman_setup ((const struct object_setup *)kent_brockman_setup_data)
/* hit box of the one-eared rabbit's body */
extern const void *one_eared_rabbit_body_box_data;
#define one_eared_rabbit_body_box ((const struct hit_box *)one_eared_rabbit_body_box_data)
/* hit box of the one-eared rabbit's strike */
extern const void *one_eared_rabbit_strike_hit_box_data;
#define one_eared_rabbit_strike_hit_box ((const struct hit_box *)one_eared_rabbit_strike_hit_box_data)
/* hit box of the clown on a ball */
extern const void *clown_on_ball_body_box_data;
#define clown_on_ball_body_box ((const struct hit_box *)clown_on_ball_body_box_data)
/* hit box of the clown's blows, as it strikes, jumps and charges */
extern const void *clown_on_ball_strike_box_data;
#define clown_on_ball_strike_box ((const struct hit_box *)clown_on_ball_strike_box_data)
/* hit box of a goon riding a teacup */
extern const void *teacup_goon_body_box_data;
#define teacup_goon_body_box ((const struct hit_box *)teacup_goon_body_box_data)
/* hit box of a teacup goon as it leaps off and as it charges */
extern const void *teacup_goon_leap_off_box_data;
#define teacup_goon_leap_off_box ((const struct hit_box *)teacup_goon_leap_off_box_data)
/* how the one-eared rabbit acts: its moves by the player's distance */
extern const void *one_eared_rabbit_behaviour_data;
#define one_eared_rabbit_behaviour ((const struct enemy_behaviour *)one_eared_rabbit_behaviour_data)
/* how the clown on a ball acts: its moves by the player's distance */
extern const void *clown_on_ball_start_enemy_behaviour_data;
#define clown_on_ball_start_enemy_behaviour ((const struct enemy_behaviour *)clown_on_ball_start_enemy_behaviour_data)
/* an arm the teacup ride puts in around its hub */
extern const void *teacup_goon_ride_put_in_arms_child_data;
#define teacup_goon_ride_put_in_arms_child ((const struct child_object *)teacup_goon_ride_put_in_arms_child_data)
/* the goon the ride puts in once it is over */
extern const void *teacup_goon_ride_end_child_data;
#define teacup_goon_ride_end_child ((const struct child_object *)teacup_goon_ride_end_child_data)
/* what the teacup ride's hub and its arms start as */
extern const void *teacup_goon_ride_setup_data;
#define teacup_goon_ride_setup ((const struct object_setup *)teacup_goon_ride_setup_data)
/* a goon the ride's arm puts in on a teacup */
extern const void *teacup_goon_ride_arm_put_in_riders_child_data;
#define teacup_goon_ride_arm_put_in_riders_child ((const struct child_object *)teacup_goon_ride_arm_put_in_riders_child_data)
/* what the piece a beaten goon in a teacup sheds starts as */
extern const void *teacup_goon_piece_setup_data;
#define teacup_goon_piece_setup ((const struct object_setup *)teacup_goon_piece_setup_data)
/* the teacup that flies off as its goon is beaten */
extern const void *teacup_goon_beaten_child_data;
#define teacup_goon_beaten_child ((const struct child_object *)teacup_goon_beaten_child_data)
/* what a goon riding a teacup starts as */
extern const void *teacup_goon_setup_data;
#define teacup_goon_setup ((const struct object_setup *)teacup_goon_setup_data)
/* what the one-eared rabbit starts as */
extern const void *one_eared_rabbit_setup_data;
#define one_eared_rabbit_setup ((const struct object_setup *)one_eared_rabbit_setup_data)
/* what a clown's ball that flies up, falls and bursts starts as */
extern const void *clown_ball_setup_data;
#define clown_ball_setup ((const struct object_setup *)clown_ball_setup_data)
/* what the clown on a ball starts as */
extern const void *clown_on_ball_setup_data;
#define clown_on_ball_setup ((const struct object_setup *)clown_on_ball_setup_data)
/* hit box of the caged gorilla's body */
extern const void *caged_gorilla_body_box_data;
#define caged_gorilla_body_box ((const struct hit_box *)caged_gorilla_body_box_data)
/* hit box of the caged gorilla's swipe */
extern const void *caged_gorilla_hit_box_data;
#define caged_gorilla_hit_box ((const struct hit_box *)caged_gorilla_hit_box_data)
/* what the Krustyland bear starts as */
extern const void *krustyland_bear_setup_data;
#define krustyland_bear_setup ((const struct object_setup *)krustyland_bear_setup_data)
/* what the caged gorilla starts as */
extern const void *caged_gorilla_setup_data;
#define caged_gorilla_setup ((const struct object_setup *)caged_gorilla_setup_data)
/* what the buzzing thing that chases a player starts as */
extern const void *buzzing_chaser_setup_data;
#define buzzing_chaser_setup ((const struct object_setup *)buzzing_chaser_setup_data)
/* what a bluebird starts as */
extern const void *bluebird_setup_data;
#define bluebird_setup ((const struct object_setup *)bluebird_setup_data)
/* what a figure that strikes poses starts as, before its spawn's state picks its look */
extern const void *random_pose_figure_setup_data;
#define random_pose_figure_setup ((const struct object_setup *)random_pose_figure_setup_data)
/* what the unused figure with Homer's sprites starts as */
extern const void *unused_homer_object_setup_data;
#define unused_homer_object_setup ((const struct object_setup *)unused_homer_object_setup_data)
/* the lightning bolt a cloud devil drops below itself */
extern const void *cloud_devil_drop_bolt_child_data;
#define cloud_devil_drop_bolt_child ((const struct child_object *)cloud_devil_drop_bolt_child_data)
/* a zombie's hit box with no blow, taken back after its swipe and its leap */
extern const void *zombie_body_box_data;
#define zombie_body_box ((const struct hit_box *)zombie_body_box_data)
/* the blow of a zombie's swipe */
extern const void *zombie_swipe_hit_box_data;
#define zombie_swipe_hit_box ((const struct hit_box *)zombie_swipe_hit_box_data)
/* the blow of a zombie's leap once it starts to come down */
extern const void *zombie_leap_fall_box_data;
#define zombie_leap_fall_box ((const struct hit_box *)zombie_leap_fall_box_data)
/* the ghost on a rope's hit box with no blow: the one it starts with and takes back as it climbs up again */
extern const void *ghost_on_rope_body_box_data;
#define ghost_on_rope_body_box ((const struct hit_box *)ghost_on_rope_body_box_data)
/* the blow of a ghost on a rope while it hangs at the bottom of its drop */
extern const void *ghost_on_rope_drop_box_data;
#define ghost_on_rope_drop_box ((const struct hit_box *)ghost_on_rope_drop_box_data)
/* how a zombie fights: its ranges, attacks and moves */
extern const void *zombie_behaviour_data;
#define zombie_behaviour ((const struct enemy_behaviour *)zombie_behaviour_data)
/* what a wandering zombie starts with: kind, animation, hit box, life and points */
extern const void *wandering_zombie_object_setup_data;
#define wandering_zombie_object_setup ((const struct object_setup *)wandering_zombie_object_setup_data)
/* what a zombie starts with: kind, animation, hit box, life and points */
extern const void *zombie_object_setup_data;
#define zombie_object_setup ((const struct object_setup *)zombie_object_setup_data)
/* what a ghost on a rope starts with: kind, animation, hit box, life and points */
extern const void *ghost_on_rope_object_setup_data;
#define ghost_on_rope_object_setup ((const struct object_setup *)ghost_on_rope_object_setup_data)
/* what a zombie that rises out of the ground starts with: kind, animation, box, life and points */
extern const void *rising_zombie_object_setup_data;
#define rising_zombie_object_setup ((const struct object_setup *)rising_zombie_object_setup_data)
/* how a grabbing zombie fights: its ranges, attacks and moves */
extern const void *grabbing_zombie_behaviour_data;
#define grabbing_zombie_behaviour ((const struct enemy_behaviour *)grabbing_zombie_behaviour_data)
/* what a grabbing zombie starts with: kind, animation, hit box, life and points */
extern const void *grabbing_zombie_object_setup_data;
#define grabbing_zombie_object_setup ((const struct object_setup *)grabbing_zombie_object_setup_data)
/* the lumberjack's hit box with no blow */
extern const void *lumberjack_body_box_data;
#define lumberjack_body_box ((const struct hit_box *)lumberjack_body_box_data)
/* the blow of the lumberjack's axe */
extern const void *lumberjack_axe_swing_box_data;
#define lumberjack_axe_swing_box ((const struct hit_box *)lumberjack_axe_swing_box_data)
/* the gorilla's hit box with no blow */
extern const void *gorilla_body_box_data;
#define gorilla_body_box ((const struct hit_box *)gorilla_body_box_data)
/* the blow of the gorilla's punch */
extern const void *gorilla_punch_hit_box_data;
#define gorilla_punch_hit_box ((const struct hit_box *)gorilla_punch_hit_box_data)
/* the blow of the gorilla's leap, from 8 frames after it takes off until it lands */
extern const void *gorilla_leap_box_data;
#define gorilla_leap_box ((const struct hit_box *)gorilla_leap_box_data)
/* how a lumberjack fights: its ranges, attacks and moves */
extern const void *lumberjack_behaviour_data;
#define lumberjack_behaviour ((const struct enemy_behaviour *)lumberjack_behaviour_data)
/* how a gorilla fights: its ranges, attacks and moves */
extern const void *gorilla_behaviour_data;
#define gorilla_behaviour ((const struct enemy_behaviour *)gorilla_behaviour_data)
/* what a lumberjack starts with: kind, animation, hit box, life and points */
extern const void *lumberjack_object_setup_data;
#define lumberjack_object_setup ((const struct object_setup *)lumberjack_object_setup_data)
/* what a gorilla starts with: kind, animation, hit box, life and points */
extern const void *gorilla_object_setup_data;
#define gorilla_object_setup ((const struct object_setup *)gorilla_object_setup_data)
/* the knight's hit box with no blow */
extern const void *knight_body_box_data;
#define knight_body_box ((const struct hit_box *)knight_body_box_data)
/* the blow of the knight's strike */
extern const void *knight_strike_hit_box_data;
#define knight_strike_hit_box ((const struct hit_box *)knight_strike_hit_box_data)
/* how a knight fights: its ranges, attacks and moves */
extern const void *knight_behaviour_data;
#define knight_behaviour ((const struct enemy_behaviour *)knight_behaviour_data)
/* what a knight leaves behind as its first form falls */
extern const void *knight_fall_child_data;
#define knight_fall_child ((const struct child_object *)knight_fall_child_data)
/* what a knight starts with: kind, animation, hit box, life and points */
extern const void *knight_object_setup_data;
#define knight_object_setup ((const struct object_setup *)knight_object_setup_data)
/* what a cloud devil's lightning bolt starts with: its look and hit box */
extern const void *lightning_bolt_object_setup_data;
#define lightning_bolt_object_setup ((const struct object_setup *)lightning_bolt_object_setup_data)
/* what a cloud devil starts with: kind, animation, hit box, life and points */
extern const void *cloud_devil_object_setup_data;
#define cloud_devil_object_setup ((const struct object_setup *)cloud_devil_object_setup_data)
/* what the shot a belly dancer throws starts as */
extern const void *spark_shot_object_setup_data;
#define spark_shot_object_setup ((const struct object_setup *)spark_shot_object_setup_data)
/* what the belly dancer who throws shots starts as */
extern const void *belly_dancer_thrower_object_setup_data;
#define belly_dancer_thrower_object_setup ((const struct object_setup *)belly_dancer_thrower_object_setup_data)
/* the shot the belly dancer puts in as it throws */
extern const void *belly_dancer_thrower_throw_child_data;
#define belly_dancer_thrower_throw_child ((const struct child_object *)belly_dancer_thrower_throw_child_data)
/* what the walking woman in an apron of stage 4 starts as */
extern const void *walking_woman_in_apron_object_setup_data;
#define walking_woman_in_apron_object_setup ((const struct object_setup *)walking_woman_in_apron_object_setup_data)
/* what Moe starts as in stage 4 */
extern const void *moe_object_setup_data;
#define moe_object_setup ((const struct object_setup *)moe_object_setup_data)
/* what the belly dancer that only watches starts as */
extern const void *belly_dancer_watcher_object_setup_data;
#define belly_dancer_watcher_object_setup ((const struct object_setup *)belly_dancer_watcher_object_setup_data)
/* what Barney standing by starts as */
extern const void *barney_bystander_object_setup_data;
#define barney_bystander_object_setup ((const struct object_setup *)barney_bystander_object_setup_data)
/* what the woman in green who carries an obstacle in on her back starts as */
extern const void *woman_in_green_carrier_object_setup_data;
#define woman_in_green_carrier_object_setup ((const struct object_setup *)woman_in_green_carrier_object_setup_data)
/* the obstacle she carries on her back and then tosses, put in as she picks it up */
extern const void *woman_in_green_carrier_pick_up_child_data;
#define woman_in_green_carrier_pick_up_child ((const struct child_object *)woman_in_green_carrier_pick_up_child_data)
/* hit box of the bouncing thing once it rebounds off the screen's edge */
extern const void *bouncing_prop_bounce_off_edge_box_data;
#define bouncing_prop_bounce_off_edge_box ((const struct hit_box *)bouncing_prop_bounce_off_edge_box_data)
/* hit box of the bouncing thing as it is knocked away */
extern const void *bouncing_prop_bounce_start_box_data;
#define bouncing_prop_bounce_start_box ((const struct hit_box *)bouncing_prop_bounce_start_box_data)
/* what the bouncing prop that comes to the players and hits enemies once knocked or thrown starts as */
extern const void *bouncing_prop_object_setup_data;
#define bouncing_prop_object_setup ((const struct object_setup *)bouncing_prop_object_setup_data)
/* the ninja's hit box with no blow */
extern const void *ninja_body_box_data;
#define ninja_body_box ((const struct hit_box *)ninja_body_box_data)
/* the blow of a ninja's strike as it hops, and of its slash */
extern const void *ninja_hop_strike_and_slash_hit_box_data;
#define ninja_hop_strike_and_slash_hit_box ((const struct hit_box *)ninja_hop_strike_and_slash_hit_box_data)
/* the blow of a ninja's dive at the end of its jump, and of its leap once it bounces off the screen's edge */
extern const void *ninja_jump_attack_dive_box_data;
#define ninja_jump_attack_dive_box ((const struct hit_box *)ninja_jump_attack_dive_box_data)
/* the blow of the strike a ninja makes after crouching: a small box 56 pixels ahead of it and 32 up */
extern const void *ninja_crouch_strike_hit_box_data;
#define ninja_crouch_strike_hit_box ((const struct hit_box *)ninja_crouch_strike_hit_box_data)
/* how the ninja that fights hand to hand fights: its ranges, attacks and moves */
extern const void *ninja_fighter_behaviour_data;
#define ninja_fighter_behaviour ((const struct enemy_behaviour *)ninja_fighter_behaviour_data)
/* how a plain ninja fights: its ranges, attacks and moves */
extern const void *ninja_behaviour_data;
#define ninja_behaviour ((const struct enemy_behaviour *)ninja_behaviour_data)
/* how the ninja that throws stars fights: its ranges, attacks and moves */
extern const void *ninja_thrower_behaviour_data;
#define ninja_thrower_behaviour ((const struct enemy_behaviour *)ninja_thrower_behaviour_data)
/* what a ninja starts with: kind, animation, hit box, life and points */
extern const void *ninja_object_setup_data;
#define ninja_object_setup ((const struct object_setup *)ninja_object_setup_data)
/* the second ninja that one ninja splits into */
extern const void *ninja_split_child_data;
#define ninja_split_child ((const struct child_object *)ninja_split_child_data)
/* the star a ninja lets go of as it throws */
extern const void *ninja_throw_release_child_data;
#define ninja_throw_release_child ((const struct child_object *)ninja_throw_release_child_data)
/* what a ninja's star starts with: its look, hit box and life */
extern const void *ninja_star_object_setup_data;
#define ninja_star_object_setup ((const struct object_setup *)ninja_star_object_setup_data)
/* hit box of a piece of the robot as it flies thrown */
extern const void *robot_scrap_throw_box_data;
#define robot_scrap_throw_box ((const struct hit_box *)robot_scrap_throw_box_data)
/* what a piece of the robot that bursts starts with, and the scrap it leaves */
extern const void *robot_piece_object_setup_data;
#define robot_piece_object_setup ((const struct object_setup *)robot_piece_object_setup_data)
/* the robot's hit box with no blow */
extern const void *robot_body_box_data;
#define robot_body_box ((const struct hit_box *)robot_body_box_data)
/* the blow of the first half of the robot's punch */
extern const void *robot_punch_first_hit_box_data;
#define robot_punch_first_hit_box ((const struct hit_box *)robot_punch_first_hit_box_data)
/* the blow of the second half of the robot's punch */
extern const void *robot_punch_second_hit_box_data;
#define robot_punch_second_hit_box ((const struct hit_box *)robot_punch_second_hit_box_data)
/* how the robot fights: its ranges, attacks and moves */
extern const void *robot_behaviour_data;
#define robot_behaviour ((const struct enemy_behaviour *)robot_behaviour_data)
/* what a spark of the robot starts with */
extern const void *robot_spark_object_setup_data;
#define robot_spark_object_setup ((const struct object_setup *)robot_spark_object_setup_data)
/* what the robot starts with: kind, animation, hit box, life and points */
extern const void *robot_object_setup_data;
#define robot_object_setup ((const struct object_setup *)robot_object_setup_data)
/* the part the robot launches */
extern const void *robot_launch_part_release_child_data;
#define robot_launch_part_release_child ((const struct child_object *)robot_launch_part_release_child_data)
/* what the part the robot launches starts with */
extern const void *robot_part_object_setup_data;
#define robot_part_object_setup ((const struct object_setup *)robot_part_object_setup_data)
/* what the goon lift itself starts as */
extern const void *goon_lift_object_setup_data;
#define goon_lift_object_setup ((const struct object_setup *)goon_lift_object_setup_data)
/* the first of the lift's two parts, put in as it starts */
extern const void *goon_lift_part_child_1_data;
#define goon_lift_part_child_1 ((const struct child_object *)goon_lift_part_child_1_data)
/* the second of the lift's two parts, put in as it starts */
extern const void *goon_lift_part_child_2_data;
#define goon_lift_part_child_2 ((const struct child_object *)goon_lift_part_child_2_data)
/* the first goon that comes down on the lift */
extern const void *goon_lift_goon_1_data;
#define goon_lift_goon_1 ((const struct child_object *)goon_lift_goon_1_data)
/* the second goon that comes down on the lift */
extern const void *goon_lift_goon_2_data;
#define goon_lift_goon_2 ((const struct child_object *)goon_lift_goon_2_data)
/* what a part of the goon lift starts as */
extern const void *goon_lift_part_object_setup_data;
#define goon_lift_part_object_setup ((const struct object_setup *)goon_lift_part_object_setup_data)
/* the donut's hit box with no blow */
extern const void *donut_body_box_data;
#define donut_body_box ((const struct hit_box *)donut_body_box_data)
/* the blow of the donut as it rolls */
extern const void *donut_roll_go_box_data;
#define donut_roll_go_box ((const struct hit_box *)donut_roll_go_box_data)
/* how the donut fights: its ranges, attacks and moves */
extern const void *donut_behaviour_data;
#define donut_behaviour ((const struct enemy_behaviour *)donut_behaviour_data)
/* what the donut starts with: kind, animation, hit box, life and points */
extern const void *donut_object_setup_data;
#define donut_object_setup ((const struct object_setup *)donut_object_setup_data)
/* the small donut the donut throws */
extern const void *donut_throw_release_child_data;
#define donut_throw_release_child ((const struct child_object *)donut_throw_release_child_data)
/* what the small thrown donut starts with: its look, hit box and life */
extern const void *donut_shot_object_setup_data;
#define donut_shot_object_setup ((const struct object_setup *)donut_shot_object_setup_data)
/* what a flying saxophone starts with: kind, animation, hit box, life and points */
extern const void *flying_saxophone_object_setup_data;
#define flying_saxophone_object_setup ((const struct object_setup *)flying_saxophone_object_setup_data)
/* what a shot of the flying saxophone starts with: its look, hit box and life */
extern const void *flying_saxophone_shot_object_setup_data;
#define flying_saxophone_shot_object_setup ((const struct object_setup *)flying_saxophone_shot_object_setup_data)
/* the hit box of stage 6's boss while it does not attack */
extern const void *dreamland_boss_body_box_data;
#define dreamland_boss_body_box ((const struct hit_box *)dreamland_boss_body_box_data)
/* the hit box of stage 6's boss as it drops, charges or bounces on the players */
extern const void *dreamland_boss_attack_box_data;
#define dreamland_boss_attack_box ((const struct hit_box *)dreamland_boss_attack_box_data)
/* the hit box of stage 6's boss once it has burst into balls */
extern const void *dreamland_boss_defeat_burst_box_data;
#define dreamland_boss_defeat_burst_box ((const struct hit_box *)dreamland_boss_defeat_burst_box_data)
/* the hit box a spat ball takes as its time runs out after landing, for its burst */
extern const void *boss_ball_land_box_data;
#define boss_ball_land_box ((const struct hit_box *)boss_ball_land_box_data)
/* what stage 6's boss starts with as it is set up */
extern const void *dreamland_boss_object_setup_data;
#define dreamland_boss_object_setup ((const struct object_setup *)dreamland_boss_object_setup_data)
/* the shadow put under stage 6's boss as it takes the look of its second form */
extern const void *dreamland_boss_second_change_flash_child_data;
#define dreamland_boss_second_change_flash_child ((const struct child_object *)dreamland_boss_second_change_flash_child_data)
/* the ball the third form of stage 6's boss spits */
extern const void *dreamland_boss_spit_ball_child_data;
#define dreamland_boss_spit_ball_child ((const struct child_object *)dreamland_boss_spit_ball_child_data)
/* the first piece of the chain of balls, which stage 6's boss puts out in its last form and holds */
extern const void *dreamland_boss_put_out_chain_child_data;
#define dreamland_boss_put_out_chain_child ((const struct child_object *)dreamland_boss_put_out_chain_child_data)
/* what a spat ball starts with */
extern const void *boss_ball_object_setup_data;
#define boss_ball_object_setup ((const struct object_setup *)boss_ball_object_setup_data)
/* the puff of trail a spat ball leaves behind every other frame */
extern const void *boss_ball_fly_out_child_data;
#define boss_ball_fly_out_child ((const struct child_object *)boss_ball_fly_out_child_data)
/* what a puff of a ball's trail starts with */
extern const void *boss_ball_trail_object_setup_data;
#define boss_ball_trail_object_setup ((const struct object_setup *)boss_ball_trail_object_setup_data)
/* what the shadow of stage 6's boss starts with */
extern const void *dreamland_boss_shadow_object_setup_data;
#define dreamland_boss_shadow_object_setup ((const struct object_setup *)dreamland_boss_shadow_object_setup_data)
/* the chain of balls the object that only holds a chain puts out */
extern const void *chain_holder_put_out_chain_child_data;
#define chain_holder_put_out_chain_child ((const struct child_object *)chain_holder_put_out_chain_child_data)
/* what an object that holds a chain of balls and watches the players starts with */
extern const void *chain_holder_object_setup_data;
#define chain_holder_object_setup ((const struct object_setup *)chain_holder_object_setup_data)
/* what the first piece and the links of the chain of balls start with */
extern const void *dreamland_boss_chain_object_setup_data;
#define dreamland_boss_chain_object_setup ((const struct object_setup *)dreamland_boss_chain_object_setup_data)
/* a byte for each piece of the chain, from the first to the head: its look, and 0x80 for one that keeps its own
   flags */
extern const void *dreamland_boss_chain_link_parameters_data;
#define dreamland_boss_chain_link_parameters ((const uint8_t *)dreamland_boss_chain_link_parameters_data)
/* what the head of the chain of balls starts with */
extern const void *dreamland_boss_chain_head_object_setup_data;
#define dreamland_boss_chain_head_object_setup ((const struct object_setup *)dreamland_boss_chain_head_object_setup_data)
/* the stretch of path the chain's head starts on; it goes on to further stretches and does not come back to this one */
extern const void *dreamland_boss_first_swing_path_data;
#define dreamland_boss_first_swing_path ((const struct path_step *)dreamland_boss_first_swing_path_data)
/* the path the chain's head is put on as its boss is beaten: the same swing it starts with, repeated until the chain
   pops */
extern const void *dreamland_boss_beaten_path_data;
#define dreamland_boss_beaten_path ((const struct path_step *)dreamland_boss_beaten_path_data)
/* what the kid in sunglasses starts as */
extern const void *kid_in_sunglasses_setup_data;
#define kid_in_sunglasses_setup ((const struct object_setup *)kid_in_sunglasses_setup_data)
/* what the doors of a car that enemies come out of start as */
extern const void *car_doors_setup_data;
#define car_doors_setup ((const struct object_setup *)car_doors_setup_data)
/* what a glass door that lets enemies out starts as */
extern const void *door_glass_setup_data;
#define door_glass_setup ((const struct object_setup *)door_glass_setup_data)
/* who comes out of the glass doors, one list for each opening; each comes only with more players in the stage than
   its number */
extern const void *door_glass_enemy_lists_data;
#define door_glass_enemy_lists ((const struct let_out **)door_glass_enemy_lists_data)
/* what a shop door that lets enemies out starts as */
extern const void *door_shop_setup_data;
#define door_shop_setup ((const struct object_setup *)door_shop_setup_data)
/* who comes out of the shop doors, one list for each opening; each comes only with more players in the stage than
   its number */
extern const void *door_shop_enemy_lists_data;
#define door_shop_enemy_lists ((const struct let_out **)door_shop_enemy_lists_data)
/* what a street door that lets enemies out starts as */
extern const void *door_street_setup_data;
#define door_street_setup ((const struct object_setup *)door_street_setup_data)
/* who comes out of the street doors, one list for each opening; each comes only with more players in the stage than
   its number */
extern const void *door_street_enemy_lists_data;
#define door_street_enemy_lists ((const struct let_out **)door_street_enemy_lists_data)
/* where a thing is from the player as it picks it up, by character: pixels along the screen and up */
extern const void *carry_offsets_picking_up_data;
#define carry_offsets_picking_up ((const struct carried_offset *)carry_offsets_picking_up_data)
/* two jump attacks, high and near the floor: hit, gravity, up speed and x speed to the right and left */
extern const void *player_jump_attack_settings_data;
#define player_jump_attack_settings ((const uint16_t *)player_jump_attack_settings_data)
/* where the thing is from the player as it winds up its throw, by character: along the screen and up */
extern const void *carry_offsets_throwing_data;
#define carry_offsets_throwing ((const struct carried_offset *)carry_offsets_throwing_data)
/* where the thing leaves the player's hands as it is thrown, by character: along the screen and up */
extern const void *throw_release_offsets_data;
#define throw_release_offsets ((const struct carried_offset *)throw_release_offsets_data)
/* added to the player's height to place the spark of a blow it gives on the floor */
extern const void *hit_spark_height_data;
#define hit_spark_height ((const uint8_t *)hit_spark_height_data)
/* added to the player's height to place the spark of a blow it gives from the air */
extern const void *hit_spark_height_in_air_data;
#define hit_spark_height_in_air ((const uint8_t *)hit_spark_height_in_air_data)
/* where a thing carried is from a player who stands, jumps or falls, by its kind and the character */
extern const void *carry_offsets_still_data;
#define carry_offsets_still ((const struct xz_offset *)carry_offsets_still_data)
/* where a thing carried is from a player who walks, by its kind and the character */
extern const void *carry_offsets_walking_data;
#define carry_offsets_walking ((const struct xz_offset *)carry_offsets_walking_data)
/* speeds by the joystick of a team on the frames one of the two presses attack in moves 0 and 1; a team that only
   walks uses player_walk_velocities */
extern const void *team_attack_move_velocities_data;
#define team_attack_move_velocities ((const struct velocity *)team_attack_move_velocities_data)
/* the speech balloon stage 8's first boss puts above itself as it speaks */
extern const void *stage_8_boss_speak_child_data;
#define stage_8_boss_speak_child ((const struct child_object *)stage_8_boss_speak_child_data)
/* a bomb stage 8's first boss throws */
extern const void *stage_8_boss_throw_child_1_data;
#define stage_8_boss_throw_child_1 ((const struct child_object *)stage_8_boss_throw_child_1_data)
/* the bomb put in another list of objects when the bombs' own list is full */
extern const void *stage_8_boss_throw_child_2_data;
#define stage_8_boss_throw_child_2 ((const struct child_object *)stage_8_boss_throw_child_2_data)
/* a throwable that smashes after a while, left where stage 8's first boss stands as it throws from the floor */
extern const void *stage_8_boss_throw_child_3_data;
#define stage_8_boss_throw_child_3 ((const struct child_object *)stage_8_boss_throw_child_3_data)
/* the hit box of stage 8's first boss as it fights */
extern const void *stage_8_boss_box_data;
#define stage_8_boss_box ((const struct boss_box *)stage_8_boss_box_data)
/* the hit box of stage 8's first boss from the end of the wind-up of its close attack */
extern const void *stage_8_boss_wind_up_box_data;
#define stage_8_boss_wind_up_box ((const struct boss_box *)stage_8_boss_wind_up_box_data)
/* the box inside which a bomb's blast hits */
extern const void *stage_8_boss_bomb_blast_box_data;
#define stage_8_boss_bomb_blast_box ((const struct boss_box *)stage_8_boss_bomb_blast_box_data)
/* the looks of Mr. Burns' robot by number: the set of pictures and the animation of each form and action */
extern const void *burns_robot_animations_data;
#define burns_robot_animations ((const struct story_kind_operands *)burns_robot_animations_data)
/* the object stage 4's boss puts in as it starts and keeps for the stage's story */
extern const void *football_player_child_data;
#define football_player_child ((const struct child_object *)football_player_child_data)
/* the hit box of stage 4's boss, set each time it goes back to standing */
extern const void *football_player_box_data;
#define football_player_box ((const struct boss_box *)football_player_box_data)
/* the health at or below which a blow beats stage 4's boss, by the players in the game */
extern const void *football_player_beaten_vitality_data;
#define football_player_beaten_vitality ((const uint8_t *)football_player_beaten_vitality_data)
/* the health between one shade of stage 4's boss and the next, by the players in the game */
extern const void *football_player_gauge_healths_data;
#define football_player_gauge_healths ((const uint8_t *)football_player_gauge_healths_data)
/* the football stage 4's boss throws */
extern const void *football_player_throw_child_data;
#define football_player_throw_child ((const struct child_object *)football_player_throw_child_data)
/* the first piece of the line its charge puts in */
extern const void *football_player_charge_child_data;
#define football_player_charge_child ((const struct child_object *)football_player_charge_child_data)
/* the hit box of a thrown football */
extern const void *football_box_data;
#define football_box ((const struct boss_box *)football_box_data)
/* the hit box of the pieces of the line that hurt: the first, fourth and seventh */
extern const void *football_line_piece_box_data;
#define football_line_piece_box ((const struct boss_box *)football_line_piece_box_data)
/* the next piece a piece of the charge's line puts in */
extern const void *football_line_piece_child_data;
#define football_line_piece_child ((const struct child_object *)football_line_piece_child_data)
/* a third batch of cage parts, asked for when the other two have filled the 11, so that none is put in */
extern const void *bear_start_child_1_data;
#define bear_start_child_1 ((const struct child_object *)bear_start_child_1_data)
/* a part of the cage of the first batch: eight asked for among the enemies, where the bear holds one place, so at
   most seven go in */
extern const void *bear_start_child_2_data;
#define bear_start_child_2 ((const struct child_object *)bear_start_child_2_data)
/* a part of the cage of the second batch, in list 1: as many as the first batch left short of eleven */
extern const void *bear_start_child_3_data;
#define bear_start_child_3 ((const struct child_object *)bear_start_child_3_data)
/* the hit box of the bear as it walks and stands */
extern const void *bear_box_data;
#define bear_box ((const struct boss_box *)bear_box_data)
/* a boulder the bear's steps and falls bring down */
extern const void *bear_boulder_child_1_data;
#define bear_boulder_child_1 ((const struct child_object *)bear_boulder_child_1_data)
/* the boulder with parameter 1, brought down now and then while the bear's health is under 32 or 128 and up */
extern const void *bear_boulder_child_2_data;
#define bear_boulder_child_2 ((const struct child_object *)bear_boulder_child_2_data)
/* the health at or below which a blow beats the bear, by the players in the game */
extern const void *bear_beaten_vitality_data;
#define bear_beaten_vitality ((const uint8_t *)bear_beaten_vitality_data)
/* the health between one shade of the bear and the next, by the players in the game */
extern const void *bear_gauge_healths_data;
#define bear_gauge_healths ((const uint8_t *)bear_gauge_healths_data)
/* the bear's walking speed by half the game's rank, in 1/32 of a pixel a frame */
extern const void *bear_walk_speeds_data;
#define bear_walk_speeds ((const uint8_t *)bear_walk_speeds_data)
/* the hit box of the bear as it charges */
extern const void *bear_charge_box_data;
#define bear_charge_box ((const struct boss_box *)bear_charge_box_data)
/* the burst put by the beaten bear as it changes into a fat goon */
extern const void *bear_change_child_data;
#define bear_change_child ((const struct child_object *)bear_change_child_data)
/* the second of stage 3's bosses, which the first puts in */
extern const void *stage_3_boss_child_data;
#define stage_3_boss_child ((const struct child_object *)stage_3_boss_child_data)
/* the speech balloon over the first of stage 3's bosses as it arrives */
extern const void *stage_3_boss_arrive_child_data;
#define stage_3_boss_arrive_child ((const struct child_object *)stage_3_boss_arrive_child_data)
/* the hit box of a stage 3 boss as it walks: the second's, then the first's, then the first's carrying the other */
extern const void *stage_3_boss_box_data;
#define stage_3_boss_box ((const struct boss_box *)stage_3_boss_box_data)
/* the hit box of a stage 3 boss as it attacks: the second's, then the first's, then the first's carrying the other */
extern const void *stage_3_boss_attack_box_data;
#define stage_3_boss_attack_box ((const struct boss_box *)stage_3_boss_attack_box_data)
/* set as the first boss takes the other up and at once replaced by the third box of stage_3_boss_box, so no hit is
   checked with it */
extern const void *stage_3_bosses_joined_box_data;
#define stage_3_bosses_joined_box ((const struct boss_box *)stage_3_bosses_joined_box_data)
/* the hit box of the first boss in its follow-up strike */
extern const void *stage_3_boss_strike_box_data;
#define stage_3_boss_strike_box ((const struct boss_box *)stage_3_boss_strike_box_data)
/* the health at or below which a blow beats a stage 3 boss, by the players in the game */
extern const void *stage_3_boss_beaten_vitality_data;
#define stage_3_boss_beaten_vitality ((const uint8_t *)stage_3_boss_beaten_vitality_data)
/* walking speed of the first stage 3 boss by half the game's rank, in 1/32 of a pixel a frame; the speed across is
   doubled as it walks */
extern const void *stage_3_boss_walk_speeds_1_data;
#define stage_3_boss_walk_speeds_1 ((const uint8_t *)stage_3_boss_walk_speeds_1_data)
/* walking speed of the second stage 3 boss by half the game's rank, in 1/32 of a pixel a frame; the speed across is
   doubled as it walks */
extern const void *stage_3_boss_walk_speeds_2_data;
#define stage_3_boss_walk_speeds_2 ((const uint8_t *)stage_3_boss_walk_speeds_2_data)
/* hit box of Marge's cloud as it waits and takes blows */
extern const void *marge_cloud_box_data;
#define marge_cloud_box ((const struct boss_box *)marge_cloud_box_data)
/* hit box of Marge's cloud as it attacks */
extern const void *marge_cloud_attack_box_data;
#define marge_cloud_attack_box ((const struct boss_box *)marge_cloud_attack_box_data)
/* the health at or under which a blow finishes Marge's cloud, by the number of players */
extern const void *marge_cloud_beaten_vitality_data;
#define marge_cloud_beaten_vitality ((const uint8_t *)marge_cloud_beaten_vitality_data)
/* four orders of 4, one picked at random: how many of the script's height steps are added to the height of each
   player it lines up */
extern const void *player_line_up_orders_data;
#define player_line_up_orders ((const uint8_t *)player_line_up_orders_data)
/* where each of the four players stands from the place a script puts them at */
extern const void *story_player_place_offsets_data;
#define story_player_place_offsets ((const struct story_player_offset *)story_player_place_offsets_data)
/* for each scene, the screen heights the players have to pass to push the view up or down */
extern const void *story_scene_settings_data;
#define story_scene_settings ((const uint8_t *)story_scene_settings_data)
/* the picture the attract's opening zooms, with where it goes */
extern const void *attract_opening_picture_data;
#define attract_opening_picture ((const struct attract_picture *)attract_opening_picture_data)
/* the moving picture of the attract's scene before Bart's profile, with where it starts */
extern const void *attract_bart_scene_picture_data;
#define attract_bart_scene_picture ((const struct attract_picture *)attract_bart_scene_picture_data)
/* the picture of the attract's scene before Homer's profile, with where it goes */
extern const void *attract_homer_scene_picture_data;
#define attract_homer_scene_picture ((const struct attract_picture *)attract_homer_scene_picture_data)
/* the first of the two pictures of the attract's scene before Lisa's profile, with where it goes */
extern const void *attract_lisa_scene_picture_1_data;
#define attract_lisa_scene_picture_1 ((const struct attract_picture *)attract_lisa_scene_picture_1_data)
/* the second of the two pictures of the attract's scene before Lisa's profile, with where it goes */
extern const void *attract_lisa_scene_picture_2_data;
#define attract_lisa_scene_picture_2 ((const struct attract_picture *)attract_lisa_scene_picture_2_data)
/* the second of the four still pictures of the attract's scene before Marge's profile, with where it goes */
extern const void *attract_marge_scene_picture_2_data;
#define attract_marge_scene_picture_2 ((const struct attract_picture *)attract_marge_scene_picture_2_data)
/* the first of the four still pictures of the attract's scene before Marge's profile, with where it goes */
extern const void *attract_marge_scene_picture_1_data;
#define attract_marge_scene_picture_1 ((const struct attract_picture *)attract_marge_scene_picture_1_data)
/* the picture that crosses the attract's scene before Marge's profile, with where it starts */
extern const void *attract_marge_scene_moving_picture_data;
#define attract_marge_scene_moving_picture ((const struct attract_picture *)attract_marge_scene_moving_picture_data)
/* the second of the three pictures of the attract's leap scene, with where it goes */
extern const void *attract_leap_picture_2_data;
#define attract_leap_picture_2 ((const struct attract_picture *)attract_leap_picture_2_data)
/* the third of the four still pictures of the attract's scene before Marge's profile, with where it goes */
extern const void *attract_marge_scene_picture_3_data;
#define attract_marge_scene_picture_3 ((const struct attract_picture *)attract_marge_scene_picture_3_data)
/* the fourth of the four still pictures of the attract's scene before Marge's profile, with where it goes */
extern const void *attract_marge_scene_picture_4_data;
#define attract_marge_scene_picture_4 ((const struct attract_picture *)attract_marge_scene_picture_4_data)
/* the first of the three pictures of the attract's leap scene, the one that rises, with where it starts */
extern const void *attract_leap_picture_1_data;
#define attract_leap_picture_1 ((const struct attract_picture *)attract_leap_picture_1_data)
/* the third of the three pictures of the attract's leap scene, with where it goes */
extern const void *attract_leap_picture_3_data;
#define attract_leap_picture_3 ((const struct attract_picture *)attract_leap_picture_3_data)
/* the two pictures of Bart's profile and where each starts: attract_profile_place */
extern const void *attract_bart_profile_pictures_data;
#define attract_bart_profile_pictures ((const struct attract_picture *)attract_bart_profile_pictures_data)
/* the two pictures of Homer's profile and where each starts */
extern const void *attract_homer_profile_pictures_data;
#define attract_homer_profile_pictures ((const struct attract_picture *)attract_homer_profile_pictures_data)
/* the two pictures of Lisa's profile and where each starts */
extern const void *attract_lisa_profile_pictures_data;
#define attract_lisa_profile_pictures ((const struct attract_picture *)attract_lisa_profile_pictures_data)
/* the two pictures of Marge's profile and where each starts */
extern const void *attract_marge_profile_pictures_data;
#define attract_marge_profile_pictures ((const struct attract_picture *)attract_marge_profile_pictures_data)
/* the two pictures of Maggie's profile and where each starts, put in with Marge's */
extern const void *attract_maggie_profile_pictures_data;
#define attract_maggie_profile_pictures ((const struct attract_picture *)attract_maggie_profile_pictures_data)
/* blank picture that erases a digit of the continue's countdown */
extern const void *continue_count_blank_picture_data;
#define continue_count_blank_picture ((const uint8_t *)continue_count_blank_picture_data)
/* picture of the word CONTINUE? as the continue is offered */
extern const void *continue_picture_data;
#define continue_picture ((const uint8_t *)continue_picture_data)
/* picture of the words GAME OVER */
extern const void *game_over_picture_data;
#define game_over_picture ((const uint8_t *)game_over_picture_data)
/* picture of the label of the credits, at the bottom of the screen */
extern const void *credit_picture_data;
#define credit_picture ((const uint8_t *)credit_picture_data)
/* the colours loaded at start into the palettes from 64 on */
extern const void *palette_sets_0_1_data;
#define palette_sets_0_1 ((const uint16_t *)palette_sets_0_1_data)
/* the colours loaded at start into the palettes from 80 on */
extern const void *palette_sets_0_2_data;
#define palette_sets_0_2 ((const uint16_t *)palette_sets_0_2_data)
/* the colours loaded at start into the palettes from 32 on */
extern const void *palette_sets_0_0_data;
#define palette_sets_0_0 ((const uint16_t *)palette_sets_0_0_data)
/* the colours loaded at start into the first 15 palettes */
extern const void *palette_sets_0_3_data;
#define palette_sets_0_3 ((const uint16_t *)palette_sets_0_3_data)
/* PLAYER as the test mode's options page prints it after the number of players */
extern const void *test_text_player_data;
#define test_text_player ((const uint8_t *)test_text_player_data)
/* COIN as the test mode prints it in a coin setting */
extern const void *test_text_coin_data;
#define test_text_coin ((const uint8_t *)test_text_coin_data)
/* CREDIT as the test mode prints it in a coin setting */
extern const void *test_text_credit_data;
#define test_text_credit ((const uint8_t *)test_text_credit_data)
/* the test mode's word for a screen that is not turned over */
extern const void *test_text_normal_data;
#define test_text_normal ((const uint8_t *)test_text_normal_data)
/* the test mode's word for one-channel sound */
extern const void *test_text_monaural_data;
#define test_text_monaural ((const uint8_t *)test_text_monaural_data)
/* the test mode's word for two-channel sound */
extern const void *test_text_stereo_data;
#define test_text_stereo ((const uint8_t *)test_text_stereo_data)
/* the text the test mode prints when the settings go back to the factory's */
extern const void *test_text_factory_setting_data;
#define test_text_factory_setting ((const uint8_t *)test_text_factory_setting_data)
/* the test mode's words for a screen turned over */
extern const void *test_text_upside_down_data;
#define test_text_upside_down ((const uint8_t *)test_text_upside_down_data)
/* ON as the test mode prints it: test_print_off_on */
extern const void *test_text_on_data;
#define test_text_on ((const uint8_t *)test_text_on_data)
/* OFF as the test mode prints it: test_print_off_on */
extern const void *test_text_off_data;
#define test_text_off ((const uint8_t *)test_text_off_data)
/* the high score table the game starts with: 10 lines of 8 bytes, the initials, the score and the icon */
extern const void *default_high_scores_data;
#define default_high_scores ((const uint8_t *)default_high_scores_data)
/* the sound commands of each scene's music, by the part of the stage */
extern const void *stage_music_lists_data;
#define stage_music_lists ((const uint16_t **)stage_music_lists_data)
/* the same for the music after a continue */
extern const void *resumed_stage_music_lists_data;
#define resumed_stage_music_lists ((const uint16_t **)resumed_stage_music_lists_data)
/* what the effect drawn with the fireman goon's pictures, shown once, starts as */
extern const void *beaten_enemy_effect_setup_data;
#define beaten_enemy_effect_setup ((const struct object_setup *)beaten_enemy_effect_setup_data)
/* the effect, drawn with the fireman goon's pictures, that a beaten teacup goon and a fallen ghost on a rope put in */
extern const void *beaten_enemy_effect_child_data;
#define beaten_enemy_effect_child ((const struct child_object *)beaten_enemy_effect_child_data)



/* The two seats of the game where each player chooses a character. What a player has of its own is then by its seat (its state,
   its score, its play status, its counters, its coin slot, its initials) or by its character (its lives, its life, its object,
   its controls, its bit in players_playing): of the four there are of each, the first two are the seats' */
#define SEATS 2
#define NO_CHARACTER 0xFF
#define NO_SEAT 0xFF

#define BUTTON_START 0x80
#define FOOD_JUMP_OUT_VANISHING 7    /* ... and the puff that the later program makes then */
#define GAME_START_SHOW_CHOICES 2    /* a step of the game's start, after the others */

/* A blow after the others of an enemy, and what it does to it (game_rules.knock_far) */
#define HIT_KNOCK_FAR 0x15
#define ENEMY_KNOCKED_FORWARD_FAR 13
#define ENEMY_KNOCKED_BACK_FAR 14

/* What is given for an enemy, by its entry of score_additions, where each gives its own (game_rules.score_by_enemy) */
#define POINTS_3 3
#define POINTS_5 4
#define POINTS_10 5
#define POINTS_20 6
#define POINTS_30 7
#define POINTS_50 8
#define POINTS_100 9
#define POINTS_200 10

/* The objects that only game_rules.hidden_items puts in, by their type */
#define OBJECT_TYPE_SCENERY_DROPPER 85
#define OBJECT_TYPE_POPPED_FOOD 86
#define OBJECT_TYPE_FOOD_ROCK 87
#define OBJECT_TYPE_RELEASED_ITEM 88
#define OBJECT_TYPE_HIDDEN_ITEM 89
#define OBJECT_TYPE_BOMB 90
#define OBJECT_TYPE_STAGE_8_BOSS_FOOD 92
#define RELEASED_ITEM_FROM_SIDE 14  /* of released_item_records, the one that is thrown in from the left */
#define HIT_BIG_FOOD 0xF9
/* ... the states of a bomb: 1 and 2 lie */
#define BOMB_START 0
#define BOMB_PICK_UP 3
#define BOMB_THROW 4
#define BOMB_FLY 5
#define BOMB_REBOUND 6
/* ... and of a rock with food: 1 stands */
#define FOOD_ROCK_START 0
#define FOOD_ROCK_CARRIED 2
#define FOOD_ROCK_PICK_UP 3
#define FOOD_ROCK_THROWN 4
#define FOOD_ROCK_FLY 5
#define FOOD_ROCK_BREAK 6
/* The health counted at a stage's end (game_rules.vital_bonus): a story's operation, and the steps of it, in frames */
#define STORY_ACTOR_COUNT_VITALITY 38
#define STAGE_8_END_CROWD 5
/* The steps of a Maggie of the name entry (game_rules.longer_ending) */
#define MAGGIE_WALKS 0
#define MAGGIE_STOPS 1
#define MAGGIE_JUMPS 2
#define MAGGIE_STANDS 3
#define SOUND_MAGGIE_JUMPS 0x4800
#define VITAL_BONUS_START 1
#define VITAL_BONUS_COUNT 32
#define VITAL_BONUS_END 128
#define SOUND_VITAL_BONUS 0x3B01
#define RUNNING_ANIMAL_FALLING 0xFD  /* a thrown animal that falls into a pit (game_rules.object_details) */
#define PLAYER_CHOOSING 6         /* a seat's state, after the players' ones */
#define GAME_CHOOSING_PHASE 5     /* a phase of the game, after the others: a player who came back chooses a character */
#define SOUND_CURSOR 0x3901
#define SOUND_CHARACTER_CHOSEN 0x3F18    /* Marge's, and the others' after it */

/* A portrait of the screen where the seats choose: who has it, and what it does once it is under a hand */
#define PORTRAIT_FREE 0
#define PORTRAIT_UNDER_CURSOR 1
#define PORTRAIT_TAKEN 2
#define PORTRAIT_TURNS 0
#define PORTRAIT_BLINKS 1
#define PORTRAIT_BLINKING 2

/* the controls of a seat */
struct seat_input
{
	uint8_t now;      /* the buttons and the joystick held this frame */
	uint8_t last;     /* ... and the frame before */
	uint8_t pressed;  /* those pressed now */
};

/* the two seats, and who has which character (game_rules.choose_character) */
struct game_seats
{
	struct seat_input inputs[SEATS];   /* their controls */
	uint8_t characters[SEATS];         /* the character of each: NO_CHARACTER, or a player's number */
	uint8_t chosen_characters[SEATS];  /* the one it had last, which its next choice starts from */
	uint8_t of_characters[4];          /* the seat that has each character: NO_SEAT, or 0 or 1 */
	uint8_t characters_taken;          /* the characters that a seat plays or has its cursor on, a bit each */
	uint8_t playing;                   /* the seats that play, a bit each */
	uint8_t bonus_places[4];           /* in the bonuses, the place from the left of each character: the seats' are the first ones */
	uint8_t bonus_characters[4];       /* ... and the character of each place */
	uint8_t seconds_to_choose;         /* what is left of the seconds to choose at the game's start */
};

/* what a stage's title card counts (game_rules.later_fixes) */
struct title_card_counts
{
	uint8_t frames;                    /* how many it has been up */
	uint8_t picture_wait;              /* what is left until stage 7's second picture */
};

/* what the Maggies of the name entry jump by (game_rules.longer_ending) */
struct maggie_jumps
{
	uint8_t letter_chosen;             /* not 0 in the frame that a player has chosen a letter in */
	uint8_t heard;                     /* not 0 once one of them has jumped with its sound */
};

/* a place of the floor: x across, y in depth, and z, how high over it */
struct place
{
	uint16_t x;  /* across */
	int16_t y;   /* in depth */
	int16_t z;   /* how high over it */
};

/* The game's state */
struct game
{
	/* what a stage has of its own while it runs */
	int16_t back_scroll_line_y;                           /* a player walking toward larger y past this y asks the
	                                                         screen to follow: player_request_scroll */
	uint8_t bonus_2_state;                                /* which step bonus 2 is on (BONUS_2_...) */
	uint8_t bonus_2_timer;                                /* frames left of the step bonus 2 is on: after its set up,
	                                                         its yell and before its results */
	uint8_t bonus_results_state;                          /* which step the bonuses' results are on
	                                                         (BONUS_RESULTS_...): each place in turn, the waits and
	                                                         the point count */
	int16_t front_scroll_line_y;                          /* a player walking toward smaller y past this y asks the
	                                                         screen to follow: player_request_scroll */
	uint8_t bonus_results_timer;                          /* frames to wait before the next step of the bonuses'
	                                                         results */
	int16_t front_others_line_y;                          /* every player in play must be under this y for the screen
	                                                         to follow toward smaller y */
	uint8_t results_last_result;                          /* the result of the players placed last, the next ones
	                                                         being the best under it; 255 before the first */
	uint8_t results_boxes_placed;                         /* how many result boxes have been shown */
	int16_t back_others_line_y;                           /* every player in play must be past this y for the screen
	                                                         to follow toward larger y */
	uint8_t results_place;                                /* the place the next result gets, from 1 */
	struct player_values *running_player_values;          /* the player_variables of the player player_run_all is
	                                                         running */
	uint8_t object_group_count;                           /* how many of a group of objects there are so far: the
	                                                         bear cage's parts phase, the football line's pieces */
	uint8_t players_stop_request;                         /* not 0 stops the players taking controls, as a story or a
	                                                         boss waits for them */
	uint8_t players_idle_count;                           /* how many players stood idle this frame */
	int8_t heavy_object_workers;                          /* how many players are working at a heavy object this
	                                                         frame; with 2 they lift it */
	uint8_t players_all_idle;                             /* 4 once all four are idle while a stop was asked for;
	                                                         stories also write it */
	int16_t stage_8_boss_bomb_random;                     /* a random number for the spread and speed of the stage 8
	                                                         boss's bombs */
	struct object *stage_kept_object;                     /* an object kept to reach it later: a boss's door, the
	                                                         football marker, Krusty's balloon, Mr. Burns, a story's
	                                                         actor */
	uint8_t stage_8_door_order;                           /* written by stage 8's script; stage_8_events passes it,
	                                                         less 1, to the door kept in stage_kept_object */
	struct object *stage_kept_object_2;                   /* a second object kept: a story's actor or the last boss's
	                                                         robot; rising zombies drift toward it */
	uint16_t player_drop_x;                               /* the x where a player dropping in was first tried, to
	                                                         search on from there */
	uint8_t player_balloons_off;                          /* true turns off the balloons of the players' second
	                                                         sprites */

	/* what the objects of a stage count and share */
	struct object *least_attacked_player;
	struct object *nearest_player_found;                  /* the player the last search for the nearest one found,
	                                                         enemy_target_nearest_player's or a boss's
	                                                         find_nearest_player's, kept for when there is none */
	uint8_t stage_player_count;                           /* the players in the game, as taken for the stage's
	                                                         objects */
	uint8_t enemies_present;                              /* how many enemies this frame counted, those whose class
	                                                         is not negative */
	uint8_t attackers_per_player_limit;                   /* how many enemies may go after one player:
	                                                         share_out_attackers */
	uint8_t walk_delay_turn;                              /* counts the enemies that start to walk this frame, each
	                                                         waiting that many frames */
	uint8_t knockdown_turn;                               /* counts down at each hit on an enemy in the air or out of
	                                                         life: even knocks it down, odd sends it flying */
	uint8_t girl_with_food_drop_count;                    /* how many of the girls with food have dropped theirs */
	uint8_t girl_with_food_leave_count;                   /* counts the girls with food as they walk off; with bit 7
	                                                         of each one's parameter it picks the side: the second
	                                                         leaves the same way as the first, left, or right when
	                                                         the partner left first */
	uint8_t ninjas_dismissed;                             /* not 0 once the stage 7 boss falls: the ninjas leave */
	uint8_t rising_scenery_cue;                           /* the frames left of the rising scenery's wait; not 0
	                                                         signals the belly dancer's watcher */
	uint8_t enemies_present_last_frame;                   /* how many enemies there were last frame */
	uint8_t enemies_entered;                              /* how many enemies this frame have finished their
	                                                         entrance; while any, HURRY UP does not count */
	uint8_t police_car_stop_signal;                       /* 192 once the police car has stopped; its doors, the
	                                                         bystanders and the teacup ride wait for it */
	uint8_t enemies_allowed;                              /* how many enemies the stage holds at most; with more, the
	                                                         camera's x is held in most scenes */
	int16_t enemy_walk_speed;                             /* the speed enemies line up in depth at, in 1/256 of a
	                                                         pixel a frame, by the rank */
	uint16_t dreamland_chain_x_offset;                    /* the Dreamland boss's chain's x offset from its holder,
	                                                         -16 to 15, growing 1 a frame while the boss faces left
	                                                         and falling while it faces right */
	uint8_t floor_raise_height;                           /* how many steps of 8 pixels an obstacle raises the floor
	                                                         cells under it */
	uint8_t dreamland_boss_phase_vitality;                /* the vitality at or under which the Dreamland boss goes
	                                                         to its next phase */
	uint8_t hold_both_scrolls;                            /* would hold the camera across and in y at every enemy
	                                                         check; nothing writes it */
	uint8_t enemy_random_number;                          /* a running sum of random bytes: enemy_random gives it */

	/* a scene's */
	uint8_t scene_state;
	struct object *police_car_part_1;                     /* the first of the three objects of the police car of
	                                                         stage 1's closing scene */
	uint8_t scene_substate;                               /* the step within the current step of a scene or of bonus
	                                                         1 */
	uint8_t scene_countdown;                              /* frames left of bonus 1's ready and of stage 6's closing
	                                                         effect; story 1 counts its views in it */
	uint16_t scene_wait;                                  /* frames left before the scene's next step */
	struct object *police_car_part_2;                     /* the second of the three objects of the police car of
	                                                         stage 1's closing scene */
	uint8_t scene_short_wait;                             /* frames left of story 1's current part */
	uint8_t bonus_1_flight_waits[4];                      /* frames each player's balloon waits before flying off, by
	                                                         their place in the results */
	struct palette_job *scene_palette_effect;             /* the palette job of a closing scene's first effect, to
	                                                         stop it */
	uint8_t staff_roll_wait;                              /* frames left before the next name of the staff roll */
	struct object *police_car_part_3;                     /* the third of the three objects of the police car of
	                                                         stage 1's closing scene */
	int16_t scene_layer_a_speed;                          /* how fast story 1 moves layer A in y, in 1/256 of a pixel
	                                                         a frame */
	struct palette_job *scene_second_palette_effect;      /* the palette job of a closing scene's second effect, to
	                                                         stop it */
	uint8_t staff_roll_line;                              /* which line of the staff roll is on the screen */
	union
	{
		uint16_t ending_family_frames;  /* frames counted toward the next animation of the family in the ending */
		uint16_t scene_second_wait;     /* frames left of the step of stage 1's closing scene */
	};
	struct palette_job *story_1_palette_effect;           /* the palette job of story 1's street effect, to stop it */
	uint8_t bonus_1_presses[4];                           /* each player's buttons of this frame in bonus 1's
	                                                         contest, real or played for them */
	uint8_t ending_family_step;                           /* which wait of ending_family_waits the ending is on */
	union
	{
		uint8_t dream_wave_line;     /* the screen line the dream's wave is setting, counting round all 256 */
		uint8_t ending_scroll_wait;  /* frames counted toward the ending's next pixel of rise, 104 each */
	};
	uint8_t dream_wave_phase;                             /* the dream's wave's place in its cycle, 128 to a cycle;
	                                                         it goes 2 back a frame */
	int16_t scene_layer_b_speed;                          /* how fast a scene of stages 7 and 8 moves layer B in y,
	                                                         in 1/256 of a pixel a frame */
	union
	{
		uint8_t bonus_1_balloons_gone;  /* how many balloons have flown off; at 4 bonus 1 goes on */
		uint8_t dream_wave_step;        /* which step the dream's wave, or the closing scene that uses it, is on */
	};
	union
	{
		uint8_t bonus_1_press_sound_frames;  /* frames since bonus 1's last blowing sound; the next needs more than
		                                        32 */
		uint8_t chain_links_moved;           /* how many links of stage 7's chain have taken their place in its
		                                        scene; at 6 it stops */
		uint8_t dream_wave_size;             /* the size of the dream's wave, 0 to 192; its swing is up to half of it
		                                        in pixels */
	};
	union
	{
		uint8_t bonus_1_intro_player;  /* the player whose balloon bonus 1's intro blows to show how */
		uint8_t dream_wave_line_size;  /* the size the dream's wave's lines are being set with */
	};
	uint16_t chain_spacing;                               /* the stage x stage 7's chain is measured from: with its
	                                                         head link 96 past it, the next link starts */
	uint16_t bonus_title_frames;                          /* frames left of a bonus's title */
	struct object *chain_lead_link;                       /* the link of stage 7's chain at its head */
	uint8_t bonus_title_step;                             /* which step of a bonus's title is running */
	struct object *chain_end_link;                        /* the last link of stage 7's chain; where it is stops the
	                                                         chain */
	uint8_t dream_wave_hold_frames;                       /* frames the dream's wave stays at full size before it
	                                                         shrinks */
	uint16_t reunion_spot_x;                              /* where Mr. Burns saw Maggie, across: the reunion of stage
	                                                         8 is laid out from there */
	int16_t reunion_spot_y;                               /* where Mr. Burns saw Maggie, its y: the reunion of stage
	                                                         8 is laid out from there */
	uint16_t reunion_camera_x;                            /* the camera's x as Mr. Burns saw Maggie, for the
	                                                         reunion's layer scroll */
	uint16_t reunion_camera_y;                            /* the camera's y as Mr. Burns saw Maggie, for the
	                                                         reunion's layer scroll */
	uint8_t maggie_rescuer;                               /* who hit Mr. Burns, the player's number in the high 4
	                                                         bits; the reunion turns it into their bit */

	/* the screen's sprites, and the first object of each depth: each leads to the next */
	struct sprite_entry sprites[256];
	struct depth_row depth_rows[192];                     /* the 192 rows of 2 lines of y that objects are linked in
	                                                         to order their sprites */

	/* the entry of the names */
	uint8_t name_entry_state;
	struct name_entry_slot name_entry_records[4];         /* each player's place and the initial they are choosing */
	struct name_initials name_entry_initials[4];          /* each player's three letters as they choose them */
	int16_t name_entry_time;                              /* frames of the name entry so far; it ends at 1,792, and
	                                                         counts again for the linger */
	struct name_entry_rank name_entry_ranking[4];         /* the four players ordered by score, and each one's place
	                                                         in the table */
	uint8_t name_entry_repeat_waits[4];                   /* frames until a held direction moves each player's letter
	                                                         again */

	/* the palettes' jobs */
	struct palette_job palette_job_slots[64];

	/* the floor's height at each cell of layer A */
	uint8_t floor_map[2048];

	/* the game's mode and its steps */
	uint8_t game_mode;
	uint8_t mode_step;                                    /* which step of the game's mode is running: the attract's
	                                                         or the test mode's */
	uint8_t mode_phase;                                   /* the phase within mode_step */
	uint8_t game_step;                                    /* which step of a game or of an attract scene is running:
	                                                         the stories, stages and bonuses in order */
	uint8_t step_phase;                                   /* the phase within game_step */
	uint8_t step_subphase;                                /* the step within step_phase; a stage's title card counts
	                                                         its frames in it */
	uint8_t step_countdown;                               /* frames left of the second picture of stage 7's title;
	                                                         elsewhere it is only written */
	uint8_t attract_timer;                                /* frames left of the attract's current wait: the warnings,
	                                                         the title's notices, the high scores */
	uint8_t page_wait;                                    /* frames left of the current step of the high score page */
	uint16_t scene_timer;                                 /* frames left of the game over or of a bonus's
	                                                         instructions, and what a skip left of them */
	uint16_t step_timer;                                  /* frames left of the portraits, 32 seconds; after a press,
	                                                         64 more */
	uint8_t step_wait;                                    /* frames left of the current step of an attract intro's
	                                                         scene */

	/* the cabinet, its coins and its controls */
	uint8_t cabinet_outputs;
	uint8_t in_attract;                                   /* true while the attract runs: controls are not read, no
	                                                         points, sounds only with attract_sound */
	bool start_again;                                     /* true once the options are left: after the frame the game starts
	                                                         again */
	uint16_t frame_count;                                 /* frames run, for things that blink, take turns or move
	                                                         every few frames */
	struct coin_slot coin_slots[4];                       /* each coin slot: the coins in it, what a credit takes,
	                                                         its counter and its own credits */
	uint16_t credits;                                     /* the credits all players share */
	uint8_t coin_inputs;                                  /* the coin and service switches this frame, a bit set for
	                                                         each closed */
	uint8_t coin_inputs_last;                             /* the coin and service switches of last frame */
	uint8_t coin_inputs_before;                           /* the coin and service switches of the frame before last */
	struct player_input player_controls[4];               /* each player's controls: this frame's, last frame's, the
	                                                         newly pressed and the held */

	/* who plays */
	uint8_t players_playing;
	uint8_t coins_inserted;                               /* coins taken this frame */
	uint8_t sprites_pending;                              /* true until the screen has taken the sprites; the boot
	                                                         waits on it */
	uint8_t player_count;                                 /* the players in the game, at least 1 */
	int16_t random_state;                                 /* where the random number generator is */
	uint8_t players_joined;                               /* a bit for each player joining in at the portraits of a
	                                                         game's start */
	uint8_t layer_clear_pending;                          /* screen clears queued and not done yet; many screens wait
	                                                         for 0 */
	uint8_t demo_number;                                  /* which of the three demos plays next */

	/* a play's */
	uint8_t rank;
	uint8_t rank_time_step;                               /* what time spent adds to the rank, 0 to 5; 0 again when a
	                                                         player dies */
	uint16_t rank_frames;                                 /* frames toward the rank's next time step; 0 again when a
	                                                         life is lost */
	uint8_t scene;                                        /* the scene being played (SCENE_...), by game_step */
	uint8_t gauges_shown;                                 /* true once a game's frame shows the gauges; false in the
	                                                         attract */
	uint8_t difficulty;                                   /* the level of the stage's spawns and enemy limits: the
	                                                         players less 1, plus the difficulty setting */

	/* a stage's */
	uint8_t text_colour;
	uint8_t scene_running;                                /* not 0 while a scene or a stage goes on; 0 ends it */
	const struct spawn *spawn_next;                       /* the next record of the stage's spawns */
	uint8_t map_scene;                                    /* the scene of the map the layers draw (MAP_...) */
	uint8_t map_area;                                     /* which area of that scene's map */
	uint8_t title_card_step;                              /* which step of the stage's title card is running */
	uint8_t skip_wait;                                    /* frames counted in a scene; a button skips it once they
	                                                         pass the wait asked */
	uint8_t objects_frozen;                               /* true while the continue screen holds the objects still */
	uint8_t bonus_seconds;                                /* seconds left of a bonus's timer */
	uint8_t bonus_frames;                                 /* hundredths left of the current second, which go down 2 a
	                                                         frame */
	uint8_t boss_arrived;                                 /* not 0 once the stage's boss is in */
	uint8_t boss_beaten;                                  /* true once the boss is beaten: the enemies stop and the
	                                                         scene's music is left alone */
	uint8_t palette_request_kind;                         /* the kind of the palette job being asked for */
	uint8_t palette_jobs_left;                            /* the job slots left to go through, running them or
	                                                         looking for a free one; 0 none free */
	uint8_t stage_part;                                   /* which part of the stage it is in: it picks the scene's
	                                                         music */
	uint8_t stage_cue;                                    /* set by a story's script or a stage for the stage or the
	                                                         last boss to go on */
	uint8_t stage_cue_timer;                              /* frames left of a wait of stage 3's forest; stage 7's
	                                                         scene waits for it to be 0 */
	uint8_t profile_typed;                                /* letters shown so far of a profile's first text */
	uint8_t profile_alias_typed;                          /* letters shown so far of a profile's second text */
	uint8_t players_present;                              /* the players playing, a bit each, as last noted at a
	                                                         stage's start or at a stage's or bonus's end; the scenes
	                                                         that follow put these in */
	uint16_t sprite_scroll_x;                             /* the x the sprites are placed by; the screen shake moves
	                                                         it */
	uint16_t sprite_scroll_y;                             /* the y the sprites are placed by; Dreamland's scroll
	                                                         moves it */
	uint8_t in_cemetery;                                  /* true once stage 3's cemetery begins: it has its own
	                                                         enemy limits and spawns */
	uint8_t cemetery_layer_offset_step;                   /* which of stage_3_part_2_layer_offsets the cemetery's
	                                                         climb is on */
	uint8_t hurry_up_out;                                 /* true while HURRY UP is out */
	struct object *hurry_up_object;                       /* HURRY UP's object, to free it */
	uint8_t stage_scrolls_on;                             /* whether the camera's entry lets the stage scroll; some
	                                                         bosses come in once it stops */
	uint16_t hurry_up_frames;                             /* frames in a row with nothing going on; at 256 HURRY UP
	                                                         comes out */
	uint8_t screen_shake_frame;                           /* 0 as a shake starts and 1 from then on: the first frame
	                                                         only sets it, every later one steps the shake */
	uint8_t screen_shake_step;                            /* the steps of the shake done */
	uint8_t screen_shake_on;                              /* not 0 while the screen shakes */
	uint8_t screen_shake_kind;                            /* which shake it is, 0 to 2: it picks its length in
	                                                         screen_shake_lengths */
	uint8_t draw_all_layer_edges;                         /* true draws every new column and row in the same frame,
	                                                         not one a frame */
	uint8_t layer_columns_to_draw;                        /* new columns to draw: bit 0 layer B's, bit 1 layer A's,
	                                                         bit 2 the floor map's */
	uint8_t layer_rows_to_draw;                           /* new rows to draw: bit 0 layer B's, bit 1 layer A's, bit
	                                                         2 the floor map's */
	uint8_t layer_columns_on;                             /* whether new columns are drawn as the layers scroll
	                                                         across */
	uint8_t layer_rows_on;                                /* whether new rows are drawn as the layers scroll in y */
	int8_t floor_pattern_offset;                          /* the column of a block's floor pattern being copied to
	                                                         the floor map */
	uint8_t floor_pattern;                                /* the floor pattern of the block being copied */
	uint8_t block_cells_left;                             /* cells left of the column of a block being drawn or
	                                                         copied */
	const struct camera_entry *stage_record_entry;        /* the camera entry of the stage's path the camera is in */
	uint8_t camera_main_layer;                            /* the layer that moves with the camera, 0 A or 1 B; the
	                                                         other moves by the entry's ratio */
	uint8_t camera_x_held;                                /* not 0 stops the players moving the camera across:
	                                                         enemies, bosses and events set it */
	uint8_t camera_y_held;                                /* not 0 stops the players moving the camera in y */
	uint8_t layer_a_edges_on;                             /* whether layer A draws new tiles as it scrolls */
	uint8_t layer_b_edges_on;                             /* whether layer B draws new tiles as it scrolls */
	uint8_t stage_scroll_step;                            /* which step of the stage's own scroll is running, in the
	                                                         cemetery and stages 5 and 7; in stage 6 a frame count
	                                                         that bobs Dreamland */
	uint16_t camera_x;                                    /* how far across the stage the screen is, in pixels */
	uint8_t camera_x_fraction;                            /* the fraction of camera_x, in 1/256 of a pixel */
	uint16_t last_stage_scroll_x;                         /* camera_x of last frame; the objects move back by what it
	                                                         changed */
	uint16_t camera_y;                                    /* how far up the stage the screen is, in pixels */
	uint8_t camera_y_fraction;                            /* the fraction of camera_y, in 1/256 of a pixel */
	uint16_t last_stage_scroll_y;                         /* camera_y of last frame; the objects move by what it
	                                                         changed */
	uint16_t cemetery_scroll;                             /* how far up the cemetery's climb is, in pixels; 1,280 at
	                                                         the top */
	uint8_t cemetery_scroll_fraction;                     /* the fraction of cemetery_scroll, in 1/256 of a pixel */
	uint16_t layer_a_scroll_x;                            /* layer A's x scroll, in pixels */
	uint8_t layer_a_scroll_x_fraction;                    /* the fraction of layer A's x scroll, in 1/256 of a pixel */
	uint16_t layer_a_last_scroll_x;                       /* layer A's x scroll of last frame, to see when a new
	                                                         column comes in */
	uint16_t layer_a_offset_x;                            /* added to layer A's x scroll for the columns being drawn:
	                                                         0 or 352 by the side the camera goes to; the cemetery
	                                                         and Bart's scene of the attract set their own */
	uint16_t layer_a_scroll_y;                            /* layer A's y scroll, in pixels */
	uint8_t layer_a_scroll_y_fraction;                    /* the fraction of layer A's y scroll, in 1/256 of a pixel */
	uint16_t layer_a_last_scroll_y;                       /* layer A's y scroll of last frame, to see when a new row
	                                                         comes in */
	uint16_t layer_a_offset_y;                            /* added to layer A's y scroll for the rows being drawn: 0
	                                                         or 224 by the camera's way; the cemetery sets its own */
	uint16_t layer_a_offset_y2;                           /* added to the y layer A's map is read at; -256 as the
	                                                         camera goes on after the cemetery */
	uint16_t layer_b_scroll_x;                            /* layer B's x scroll, in pixels */
	uint8_t layer_b_scroll_x_fraction;                    /* the fraction of layer B's x scroll, in 1/256 of a pixel */
	uint16_t layer_b_last_scroll_x;                       /* layer B's x scroll of last frame, to see when a new
	                                                         column comes in */
	uint16_t layer_b_offset_x;                            /* added to layer B's x scroll for the columns being drawn:
	                                                         0 or 352 by the side the camera goes to; the cemetery
	                                                         and stage 2 after its boss set their own */
	uint16_t layer_b_scroll_y;                            /* layer B's y scroll, in pixels */
	uint8_t layer_b_scroll_y_fraction;                    /* the fraction of layer B's y scroll, in 1/256 of a pixel */
	uint16_t layer_b_last_scroll_y;                       /* layer B's y scroll of last frame, to see when a new row
	                                                         comes in */
	uint16_t layer_b_offset_y;                            /* added to layer B's y scroll for the rows being drawn: 0
	                                                         or 224, the side the camera goes to */
	uint16_t layer_b_offset_y2;                           /* added to the y layer B's map is read at; only the resets
	                                                         write it */
	int16_t camera_x_speed;                               /* the camera's x move this frame, in 1/256 of a pixel */
	int16_t camera_y_speed;                               /* the camera's y move this frame, in 1/256 of a pixel */
	int16_t cemetery_scroll_speed;                        /* how fast the cemetery climbs, in 1/256 of a pixel a
	                                                         frame; things there take it as z speed */
	int16_t players_push_x;                               /* the x move the players, or a story, ask of the camera
	                                                         this frame, in 1/256 of a pixel */
	int16_t players_push_y;                               /* the y move the players, or a story, ask of the camera
	                                                         this frame, in 1/256 of a pixel */

	/* the queues of the sounds and of the jobs */
	struct queued_sound *sound_queue_write;
	struct queued_sound *sound_queue_read;                /* the next sound command to send */
	struct queued_sound sound_queue[30];                  /* the 30 sound commands waiting, a ring, one sent a frame;
	                                                         FFFF is empty */
	struct queued_job *job_queue_write;                   /* where the next job goes */
	struct queued_job *job_queue_read;                    /* the next job the main loop runs */
	struct queued_job job_queue[30];                      /* the 30 jobs waiting for the main loop, a ring */

	/* what each player has */
	struct player_values player_variables[4];             /* what each player has: lives, health, score, state */
	uint8_t play_statuses[4];                             /* each player's play: out, continuing or playing
	                                                         (PLAY_STATUS_...) */
	struct player_counters player_gauges[4];              /* each player's continue countdown and the step of their
	                                                         gauges' drawing */
	uint8_t continue_seconds;                             /* the continue count on the screen, from 20 */
	uint8_t continue_player;                              /* the player whose countdown the screen follows: the last
	                                                         to run out of lives */
	uint8_t continue_seconds_heard;                       /* the count the last counting sound was for */
	uint8_t continue_frames;                              /* frames gone of the current second of the continue count,
	                                                         60 to a second */

	/* the objects */
	struct object objects[33];

	/* the demo's */
	uint16_t demo_frames;
	struct demo_playback demo_playbacks[4];               /* each player's recorded controls as a demo plays them */

	/* the test mode's */
	uint8_t test_page;
	uint8_t test_page_step;                               /* which step of the test mode's page is running */
	int8_t test_menu_length;                              /* 3 for each line of the test page's menu */
	uint8_t *test_menu_cursor_variable;                   /* the cursor the test page's menu moves, one of the test
	                                                         mode's cursors */
	const uint8_t *test_menu_lines;                       /* the test page's menu lines, 3 bytes each: the cell and
	                                                         the page it goes to */

	/* ... and its cursors */
	uint8_t test_menu_cursor;
	uint8_t test_options_cursor;                          /* the second of the cursors a test page may name for its
	                                                         menu */
	uint8_t test_check_cursor;                            /* the third of the cursors a test page may name for its
	                                                         menu; 0 as a page opens */
	uint8_t test_cursor;                                  /* the cursor of a page that names none of the others; 0 as
	                                                         a page is chosen */
	uint8_t test_cursor_repeat;                           /* frames before a held direction moves the test cursor
	                                                         again */
	uint8_t test_print_down;                              /* not 0 makes test_print go down the screen instead of
	                                                         across */

	/* what a routine leaves for the ones it calls, or finds from them */
	int16_t chain_link_dx;
	uint16_t floor_cell_column;                           /* the floor map column of the last cell floor_cell_at
	                                                         looked up */
	uint8_t map_layer;                                    /* which layer's map block find_map_block gets */
	int16_t orbit_x_offset;                               /* where something going round a centre is from it, across,
	                                                         in pixels: orbit_offset */
	uint16_t palette_request_word;                        /* the number of the palette effect being started */
	uint16_t sprite_text_code;                            /* the picture of the letter print_sprite_letter puts */
	int16_t floor_offset_x;                               /* how far across from the object the floor is looked at,
	                                                         in 1/256 of a pixel */
	uint8_t shade_effect_row;                             /* which row of hurt_effect_rows the boss being shaded
	                                                         takes */
	int16_t chain_link_dz;                                /* how far up or down the next link of the Dreamland boss's
	                                                         chain goes from this one */
	uint8_t high_score_place_found;                       /* the place in the table high_score_rank gives a score, 0
	                                                         to 9, 10 if none */
	int16_t orbit_y_offset;                               /* where something going round a centre is from it, in y,
	                                                         in pixels: orbit_offset */
	uint8_t shade_new_level;                              /* the shade the boss's vitality gives it now: 5 nearly
	                                                         whole, then 4 down to 1 as it falls, 0 with none left */
	uint8_t sprite_code_index;                            /* which of sprite_codes unused_print_sprite_code puts;
	                                                         nothing writes it */
	int16_t floor_offset_y;                               /* how far from the object in y the floor is looked at, in
	                                                         1/256 of a pixel */
	uint8_t bonus_2_player_number;                        /* which player bonus 2 is putting in or showing how to
	                                                         play */
	uint8_t cage_parts_left;                              /* parts of the bear's cage still to put in */
	int16_t camera_scaled_move;                           /* the camera's move that camera_scale_move scales, for the
	                                                         other axis or layer */
	uint8_t chosen_attack;                                /* which attack Mr. Burns' robot starts, 0 the first or 1
	                                                         the second */
	uint8_t entry_player;                                 /* the player the name entry is working on; a count of
	                                                         objects in its loops */
	uint8_t floor_cell_here;                              /* the floor cell under the object check_floor is moving */
	uint8_t new_high_score_initial_1;                     /* the first letter of the score insert_high_score puts in
	                                                         the table */
	uint8_t palette_fade_brightens;                       /* whether the fade job running darkens or brightens */
	uint8_t portrait_animation;                           /* the animation the bonuses' player portraits take */
	uint8_t results_number;                               /* the number a results box's text prints at its percent
	                                                         sign */
	uint8_t story_players_left;                           /* players or actors left in a story's loop over them */
	uint8_t thrown_cell_here;                             /* the floor cell under a carried or thrown obstacle, or
	                                                         its carrier's priority */
	uint8_t turning_direction;                            /* the direction of the boss being turned, 256 to a turn */
	uint8_t zoom_offset_negative;                         /* not 0 when the offset being zoomed is taken from the
	                                                         object instead of added */
	uint8_t bonus_2_player_bits;                          /* the bits of who plays bonus 2, shifted out as each is
	                                                         put in */
	uint8_t bonus_portrait_player;                        /* the player whose portrait is being put in */
	int8_t cage_part_number;                              /* the number of the next part of the bear's cage */
	uint8_t entry_digit_state;                            /* a count that blanks a score's leading zeros */
	uint8_t floor_cell_ahead;                             /* the floor cell where the object check_floor is moving
	                                                         goes next */
	uint8_t new_high_score_initial_2;                     /* the second letter of the score insert_high_score puts in
	                                                         the table */
	uint8_t thrown_cell_ahead;                            /* the floor cell ahead of a carried or thrown obstacle */
	uint8_t balloon_shrinking;                            /* not 0 while the balloon being stretched is shrinking
	                                                         instead of growing */
	int8_t bonus_2_meter_offset;                          /* how far across bonus 2's level meter moves from its
	                                                         place as it hops */
	struct object *chain_head_link;                       /* the object taken for the head of the Dreamland boss's
	                                                         chain, its last piece, while the chain is built */
	uint8_t floor_cell_probe;                             /* the floor cell check_floor is trying against the one
	                                                         under the object, or its priority */
	int8_t frame_sprites_left;                            /* sprites of the object's frame still to write, less 1 */
	int16_t layer_move_x;                                 /* the x move to add to the layer being scrolled, in 1/256
	                                                         of a pixel */
	uint8_t new_high_score_initial_3;                     /* the third letter of the score insert_high_score puts in
	                                                         the table */
	uint8_t player_floor_priority;                        /* the priority bits of the floor under the player */
	int8_t entry_floor_height;                            /* the highest floor found where a player comes in jumping */
	uint16_t new_high_score_points;                       /* the score insert_high_score puts in the table */
	uint8_t sprite_slot;                                  /* which of the object's 8 sprites is being written */
	uint8_t chain_pieces_left;                            /* pieces of the Dreamland boss's chain still to build */
	uint8_t frame_attributes;                             /* the form of the sprites of the frame being written:
	                                                         shown, turned */
	int16_t layer_move_y;                                 /* the y move to add to the layer being scrolled, in 1/256
	                                                         of a pixel; draw_tile_picture draws blank tiles while
	                                                         its high byte, left by this or by a join, is not 0 */
	uint8_t new_high_score_player;                        /* the player, 0 to 3, of the score going into the table */
	uint8_t draw_shadow_sprite;                           /* not 0 when the object being drawn has a shadow sprite
	                                                         too */
	uint16_t bonus_draw_x;                                /* where across a bonus's timer, sign or portraits are
	                                                         being drawn */
	const struct cage_part_offset *cage_part_offsets;     /* the next offset from the bear of its cage's parts */
	int16_t floor_probe_dx;                               /* how far across Mr. Burns' robot looks for the floor, in
	                                                         1/256 of a pixel */
	uint16_t map_draw_scroll;                             /* the scroll of the layer whose column or row of map is
	                                                         being drawn */
	uint8_t placed_kind;                                  /* the kind of the place sign the bonuses' results are
	                                                         showing */
	int16_t reach_x;                                      /* how near across a player is within a boss's reach, in
	                                                         pixels */
	uint16_t sprite_text_x;                               /* where the next sprite letter goes, across, in pixels */
	uint8_t placed_animation;                             /* the animation of the place sign the bonuses' results are
	                                                         showing */
	int16_t bonus_draw_y;                                 /* where in y a bonus's timer, sign or portraits are being
	                                                         drawn */
	int16_t floor_probe_dy;                               /* how far in y Mr. Burns' robot looks for the floor, in
	                                                         1/256 of a pixel */
	int16_t reach_y;                                      /* how near in y a player is within a boss's reach, in
	                                                         pixels */
	uint16_t sprite_text_y;                               /* where the next sprite letter goes, its y, in pixels */
	uint8_t step_sprite_priority;                         /* the priority game_step gives the sprites of objects that
	                                                         have none of their own */
	uint8_t object_sprite_priority;                       /* the priority of the sprites of the object being drawn */
	const struct name_entry_player *entry_player_record;  /* the name entry's record of the player whose column is
	                                                         being drawn */
	int16_t sprite_move;                                  /* how many pixels the sprites of an object are being
	                                                         shifted as it moves */
	uint16_t entry_score;                                 /* the score of the player whose column the name entry is
	                                                         drawing */
	uint16_t map_block;                                   /* the number of the map block wanted from the area's
	                                                         blocks */
	int16_t shadow_move_y;                                /* how far the object moved in y this frame, what its
	                                                         shadow moves by */
	uint16_t zoomed_offset;                               /* a sprite's offset from its object scaled by the zoom */
	uint8_t results_places[4];                            /* each player's place in bonus 1's results, for how long
	                                                         their balloon waits */
	uint8_t floor_map_column;                             /* the floor map column being filled */
	uint8_t floor_map_row;                                /* the floor map row being filled */
	uint8_t results_print_column;                         /* the column a results box's number prints by */
	uint8_t results_print_row;                            /* the row a results box's number prints on */

	/* where a player last threw something from, which is where an enemy with no target goes: 0 and 0, out of the screen at its
	   bottom left, with nothing thrown since the text was cleared; and which of its two sides the enemies have taken */
	struct place last_throw;
	uint8_t last_throw_sides;  /* TAKEN_LEFT and TAKEN_RIGHT, as a player's sides_taken */

	/* the two seats, where the players choose their characters (game_rules.choose_character) */
	struct game_seats seats;

	/* where the later program counts a stage's title card (game_rules.later_fixes) */
	struct title_card_counts title_card;

	/* what the Maggies of the name entry jump by (game_rules.longer_ending) */
	struct maggie_jumps name_entry_maggies;
};

extern struct game game;  /* the game's variables in one structure: what a stage, a scene, the players and the
                             cabinet have, each by its name */

/* The number that a byte of the data says, two decimal digits */
static inline uint8_t two_digits(uint8_t digits)
{
	return 10 * (digits >> 4) + (digits & 0xF);
}

/* The high byte of the random number, which is the one the game goes by */
static inline uint8_t random_byte(void)
{
	return game.random_state >> 8;
}

/* Which one of theirs a record is, from 0; -1 of one before them */
static inline int object_number(const struct object *object)
{
	return object != NULL ? (int)(object - game.objects) : -1;
}

/* Whether an object is one of the enemies' */
static inline int is_enemy(const struct object *object)
{
	return object_number(object) >= 14 && object_number(object) < 22;
}

/* Whether an object is one of the players', whose second sprites are among them */
static inline int is_player(const struct object *object)
{
	return object_number(object) >= 0 && object_number(object) < 8;
}

/* The whole record to 0 */
static inline void clear_object(struct object *object)
{
	memset(object, 0, sizeof(*object));
}

/* Whether what a player holds is an object: a weapon of theirs is held as its number */
static inline int holds_object(const struct object *object)
{
	return object->player.held != NULL;
}

/* Whether a player holds neither an object nor a weapon */
static inline int holds_nothing(const struct object *object)
{
	return object->player.held == NULL && object->player.weapon == 0;
}

/* Which player one is, from its bit: 1, 2, 4 or 8 */
static inline int bonus_player_number(const struct bonus_player *bonus_player)
{
	return bonus_player->bit == 8 ? 3 : bonus_player->bit >> 1;
}

static inline uint8_t *bonus_player_controls_pressed_of(const struct bonus_player *bonus_player)
{
	return &game.player_controls[bonus_player_number(bonus_player)].pressed;
}

static inline struct object *bonus_player_object_of(const struct bonus_player *bonus_player)
{
	return &game.objects[2 * bonus_player_number(bonus_player)];
}

static inline uint8_t *bonus_player_presses_of(const struct bonus_player *bonus_player)
{
	return &game.bonus_1_presses[bonus_player_number(bonus_player)];
}

static inline struct player_counters *gauge_player_counters_of(const struct gauge_player *gauge_player)
{
	return &game.player_gauges[gauge_player->number];
}

static inline uint8_t *gauge_player_health_of(const struct gauge_player *gauge_player)
{
	return &game.player_variables[gauge_player->number].kept_life;
}

static inline struct player_values *gauge_player_lives_of(const struct gauge_player *gauge_player)
{
	return &game.player_variables[gauge_player->number];
}

static inline uint16_t *gauge_player_score_of(const struct gauge_player *gauge_player)
{
	return &game.player_variables[gauge_player->number].score;
}

static inline uint8_t *gauge_player_status_of(const struct gauge_player *gauge_player)
{
	return &game.player_variables[gauge_player->number].state;
}

static inline uint8_t *name_entry_player_controls_held_of(const struct name_entry_player *name_entry_player)
{
	return game_rules.choose_character ? &game.seats.inputs[name_entry_player->colour].now
		: &game.player_controls[name_entry_player->colour].held;
}

static inline uint8_t *name_entry_player_controls_pressed_of(const struct name_entry_player *name_entry_player)
{
	return game_rules.choose_character ? &game.seats.inputs[name_entry_player->colour].pressed
		: &game.player_controls[name_entry_player->colour].pressed;
}

static inline struct name_initials *name_entry_player_initials_of(const struct name_entry_player *name_entry_player)
{
	return &game.name_entry_initials[name_entry_player->colour];
}

static inline uint8_t *name_entry_player_repeat_wait_of(const struct name_entry_player *name_entry_player)
{
	return &game.name_entry_repeat_waits[name_entry_player->colour];
}

static inline uint16_t *name_entry_player_score_of(const struct name_entry_player *name_entry_player)
{
	return &game.player_variables[name_entry_player->colour].score;
}

static inline struct sprite_entry *name_entry_player_sprites_of(const struct name_entry_player *name_entry_player)
{
	return &game.sprites[16 * name_entry_player->colour];
}

static inline struct player_counters *player_countdown_of(const struct player *player)
{
	return &game.player_gauges[player->number];
}

static inline uint8_t *player_credit_given_of(const struct player *player)
{
	return &game.coin_slots[player->number].credit_given;
}

static inline uint8_t *player_life_of(const struct player *player)
{
	return &game.player_variables[player->number].kept_life;
}

static inline uint16_t *player_lives_of(const struct player *player)
{
	return &game.player_variables[player->number].lives;
}

static inline uint8_t *player_play_status_of(const struct player *player)
{
	return &game.play_statuses[player->number];
}

static inline uint8_t *player_pressed_of(const struct player *player)
{
	return &game.player_controls[player->number].pressed;
}

static inline uint16_t *player_score_of(const struct player *player)
{
	return &game.player_variables[player->number].score;
}

static inline uint8_t *player_state_of(const struct player *player)
{
	return &game.player_variables[player->number].state;
}

/* the height of a cell of the floor map: its low four bits count steps of eight pixels */
#define FLOOR_HEIGHT(cell) (((cell) & 0xF) * 8)

/* Where an enemy goes, and what it finds there: its target or, with none, the place something was last thrown from */
static inline uint16_t x_of_target(const struct object *target)
{
	return target != NULL ? target->x : game.last_throw.x;
}

static inline int16_t y_of_target(const struct object *target)
{
	return target != NULL ? target->y : game.last_throw.y;
}

/* the height of the floor there */
static inline int16_t floor_of_target(const struct object *target)
{
	return target != NULL ? target->floor_z : 0;
}

/* whether it is over the floor, as what was thrown was */
static inline bool target_in_air(const struct object *target)
{
	return target != NULL ? target->z != target->floor_z : game.last_throw.z != 0;
}

/* whether it is down */
static inline bool target_is_down(const struct object *target)
{
	return target != NULL && (target->state & 0x80);
}

/* which of its two sides the enemies have taken, 0x80 and 0x40: no more than two come at it at once */
static inline uint8_t *sides_of_target(struct object *target)
{
	return target != NULL ? &target->player.sides_taken : &game.last_throw_sides;
}

/* Whether an object is farther left than another; one past the screen's left edge is left of all on it */
static inline bool is_left_of(const struct object *object, const struct object *other)
{
	return (int16_t)x_of_target(object) < (int16_t)x_of_target(other);
}

/* A tile layer's scroll, by which one it is (0 A, 1 B), and what is added to it where its map's columns and rows are looked for */
static inline uint16_t layer_scroll_x(uint8_t layer)
{
	return layer == 0 ? game.layer_a_scroll_x : game.layer_b_scroll_x;
}

static inline uint16_t layer_scroll_y(uint8_t layer)
{
	return layer == 0 ? game.layer_a_scroll_y : game.layer_b_scroll_y;
}

static inline uint16_t *layer_offset_x(uint8_t layer)
{
	return layer == 0 ? &game.layer_a_offset_x : &game.layer_b_offset_x;
}

static inline uint16_t *layer_offset_y(uint8_t layer)
{
	return layer == 0 ? &game.layer_a_offset_y : &game.layer_b_offset_y;
}

static inline uint16_t *layer_offset_y2(uint8_t layer)
{
	return layer == 0 ? &game.layer_a_offset_y2 : &game.layer_b_offset_y2;
}

/* which of the 256 a sprite is */
static inline uint32_t sprite_number(const struct sprite_entry *sprite)
{
	return (uint32_t)(sprite - game.sprites);
}

/* Starts a job of a kind in a free slot, with nothing of the one that was there */
static inline void start_palette_job(struct palette_job *job, uint8_t kind)
{
	memset(job, 0, sizeof(*job));
	job->kind = kind;
}

/* A player's object, by its variables' record */
static inline struct object *player_object_of(const struct player *player)
{
	return &game.objects[2 * player->number];
}

/* A child's record in a story's script: its bytes, in the script's order */
static inline void read_child_object(struct child_object *child_object, const uint8_t *script)
{
	child_object->dx = data_word(script);
	child_object->dy = data_word(script + 2);
	child_object->dz = script[4];
	child_object->list = script[5];
	child_object->state = script[6];
	child_object->type = script[7];
}

/* The cells of a strip from one of them on. Past a map's ends there is no strip, and all of them are the first block */
static inline const uint16_t *map_strip_cells(const struct map_strip *strip, int16_t first)
{
	static const uint16_t past_the_map[LAYER_COLUMNS];

	return strip->cells != NULL ? strip->cells + first : past_the_map;
}

/* A cell of one of the floor's patterns. There are 152, and a block may have a number past them: it is flat floor, of level 0 */
static inline uint8_t floor_pattern_cell(const uint8_t *patterns, uint8_t pattern, uint8_t cell)
{
	return pattern < 152 ? patterns[pattern * 16 + cell] : 0;
}

/* ---- tables that only other versions of the game have ---- */
/* one more who comes to the reunion */
struct stage_8_end_crowd_record
{
	uint8_t kind;  /* what it is */
	uint8_t animation;  /* its animation as it walks in */
	uint8_t resting_animation;  /* its animation once it stands */
	uint16_t x_offset;  /* its place from the spot they meet at */
	uint16_t y_offset;  /* its depth from it */
	uint8_t wait;  /* the frames before it walks */
	uint8_t walk_frames;  /* the frames it walks */
};

/* an item that something hit lets out */
struct released_item_record
{
	uint8_t kind;  /* its kind as it falls */
	uint8_t animation;  /* its animation then */
	int8_t landed_type;  /* the type of object it turns into where it lands */
	uint8_t attributes;  /* its sprites' colour and priority */
};

/* the seven more who come to the reunion */
extern const void *stage_8_end_crowd_records_data;
#define stage_8_end_crowd_records ((const struct stage_8_end_crowd_record *)stage_8_end_crowd_records_data)
/* the tiles of a player's box as the health left is counted, 7 a row */
extern const void *vital_bonus_box_tiles_data;
#define vital_bonus_box_tiles ((const uint8_t *)vital_bonus_box_tiles_data)
/* how many rows the box of the time left has, in a bonus's results */
extern const void *bonus_time_box_rows_data;
#define bonus_time_box_rows ((const uint8_t *)bonus_time_box_rows_data)
/* its tiles, 8 a row */
extern const void *bonus_time_box_tiles_data;
#define bonus_time_box_tiles ((const uint8_t *)bonus_time_box_tiles_data)
/* what is beside the bonuses' timer: print_big_text */
extern const void *bonus_time_text_data;
#define bonus_time_text ((const uint8_t *)bonus_time_text_data)
/* chances in 256 that the boss of stage 7 can not be hurt as it attacks at once, by the players less one */
extern const void *stage_7_boss_guard_chances_by_players_data;
#define stage_7_boss_guard_chances_by_players ((const uint8_t *)stage_7_boss_guard_chances_by_players_data)
/* what a released item is as it falls and what it turns into, by its number */
extern const void *released_item_records_data;
#define released_item_records ((const struct released_item_record *)released_item_records_data)
/* the parameter of what a released item turns into, by its number */
extern const void *released_item_pickup_parameters_data;
#define released_item_pickup_parameters ((const uint8_t *)released_item_pickup_parameters_data)
/* not 0 for the hidden items that are not seen, by their number */
extern const void *hidden_item_uses_sparks_data;
#define hidden_item_uses_sparks ((const uint8_t *)hidden_item_uses_sparks_data)
/* the setup of what the scenery hides and lets out */
extern const void *scenery_item_object_setup_data;
#define scenery_item_object_setup ((const struct object_setup *)scenery_item_object_setup_data)
/* the item that a hidden one lets out */
extern const void *hidden_item_released_child_data;
#define hidden_item_released_child ((const struct child_object *)hidden_item_released_child_data)
/* the foods a dropper lets out: two high ones, two low ones */
extern const void *scenery_dropper_popped_foods_data;
#define scenery_dropper_popped_foods ((const struct child_object *)scenery_dropper_popped_foods_data)
/* the obstacle a dropper lets out */
extern const void *scenery_dropper_released_obstacle_data;
#define scenery_dropper_released_obstacle ((const struct child_object *)scenery_dropper_released_obstacle_data)
/* the setup of a food that appears in the air */
extern const void *popped_food_object_setup_data;
#define popped_food_object_setup ((const struct object_setup *)popped_food_object_setup_data)
/* the food that one in the air is, by its parameter */
extern const void *popped_food_animations_data;
#define popped_food_animations ((const uint8_t *)popped_food_animations_data)
/* the setup of a bomb that lies in the stage */
extern const void *bomb_setup_data;
#define bomb_setup ((const struct object_setup *)bomb_setup_data)
/* the hit box of a bomb's explosion */
extern const void *bomb_explosion_box_data;
#define bomb_explosion_box ((const struct hit_box *)bomb_explosion_box_data)
/* the hit box of its blast, all around */
extern const void *bomb_blast_box_data;
#define bomb_blast_box ((const struct hit_box *)bomb_blast_box_data)
/* the setup of a rock with food */
extern const void *food_rock_object_setup_data;
#define food_rock_object_setup ((const struct object_setup *)food_rock_object_setup_data)
/* its hit box as it is thrown */
extern const void *food_rock_thrown_box_data;
#define food_rock_thrown_box ((const struct hit_box *)food_rock_thrown_box_data)
/* the food it lets out */
extern const void *food_rock_released_food_data;
#define food_rock_released_food ((const struct child_object *)food_rock_released_food_data)
/* the food that an obstacle lets out as it breaks */
extern const void *tossed_obstacle_food_child_object_data;
#define tossed_obstacle_food_child_object ((const struct child_object *)tossed_obstacle_food_child_object_data)
/* the item that a platform lets out as it is sent flying */
extern const void *platform_scenery_launch_child_object_data;
#define platform_scenery_launch_child_object ((const struct child_object *)platform_scenery_launch_child_object_data)
/* the hit box of the two foods that only the hidden items are */
extern const void *food_set_hit_kind_box_data;
#define food_set_hit_kind_box ((const struct hit_box *)food_set_hit_kind_box_data)
/* one of the foods that stage 8's boss lets out, beaten */
extern const void *stage_8_boss_defeat_blast_child_object_data;
#define stage_8_boss_defeat_blast_child_object ((const struct child_object *)stage_8_boss_defeat_blast_child_object_data)
/* ... and the other */
extern const void *stage_8_boss_defeat_blast_child_object_2_data;
#define stage_8_boss_defeat_blast_child_object_2 ((const struct child_object *)stage_8_boss_defeat_blast_child_object_2_data)
/* the speeds in depth of food that jumps out */
extern const void *food_jump_out_start_table_data;
#define food_jump_out_start_table ((const int16_t *)food_jump_out_start_table_data)
/* the hit box of a timed throwable that falls */
extern const void *timed_throwable_fall_box_data;
#define timed_throwable_fall_box ((const struct hit_box *)timed_throwable_fall_box_data)

#endif
