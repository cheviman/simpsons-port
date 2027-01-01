# license:BSD-3-Clause
# copyright-holders:Sebastian Toyos
"""
Name:        settings.py
Description: the settings are a structure with a name for each, which the options and the game read and write where it is, and the high
             scores last (tools/core/decompiler/complete.py says what each name here is)
Version:     0.1.0
Created:     01-01-2027
Modified:    01-01-2027
Author:      Sebastian Toyos

The arcade keeps its settings in a chip of 128 numbered bytes, and the game goes by copies of them that it makes as it starts. Here
they are game_settings (runtime/include/game/settings.h), and so are the high scores game_high_scores, which the arcade does not keep:
it fills their table again every time it starts, and every time its options are left. What the options choose counts, as there,
once they are left and the game starts again.
"""
from pathlib import Path

FOLDER = Path(__file__).parent / "settings"

# the chip's: its routines, the copies and the sum; and the pages that tried the arcade's board out, which went by it
GONE_FILES = ["system/eeprom.c", "board"]
GONE = ["test_choose_setting_open", "test_choose_setting_run", "test_mark_setting", "test_write_setting", "test_read_setting"]

_OWN_SLOTS = [("game.separate_coin_slots", "game_settings.separate_coin_slots")]
_LIVES = [("game.lives_per_credit", "game_settings.lives_per_credit")]
_FLIPPED = [("game.flip_screen", "game_settings.flip_screen")]

EDITS = {
    **{name: _OWN_SLOTS for name in (
        "attract_run_scene", "attract", "attract_seats", "coin_title_show_credits", "portraits_run", "gauges_draw", "seats_draw_gauges",
        "player_out", "player_playing", "player_continue_countdown", "seat_out", "seat_playing", "seat_continue_countdown",
        "game_start_join_players", "take_service_credit")},
    "seat_join": [("if (!game.separate_coin_slots && ", "if (!game_settings.separate_coin_slots && "),
                  ("if (!game.separate_coin_slots)", "if (!game_settings.separate_coin_slots)")],
    "player_join": _OWN_SLOTS + _LIVES,
    "seat_take_character": _OWN_SLOTS + _LIVES,
    "player_turn_credits_into_lives": _LIVES,
    "add_coin": _OWN_SLOTS + [("game.first_credit_extra_coins", "game_settings.first_credit_extra_coins")],
    "pulse_coin_counters": [("game.four_coin_slots", "game_settings.separate_coin_slots")],
    "take_coins": [("game.four_coin_slots", "game_settings.separate_coin_slots")],
    "queue_sound": [("game.attract_sound", "game_settings.attract_sound")],
    "rank_add_base": [("game.difficulty_setting", "game_settings.difficulty")],
    "set_spawn_level": [("game.difficulty_setting", "game_settings.difficulty")],
    "dreamland_scroll": _FLIPPED,
    "reset_sprites_and_objects": _FLIPPED,
    "high_scores_print_entries": [("&game.high_scores[", "&game_high_scores[")],
    "high_score_rank": [("game.high_scores[", "game_high_scores[")],
    "insert_high_score": [("&game.high_scores[", "&game_high_scores[")],
    "clear_test_mode_variables": [("	game.test_premium_start = 0;\n	game.test_premium_coins = 0;\n", "")],

    "boot": [
        ("resets the queues and high scores, loads\n   the settings, starts the frames", "resets the queues, applies\n   the settings, starts the frames"),
        ("	if (eeprom_read_byte(0x6F) != 0)\n		flip_layers(true);\n	else\n		flip_layers(false);\n",
         "	flip_layers(game_settings.flip_screen);\n"),
        ("	for (uint8_t entry = 0; entry < 10; entry++)\n	{\n		const uint8_t *record = &default_high_scores[8 * entry];\n\n"
         "		memcpy(game.high_scores[entry].initials, record, 3);\n"
         "		game.high_scores[entry].score = 100 * two_digits(record[3]) + two_digits(record[4]);\n"
         "		game.high_scores[entry].icon = record[5];\n	}\n", ""),
        ("	eeprom_load_settings();\n", "")],
    "apply_settings": [
        ("/* Applies the test mode's saved settings: coinage, coin slots, lives, difficulty, attract sound, screen\n"
         "   flip (layers and sprites), the sound output bit and the first credit's extra coins. */",
         "/* Applies the settings that are not looked at where they count: what the coins of each slot give, the screen\n"
         "   flip (layers and sprites) and the sound output bit. */"),
        ("""	game.coin_slots[0].credits_per_coins = coinages[game.settings[SETTING_COINAGE]];
	uint8_t coinage_byte = game.coin_slots[0].credits_per_coins;
	game.coin_slots[0].credits_per_coins &= 0xF;
	game.coin_slots[1].credits_per_coins = game.coin_slots[0].credits_per_coins;
	game.coin_slots[0].coins_per_credit = coinage_byte >> 4;
	game.coin_slots[1].coins_per_credit = game.coin_slots[0].coins_per_credit;
	if (game_rules.choose_character)
	{
		/* (each slot has its own) */
		coinage_byte = coinages[game.settings[SETTING_COINAGE + 1]];
		game.coin_slots[1].credits_per_coins = coinage_byte & 0xF;
		game.coin_slots[1].coins_per_credit = coinage_byte >> 4;
	}
	if (game.settings[SETTING_COIN_SLOTS] == 0)
	{
		game.separate_coin_slots = true;
		game.four_coin_slots = true;
	}
	else
	{
		game.separate_coin_slots = false;
		game.four_coin_slots = false;
	}
	game.lives_per_credit = game.settings[SETTING_LIVES] + 1;
	game.difficulty_setting = game.settings[SETTING_DIFFICULTY];
	game.attract_sound = game.settings[SETTING_ATTRACT_SOUND];
	if (game.settings[SETTING_SCREEN_FLIP])
""", """	for (uint8_t slot = 0; slot < 2; slot++)
	{
		/* (in the game of two seats each slot has its own) */
		const struct coinage *coinage = &game_settings.coinage[game_rules.choose_character ? slot : 0];

		game.coin_slots[slot].coins_per_credit = coinage->coins;
		game.coin_slots[slot].credits_per_coins = coinage->credits;
	}
	if (game_settings.flip_screen)
"""),
        ("		game.flip_screen = true;\n", ""),
        ("		game.flip_screen = false;\n", ""),
        ("	if (game.settings[SETTING_SOUND_OUTPUT] != 0)\n", "	if (game_settings.stereo)\n"),
        ("	game.first_credit_extra_coins = game.settings[SETTING_FIRST_CREDIT_COINS];\n", "")],

    # the options go by the first seat's stick and buttons, which reach them as the character's that it has: the later program gives
    # the seats theirs here, which the two seats' rules had not
    "test_mode": [("	case TEST_MODE_RUN:\n",
                   "	case TEST_MODE_RUN:\n		if (game_rules.choose_character)\n		{\n"
                   "			/* (the two seats have Marge's and Homer's controls) */\n"
                   "			game.seats.characters[0] = 0;\n			game.seats.characters[1] = 1;\n		}\n")],
}

HEADERS = {
    "table.c": [("const size_t game_table_count = 761;", "const size_t game_table_count = sizeof(game_tables) / sizeof(game_tables[0]);")],
    "ram.h": [
        ("""/* The test mode knows a setting the EEPROM keeps by its cell there: from the first to the last of them */
#define FIRST_SETTING_CELL 0x68
#define LAST_SETTING_CELL 0x77
""", ""),
        ("""/* the digit of the coins each coin setting takes, by the setting plus 1: test_print_coinage */
extern const void *coin_setting_coin_digits_data;
#define coin_setting_coin_digits ((const uint8_t *)coin_setting_coin_digits_data)
/* the digit of the credits each coin setting gives, by the setting plus 1: test_print_coinage */
extern const void *coin_setting_credit_digits_data;
#define coin_setting_credit_digits ((const uint8_t *)coin_setting_credit_digits_data)
""", ""),
        ("""/* the factory's settings, written to the EEPROM from byte 104 on until a 255: eeprom_write_defaults */
extern const void *eeprom_factory_settings_data;
#define eeprom_factory_settings ((const uint8_t *)eeprom_factory_settings_data)
""", ""),
        ("""/* The settings the EEPROM keeps, by their cells from 68 on: those the game reads */
enum setting
{
	SETTING_COINAGE = 1,
	SETTING_DIFFICULTY = 4,
	SETTING_LIVES = 5,
	SETTING_ATTRACT_SOUND = 6,
	SETTING_SCREEN_FLIP = 7,
	SETTING_COIN_SLOTS = 8,
	SETTING_SOUND_OUTPUT = 9,
	SETTING_FIRST_CREDIT_COINS = 10,
};

""", ""),
        ("""/* A choice of the test mode's that is no setting of the EEPROM's: the two of the premium start */
#define PREMIUM_START_CHOICE 0
#define PREMIUM_COINS_CHOICE 1

""", ""),
        ("""
	/* the settings the EEPROM keeps */
	uint8_t settings[22];
	uint8_t eeprom_address;                               /* which byte of the EEPROM is being written or read */
	uint8_t eeprom_data;                                  /* the byte being written to the EEPROM */
	uint8_t eeprom_read_data;                             /* the byte being read from the EEPROM, a bit at a time */
""", ""),
        ("	/* the high scores, and what each player has */\n	struct high_score_record high_scores[10];\n",
         "	/* what each player has */\n"),
    ],
}

LINES = {
    "ram.h": [
        r"#define \w+_SETTING_CELL 0x\w+",
        r"	uint16_t eeprom_total; .*\n.*or to check them by \*/",
        r"	uint8_t test_coinage_line; .*\n.*0 or 1 \*/",
        r"	uint8_t test_premium_start; .*",
        r"	uint8_t test_premium_coins; .*\n.*the coins less 2 \*/",
        r"	uint8_t attract_sound; .*",
        r"	uint8_t difficulty_setting; .*\n.*the rank's base \*/",
        r"	uint8_t four_coin_slots; .*",
        r"	uint8_t first_credit_extra_coins; .*",
        r"	uint8_t separate_coin_slots; .*\n\s+credits \*/",
        r"	uint8_t lives_per_credit; .*",
        r"	uint8_t flip_screen; .*",
        # (game/settings.h has it)
        r"struct high_score_record\n\{\n(?:\t.*\n)+\};\n",
    ],
    "table.c": [r"(?:const void \*|	\{ \")(?:eeprom_factory_settings|coin_setting_\w+_digits)(?:_data)?\b.*"],
}
