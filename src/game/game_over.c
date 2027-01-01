/**
 *    Name:        game/game_over.c
 *    Description: GAME OVER and the high score check
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    01-01-2027
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (Konami, 1991), decompiled into C by tools/decompile.py with the names of
 *    symbols.txt.
 */
#include "game.h"

/* The game over phase, by game_step, the gauges hidden */
void game_over_phase(void)
{
	game.gauges_shown = false;
	switch (game.game_step)
	{
	case GAME_OVER_START:
		game_over_start();
		return;
	case GAME_OVER_SHOW:
		game_over_show();
		return;
	case GAME_OVER_WAIT:
		game_over_wait();
		return;
	}
}

/* Starts GAME OVER: the fixed layer's texts cleared, every palette job stopped, a palette effect and the
   screen darkened */
void game_over_start(void)
{
	queue_job(0, 1);
	memset(game.palette_job_slots, 0, sizeof(game.palette_job_slots));
	request_palette_effect(11);
	request_palette_fade(PALETTE_REQUEST_DARKEN, 0x1E, 128);
	game.game_step++;
}

/* Once the fixed layer is clear, shows GAME OVER for scene_timer's 384 frames */
void game_over_show(void)
{
	if (game.layer_clear_pending)
		return;
	game_over_draw();
	game.scene_timer = 384;
	game.seats.seconds_to_choose = 0;
	game.game_step++;
}

/* Waits for scene_timer, then the game's end */
void game_over_wait(void)
{
	if (--game.scene_timer != 0)
		return;
	game_finish();
}

/* Clears the screen and checks each player's score against the high scores: the name entry when one gets
   in, else the game's end */
void game_finish(void)
{
	scroll_layer_a_by_lines(false);
	clear_sprites();
	clear_tile_layers();
	for (uint8_t player = 0; player < 4; player++)
	{
		if (high_score_rank(game.player_variables[player].score))
		{
			reset_for_stage();
			game.mode_phase = NAME_ENTRY_PHASE;
			game.game_step = 0;
			return;
		}
	}
	end_game();
}
