# license:BSD-3-Clause
# copyright-holders:Sebastian Toyos
"""
Name:        record_rules/modes.py
Description: the rules of records.py for the bonuses, the game's modes, the attract and the test mode
Version:     0.1.0
Created:     30-12-2026
Modified:    30-12-2026
Author:      Sebastian Toyos
"""

FUNCTIONS = {}


# ---- the bonuses ----

# a player's wait before its flight and its place in the results, a byte each in a row of four
FUNCTIONS["bonus_1_results"] = [
    ("places = ADDRESS(&ram.results_places); wait_place = ADDRESS(&ram.bonus_1_flight_waits);",
     "struct byte_variable *result_place = NULL, *flight_wait = NULL; "
     "result_place = BYTE_VARIABLE(ADDRESS(&ram.results_places)); "
     "flight_wait = BYTE_VARIABLE(ADDRESS(&ram.bonus_1_flight_waits));", "the two rows"),
    ("BYTE_VARIABLE(wait_place)->value = 0xFu * BYTE_VARIABLE(places)->value; places++; wait_place++;",
     "flight_wait->value = 0xFu * result_place->value; result_place = AFTER(result_place, 1); "
     "flight_wait = AFTER(flight_wait, 1);", "one player's"),
]
FUNCTIONS["bonus_1_fly_away"] = [
    ("wait_place = BYTE_VARIABLE(ADDRESS(wait_place) + 1u);", "wait_place = AFTER(wait_place, 1);", "the next one"),
]

# 0208BD reads "in the game" 3E bytes past the list of the players' records, not in a balloon: the bytes there are the
# high halves of the bonuses' placements' addresses, never 0, so every player's presses count
FUNCTIONS["bonus_1_press_sound"] = [
    ("player_records_place = bonus_1_player_records_ADDRESS;", "", "the list by its name"),
    ("record = BONUS_PLAYER_RECORD(player_records_place); "
     "if (BONUS_PLAYER_RECORD_8(player_records_place + 0x3Eu) != 0u) "
     "presses |= BYTE_VARIABLE(BONUS_PLAYER(record)->presses)->value; player_records_place += 2u;",
     "const struct bonus_player *bonus_player = NULL; "
     "bonus_player = BONUS_PLAYER(bonus_1_player_records[player_counter]); "
     "presses |= BYTE_VARIABLE(bonus_player->presses)->value;", "the test is always true"),
]

# 49D2 + 8 x player is the life each player keeps between stages, in its values
FUNCTIONS["bonus_reward_winners"] = [
    ("health_address = BYTE_VARIABLE(0x49D2u);",
     "struct player_values *values = NULL; values = PLAYER_VALUES(ADDRESS(&ram.player_variables));", "the four players'"),
    ("health_address->value + 0x14u", "values->kept_life + 0x14u", "its life"),
    ("health_address->value = health;", "values->kept_life = health;", "its life"),
    ("health_address = AFTER(health_address, 8);", "values = AFTER(values, 1);", "the next player"),
]

# the text a sign types is at the address it keeps: read there, a letter or '$' and the cursor's move
FUNCTIONS["bonus_results_type_text"] = [
    ("character_place = box->bonus_results.text; text = character_place + 1u; "
     "text_byte = SCRIPT_OPERAND(character_place);",
     "text_byte = SCRIPT_OPERAND(box->bonus_results.text);", "the letter"),
    ("cursor_move = SCRIPT_OPERAND_16(text); box->bonus_results.text = text + 2u;",
     "cursor_move = SCRIPT_OPERAND_16(box->bonus_results.text + 1u); box->bonus_results.text += 3u;",
     "'$' and its two bytes"),
    ("box->bonus_results.text = text;", "box->bonus_results.text++;", "past the letter"),
]

# the box's rows of tiles are one after another in a list the game loads by name
FUNCTIONS["bonus_results_draw_box"] = [
    ("copy_tiles(tiles, box_tiles, 8u);",
     "uint8_t column = 0; for (column = 0u; column < 8u; column++) "
     "put_tile(tiles + column, PICTURE_TILE(box_tiles + column));", "a row, a tile at a time"),
]


# ---- the game's modes ----

FUNCTIONS["end_game"] = [
    ("play_status = ADDRESS(&ram.marge_play_status); health_address = BYTE_VARIABLE(0x49D2u);",
     "struct byte_variable *status = NULL; struct player_values *values = NULL; "
     "status = BYTE_VARIABLE(ADDRESS(&ram.marge_play_status)); "
     "values = PLAYER_VALUES(ADDRESS(&ram.player_variables));", "the four players'"),
    ("BYTE_VARIABLE(play_status)->value", "status->value", "one's"),
    ("health_address->value = 0x28u;", "values->kept_life = 0x28u;", "a full life"),
    ("play_status++; health_address = AFTER(health_address, 8);",
     "status = AFTER(status, 1); values = AFTER(values, 1);", "the next player"),
]

# the players' records are in the program that is always there, whatever bank the continue's screen chooses
FUNCTIONS["continue_screen"] = [
    ("player = player_records[$number];",
     "const struct player *player_record = NULL; player_record = PLAYER(player_records[$number]);",
     "the player's record", 3),
    ("PLAYER(player)", "player_record", "its fields", 5),
]

# the name entry's players: the game keeps the number of the one it writes, the C reads its record by a pointer
FUNCTIONS["name_entry_set_up"] = [
    # (a ranking is two bytes, the player and its place: the original steps over them one at a time)
    ("player_offset = ranked->player << 1; ranked = NAME_ENTRY_RANK(ADDRESS(ranked) + 1u);",
     "player_offset = ranked->player << 1;", "the player"),
    ("ranked->player = 0xFFu; ranked = NAME_ENTRY_RANK(ADDRESS(ranked) + 1u);",
     "ranked->place = 0xFFu; ranked = AFTER(ranked, 1);", "no place"),
    ("ranked->player = place; ranked = NAME_ENTRY_RANK(ADDRESS(ranked) + 1u);",
     "ranked->place = place; ranked = AFTER(ranked, 1);", "its place"),
    ("name_entry_player = TABLE16(name_entry_player_records, (int8_t)player_offset);",
     "const struct name_entry_player *player_record = NULL; "
     "player_record = NAME_ENTRY_PLAYER(name_entry_player_records[(int8_t)player_offset / 2]);", "the ranked player"),
    ("name_entry_player = name_entry_player_records[$number]; ram.entry_player_record = name_entry_player;",
     "ram.entry_player_record = name_entry_player_records[$number]; "
     "player_record = NAME_ENTRY_PLAYER(ram.entry_player_record);", "the one being drawn"),
    ("name_entry_player = ram.entry_player_record;",
     "player_record = NAME_ENTRY_PLAYER(ram.entry_player_record);", "the same, read again"),
    ("NAME_ENTRY_PLAYER(name_entry_player)", "player_record", "its fields", 9),
    ("initials = ADDRESS(&ram.name_entry_initials);",
     "struct name_initials *player_initials = NULL; "
     "player_initials = NAME_INITIALS(ADDRESS(&ram.name_entry_initials));", "three letters a player"),
    ("BYTE_VARIABLE(initials)->value = 0x41u; other_initials_at = WORD_VARIABLE(initials + 1u); "
     "initials = ADDRESS(other_initials_at) + 2u; other_initials_at->value = 0x4040u;",
     "player_initials->initial_1 = 0x41u; player_initials->initial_2 = 0x40u; player_initials->initial_3 = 0x40u; "
     "player_initials = AFTER(player_initials, 1);", "an A and two blanks"),
]
FUNCTIONS["name_entry_edit_initials"] = [
    # (declared first: a rule that leaves in place what it matched cannot declare a type the function had not)
    ("entry_record = ram.entry_player_record;", "const struct name_entry_player *player_record = NULL;", "the same record"),
    ("NAME_ENTRY_PLAYER(name_entry_player)", "player_record", "its fields", 16),
    ("if (BYTE_VARIABLE(player_record->repeat_wait)->value != 0u) "
     "{ repeat_wait = BYTE_VARIABLE(player_record->repeat_wait); repeat_wait->value--; }",
     "struct byte_variable *letter_at = NULL; "
     "player_record = NAME_ENTRY_PLAYER(name_entry_player); "
     "if (BYTE_VARIABLE(player_record->repeat_wait)->value != 0u) "
     "{ repeat_wait = BYTE_VARIABLE(player_record->repeat_wait); repeat_wait->value--; }", "the record once"),
    ("initials = player_record->initials; letter_up_at = BYTE_VARIABLE(initials + (int8_t)initial); "
     "letter_up_at->value++; letter = BYTE_VARIABLE(initials + (int8_t)initial)->value; "
     "if (letter > 0x62u) letter = 0x40u; BYTE_VARIABLE(initials + (int8_t)initial)->value = letter;",
     "letter_at = AFTER(BYTE_VARIABLE(player_record->initials), (int8_t)initial); letter_at->value++; "
     "letter = letter_at->value; if (letter > 0x62u) letter = 0x40u; letter_at->value = letter;", "the next letter"),
    ("initials = player_record->initials; letter_down_at = BYTE_VARIABLE(initials + (int8_t)initial); "
     "letter_down_at->value--; letter = BYTE_VARIABLE(initials + (int8_t)initial)->value; "
     "if (letter < 0x40u) letter = 0x62u; BYTE_VARIABLE(initials + (int8_t)initial)->value = letter;",
     "letter_at = AFTER(BYTE_VARIABLE(player_record->initials), (int8_t)initial); letter_at->value--; "
     "letter = letter_at->value; if (letter < 0x40u) letter = 0x62u; letter_at->value = letter;", "the one before"),
    ("initials = player_record->initials; BYTE_VARIABLE(initials + (int8_t)initial)->value = 0x41u;",
     "AFTER(BYTE_VARIABLE(player_record->initials), (int8_t)initial)->value = 0x41u;", "a new A"),
    ("initials = player_record->initials;", "letter_at = BYTE_VARIABLE(player_record->initials);", "the first one"),
    ("NAME_ENTRY_PLAYER(entry_record)", "NAME_ENTRY_PLAYER(ram.entry_player_record)", "the one the game keeps"),
    ("letter_and_colour = (BYTE_VARIABLE(initials)->value << 8) | letter_colour; initials++;",
     "letter_and_colour = (letter_at->value << 8) | letter_colour; letter_at = AFTER(letter_at, 1);", "each letter"),
]


# ---- the attract ----

# the demo's record and the players' are in the program that is always there; the recorded inputs are where each
# player's playback says
FUNCTIONS["demo_start"] = [
    ("demo_record = demos[$number]; ram.players_playing = DEMO(demo_record)->players; "
     "frames = DEMO(demo_record)->frames; ram.demo_frames = frames; step_at = demo_record + 3u; "
     "demo_cursor = step_at + 1u; ram.game_step = DEMO(step_at - 0x3u)->step;",
     "const struct demo *demo = NULL; const uint16_t *first_inputs = NULL; demo = DEMO(demos[$number]); "
     "ram.players_playing = demo->players; frames = demo->frames; ram.demo_frames = frames; "
     "first_inputs = DATA_LIST(uint16_t, demos[$number] + 4u); ram.game_step = demo->step;",
     "its four inputs follow the step"),
    ("playback = DEMO_PLAYBACK(0x5810u);",
     "playback = DEMO_PLAYBACK(ADDRESS(&ram.demo_frames) + 0x10u);", "10 bytes into the demo's variables"),
    ("player = player_records[$number];",
     "const struct player *player_record = NULL; player_record = PLAYER(player_records[$number]);",
     "the player's record"),
    ("PLAYER(player)", "player_record", "its fields", 5),
    ("inputs = DEMO_INPUT_ENTRY(demo_cursor); demo_cursor += 2u; playback->input = inputs; "
     "playback->frames = DEMO_INPUT(inputs)->frames; playback->controls = DEMO_INPUT(inputs)->controls;",
     "playback->input = *first_inputs; first_inputs++; playback->frames = DEMO_INPUT(playback->input)->frames; "
     "playback->controls = DEMO_INPUT(playback->input)->controls;", "where its playback starts"),
]
_DEMO_PAD = ("controls_2 = ADDRESS(&ram.player_controls) + {at}; update_controls(PLAYER_INPUT(controls_2), $controls);",
             "update_controls(AFTER(PLAYER_INPUT(ADDRESS(&ram.player_controls)), {player}), $controls);", "a player's")
FUNCTIONS["demo_play"] = [
    ("playback = DEMO_PLAYBACK(0x5810u);",
     "playback = DEMO_PLAYBACK(ADDRESS(&ram.demo_frames) + 0x10u);", "10 bytes into the demo's variables"),
    ("input_step = playback->input; playback->controls = DEMO_INPUT(input_step)->controls;",
     "playback->controls = DEMO_INPUT(playback->input)->controls;", "the step's controls"),
    ("input_step += 2u; controls = DEMO_INPUT(input_step)->controls; playback->controls = controls; "
     "playback->controls_inverted = ~controls; playback->frames = DEMO_INPUT(input_step)->frames; "
     "playback->input = input_step;",
     "playback->input += 2u; controls = DEMO_INPUT(playback->input)->controls; playback->controls = controls; "
     "playback->controls_inverted = ~controls; playback->frames = DEMO_INPUT(playback->input)->frames;",
     "the next step"),
    *((_DEMO_PAD[0].format(at=f"0x{4 * player:X}u"), _DEMO_PAD[1].format(player=player), _DEMO_PAD[2])
      for player in (1, 2, 3)),
]
FUNCTIONS["high_scores_wave_out"] = [
    ("SPRITE_ENTRY(0x2000u)", "SPRITE_ENTRY(MEMORY_SPRITES)", "the first sprite"),
]


# ---- the test mode ----

# a test_palette is the palette's place and 16 colours
FUNCTIONS["test_menu_open"] = [
    ("palettes_left = 8u; palette_data = test_mode_palettes_ADDRESS; do { palette_record = palette_data; "
     "palette_data = palette_record + 2u; copy_palette(TEST_PALETTE(palette_record)->destination, palette_data, 0x20u); "
     "palette_data += 0x20u; palettes_left--; } while (palettes_left != 0u);",
     "uint8_t palette = 0, colour = 0; uint16_t colour_place = 0; for (palette = 0u; palette < 8u; palette++) "
     "{ colour_place = test_mode_palettes[palette].destination; for (colour = 0u; colour < 16u; colour++) "
     "set_palette_colour(colour_place + 2u * colour, "
     "TABLE16(test_mode_palettes, palette * 0x22u + 2u + 2u * colour)); }",
     "the eight palettes"),
]

# the two settings that are not the EEPROM's are the premium start's variables
FUNCTIONS["test_write_setting"] = [
    ("BYTE_VARIABLE(setting)->value = value;",
     "if (setting == ADDRESS(&ram.test_premium_coins)) ram.test_premium_coins = value; "
     "else ram.test_premium_start = value;", "the variable"),
]
FUNCTIONS["test_read_setting"] = [
    ("setting_byte = BYTE_VARIABLE(setting)->value;",
     "setting_byte = setting == ADDRESS(&ram.test_premium_coins) ? ram.test_premium_coins : ram.test_premium_start;",
     "the variable"),
]
