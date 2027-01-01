/**
 *    Name:        stages/stage_3.c
 *    Description: stage 3: the forest, then the Springfield Discount Cemetery
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    01-01-2027
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (Konami, 1991), decompiled into C by tools/decompile.py with the names of
 *    symbols.txt.
 */
#include "game.h"

/* Step 6, stage 3's first part (the forest), by step_phase. */
void step_stage_3_forest(void)
{
	switch (game.step_phase)
	{
	case STAGE_3_FOREST_SETUP:
		stage_3_forest_setup();
		return;
	case STAGE_3_FOREST_TITLE:
		stage_title_card();
		return;
	case STAGE_3_FOREST_BEGIN:
		stage_3_forest_begin();
		return;
	case STAGE_3_FOREST_OPENING:
		stage_opening();
		return;
	case STAGE_3_FOREST_PLAY:
		stage_3_forest_play();
		return;
	case STAGE_3_FOREST_CLEARED:
		stage_3_forest_cleared();
		return;
	case STAGE_3_FOREST_OVER:
		stage_3_forest_over();
		return;
	case STAGE_3_FOREST_EXIT:
		stage_3_forest_exit();
		return;
	case STAGE_3_FOREST_END_PHASE:
		stage_3_forest_end_phase();
		return;
	}
	unreachable();
}

/* The forest's setup: the gauges hidden, the screen and the scene's variables cleared, the sound
   stopped, its stage entry and the step's scene */
void stage_3_forest_setup(void)
{
	stage_clear_for_setup();
	game.stage_record_entry = stage_slots[3].entries;
	set_step_scene();
	game.step_phase++;
}

/* The forest's start: its palettes and palette effect, scroll and music, the MAP_FOREST screen on both
   layers, its spawns and objects, players_present. */
void stage_3_forest_begin(void)
{
	set_scroll_x(0);
	set_scroll_y(0);
	request_palette_sets(0xF, 0x85);
	request_palette_effect(0);
	stage_draw_and_start(MAP_FOREST);
}

/* A frame of the forest's play; on stage_cue a white flash with a tile picture, the second object list
   cleared and the next phase */
void stage_3_forest_play(void)
{
	stage_play_frame();
	if (!game.stage_cue)
		return;
	game.stage_cue_timer = 8;
	request_white_flash(0xE, 8);
	draw_tile_picture(0);
	clear_list_1_objects();
	game.step_phase++;
}

/* A frame of the forest's play after the flash: the picture erased after stage_cue_timer's frames; with
   boss_beaten the stage is over and the next phase starts */
void stage_3_forest_cleared(void)
{
	stage_play_frame();
	if (game.stage_cue)
	{
		if (--game.stage_cue_timer != 0)
		{
			if (game.boss_beaten)
			{
				game.players_stop_request = 1;
				game.step_phase++;
			}
			update_players();
			return;
		}
		draw_tile_picture(0x80);
		game.stage_cue = false;
	}
	if (game.boss_beaten)
	{
		game.players_stop_request = 1;
		game.step_phase++;
	}
	update_players();
}

/* The forest over: its end music, the enemies cleared */
void stage_3_forest_over(void)
{
	queue_sound_unless_attract(SONG_STAGE_3_PART_1_END);
	clear_enemy_objects();
	game.step_phase++;
	update_players();
}

/* The forest's players leaving, with the hits */
void stage_3_forest_exit(void)
{
	stage_players_exit();
	check_collisions();
	update_players();
}

/* The forest's end: three object lists run until one of their objects clears scene_running; then the
   sound stopped, the sprites cleared and the next step (the cemetery) */
void stage_3_forest_end_phase(void)
{
	game.scene_running = 1;
	run_list_1_objects();
	run_child_objects();
	run_stage_event();
	if (game.scene_running)
	{
		check_collisions();
		update_players();
		return;
	}
	queue_sound_always(SOUND_STOP);
	clear_sprites();
	game.game_step++;
	game.step_phase = STAGE_3_CEMETERY_SETUP;
	stage_3_forest_end_phase_tail();
}

/* The end of stage_3_forest_end_phase: step_subphase cleared, the hits and the players' handling */
void stage_3_forest_end_phase_tail(void)
{
	game.step_subphase = 0;
	game.step_countdown = 0;
	check_collisions();
	update_players();
}

/* Step 7, stage 3's second part (the Springfield Discount Cemetery), by step_phase. */
void step_stage_3_cemetery(void)
{
	switch (game.step_phase)
	{
	case STAGE_3_CEMETERY_SETUP:
		stage_3_cemetery_setup();
		return;
	case STAGE_3_CEMETERY_BEGIN:
		stage_3_cemetery_begin();
		return;
	case STAGE_3_CEMETERY_OPENING:
		stage_opening();
		return;
	case STAGE_3_CEMETERY_PLAY:
		stage_run();
		return;
	case STAGE_3_CEMETERY_OVER:
		stage_over();
		return;
	case STAGE_3_CEMETERY_EXIT:
		stage_players_exit();
		return;
	case STAGE_3_CEMETERY_END_PHASE:
		stage_3_cemetery_end_phase();
		return;
	}
	unreachable();
}

/* The cemetery's setup: the screen and the scene's variables cleared, the sound stopped, its stage entry
   and the step's scene (no title card) */
void stage_3_cemetery_setup(void)
{
	if (game_rules.later_fixes)
		game.gauges_shown = false;
	clear_sprites();
	clear_tile_layers();
	reset_for_stage();
	if (game_rules.later_fixes)
		queue_sound(SOUND_STOP);
	else
		queue_sound_always(SOUND_STOP);
	game.stage_record_entry = stage_slots[4].entries;
	set_step_scene();
	game.step_phase++;
}

/* Starts the cemetery: its scroll, palettes, colour cycles and music, an emptied floor map, its map on
   both layers, in_cemetery set, its spawns and objects and the players present. */
void stage_3_cemetery_begin(void)
{
	set_scroll_x(16);
	set_scroll_y(0);
	request_palette_sets(8, 0x80);
	request_palette_sets(0xF, 0x86);
	request_palette_effect(21);
	request_palette_effect(59);
	start_player_colour_cycles();
	play_stage_music();
	memset(game.floor_map, 0xFF, sizeof(game.floor_map));
	blank_screen();
	game.map_scene = MAP_CEMETERY;
	game.map_area = 0;
	set_area_tile_banks();
	draw_layer_columns(0, 38);
	draw_layer_columns_with_floor_map(1, 38);
	game.in_cemetery = true;
	stage_start_play();
}

/* Runs stage 3's closing story script for the actor until it clears scene_running, then stops the sound
   and moves to the next game step. */
void stage_3_cemetery_end_phase(void)
{
	game.scene_running = 1;
	run_list_1_objects();
	run_child_objects();
	story_stage_3_end();
	if (!game.scene_running)
	{
		queue_sound_always(SOUND_STOP);
		game.game_step++;
		game.step_phase = STAGE_4_SETUP;
		game.step_subphase = 0;
		game.step_countdown = 0;
	}
	stage_scroll();
	update_players();
}
