/**
 *    Name:        test_mode/menu.c
 *    Description: the test mode's page runner
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    01-01-2027
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (Konami, 1991), decompiled into C by tools/decompile.py with the names of
 *    symbols.txt.
 */
#include "game.h"

/* Runs the test mode's page: the options, each option's own, or the exit */
void test_run_page(void)
{
	switch (game.test_page)
	{
	case TEST_EXIT:
	case TEST_EXIT_2:
		test_exit();
		break;
	case TEST_OPTIONS_PAGE:
		test_options_page();
		break;
	case TEST_COIN_SETTING_PAGE:
		test_coin_setting_page();
		break;
	case TEST_PLAYERS_PAGE:
	case TEST_PLAYERS_PAGE_2:
		test_players_page();
		break;
	case TEST_DIFFICULTY_PAGE:
		test_difficulty_page();
		break;
	case TEST_ATTRACT_SOUND_PAGE:
		test_attract_sound_page();
		break;
	case TEST_SCREEN_FLIP_PAGE:
		test_screen_flip_page();
		break;
	case TEST_SOUND_OUTPUT_PAGE:
		test_sound_output_page();
		break;
	case TEST_FACTORY_SETTING_PAGE:
		test_factory_setting_page();
		break;
	case TEST_PREMIUM_START_PAGE:
		test_premium_start_page();
		break;
	case TEST_COINAGE_PAGE:
		test_coinage_page();
		break;
	case TEST_PREMIUM_COINS_PAGE:
		test_premium_coins_page();
		break;
	case TEST_PREMIUM_COINAGE_PAGE:
		test_premium_coinage_page();
		break;
	case TEST_MENU_OPEN:
		test_menu_open();
		break;
	}
}

/* Loads the test mode's palettes, silences the sound and goes to the options' page */
void test_menu_open(void)
{
	for (uint8_t loaded = 0; loaded < 8; loaded++)
	{
		uint8_t palette = test_mode_palettes[loaded].palette;

		for (uint8_t colour = 0; colour < 16; colour++)
			set_colour(palette, colour, test_mode_palettes[loaded].colours[colour]);
	}
	test_silence();
	clear_text_layer();
	game.test_page = TEST_OPTIONS_PAGE;
	game.test_page_step = 0;
}

/* Moves the cursor with the 1P joystick, and on SHOOT1 goes to the line's page, or returns true when the
   line has no page of its own (a value to choose) */
bool test_menu_update(void)
{
	const uint8_t *menu_lines = game.test_menu_lines;
	uint8_t up_down_bits = player_switches(0) & 0xC;

	if (up_down_bits == 0)
		game.test_cursor_repeat = 0;
	else if (game.test_cursor_repeat != 0)
		game.test_cursor_repeat--;
	else
	{
		uint8_t old_cursor = *game.test_menu_cursor_variable;
		int8_t cursor = test_menu_cursor_steps[up_down_bits >> 2] + *game.test_menu_cursor_variable;

		if (cursor < 0)
			cursor = game.test_menu_length - 3;
		if (game.test_menu_length <= cursor)
			cursor = 0;
		*game.test_menu_cursor_variable = cursor;
		uint16_t old_cell = data_word(menu_lines + old_cursor);
		set_cell_tile(LAYER_TEXT, cell_column(old_cell), cell_row(old_cell), BLANK_TILE);
		test_colour_row(cell_row(old_cell), 0);
		game.test_cursor_repeat = 7;
		game.test_cursor_repeat = 7;
	}
	uint16_t cursor_cell = data_word(menu_lines + *game.test_menu_cursor_variable);
	uint8_t column = cell_column(cursor_cell);
	uint8_t row = cell_row(cursor_cell);
	set_cell_tile(LAYER_TEXT, column, row, 0xA0);
	test_colour_row(row, 0x40);
	if (!(game.player_controls[0].pressed & 0x10))
		return false;
	set_cell_tile(LAYER_TEXT, column, row, BLANK_TILE);
	uint8_t page = menu_lines[*game.test_menu_cursor_variable + 2];
	if (page == 32)
		return true;
	game.test_page = page;
	game.test_page_step = 0;
	test_silence();
	clear_layer_a();
	clear_layer_b();
	clear_text_layer();
	game.test_cursor = 0;
	return false;
}

/* Colours the row of the test menu's line given with the colour given. */
void test_mark_line(uint8_t colour, uint8_t line)
{
	uint8_t line_offset = 3 * (line + 1);

	test_colour_row(cell_row(data_word(game.test_menu_lines + line_offset)), colour);
}

/* Colours a row of the test screen, narrower on the later pages. */
void test_colour_row(uint8_t row, uint8_t colour)
{
	uint8_t column = 15;
	uint8_t page = game.test_page;

	if (page == TEST_PREMIUM_COINAGE_PAGE)
		column += 17;
	uint8_t columns = 36;
	if (page >= TEST_PREMIUM_COINS_PAGE)
		columns = 18;
	colour_cells(LAYER_TEXT, column, row, columns, 1, colour);
}

/* Prints the test mode's text of the number given and takes its menu: its length, cursor variable and
   lines */
void test_open_page(uint8_t text_number)
{
	uint8_t column = 0;
	uint8_t row = 0;
	const uint8_t *menu = test_print(0, &column, &row, test_mode_texts[text_number]);

	game.test_menu_length = *menu;
	switch (data_word(menu + 1))
	{
	case NAME_TEST_MENU_CURSOR:
		game.test_menu_cursor_variable = &game.test_menu_cursor;
		break;
	case NAME_TEST_OPTIONS_CURSOR:
		game.test_menu_cursor_variable = &game.test_options_cursor;
		break;
	case NAME_TEST_CHECK_CURSOR:
		game.test_menu_cursor_variable = &game.test_check_cursor;
		break;
	default:
		game.test_menu_cursor_variable = &game.test_cursor;
		break;
	}
	game.test_check_cursor = 0;
	game.test_menu_lines = menu + 3;
	game.test_page_step++;
}

/* The test mode's printer: handles letters, cells to go to, new lines, words from its list and hex bytes,
   until the text ends. */
const uint8_t *test_print(uint8_t colour, uint8_t *p_column, uint8_t *p_row, const uint8_t *text)
{
	uint8_t column = *p_column;
	uint8_t row = *p_row;
	uint8_t line_column = column;
	uint8_t line_row = row;

	game.test_print_down = 0;
	for (;;)
	{
		uint8_t character = *text;

		text++;
		if (character < 0xC0)
		{
			if (character < '0')
			{
				column = 12 + *text;
				row = 2 + character;
				text++;
				line_column = column;
				line_row = row;
				game.test_print_down = 0;
				continue;
			}
			test_put_tile(column, row, character - '0', colour);
			if (game.test_print_down)
				row++;
			else
				column++;
			continue;
		}
		uint8_t command = character + 0x39;
		if (character >= 0xC7)
		{
			test_print(colour, &column, &row, test_mode_words[command]);
			if (command == 0)
				break;
			continue;
		}
		command += 7;
		switch (command)
		{
		case 0:
			break;
		case 1:
		case 2:
		case 3:
		case 4:
			/* a new line, so many rows down; or, printing down, so many columns to the right */
			if (command > 2 && game.test_print_down)
				line_column += command;
			else
				line_row += command;
			column = line_column;
			row = line_row;
			game.test_print_down = 0;
			continue;
		case 5:
		{
			text += 2;
			test_print_hex(column, row, 0);
			column += 2;
			continue;
		}
		case 6:
			game.test_print_down++;
			continue;
		}
		break;
	}
	*p_column = column;
	*p_row = row;
	return text;
}

/* Puts a tile in its colour in a cell of the text layer. */
void test_put_tile(uint8_t column, uint8_t row, uint8_t tile, uint8_t colour)
{
	draw_cell(LAYER_TEXT, column, row, tile, colour);
}

/* Prints a byte as two hex digits of the text layer. */
void test_print_hex(uint8_t column, uint8_t row, uint8_t printed_byte)
{
	set_cell_tile(LAYER_TEXT, column, row, test_mode_hex_digit_tiles[printed_byte >> 4]);
	set_cell_tile(LAYER_TEXT, column + 1, row, test_mode_hex_digit_tiles[printed_byte & 0xF]);
}

/* Queues the command that turns all sounds off. */
void test_silence(void)
{
	queue_sound(SOUND_STOP);
}
