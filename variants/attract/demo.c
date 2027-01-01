/**
 *    Name:        attract/demo.c
 *    Description: the players of the attract's demos in the game of two seats
 *    Version:     0.1.0
 *    Created:     31-12-2026
 *    Modified:    31-12-2026
 *    Author:      Sebastian Toyos
 *
 *    The 2 players versions' (simpsons2p, simpsons2pj), written from their decompiled C.
 */

/* Gives the characters that play a demo to the seats, in their order, each with the inputs recorded for it. */
void demo_start_seats(const struct demo *demo)
{
	uint8_t seat = 0;

	memset(game.seats.characters, NO_CHARACTER, sizeof(game.seats.characters));
	memset(game.seats.of_characters, NO_SEAT, sizeof(game.seats.of_characters));
	for (uint8_t character = 0; character < 4; character++)
	{
		game.player_variables[character].state = PLAYER_OUT;
		*player_lives_of(player_records[character]) = 0;
		if (!(game.players_playing & 1 << character))
			continue;
		struct demo_playback *playback = &game.demo_playbacks[seat];
		playback->input = demo->inputs[seat];
		playback->frames = playback->input->frames;
		playback->controls = playback->input->controls;
		*player_lives_of(player_records[character]) = 2;
		game.player_variables[seat].state = PLAYER_PLAYING;
		game.seats.characters[seat] = character;
		game.seats.of_characters[character] = seat;
		seat++;
	}
}

/* The recorded inputs of a demo become the seats' controls, and the game's frame runs. */
void demo_play_seats(void)
{
	for (uint8_t seat = 0; seat < SEATS; seat++)
	{
		game.demo_playbacks[seat].controls = ~game.demo_playbacks[seat].controls;
		update_seat_controls(seat, game.demo_playbacks[seat].controls);
	}
	game_mode_frame();
	game.in_attract = true;
}
