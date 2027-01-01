/**
 *    Name:        stages/stage_6.c
 *    Description: stage 6, Dreamland
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    01-01-2027
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (Konami, 1991), decompiled into C by tools/decompile.py with the names of
 *    symbols.txt.
 */
#include "game.h"

/* Step 11, stage 6 (Dreamland), by step_phase */
void step_stage_6(void)
{
	/* (the health is counted in a scene of its own, before the closing one) */
	if (game_rules.vital_bonus && game.step_phase == STAGE_6_CLOSING_SCENE)
	{
		stage_6_vital_scene();
		return;
	}
	switch (game.step_phase - (game_rules.vital_bonus && game.step_phase > STAGE_6_CLOSING_SCENE ? 1 : 0))
	{
	case STAGE_6_SETUP:
		stage_6_setup();
		return;
	case STAGE_6_TITLE:
		stage_title_card();
		return;
	case STAGE_6_BEGIN:
		stage_6_begin();
		return;
	case STAGE_6_OPENING:
		stage_6_opening();
		return;
	case STAGE_6_PLAY:
		stage_run();
		return;
	case STAGE_6_OVER:
		stage_6_over();
		return;
	case STAGE_6_EXIT:
		stage_6_exit();
		return;
	case STAGE_6_CLOSING_SCENE:
		stage_6_closing_scene();
		return;
	case STAGE_6_END_PHASE:
		stage_6_end_phase();
		return;
	}
	unreachable();
}

/* Stage 6's setup: the gauges hidden, the screen and the scene's variables cleared, the sound stopped,
   its stage entry and the step's scene */
void stage_6_setup(void)
{
	stage_clear_for_setup();
	game.stage_record_entry = stage_slots[9].entries;
	set_step_scene();
	scroll_layer_a_by_lines(false);
	game.step_phase++;
}

/* Starts stage 6: its scroll, palettes and music, its map on both layers, layer A scrolled by lines with
   the dream wave, its spawns and objects and the players present. */
void stage_6_begin(void)
{
	set_scroll_x(0);
	set_scroll_y(0);
	request_palette_sets(0xF, 139);
	play_stage_music();
	blank_screen();
	game.map_scene = MAP_STAGE_6;
	game.map_area = 0;
	set_area_tile_banks();
	draw_layer_columns(0, 64);
	draw_layer_columns_with_floor_map(1, 44);
	start_stage_objects();
	scene_load_story_settings();
	scroll_layer_a_by_lines(true);
	dream_wave_draw();
	show_screen();
	game.players_present = game.players_playing;
	game.step_phase++;
}

/* Runs stage 6's opening scene along with the stage's scroll. */
void stage_6_opening(void)
{
	stage_opening();
	stage_scroll();
}

/* Stage 6 over: the enemies cleared */
void stage_6_over(void)
{
	stage_over();
	stage_scroll();
}

/* Stage 6's players leaving */
void stage_6_exit(void)
{
	stage_players_exit();
	stage_scroll();
}

/* Runs stage 6's closing scene until it clears scene_running, then moves to the next phase. */
void stage_6_closing_scene(void)
{
	game.scene_running = 1;
	stage_6_end();
	update_players();
	if (!game.scene_running)
	{
		game.step_phase++;
		return;
	}
	stage_scroll();
}

/* Runs stage 6's waking-up end until it clears scene_running, then scrolls layer A as a whole again,
   stops the sound and moves to the next game step. */
void stage_6_end_phase(void)
{
	game.scene_running = 1;
	stage_6_wake();
	if (game.scene_running)
		return;
	scroll_layer_a_by_lines(false);
	queue_sound_always(SOUND_STOP);
	game.game_step++;
	game.step_phase = BONUS_2_SETUP;
	game.step_subphase = 0;
	game.step_countdown = 0;
}

/* Runs the story with the count until it ends, then moves to the next phase. */
void stage_6_vital_scene(void)
{
	game.scene_running = 1;
	unused_events_actor_80();
	update_players();
	if (!game.scene_running)
	{
		game.step_phase++;
		return;
	}
	stage_scroll();
}
