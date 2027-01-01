/**
 *    Name:        players/gauges.c
 *    Description: the top line of the two seats where each player chooses a character: its score, its character's lives and health, or what it may do
 *    Version:     0.1.0
 *    Created:     31-12-2026
 *    Modified:    31-12-2026
 *    Author:      Sebastian Toyos
 *
 *    The 2 players versions' (simpsons2p, simpsons2pj), written from their decompiled C.
 */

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
	if (game.separate_coin_slots)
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
