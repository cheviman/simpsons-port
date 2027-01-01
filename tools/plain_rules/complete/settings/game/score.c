/**
 *    Name:        score.c
 *    Description: the players' scores and the high score table
 *    Version:     0.1.0
 *    Created:     01-01-2027
 *    Modified:    01-01-2027
 *    Author:      Sebastian Toyos
 */
#include "game.h"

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
