/**
 *    Name:        players/gauges.c
 *    Description: the top line: scores, lives, health gauges, credits, CONTINUE?, GAME OVER
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    01-01-2027
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (Konami, 1991), decompiled into C by tools/decompile.py with the names of
 *    symbols.txt.
 */
#include "game.h"

/* Draws the top line while it is on: each player's score and quarter, and the credits unless each player
   has their own coin slot. */
void gauges_draw(void)
{
	if (!game.gauges_shown)
		return;
	if (game_rules.choose_character)
	{
		seats_draw_gauges();
		return;
	}
	for (uint8_t player_index = 0; player_index < 4; player_index++)
	{
		gauge_print_score(gauge_player_records[player_index]);
		gauge_draw_player(player_index);
	}
	if (game_settings.separate_coin_slots)
		return;
	gauges_put_picture(38, 29, credit_picture, false);
	uint16_t credits_count = game.credits;
	uint8_t credits_shown = credits_count;
	if (credits_count > 0xFF)
		credits_shown = 0xFF;
	print_two_digits(45, 29, gauges_at_most_99(credits_shown));
}

/* Draws CONTINUE? and the continue's countdown */
void continue_draw(void)
{
	gauges_put_picture(19, 8, continue_picture, false);
	continue_draw_count();
}

/* Erases CONTINUE? and its countdown, then draws GAME OVER */
void continue_end(void)
{
	gauges_put_picture(19, 8, continue_picture, true);
	continue_erase_count();
	gauges_put_picture(20, 14, game_over_picture, false);
}

/* Draws GAME OVER */
void game_over_draw(void)
{
	gauges_put_picture(20, 14, game_over_picture, false);
}

/* Counts down each player's health gauge's step delay */
void gauges_count_delays(void)
{
	for (uint8_t player_index = 0; player_index != 4; player_index++)
	{
		struct player_counters *gauge_counters = gauge_player_counters_of(gauge_player_records[player_index]);

		if (gauge_counters->gauge_delay != 0)
			gauge_counters->gauge_delay--;
	}
}

/* Prints a player's score in its quarter */
void gauge_print_score(const struct gauge_player *gauge_player)
{
	print_score(cell_column(gauge_player->score_tiles), cell_row(gauge_player->score_tiles), *gauge_player_score_of(gauge_player));
}

/* Draws a player's quarter by its status: playing, continue count, game over or waiting */
void gauge_draw_player(uint8_t player_number)
{
	const struct gauge_player *gauge_player = gauge_player_records[player_number];

	if (*gauge_player_status_of(gauge_player) == PLAYER_PLAYING)
	{
		uint16_t lives_count = gauge_player_lives_of(gauge_player)->lives;
		uint8_t lives_shown = lives_count;

		if (lives_count > 0xFF)
			lives_shown = 0xFF;
		gauge_print_count(gauge_player, cell_column(gauge_player->lives_tiles), cell_row(gauge_player->lives_tiles), gauges_at_most_99(lives_shown - 1));
		gauge_draw_player_picture(gauge_player);
		gauge_draw_health(gauge_player);
		gauge_draw_picture(gauge_player->number, 0);
		return;
	}
	gauge_draw_picture(gauge_player->number, 10);
	gauge_draw_picture(gauge_player->number, 1);
	uint8_t player_status = *gauge_player_status_of(gauge_player);
	if (player_status == PLAYER_CONTINUE_COUNTDOWN)
	{
		uint8_t seconds = gauge_player_counters_of(gauge_player)->seconds;

		gauge_print_count(gauge_player, cell_column(gauge_player->continue_tiles), cell_row(gauge_player->continue_tiles), seconds);
		gauge_draw_picture(gauge_player->number, 2);
		return;
	}
	if (player_status == PLAYER_GAME_OVER)
	{
		gauge_draw_picture(gauge_player->number, 4);
		return;
	}
	if (player_status == PLAYER_JOIN || player_status == PLAYER_JOIN_AGAIN)
	{
		gauge_draw_picture(gauge_player->number, 5);
		return;
	}
	gauge_draw_picture(gauge_player->number, 3);
}

/* A number as two digits can show it: 99 at most. */
uint8_t gauges_at_most_99(uint8_t value)
{
	return value > 99 ? 99 : value;
}

/* Draws the four tiles of a health gauge with so many steps full, in the colours given. */
static void gauge_draw_steps(uint8_t column, uint8_t row, uint8_t gauge_steps, uint8_t colours)
{
	for (uint8_t tiles_to_draw = 0; tiles_to_draw < 4; tiles_to_draw++)
	{
		if (gauge_steps == 0)
		{
			draw_cell(LAYER_TEXT, column, row, 0x8D, colours);
			draw_cell(LAYER_TEXT, column, row + 1, 0x9D, colours);
		}
		else
		{
			if (gauge_steps > 8)
			{
				draw_cell(LAYER_TEXT, column, row, 0x85, colours);
				draw_cell(LAYER_TEXT, column, row + 1, 0x95, colours);
			}
			else
			{
				const struct gauge_step *step_record = &gauge_step_tiles[gauge_steps];

				draw_cell(LAYER_TEXT, column, row, step_record->top, colours);
				draw_cell(LAYER_TEXT, column, row + 1, step_record->bottom, colours);
			}
			if (gauge_steps < 8)
				gauge_steps = 0;
			else
				gauge_steps -= 8;
		}
		column++;
	}
}

/* Moves a health gauge one step toward the one given, each 2 frames: the step it is at now; false, it is not time to draw it
   again. */
static bool gauge_next_step(struct player_counters *gauge_counters, uint8_t target_step, uint8_t *gauge_steps)
{
	if (gauge_counters->gauge_delay != 0)
		return false;
	if (target_step != gauge_counters->gauge_step)
	{
		if (target_step < gauge_counters->gauge_step)
			gauge_counters->gauge_step--;
		else
			gauge_counters->gauge_step++;
		gauge_counters->gauge_delay = 2;
	}
	*gauge_steps = gauge_counters->gauge_step;
	return true;
}

/* Moves the health gauge one step toward the player's health and draws its four tiles */
void gauge_draw_health(const struct gauge_player *gauge_player)
{
	uint8_t target_step = *gauge_player_health_of(gauge_player);

	if (target_step != 0)
	{
		uint16_t division = 31 * target_step;

		target_step = division / 0x28 + 1;
	}
	uint8_t gauge_steps;
	if (gauge_next_step(gauge_player_counters_of(gauge_player), target_step, &gauge_steps))
		gauge_draw_steps(cell_column(gauge_player->gauge_tiles), cell_row(gauge_player->gauge_tiles), gauge_steps, 0xC0);
}

/* Prints a count up to 99 in two big two-row digits in the player's colour (a 0 first is blank) */
void gauge_print_count(const struct gauge_player *gauge_player, uint8_t column, uint8_t row, uint8_t count)
{
	uint8_t player_colour = gauge_player_columns[gauge_player->number].colour;
	const struct big_digit *digit = &big_digits[count < 10 ? 10 : count / 10];
	uint8_t digit_attribute = digit->attribute | player_colour;
	draw_cell(LAYER_TEXT, column, row, digit->top, digit_attribute);
	draw_cell(LAYER_TEXT, column, row + 1, digit->bottom, digit_attribute);
	digit = &big_digits[count % 10];
	digit_attribute = digit->attribute | player_colour;
	draw_cell(LAYER_TEXT, column + 1, row, digit->top, digit_attribute);
	draw_cell(LAYER_TEXT, column + 1, row + 1, digit->bottom, digit_attribute);
}

/* Draws the player's own picture (6 on) in its quarter */
void gauge_draw_player_picture(const struct gauge_player *gauge_player)
{
	uint8_t quarter = gauge_player->number;

	gauge_draw_picture(quarter, quarter + 6);
}

/* Draws the continue's countdown in big digits (a 0 first is blank) */
void continue_draw_count(void)
{
	uint8_t seconds = game.continue_seconds;

	gauges_put_picture(24, 16, continue_digit_pictures[seconds / 10], seconds < 10);
	gauges_put_picture(32, 16, continue_digit_pictures[seconds % 10], false);
}

/* Blanks the continue's countdown */
void continue_erase_count(void)
{
	gauges_put_picture(24, 16, continue_count_blank_picture, true);
	gauges_put_picture(32, 16, continue_count_blank_picture, true);
}

/* Draws a picture of tiles in the text layer, or blanks that area when asked. */
void gauges_put_picture(uint8_t column, uint8_t row, const uint8_t *picture, bool blank)
{
	uint8_t columns = picture[0];
	uint8_t rows = picture[1];

	if (blank)
		erase_cells(LAYER_TEXT, column, row, columns, rows);
	else
		draw_cells(LAYER_TEXT, column, row, columns, rows, picture + 3, picture[2]);
}

/* Draws one of the pictures made of blocks of tiles in a player's column and palette, or blanks it if the
   player's number has bit 7 set. */
void draw_player_picture(uint8_t player, const uint8_t *block, int8_t column, uint8_t palette)
{
	const uint8_t *after;

	do
	{
		uint8_t part_column = cell_column(data_word(block)) + column;
		uint8_t part_row = cell_row(data_word(block));
		uint8_t columns = block[2];
		uint8_t rows = block[3];
		uint8_t part_colour = block[4] | palette;
		if (player & 0x80)
			part_colour = 0;
		draw_cells(LAYER_TEXT, part_column, part_row, columns, rows, block + 5, part_colour);
		after = block + 5 + columns * rows;
		block = after + 1;
	} while (*after == 0);
}

/* Draws the picture given in the player's quarter, in its colour (blank when 128 is added to the
   player's number). */
void CONSOLE_ORIGINAL(gauge_draw_picture)(uint8_t quarter, uint8_t picture)
{
	uint8_t quarter_number = quarter & 0x7F;
	int8_t quarter_column = gauge_player_columns[quarter_number].column;
	uint8_t quarter_colour = gauge_player_columns[quarter_number].colour;

	draw_player_picture(quarter, gauge_pictures[picture], quarter_column, quarter_colour);
}

/* The character whose colours a seat's gauge has while it has none of its own: Lisa's if the other seat plays Marge, else Marge's. */
static uint8_t seat_shown_character(uint8_t seat)
{
	return game.seats.characters[1 - seat] == 0 ? 3 : 0;
}

/* The colours of a character in the top line. */
static uint8_t character_colours(uint8_t character)
{
	return character << 6;
}

/* Prints a count up to 99 in two big digits (a 0 first is blank). */
static void seat_print_count(uint8_t seat, uint8_t count)
{
	uint8_t character = game.seats.characters[seat];
	uint8_t colours = character_colours(character == NO_CHARACTER ? seat_shown_character(seat) : character);
	uint8_t column = seat * 23 + 23;
	const struct big_digit *digit = &big_digits[count / 10];

	draw_cell(LAYER_TEXT, column, 3, digit->top, digit->attribute | colours);
	draw_cell(LAYER_TEXT, column, 4, digit->bottom, digit->attribute | colours);
	digit = &big_digits[count % 10 + 10];
	draw_cell(LAYER_TEXT, column + 1, 3, digit->top, digit->attribute | colours);
	draw_cell(LAYER_TEXT, column + 1, 4, digit->bottom, digit->attribute | colours);
}

/* Prints two small digits, a 0 first as a blank of theirs. */
static void seats_print_two_digits(uint8_t column, uint8_t row, uint8_t number, uint8_t colours)
{
	draw_cell(LAYER_TEXT, column, row, number < 10 ? 0x41 : number / 10, colours);
	draw_cell(LAYER_TEXT, column + 1, row, number % 10, colours);
}

/* Blanks the cells of a picture made of blocks of tiles. */
static void erase_player_picture(const uint8_t *block, uint8_t column)
{
	const uint8_t *after;

	do
	{
		uint8_t columns = block[2];
		uint8_t rows = block[3];
		erase_cells(LAYER_TEXT, cell_column(data_word(block)) + column, cell_row(data_word(block)), columns, rows);
		after = block + 5 + columns * rows;
		block = after + 1;
	} while (*after == 0);
}

/* The quarter of a seat that is choosing its character: "choose" blinks over the count, and the character's name is under it. */
static void seat_draw_choosing(uint8_t seat)
{
	uint8_t character = game.seats.characters[seat];

	if (game.frame_count & 0x30)
	{
		draw_player_picture(0, gauge_pictures[11], seat * 24, 0);
		seats_print_two_digits(seat * 24 + 22, 4, game.player_gauges[seat].seconds, 0x32);
	}
	else
	{
		erase_player_picture(gauge_pictures[11], seat * 24);
		erase_cells(LAYER_TEXT, seat * 24 + 22, 4, 2, 1);
	}
	draw_player_picture(0, gauge_pictures[character + 12], seat * 11, character_colours(character));
}

/* Moves the health gauge one step toward the health of the seat's character, and draws it: three times the steps of the four
   seats' one, each third with colours of its own. */
static void seat_draw_health(uint8_t seat, uint8_t character)
{
	uint8_t health = game.player_variables[character].kept_life;
	uint8_t steps;

	if (!gauge_next_step(&game.player_gauges[seat], health == 0 ? 0 : 95 * health / 120 + 1, &steps))
		return;
	uint8_t colours = 0xC0;
	if (steps > 64)
	{
		steps -= 64;
		colours = 0x80;
	}
	else if (steps > 32)
	{
		steps -= 32;
		colours = 0x40;
	}
	gauge_draw_steps(seat * 23 + 19, 3, steps, colours);
}

/* Draws a seat's quarter by its state. */
static void seat_draw_gauge(uint8_t seat)
{
	uint8_t state = game.player_variables[seat].state;
	uint8_t column = seat * 23;
	uint8_t shown_colours = character_colours(seat_shown_character(seat));

	if (state == PLAYER_CHOOSING)
	{
		seat_draw_choosing(seat);
		return;
	}
	erase_cells(LAYER_TEXT, column + 19, 2, 2, 1);
	print_score(column + 21, 2, game.player_variables[seat].score);
	if (state == PLAYER_PLAYING)
	{
		uint8_t character = game.seats.characters[seat];
		uint8_t colours = character_colours(character);

		uint16_t lives = game.player_variables[character].lives;
		seat_print_count(seat, gauges_at_most_99((lives > 0xFF ? 0xFF : lives) - 1));
		draw_player_picture(0, gauge_pictures[character + 6], column, colours);
		seat_draw_health(seat, character);
		draw_player_picture(0, gauge_pictures[0], column, colours);
		draw_player_picture(0, gauge_pictures[seat + 17], column, shown_colours);
		return;
	}
	draw_player_picture(0, gauge_pictures[1], column, shown_colours);
	if (state == PLAYER_CONTINUE_COUNTDOWN)
	{
		draw_player_picture(0, gauge_pictures[19], column, shown_colours);
		seat_print_count(seat, game.player_gauges[seat].seconds);
		draw_player_picture(0, gauge_pictures[2], column, shown_colours);
		return;
	}
	draw_player_picture(0, gauge_pictures[10], column, shown_colours);
	uint8_t picture = 3;
	if (state == PLAYER_GAME_OVER)
		picture = 4;
	else if (state == PLAYER_JOIN || state == PLAYER_JOIN_AGAIN)
		picture = 5;
	draw_player_picture(0, gauge_pictures[picture], column, shown_colours);
}

/* Draws the top line of the two seats, and the credits between them unless each has its own coin slot. */
void seats_draw_gauges(void)
{
	for (uint8_t seat = 0; seat < SEATS; seat++)
		seat_draw_gauge(seat);
	if (game_settings.separate_coin_slots)
		return;
	draw_player_picture(0, gauge_pictures[16], 0, character_colours(seat_shown_character(1)));
	seats_print_two_digits(31, 4, gauges_at_most_99(game.credits > 0xFF ? 0xFF : game.credits), 0xF2);
}

/* Prints a score in its four digits, or a hundred times it in six, which end at the same column (only a 0 for none). */
void print_score(uint8_t column, uint8_t row, uint16_t score)
{
	if (!game_rules.score_by_enemy)
	{
		print_four_digits(column, row, score);
		return;
	}
	column -= 2;
	if (score != 0)
		print_four_digits(column, row, score);
	else
		for (uint8_t digit = 0; digit < 4; digit++)
			draw_cell(LAYER_TEXT, column + digit, row, BLANK_TILE, 0);
	draw_cell(LAYER_TEXT, column + 4, row, score != 0 ? 0 : BLANK_TILE, 0);
	draw_cell(LAYER_TEXT, column + 5, row, 0, 0);
}
