/**
 *    Name:        stages/stage.c
 *    Description: what every stage shares: its opening, its frame, its end
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    01-01-2027
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (Konami, 1991), decompiled into C by tools/decompile.py with the names of
 *    symbols.txt.
 */
#include "game.h"

/* A frame of a stage's opening: its scene's routine (a story script for the actor) runs until it clears
   scene_running, then the stage plays; in the attract's demo it is skipped at once. */
void stage_opening(void)
{
	if (game.in_attract)
	{
		game.step_phase++;
		check_collisions();
		update_players();
		return;
	}
	game.scene_running = 1;
	run_child_objects();
	switch (game.scene)
	{
	case SCENE_STAGE_1:
		stage_1_events();
		break;
	case SCENE_STAGE_2:
		stage_2_events();
		break;
	case 2:
	case 7:
	case 10:
		scene_routine_nothing();
		break;
	case SCENE_FOREST:
		stage_3_forest_events();
		break;
	case SCENE_CEMETERY:
		stage_3_cemetery_events();
		break;
	case SCENE_STAGE_4:
		stage_4_events();
		break;
	case SCENE_STAGE_5:
		stage_5_events();
		break;
	case SCENE_STAGE_6:
		stage_6_events();
		break;
	case SCENE_STAGE_7:
		stage_7_events();
		break;
	case SCENE_STAGE_8:
		stage_8_events();
		break;
	}
	if (!game.scene_running)
		game.step_phase++;
	check_collisions();
	update_players();
}

/* A frame of a stage's play: the rank, the hits, the spawns, every object list, the players' objects,
   the players' handling and the check that someone still plays */
void stage_play_frame(void)
{
	rank_update();
	check_collisions();
	spawn_stage_objects();
	run_list_1_objects();
	run_enemies();
	run_child_objects();
	run_stage_event();
	player_run_all();
	players_update_second_sprites();
	stage_scroll();
	update_players();
	game_phase_check();
}

/* Sets the stage's and both tile layers' scroll x (and their last frame's copies) and clears the layers'
   x offsets */
void set_scroll_x(uint16_t scroll_x)
{
	game.layer_a_scroll_x = scroll_x;
	game.layer_b_scroll_x = scroll_x;
	game.layer_a_last_scroll_x = scroll_x;
	game.layer_b_last_scroll_x = scroll_x;
	game.camera_x = scroll_x;
	game.last_stage_scroll_x = scroll_x;
	game.layer_a_offset_x = 0;
	game.layer_b_offset_x = 0;
}

/* Sets the stage's and both tile layers' scroll y (and their last frame's copies) and clears the layers'
   y offsets */
void set_scroll_y(uint16_t scroll_y)
{
	game.layer_a_scroll_y = scroll_y;
	game.layer_b_scroll_y = scroll_y;
	game.layer_a_last_scroll_y = scroll_y;
	game.layer_b_last_scroll_y = scroll_y;
	game.camera_y = scroll_y;
	game.last_stage_scroll_y = scroll_y;
	game.layer_a_offset_y = 0;
	game.layer_b_offset_y = 0;
}

/* Marks the stage over for the players' objects, clears the enemies and moves to the next phase */
void stage_over(void)
{
	game.players_stop_request = 1;
	clear_enemy_objects();
	game.step_phase++;
	update_players();
}

/* A frame of the players leaving the stage. True when they are all out: the stage's players are noted
   again and the next phase starts. */
bool stage_players_exit(void)
{
	game.scene_running = 1;
	run_list_1_objects();
	run_child_objects();
	player_run_all();
	update_players();
	if (!game.players_all_idle)
		return scene_routine_nothing();
	game.players_present = game.players_playing;
	game.step_phase++;
	return true;
}

/* Does nothing and returns not done: the story scenes' routine, and the players not all out yet */
bool scene_routine_nothing(void)
{
	return false;
}

/* Sets scene from step_scenes by game_step. */
void set_step_scene(void)
{
	game.scene = step_scenes[game.game_step];
}

/* Plays the music of the scene's current part (stage_part) */
void play_stage_music(void)
{
	play_scene_music(stage_music_lists);
}

/* Plays the scene's music again after a continue, from its own table */
void resume_stage_music(void)
{
	play_scene_music(resumed_stage_music_lists);
}

/* Sends the sound commands of the scene's music part from the given table (two in scene 6), unless
   boss_beaten */
void play_scene_music(const uint16_t **music_by_scene)
{
	if (game.boss_beaten)
		return;
	uint8_t part_offset = game.stage_part * 2;
	if (game.scene == SCENE_STAGE_5)
		part_offset <<= 1;
	const uint16_t *music_at = music_by_scene[game.scene] + part_offset / 2;
	queue_sound_unless_attract(*music_at);
	if (game.scene == SCENE_STAGE_5)
		queue_sound_unless_attract(music_at[1]);
}
