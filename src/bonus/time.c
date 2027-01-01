/**
 *    Name:        bonus/time.c
 *    Description: the bonuses' time, shown as it runs, and given as points to the first
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    01-01-2027
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (Konami, 1991), decompiled into C by tools/decompile.py with the names of
 *    symbols.txt.
 */
#include "game.h"

/* Prints a big digit of the bonuses' timer; past 9 it is blank. */
static void bonus_print_time_digit(uint8_t column, uint8_t digit)
{
	uint8_t tile = digit <= 9 ? digit * 4 : 0x40;

	draw_cell(LAYER_TEXT, column, 5, tile, 2);
	draw_cell(LAYER_TEXT, column + 1, 5, tile + 1, 2);
	draw_cell(LAYER_TEXT, column, 6, tile + 2, 2);
	draw_cell(LAYER_TEXT, column + 1, 6, tile + 3, 2);
}

/* Prints the time left of a bonus: its seconds and its hundredths. */
void bonus_print_time(void)
{
	bonus_print_time_digit(33, game.bonus_seconds >= 10 ? game.bonus_seconds / 10 : 0xFF);
	bonus_print_time_digit(35, game.bonus_seconds % 10);
	bonus_print_time_digit(38, game.bonus_frames / 10);
	bonus_print_time_digit(40, game.bonus_frames % 10);
}

/* Writes a result as a hundred times it: its digits, which end at the same column, and a 0 that the box has or that goes after them. */
void bonus_results_print_hundreds(uint8_t number)
{
	uint8_t column = game.results_print_column;
	uint8_t row = game.results_print_row;

	if (number >= 100)
		set_cell_tile(LAYER_TEXT, column, row, number / 100);
	if (number >= 10)
		set_cell_tile(LAYER_TEXT, column + 1, row, number / 10 % 10);
	set_cell_tile(LAYER_TEXT, column + 2, row, number % 10);
}

/* Adds points to the score of the player a box of the results is of. */
void bonus_results_add_to_score(uint8_t character, uint8_t points)
{
	uint8_t seat = game_rules.choose_character ? game.seats.of_characters[character] : character;

	game.player_variables[seat].score = (game.player_variables[seat].score + points) % 10000;
}

/* The bonuses' results, as the count is over: whoever played and came first has the time left as points, a tenth of a second each,
   in a box of their own. */
void bonus_results_give_time(void)
{
	for (uint8_t character = 0; character < 4; character++)
	{
		struct object *box = &game.objects[14 + 2 * character];
		uint8_t place = bonus_place_of(character);

		if (box->bonus_results.place != 1 || game.bonus_seconds == 0 || box->bonus_results.look != 3)
			continue;
		draw_cells(LAYER_TEXT, 15 + 9 * place, 25, 8, bonus_time_box_rows[0], bonus_time_box_tiles, 0xB2);
		set_cell_tile(LAYER_TEXT, 17 + 9 * place, 28, game.bonus_seconds);
		set_cell_tile(LAYER_TEXT, 18 + 9 * place, 28, game.bonus_frames / 10);
		bonus_results_add_to_score(character, game.bonus_seconds * 10 + game.bonus_frames / 10);
	}
}
