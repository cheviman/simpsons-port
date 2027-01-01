/**
 *    Name:        test_mode/options.c
 *    Description: start buttons and the coin/game options
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    01-01-2027
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (Konami, 1991), decompiled into C by tools/decompile.py with the names of
 *    symbols.txt.
 */
#include "game.h"

/* The 8 COIN/GAME OPTIONS page, by its step */
void test_options_page(void)
{
	switch (game.test_page_step)
	{
	case TEST_OPTIONS_OPEN:
		test_options_open();
		return;
	case TEST_MENU_UPDATE:
		test_menu_update();
		return;
	}
}

/* Prints an S unless the count was 1; gives the column after what is there */
uint8_t test_print_plural(uint8_t column, uint8_t row, uint8_t count)
{
	if (count == 1)
		return column;
	test_put_tile(column, row, 0x23, 0);
	return column + 1;
}

/* Prints what credits cost as n COIN(S) n CREDIT(S). */
void test_print_coinage(uint8_t column, uint8_t row, uint8_t coins, uint8_t credits)
{
	test_put_tile(column, row, coins, 0);
	column += 2;
	test_print(0, &column, &row, test_text_coin);
	column = test_print_plural(column, row, coins) + 1;
	test_put_tile(column, row, credits, 0);
	column++;
	test_print(0, &column, &row, test_text_credit);
	test_print_plural(column, row, credits);
}

/* Prints the options page with every setting's value */
void test_options_open(void)
{
	const struct coinage *coinage = &game_settings.coinage[0];

	test_print_coinage(31, 6, coinage->coins + game_settings.first_credit_extra_coins, coinage->credits);
	test_print_coinage(31, 7, coinage->coins, coinage->credits);
	uint8_t column = 31;
	uint8_t row = 10;
	test_put_tile(column, row, game_settings.lives_per_credit, 0);
	column++;
	test_print(0, &column, &row, test_text_player);
	test_print_plural(column, row, game_settings.lives_per_credit);
	column = 31;
	row = 13;
	test_print(0, &column, &row, test_mode_words[game_settings.difficulty + 31]);
	test_print_off_on(31, 16, game_settings.attract_sound);
	column = 31;
	row = 19;
	test_print(0, &column, &row, game_settings.flip_screen ? test_text_upside_down : test_text_normal);
	column = 31;
	row = 22;
	test_print(0, &column, &row, game_settings.stereo ? test_text_stereo : test_text_monaural);
	test_open_page(8);
}

/* Prints OFF or ON for the value given. */
void test_print_off_on(uint8_t column, uint8_t row, uint8_t value)
{
	const uint8_t *text = test_text_off;

	if (value != 0)
		text = test_text_on;
	test_print(0, &column, &row, text);
}

/* Leaves the test mode: the game starts again */
void test_exit(void)
{
	game.start_again = true;
}

/* The 8-1 COIN SETTING page: with a coin slot for each player, the premium start's settings first */
void test_coin_setting_page(void)
{
	if (!game_settings.separate_coin_slots)
	{
		test_choose_coinage(10);
		return;
	}
	uint8_t next_page = 19;
	if (game_settings.first_credit_extra_coins != 0)
	{
		test_open_page_marked(TEST_PREMIUM_COINS_PAGE, game_settings.first_credit_extra_coins - 2);
		next_page = 21;
	}
	test_open_coinage_page(next_page);
	game.test_page_step = 0;
	game.test_page = TEST_PREMIUM_START_PAGE;
}

/* Opens the page given with the line of what credits cost marked */
void test_open_coinage_page(uint8_t page)
{
	test_open_page_marked(page, test_coinage_line());
}

/* Makes a page the current one, prints it and marks one of its lines */
void test_open_page_marked(uint8_t page, uint8_t line)
{
	game.test_page = page;
	test_open_page(page);
	test_mark_line(0x40, line);
}

/* The 8-2 NUMBER OF PLAYERS page: the lives a credit gives */
void test_players_page(void)
{
	uint8_t line = game_settings.lives_per_credit - 1;

	if (test_choose_setting(12, &line))
		game_settings.lives_per_credit = line + 1;
}

/* The 8-3 DIFFICULTY page */
void test_difficulty_page(void)
{
	test_choose_setting(13, &game_settings.difficulty);
}

/* The 8-4 SOUND IN ATTRACT MODE page */
void test_attract_sound_page(void)
{
	test_choose_setting(14, &game_settings.attract_sound);
}

/* The 8-5 VIDEO SCREEN FLIP page, turning the layers round as it is chosen */
void test_screen_flip_page(void)
{
	test_choose_setting(15, &game_settings.flip_screen);
	flip_layers(game_settings.flip_screen);
}

/* The 8-6 SOUND OUTPUT page (monaural or stereo) */
void test_sound_output_page(void)
{
	test_choose_setting(16, &game_settings.stereo);
}

/* A page of the options where a setting is one of its lines, from 0 on, which is marked: it prints the page of the
   text given first, and then runs its menu. True when a line is chosen: it becomes the setting. */
bool test_choose_setting(uint8_t text_number, uint8_t *setting)
{
	if (game.test_page_step == TEST_CHOOSE_SETTING_OPEN)
	{
		test_open_page(text_number);
		test_mark_line(0x40, *setting);
	}
	bool setting_chosen = test_menu_update();
	if (setting_chosen)
	{
		test_mark_line(0, *setting);
		*setting = *game.test_menu_cursor_variable / 3 - 1;
	}
	test_mark_line(0x40, *setting);
	return setting_chosen;
}

/* The 8-7 FACTORY SETTING page, by its step */
void test_factory_setting_page(void)
{
	switch (game.test_page_step)
	{
	case TEST_FACTORY_SETTING_APPLY:
		test_factory_setting_apply();
		return;
	case TEST_FACTORY_SETTING_WAIT:
		test_menu_update();
		return;
	}
}

/* Puts the factory's settings and high scores back and prints COMPLETE. */
void test_factory_setting_apply(void)
{
	uint8_t column = 0;
	uint8_t row = 0;

	test_print(0, &column, &row, test_text_factory_setting);
	settings_to_factory();
	high_scores_to_factory();
	test_open_page(17);
}

/* The premium start's OFF/ON choice, whether the first credit takes more coins, then the coin settings that go with it */
void test_premium_start_page(void)
{
	uint8_t on = game_settings.first_credit_extra_coins != 0;

	if (!test_choose_setting(18, &on))
		return;
	if (!on)
		game_settings.first_credit_extra_coins = 0;
	else if (game_settings.first_credit_extra_coins == 0)
		game_settings.first_credit_extra_coins = 1;
	tile_cells(LAYER_TEXT, 12, 11, LAYER_COLUMNS - 12, 1, BLANK_TILE);
	tile_cells(LAYER_TEXT, 0, 12, LAYER_COLUMNS, LAYER_ROWS - 12, BLANK_TILE);
	if (on)
		test_open_coinage_page(21);
	game.test_page = on ? TEST_PREMIUM_COINS_PAGE : TEST_COINAGE_PAGE;
	game.test_page_step = 0;
	game.test_cursor = 0;
}

/* The coin settings' page without the premium start */
void test_coinage_page(void)
{
	test_choose_coinage(19);
}

/* The extra coins for the premium start, 1 to 5. This page has no EXIT line: the one of a coin is where the others
   have it, before the line 0 */
void test_premium_coins_page(void)
{
	uint8_t line = game_settings.first_credit_extra_coins - 2;

	if (!test_choose_setting(20, &line))
		return;
	game_settings.first_credit_extra_coins = line + 2;
	game.test_page = TEST_PREMIUM_COINAGE_PAGE;
	game.test_page_step = 0;
	game.test_cursor = 0;
}

/* The coin settings' page with the premium start */
void test_premium_coinage_page(void)
{
	test_choose_coinage(21);
}

/* Which of the lines of the coin settings' pages is what credits cost now; the first, if none is */
uint8_t test_coinage_line(void)
{
	const struct coinage *coinage = &game_settings.coinage[0];

	for (uint8_t line = 0; line < 16; line++)
		if (coinages[line] == (coinage->coins << 4 | coinage->credits))
			return line;
	return 0;
}

/* A page of the coin settings: credits cost from then on what the line chosen says */
void test_choose_coinage(uint8_t text_number)
{
	uint8_t line = test_coinage_line();

	if (test_choose_setting(text_number, &line))
	{
		game_settings.coinage[0].coins = coinages[line] >> 4;
		game_settings.coinage[0].credits = coinages[line] & 0xF;
	}
}
