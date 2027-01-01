/**
 *    Name:        stages/stage_5.c
 *    Description: stage 5, Springfield Butte
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    01-01-2027
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (Konami, 1991), decompiled into C by tools/decompile.py with the names of
 *    symbols.txt.
 */
#include "game.h"

/* Step 9, stage 5 (Springfield Butte), by step_phase */
void step_stage_5(void)
{
	switch (game.step_phase)
	{
	case STAGE_5_SETUP:
		stage_5_setup();
		return;
	case STAGE_5_TITLE:
		stage_title_card();
		return;
	case STAGE_5_BEGIN:
		stage_5_begin();
		return;
	case STAGE_5_OPENING:
		stage_opening();
		return;
	case STAGE_5_PLAY:
		stage_run();
		return;
	case STAGE_5_OVER:
		stage_over();
		return;
	case STAGE_5_EXIT:
		stage_5_exit();
		return;
	case STAGE_5_CLOSING_SCENE:
		stage_5_closing_scene();
		return;
	case STAGE_5_END_PHASE:
		stage_5_end_phase();
		return;
	}
	unreachable();
}

/* Stage 5's setup: the gauges hidden, the screen and the scene's variables cleared, the sound stopped,
   its stage entry and the step's scene */
void stage_5_setup(void)
{
	stage_clear_for_setup();
	game.stage_record_entry = stage_slots[6].entries;
	set_step_scene();
	game.step_phase++;
}

/* Stage 5's start: its palettes and palette effect, scroll and music, the MAP_STAGE_5 screen on both
   layers, its spawns and objects, players_present. */
void stage_5_begin(void)
{
	set_scroll_x(0);
	set_scroll_y(0);
	request_palette_sets(0xF, 0x88);
	request_palette_effect(15);
	play_stage_music();
	blank_screen();
	game.map_scene = MAP_STAGE_5;
	game.map_area = 0;
	set_area_tile_banks();
	draw_layer_columns_with_floor_map(0, 44);
	draw_layer_columns(1, 44);
	stage_start_play();
}

/* Stage 5's players leaving; when they are out, stage_record_entry moves to its next entry */
void stage_5_exit(void)
{
	if (stage_players_exit())
		game.stage_record_entry = game.stage_record_entry + 1;
	update_players();
}

/* Runs stage 5's closing story script for the actor until it clears scene_running, then moves to the
   next phase. */
void stage_5_closing_scene(void)
{
	game.scene_running = 1;
	story_stage_5_end();
	if (!game.scene_running)
	{
		game.scene_running = 1;
		game.step_phase++;
	}
	stage_scroll();
	update_players();
}

/* Stage 5's end, the players walking off, which a button can skip through check_skip with 240 frames;
   then moves to the next game step. */
void stage_5_end_phase(void)
{
	if (!check_skip(240))
	{
		game.scene_running = 1;
		stage_5_end();
		if (game.scene_running)
			return;
	}
	queue_sound_always(SOUND_STOP);
	game.game_step++;
	game.step_phase = 0;
	game.step_subphase = 0;
	game.step_countdown = 0;
}
