/**
 *    Name:        stages/stage_8.c
 *    Description: stage 8, the Springfield Nuclear Power Plant
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    01-01-2027
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (Konami, 1991), decompiled into C by tools/decompile.py with the names of
 *    symbols.txt.
 */
#include "game.h"

/* Step 15, stage 8 (the Springfield Nuclear Power Plant), by step_phase */
void step_stage_8(void)
{
	switch (game.step_phase)
	{
	case STAGE_8_SETUP:
		stage_8_setup();
		return;
	case STAGE_8_TITLE:
		stage_title_card();
		return;
	case STAGE_8_ENTRANCE:
		stage_8_entrance();
		return;
	case STAGE_8_BEGIN:
		stage_8_begin();
		return;
	case STAGE_8_OPENING:
		stage_8_opening();
		return;
	case STAGE_8_PLAY:
		stage_run();
		return;
	case STAGE_8_FIRST_PART_EXIT:
		stage_8_first_part_exit();
		return;
	case STAGE_8_STORY:
		stage_8_story();
		return;
	case STAGE_8_ROBOT_ENTRANCE:
		stage_8_robot_entrance();
		return;
	case STAGE_8_FINAL_FIGHT:
		stage_run();
		return;
	case STAGE_8_OVER:
		stage_over();
		return;
	case STAGE_8_EXIT:
		stage_players_exit();
		return;
	case STAGE_8_CLOSING_SCENE:
		stage_8_closing_scene();
		return;
	case STAGE_8_OBJECTS_WAIT:
		stage_8_objects_wait();
		return;
	case STAGE_8_END_PHASE:
		stage_8_end_phase();
		return;
	}
	unreachable();
}

/* Stage 8's setup: the gauges hidden, the screen and the scene's variables cleared, the sound stopped,
   its stage entry, the step's scene and players_present. */
void stage_8_setup(void)
{
	stage_clear_for_setup();
	game.stage_record_entry = stage_slots[8].entries;
	set_step_scene();
	game.players_present = game.players_playing;
	game.step_phase++;
}

/* Runs stage 8's first scene until it clears scene_running, then moves to the next phase. */
void stage_8_entrance(void)
{
	game.scene_running = 1;
	stage_8_start();
	if (!game.scene_running)
		game.step_phase++;
}

/* Starts stage 8: its scroll, palettes, palette effects and music, its map on both layers, and its
   spawns and objects. */
void stage_8_begin(void)
{
	set_scroll_x(0);
	set_scroll_y(0);
	request_palette_sets(8, 128);
	request_palette_sets(0xF, 142);
	request_palette_sets(8, 146);
	request_palette_effect(61);
	request_palette_effect(62);
	play_stage_music();
	blank_screen();
	game.map_scene = MAP_STAGE_8;
	game.map_area = 1;
	set_area_tile_banks();
	draw_layer_columns(0, 44);
	draw_layer_columns_with_floor_map(1, 44);
	start_stage_objects();
	scene_load_story_settings();
	show_screen();
	game.step_phase++;
}

/* Stage 8's opening, its scene's routine with the spawns running; when it is done the music's next part
   and both layers drawn again without their offsets */
void stage_8_opening(void)
{
	spawn_stage_objects();
	stage_opening();
	if (!game.scene_running)
	{
		game.stage_part++;
		play_stage_music();
		game.layer_a_offset_x = 0;
		game.layer_b_offset_x = 0;
		game.layer_a_offset_y = 0;
		game.layer_b_offset_y = 0;
		draw_layer_columns(0, 64);
		draw_layer_columns_with_floor_map(1, 64);
	}
	stage_scroll();
	update_players();
}

/* Marks the first part over for the players' objects and runs their leaving */
void stage_8_first_part_exit(void)
{
	game.players_stop_request = 1;
	stage_players_exit();
}

/* Stage 8's story after its first boss, run by the actor's script until it clears scene_running; then
   stage_cue lets Mr. Burns' robot come in. */
void stage_8_story(void)
{
	game.boss_beaten = false;
	game.scene_running = 1;
	story_burns_robot_entrance();
	if (!game.scene_running)
	{
		game.stage_cue = true;
		game.step_phase++;
	}
	run_list_1_objects();
	run_child_objects();
	stage_scroll();
	update_players();
}

/* Stage 8 while Mr. Burns' robot comes in: only three object lists run (boss_arrived moves the music on)
   until it moves the phase on */
void stage_8_robot_entrance(void)
{
	if (game.boss_arrived)
	{
		game.boss_arrived = 0;
		game.stage_part++;
		play_stage_music();
	}
	run_list_1_objects();
	run_enemies();
	run_child_objects();
	update_players();
}

/* Runs stage 8's closing story script for the actor until it clears scene_running, then moves to the
   next phase. */
void stage_8_closing_scene(void)
{
	game.scene_running = 1;
	story_stage_8_end();
	run_list_1_objects();
	run_child_objects();
	if (!game.scene_running)
		game.step_phase++;
	stage_scroll();
	update_players();
}

/* Only two object lists run, until one of their objects moves the phase on */
void stage_8_objects_wait(void)
{
	run_list_1_objects();
	run_child_objects();
}

/* Runs stage 8's end until it clears scene_running, then moves to the next game step, the ending. */
void stage_8_end_phase(void)
{
	game.scene_running = 1;
	stage_8_end();
	run_list_1_objects();
	run_child_objects();
	if (!game.scene_running)
	{
		game.game_step++;
		game.step_phase = ENDING_SETUP;
		game.step_subphase = 0;
		game.step_countdown = 0;
	}
}
