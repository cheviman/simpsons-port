/**
 *    Name:        attract/title.c
 *    Description: the credits on the title that waits for a start
 *    Version:     0.1.0
 *    Created:     31-12-2026
 *    Modified:    31-12-2026
 *    Author:      Sebastian Toyos
 *
 *    The 2 players versions' (simpsons2p, simpsons2pj), written from their decompiled C.
 */

/* Writes CREDIT and how many there are under the title, unless each seat has its own coin slot. */
void coin_title_show_credits(void)
{
	if (game.separate_coin_slots)
		return;
	print_game_text(0, 20);
	print_two_digits(22, 29, gauges_at_most_99(game.credits > 0xFF ? 0xFF : game.credits));
}
