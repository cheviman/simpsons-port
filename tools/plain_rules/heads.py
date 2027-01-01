# license:BSD-3-Clause
# copyright-holders:Sebastian Toyos
"""
Name:        plain_rules/heads.py
Description: what only the game can tell decompiler/heads.py
Version:     0.1.0
Created:     31-12-2026
Modified:    31-12-2026
Author:      Sebastian Toyos
"""
# (the functions that only give something)
PURE = ("data_place", "bcd_add8", "bcd_add8_carry", "bcd_add16", "konami_divx")

# (a second sprite that goes off or that starts a balloon has, in the original, the kind and the animation that a register was left
#  with, a number handed on through eighteen functions of the player's. Nobody sees it: the one is off before it is drawn, the
#  other puts its own (player_second_sprite_start_balloon). They are a balloon's here, and the number is no more. The comparison of
#  the state leaves the two bytes out while the sprite is off: runtime/include/game/state.h)
NO_LOOK = ("player_start_effect(effect_look >> 8u, effect_look, player, 13u);",
           "player_start_effect(KIND_SPEECH_BALLOONS_2, ANIMATION_RESTART, player, 13u);", "it goes off")

REWRITTEN = {
    "player_take_touches": [NO_LOOK], "player_struggle": [NO_LOOK], "player_get_free": [NO_LOOK],
    # (... but what a throw or a shot in the air leaves as the hit of the move it is: the thing thrown is what hits)
    **{name: [("player_set_move_on_floor(LOOK_LEFT_BY_HELD, ", "player_set_move_on_floor(THROW_HIT_IN_AIR, ", "a hit, not a look")]
       for name in ("player_start_throw_throwable", "player_start_throw", "player_start_slingshot_shot")},
    "player_show_balloon": [("player_start_effect(effect_look >> 8u, effect_look, player, 2u);",
                             "player_start_effect(KIND_SPEECH_BALLOONS_2, ANIMATION_RESTART, player, 2u);", "a balloon")],
    # (the last player's distance, or what was there with no player in the stage: it is put where it is worked out)
    "find_nearest_player": [
        (", distance_low = *p_distance_low;", ";", "with no player nothing is put"),
        ("\t\tdistance_low = distance;\n", "\t\t*p_distance_low = distance;\n", "the one place that has something to put"),
        ("\t*p_distance_low = distance_low;\n", "", "the same"),
        ("int16_t x_distance = 0;", "int16_t x_distance = 0, y_distance = 0;", "a distance is a number with a sign until it has none"),
        ("""				distance = object->y - object_2->y;
				if ((distance & 0x8000u) != 0u)
					distance = -distance;
				distance += x_distance;
""", """				y_distance = object->y - object_2->y;
				if (y_distance < 0)
					y_distance = -y_distance;
				distance = x_distance + y_distance;
""", "the same")],
    # (the height is put in the object, which has its sign)
    "burns_part_fall": [
        ("\tuint16_t new_z = 0;\n", "", "the height it was put at"),
        ("\tnew_z = moved_z >> 8;\n\tif (new_z == 0u || new_z >> 15)\n", "\tif (part->z <= 0)\n", "at the floor or under it")],
    "stage_7_boss_order_ninjas": [
        ("uint8_t other_enemy_count = 0, ninjas_allowed = 0, ninjas_wanted = 0;", "uint8_t other_enemy_count = 0, ninjas_allowed = 0;\n\tint8_t ninjas_wanted = 0;",
         "how many more, or fewer"),
        ("if (ninjas_allowed != other_enemy_count && ninjas_wanted >> 7 == 0u)", "if (ninjas_wanted > 0)", "one difference, neither 0 nor under it")],
    # (what the routine that ran the player's state had left in a register: its partner, or its record. It is read only where the
    #  players are told to stop, and there player_run has split the pair and put it to stand before any state is run)
    "player_team_attack_homer": [
        ("{\n\tif (!ram.players_stop_request)\n", "{\n\tstruct object *partner = NULL;\n\n\tif (!ram.players_stop_request)\n", "who it is"),
        ("\tplayer_team_split(teammate, player);\n\tteammate->flags = ",
         "\tpartner = player_partner_of(player);\n\tplayer_team_split(partner, player);\n\tpartner->flags = ", "the same")],
    # (the box of the results that is the player's, which says who plays: 020C9A "LDA #$056F,U; CMPA #$03", 4F80 + 2F)
    "bonus_2_player": [
        ("\tif ((uint8_t)AFTER(player, 14)->target_dy != 3u)\n", "\tif (AFTER(player, 14)->bonus_results.look != 3u)\n", "the byte's own name")],
    "bonus_2_level": [
        ("if ((player->target_dy & 0x30u) == 0u)", "if ((player->player.controls_pressed & BUTTONS_ATTACK_JUMP) == 0u)", "the byte's own name, and the buttons'")],
    # (the floor's cell and the height it says, which were one variable)
    "ninja_leap_find_floor": [
        ("\tuint8_t floor_value = 0;\n", "\tuint8_t floor_value = 0, floor_z = 0;\n", "two things"),
        ("\tfloor_value = (floor_value & 0xFu) << 3;\n\tif ((uint8_t)object->z <= floor_value)\n",
         "\tfloor_z = (floor_value & 0xFu) << 3;\n\tif ((uint8_t)object->z <= floor_z)\n", "the height"),
        ("\tLOW_BYTE(object->floor_z) = floor_value;\n", "\tLOW_BYTE(object->floor_z) = floor_z;\n", "the height")],
    "player_floor_at_next_place": [
        ("\tbool wall = false;\n\tuint8_t floor_value = 0;\n\tint8_t floor_cell = 0;\n", "\tuint8_t floor_value = 0;\n", "the two results are put where they are known"),
        ("\t\twall = true;\n\t\tfloor_cell = 0;\n\t}\n\telse\n\t{\n\t\twall = false;\n\t\tfloor_cell = (floor_value & 0xFu) << 3;\n\t}\n"
         "\t*p_floor_cell = floor_cell;\n\treturn wall;\n",
         "\t\t*p_floor_cell = 0;\n\t\treturn true;\n\t}\n\t*p_floor_cell = (floor_value & 0xFu) << 3;\n\treturn false;\n", "the same")],
    "take_free_object": [
        ("\tbool slot_found = false;\n", "", "the same"),
        ("""	for (;;)
	{
		if (slot_object->flags != OBJECT_FREE)
		{
			slot_object = AFTER(slot_object, 1);
			slots_left--;
			if (slots_left != 0u)
				continue;
			slot_found = false;
			break;
		}
		set_free_slot_sprites(sprites_of(slot_object));
		clear_object(slot_object);
		set_sprites(slot_object, free_slot_sprites());
		slot_object->flags = OBJECT_HIDDEN;
		slot_found = true;
		break;
	}
	*p_slot = slot_object;
	return slot_found;
""", """	while (slot_object->flags != OBJECT_FREE)
	{
		slot_object = AFTER(slot_object, 1);
		slots_left--;
		if (slots_left == 0u)
		{
			*p_slot = slot_object;
			return false;
		}
	}
	set_free_slot_sprites(sprites_of(slot_object));
	clear_object(slot_object);
	set_sprites(slot_object, free_slot_sprites());
	slot_object->flags = OBJECT_HIDDEN;
	*p_slot = slot_object;
	return true;
""", "the search, and then what is done with what it found")],
    "find_free_object_past_players": [
        ("""	for (;;)
	{
		if (object->flags != OBJECT_FREE)
		{
			object = AFTER(object, 1);
			slots_left--;
			if (slots_left != 0u)
				continue;
			return NULL;
		}
		set_free_slot_sprites(sprites_of(object));
		clear_object(object);
		set_sprites(object, free_slot_sprites());
		object->flags = OBJECT_HIDDEN;
		return object;
	}
""", """	while (object->flags != OBJECT_FREE)
	{
		object = AFTER(object, 1);
		slots_left--;
		if (slots_left == 0u)
			return NULL;
	}
	set_free_slot_sprites(sprites_of(object));
	clear_object(object);
	set_sprites(object, free_slot_sprites());
	object->flags = OBJECT_HIDDEN;
	return object;
""", "the same search")],
    "test_choose_setting_run": [
        ("\tuint8_t colour_low = 0, choice = 0;\n", "\tuint8_t choice = 0;\n", "the same"),
        ("\tif (!setting_chosen)\n\t\tcolour_low = test_mark_setting(setting);\n\telse\n", "\tif (setting_chosen)\n", "both ways end by marking it"),
        ("\t\tcolour_low = test_mark_setting(setting);\n\t\tsetting_chosen = true;\n\t}\n\t*p_choice = colour_low;\n",
         "\t}\n\t*p_choice = test_mark_setting(setting);\n", "the same")],
    # (one sum where the original has two)
    "find_layer_column": [
        ("\t*p_tile_place = map->tiles;\n", "", "it is put once"),
        ("\t*p_tile_place += row_offset + ram.map_place_offset;\n", "\t*p_tile_place = map->tiles + row_offset + ram.map_place_offset;\n", "the same")],
    "find_layer_row": [
        ("\t*p_tile_place = map->tiles;\n", "", "it is put once"),
        ("\t*p_tile_place += tile_offset;\n", "\t*p_tile_place = map->tiles + tile_offset;\n", "the same")],
}
NAMES = {
    "player_stand_on_floor: floor_cell": "floor_z",
    "player_floor_at_next_place: p_floor_cell": "p_floor_z",
    "find_nearest_player: p_distance_low": "p_last_distance",
    "test_print: colour_byte": "colour",
    "test_open_coinage_page: page_and_line": "page",
    # what ram.step_countdown is left with
    "bonus_1_finish: step_offset_and_b": "countdown_value",
    "wrestler_beaten: state": "countdown_value",
    "wrestler_blink_out: state": "countdown_value",
    "print_sprite_letter: colour_2": "colour",
    "chain_link_offset: direction_2": "direction",
    "chain_link_offset: distance": "swap",
    "chain_link_offset: distance_2": "distance",
    "stage_boss_player_is_near: object_2": "player",
    "wrestler_within_reach: object_2": "target",
    "name_entry_draw_picture: column_2": "column",
    "orbit_offset: angle_2": "angle",
    "player_second_sprite_throw: x_speed_high_2": "speed",
    "player_start_throw_throwable: use_index_2": "use_index",
    "player_start_broom_swing: use_index_2": "use_index",
    "blank_absent_player: blank_2": "blank_number",
    "story_actor_remove_children: parent_2": "parent",
}
