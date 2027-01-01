/**
 *    Name:        stages/stage_2.c
 *    Description: stage 2, Krustyland
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    01-01-2027
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (Konami, 1991), decompiled into C by tools/decompile.py with the names of
 *    symbols.txt.
 */
#include "game.h"

/* Step 4, stage 2 (Krustyland), by step_phase */
void step_stage_2(void)
{
	switch (game.step_phase)
	{
	case STAGE_2_SETUP:
		stage_2_setup();
		return;
	case STAGE_2_TITLE:
		stage_title_card();
		return;
	case STAGE_2_BEGIN:
		stage_2_begin();
		return;
	case STAGE_2_OPENING:
		stage_opening();
		return;
	case STAGE_2_PLAY:
		stage_run();
		return;
	case STAGE_2_AFTER_BOSS:
		stage_2_after_boss();
		return;
	case STAGE_2_CLOSING_SCENE:
		stage_2_closing_scene();
		return;
	case STAGE_2_END_PHASE:
		stage_2_end_phase();
		return;
	}
	unreachable();
}

/* What a stage's setup begins with: the gauges hidden, the screen and the scene's variables cleared, the
   sound stopped. */
void stage_clear_for_setup(void)
{
	game.gauges_shown = false;
	clear_sprites();
	clear_tile_layers();
	reset_for_stage();
	if (game_rules.later_fixes)
		queue_sound(SOUND_STOP);
	else
		queue_sound_always(SOUND_STOP);
}

/* Stage 2's setup: the gauges hidden, the screen and the scene's variables cleared, the sound stopped,
   its stage entry and the step's scene */
void stage_2_setup(void)
{
	stage_clear_for_setup();
	game.stage_record_entry = stage_slots[1].entries;
	set_step_scene();
	game.step_phase++;
}

/* Stage 2's start: its palettes, scroll and music, the MAP_STAGE_2 screen on both layers, its spawns and
   objects, players_present. */
void stage_2_begin(void)
{
	set_scroll_x(0);
	set_scroll_y(0);
	request_palette_sets(0xF, 0x83);
	stage_draw_and_start(MAP_STAGE_2);
}

/* Stage 2 after its boss: the background's area 1 drawn on the second layer, a sound, and the stage over */
void stage_2_after_boss(void)
{
	game.layer_b_offset_x = 1664 - game.camera_x;
	game.map_area = 1;
	draw_layer_columns(1, 60);
	queue_sound(SOUND_WALL_BREAKS);
	stage_over();
}

/* Runs stage 2's closing story script for the actor until it clears scene_running, then moves to the
   next phase. */
void stage_2_closing_scene(void)
{
	game.scene_running = 1;
	story_stage_2_end();
	if (!game.scene_running)
	{
		game.scene_running = 1;
		game.step_phase++;
	}
	update_players();
}

/* Stage 2's end, the players walking off, which a button can skip through check_skip with 240 frames;
   then moves to the next game step. */
void stage_2_end_phase(void)
{
	if (!check_skip(240))
	{
		game.scene_running = 1;
		stage_2_end();
		if (game.scene_running)
			return;
	}
	queue_sound_always(SOUND_STOP);
	clear_sprites();
	game.game_step++;
	game.step_phase = 0;
	game.step_subphase = 0;
	game.step_countdown = 0;
}
