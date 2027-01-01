/**
 *    Name:        attract/sequence.c
 *    Description: how the attract gives way to the game of two seats
 *    Version:     0.1.0
 *    Created:     31-12-2026
 *    Modified:    31-12-2026
 *    Author:      Sebastian Toyos
 *
 *    The 2 players versions' (simpsons2p, simpsons2pj), written from their decompiled C.
 */

/* Leaves the attract for the game, with one of the seats choosing its character and its cursor on one. */
static void attract_start_seat(uint8_t seat, uint8_t character)
{
	game.seats.characters[0] = NO_CHARACTER;
	game.seats.characters[1] = NO_CHARACTER;
	game.seats.characters[seat] = character;
	game.seats.characters_taken = 1 << character;
	game.seats.of_characters[character] = seat;
	game.seats.playing = 0;
	attract_start_game();
	game.player_variables[seat].state = PLAYER_CHOOSING;
}

/* The attract of the two seats' game: a start button takes a credit and starts the game, the first seat's from Marge and the
   second's from Lisa (with separate coin slots, a slot's credit does); with a credit and no start, the title asks for it. */
void attract_seats(void)
{
	if (game.separate_coin_slots)
	{
		if (game.coin_slots[0].own_credits != 0)
			attract_start_seat(0, 0);
		else if (game.coin_slots[1].own_credits != 0)
			attract_start_seat(1, 3);
		else
			attract_run_scene();
		return;
	}
	if (game.credits != 0 && (game.players_joined & 0x40))
	{
		game.credits--;
		attract_start_seat(0, 0);
	}
	else if (game.credits != 0 && (game.players_joined & 0x80))
	{
		game.credits--;
		attract_start_seat(1, 3);
	}
	else
		attract_run_scene();
}

/* The attract's scene by its step: with the demos one after the other (game_rules.four_demos), those after them are 3 steps
   further. */
uint8_t attract_scene(void)
{
	if (!game_rules.four_demos || game.mode_step <= ATTRACT_DEMO)
		return game.mode_step;
	return game.mode_step <= ATTRACT_DEMO + 3 ? ATTRACT_DEMO : game.mode_step - 3;
}

/* The attract's step that shows a scene: with four demos, the ones after the demo come three steps later. */
uint8_t attract_step_of(uint8_t scene)
{
	return game_rules.four_demos && scene > ATTRACT_DEMO ? scene + 3 : scene;
}

/* The demo that plays: the next of the three each time round, or one by step (of the four there are for two seats). */
uint8_t demo_to_play(void)
{
	if (!game_rules.four_demos)
		return game.demo_number;
	return (game.mode_step - ATTRACT_DEMO) % (game_rules.choose_character ? 4 : 3);
}
