"""
Name:        variants.py
Description: what the game's other versions do differently, by rules (tools/core/decompiler/variants.py; game/rules.h has the rules)
Version:     0.1.0
Created:     31-12-2026
Modified:    31-12-2026
Author:      Sebastian Toyos

The versions are the 2 players World one (simpsons2p) and the 2 players Japan one (simpsons2pj). Each line here was read in the C
that tools/decompile.py --set writes of the version, beside the 4 players one's.
"""
import runpy
from pathlib import Path

FOLDER = Path(__file__).resolve().parents[2] / "variants"
APART = ("sound",)


def first(head, lines):
    """What a function does before the rest"""
    return f"{head}\n{{\n", f"{head}\n{{\n{lines}"


SEATS = "	if (game_rules.choose_character)\n	{\n		%s\n		return;\n	}\n"

# ---- two seats, whose players choose their characters ----
CHOOSE_CHARACTER = {
    # (the time to choose is the scene's timer, which these start again)
    **{name: [("	game.scene_timer = 384;\n", "	game.scene_timer = 384;\n	game.seats.seconds_to_choose = 0;\n")]
       for name in ("bonus_1_draw", "bonus_2_draw", "game_over_show")},
    "update_players": [first("void update_players(void)", SEATS % "update_seats();")],
    "player_start_blinking": [("	player[1].attributes = 0;\n",
                               "	if (game_rules.choose_character)\n	{\n"
                               "		/* (the mark says the seat, not the character) */\n"
                               "		player[1].kind = game.seats.of_characters[player->kind];\n"
                               "		player[1].animation = ANIMATION_RESTART | 79;\n	}\n	player[1].attributes = 0;\n")],
    "award_enemy_points": [(
        "			queue_job(((points & 0x30) >> 4) + 3, points & 0xF);\n			object->points = 0;\n",
        "			uint8_t winner = (points & 0x30) >> 4;\n"
        "			if (game_rules.choose_character)\n"
        "				winner = game.seats.of_characters[winner];\n"
        "			if (winner != NO_SEAT)\n"
        "			{\n"
        "				queue_job(winner + 3, points & 0xF);\n"
        "				object->points = 0;\n"
        "			}\n")],
    "gauges_draw": [("	if (!game.gauges_shown)\n		return;\n", "	if (!game.gauges_shown)\n		return;\n" + SEATS % "seats_draw_gauges();")],
    "gauge_draw_steps": [
        ("/* Draws the four tiles of a health gauge with so many steps full. */\n"
         "static void gauge_draw_steps(const struct gauge_player *gauge_player, uint8_t gauge_steps)\n{\n"
         "	uint8_t column = cell_column(gauge_player->gauge_tiles);\n"
         "	uint8_t row = cell_row(gauge_player->gauge_tiles);\n\n",
         "/* Draws the four tiles of a health gauge with so many steps full, in the colours given. */\n"
         "static void gauge_draw_steps(uint8_t column, uint8_t row, uint8_t gauge_steps, uint8_t colours)\n{\n"),
        ("row, 0x8D, 0xC0)", "row, 0x8D, colours)"), ("row + 1, 0x9D, 0xC0)", "row + 1, 0x9D, colours)"),
        ("row, 0x85, 0xC0)", "row, 0x85, colours)"), ("row + 1, 0x95, 0xC0)", "row + 1, 0x95, colours)"),
        ("step_record->top, 0xC0)", "step_record->top, colours)"), ("step_record->bottom, 0xC0)", "step_record->bottom, colours)"),
        # (what moves the gauge, which the four seats' health and the two's share)
        ("			if (gauge_steps < 8)\n				gauge_steps = 0;\n			else\n				gauge_steps -= 8;\n		}\n		column++;\n	}\n}\n",
         "			if (gauge_steps < 8)\n				gauge_steps = 0;\n			else\n				gauge_steps -= 8;\n		}\n		column++;\n	}\n}\n\n"
         "/* Moves a health gauge one step toward the one given, each 2 frames: the step it is at now; false, it is not time to draw it\n"
         "   again. */\n"
         "static bool gauge_next_step(struct player_counters *gauge_counters, uint8_t target_step, uint8_t *gauge_steps)\n{\n"
         "	if (gauge_counters->gauge_delay != 0)\n		return false;\n"
         "	if (target_step != gauge_counters->gauge_step)\n	{\n"
         "		if (target_step < gauge_counters->gauge_step)\n			gauge_counters->gauge_step--;\n"
         "		else\n			gauge_counters->gauge_step++;\n"
         "		gauge_counters->gauge_delay = 2;\n	}\n"
         "	*gauge_steps = gauge_counters->gauge_step;\n	return true;\n}\n")],
    "gauge_draw_health": [
        ("	struct player_counters *gauge_counters = gauge_player_counters_of(gauge_player);\n	uint8_t target_step", "	uint8_t target_step"),
        ("	uint8_t step_change;\n"
         "	if (target_step == gauge_counters->gauge_step)\n		step_change = 2;\n"
         "	else\n		step_change = target_step <= gauge_counters->gauge_step;\n"
         "	uint8_t gauge_steps = gauge_counters->gauge_step;\n"
         "	if (gauge_counters->gauge_delay != 0)\n		return;\n"
         "	if (step_change != 2)\n	{\n"
         "		if (step_change == 1)\n			gauge_steps--;\n"
         "		else\n			gauge_steps++;\n"
         "		gauge_counters->gauge_step = gauge_steps;\n"
         "		gauge_counters->gauge_delay = 2;\n	}\n"
         "	gauge_draw_steps(gauge_player, gauge_steps);\n",
         "	uint8_t gauge_steps;\n"
         "	if (gauge_next_step(gauge_player_counters_of(gauge_player), target_step, &gauge_steps))\n"
         "		gauge_draw_steps(cell_column(gauge_player->gauge_tiles), cell_row(gauge_player->gauge_tiles), gauge_steps, 0xC0);\n")],
    "game_mode_frame": [
        ("	gauges_count_delays();\n", "	gauges_count_delays();\n	if (game_rules.choose_character)\n		find_seats_of_characters();\n"),
        ("	case GAME_CONTINUE_PHASE:\n", "	case GAME_CONTINUE_PHASE:\n	case GAME_CHOOSING_PHASE:\n")],
    "end_game": [(
        "			values->kept_life = 40;\n",
        "			if (game_rules.choose_character)\n"
        "				game.player_variables[game.seats.characters[4 - players_left]].kept_life = 40;\n"
        "			else\n"
        "				values->kept_life = 40;\n")],
    "game_phase_check": [("		continue_screen();\n		return;\n",
                          "		continue_screen();\n		return;\n	case GAME_CHOOSING_PHASE:\n		check_seat_choosing();\n		return;\n")],
    "continue_screen": [
        first("void continue_screen(void)",
              "	if (game_rules.choose_character && (game.play_statuses[0] != PLAY_STATUS_OUT || game.play_statuses[1] != PLAY_STATUS_OUT))\n	{\n"
              "		continue_end();\n		resume_stage_music();\n		game.mode_phase = GAME_CHOOSING_PHASE;\n		clear_text_layer();\n		return;\n	}\n"),
        ("	if ((game.player_controls[0].pressed | game.player_controls[1].pressed | game.player_controls[2].pressed | game.player_controls[3].pressed) & BUTTON_ATTACK)\n",
         "	uint8_t pressed = game.player_controls[0].pressed | game.player_controls[1].pressed | game.player_controls[2].pressed | game.player_controls[3].pressed;\n"
         "	if (game_rules.choose_character)\n"
         "		pressed = game.seats.inputs[0].pressed | game.seats.inputs[1].pressed;\n"
         "	if (pressed & BUTTON_ATTACK)\n")],
    "portraits_start": [("	game.step_timer = 1920;\n", "	if (!game_rules.choose_character)\n		game.step_timer = 1920;\n")],
    "portraits_run": [("	if (game.layer_clear_pending)\n		return;\n",
                       "	if (game.layer_clear_pending)\n		return;\n" + SEATS % "portraits_run_choice();")],
    "portraits_wait": [first("void portraits_wait(void)", SEATS % "portraits_wait_choice();")],
    "game_start_draw_portraits": [("	show_screen();\n", "	show_screen();\n	if (game_rules.choose_character)\n		game_start_put_cursors();\n")],
    "portrait_run": [first("void portrait_run(struct object *object, const struct portrait_record *portrait_record)",
                           SEATS % "portrait_run_choice(object, portrait_record);")],
    "portrait_start": [("	object->portrait.step++;\n",
                        "	if (!game_rules.choose_character)\n	{\n		object->portrait.step++;\n		return;\n	}\n"
                        "	object[1].flags = OBJECT_FREE;\n	object->portrait.portrait_frame = 17;\n	object->portrait.frame_wait = 2;\n	object->state = PORTRAIT_TURNS;\n")],
    "portrait_blink_now_and_then": [("		object->portrait.step++;\n",
                                     "		if (game_rules.choose_character)\n			object->state++;\n		else\n			object->portrait.step++;\n")],
    "portrait_wait_animation": [(
        "	if (object->animation_flags & ANIMATION_ENDED)\n		object->portrait.step--;\n",
        "	if (!(object->animation_flags & ANIMATION_ENDED))\n		return;\n	if (game_rules.choose_character)\n		object->state--;\n	else\n		object->portrait.step--;\n")],
    "attract_run_scene": [(
        "	if (game.coins_inserted != 0)\n",
        "	bool credit_waits = game_rules.choose_character && !game.separate_coin_slots && game.credits != 0;\n\n"
        "	if (game.coins_inserted != 0 || credit_waits && game.mode_step != ATTRACT_COIN_TITLE)\n")],
    "attract": [("	game.gauges_shown = false;\n", "	game.gauges_shown = false;\n" + SEATS % "attract_seats();")],
    # (with a clear still to be done, another one is not asked for)
    "coin_title_start": [("	queue_job(0, 0);\n",
                          "	if (!game_rules.choose_character || !game.layer_clear_pending)\n		queue_job(0, 0);\n")],
    "coin_title_draw": [("	attract_title_draw();\n", "	attract_title_draw();\n	if (game_rules.choose_character)\n		coin_title_show_credits();\n")],
    "coin_title_blink": [("	print_game_text(0x80, erase + 18);\n",
                          "	if (game_rules.choose_character && game.credits != 0)\n		erase++;\n	print_game_text(0x80, erase + 18);\n")],
    "demo_start": [
        ("	memset(game.demo_playbacks, 0, sizeof(game.demo_playbacks));\n",
         "	if (!game_rules.choose_character)\n		memset(game.demo_playbacks, 0, sizeof(game.demo_playbacks));\n"),
        ("	struct demo_playback *playback = &game.demo_playbacks[0];\n",
         "	if (game_rules.choose_character)\n	{\n		demo_start_seats(demo);\n		game.mode_phase++;\n		return;\n	}\n"
         "	struct demo_playback *playback = &game.demo_playbacks[0];\n")],
    "demo_play": [
        ("		playback->controls = playback->input->controls;\n		if (--playback->frames == 0)\n",
         "		if (game_rules.choose_character && demo_player >= SEATS)\n			continue;\n"
         "		playback->controls = playback->input->controls;\n		if (--playback->frames == 0)\n"),
        ("	game.demo_playbacks[0].controls = ~game.demo_playbacks[0].controls;\n",
         SEATS % "demo_play_seats();" + "	game.demo_playbacks[0].controls = ~game.demo_playbacks[0].controls;\n")],
    "run_frame": [
        ("	game.coin_inputs = ~coin_switches();\n",
         "	game.coin_inputs = ~coin_switches();\n"
         "	if (game_rules.choose_character)\n"
         "		game.players_joined = (~player_switches(0) & BUTTON_START) >> 1 | (~player_switches(1) & BUTTON_START);\n"),
        ("	read_controls(0);\n	read_controls(1);\n	read_controls(2);\n	read_controls(3);\n",
         "	if (game_rules.choose_character)\n	{\n		read_seat_controls(0);\n		read_seat_controls(1);\n	}\n	else\n	{\n"
         "		read_controls(0);\n		read_controls(1);\n		read_controls(2);\n		read_controls(3);\n	}\n")],
    "take_coins": [("	if (game.four_coin_slots)\n", SEATS % "take_service_credit();" + "	if (game.four_coin_slots)\n")],
    "add_coin": [("	game.coin_slots[0].counter_pulses++;\n",
                  "	if (game_rules.choose_character)\n		slot->counter_pulses++;\n	else\n		game.coin_slots[0].counter_pulses++;\n")],
    "apply_settings": [(
        "	game.coin_slots[1].coins_per_credit = game.coin_slots[0].coins_per_credit;\n",
        "	game.coin_slots[1].coins_per_credit = game.coin_slots[0].coins_per_credit;\n"
        "	if (game_rules.choose_character)\n	{\n		/* (each slot has its own) */\n"
        "		coinage_byte = coinages[game.settings[SETTING_COINAGE + 1]];\n"
        "		game.coin_slots[1].credits_per_coins = coinage_byte & 0xF;\n"
        "		game.coin_slots[1].coins_per_credit = coinage_byte >> 4;\n	}\n")],
}

# ---- the bonuses, where the seats' characters are in the middle ----
PLAYED = "	if (!%s->bonus_1.in_game)\n", "	if (!balloon_is_played(%s))\n"


def played(object_, indent="", before="", after=""):
    return tuple(f"{before}{indent}{one % object_}{after}" for one in PLAYED)


BONUSES = {
    "bonus_1_intro_set_up": [("if (!balloon->bonus_1.in_game || ", "if (!balloon_is_played(balloon) || ")],
    "balloon_stop_blowing": [played("balloon")],
    "bonus_1_blow_until_done": [("		HIGH_BYTE(balloon->bonus_player.result) = ",
                                 "		HIGH_BYTE(game.objects[2 * bonus_character_of(balloon_count)].bonus_player.result) = ")],
    "bonus_1_results": [played("balloon", "		"), ("15 * game.results_places[player_counter]", "15 * game.results_places[bonus_character_of(player_counter)]")],
    "bonus_1_take_press": [played("object", "	")],
    "bonus_1_blow": [("	if (object->bonus_1.in_game)\n", "	if (balloon_is_played(object))\n")],
    "bonus_1_take_off": [played("object")],
    "bonus_1_rise": [("if (!object->bonus_1.in_game && ", "if (!balloon_is_played(object) && ")],
    "bonus_1_put_players": [
        ("		bonus_put_placement(balloon, player_number);\n		if (!balloon->bonus_1.in_game)\n			bonus_put_placement(balloon, 16);\n",
         "		if (game_rules.choose_character)\n"
         "			bonus_1_put_with_look(player_number, balloon_is_played(balloon) ? balloon->bonus_1.in_game : 16);\n"
         "		else\n		{\n			bonus_put_placement(balloon, player_number);\n			if (!balloon->bonus_1.in_game)\n"
         "				bonus_put_placement(balloon, 16);\n		}\n"),
        played("balloon", "	", "", "			balloon->zoom_x = "), played("balloon", "	", "", "			balloon->zoom_y = "),
        ("			struct object *placed_part = bonus_put_placement(player_object, balloon_part * 4 + balloon_player_number + 4);\n\n"
         "			if (!player_object->bonus_1.in_game)\n				placed_part = bonus_put_placement(placed_part, 17 + balloon_part);\n",
         "			struct object *placed_part;\n\n"
         "			if (game_rules.choose_character)\n"
         "				placed_part = bonus_1_put_with_look(balloon_part * 4 + balloon_player_number + 4,\n"
         "					balloon_is_played(player_object) ? balloon_part * 4 + player_object->bonus_1.in_game + 4 : 17 + balloon_part);\n"
         "			else\n			{\n"
         "				placed_part = bonus_put_placement(player_object, balloon_part * 4 + balloon_player_number + 4);\n"
         "				if (!player_object->bonus_1.in_game)\n					placed_part = bonus_put_placement(placed_part, 17 + balloon_part);\n			}\n")],
    "bonus_1_take_presses": [first("void bonus_1_take_presses(void)", SEATS % "bonus_1_take_seat_presses();")],
    "bonus_1_set_absent_rates": [played("player_object", "	")],
    "bonus_1_absent_presses": [played("balloon", "	")],
    "bonus_mark_players_in_game": [first("void bonus_mark_players_in_game(void)", SEATS % "bonus_mark_seats_in_game();")],
    "bonus_pan_start": [first("bool bonus_pan_start(struct player_counters *player_counters)",
                              "	if (game_rules.choose_character)\n	{\n		bonus_number_characters();\n		game.step_subphase++;\n		return false;\n	}\n")],
    "bonus_2_set_up": [first("void bonus_2_set_up(void)", "	if (game_rules.choose_character)\n		bonus_number_characters();\n")],
    "bonus_2_portrait_x": [("bonus_2_player_x[game.bonus_2_player_number]", "bonus_2_player_x[bonus_place_of(game.bonus_2_player_number)]")],
    "bonus_results_start": [
        ("	uint8_t column = 16;\n", ""), ("		column += 9;\n", ""),
        ("		object->bonus_results.text_column = column;\n", "		object->bonus_results.text_column = 16 + 9 * bonus_place_of(4 - results_boxes_left);\n")],
    "bonus_results_place_next": [
        ("	uint16_t box_x = 120;\n", ""), ("		box_x += 72;\n", ""),
        ("bonus_results_show_place(box, box_x, box->bonus_results.look)",
         "bonus_results_show_place(box, 120 + 72 * bonus_place_of(4 - placed_result), box->bonus_results.look)")],
    "bonus_results_count_points": [("			bonus_results_print_number(points);\n",
                                    "			if (game_rules.choose_character)\n"
                                    "				game.results_print_column = 17 + 9 * game.seats.bonus_places[4 - results_boxes_left];\n"
                                    "			bonus_results_print_number(points);\n")],
    "bonus_show_player_portraits": [
        ("				else if (game.bonus_results_state == 0 && (player_bits & 1))\n				{\n",
         "				else if (game.bonus_results_state == 0 && game_rules.choose_character)\n"
         "					bonus_show_joined_seat(game.bonus_portrait_player);\n"
         "				else if (game.bonus_results_state == 0 && (player_bits & 1))\n				{\n"),
        ("				portrait->kind = game.bonus_portrait_player + 0xA;\n",
         "				/* (the portraits of a player's number: a seat's is its own) */\n"
         "				portrait->kind = bonus_place_of(game.bonus_portrait_player) + (game_rules.choose_character ? 9 : 0xA);\n"),
        ("\n			portrait->x = game.bonus_portrait_player * 72 + game.bonus_draw_x;\n",
         "\n			portrait->x = bonus_place_of(game.bonus_portrait_player) * 72 + game.bonus_draw_x;\n")],
    "clear_stage_run_variables": [("	game.results_place = 0;\n",
                                   "	game.results_place = 0;\n	memset(game.seats.bonus_places, 0, sizeof(game.seats.bonus_places));\n"
                                   "	memset(game.seats.bonus_characters, 0, sizeof(game.seats.bonus_characters));\n")],
}

# ---- the name entry of two seats ----
NAME_ENTRY = {
    "name_entry_print_score_digit": [("0xA + game.entry_player)", "0xA + name_entry_character(game.entry_player))")],
    "name_entry_find_places": [("players_ranked != 4;", "players_ranked != name_entry_count();")],
    "name_entry_draw_column": [
        ("	name_entry_draw_picture(0, game.entry_player);\n	name_entry_draw_picture(game.entry_player, 4 + game.entry_player);\n"
         "	game.sprite_text_x = player_record->place_x;\n",
         "	uint8_t colour = 0xA + name_entry_character(game.entry_player);\n\n"
         "	if (game_rules.choose_character)\n		name_entry_draw_seat(game.entry_player);\n"
         "	else\n	{\n		name_entry_draw_picture(0, game.entry_player);\n		name_entry_draw_picture(game.entry_player, 4 + game.entry_player);\n	}\n"
         "	game.sprite_text_x = game_rules.choose_character ? 136 + 112 * game.entry_player : player_record->place_x;\n"),
        ("place_tens + '0', 0xA + game.entry_player)", "place_tens + '0', colour)"), ("place % 10 + '0', 0xA + game.entry_player)", "place % 10 + '0', colour)"),
        ("suffix->first, 0xA + game.entry_player)", "suffix->first, colour)"), ("suffix->second, 0xA + game.entry_player)", "suffix->second, colour)"),
        ("game.sprite_text_x = player_record->score_x;", "game.sprite_text_x = game_rules.choose_character ? 128 + 112 * game.entry_player : player_record->score_x;"),
        ("game.entry_score % 10 + '0', game.entry_player + 0xA)", "game.entry_score % 10 + '0', colour)")],
    "name_entry_set_up": [("game.entry_player != 4;", "game.entry_player != name_entry_count();")],
    "name_entry_type_initials": [
        ("count < 4;", "count < name_entry_count();"), ("game.entry_player != 4;", "game.entry_player != name_entry_count();"),
        ("	game.sprite_text_x = 96;\n", "	game.sprite_text_x = game_rules.choose_character ? 152 : 96;\n"),
        ("sprite_text_x + 72;", "sprite_text_x + (game_rules.choose_character ? 112 : 72);")],
    "name_entry_save": [
        ("entries_to_save < 4;", "entries_to_save < name_entry_count();"),
        ("			game.new_high_score_player = ranked->player;\n", "			game.new_high_score_player = name_entry_character(ranked->player);\n"),
        ("name_entry_player_records[game.new_high_score_player]", "name_entry_player_records[ranked->player]")],
    "name_entry_rank_players": [first("void name_entry_rank_players(void)", SEATS % "name_entry_rank_seats();")],
    "name_entry_edit_initials": [
        ("(*name_entry_player_controls_held_of(player_record) & 2)", "name_entry_holds(player_record, 2)"),
        ("(*name_entry_player_controls_held_of(player_record) & 1)", "name_entry_holds(player_record, 1)"),
        ("game.entry_player_record->colour + 0xA", "name_entry_character(game.entry_player_record->colour) + 0xA")],
}

# ---- what the later program does better ----
FORGETS_BLOW = "	if (game_rules.later_fixes)\n		player->player.blow_landed = false;\n"
KEPT_LIFE = "	game.running_player_values->kept_life = player->vitality;\n"
TEAM_STEERS = ("	player_steer(player, player->player.controls | teammate->player.controls);\n"
               "	if (!player->player.attack_started && player->player.team_move_number >= 2 && ((player->player.controls_pressed | teammate->player.controls_pressed) & BUTTON_ATTACK))\n"
               "	{\n		player_team_start_attack(player);\n		return;\n	}\n",
               "	player_steer(player, player->player.controls | teammate->player.controls);\n"
               "	if (!player->player.attack_started && player->player.team_move_number >= 2 && ((player->player.controls_pressed | teammate->player.controls_pressed) & BUTTON_ATTACK))\n"
               "	{\n		player_team_start_attack(player);\n		return;\n	}\n"
               "	if (game_rules.later_fixes)\n		player_team_hit_in_air(player);\n")
STOPS_SOUND = ("	queue_sound_always(SOUND_STOP);\n",
               "	if (game_rules.later_fixes)\n		queue_sound(SOUND_STOP);\n	else\n		queue_sound_always(SOUND_STOP);\n")
TITLE_FRAMES = [("	if (++game.step_subphase == 192 || ", "	if (title_card_next_frame() == 192 || ")]
LATER_FIXES = {
    "check_players_out": [("	queue_sound_always(SOUND_STOP);\n", "	if (!game_rules.later_fixes)\n		queue_sound_always(SOUND_STOP);\n")],
    "reset_for_game": [first("void reset_for_game(void)",
                             "	if (game_rules.later_fixes)\n	{\n		fill_palettes(96, 16, 0);\n		show_screen();\n	}\n")],
    # (a blow that landed is forgotten at the end of the frame)
    "player_keep_life": [(KEPT_LIFE, KEPT_LIFE + FORGETS_BLOW)],
    "player_stand_on_floor": [(KEPT_LIFE, KEPT_LIFE + FORGETS_BLOW)],
    "player_check_motion": [(KEPT_LIFE, KEPT_LIFE + FORGETS_BLOW)],
    "player_jump_attack": [("	if (player->player.jump_attack)\n", "	if (player->player.jump_attack || (game_rules.later_fixes && player->player.blow_landed))\n")],
    "player_die": [("	game.rank_time_step = 0;\n", "	if (game_rules.later_fixes)\n		player->flags = OBJECT_SHOWN;\n	game.rank_time_step = 0;\n")],
    # (the moves of two players)
    "player_team_jump": [TEAM_STEERS],
    "player_team_fall": [
        TEAM_STEERS,
        ("		if (z_speed >= -PIXELS(4))\n		{\n",
         "		if (z_speed >= (game_rules.later_fixes ? -PIXELS(3) : -PIXELS(4)))\n		{\n"
         "			if (game_rules.later_fixes)\n			{\n				player->animation = ANIMATION_RESTART | 100;\n"
         "				player_set_on_floor(player);\n			}\n")],
    "player_team_go_on": [("	teammate->y_speed = 0;\n	player_take_touches(player);\n",
                           "	teammate->y_speed = 0;\n	if (game_rules.later_fixes)\n	{\n		player->damage = 0;\n"
                           "		player->attack = HIT_NONE;\n	}\n	player_take_touches(player);\n")],
    "player_team_thrown": [("		player->damage = 0;\n", "		if (game_rules.later_fixes)\n"
                            "			player->flags &= ~(OBJECT_ATTACKING | OBJECT_INVULNERABLE);\n		player->damage = 0;\n")],
    # (the other objects)
    "goon_balloon_carried": [("	if (object->parent->state == ENEMY_REACT)\n",
                              "	if (object->parent->state == ENEMY_REACT || (game_rules.later_fixes && object->parent->flags == OBJECT_FREE))\n")],
    "hurry_up": [(f"		object->box_{side} = 36;\n", f"		object->box_{side} = game_rules.later_fixes ? 48 : 36;\n")
                 for side in ("width", "depth", "height", "dz")],
    "hurry_up_check_scroll": [("	if (scroll_x == object->hurry_up.scroll_x)\n",
                               "	if (scroll_x == object->hurry_up.scroll_x && !(game_rules.later_fixes && game.enemies_entered != 0))\n")],
    "food_jump_out_expire": [("		object->kind = KIND_HIT_SPARKS;\n		object->animation = ANIMATION_RESTART;\n",
                              "		if (!game_rules.later_fixes)\n		{\n			object->kind = KIND_HIT_SPARKS;\n"
                              "			object->animation = ANIMATION_RESTART;\n		}\n")],
    "food_jump_out_update": [("	case FOOD_JUMP_OUT_VANISH:\n		food_jump_out_vanish(object);\n		break;\n",
                              "	case FOOD_JUMP_OUT_VANISH:\n		if (game_rules.later_fixes)\n		{\n"
                              "			object->kind = KIND_HIT_SPARKS;\n			object->state++;\n		}\n"
                              "		food_jump_out_vanish(object);\n		break;\n"
                              "	case FOOD_JUMP_OUT_VANISHING:\n		food_jump_out_vanish(object);\n		break;\n")],
    # (the scenes: a scroll left from the one before, signs nearer, the dream a little to the side)
    "stage_end_show_players": [("	set_scroll_x(-16);\n", "	set_scroll_x(-16);\n	if (game_rules.later_fixes)\n		game.layer_a_scroll_x = 0;\n")],
    "story_1_redraw": [("	game.layer_b_scroll_x = -16;\n", "	game.layer_b_scroll_x = game_rules.later_fixes ? 0 : -16;\n")],
    "dream_wave_draw_lines": [("line_wave_offset + 0x196)", "line_wave_offset + (game_rules.later_fixes ? 0x1A6 : 0x196))")],
    "dream_wave_straighten": [("set_line_scroll(line, 0x196);", "set_line_scroll(line, game_rules.later_fixes ? 0x1A6 : 0x196);")],
    "bonus_show_ready": [("		object->y = 284;\n", "		object->y = game_rules.later_fixes ? 156 : 284;\n"
                          "		if (game_rules.later_fixes)\n			object->z = 128;\n")],
    "bonus_show_go": [("		object->y = 284;\n", "		object->y = game_rules.later_fixes ? 156 : 284;\n"
                       "		if (game_rules.later_fixes)\n			object->z = 128;\n")],
    "stage_clear_for_setup": [STOPS_SOUND],
    "stage_3_cemetery_setup": [STOPS_SOUND, first("void stage_3_cemetery_setup(void)", "	if (game_rules.later_fixes)\n		game.gauges_shown = false;\n")],
    "stage_4_setup": [STOPS_SOUND],
    "stage_7_title_show": [("	game.step_countdown = 128;\n",
                            "	if (game_rules.later_fixes)\n		game.title_card.picture_wait = 128;\n	else\n		game.step_countdown = 128;\n")],
    "stage_7_title_second_picture": [("	if (--game.step_countdown == 0)\n",
                                      "	uint8_t *picture_wait = game_rules.later_fixes ? &game.title_card.picture_wait : &game.step_countdown;\n"
                                      "	if (--*picture_wait == 0)\n")],
    **{f"stage_{stage}_title_card": TITLE_FRAMES for stage in range(1, 9)},
    **{name: [("	game.step_subphase = 0;\n", "	title_card_forget_frames();\n")] for name in ("stage_title_card", "title_card_none", "title_card_end")},
}

# ---- what the Japan version has of its own ----
JAPAN = runpy.run_path(str(Path(__file__).resolve().parent / "variants_japan.py"))

EDITS = {}
for table in (CHOOSE_CHARACTER, BONUSES, NAME_ENTRY, LATER_FIXES, *JAPAN["EDITS"]):
    for function, edits in table.items():
        EDITS.setdefault(function, []).extend(edits)

# The tables that a rule takes from a version's data, {rule: (the version, [their names])}
TABLES = {
    "choose_character": (1, ["animation_sets", "animation_sets_high", "big_digits", "demos", "game_texts", "gauge_pictures", "name_entry_pictures", "palette_effects",
                              "palette_sets", "palette_sets_high"]),
    "later_fixes": (1, ["player_throw_heights", "screen_shake_steps", "story_scene_settings"]),
    **JAPAN["TABLES"],
}
# ... and those that the program has not: {name: (its type in C, what it is)}
NEW_TABLES, NEW_RECORDS = JAPAN["NEW_TABLES"], JAPAN["NEW_RECORDS"]
