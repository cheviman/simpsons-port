/**
 *    Name:        stages/stage_7.c
 *    Description: stage 7, Channel 6
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    01-01-2027
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (Konami, 1991), decompiled into C by tools/decompile.py with the names of
 *    symbols.txt.
 */
#include "game.h"

/* Step 13, stage 7 (Channel 6), by step_phase */
void step_stage_7(void)
{
	switch (game.step_phase)
	{
	case STAGE_7_SETUP:
		stage_7_setup();
		return;
	case STAGE_7_TITLE:
		stage_title_card();
		return;
	case STAGE_7_BEGIN:
		stage_7_begin();
		return;
	case STAGE_7_OPENING:
		stage_opening();
		return;
	case STAGE_7_PLAY:
		stage_run();
		return;
	case STAGE_7_OVER:
		stage_over();
		return;
	case STAGE_7_EXIT:
		stage_7_exit();
		return;
	case STAGE_7_CLOSING_SCENE:
		stage_7_closing_scene();
		return;
	case STAGE_7_END_PHASE:
		stage_7_end_phase();
		return;
	}
	unreachable();
}

/* Stage 7's setup: the gauges hidden, the screen and the scene's variables cleared, the sound stopped,
   its stage entry and the step's scene */
void stage_7_setup(void)
{
	stage_clear_for_setup();
	game.stage_record_entry = stage_slots[7].entries;
	set_step_scene();
	game.step_phase++;
}

/* Stage 7's start: the scroll, then the rest of it in stage_7_begin_scene */
void stage_7_begin(void)
{
	set_scroll_x(0);
	set_scroll_y(0);
	stage_7_begin_scene();
}

/* The rest of stage 7's start: its palettes and palette effect, music, map on both layers, spawns and
   objects and the players present. */
void stage_7_begin_scene(void)
{
	request_palette_sets(0xF, 0x8D);
	request_palette_effect(41);
	stage_draw_and_start(MAP_STAGE_7);
}

/* Stage 7's players leaving; when they are out, stage_record_entry moves to its next entry */
void stage_7_exit(void)
{
	if (stage_players_exit())
		game.stage_record_entry = game.stage_record_entry + 1;
}

/* Runs stage 7's closing scene and the actor's story script until scene_running is cleared, then clears
   the scene's state and moves to the next phase. */
void stage_7_closing_scene(void)
{
	game.scene_running = 1;
	stage_7_scene();
	story_stage_7_end();
	run_list_1_objects();
	run_child_objects();
	if (!game.scene_running)
	{
		clear_scene_variables();
		game.step_phase++;
	}
	stage_scroll();
	update_players();
}

/* Runs stage 7's end until it clears scene_running, then moves to the next game step and resets the
   background colour. */
void stage_7_end_phase(void)
{
	game.scene_running = 1;
	stage_7_end();
	run_list_1_objects();
	run_child_objects();
	if (!game.scene_running)
	{
		game.game_step++;
		game.step_phase = 0;
		game.step_subphase = 0;
		game.step_countdown = 0;
		request_background_colour(0);
	}
}
