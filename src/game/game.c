/**
 *    Name:        game/game.c
 *    Description: the game mode's frame and its first phase
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    01-01-2027
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (Konami, 1991), decompiled into C by tools/decompile.py with the names of
 *    symbols.txt.
 */
#include "game.h"

/* The game mode's frame: the random number, the gauges shown, the players counted, the game's phase by
   mode_phase, the points of the beaten enemies; in_attract cleared */
void CONSOLE_ORIGINAL(game_mode_frame)(void)
{
	next_random();
	game.gauges_shown = true;
	gauges_count_delays();
	if (game_rules.choose_character)
		find_seats_of_characters();
	count_players_in_game();
	switch (game.mode_phase)
	{
	case GAME_START_PHASE:
		game_start_phase();
		break;
	case GAME_RUN_STEP:
		game_run_step();
		break;
	case GAME_CONTINUE_PHASE:
	case GAME_CHOOSING_PHASE:
		game_continue_phase();
		break;
	case GAME_OVER_PHASE:
		game_over_phase();
		break;
	case NAME_ENTRY_PHASE:
		name_entry_phase();
		break;
	}
	award_enemy_points();
	game.in_attract = false;
}

/* The game's first phase, by game_step: the screen cleared, then the palettes */
void game_start_phase(void)
{
	game.gauges_shown = false;
	switch (game.game_step)
	{
	case GAME_START_CLEAR:
		game_start_clear();
		return;
	case GAME_START_PALETTES:
		game_start_palettes();
		return;
	}
}

/* Clears the sprites, the scores and the sound and queues the tile layers' clear as a game starts */
void game_start_clear(void)
{
	if (game.layer_clear_pending)
		return;
	scroll_layer_a_by_lines(false);
	queue_job(0, 0);
	clear_sprites();
	reset_for_game();
	queue_sound_always(SOUND_STOP);
	game.game_step++;
}

/* Once the layers are clear, sets the background colour and the palettes and moves the game on to its
   steps, from the portraits */
void game_start_palettes(void)
{
	if (game.layer_clear_pending)
		return;
	request_background_colour(0);
	request_palette_sets(0xF, 0);
	game.mode_phase++;
	game.game_step = STEP_PORTRAITS;
	game.step_phase = 0;
	game.step_subphase = 0;
	game.step_countdown = 0;
}

/* Runs the game's step, by game_step: the portraits, the stories, the stages, the bonus stages and the
   ending */
void game_run_step(void)
{
	switch (game.game_step)
	{
	case STEP_PORTRAITS:
		step_portraits();
		return;
	case STEP_STORY_1:
		step_story_1();
		return;
	case STEP_STAGE_1:
		step_stage_1();
		return;
	case STEP_BONUS_1:
		step_bonus_1();
		return;
	case STEP_STAGE_2:
		step_stage_2();
		return;
	case STEP_STORY_2:
		step_story_2();
		return;
	case STEP_STAGE_3_FOREST:
		step_stage_3_forest();
		return;
	case STEP_STAGE_3_CEMETERY:
		step_stage_3_cemetery();
		return;
	case STEP_STAGE_4:
		step_stage_4();
		return;
	case STEP_STAGE_5:
		step_stage_5();
		return;
	case STEP_STORY_3:
		step_story_3();
		return;
	case STEP_STAGE_6:
		step_stage_6();
		return;
	case STEP_BONUS_2:
		step_bonus_2();
		return;
	case STEP_STAGE_7:
		step_stage_7();
		return;
	case STEP_STORY_4:
		step_story_4();
		return;
	case STEP_STAGE_8:
		step_stage_8();
		return;
	case STEP_ENDING:
		step_ending();
		return;
	}
	unreachable();
}

/* Puts the steps of the game's mode back to the first. */
void game_mode_start_over(void)
{
	game.mode_phase = 0;
	game.game_step = 0;
	game.step_phase = 0;
	game.step_subphase = 0;
	game.step_countdown = 0;
}

/* The game's end: back to the attract, or a new game from the first story for the players who joined
   meanwhile */
void end_game(void)
{
	game.mode_step = ATTRACT_OPENING_SCENE;
	game_mode_start_over();
	uint8_t players_going_on = 0;
	uint8_t *status = game.play_statuses;
	struct player_values *values = &game.player_variables[0];
	for (uint8_t players_left = 4; players_left != 0; players_left--)
	{
		if (*status == PLAY_STATUS_PLAYING)
		{
			if (game_rules.choose_character)
				game.player_variables[game.seats.characters[4 - players_left]].kept_life = 40;
			else
				values->kept_life = 40;
			players_going_on++;
		}
		status = status + 1;
		values = values + 1;
	}
	if (players_going_on != 0)
	{
		reset_for_game();
		request_palette_sets(0xF, 0);
		game.game_mode = MODE_GAME;
		game.mode_phase = GAME_RUN_STEP;
		game.game_step = 1;
		return;
	}
	reset_for_play();
	game.game_mode = MODE_ATTRACT;
	game.page_wait = 0;
	game.step_wait = 0;
	game.scene_timer = 0;
	game.player_variables[0].state = 0;
	game.player_variables[1].state = 0;
	game.player_variables[2].state = 0;
	game.player_variables[3].state = 0;
}
