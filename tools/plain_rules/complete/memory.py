# license:BSD-3-Clause
# copyright-holders:Sebastian Toyos
"""
Name:        memory.py
Description: what the game's C had from the arcade's memory and its processor: what it read where nothing of its own was, what it
             wrote and nobody reads
Version:     0.1.0
Created:     01-01-2027
Modified:    01-01-2027
Author:      Sebastian Toyos

tools/core/decompiler/complete.py says how it is written. The board's own functions (board/) go out in settings.py.
"""
# what does nothing
GONE = ["rank_check_frame_limit", "end_sprites_with_no_slot", "ignore_interrupt"]

# what is written and never read
FIELDS = {
    "struct game": ["unused_stage_flag", "list_1_objects_in_play", "child_objects_in_play", "dream_wave_unread_word", "unused_mode_word",
                    "unused_mode_byte", "camera_wait_frames", "sprite_scroll_x_pad", "sprite_scroll_y_pad", "entry_start_camera_y",
                    "last_stage_scroll_x_fraction", "last_stage_scroll_y_fraction", "last_cemetery_scroll", "last_cemetery_scroll_fraction",
                    "bonus_2_player_variables"],
    "struct demo_playback": ["controls_inverted"],
    "struct player_counters": ["unused_04", "unused_06"],
    "struct name_entry_slot": ["sprites"],
    "bear_part": ["rest_x", "rest_y"],
    "bystander": ["unused_x"],
    "charging_scenery": ["floor_cell"],
    "clown_on_ball": ["setup_count"],
    "dreamland_boss_chain": ["path_wait"],
    "dreamland_boss_chain_head": ["holder_attributes"],
    "enemy_hurt": ["kept_attributes"],
    "floor_blocker": ["floor_cell"],
    "ghost_on_rope": ["drop_unused"],
    "item_carrier": ["drop_asked"],
    "krusty_balloon": ["target_heading", "volleys"],
    "krusty_balloon_shot": ["thrower"],
    "krustyland_door": ["unused_x"],
    "moe": ["stopped"],
    "moes_street_scenery_dropper": ["floor_cell"],
    "one_eared_rabbit": ["setup_count"],
    "player": ["team_spare"],
    "police_car_door": ["unused_x"],
    "results_box": ["text_place"],
    "robot": ["spare_count"],
    "scenery": ["floor_cell", "floor_row"],
    "stage_8_boss": ["laughs"],
    "teacup_goon_ride_arm": ["riders_on"],
}

EDITS = {
    # ---- the writes of those fields ----
    "attract_start_game": [
        ("	game.unused_mode_word = 0;\n", ""),
        ("	game.unused_mode_byte = 0;\n", "")],
    "demo_play": [("			playback->controls_inverted = ~playback->controls;\n", "")],
    "name_entry_find_places": [("		no_place_entry->sprites = name_entry_player_sprites_of(player_record);\n", "")],
    "keep_last_scrolls": [
        ("	game.last_stage_scroll_x_fraction = game.camera_x_fraction;\n", ""),
        ("	game.last_stage_scroll_y_fraction = game.camera_y_fraction;\n", ""),
        ("	game.last_cemetery_scroll = game.cemetery_scroll;\n", ""),
        ("	game.last_cemetery_scroll_fraction = game.cemetery_scroll_fraction;\n", "")],
    "apply_settings": [("	game.sprite_scroll_x_pad = 0;\n	game.sprite_scroll_y_pad = 0;\n", "")],
    "clear_scene_variables": [("	game.dream_wave_unread_word = 0;\n", "")],
    "clear_stage_run_variables": [("	game.unused_stage_flag = 0;\n", "")],
    "clear_stage_variables": [
        ("	game.sprite_scroll_x_pad = 0;\n", ""),
        ("	game.sprite_scroll_y_pad = 0;\n", ""),
        ("	game.entry_start_camera_y = 0;\n", ""),
        ("	game.last_stage_scroll_x_fraction = 0;\n", ""),
        ("	game.last_stage_scroll_y_fraction = 0;\n", ""),
        ("	game.last_cemetery_scroll = 0;\n	game.last_cemetery_scroll_fraction = 0;\n", "")],
    "clear_play_variables": [("	game.camera_wait_frames = 0;\n", "")],
    "reset_sprites_and_objects": [("	game.sprite_scroll_x_pad = 0;\n	game.sprite_scroll_y_pad = 0;\n", "")],
    "reset_for_play": [(f"	game.player_gauges[{number}].unused_04 = 0;\n	game.player_gauges[{number}].unused_06 = 0;\n", "") for number in range(4)],
    "dream_wave_start": [("	game.dream_wave_unread_word = 0;\n", "")],
    "player_take_life_off": [("	game.camera_wait_frames = 0;\n", "")],
    "camera_update": [("	if (game.players_push_x > 0)\n		game.camera_wait_frames = 0;\n", "")],
    "camera_next_entry_at_x": [
        ("/* Moving right: counts the frames the camera waits (unless held) and moves to the record's next entry\n   once the camera passes the entry's x. */",
         "/* Moving right: moves to the record's next entry once the camera passes the entry's x. */"),
        ("	if (!game.camera_x_held)\n		game.camera_wait_frames++;\n", "")],
    "camera_entry_start_going_up": [
        ("drops an upward push on y, keeps the camera's y and sets the x move\n   onto the last entry's x.",
         "drops an upward push on y and sets the x move onto the last entry's\n   x."),
        ("	game.entry_start_camera_y = PIXELS(game.camera_y) + game.camera_y_fraction;\n", "")],
    "camera_entry_start_going_down": [
        ("drops a downward push on y, keeps the camera's y and sets the x\n   move onto the last entry's x.",
         "drops a downward push on y and sets the x move onto the last\n   entry's x."),
        ("	game.entry_start_camera_y = PIXELS(game.camera_y) + game.camera_y_fraction;\n", "")],
    "football_player_defeated": [("	game.unused_stage_flag = 0;\n", "")],
    "scene_load_story_settings": [("	game.unused_stage_flag = 0;\n", "")],
    "run_list_1_objects": [
        ("through their handlers, counting them. */", "through their handlers. */"),
        ("	game.list_1_objects_in_play = 0;\n", ""),
        ("			game.list_1_objects_in_play++;\n", "")],
    "run_child_objects": [
        ("through their handlers, counting them. */", "through their handlers. */"),
        ("	game.child_objects_in_play = 0;\n", ""),
        ("			game.child_objects_in_play++;\n", "")],
    "bear_put_parts": [
        ("			part->bear_part.rest_x = part->x;\n", ""),
        ("			part->bear_part.rest_y = part->y;\n", "")],
    "bystander_start": [
        ("	{\n		object->attributes = OBJECT_FACES_LEFT;\n		place &= 0x7F;\n	}\n	object->bystander.unused_x = place * 16;\n",
         "		object->attributes = OBJECT_FACES_LEFT;\n")],
    "charging_scenery_start": [("	object->charging_scenery.floor_cell = FLOOR_CELL_AT(game.floor_cell_column, row);\n", "")],
    "clown_on_ball_start": [("	object->clown_on_ball.setup_count++;\n", "")],
    "dreamland_boss_chain_tie_link": [("	link->dreamland_boss_chain.path_wait = 16;\n", "")],
    "dreamland_boss_chain_setup": [("	object->dreamland_boss_chain.path_wait = 16;\n", "")],
    "dreamland_boss_chain_head_setup": [("	object->dreamland_boss_chain_head.holder_attributes = object->target->attributes;\n", "")],
    "enemy_hurt_become_goon": [("	object->enemy_hurt.kept_attributes = object->attributes;\n", "")],
    "floor_blocker_start": [("	object->floor_blocker.floor_cell = FLOOR_CELL_AT(game.floor_cell_column, row);\n", "")],
    "ghost_on_rope_setup": [("	object->ghost_on_rope.drop_unused = start->unused;\n", "")],
    "item_carrier_start": [("	object->item_carrier.drop_asked = 0;\n", "")],
    "krusty_balloon_aim": [
        ("/* Takes the direction toward the side of its target and the direction to the target itself. */",
         "/* Takes the direction toward the side of its target. */"),
        ("	object->krusty_balloon.target_heading = direction_to(object, target_player);\n", "")],
    "krusty_balloon_throw": [("	shot->krusty_balloon_shot.thrower = object;\n", "")],
    "krusty_balloon_volley_take_position": [("	object->krusty_balloon.volleys = 0;\n", "")],
    "krusty_balloon_volley_pause": [
        ("after a frame waits 64 more and counts the volley. */", "after a frame waits 64 more. */"),
        ("		object->krusty_balloon.volleys++;\n", "")],
    "krustyland_door_start": [("	object->krustyland_door.unused_x = krustyland_door->unused_x * 16;\n", "")],
    "moe_stop": [("		object->moe.stopped = 1;\n", "")],
    "moes_street_scenery_dropper_start": [
        ("		object->moes_street_scenery_dropper.floor_cell = FLOOR_CELL_AT(game.floor_cell_column, row);\n", "")],
    "one_eared_rabbit_start": [("	object->one_eared_rabbit.setup_count++;\n", "")],
    "player_team_release": [("	player->player.team_spare = 0;\n	partner->player.team_spare = 0;\n", "")],
    "police_car_door_start": [("	object->police_car_door.unused_x = police_car_door->unused_x * 16;\n", "")],
    "robot_setup": [("	object->robot.spare_count = 4;\n", "")],
    "scenery_block_floor": [
        ("/* Marks the 3 floor cells under the object as no floor, keeping the cell's old value and place. */",
         "/* Marks the 3 floor cells under the object as no floor, keeping their place. */"),
        ("	object->scenery.floor_cell = FLOOR_CELL_AT(game.floor_cell_column, row);\n", ""),
        ("	object->scenery.floor_row = row;\n", "")],
    "stage_8_boss_walk_on": [
        ("		stage_8_boss_stop_and_start_state(boss, STAGE_8_BOSS_LAUGH);\n		boss->stage_8_boss.laughs++;\n		stage_8_boss_move",
         "		stage_8_boss_stop_and_start_state(boss, STAGE_8_BOSS_LAUGH);\n		stage_8_boss_move"),
        ("		{\n			queue_sound(SOUND_BOSS_LAUGHS);\n			stage_8_boss_stop_and_start_state(boss, STAGE_8_BOSS_LAUGH);\n"
         "			boss->stage_8_boss.laughs++;\n		}\n",
         "		{\n			queue_sound(SOUND_BOSS_LAUGHS);\n			stage_8_boss_stop_and_start_state(boss, STAGE_8_BOSS_LAUGH);\n		}\n")],
    "teacup_goon_ride_arm_put_in_riders": [
        ("	object->teacup_goon_ride_arm.riders_on = 0;\n", ""),
        ("		object->teacup_goon_ride_arm.riders_on++;\n", "")],
    "teacup_goon_leap_off": [("		arm->teacup_goon_ride_arm.riders_on--;\n", "")],
    # (and the player's variables, which were only for that field)
    "bonus_2_player": [
        ("bool bonus_2_player(struct player_values *player_vars, struct object *player, ", "bool bonus_2_player(struct object *player, "),
        ("	game.bonus_2_player_variables = player_vars;\n", "")],
    "bonus_2_intro_try": [("bonus_2_player(&game.player_variables[0], ", "bonus_2_player(")],
    "bonus_2_all_players": [(f"bonus_2_player(&game.player_variables[{seat}], ", "bonus_2_player(") for seat in range(4)],
    "rank_update": [("	rank_check_frame_limit();\n", "")],

    # ---- what the game read of the colours of the text layer's cells, where it followed nothing ----
    "bonus_results_draw_box": [
        ("	/* the original takes the colours of two of the gauges' cells from its x */\n"
         "	uint16_t screen_x = box_x - (cell_colours(LAYER_TEXT, 32, 2) << 8 | cell_colours(LAYER_TEXT, 33, 2));\n", ""),
        ("draw_cells(LAYER_TEXT, screen_x / 8, 11,", "draw_cells(LAYER_TEXT, box_x / 8, 11,")],
    "bonus_results_give_time": [
        ("		/* (from the colours of two of the gauges' cells, as bonus_results_draw_box) */\n"
         "		uint16_t screen_x = 120 + 72 * place - (cell_colours(LAYER_TEXT, 32, 2) << 8 | cell_colours(LAYER_TEXT, 33, 2));\n"
         "		draw_cells(LAYER_TEXT, screen_x / 8, 25,",
         "		draw_cells(LAYER_TEXT, 15 + 9 * place, 25,")],
    "bear_break_out": [
        ("	/* four rows of cells. (The original takes what it keeps of the column, and of the row in its four, from a tile's colour) */\n"
         "	uint8_t kept_bits = cell_colours(LAYER_TEXT, 0, 3);\n"
         "	uint8_t first_column = game.floor_cell_column & kept_bits;\n"
         "	uint8_t first_row = row & (0x1C | kept_bits >> 6);\n"
         "	for (uint16_t column = first_column; column < first_column + 256; column++)\n"
         "		FLOOR_CELL_AT(column, first_row + column / LAYER_COLUMNS) = 0;\n",
         "	/* (the whole rows of four, all along the map) */\n"
         "	uint8_t first_row = row & 0x1C;\n"
         "	for (uint16_t cell = 0; cell < 4 * LAYER_COLUMNS; cell++)\n"
         "		FLOOR_CELL_AT(cell % LAYER_COLUMNS, first_row + cell / LAYER_COLUMNS) = 0;\n")],
    "bear_land": [("		stage_boss_set_state(object, BEAR_CHANGE, 200, ANIMATION_RESTART | 6);\n",
                   "		stage_boss_set_state(object, BEAR_CHANGE, 0, ANIMATION_RESTART | 6);\n")],
    "bear_change": [
        ("/* The beaten bear shrinks as its count runs out, with an effect over it, and then changes into a fat\n   goon. */",
         "/* The beaten bear shrinks at the end of its 256 frames, with an effect over it, and then changes into a fat\n   goon. */"),
        ("	uint8_t wait_before = cell_colours(LAYER_TEXT, 47, 0);\n\n	set_cell_colours(LAYER_TEXT, 47, 0, wait_before - 1);\n"
         "	if (wait_before == 1)\n", "	if (--object->bear.wait == 0)\n"),
        ("	uint8_t wait = cell_colours(LAYER_TEXT, 47, 0);\n"
         "	if (wait == 17)\n	{\n		struct object *new_child = spawn_child_object(object, bear_change_child);\n\n"
         "		wait = new_child != NULL ? ~(new_child->z >> 8) : 0;\n	}\n"
         "	if (wait <= 40)\n",
         "	/* (it does not shrink in the frame that the effect comes in) */\n"
         "	if (object->bear.wait == 17 && spawn_child_object(object, bear_change_child) != NULL)\n		return;\n"
         "	if (object->bear.wait <= 40)\n")],
    "football_player_start_rest": [
        ("/* Starts a rest and checks for hits; the rest's count is written into a tile's colour instead of its own\n   wait. */",
         "/* Starts a rest and checks for hits. */"),
        ("	set_cell_colours(LAYER_TEXT, 60, 0, 0x1E);\n", "")],
    "stage_8_boss_reel": [
        ("/* Reeling or getting up: when the animation ends fights on; in its second phase, after enough blows, it\n   can not be hurt for a while. */",
         "/* Reeling or getting up: when the animation ends fights on; in its second phase it can not be hurt for a\n   while. */"),
        ("	boss->stage_8_boss.count++;\n"
         "	uint8_t players = game.player_count;\n"
         "	/* the original has the table's place for a cell's, and takes its limit from the colours that are there */\n"
         "	uint16_t limits_cell = CELL_NUMBERS + stage_8_boss_hit_limits_address[0];\n"
         "	if (boss->stage_8_boss.count <= cell_colours(LAYER_TEXT, cell_column(limits_cell) + players, cell_row(limits_cell)))\n"
         "	{\n		stage_8_boss_resume(boss);\n		return;\n	}\n", ""),
        ("stage_8_boss_invulnerable_times_by_players[players];", "stage_8_boss_invulnerable_times_by_players[game.player_count];")],
    "obstacle_restore_floor": [
        ("/* Gives the 3 floor cells under the object their old value back. One that never took them has no\n"
         "   place for it: the original's is 0 then, where the colours of the text layer's first row are, out of sight. */",
         "/* Gives the 3 floor cells under the object their old value back, if it took them. */"),
        ("	for (uint8_t floor_columns_left = 3; floor_columns_left != 0; floor_columns_left--)\n	{\n"
         "		if (object->obstacle.floor_taken)\n			FLOOR_CELL_AT(column, row) = old_cell;\n"
         "		else\n			set_cell_colours(LAYER_TEXT, column, 0, old_cell);\n		column++;\n	}\n",
         "	if (object->obstacle.floor_taken)\n"
         "		for (uint8_t floor_columns_left = 3; floor_columns_left != 0; floor_columns_left--)\n		{\n"
         "			FLOOR_CELL_AT(column, row) = old_cell;\n			column++;\n		}\n")],
    "seat_take_character": [
        ("	/* (the original has the seat of the character from a place it takes for another's: the colours of a cell of the text's layer.\n"
         "	   It is right again at the next frame: game_mode_frame) */\n"
         "	game.seats.of_characters[character] = cell_colours(LAYER_TEXT, 9, seat * 4 + 1);\n",
         "	game.seats.of_characters[character] = seat;\n")],
    "player_throw_throwable": [
        ("	if (cell_colours(LAYER_TEXT, 49, 0) != 0)\n	{\n		player_attack_fall(player);\n		return;\n	}\n", "")],
    "draw_tile_picture": [
        ("blank tiles over the place of the first picture. Nobody clears the byte that says so: it has what the camera's move left\n   in it. */",
         "blank tiles over the place of the first picture. */"),
        ("	uint8_t picture_blank = game.layer_move_y >> 8;\n\n	if (picture_number & 0x80)\n	{\n		picture_number = 0;\n		picture_blank++;\n	}\n",
         "	bool picture_blank = picture_number & 0x80;\n\n	if (picture_blank)\n		picture_number = 0;\n")],
    "player_join": [
        ("		/* (draw_tile_picture finds in the camera's move whether its last two digits are 0) */\n"
         "		game.layer_move_y = last_score % 100 << 8;\n", "")],
    "find_layer_column": [("cell_offset / 2, 0);", "cell_offset / 2);")],
    "find_layer_row": [
        ("(row_in_strip + map_place_offset) / 2, 0);", "(row_in_strip + map_place_offset) / 2);"),
        ("row_in_strip / 2, 1);", "row_in_strip / 2);"),
        ("row_in_strip / 2, 2);", "row_in_strip / 2);")],

    # ---- numbers that were places of the arcade's memory, or what one thing left where it had another ----
    "stage_8_boss_random_from": [
        ("/* What the boss's random numbers go on from, by the player it goes for: the original keeps them where another enemy has its target,\n"
         "   and takes what is left there of it. */",
         "/* What the boss's random numbers go on from, by the player it goes for. */"),
        ("	return target_player != NULL ? 0x4A40 + 96 * object_number(target_player) : 0;\n",
         "	static const uint16_t starts[4] = { 0x4A40, 0x4B00, 0x4BC0, 0x4C80 };\n\n	return target_player != NULL ? starts[object_number(target_player) / 2] : 0;\n")],
    "stage_8_boss_face_nearest_player": [("	boss->target = NULL;\n", ""), ("(target_player);\n\n	boss", "(target_player);\n	boss")],
    "stage_8_boss_choose_way": [("		boss->target = NULL;\n", "")],
    "stage_8_boss_start": [("	/* (the original has the number over the kept door) */\n", "")],
    "bonus_pan_start": [
        ("goes on to the camera's pan; it shows nothing, and its one write, kept from\n   the original, sets player 4's countdown seconds to 80. */",
         "goes on to the camera's pan; it shows nothing. The fourth player's\n   count to go on starts again from 80 in it, or its GAME OVER has 64 frames left. */")],
    "burns_breakout_break_wall": [("			/* past the layer's last column the original goes on in the row below */\n",
                                   "			/* (past the layer's last column it goes on in the row below) */\n")],
    "flying_saxophone_setup": [
        ("	/* the original counts its throws in the high byte of its hit box's place, which nothing goes by after this */\n"
         "	object->hit_box = NULL;\n"
         "	object->flying_saxophone.throw_count = game_rules.enemy_balance ? 0x7DC4 : 0x7E68;\n",
         "	object->flying_saxophone.throw_count = game_rules.enemy_balance ? 1 : 2;\n")],
    "flying_saxophone_fly": [
        ("	object->flying_saxophone.throw_count -= 0x100;\n	if ((object->flying_saxophone.throw_count >> 8) & 3)\n",
         "	if (--object->flying_saxophone.throw_count & 3)\n")],
    "fat_goon_body_slam_jump": [
        ("	if (object->enemy_rush.slow_down != 0)\n	{\n"
         "		/* what its last move kept is over; the original leaves its low byte after the direction */\n"
         "		object->fat_goon_delayed.speed = object->enemy_rush.slow_down;\n		object->enemy_rush.slow_down = 0;\n	}\n", "")],
    "game_start_count_down": [("			/* (the original takes one more of its two decimal digits) */\n", "")],
    "story_actor_remove": [
        ("		/* (the original has these two in the same bytes) */\n", ""),
        ("	/* (one with no parent is in no list: the original looks for it among the first tiles' colours) */\n",
         "	/* (one with no parent is in no list) */\n")],
    "player_start_throw_throwable": [("player_set_move_on_floor(THROW_HIT_IN_AIR, ", "player_set_move_on_floor(HIT_NONE, ")],
    "player_start_throw": [("player_set_move_on_floor(THROW_HIT_IN_AIR, ", "player_set_move_on_floor(HIT_NONE, ")],
    "player_start_slingshot_shot": [("player_set_move_on_floor(THROW_HIT_IN_AIR, ", "player_set_move_on_floor(HIT_NONE, ")],
    "request_white_flash": [("	palette_job->flash.flash_layers = flash_layers;\n", "")],

    # ---- what the arcade did with what it had at place 0, where a link was nothing: most of it goes by the place a player last threw
    # something from, which is where the arcade left what it did to a thing no longer held (game.last_throw) ----
    "run_enemies": [
        ("			struct object **target = enemy_target(object);\n\n"
         "			/* (one with no target yet goes for nobody) */\n"
         "			if (*target == NULL)\n				*target = &game.nobody;\n\n", "\n"),
        ("			if (*target == &game.nobody)\n				*target = NULL;\n", ""),
        ("				/* (it is counted as an enemy, below, by the sign of the x it waits for) */\n",
         "				/* (it is counted as an enemy, below, but while it waits for an x left of 0) */\n"),
        ("				/* (it is counted as an enemy, below, by the low byte of a count of its frames) */\n",
         "				/* (it is counted as an enemy, below, 128 frames of every 256) */\n")],
    "clear_object_run_variables": [("	game.list_1_objects_in_play = 0;\n	game.child_objects_in_play = 0;\n", "")],
    "enemy_look_at_target": [
        ("	int16_t dx = target->x - object->x;\n", "	int16_t dx = x_of_target(target) - object->x;\n"),
        ("	int16_t dy = target->y - object->y;\n", "	int16_t dy = y_of_target(target) - object->y;\n"),
        ("	if (!((target_left_bit ^ target->attributes) & OBJECT_FACES_LEFT))\n",
         "	if (!((target_left_bit ^ (target != NULL ? target->attributes : 0)) & OBJECT_FACES_LEFT))\n")],
    "enemy_choose_target_again": [
        ("	if (--target_player->player.attackers < 0)\n", "	if (target_player != NULL && --target_player->player.attackers < 0)\n"),
        ("	if (game.attackers_per_player_limit <= target->player.attackers)\n",
         "	if (target != NULL && game.attackers_per_player_limit <= target->player.attackers)\n"),
        ("		/* (no player in play, and none was ever the least attacked: it goes on with nobody) */\n"
         "		if (target == NULL)\n			target = &game.nobody;\n",
         "		/* (no one, with no player in play and none ever the least attacked) */\n"),
        ("	target->player.attackers++;\n", "	if (target != NULL)\n		target->player.attackers++;\n")],
    "enemy_think": [
        ("object->parameter == 2 && target_player->player.sides_taken < 0xC0)", "object->parameter == 2 && *sides_of_target(target_player) < 0xC0)"),
        ("	if (target_player->player.sides_taken >= 0xC0)\n", "	if (*sides_of_target(target_player) >= 0xC0)\n")],
    "enemy_take_side_on_right": [
        ("	uint8_t taken_sides = target_player->player.sides_taken;\n", "	uint8_t taken_sides = *sides_of_target(target_player);\n"),
        ("	target_player->player.sides_taken = taken_sides | 0x80;\n", "	*sides_of_target(target_player) = taken_sides | 0x80;\n")],
    "enemy_take_side_on_left": [
        ("	uint8_t sides = target_player->player.sides_taken;\n", "	uint8_t sides = *sides_of_target(target_player);\n"),
        ("	target_player->player.sides_taken = sides | 0x40;\n", "	*sides_of_target(target_player) = sides | 0x40;\n")],
    "enemy_pick_action": [
        ("	if ((target_player->state & 0x80) && object->parameter == 1)\n", "	if (target_is_down(target_player) && object->parameter == 1)\n"),
        ("	if (!enemy_on_screen(object) || (target_player->state & 0x80))\n", "	if (!enemy_on_screen(object) || target_is_down(target_player))\n"),
        ("	int16_t floor_difference = target_player->floor_z - object->floor_z;\n",
         "	int16_t floor_difference = floor_of_target(target_player) - object->floor_z;\n")],
    "enemy_walk_to_target_side_step": [("	if (object->floor_z == target->floor_z)\n", "	if (object->floor_z == floor_of_target(target))\n")],
    "enemy_walk_to_target_step": [("	if (object->floor_z == target_player->floor_z)\n", "	if (object->floor_z == floor_of_target(target_player))\n")],
    "enemy_line_up_near_in_x": [("object->floor_z != object->target->floor_z", "object->floor_z != floor_of_target(object->target)")],
    "enemy_line_up_in_x": [("object->floor_z != object->target->floor_z", "object->floor_z != floor_of_target(object->target)")],
    "enemy_back_off_step": [("	if (object->target->vitality != 0)\n", "	if (object->target != NULL && object->target->vitality != 0)\n")],
    "enemy_wait_for_target_to_stand": [("	if (!(object->target->state & 0x80))\n", "	if (!target_is_down(object->target))\n")],
    "check_floor_ahead": [("	if (object->target->floor_z != object->floor_z)\n", "	if (floor_of_target(object->target) != object->floor_z)\n")],
    "goon_wait_for_target_on_floor": [
        ("	struct object *target_player = object->target;\n\n	if (target_player->z != target_player->floor_z)\n", "	if (target_in_air(object->target))\n")],
    "shovel_goon_wait_for_target": [
        ("	struct object *target_player = object->target;\n\n	if (target_player->z != target_player->floor_z)\n", "	if (target_in_air(object->target))\n")],
    "fat_goon_wind_up": [("	if (target->z != target->floor_z)\n", "	if (target_in_air(target))\n")],
    "enemy_walk_to_grab": [("	if ((target->state & 0x80) || ", "	if (target_is_down(target) || ")],
    "goon_grab_try": [("	if (object->flags & OBJECT_WAS_HIT)\n", "	if (target_player != NULL && (object->flags & OBJECT_WAS_HIT))\n")],
    "fat_goon_grab": [("	if (!(object->flags & OBJECT_WAS_HIT))\n", "	if (target == NULL || !(object->flags & OBJECT_WAS_HIT))\n")],
    "zombie_grab_reach": [("	if ((object->flags & OBJECT_WAS_HIT) && ", "	if (target_player != NULL && (object->flags & OBJECT_WAS_HIT) && ")],
    "enemy_start_grab": [
        ("	if ((target_player->state & 0x80) || target_player->player.hold_presses != 0)\n",
         "	if (target_is_down(target_player) || (target_player != NULL && target_player->player.hold_presses != 0))\n")],
    "direction_by_x_distance": [
        ("	int16_t y_distance = other->y - object->y;\n", ""),
        ("static uint8_t direction_by_x_distance(struct object *object, struct object *other, int16_t x_distance)",
         "static uint8_t direction_by_distances(int16_t x_distance, int16_t y_distance)")],
    "direction_to_beside": [
        ("	return direction_by_x_distance(object, other, x_offset + other->x - object->x);\n",
         "	return direction_by_distances(x_offset + x_of_target(other) - object->x, y_of_target(other) - object->y);\n")],
    "direction_to": [
        ("	return direction_by_x_distance(object, other, other->x - object->x);\n}",
         "	return direction_by_distances(x_of_target(other) - object->x, y_of_target(other) - object->y);\n}\n\n"
         "/* The direction from the object to a place. */\n"
         "uint8_t direction_to_place(const struct object *object, const struct place *place)\n{\n"
         "	return direction_by_distances(place->x - object->x, place->y - object->y);\n}")],
    "enemy_release_target": [
        ("	/* (the goons' bomb has no target, and gives one back when it goes off the screen) */\n"
         "	struct object *target = object_or_nobody(object->target);\n"
         "	if (--target->player.attackers < 0)\n",
         "	/* (the goons' bomb has none) */\n"
         "	struct object *target = object->target;\n"
         "	if (target != NULL && --target->player.attackers < 0)\n")],
    "enemy_leave_side": [
        ("		target->player.sides_taken &= 0x7F;\n", "		*sides_of_target(target) &= 0x7F;\n"),
        ("		target->player.sides_taken &= 0xBF;\n", "		*sides_of_target(target) &= 0xBF;\n")],
    "enemy_hurt_start": [
        ("	/* (one that a player broke free of is hurt with nobody that hit it) */\n"
         "	struct object *hitter = object_or_nobody(object->hit_by);\n"
         "	if (hitter->x_speed >= 0)\n	{\n		if (hitter->x_speed == 0)\n		{\n			if (hitter->x < object->x)\n",
         "	/* (no one hit the one that a player broke free of: it flies away from where something was last thrown from) */\n"
         "	struct object *hitter = object->hit_by;\n"
         "	int16_t hitter_speed = hitter != NULL ? hitter->x_speed : 0;\n"
         "	if (hitter_speed >= 0)\n	{\n		if (hitter_speed == 0)\n		{\n			if (x_of_target(hitter) < object->x)\n")],
    "stage_boss_knock_away": [
        ("		/* (stage 3's second boss goes with the first one, which was hit) */\n"
         "		if (!(object_or_nobody(object->hit_by)->attributes & OBJECT_FACES_LEFT))\n",
         "		/* (stage 3's second boss goes with the first one, which was hit: to the right) */\n"
         "		if (object->hit_by == NULL || !(object->hit_by->attributes & OBJECT_FACES_LEFT))\n")],
    "rising_zombie_aim": [
        ("direction_to(object, object_or_nobody(object->rising_zombie.drift_target))", "direction_to(object, object->rising_zombie.drift_target)")],
    "fireman_goon_put_in_missile": [
        ("	/* (no one put the goon in: it is of the stage's list) */\n"
         "	object->attributes = (object->attributes & ~OBJECT_PRIORITY) | (object_or_nobody(object->parent)->attributes & OBJECT_PRIORITY);\n",
         "	/* (one of the stage's list was put in by no one) */\n"
         "	object->attributes &= ~OBJECT_PRIORITY;\n"
         "	if (object->parent != NULL)\n		object->attributes |= object->parent->attributes & OBJECT_PRIORITY;\n")],
    "thrown_object_carried": [
        ("		/* (while the player bends down for it, it is nobody's yet) */\n"
         "		game.thrown_cell_here = object_or_nobody(object->parent)->attributes & OBJECT_PRIORITY;\n",
         "		/* (while the player bends down for it, it is no one's yet) */\n"
         "		game.thrown_cell_here = object->parent != NULL ? object->parent->attributes & OBJECT_PRIORITY : 0;\n")],
    "player_place_carried": [
        ("	object_or_nobody(carried)->x = x_offset + player->x;\n",
         "	if (carried == NULL)\n	{\n		/* (it has just been thrown, and this is where from) */\n"
         "		game.last_throw.x = x_offset + player->x;\n"
         "		game.last_throw.y = player->y - 2;\n"
         "		game.last_throw.z = offset->height + player->z;\n"
         "		return;\n	}\n"
         "	carried->x = x_offset + player->x;\n")],
    "player_place_carried_above": [
        ("	/* (once it is thrown nothing is carried any more) */\n	carried = object_or_nobody(carried);\n", "")],
    "clear_text_layer": [
        ("	game.nobody.x = 0;\n	game.nobody.x_fraction = 0;\n	game.nobody.x_speed = 0;\n"
         "	game.nobody.y = 0;\n	game.nobody.y_fraction = 0;\n	game.nobody.y_speed = 0;\n"
         "	game.nobody.z = 0;\n	game.nobody.z_fraction = 0;\n	game.nobody.z_speed = 0;\n",
         "	/* (a new screen: nothing has been thrown in it) */\n"
         "	game.last_throw.x = 0;\n	game.last_throw.y = 0;\n	game.last_throw.z = 0;\n")],
    "write_object_sprites": [
        ("	if (sprite == NULL)\n	{\n		end_sprites_with_no_slot(object);\n		return object;\n	}\n",
         "	/* (a frame that has filled the slots of the last who lends any has none left for its shadow) */\n"
         "	if (sprite == NULL)\n		return object;\n")],
    "krusty_balloon_knocked_up_stomp": [
        ("	struct object nobody;    /* where it goes with no player standing */\n\n"
         "	nobody.x = 0x6702;\n	nobody.y = 0x5A67;\n	krusty_balloon_stomp(object, &nobody);\n",
         "	/* where it goes with no player standing: far off, to the right and to the back */\n"
         "	static const struct place far_off = { 26370, 23143, 0 };\n\n	krusty_balloon_stomp(object, &far_off);\n")],
    "krusty_balloon_volley_shrink": [
        ("	struct object nobody;    /* where it goes with no player standing */\n",
         "	/* where it goes with no player standing: far off, to the right and to the back */\n"
         "	static const struct place far_off = { 26869, 21866, 0 };\n"),
        ("	nobody.x = 0x68F5;\n	nobody.y = 0x556A;\n	krusty_balloon_stomp(object, &nobody);\n", "	krusty_balloon_stomp(object, &far_off);\n")],
    "krusty_balloon_stomp": [
        ("flies toward the nearest\n   player, falling fast. */", "flies toward the nearest\n   player or, with none standing, far off, falling fast. */"),
        ("void krusty_balloon_stomp(struct object *object, struct object *target)", "void krusty_balloon_stomp(struct object *object, const struct place *far_off)"),
        ("	if (game.stage_player_count != 0)\n		target = game.nearest_player_found;\n"
         "	set_speeds_from_direction(object, direction_to(object, target), ",
         "	uint8_t direction = game.stage_player_count != 0 ? direction_to(object, game.nearest_player_found) : direction_to_place(object, far_off);\n"
         "	set_speeds_from_direction(object, direction, ")],
    "krusty_balloon_keep_target": [("	if (target_player->flags == OBJECT_FREE ||", "	if (target_player == NULL || target_player->flags == OBJECT_FREE ||")],
    "krusty_balloon_wait_for_target": [
        ("	if (target_player->flags != OBJECT_FREE &&", "	if (target_player != NULL && target_player->flags != OBJECT_FREE &&")],
    "krusty_balloon_check_attack_reach": [
        ("	if (other_object->flags == OBJECT_FREE ||", "	if (other_object == NULL || other_object->flags == OBJECT_FREE ||")],
    # (with no room in a list, the arcade went on with what comes after it)
    "stage_3_boss_start": [
        ("		if (partner != NULL)\n		{\n"
         "			/* (its count goes where a child has its parent: the first is 79 to 82 frames, by which object the boss is) */\n"
         "			partner->parent = NULL;\n"
         "			partner->stage_3_boss.join_wait = 74 + (3 * object_number(object) + 2) / 8;\n		}\n"
         "		else\n			partner = object_list_end(stage_3_boss_child->list);\n",
         "		/* (it waits for there to be room for both) */\n"
         "		if (partner == NULL)\n			return;\n"
         "		/* (79 to 82 frames, by which object the first is) */\n"
         "		partner->stage_3_boss.join_wait = 74 + (3 * object_number(object) + 2) / 8;\n")],
    "football_player_start": [
        ("	if (marker == NULL)\n		marker = object_list_end(football_player_child->list);\n",
         "	/* (with no room for it the story goes by the boss himself) */\n	if (marker == NULL)\n		marker = object;\n")],
    "woman_in_apron_start": [
        ("	if (child == NULL)\n		child = object_list_end(woman_in_apron_child->list);\n",
         "	/* (she waits for there to be room for it) */\n	if (child == NULL)\n		return;\n")],
    "stage_7_boss_charging": [
        ("(on its marked\n   frames toward a far point instead)", "(on its marked\n   frames to the side that it is nearer instead)"),
        ("	struct object nobody;    /* where it goes while its frame is marked */\n", ""),
        ("	struct object *aimed_at = game.nearest_player_found;\n"
         "	if (object->animation_flags & ANIMATION_MARK)\n	{\n"
         "		stage_7_boss_set_hit_box(object, 2);\n"
         "		nobody.x = game_rules.boss_balance ? 0 : 0x8080;\n		nobody.y = game_rules.boss_balance ? 0x80C0 : 0;\n"
         "		aimed_at = &nobody;\n	}\n	uint8_t direction = direction_to(object, aimed_at);\n",
         "	uint8_t direction = direction_to(object, game.nearest_player_found);\n"
         "	if (object->animation_flags & ANIMATION_MARK)\n	{\n"
         "		stage_7_boss_set_hit_box(object, 2);\n"
         "		if (game_rules.boss_balance)\n			direction = object->y > 192 ? TURN / 4 : (TURN * 3) / 4;\n"
         "		else\n			direction = object->x > 128 ? 0 : TURN / 2;\n	}\n")],
    "stage_7_boss_start_charge": [
        ("/* Starts a charge at the nearest player. Gives 1: it walks no more. */",
         "/* Starts a charge at the nearest player or, with none standing, to the side that it is nearer. Gives 1: it walks no more. */"),
        ("	struct object nobody;    /* where it goes with no player standing */\n", ""),
        ("	nobody.x = game_rules.boss_balance ? 0 : 0x8080;\n	nobody.y = game_rules.boss_balance ? 0x80C0 : 0;\n"
         "	struct object *other = &nobody;\n", ""),
        ("	if (game.stage_player_count != 0)\n		other = game.nearest_player_found;\n"
         "	object->stage_7_boss.charge_direction = direction_to_beside(object, other, x_offset);\n",
         "	if (game.stage_player_count != 0)\n"
         "		object->stage_7_boss.charge_direction = direction_to_beside(object, game.nearest_player_found, x_offset);\n"
         "	else if (game_rules.boss_balance)\n"
         "		object->stage_7_boss.charge_direction = object->y > 192 ? TURN / 4 : (TURN * 3) / 4;\n"
         "	else\n"
         "		object->stage_7_boss.charge_direction = object->x - (int8_t)x_offset > 128 ? 0 : TURN / 2;\n")],
    "stage_7_boss_approach": [
        ("	int16_t x_difference = object->x - target->x;\n", "	int16_t x_difference = object->x - x_of_target(target);\n"),
        ("	int16_t y_difference = object->y - target->y;\n", "	int16_t y_difference = object->y - y_of_target(target);\n"),
        ("	if (object->stage_7_boss.target->state & 0x80)\n", "	if (target_is_down(target))\n")],
    "stage_7_boss_pick_target": [("	if (target_player->flags == OBJECT_FREE ||", "	if (target_player == NULL || target_player->flags == OBJECT_FREE ||")],
    "wrestler_approach": [("	if (object->wrestler.target->state & 0x80)\n", "	if (target_is_down(target))\n")],
    "wrestler_within_reach": [
        ("	int16_t distance = object->x - target->x;\n", "	int16_t distance = object->x - x_of_target(target);\n"),
        ("		distance = object->y - target->y;\n", "		distance = object->y - y_of_target(target);\n")],
    "wrestler_pick_target": [("	if (target_player->flags == OBJECT_FREE ||", "	if (target_player == NULL || target_player->flags == OBJECT_FREE ||")],
    "burns_robot_target_across": [("	int16_t across = robot->x - target->x;\n", "	int16_t across = robot->x - x_of_target(target);\n")],
    "burns_robot_target_in_depth": [("	int16_t difference_y = target->y - robot->y;\n", "	int16_t difference_y = y_of_target(target) - robot->y;\n")],
    "burns_robot_start_attack": [("	if (robot->burns_robot.target_player->state & 0x80)\n", "	if (target_is_down(robot->burns_robot.target_player))\n")],
    "burns_robot_choose_target": [
        ("	if (current_target->flags == OBJECT_FREE ||", "	if (current_target == NULL || current_target->flags == OBJECT_FREE ||")],
}

HEADERS = {
    "ram.h": [
        ("/* The damage and the hit, a byte each, that a throw or a shot in the air leaves as its move's. Nobody reads them: it is the thing\n"
         "   thrown that hits */\n#define THROW_HIT_IN_AIR 0x7DE1\n", ""),
        ("/* The game's state, in the order the original has it in. What the original has at\n"
         "   one place by turns, now one thing and now another, is a union if the two are of a kind and variables apart if not */\n",
         "/* The game's state */\n"),
        # (past a map's ends there is nothing)
        ("/* The cells of a strip from one of them on, in the first, the second or the third a row goes over ('turn', 0 to 2). Past a map's ends\n"
         "   there is no strip: the original takes the colours of the text layer's tiles for one, two for the number of a block */\n"
         "static inline const uint16_t *map_strip_cells(const struct map_strip *strip, int16_t first, uint8_t turn)\n{\n"
         "	uint16_t text_cell = strip->text_cell + first * 2;\n\n"
         "	return strip->cells != NULL ? strip->cells + first : text_colour_words(text_cell, turn);\n}\n",
         "/* The cells of a strip from one of them on. Past a map's ends there is no strip, and all of them are the first block */\n"
         "static inline const uint16_t *map_strip_cells(const struct map_strip *strip, int16_t first)\n{\n"
         "	static const uint16_t past_the_map[LAYER_COLUMNS];\n\n"
         "	return strip->cells != NULL ? strip->cells + first : past_the_map;\n}\n"),
        ("/* A cell of one of the floor's patterns. There are 152, at the end of the original's program but for 4 bytes: a number past them, which\n"
         "   only a block of a strip past a map's end has, is of the colours of the text layer's tiles too */\n",
         "/* A cell of one of the floor's patterns. There are 152, and a block may have a number past them: it is flat floor, of level 0 */\n"),
        ("	uint16_t number = pattern * 16 + cell;\n\n"
         "	return number < 152 * 16 + 4 ? patterns[number] : text_cell_colours(number - (152 * 16 + 4));\n",
         "	return pattern < 152 ? patterns[pattern * 16 + cell] : 0;\n"),
        ("			uint16_t throw_count;       /* its high byte counts down each throw; when its two low bits are not 0 a\n"
         "			                               volley, else one shot */\n",
         "			uint8_t throw_count;        /* counts down each throw; when its two low bits are not 0 a volley, else one\n"
         "			                               shot */\n"),
        # where an enemy with no target goes
        ("/* The game's state */\nstruct game\n", "/* a place of the floor: x across, y in depth, and z, how high over it */\n"
         "struct place\n{\n	uint16_t x;  /* across */\n	int16_t y;   /* in depth */\n	int16_t z;   /* how high over it */\n};\n\n/* The game's state */\nstruct game\n"),
        ("/* Whether an object is farther left than another; one past the screen's left edge is left of all on it */\n"
         "static inline bool is_left_of(const struct object *object, const struct object *other)\n{\n"
         "	return (int16_t)object->x < (int16_t)other->x;\n}\n",
         "/* Where an enemy goes, and what it finds there: its target or, with none, the place something was last thrown from */\n"
         "static inline uint16_t x_of_target(const struct object *target)\n{\n	return target != NULL ? target->x : game.last_throw.x;\n}\n\n"
         "static inline int16_t y_of_target(const struct object *target)\n{\n	return target != NULL ? target->y : game.last_throw.y;\n}\n\n"
         "/* the height of the floor there */\n"
         "static inline int16_t floor_of_target(const struct object *target)\n{\n	return target != NULL ? target->floor_z : 0;\n}\n\n"
         "/* whether it is over the floor, as what was thrown was */\n"
         "static inline bool target_in_air(const struct object *target)\n{\n"
         "	return target != NULL ? target->z != target->floor_z : game.last_throw.z != 0;\n}\n\n"
         "/* whether it is down */\n"
         "static inline bool target_is_down(const struct object *target)\n{\n	return target != NULL && (target->state & 0x80);\n}\n\n"
         "/* which of its two sides the enemies have taken, 0x80 and 0x40: no more than two come at it at once */\n"
         "static inline uint8_t *sides_of_target(struct object *target)\n{\n"
         "	return target != NULL ? &target->player.sides_taken : &game.last_throw_sides;\n}\n\n"
         "/* Whether an object is farther left than another; one past the screen's left edge is left of all on it */\n"
         "static inline bool is_left_of(const struct object *object, const struct object *other)\n{\n"
         "	return (int16_t)x_of_target(object) < (int16_t)x_of_target(other);\n}\n"),
        ("/* What a link leads to, or the object that is none */\n"
         "static inline struct object *object_or_nobody(struct object *object)\n"
         "{\n"
         "	return object != NULL ? object : &game.nobody;\n"
         "}\n"
         "\n"
         "/* The link an enemy has to the player it goes for: four bosses have it in one of their own */\n"
         "static inline struct object **enemy_target(struct object *object)\n"
         "{\n"
         "	switch (object->type & 0x7F)\n"
         "	{\n"
         "	case ENEMY_TYPE_KRUSTY_BALLOON:\n"
         "		return &object->krusty_balloon.target;\n"
         "	case ENEMY_TYPE_WRESTLER:\n"
         "		return &object->wrestler.target;\n"
         "	case ENEMY_TYPE_STAGE_7_BOSS:\n"
         "		return &object->stage_7_boss.target;\n"
         "	case ENEMY_TYPE_BURNS_ROBOT:\n"
         "		return &object->burns_robot.target_player;\n"
         "	default:\n"
         "		return &object->target;\n"
         "	}\n"
         "}\n"
         "\n"
         "\n"
         "\n"
         "\n", ""),
        ("	/* the shadow of who has no slot left for it: it is not drawn, and what is set of it is the object's below too */\n"
         "	struct sprite_entry nobodys_shadow;\n"
         "\n"
         "	/* the object that is none: the game goes by it, and even moves it, where it follows a link that nothing has set */\n"
         "	struct object nobody;\n"
         "\n",
         "	/* where a player last threw something from, which is where an enemy with no target goes: 0 and 0, out of the screen at its\n"
         "	   bottom left, with nothing thrown since the text was cleared; and which of its two sides the enemies have taken */\n"
         "	struct place last_throw;\n"
         "	uint8_t last_throw_sides;  /* TAKEN_LEFT and TAKEN_RIGHT, as a player's sides_taken */\n"
         "\n"),
        ("/* What comes after the last object of a list (0 enemies, 1, 2 child objects, 3 the stage's event) */\n"
         "static inline struct object *object_list_end(uint8_t list)\n{\n"
         "	return &game.objects[object_lists[list] + object_list_sizes[list]];\n}\n\n", ""),
        # a palette job starts with nothing of the one before it in its slot
        ("			uint8_t flash_layers;             /* the layers the flash was asked for, a bit each; nothing reads it */\n", ""),
        ("		/* what a slot keeps of the effect that ran in it once another job takes the slot. pad_: bytes of the slot\n"
         "		   that this view does not use */\n		struct\n		{\n"
         "			uint8_t pad_1[7];\n			uint16_t pad_2[3];\n			void *pad_3[1];\n"
         "			const struct palette_effect_step *step;  /* the step that effect was on; no job reads it */\n		} last_effect;\n", ""),
        ("/* The step of an effect that a slot of the palette jobs still has, when another job goes over the high byte of its place: the low byte stays */\n"
         "static inline void leave_palette_step(struct palette_job *job)\n"
         "{\n"
         "	if (job->effect.step != NULL)\n"
         "		job->last_effect.step = job->effect.step;\n"
         "	job->effect.step = NULL;\n"
         "}\n"
         "\n"
         "/* Starts a job of a kind in a free slot. Nobody reads what the last job left there (but for a fade, the range it goes on from), and the\n"
         "   original has the new job's things over some of its bytes: what they go over is no longer there */\n"
         "static inline void start_palette_job(struct palette_job *job, uint8_t kind)\n"
         "{\n"
         "	switch (kind)\n"
         "	{\n"
         "	case PALETTE_JOB_LOAD_SETS:\n"
         "		leave_palette_step(job);\n"
         "		job->fade.ranges = 0;\n"
         "		break;\n"
         "	case PALETTE_JOB_EFFECT:\n"
         "		job->last_effect.step = NULL;\n"
         "		job->fade.ranges = job->fade.frames_left = job->fade.ranges_left = 0;\n"
         "		job->flash.frames_left = job->flash.background_sprites_text = 0;\n"
         "		break;\n"
         "	case PALETTE_JOB_BACKGROUND_COLOUR:\n"
         "		leave_palette_step(job);\n"
         "		job->sets.loads = job->sets.set = 0;\n"
         "		break;\n"
         "	case PALETTE_JOB_DARKEN:\n"
         "	case PALETTE_JOB_BRIGHTEN:\n"
         "		job->effect.step = job->last_effect.step = NULL;\n"
         "		job->flash.flash_layers = job->flash.frames_left = job->flash.background_sprites_text = 0;\n"
         "		job->effect.frames_waited = job->effect.delay = job->effect.extra_colours = 0;\n"
         "		break;\n"
         "	case PALETTE_JOB_WHITE_FLASH:\n"
         "		job->effect.step = job->last_effect.step = NULL;\n"
         "		job->fade.ranges = job->fade.frames_left = 0;\n"
         "		break;\n"
         "	case PALETTE_JOB_CLEAR:\n"
         "		/* (it goes over the first byte of the two: the other stays) */\n"
         "		if (job->fade.ranges != 0)\n"
         "			job->flash.frames_left = (uint8_t)job->fade.ranges;\n"
         "		job->fade.ranges = 0;\n"
         "		break;\n"
         "	}\n"
         "	job->kind = kind;\n"
         "}\n",
         "/* Starts a job of a kind in a free slot, with nothing of the one that was there */\n"
         "static inline void start_palette_job(struct palette_job *job, uint8_t kind)\n{\n"
         "	memset(job, 0, sizeof(*job));\n	job->kind = kind;\n}\n"),
        ("/* data of the program symbols.txt and the assets label (their CPU addresses) */\n\n", ""),
        ("/* the program ROM's tables of records, by name: name[i].field */\n", "/* the tables of records, by name: name[i].field */\n"),
        ("/* the tile cell from which stage 8's first boss reads, past it by the players, how many blows it takes before it can\n   not be hurt */\n"
         "extern const void *stage_8_boss_hit_limits_address_data;\n"
         "#define stage_8_boss_hit_limits_address ((const uint16_t *)stage_8_boss_hit_limits_address_data)\n", ""),
    ],
    "video/background_maps.c": [
        ("/* The address of a map block by its number, in the block array of the layer the map is being drawn for. */\n",
         "/* A map block by its number, among those of the layer the map is being drawn for. */\n"),
        ("/* The address of one of layer A's map blocks (18 bytes each) in the scene's area's block array\n   (block_scenes_a). */\n",
         "/* One of layer A's map blocks, of the scene's area (block_scenes_a). */\n"),
        ("/* The address of one of layer B's map blocks (18 bytes each) in the scene's area's block array\n   (block_scenes_b). */\n",
         "/* One of layer B's map blocks, of the scene's area (block_scenes_b). */\n")],
    "game.h": [
        ("uint8_t direction_to(struct object *object, struct object *other);\n",
         "uint8_t direction_to(struct object *object, struct object *other);\n"
         "uint8_t direction_to_place(const struct object *object, const struct place *place);\n")],
}

LINES = {
    # where the arcade had each object
    "ram.h": [r"#define OBJECT_ADDRESS\(n\) .*"],
    # the place of the table of limits, which was taken for a cell's (stage_8_boss_reel)
    "table.c": [r"const void \*stage_8_boss_hit_limits_address_data;", r"	\{ \"stage_8_boss_hit_limits_address\", .*"],
}

# what the texts of the files say of where the arcade had it
EVERYWHERE = [(r"the floor map \(work RAM 4000\): ", "the floor map: "), (r"the game's texts, texts at an address, ", "the game's texts, any other text, ")]


def change(program):
    """The frame's own functions are in a file of its name: nothing interrupts the game"""
    program.text["system/frame.c"] = program.text.pop("system/interrupts.c").replace("system/interrupts.c", "system/frame.c")
    program.text["game.h"] = program.text["game.h"].replace("/* system/interrupts.c: ", "/* system/frame.c: ")
