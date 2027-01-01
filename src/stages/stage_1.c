/**
 *    Name:        stages/stage_1.c
 *    Description: stage 1, downtown Springfield
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    01-01-2027
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (Konami, 1991), decompiled into C by tools/decompile.py with the names of
 *    symbols.txt.
 */
#include "game.h"

/* Step 2, stage 1 (downtown Springfield), by step_phase */
void step_stage_1(void)
{
	switch (game.step_phase)
	{
	case STAGE_1_SETUP:
		stage_1_setup();
		return;
	case STAGE_1_TITLE:
		stage_title_card();
		return;
	case STAGE_1_BEGIN:
		stage_1_begin();
		return;
	case STAGE_1_OPENING:
		stage_opening();
		return;
	case STAGE_1_PLAY:
		stage_run();
		return;
	case STAGE_1_OVER:
		stage_over();
		return;
	case STAGE_1_EXIT:
		stage_players_exit();
		return;
	case STAGE_1_END_PHASE:
		stage_1_end_phase();
		return;
	}
	unreachable();
}

/* Stage 1's setup: the gauges hidden, the sprites, the scene's variables and the tile layers cleared,
   the sound stopped, its stage entry and the step's scene */
void stage_1_setup(void)
{
	game.gauges_shown = false;
	clear_sprites();
	reset_for_stage();
	queue_sound(SOUND_STOP);
	clear_tile_layers();
	game.stage_record_entry = stage_slots[0].entries;
	set_step_scene();
	game.step_phase++;
}

/* Starts a stage once it is drawn: its spawns and objects, the stories' settings, the screen shown and the
   players who are in. */
void stage_start_play(void)
{
	start_stage_objects();
	scene_load_story_settings();
	show_screen();
	game.players_present = game.players_playing;
	game.step_phase++;
}

/* The end of a stage's start: its music, its map's first area on both layers, one of them with its floor,
   and the stage started. */
void stage_draw_and_start(uint8_t map_scene)
{
	play_stage_music();
	blank_screen();
	game.map_scene = map_scene;
	game.map_area = 0;
	set_area_tile_banks();
	draw_layer_columns(0, 44);
	draw_layer_columns_with_floor_map(1, 44);
	stage_start_play();
}

/* Stage 1's start: its palettes, scroll and music, the MAP_STAGE_1 screen on both layers, its spawns and
   objects, players_present. */
void stage_1_begin(void)
{
	request_palette_sets(0xF, 0x81);
	set_scroll_x(0);
	set_scroll_y(16);
	stage_draw_and_start(MAP_STAGE_1);
}

/* A frame of a stage's play; when boss_arrived is set the music moves to the stage's next part. */
void stage_run(void)
{
	stage_play_frame();
	if (game.boss_arrived)
	{
		game.boss_arrived = 0;
		game.stage_part++;
		play_stage_music();
	}
}

/* Runs stage 1's closing scene until scene_running is cleared, then stops the sound, clears the sprites
   and moves to the next game step. */
void stage_1_end_phase(void)
{
	run_list_1_objects();
	run_child_objects();
	story_stage_1_end();
	game.scene_running = 1;
	stage_1_end();
	if (!game.scene_running)
	{
		queue_sound_always(SOUND_STOP);
		clear_sprites();
		game.game_step++;
		game.step_phase = BONUS_1_SETUP;
		game.step_subphase = 0;
		game.step_countdown = 0;
	}
	check_collisions();
	stage_scroll();
	update_players();
}
