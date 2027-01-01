/**
 *    Name:        game/name_entry.c
 *    Description: the name entry with two seats
 *    Version:     0.1.0
 *    Created:     31-12-2026
 *    Modified:    31-12-2026
 *    Author:      Sebastian Toyos
 *
 *    The 2 players versions' (simpsons2p, simpsons2pj), written from their decompiled C.
 */

/* How many players may enter their names. */
uint8_t name_entry_count(void)
{
	return game_rules.choose_character ? SEATS : 4;
}

/* The character whose face and colours a player has. */
uint8_t name_entry_character(uint8_t player)
{
	return game_rules.choose_character ? game.seats.chosen_characters[player] : player;
}

/* Whether a player holds the joystick to a side (a seat's has to have been there the frame before too). */
bool name_entry_holds(const struct name_entry_player *player_record, uint8_t side)
{
	uint8_t held = *name_entry_player_controls_held_of(player_record);

	if (game_rules.choose_character)
		held &= game.seats.inputs[player_record->colour].last;
	return held & side;
}

/* The name entry: orders the two seats by their scores, the best first. */
void name_entry_rank_seats(void)
{
	uint8_t first = game.player_variables[0].score < game.player_variables[1].score;

	game.name_entry_ranking[0].player = first;
	game.name_entry_ranking[1].player = 1 - first;
}

/* The name entry: draws a seat's box, and the face of its character in it. */
void name_entry_draw_seat(uint8_t seat)
{
	uint8_t character = game.seats.chosen_characters[seat];

	draw_player_picture(0, name_entry_pictures[0], seat * 14, 0);
	draw_player_picture(0, name_entry_pictures[1 + character], seat * 14, character << 6);
}

/* The score of who made the table, with the two zeros of its hundreds, in tiles under the face */
void name_entry_print_score(const struct name_entry_player *player_record, uint8_t place)
{
	uint8_t column = game_rules.choose_character ? 22 + 14 * game.entry_player : 22 + (player_record->score_x - 128) / 8;

	print_four_digits(column, 14, game.entry_score);
	print_hex_byte(column + 4, 14, 0, 0);
	game.entry_digit_state = place / 10 << 4 | place % 10;
}
