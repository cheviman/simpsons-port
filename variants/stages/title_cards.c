/**
 *    Name:        stages/title_cards.c
 *    Description: where a title card counts its frames
 *    Version:     0.1.0
 *    Created:     31-12-2026
 *    Modified:    31-12-2026
 *    Author:      Sebastian Toyos
 *
 *    The later versions' (simpsons2p, simpsons2pj), written from their decompiled C: tools/core/decompiler/variants.py
 *    adds it to the program's file of this name.
 */

/* Counts a frame of the title card: how many it has been up. The later program counts them apart from the step's own number. */
uint8_t title_card_next_frame(void)
{
	if (!game_rules.later_fixes)
		return ++game.step_subphase;
	return ++game.title_card.frames;
}

/* A title card's count back to 0. */
void title_card_forget_frames(void)
{
	if (game_rules.later_fixes)
		game.title_card.frames = 0;
	else
		game.step_subphase = 0;
}

/* Each player in the game starts the stage with its health full. */
void players_refill_health(void)
{
	for (uint8_t player = 0; player < 4; player++)
		if (game.players_playing & (1 << player))
			game.player_variables[player].kept_life = 40;
}
