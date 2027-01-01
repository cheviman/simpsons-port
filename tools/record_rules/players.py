# license:BSD-3-Clause
# copyright-holders:Sebastian Toyos
"""
Name:        players.py
Description: the rules of players/*.c and stages/stage.c for records.py, before it works out which variables are pointers
Version:     0.1.0
Created:     30-12-2026
Modified:    30-12-2026
Author:      Sebastian Toyos

A table's address the C still has after these is a number the game's state keeps: what was left in Y is the kind and the
animation of the player's second sprite when player_start_effect switches it off, and a move's hit (player_set_air_move).
"""

# the scenes that have the same routine: none
_NOTHING = "scene_routine_nothing(); break;"
_SPEAKER = ("pair_balloon_players[(int8_t)((team_partner->kind << 2) + player->kind)]")
_DIGIT_OF_PLAYER = "put_tile_colour(tiles, digit_attribute); put_tile_colour(tiles + 0x40u, digit_attribute);"

FUNCTIONS = {
    "stage_opening": [
        ("routine_record = scene_routines_ADDRESS + (int8_t)(ram.scene << 2); "
         "ram.window_bank = SCENE_ROUTINE(routine_record)->bank; select_data_bank(ram.window_bank); "
         "switch ((uint16_t)(routine_record + 1u)) { "
         "case scene_routines_ADDRESS + 0x1u: stage_1_events(); break; "
         "case scene_routines_ADDRESS + 0x5u: stage_2_events(); break; "
         "case scene_routines_ADDRESS + 0x9u: case scene_routines_ADDRESS + 0x1Du: case scene_routines_ADDRESS + 0x29u: "
         + _NOTHING +
         " case scene_routines_ADDRESS + 0xDu: stage_3_forest_events(); break; "
         "case scene_routines_ADDRESS + 0x11u: stage_3_cemetery_events(); break; "
         "case scene_routines_ADDRESS + 0x15u: stage_4_events(); break; "
         "case scene_routines_ADDRESS + 0x19u: stage_5_events(); break; "
         "case scene_routines_ADDRESS + 0x21u: stage_6_events(); break; "
         "case scene_routines_ADDRESS + 0x25u: stage_7_events(); break; "
         "case scene_routines_ADDRESS + 0x2Du: stage_8_events(); break; }",
         "ram.window_bank = scene_routines[ram.scene].bank; select_data_bank(ram.window_bank); "
         "switch (ram.scene) { "
         "case 0: stage_1_events(); break; "
         "case 1: stage_2_events(); break; "
         "case 2: case 7: case 10: " + _NOTHING +
         " case 3: stage_3_forest_events(); break; "
         "case 4: stage_3_cemetery_events(); break; "
         "case 5: stage_4_events(); break; "
         "case 6: stage_5_events(); break; "
         "case 8: stage_6_events(); break; "
         "case 9: stage_7_events(); break; "
         "case 11: stage_8_events(); break; }",
         "the switch is over the scene's record of scene_routines: it goes by the scene")],

    "gauge_print_count": [
        ("tens_record = big_digits_ADDRESS + (tens_index >> 2); "
         "digit_attribute = BIG_DIGIT(tens_record)->attribute | player_colour; " + _DIGIT_OF_PLAYER +
         " tens_cursor = tens_record + 1u; put_tile(tiles, BIG_DIGIT(tens_cursor - 0x1u)->top); "
         "put_tile(tiles + 0x40u, BIG_DIGIT(tens_cursor - 0x1u)->bottom); tiles++; "
         "units_record = big_digits_ADDRESS + (uint8_t)((count & 0xFu) << 2); "
         "digit_attribute = BIG_DIGIT(units_record)->attribute | player_colour; " + _DIGIT_OF_PLAYER +
         " units_cursor = units_record + 1u; put_tile(tiles, BIG_DIGIT(units_cursor - 0x1u)->top); "
         "put_tile(tiles + 0x40u, BIG_DIGIT(units_cursor - 0x1u)->bottom);",
         "const struct big_digit *digit = NULL; digit = &big_digits[tens_index >> 4]; "
         "digit_attribute = digit->attribute | player_colour; " + _DIGIT_OF_PLAYER +
         " put_tile(tiles, digit->top); put_tile(tiles + 0x40u, digit->bottom); tiles++; "
         "digit = &big_digits[count & 0xFu]; digit_attribute = digit->attribute | player_colour; " + _DIGIT_OF_PLAYER +
         " put_tile(tiles, digit->top); put_tile(tiles + 0x40u, digit->bottom);",
         "the two digits are records of big_digits")],

    "player_steer": [
        ("velocity_record = player_walk_velocities_ADDRESS + (uint8_t)((joystick & JOYSTICK) << 2); "
         "velocity = velocity_record + 2u; x_speed = VELOCITY(velocity_record)->x_speed;",
         "velocity = player_walk_velocities_ADDRESS + ((joystick & JOYSTICK) << 2) + 2u; "
         "x_speed = VELOCITY(player_walk_velocities_ADDRESS + (joystick & JOYSTICK) * 4u)->x_speed;",
         "the velocities by the joystick; the number it gives back is left in the second sprite"),
        ("player_request_scroll(velocity, player);",
         "player_request_scroll(player_walk_velocities_ADDRESS + (joystick & JOYSTICK) * 4u, player);",
         "the scroll is asked with the record", 2)],

    # it reads the record it is given, not the place after it
    "player_request_scroll": [
        ("VELOCITY(velocity - 0x2u)", "VELOCITY(velocity)", "it is given the record", 2)],

    "player_walk": [
        ("velocity = velocity_record + 2u;", "", "the place after the record is only given on"),
        ("player_request_scroll(velocity, player);", "player_request_scroll(velocity_record, player);",
         "the scroll is asked with the record"),
        ("player_team_go_on(velocity, player);", "player_team_go_on(velocity_record + 2u, player);",
         "what was left in Y")],

    "player_place_carried": [
        ("height_address = kind_offsets + 1u; x_offset = CARRIED_OFFSET(kind_offsets)->x;",
         "const struct carried_offset *offset = NULL; offset = CARRIED_OFFSET(kind_offsets); x_offset = offset->x;",
         "one record of offsets"),
        ("height = CARRIED_OFFSET(height_address - 0x1u)->height;", "height = offset->height;", "one record of offsets"),
        ("return height_address;", "return kind_offsets + 1u;", "what is left in Y")],

    "player_set_animation": [
        ("height_address = kind_offsets + 1u; dx = XZ_OFFSET(kind_offsets)->dx;",
         "const struct xz_offset *offset = NULL; offset = XZ_OFFSET(kind_offsets); dx = offset->dx;",
         "one record of offsets"),
        ("height = (uint8_t)(status + XZ_OFFSET(height_address)->dx);", "height = (uint8_t)(status + offset->dz);",
         "the second byte of the record is its height"),
        ("player_take_touches(height_address, player);", "player_take_touches(kind_offsets + 1u, player);",
         "what is left in Y")],

    "player_take_touches": [
        ("team_move = team_move_record + 1u; move = TEAM_MOVE(team_move_record)->move; "
         "player->player.team_move_number = move;",
         "const struct team_move *move_record = NULL; "
         "move_record = &team_moves[(((player->kind << 2) + other->kind) & 0x1F) - 1]; "
         "move = move_record->move; player->player.team_move_number = move;",
         "team_moves is the list from the record after team_moves_by_characters' first, which never comes"),
        ("sound = TEAM_MOVE(team_move - 0x1u)->sound;", "sound = move_record->sound;", "the record's sound"),
        ("first_object_offset = TEAM_MOVE(team_move - 0x1u)->first_object << 2; "
         "team_member = OBJECT(ADDRESS(OBJECT_NUMBER(0)) + first_object_offset); "
         "first_direction_address = team_move + 1u; team_move = first_direction_address + 1u; "
         "team_member->player.team_lead = TEAM_MOVE(first_direction_address - 0x2u)->lead;",
         "team_member = OBJECT(ADDRESS(OBJECT_NUMBER(0)) + (move_record->first_object << 2)); "
         "team_member->player.team_lead = move_record->lead;",
         "the first of the two"),
        ("second_object_offset = TEAM_MOVE(team_move - 0x3u)->second_object << 2; "
         "team_member = OBJECT(ADDRESS(OBJECT_NUMBER(0)) + second_object_offset); facing = team_move - 1u; "
         "team_member->player.team_lead = TEAM_MOVE(facing - 0x2u)->lead - 1u;",
         "team_member = OBJECT(ADDRESS(OBJECT_NUMBER(0)) + (move_record->second_object << 2)); "
         "team_member->player.team_lead = move_record->lead - 1u;",
         "the second of the two"),
        ("player_show_balloon(facing, player, 3u); second_x = team_member->x; facing += 4u; "
         "if ((int16_t)second_x < (int16_t)saved_team_member->x) facing++; "
         "saved_team_member->attributes = (saved_team_member->attributes & 0xBFu) | SECOND_OBJECT_FACING(facing);",
         "player_show_balloon(team_move_record + 2u, player, 3u); second_x = team_member->x; "
         "saved_team_member->attributes = (saved_team_member->attributes & 0xBFu) "
         "| ((int16_t)second_x < (int16_t)saved_team_member->x ? move_record->facing_second_left "
         ": move_record->facing_second_right);",
         "the balloon is left with the place in the record; the facing is one of its two bytes")],

    "update_players": [
        ("slot = ADDRESS(&ram.slot_credits);",
         "struct coin_slot *coin = NULL; coin = COIN_SLOT(ADDRESS(&ram.slot_credits));", "the players' four slots"),
        ("$handler(player, COIN_SLOT(slot));", "$handler(player, coin);", "the player's slot", 5),
        ("slot += 8u;", "coin = AFTER(coin, 1);", "the next player's")],

    "player_hurt_voice": [
        ("player_show_hurt_spark(player, &ignored16, &ignored16_2);",
         "struct object *hit_by = NULL; uint16_t effect = 0; player_show_hurt_spark(player, &hit_by, &effect);",
         "what it gives back is not read; it is not set where no spark shows")],

    "player_second_sprite_balloon": [
        (f"speaker_and_stride = ({_SPEAKER} << 8) | 0xC0u; "
         "speaker_object = OBJECT((uint32_t)(speaker_and_stride >> 8) * (uint8_t)speaker_and_stride "
         "+ ADDRESS(OBJECT_NUMBER(0)));",
         f"speaker_object = OBJECT_NUMBER(2 * {_SPEAKER});",
         "a player is every other object")],
}
