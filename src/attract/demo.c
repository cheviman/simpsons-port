/**
 *    Name:        attract/demo.c
 *    Description: the attract's demo: the recorded inputs played through the game
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    01-01-2027
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (Konami, 1991), decompiled into C by tools/decompile.py with the names of
 *    symbols.txt.
 */
#include "game.h"

/* The attract's demo step: its start, then its frames, by mode_phase */
void attract_demo(void)
{
	switch (game.mode_phase)
	{
	case DEMO_START:
		demo_start();
		return;
	case DEMO_PLAY:
		demo_play();
		return;
	}
}

/* Starts the attract's demo: clears the screen, the objects and the game's variables, then from the
   demo's record sets the players who play, its frames, the step it plays and each player's recorded
   inputs */
void demo_start(void)
{
	clear_tile_layers();
	reset_for_play();
	clear_objects();
	request_palette_sets(8, 128);
	game.random_state = 0;
	game.frame_count = 0;
	game.demo_frames = 0;
	if (!game_rules.choose_character)
		memset(game.demo_playbacks, 0, sizeof(game.demo_playbacks));
	const struct demo *demo = demos[demo_to_play()];
	game.players_playing = demo->players;
	game.demo_frames = demo->frames;
	game.game_step = demo->step;
	game.step_phase = 0;
	game.step_subphase = 0;
	game.step_countdown = 0;
	if (game_rules.choose_character)
	{
		demo_start_seats(demo);
		game.mode_phase++;
		return;
	}
	struct demo_playback *playback = &game.demo_playbacks[0];
	uint8_t demo_player_bits = game.players_playing;
	for (uint8_t demo_player = 0; demo_player != 4; demo_player++)
	{
		const struct player *player_record = player_records[demo_player];

		*player_state_of(player_record) = 0;
		player_object_of(player_record)->kind = demo_player;
		playback->input = demo->inputs[demo_player];
		playback->frames = playback->input->frames;
		playback->controls = playback->input->controls;
		*player_lives_of(player_record) = 0;
		if (demo_player_bits & 1)
		{
			*player_lives_of(player_record) = 2;
			*player_state_of(player_record) = 2;
		}
		playback = playback + 1;
		demo_player_bits >>= 1;
	}
	game.mode_phase++;
}

/* A frame of the attract's demo: the recorded inputs become the players' controls and the game's frame
   runs; GAME OVER is shown over it once its stage starts, and when demo_frames runs out the next demo is
   chosen and the attract moves on */
void demo_play(void)
{
	if (game.step_phase == 2)
	{
		game_over_draw();
		request_palette_effect(11);
	}
	if (--game.demo_frames == 0)
	{
		if (!game_rules.four_demos && ++game.demo_number >= 3)
			game.demo_number = 0;
		reset_for_play();
		game.mode_step++;
		game.mode_phase = ATTRACT_TITLE_CLEAR;
		game.game_step = 0;
		game.step_phase = 0;
		game.step_subphase = 0;
		game.step_countdown = 0;
		return;
	}
	struct demo_playback *playback = &game.demo_playbacks[0];
	for (uint8_t demo_player = 0; demo_player != 4; demo_player++)
	{
		player_object_of(player_records[demo_player])->kind = demo_player;
		if (game_rules.choose_character && demo_player >= SEATS)
			continue;
		playback->controls = playback->input->controls;
		if (--playback->frames == 0)
		{
			playback->input = playback->input + 1;
			playback->controls = playback->input->controls;
			playback->frames = playback->input->frames;
		}
		playback = playback + 1;
	}
	if (game_rules.choose_character)
	{
		demo_play_seats();
		return;
	}
	game.demo_playbacks[0].controls = ~game.demo_playbacks[0].controls;
	update_controls(&game.player_controls[0], game.demo_playbacks[0].controls);
	game.demo_playbacks[1].controls = ~game.demo_playbacks[1].controls;
	update_controls(&game.player_controls[1], game.demo_playbacks[1].controls);
	game.demo_playbacks[2].controls = ~game.demo_playbacks[2].controls;
	update_controls(&game.player_controls[2], game.demo_playbacks[2].controls);
	game.demo_playbacks[3].controls = ~game.demo_playbacks[3].controls;
	update_controls(&game.player_controls[3], game.demo_playbacks[3].controls);
	game_mode_frame();
	game.in_attract = true;
}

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
