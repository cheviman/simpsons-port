/**
 *    Name:        game/score.c
 *    Description: the players' scores and the high score table
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    01-01-2027
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (Konami, 1991), decompiled into C by tools/decompile.py with the names of
 *    symbols.txt.
 */
#include "game.h"

/* Adds an entry of score_additions, picked by addition, to a player's score, which goes round at 10000. */
void add_score(uint16_t *score, uint8_t addition)
{
	*score = (*score + 100 * two_digits(score_additions[addition].high) + two_digits(score_additions[addition].low)) % 10000;
}

/* Finds the place of a score in the high score table (high_score_place_found, 0 to 9). True when it gets
   in. */
bool high_score_rank(uint16_t score)
{
	game.high_score_place_found = 0;
	for (;;)
	{
		if (game_high_scores[game.high_score_place_found].score <= score)
			return true;
		if (++game.high_score_place_found == 10)
			return false;
	}
}

/* Puts the new high score, initials and points, into the high score table at place, moving the lower
   ones down. */
void CONSOLE_ORIGINAL(insert_high_score)(int8_t place)
{
	int8_t high_score_moved_place = 9;
	struct high_score_record *record = &game_high_scores[9];

	while (place != high_score_moved_place)
	{
		high_score_moved_place--;
		if (high_score_moved_place < 0)
			return;
		*record = record[-1];
		record--;
	}
	record->initials[0] = game.new_high_score_initial_1;
	record->initials[1] = game.new_high_score_initial_2;
	record->initials[2] = game.new_high_score_initial_3;
	record->score = game.new_high_score_points;
	record->icon = game.new_high_score_player;
}

/* What one that is beaten gives, by its entry of score_additions: its own, or the same for all. */
uint8_t points_of_its_own(uint8_t points)
{
	return game_rules.score_by_enemy ? points : 1;
}

/* Fills the high score table with the scores it has as the game leaves the factory. */
void high_scores_to_factory(void)
{
	for (uint8_t place = 0; place < HIGH_SCORES; place++)
	{
		const uint8_t *record = &default_high_scores[8 * place];

		memcpy(game_high_scores[place].initials, record, 3);
		game_high_scores[place].score = 100 * two_digits(record[3]) + two_digits(record[4]);
		game_high_scores[place].icon = record[5];
	}
}
