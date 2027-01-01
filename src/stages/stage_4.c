/**
 *    Name:        stages/stage_4.c
 *    Description: stage 4, Moe's Tavern
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    01-01-2027
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (Konami, 1991), decompiled into C by tools/decompile.py with the names of
 *    symbols.txt.
 */
#include "game.h"

/* Step 8, stage 4 (Moe's Tavern), by step_phase */
void step_stage_4(void)
{
	switch (game.step_phase)
	{
	case STAGE_4_SETUP:
		stage_4_setup();
		return;
	case STAGE_4_TITLE:
		stage_title_card();
		return;
	case STAGE_4_BEGIN:
		stage_4_begin();
		return;
	case STAGE_4_OPENING:
		stage_opening();
		return;
	case STAGE_4_PLAY:
		stage_run();
		return;
	case STAGE_4_OVER:
		stage_over();
		return;
	case STAGE_4_EXIT:
		stage_players_exit();
		return;
	case STAGE_4_END_PHASE:
		stage_4_end_phase();
		return;
	}
	unreachable();
}

/* Stage 4's setup: the gauges hidden, the screen and the scene's variables cleared, the sound stopped,
   its stage entry and the step's scene */
void stage_4_setup(void)
{
	game.gauges_shown = false;
	clear_tile_layers();
	clear_sprites();
	reset_for_stage();
	if (game_rules.later_fixes)
		queue_sound(SOUND_STOP);
	else
		queue_sound_always(SOUND_STOP);
	game.stage_record_entry = stage_slots[5].entries;
	set_step_scene();
	game.step_phase++;
}

/* Stage 4's start: its palettes and palette effect, scroll and music, the MAP_STAGE_4 screen on both
   layers, its spawns and objects, players_present. */
void stage_4_begin(void)
{
	set_scroll_x(0);
	set_scroll_y(0);
	request_palette_sets(0xE, 0x87);
	request_palette_effect(60);
	stage_draw_and_start(MAP_STAGE_4);
}

/* Runs stage 4's closing story script for the actor until it clears scene_running, then stops the sound,
   clears the sprites and moves to the next game step. */
void stage_4_end_phase(void)
{
	game.scene_running = 1;
	run_list_1_objects();
	run_child_objects();
	story_stage_4_end();
	check_collisions();
	if (game.scene_running)
	{
		stage_scroll();
		update_players();
		return;
	}
	queue_sound_always(SOUND_STOP);
	clear_sprites();
	game.game_step++;
	game.step_phase = STAGE_5_SETUP;
	game.step_subphase = 0;
	game.step_countdown = 0;
}
