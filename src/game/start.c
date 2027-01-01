/**
 *    Name:        game/start.c
 *    Description: the game's start: the four portraits the players join on
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    01-01-2027
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (Konami, 1991), decompiled into C by tools/decompile.py with the names of
 *    symbols.txt.
 */
#include "game.h"

/* Step 0, the game's start on the four portraits, by step_phase */
void step_portraits(void)
{
	switch (game.step_phase)
	{
	case PORTRAITS_START:
		portraits_start();
		return;
	case PORTRAITS_RUN:
		portraits_run();
		return;
	case PORTRAITS_WAIT:
		portraits_wait();
		return;
	}
}

/* Starts the portraits: the sprites and the tile layers cleared, their palettes, the scroll and
   step_timer set to 32 seconds */
void portraits_start(void)
{
	clear_sprites();
	queue_job(0, 0);
	request_palette_clear(2);
	start_player_colour_cycles();
	set_scroll_x(-16);
	set_scroll_y(0);
	if (!game_rules.choose_character)
		game.step_timer = 1920;
	game.step_phase++;
}

/* A frame of the portraits: the players join; when one has pressed, a short wait follows (none with
   separate coin slots), and when step_timer runs out everyone with a credit is made to join */
void portraits_run(void)
{
	if (game.layer_clear_pending)
		return;
	if (game_rules.choose_character)
	{
		portraits_run_choice();
		return;
	}
	if (--game.step_timer == 0)
	{
		game.player_controls[0].pressed = BUTTONS_START_JUMP;
		game.player_controls[1].pressed = BUTTONS_START_JUMP;
		game.player_controls[2].pressed = BUTTONS_START_JUMP;
		game.player_controls[3].pressed = BUTTONS_START_JUMP;
		update_players();
		portraits_end();
		return;
	}
	game.scene_running = 0;
	game_start_portraits();
	if (game.scene_running)
	{
		if (game_settings.separate_coin_slots)
		{
			portraits_end();
			return;
		}
		game.step_timer = 64;
		game.step_phase++;
	}
	update_players();
}

/* The portraits' last 64 frames after a player has pressed */
void portraits_wait(void)
{
	if (game_rules.choose_character)
	{
		portraits_wait_choice();
		return;
	}
	game_start_portraits();
	if (--game.step_timer != 0)
	{
		update_players();
		return;
	}
	portraits_end();
}

/* Ends the portraits: step_timer cleared and the game's next step (story 1), with the players' handling */
void portraits_end(void)
{
	game.step_timer = 0;
	game.game_step++;
	game.step_phase = STORY_1_START;
	game.step_subphase = 0;
	game.step_countdown = 0;
	update_players();
}

/* A frame of the choice of the characters; once both seats have theirs 64 frames more follow. */
void portraits_run_choice(void)
{
	game_start_choose_characters();
	if (game.scene_running)
	{
		game.step_wait = 64;
		game.step_phase++;
	}
	update_players();
}

/* The last 64 frames, after the characters are chosen. */
void portraits_wait_choice(void)
{
	game_start_choose_characters();
	if (--game.step_wait != 0)
	{
		update_players();
		return;
	}
	portraits_end();
}
