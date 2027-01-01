# license:BSD-3-Clause
# copyright-holders:Sebastian Toyos
"""
Name:        plain_rules/repeated.py
Description: what only the game can tell decompiler/repeated.py
Version:     0.1.0
Created:     30-12-2026
Modified:    30-12-2026
Author:      Sebastian Toyos
"""
import runpy
from pathlib import Path

# what the runtime's functions write, and the macros that read the data by the bank chosen: as the loops' rules say it
CALM, BANKS = (runpy.run_path(str(Path(__file__).with_name("loops.py")))[name] for name in ("CALM", "BANKS"))

# The functions made of what several others had, {name: its rule}: "in", the functions that had it (one said twice had it
# twice), the first of them the one it goes before; "comment"; "takes", the names of the parameters for the numbers and
# tables they differ in; "names", a variable of the first of them by another name; "with", what the stretch has, where the
# longest one is not the one meant.
NEW = {
    "football_player_look_for_tackle": {
        "in": ("football_player_ready", "football_player_run", "football_player_tackle", "football_player_throwing",
               "football_player_charge", "football_player_flinch"),
        "comment": "Looks for a player near enough to tackle: the tackle starts after a wait that depends on how many play, or "
                   "at once if it has lost much of its life since the last one. With nobody near it only takes the hits."},
    "enemy_run_reaction": {
        "in": ("enemy_hit_reaction", "enemy_react_with_pits", "enemy_react_with_walls"),
        "comment": "Runs the reaction to a hit an enemy is in (flinching, knocked down, getting up, dying...). Not zero if the "
                   "enemy is gone and there is nothing left to do with it."},
    "stage_draw_and_start": {
        "in": ("stage_1_begin", "stage_2_begin", "stage_3_forest_begin", "stage_4_begin", "stage_7_begin_scene"),
        "takes": ["map_scene"], "with": "play_stage_music",
        "comment": "The end of a stage's start: its music, its map's first area on both layers, one of them with its floor, and "
                   "the stage started."},
    "stage_start_play": {
        "in": ("stage_draw_and_start", "stage_3_cemetery_begin", "stage_5_begin"),
        "comment": "Starts a stage once it is drawn: its spawns and objects, the stories' settings, the screen shown and the "
                   "players who are in."},
    "stage_clear_for_setup": {
        "in": ("stage_2_setup", "stage_3_forest_setup", "stage_5_setup", "stage_6_setup", "stage_7_setup", "stage_8_setup"),
        "comment": "What a stage's setup begins with: the gauges hidden, the screen and the scene's variables cleared, the "
                   "sound stopped."},
    "direction_by_x_distance": {
        "in": ("direction_to", "direction_to_beside"),
        "names": {"x_difference": "x_distance", "y_difference": "y_distance"},
        "comment": "The direction from the object to a point as deep as the other one and so many pixels away in x, "
                   "in 256ths of a turn (0 is +x, 64 +y), from the arctangent of the shorter distance over the longer."},
    "enemy_start_fighting": {
        "in": ("grabbing_zombie_setup", "lumberjack_setup", "gorilla_setup", "ninja_setup_common", "one_eared_rabbit_start"),
        "comment": "An enemy without a way of coming in of its own is ready to fight from the start. True if it is so."},
    "take_hit_from": {
        "in": ("trade_hits_with_enemy", "trade_hits", "trade_hits"),
        "comment": "The object takes the other one's hit: it loses its power from its life, keeps the strongest kind of hit "
                   "and who gave it, and is marked hit."},
    "draw_player_picture": {
        "in": ("gauge_draw_picture", "name_entry_draw_picture"),
        "names": {"part_cursor": "block", "quarter_column": "column", "quarter_colour": "palette", "quarter": "player"},
        "comment": "Draws one of the pictures made of blocks of tiles in a player's column and palette, or blanks it if the "
                   "player's number has bit 7 set."},
    "dreamland_boss_chain_tie_link": {
        "in": ("dreamland_boss_chain_setup", "dreamland_boss_chain_setup"),
        "most": 18, "names": {"object": "base", "piece": "link", "previous_piece": "previous"},
        "comment": "Puts a new link of the chain where the one before it is and ties one to the other."},
    "enemy_hold_player": {
        "in": ("goon_grab_try", "fat_goon_grab", "zombie_grab_reach"),
        "comment": "The enemy has got hold of the player: twelve presses to get free, the player marked as grabbed, and the "
                   "enemy still, where the player is."},
    "player_bend_to_pick_up": {
        "in": ("player_pick_up_item", "player_pick_up_weapon", "player_eat_food"),
        "comment": "The player bends down to pick something up, unless teamed with another one; the thing is taken and can not "
                   "be hit any more."},
    "player_stop_held": {
        "in": ("player_pick_up_item", "player_pick_up_weapon", "player_eat_food"), "with": "held",
        "comment": "What the player holds stays still in the hands: its speeds are cleared."},
    "attract_run_scene": {
        "in": ("attract", "attract"), "most": 21,
        "comment": "Runs the scene the attract is at; a coin put in skips to the title it has for coins."},
    "continue_time_over": {
        "in": ("continue_screen", "continue_screen"), "most": 18,
        "comment": "The continue screen's count is over: the players who still waited are out, and the game over begins with its "
                   "sounds and its song."},
    "enemy_check_held_player": {
        "in": ("zombie_grab_hold", "fat_goon_squeeze"),
        "comment": "Sees to the player an enemy holds: one who breaks free costs the enemy 3 of its life and throws it off; when "
                   "the player is beaten the enemy goes back to choosing. True if it holds the player no more."},
    "thrown_object_carried": {
        "in": ("throwable_follow_floor", "robot_scrap_keep_on_floor"), "most": 5,
        "comment": "While something is carried it has the priority of the one who carries it. True if it is so."},
    "thrown_object_take_floor": {
        "in": ("throwable_follow_floor", "carried_obstacle_check_floor", "robot_scrap_keep_on_floor"), "most": 6,
        "comment": "Marks whether a thrown object is in the air over its floor and keeps the floor cell ahead of it; "
                   "true when that cell is the one under it."},
    "thrown_object_over_next_floor": {
        "in": ("throwable_follow_floor", "carried_obstacle_check_floor", "robot_scrap_keep_on_floor"), "with": "height_ahead",
        "comment": "A thrown object that is higher than the floor ahead takes that floor's priority. True if it is so."},
    "carried_obstacle_crash": {
        "in": ("carried_obstacle_check_floor", "carried_obstacle_check_floor", "carried_obstacle_check_floor"),
        "takes": ["action"], "with": "SOUND_CRASH",
        "comment": "The obstacle is beaten where it hits, with a sound."},
    "stage_boss_take_floor": {
        "in": ("stage_boss_follow_floor", "stage_boss_follow_floor", "stage_boss_follow_floor"),
        "comment": "The boss takes the priority and the height of the floor under it and falls to it, or stops there when it is "
                   "lower than the floor."},
    "burns_robot_attack_or_hold_out_part": {
        "in": ("burns_robot_decide_late_forms", "burns_robot_decide_late_forms"),
        "comment": "Attacks a target in reach; with none, holds out the form's part once its time has passed. Not zero if it "
                   "attacks."},
    "burns_robot_attack_in_reach": {
        "in": ("burns_robot_decide_form_0", "burns_robot_decide_form_0"),
        "comment": "Attacks a target in reach, by chance with its second attack. Not zero if it does."},
    "draw_map_screen": {
        "in": ("attract_title_draw", "high_scores_draw_background", "bonus_1_draw", "bonus_2_draw"),
        "comment": "Draws the first area of the scene's map on both layers, a screen wide, with the screen blank."},
    "enemy_next_step_walking": {
        "in": ("enemy_walk_start_in_turn", "enemy_keep_distance_start", "enemy_back_off_start",
               "enemy_step_toward_target_start"),
        "comment": "Goes on to the action's next step with the walk animation, its class's own if it has one."},
    "enemy_walk_to_grab": {
        "in": ("goon_grab_try", "zombie_grab_reach", "fat_goon_grab", "fat_goon_grab", "fat_goon_grab"), "takes": ["speed"],
        "names": {"target_player": "target"},
        "comment": "Walks at the player to grab it; goes back to choosing when the player is down or its time is up."},
    "knight_waits_to_jump_in": {
        "in": ("knight_jump_in", "knight_jump_in_straight", "knight_leap_in"),
        "comment": "Counts the knight's wait down; when it is over the knight appears far back, small, with a sound. "
                   "True while it waits."},
    "knight_fall_to_fight": {
        "in": ("knight_jump_land", "knight_leap_land"),
        "comment": "Pulls the knight down until it lands with a sound, then lets it be hit and fight."},
    "boss_ball_blow_up": {
        "in": ("boss_ball_burst", "boss_ball_land", "boss_ball_land"),
        "comment": "Stops the ball and turns it into sparks with a sound."},
    "stage_boss_next_x": {
        "in": ("wrestler_keep_in_area", "stage_7_boss_keep_in_x", "krusty_balloon_keep_in_arena_x"),
        "comment": "Gives the x in the stage the boss's x speed takes it to next."},
    "show_placement": {
        "in": ("ending_put_placement", "title_card_put_picture"),
        "comment": "Shows an object as its placement says: what it is, its animation and its place on the screen. Gives the "
                   "object."},
    "take_placement": {
        "in": ("bonus_put_placement", "scene_put_placement"), "takes": ["place_y"], "names": {"placed": "object"},
        "comment": "Gives an object what its placement says: what it is, its animation, its x and its height, but for the ones "
                   "the placement leaves as they are (FFFF)."},
    "bouncing_prop_check_done": {
        "in": ("bouncing_prop_follow", "bouncing_prop_follow"),
        "comment": "Sends the prop away once it is done."},
    "start_palette_effect": {
        "in": ("request_palette_effect", "request_palette_effect_in_slot"),
        "comment": "Starts in a palette job the effect that was asked for: its colours a step, its delay and its first step."},
    "stage_boss_take_blow": {
        "in": ("stage_boss_check_hit", "stage_8_boss_take_hit"), "with": "blow_landed", "most": 7,
        "comment": "A blow lands on the boss: it hits nothing meanwhile, and a player who gave the blow has it noted."},
    "player_turn_credits_into_lives": {
        "in": ("player_join", "player_playing"),
        "comment": "Turns all the credits of the player's coin slot into lives, up to 255."},
    "stage_7_boss_throw_down": {
        "in": ("stage_7_boss_take_hit", "stage_7_boss_take_hit"),
        "comment": "Knocks the boss down: it flies up and back from the way it faces."},
    "stage_boss_stop_struck": {
        "in": ("wrestler_take_hit", "stage_7_boss_take_hit"), "most": 7,
        "comment": "The boss is struck: the player who did it has the blow noted, and the boss stops and can not be hit."},
    "scene_empty_screen": {
        "in": ("scene_clear", "stage_7_end_set_up", "stage_8_end_set_up"),
        "comment": "The end of a scene's setup: the scroll at its start, no objects and no sprites."},
    "goon_face_target_now_and_then": {
        "in": ("goon_from_front_reach_floor", "goon_from_front_wait", "fat_goon_from_front_walk"),
        "comment": "Turns to its target every 8 frames."},
    "dreamland_boss_stop_to_change": {
        "in": ("dreamland_boss_second_change_start", "dreamland_boss_third_change_land", "dreamland_boss_last_change_start"),
        "comment": "Stops the boss for 128 frames and goes on to the next step of its change."},
    "stage_8_boss_settle": {
        "in": ("stage_8_boss_move", "stage_8_boss_move"),
        "comment": "Pulls the boss down to its floor; on landing stops its fall. Not zero once it is on the floor."},
    "burns_robot_begin_form": {
        "in": ("burns_robot_start_form", "burns_robot_shed_form_3", "burns_robot_shed_form_2"),
        "comment": "Begins the robot's form: that form's health, its timers back to 0, walking at a target."},
    "stage_7_scene_stop_chain": {
        "in": ("stage_7_scene_move_chain", "stage_7_scene_move_chain"),
        "comment": "Stops the chain's six links and the pair of each, and goes on with the scene."},
    "flyer_follow_target_depth": {
        "in": ("cloud_devil_steer", "flying_saxophone_steer"), "most": 8, "with": "depth_distance",
        "comment": "Flies toward its player's depth at 1 pixel a frame unless it is within 4 pixels of it."},
    "flyer_keep_depth_on_screen": {
        "in": ("cloud_devil_steer", "flying_saxophone_steer"), "with": "144u",
        "comment": "Brings a flyer back to the depths it may fly at when it leaves them."},
    "bonus_draw_playing_area": {
        "in": ("bonus_1_intro_phase", "bonus_2_intro_phase"),
        "comment": "Clears the instructions and draws the area where the bonus stage is played."},
    "find_map_strips": {
        "in": ("find_layer_column", "find_layer_row"),
        "comment": "Finds the strips of a tile layer's map for the scene's area, its bank switched in and kept."},
    "high_scores_start_wave": {
        "in": ("high_scores_show_first", "high_scores_show_second"),
        "comment": "When the table's time is up, starts its wavy exit with its sound."},
    "player_take_life_off": {
        "in": ("player_lose_life", "player_game_over_end"),
        "comment": "Takes a life off the player's record and has it join again, the rank's counts cleared."},
    "burns_robot_turn_and_walk": {
        "in": ("burns_robot_walk_form_1", "burns_robot_steer"),
        "comment": "Turns the robot's walking direction toward its aim by so much, and walks that way."},
    "bear_boulder_set_hit": {
        "in": ("bear_boulder", "bear_boulder"), "names": {"object_2": "bear"},
        "comment": "Puts the boulder in the air: it hurts who it touches while the bear has any life left."},
    "story_1_run_off": {
        "in": ("story_1_smithers_run_off", "story_1_goon_run_off"),
        "comment": "Turns the way it runs by 2 a frame; when the curve ends it runs straight right. True then."},
    "goon_show_at_front": {
        "in": ("goon_from_front_set_up", "fat_goon_from_front_start"),
        "comment": "Shows a goon behind the layers' front, not to be hit yet, facing its nearest player."},
    "goon_run_over_cemetery": {
        "in": ("goon_jump_in_run", "fat_goon_jump_in_start"),
        "comment": "Shows a goon running toward the middle, riding the cemetery's ground."},
    "goon_start_under_cemetery": {
        "in": ("goon_from_below_set_up", "fat_goon_from_below_start"),
        "comment": "Starts a goon under the cemetery's floor, facing the middle, riding its ground."},
    "flyer_shake_when_hurt": {
        "in": ("cloud_devil_hurt_shake", "flying_saxophone_hurt_shake"),
        "comment": "Flashes a hit flyer every other frame until its time is up. True while it does."},
    "player_stop_at_right_edge": {
        "in": ("player_check_motion", "player_check_motion"), "with": "player_x_limit",
        "comment": "Stops the player at the screen's right edge, which is farther off in the cemetery and for one with no life "
                   "left."},
    "player_stand_on_floor": {
        "in": ("player_check_motion", "player_check_motion"), "with": "kept_life",
        "comment": "The player takes the height and the priority of its floor, its partner goes as fast, and its life is kept."},
    "burns_robot_shake": {
        "in": ("burns_robot_shed_form_1", "burns_robot_shed_form_0"),
        "comment": "Shakes the robot from side to side until its animation's mark, then stops it 32 higher. True while it "
                   "shakes."},
    "enemy_react_to_heavy_hit": {
        "in": ("enemy_check_hit", "enemy_take_special_hit_or_fall"),
        "comment": "Starts the reaction a hit calls for by its kind: a flinch or a fall, sent flying, or knocked "
                   "down. True for a hit of one of these kinds."},
    "clear_so_many_objects": {
        "in": ("clear_enemy_objects", "clear_list_1_objects"), "takes": ["count"], "most": 8, "names": {"object_place": "object"},
        "comment": "Clears so many objects in a row, all but the ones lending their sprites, keeping their sprite slots."},
    "bonus_clear_for_setup": {
        "in": ("bonus_1_setup", "bonus_2_setup"),
        "comment": "What a bonus stage's setup begins with: the sprites, the tile layers and the scene's variables cleared, its "
                   "palettes and its scroll."},
    "collide_with_list_1_objects": {
        "in": ("collide_players_with_list_1_objects", "unused_collide_with_list_1_objects"),
        "names": {"object_2": "other"},
        "comment": "Checks the object's box against every object of list 1 in the hit checks: where they overlap they trade "
                   "hits, unless the object is attacking."},
    "find_area_block": {
        "in": ("find_layer_a_block", "find_layer_b_block"),
        "comment": "Finds one of the map blocks (18 bytes each) of the scene's area, its bank switched in."},
    "enemy_thrown_by_hit": {
        "in": ("enemy_knocked_forward_start", "enemy_knocked_back_start"),
        "comment": "The hit throws the enemy by its x speed taken along the way it faces (backward for a negative "
                   "one), and up when it is under 32 pixels above its floor."},
    "balloon_stop_blowing": {
        "in": ("bonus_1_blow_until_done", "bonus_1_top_up_balloons"),
        "comment": "Stops the one who blows a balloon up, and the balloon's middle, at rest."},
    "take_hit_box": {
        "in": ("set_hit_box", "stage_7_boss_set_hit_box"),
        "comment": "Gives the object a hit box record's power, kind of hit, half sizes and first offset."},
    "goon_walk_at_nearest_player": {
        "in": ("goon_rush_in_run", "goon_descent_land", "fat_goon_walk_in_end", "fat_goon_descent_land"),
        "comment": "Takes its nearest player for its target, walks at it and goes to choosing."},
    "goon_take_floor": {
        "in": ("goon_reach_floor_level", "goon_walk_forward_reach_floor", "fat_goon_reach_any_floor", "fat_goon_reach_ground"),
        "comment": "Takes the cell, the priority and the height of the floor it has reached and goes on."},
    "donut_roll_in": {
        "in": ("donut_drop_down", "donut_walk_in"),
        "comment": "Sends the donut toward the middle of the screen for 64 frames."},
    "dreamland_boss_flash_down": {
        "in": ("dreamland_boss_first_form_flash_end", "dreamland_boss_first_form_flash_end_charge",
               "dreamland_boss_third_form_flash_end", "dreamland_boss_third_form_flash_end_spit"), "takes": ["state"],
        "comment": "Counts the flash down; at its end the boss can be hit again and goes on with the given state. True while "
                   "it flashes."},
    "player_fly_to_edge": {
        "in": ("player_knocked_flying", "player_knocked_up"),
        "comment": "A knocked player falls through the air; one with no life left crashes into the screen's edge on "
                   "reaching it."},
    "player_wait_on_the_floor": {
        "in": ("player_knocked_down", "player_lying_down"),
        "comment": "Waits for the animation of a player on the floor to end; one with no life left dies then. True unless the "
                   "player is to get up."},
    "scripted_object_stand": {
        "in": ("scripted_object_stop", "scripted_object"),
        "comment": "Takes a scripted object's speeds and accelerations away."},
    "hurry_up_fly_to_player": {
        "in": ("hurry_up_go_to_player", "hurry_up_go_to_player"),
        "comment": "Flies at its player, whose height counts as depth, and vanishes if the camera has moved."},
    "boss_shade_lower": {
        "in": ("boss_shade_by_vitality", "boss_shade_by_vitality"), "with": "PALETTE_REQUEST_SHADE",
        "comment": "Turns the boss's colours to the new level if it is lower than the one they have."},
    "draw_object_and_count": {
        "in": ("animate_object", "animate_object"), "with": "draw_object",
        "comment": "Draws the object and counts its frame's time down."},
    "enemy_walk_on": {
        "in": ("enemy_walk_to_target_step", "enemy_walk_to_target_side_step"),
        "comment": "Counts the walk's 8 frames down, and goes around what blocks the way. True until they are over."},
    "bonus_1_draw_sign_and_time": {
        "in": ("bonus_1_contest_ready", "bonus_1_blow_until_done"),
        "comment": "Draws the contest's sign and the time beside it."},
    "stage_boss_is_beaten": {
        "in": ("stage_3_boss_defeated", "krusty_balloon_fall_and_land", "stage_7_boss_blink_out", "football_player_defeated",
               "bear_defeated"), "least": 4,
        "comment": "Marks the stage's boss beaten and moves the stage on."},
    "show_map_screen": {
        "in": ("ending_show_family", "stage_8_start_show", "stage_5_end_set_up", "story_1_set_up_street"),
        "takes": ["map_scene", "area", "columns"],
        "comment": "Draws an area of a scene's map on both layers, so many columns wide, and shows the screen."},
    "krusty_balloon_fly_from_striker": {
        "in": ("krusty_balloon_hit", "krusty_balloon_hit"),
        "comment": "Knocks the balloon up and away from the one who struck it."},
    "boss_door_close": {
        "in": ("boss_door_set_up", "boss_door_stage_8_set_up"),
        "comment": "Puts the door's other half in front of it, both of them closed."},
    "goon_set_up_armed": {
        "in": ("umbrella_goon_set_up", "shovel_goon_set_up"),
        "comment": "Sets up what the goons with something in their hands share: their look, facing left, and their nearest "
                   "player."},
    "fat_goon_get_ready_to_throw": {
        "in": ("fat_goon_thrower_carry", "fat_goon_thrower_carry"),
        "comment": "Stops the fat goon and starts its throw."},
    "fat_goon_wind_up": {
        "in": ("fat_goon_walk_up_to_target", "fat_goon_strike_wind_up"),
        "comment": "Winds up for a time by the players in the game, or strikes at once if the target is in the air."},
    "bounce_back_from_thrower": {
        "in": ("throwable_rebound", "obstacle_rebound"),
        "comment": "Bounces a thrown thing up and back toward the one who threw it."},
    "item_pop_up": {
        "in": ("food_eaten", "carried_item_pop"),
        "comment": "Pops an item up with its sound."},
    "clown_on_ball_put_out_hit_box": {
        "in": ("clown_on_ball_strike", "clown_on_ball_jump_fall"),
        "comment": "The strike's hit box while the animation is on a marked frame, the body's otherwise."},
    "bluebird_start_jump": {
        "in": ("bluebird_sit_for_time", "bluebird_sit_for_time"),
        "comment": "Starts the bluebird's jump."},
    "show_coming_down": {
        "in": ("knight_grow", "flying_saxophone_descend"),
        "comment": "Shows an enemy that comes in from the back at its zoom, or plain once it reaches its size."},
    "flying_saxophone_wait_to_throw": {
        "in": ("flying_saxophone_volley", "flying_saxophone_single_throw"), "with": "flying_saxophone_bob",
        "comment": "Flies on until it is time for the next shot. True until then."},
    "flying_saxophone_count_shot": {
        "in": ("flying_saxophone_volley", "flying_saxophone_single_throw"), "with": "shots_left",
        "comment": "Counts a shot; after the last one flies again with a new wait. True then."},
    "player_let_go": {
        "in": ("player_drop_held", "player_die"),
        "comment": "The player holds nothing any more; what it held drops, unless it is a heavy object."},
    "player_carry_on": {
        "in": ("player_set_animation", "player_set_animation"),
        "comment": "What it holds drops when the players are to stop; otherwise sees to what the player touches."},
    "stage_3_boss_knock_away": {
        "in": ("stage_3_boss_update", "stage_3_boss_update"),
        "comment": "Knocks the boss away through the air."},
    "attract_draw_scene_layers": {
        "in": ("attract_homer_scene_start", "attract_marge_scene_start"), "least": 4, "most": 4,
        "comment": "Draws the area set on layer A and the scene's first area on layer B, leaving the second area set."},
    "palette_effect_step": {
        "in": ("palette_job_effect", "palette_job_effect"),
        "comment": "Runs a step of a palette effect, forward or backward."},
    "enemy_choose_way_round": {
        "in": ("enemy_get_around_start", "enemy_circle_target_start"),
        "comment": "Picks at random the side to go around its target by, and starts that way."},
    "enemy_check_lined_up": {
        "in": ("enemy_line_up_in_depth", "enemy_line_up_near_in_depth"),
        "comment": "Goes on once it is within 3 pixels of its target's depth, or around what blocks the way."},
    "story_actor_start_script": {
        "in": ("story_actor_run", "story_actor_run"),
        "comment": "Shows an actor, still and not zoomed, its record cleared but for its parent and its script's number, at the "
                   "start of that script."},
    "thrown_object_stays_on_floor": {
        "in": ("throwable_follow_floor", "robot_scrap_keep_on_floor"), "with": "floor_at_offset",
        "comment": "Keeps a thrown object on the floor under it, or with who carries it. False, with its x speed "
                   "stopped, where there is no floor under or ahead of it or the floor ahead is another cell that is "
                   "not below it."},
    "sprite_zoom_offset": {
        "in": ("write_object_sprites", "write_object_sprites"), "most": 9, "with": "ram.zoom_offset_negative--",
        "comment": "Scales a sprite's offset by its object's zoom."},
    "game_mode_start_over": {
        "in": ("end_game", "attract", "attract_run_scene"),
        "comment": "Puts the steps of the game's mode back to the first."},
    "enemy_hurt_by_break_free": {
        "in": ("goon_grab_hold", "enemy_check_held_player"),
        "comment": "The player it held breaks free: the enemy, its vitality not under 0, reacts as hurt in one of two ways."},
    "name_entry_print_score_digit": {
        "in": ("name_entry_set_up", "name_entry_set_up", "name_entry_set_up"), "most": 5, "with": "name_entry_print_tall_letter",
        "comment": "Prints a digit of a score, a 0 before the first other digit as a blank. Gives where the next sprite goes."},
    "goon_start_leap": {
        "in": ("goon_jump_in_leap", "fat_goon_jump_in_jump"),
        "comment": "Leaps up at 4 pixels a frame with the jump animation and goes on to its next step."},
    "player_stop_on_floor": {
        "in": ("player_attack_land", "player_jump_kick"),
        "comment": "Puts a player that comes down on its floor, stopped."},
    "enemy_strike_after_wait": {
        "in": ("goon_wait_then_strike_swing", "goon_wait_then_other_strike_swing", "shovel_goon_close_swing", "shovel_goon_swing",
               "fat_goon_reach_strike_swing", "ninja_crouch_strike_start"), "takes": ["animation"],
        "comment": "When its wait is over, strikes with an animation, facing its target."},
    "police_car_place_part": {
        "in": ("stage_1_end_put_police_car",) * 3, "takes": ["animation", "place_y", "place_z"], "names": {"car": "part"},
        "comment": "Puts a part of the police car, the car itself or a door, in stage 1's closing scene."},
    "bonus_results_place_after_wait": {
        "in": ("bonus_results_second", "bonus_results_third", "bonus_results_fourth"), "takes": ["text"],
        "comment": "Runs the results; after a wait, puts the players in the next place, with its text."},
    "attract_type_profile": {
        "in": ("attract_bart_profile_type", "attract_homer_profile_type", "attract_lisa_profile_type"),
        "takes": ["first_text", "second_text", "picture"],
        "comment": "Types the two texts of a profile while its picture moves, until the step's time is up."},
    "enemy_flinch_start": {
        "in": ("enemy_flinch_from_behind_start", "enemy_flinch_from_third_move_start", "enemy_flinch_from_first_move_start"),
        "takes": ["animation"],
        "comment": "Stops a hit enemy with the hit's sound and a flinch's animation."},
    "enemy_drop_when_stopped": {
        "in": ("enemy_knocked_fall", "enemy_knocked_back_fall"), "takes": ["animation", "plain_animation"],
        "comment": "Drops an enemy that something has stopped in the air, with the animation of its class or, with none, the "
                   "plain one."},
    "stage_8_end_draw_layer_b": {
        "in": ("stage_8_end_switch_view", "stage_8_end_show_rubble"), "takes": ["scroll_x"],
        "comment": "Draws layer B again from another place across, with no objects."},
    "enemy_wait_to_charge": {
        "in": ("goon_jump_attack_leap", "donut_roll_go"), "takes": ["animation", "speed"],
        "comment": "When its animation ends starts another and goes the way it faces at so much. True until then."},
    "ninja_run_at_target": {
        "in": ("ninja_run_in", "ninja_dash_in"), "takes": ["animation"],
        "comment": "Runs across toward its target with an animation."},
    "dreamland_boss_start_form": {
        "in": ("dreamland_boss_second_form_start", "dreamland_boss_third_form_start"), "takes": ["phase", "flags", "state"],
        "comment": "Flashes the boss; after the wait starts its next form with its whole vitality."},
    "scroll_layers_apart": {
        "in": ("title_scroll_layers", "attract_opening_zoom"), "takes": ["step"],
        "comment": "Slides the two tile layers so much of a pixel (of 256) a frame, layer A one way and layer B the other."},
    "enemy_climb_up_start": {
        "in": ("enemy_climb_up_front_start", "enemy_climb_up_back_start"), "takes": ["animation"],
        "comment": "Out of the hit checks, a jump's animation, the speed up to reach the step's floor, the x speed stopped."},
    "enemy_climb_up_aside_start": {
        "in": ("enemy_climb_up_left_start", "enemy_climb_up_right_start"),
        "comment": "Out of the hit checks, the jump animation, the speed up to reach the step's floor, the y speed stopped."},
    "enemy_hop_up": {
        "in": ("enemy_hop_start", "enemy_hop_back_start"), "takes": ["animation"],
        "comment": "Out of the hit checks, a jump's animation and a hop up."},
    "bonus_show_two_hints": {
        "in": ("bonus_show_hints_1", "bonus_show_hints_2"), "takes": ["first", "second"],
        "comment": "Shows two of the bonus stage's objects by their placements, the second one behind."},
    "wrestler_wait_to_cry": {
        "in": ("wrestler_beaten_wait", "wrestler_entrance_pose"), "takes": ["palette_effect"],
        "comment": "After a wait, a palette flash and the boss's cry. True until then."},
    "stage_8_start_fall_to_floor": {
        "in": ("stage_8_start_landing", "stage_8_start_player_drop"), "takes": ["animation"],
        "comment": "Falls to the street and stops there with an animation. True while it falls."},
    "goon_gives_up_or_strikes": {
        "in": ("goon_approach_until_close", "goon_dash_until_close"), "takes": ["animation"],
        "comment": "Goes back to thinking if its target is 8 or more away in depth, or strikes with an animation. True if it gives "
                   "up."},
    "enemy_run_the_way_it_faces": {
        "in": ("goon_jump_or_run", "ninja_rush_start"), "takes": ["speed", "frames"],
        "comment": "Turns to its target and runs the way it faces at so much for so many frames."},
    "enemy_start_as_type": {
        "in": ("enemy_become_goon", "unused_become_fat_goon"), "takes": ["setup", "enemy_class", "behaviour", "type"],
        "comment": "Sets an enemy up again as one of a class, with its behaviour and its type, thinking."},
    "dreamland_boss_stand": {
        "in": ("dreamland_boss_chase_rest", "dreamland_boss_charge_wind_up"), "takes": ["animation"],
        "comment": "Stops the boss with an animation for 64 frames."},
    "kid_in_sunglasses_go": {
        "in": ("kid_in_sunglasses_run_in", "kid_in_sunglasses_walk_back_right"), "takes": ["speed", "frames"],
        "comment": "Goes right at so much for so many frames."},
    "story_put_balloon": {
        "in": ("story_actor_player_speaks", "story_actor_player_speaks"), "takes": ["parameter"],
        "names": {"player": "speaker"},
        "comment": "Puts a speaker's balloon, the object after it, over its head, hidden yet."},
    "attract_clear_profile": {
        "in": ("attract_bart_profile_end", "attract_lisa_profile_end"), "takes": ["palettes", "next_phase"],
        "comment": "Ends a profile: the palettes of what comes next, objects and texts cleared."},
    "cloud_devil_sweep": {
        "in": ("cloud_devil_steer", "cloud_devil_steer"), "takes": ["last_down", "last_up"],
        "names": {"left_heading_down": "heading_down", "left_heading_up": "heading_up"},
        "comment": "Turns the heading at the sweep's rate, down or up, and the other way from the last heading on that side."},
    "flying_saxophone_sweep": {
        "in": ("flying_saxophone_steer", "flying_saxophone_steer"), "takes": ["last_down", "last_up"],
        "names": {"left_heading_down": "heading_down", "left_heading_up": "heading_up"},
        "comment": "Turns the heading at the sweep's rate, down or up, and the other way from the last heading on that side."},
    "enemy_go_across_at_target": {
        "in": ("goon_dash_start", "ninja_vanish_move", "zombie_burrow_move"), "takes": ["speed", "frames"],
        "comment": "Goes across toward its target at so much for so many frames."},
    "stage_run": {
        "in": ("stage_1_play", "stage_2_play", "stage_3_cemetery_play", "stage_4_play", "stage_5_play", "stage_6_play",
               "stage_7_play", "stage_8_play", "stage_8_final_fight"),
        "comment": "A frame of a stage's play; when boss_arrived is set the music moves to the stage's next part."},
    "krusty_balloon_run_rebound": {
        "in": ("krusty_balloon_bounce_up", "krusty_balloon_stomp_bounce"),
        "comment": "Bounces the balloon up off the floor, step by step."},
    "police_car_take_hits": {
        "in": ("police_car_driving_off", "police_car_stopped", "police_car_wait"),
        "comment": "Takes the players' hits and, outside stage 1, hurts the enemies it runs into."},
    "enemy_end_action_with_time": {
        "in": ("goon_back_off_walk", "goon_jump_attack_run_end", "gorilla_back_off_end", "fat_goon_thrower_end",
               "fat_goon_back_off_end", "fat_goon_body_slam_end", "one_eared_rabbit_step_forward_end"),
        "comment": "Ends the enemy's action when its time is up."},
    "player_get_free": {
        "in": ("player_struggle", "player_struggle"),
        "comment": "The player gets free of who holds it and escapes."},
    "scripted_object_do_command": {
        "in": ("scripted_object_set_attributes", "scripted_object_set_kind", "scripted_object_set_animation",
               "scripted_object_set_place", "scripted_object_set_speeds", "scripted_object_set_accelerations",
               "scripted_object_toggle_airborne", "scripted_object_set_shadow", "scripted_object_play_sound",
               "scripted_object_set_zoom", "scripted_object_set_zoom_step", "scripted_object_stop",
               "scripted_object_run_script"),
        "comment": "Runs a command of a scripted object's script by its number; the script is past it, at what it takes. Each "
                   "command runs the next one, until one waits."},
    "floor_step_across": {
        "in": ("check_floor_ahead", "check_floor_ahead"), "least": 4, "with": "x_speed",
        "comment": "Notes the level of a step to its side, and tells which side it is on."},
    "floor_step_in_depth": {
        "in": ("check_floor_ahead", "check_floor_ahead"), "least": 4, "with": "y_speed",
        "comment": "Notes the level of a step in front of it or behind it, and tells which."},
    "print_digit_or_blank": {
        "in": ("print_two_digits", "print_four_digits", "print_four_digits"), "names": {"high_digit": "digit"},
        "comment": "Prints a digit at a tile, a blank for a 0, and gives the tile after it."},
    "enemy_start_grab": {
        "in": ("zombie_grab_start", "goon_grab_approach", "fat_goon_grab_approach"),
        "comment": "Heads for its target for up to 64 frames to grab it; with the target down or already held it goes back to "
                   "choosing."},
    "football_player_turn_back": {
        "in": ("football_player_run",) * 5, "least": 3, "most": 3,
        "comment": "Stops the football player and turns its run the other way."},
}

# Functions that are an endless loop with only their parameters round it: as the function called again, what they share with
# the others of their kind is the same
AGAIN = ("scripted_object_set_attributes", "scripted_object_set_kind", "scripted_object_set_animation",
         "scripted_object_set_place", "scripted_object_set_speeds", "scripted_object_set_accelerations",
         "scripted_object_toggle_airborne", "scripted_object_set_shadow", "scripted_object_play_sound",
         "scripted_object_set_zoom", "scripted_object_set_zoom_step", "scripted_object_stop")

# A switch with all its numbers whose last case is said after it, as the functions above have it
LAST = ("scripted_object_run_script",)

# The functions made of a part of a long one, {name: its rule}: "in", the long one; "part", what the part's first statements
# begin with and what its last one does ("": it goes to the end of the list it is in); "comment", "names" and "outs" as above;
# "tells", what the long one does where the part is true, when every way through the part ends doing that or one other thing.
PARTS = {
    "story_actor_waits": {
        "in": "story_actor_run", "part": ("if ((object->story_actor.script_flags & 4u) != 0u)", ""),
        "tells": "story_actor_finish_frame(object);",
        "comment": "True while what the actor's script waits for has not come: another actor, the players standing still, the "
                   "camera at a place, a count that the player's presses may slow, a landing, a place reached, its time, or a "
                   "level of the floor."},
    "story_actor_walk_to_target": {
        "in": "story_actor_run", "part": ("ram.actor_reach = object->box_width;", ""),
        "names": {"operations": "target"},
        "comment": "Walks the actor to its target, looking where it goes. True when it was there already: it has stopped and "
                   "gone on with its script."},
    "story_actor_take_press": {
        "in": "story_actor_waits", "part": ("if (ELEMENT(ram.player_controls, 4u * object->kind + 2u) != 0u)",
                                            "if (ELEMENT(ram.player_controls, 4u * object->kind + 2u) != 0u)"),
        "comment": "A press of the player the actor is makes its count longer, by less each time."},
    "story_put_players_in": {
        "in": "story_actor_put_in", "part": ("ram.story_player_bits = ram.players_present;", "do"),
        "comment": "Puts the players of the game in a scene, each with the story script the actor's script says."},
    "player_stand_jump": {
        "in": "player_stand", "part": ("if (player->player.controls_pressed == BUTTONS_ATTACK_JUMP)", ""),
        "comment": "The jump button of a player who stands: a jump, or with the attack button too an attack in the "
                   "air, or with a weapon in hand throwing it away."},
    "player_stand_attack": {
        "in": "player_stand", "part": ("player->x_speed = 0;\nplayer->player.attack_facing", ""),
        "comment": "The attack button of a player who stands: uses what it carries, takes hold of a heavy object it touches, "
                   "picks up a thing it touches that nobody carries, or attacks."},
    "player_stand_idle": {
        "in": "player_stand", "part": ("ram.players_idle_count++;", ""), "names": {"held_3": "held"},
        "comment": "A player who stands with nothing pressed: gets bored after 160 frames, and after 32 offers a team move to a "
                   "player that touches it."},
    "player_start_walking": {
        "in": "player_walk", "part": ("if (player->player.teamed >= 0)", ""),
        "comment": "The first step of a walk: a player alone starts its walking animation, and one of a team settles the "
                   "team's direction and goes with its partner."},
    "player_stop_at_edges": {
        "in": "player_check_motion", "part": ("moved_y = (((uint16_t)player->y << 8)", "if (player->vitality == 0u)"),
        "comment": "Stops the player before the front line and at the screen's edges."},
    "player_take_team_offer": {
        "in": "player_take_touches", "part": ("if (hit > -0x7D)", ""),
        "comment": "Another player's offer of a team move: if it is for this one and neither is in a team, teams the two up with "
                   "the move of their characters, its sound and its sign."},
    "reunion_choose_rescuer": {
        "in": "stage_8_end_reunion", "part": ("shifts = ram.maggie_rescuer >> 4;", "if (shifts != 0u)"),
        "comment": "Leaves the player who gets Maggie as its bit: the one noted, or with none noted the first who plays."},
    "reunion_place_players": {
        "in": "stage_8_end_reunion", "part": ("ram.reunion_player_bits = ram.players_present;", "for (ram.reunion_player = 0u;"),
        "comment": "Puts the four of the family in: the one who gets Maggie beside her, the others who played standing by, and "
                   "those nobody played walking in. Gives the object after them."},
    "reunion_place_relatives": {
        "in": "stage_8_end_reunion", "part": ("ram.reunion_player = 0x81u;", ""),
        "comment": "Puts Patty, Selma and Grandpa in, walking in behind."},
    "reunion_place_maggie_and_mr_burns": {
        "in": "stage_8_end_reunion", "part": ("OBJECT_NUMBER(29)->flags = OBJECT_SHOWN;", "OBJECT_NUMBER(30)->type = -12;"),
        "comment": "Puts Maggie and Mr. Burns where the fight ended."},
    "enemy_choose_target_again": {
        "in": "enemy_think", "part": ("object->retarget_time = 16u;", ""),
        "comment": "The enemy's target again, every 16 frames: the nearest player, or the one the fewest go after when that one "
                   "has its share. If it is another one it leaves the side it held. Gives the target."},
    "enemy_pick_attack": {
        "in": "enemy_pick_action", "part": ("roll = enemy_random();\nrange_bytes", ""),
        "comment": "Starts one of the range's attacks, by the chance its behaviour gives each; with none it goes on moving."},
    "stage_7_boss_start_charge": {
        "in": "stage_7_boss_approach",
        "part": ("object->x_speed = 0;\nobject->y_speed = 0;\nobject->stage_7_boss.walk_time = 0;", ""),
        "comment": "Starts a charge at the nearest player. Gives 1: it walks no more."},
    "wrestler_start_leap": {
        "in": "wrestler_approach", "part": ("object->state = WRESTLER_JUMP;", ""),
        "comment": "Leaps the way it faces. Gives 1: it walks no more."},
    "name_entry_find_places": {
        "in": "name_entry_set_up", "part": ("ranked = NAME_ENTRY_RANK_NUMBER(0);", "for (ram.players_ranked = 0u;"),
        "comment": "Finds each player's place in the high score table, in the order of their scores; past the tenth there is "
                   "none."},
    "name_entry_draw_column": {
        "in": "name_entry_set_up", "part": ("name_entry_draw_picture(0u, ram.entry_player);", ""),
        "comment": "Draws the column of a player who made the table: its face, its place and its score."},
    "name_entry_start_initials": {
        "in": "name_entry_set_up", "part": ("player_initials = NAME_INITIALS_NUMBER(0);", "for (ram.entry_player = 4u;"),
        "comment": "Starts every player's initials at the letter A."},
    "name_entry_put_maggies": {
        "in": "name_entry_set_up", "part": ("ram.maggie_x_offset = 0u;", "for (ram.entry_player = 7u;"),
        "comment": "Puts in the seven Maggies that walk along the bottom."},
    "bonus_1_take_press": {
        "in": "bonus_1_blow", "part": ("if ((bonus_player_presses_of(record)->value & 0x30u) == 0u)",
                                       "if ((bonus_player_presses_of(record)->value & 0x30u) == 0u)"),
        "comment": "What a press does: the player blows and the balloon grows that frame and does not shrink for the "
                   "next 16; after them, without a press, it shrinks."},
    "bonus_1_stretch": {
        "in": "bonus_1_blow", "part": ("ram.balloon_shrinking = 0u;", "if (object->bonus_1.growth >= 0)"),
        "comment": "Stretches the balloon by its growth, or shrinks it: at random its height first or its width."},
    "clear_sprites_left_over": {
        "in": "write_object_sprites", "part": ("for (;;)", "for (;;)"),
        "comment": "Clears the slots a frame left over, and frees the objects whose slots it had borrowed."},
    "write_zoomed_sprite": {
        "in": "write_object_sprites", "part": ("sprite->flags &= 0xBFu;", ""),
        "comment": "The zoom and the place of a zoomed object's sprite: how far it is from the object is zoomed too. Gives the "
                   "object."},
    "write_frame_sprites": {
        "in": "draw_object", "part": ("if ((uint8_t)(ram.frame_sprites_left + ram.draw_shadow_sprite) < 8u)", ""),
        "comment": "Writes the sprites of the object's frame; when they are more than 8 it borrows another object's slots, and "
                   "with none free it draws nothing."},
    "bear_stomp": {
        "in": "bear_walk", "part": ("ram.screen_shake_on = 1u;", ""),
        "comment": "A step of the bear: shakes the screen and at random, more often the higher the rank, brings down boulders."},
    "bear_walk_to_target": {
        "in": "bear_walk", "part": ("playing_bits = ram.players_playing >> 4;", ""),
        "comment": "Walks the bear to its target, turning to it every 8 frames."},
    "mark_scrolled_layer_edges": {
        "in": "draw_scrolled_layer_edges", "part": ("if (ram.layer_a_edges_on)", "if (ram.layer_b_edges_on)"),
        "comment": "Marks to draw a column of each tile layer when its scroll x crossed 8 pixels since last frame, and a row "
                   "when its scroll y did; and the floor map's, from the floor layer."},
    "draw_marked_layer_columns": {
        "in": "draw_scrolled_layer_edges",
        "part": ("edge_bit = 4u;\nfor (edge_number = 3u; edge_number != 0u; edge_number--)\n{\n"
                 "\tif ((edge_bit & ram.layer_columns_to_draw)", "for (edge_number = 3u;"),
        "comment": "Draws the marked columns, one a frame unless draw_all_layer_edges is set."},
    "draw_marked_layer_rows": {
        "in": "draw_scrolled_layer_edges",
        "part": ("edge_bit = 4u;\nfor (edge_number = 3u; edge_number != 0u; edge_number--)\n{\n"
                 "\tif ((edge_bit & ram.layer_rows_to_draw)", "for (edge_number = 3u;"),
        "comment": "Draws the marked rows, one a frame unless draw_all_layer_edges is set."},
    "bonus_results_show_place": {
        "in": "bonus_results_place_next", "part": ("box->flags = OBJECT_SHOWN;", ""),
        "comment": "Shows a player's place: its sign hops in, and its box and text appear."},
    "spawn_set_up_object": {
        "in": "spawn_stage_objects", "part": ("spawned->type = record->kind;", "spawned->blocked = 0u;"),
        "comment": "Sets a spawn's object up: its type, parameter (the spawn's state), place (just off the right "
                   "edge, or the left with bit 7 of the spawn's flags), height and floor."},
    "continue_shorten_countdowns": {
        "in": "continue_screen", "part": ("player_vars = PLAYER_VALUES_NUMBER(0);",
                                          "for (player_number = 0u;"),
        "comment": "No waiting player's own count is longer than the screen's."},
    "dreamland_boss_chain_build": {
        "in": "dreamland_boss_chain_setup",
        "part": ("previous_piece = object;\ndo\n{\n\tif (ram.chain_pieces_left == 1u)", "do"),
        "comment": "Builds the chain from its base on: its links and at the end its head, each tied to the one before."},
    "dreamland_boss_chain_set_links": {
        "in": "dreamland_boss_chain_setup", "part": ("link_parameters = dreamland_boss_chain_link_parameters;", ""),
        "comment": "Gives each piece of the chain its head and its parameter from the table."},
    "gauge_draw_steps": {
        "in": "gauge_draw_health", "part": ("gauge_tile = gauge_player->gauge_tiles;", ""),
        "comment": "Draws the four tiles of a health gauge with so many steps full."},
    "attract_start_game": {
        "in": "attract", "part": ("ram.marge_lives = 0u;", ""),
        "comment": "Leaves the attract for the game (state 2), with no player in it yet."},
    "pulse_coin_counters": {
        "in": "run_frame", "part": ("if (ram.slot_1_counter_time == 0u)", "if (!ram.four_coin_slots)"),
        "comment": "Pulses the cabinet's coin counters, once for each coin still to count."},
    "take_coins": {
        "in": "run_frame", "part": ("if (coin_inserted(1u))", "if (ram.four_coin_slots)"),
        "comment": "Adds the coins that went in to the credits of their slots."},
    "send_queued_sound": {
        "in": "run_frame", "part": ("queue_place = sound_queue_read();", "if (queue_place != sound_queue_write())"),
        "comment": "Sends the sound board one of the commands the queue holds."},
    "keep_last_scrolls": {
        "in": "run_frame", "part": ("ram.layer_a_last_scroll_x = ram.layer_a_scroll_x;", "ram.last_cemetery_scroll_fraction = "),
        "comment": "Keeps the scrolls and the camera's place, for the next frame to see what they moved."},
    "empty_queues": {
        "in": "boot", "part": ("set_job_queue_write(QUEUED_JOB_NUMBER(0));",
                               "for (entry = 0u; entry < 30u; entry++)\n\tELEMENT(ram.sound_queue"),
        "comment": "Empties the queues of the jobs and of the sound commands."},
    "run_jobs": {
        "in": "boot", "part": ("for (;;)\n{\n\tram.window_bank = GAUGES_DATA;\n\tgauges_draw();", "for (;;)"),
        "comment": "The main loop: draws the gauges and runs the jobs the queue holds, one at a time; with none left it waits "
                   "for the next frame."},
    "put_objects_in_depth_rows": {
        "in": "sort_objects_by_depth", "part": ("for (object = OBJECT_NUMBER(0);", "for (object = OBJECT_NUMBER(0);"),
        "comment": "Puts each object that is on in the row of its y, after those already there."},
    "number_sprites_by_depth": {
        "in": "sort_objects_by_depth", "part": ("row_place = DEPTH_ROW_NUMBER(0);", ""),
        "comment": "Numbers the objects' sprites row by row, and empties the rows."},
    "shift_sprites_across": {
        "in": "move_objects", "part": ("ram.move_slots_left = 8u;\nsprite = sprites_of(object);\n"
                                       "while (sprite->flags != 0u)\n{\n\tsprite->x +=", "while"),
        "comment": "Moves all of an object's sprites to the side, the borrowed ones too."},
    "shift_sprites_along_y": {
        "in": "move_objects", "part": ("ram.move_slots_left = 8u;\nsprite = sprites_of(object);\n"
                                       "while (sprite->flags != 0u)\n{\n\tsprite_step", "while"),
        "comment": "Moves all of an object's sprites up or down, the borrowed ones too; its shadow only with the floor."},
    "football_player_turn_at_edges": {
        "in": "football_player_run", "part": ("if ((floor_ahead(object) & 0xFu) != 0u)", "if ((floor_ahead(object) & 0xFu) != 0u)"),
        "comment": "Turns the football player back at a step of the floor and at the edges of its ground."},
}

# Which of the functions with one body has it, where it is not the first
TWINS = ("enemy_end_action_with_animation", "stage_boss_any_player_down", "stage_boss_next_player_slot",
         "stage_boss_player_is_near", "stage_boss_set_hit_box", "goon_rush_in_start")

# Functions that stay as they are: what they have in common is short, and neither's name would say the other's
APART = ("wrestler_entrance_stand", "burns_robot_gloat_end")
