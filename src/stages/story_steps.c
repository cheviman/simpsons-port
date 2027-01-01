/**
 *    Name:        stages/story_steps.c
 *    Description: the story steps
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    01-01-2027
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (Konami, 1991), decompiled into C by tools/decompile.py with the names of
 *    symbols.txt.
 */
#include "game.h"

/* Step 1, the first story (Smithers takes the diamond and Maggie), by step_phase, the gauges hidden */
void step_story_1(void)
{
	game.gauges_shown = false;
	switch (game.step_phase)
	{
	case STORY_1_START:
		story_1_start();
		return;
	case STORY_1_WAIT_LAYERS:
		story_1_wait_layers();
		return;
	case STORY_1_RUN:
		story_1_run();
		return;
	}
}

/* Clears the sprites and the scene's variables and queues the tile layers' clear for the first story */
void story_1_start(void)
{
	clear_sprites();
	reset_for_stage();
	queue_job(0, 0);
	game.step_phase++;
}

/* Waits for the tile layers' clear */
void story_1_wait_layers(void)
{
	if (!game.layer_clear_pending)
		game.step_phase++;
}

/* Runs a frame of the first story until it clears scene_running, then moves to the game's next step,
   stage 1. */
void story_1_run(void)
{
	game.scene_running = 1;
	stage_scroll();
	story_1();
	if (!game.scene_running)
	{
		game.game_step++;
		game.step_phase = STAGE_1_SETUP;
		game.step_subphase = 0;
		game.step_countdown = 0;
	}
	update_players();
}

/* Step 5, the second story: only sets the step's scene and moves on; the story plays in the next stage's
   opening */
void step_story_2(void)
{
	game.gauges_shown = false;
	set_step_scene();
	game.game_step++;
}

/* Step 10, the third story: turns layer A's line scroll off, sets the step's scene and moves on. */
void step_story_3(void)
{
	scroll_layer_a_by_lines(false);
	game.gauges_shown = false;
	set_step_scene();
	game.game_step++;
}

/* Step 14, the fourth story: only sets the step's scene and moves on */
void step_story_4(void)
{
	game.gauges_shown = false;
	set_step_scene();
	game.game_step++;
}
