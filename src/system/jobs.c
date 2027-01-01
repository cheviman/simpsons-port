/**
 *    Name:        system/jobs.c
 *    Description: the queues: the main loop's jobs and the sound commands, and the jobs themselves
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    01-01-2027
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (Konami, 1991), decompiled into C by tools/decompile.py with the names of
 *    symbols.txt.
 */
#include "game.h"

/* Puts the job and argument given in the main loop's queue (a screen clear, JOB_CLEAR_SCREEN, is counted
   until done). */
void queue_job(uint8_t job, uint8_t argument)
{
	if (job == 0)
		game.layer_clear_pending++;
	struct queued_job *job_slot_place = game.job_queue_write;
	struct queued_job *queue_place = job_slot_place + 1;
	job_slot_place->kind = job;
	job_slot_place->argument = argument;
	if (queue_place == game.job_queue + 30)
		queue_place = &game.job_queue[0];
	game.job_queue_write = queue_place;
}

/* Queues the sound command given, unless it is SOUND_NONE or the attract runs with its sound off. */
void queue_sound(uint16_t command)
{
	if (command == SOUND_NONE || (game.in_attract && !game_settings.attract_sound))
		return;
	queue_sound_always(command);
}

/* Queues the sound command given, unless it is SOUND_NONE or the attract runs. */
void queue_sound_unless_attract(uint16_t command)
{
	if (command == SOUND_NONE || game.in_attract)
		return;
	queue_sound_always(command);
}

/* Queues the sound command given unless it is SOUND_NONE. */
void queue_sound_always(uint16_t command)
{
	if (command == SOUND_NONE)
		return;
	struct queued_sound *sound_slot_place = game.sound_queue_write;
	struct queued_sound *queue_place = sound_slot_place + 1;
	sound_slot_place->command = command;
	if (queue_place == game.sound_queue + 30)
		queue_place = &game.sound_queue[0];
	game.sound_queue_write = queue_place;
}

/* Job 0: clears the tile layers its argument names (0 all, 1 the text layer, 2 layer A, 3 layer B) and
   marks the clears done. */
void job_clear_screen(uint8_t layers_to_clear)
{
	switch (layers_to_clear)
	{
	case JOB_CLEAR_ALL_LAYERS:
		clear_tile_layers();
		break;
	case JOB_CLEAR_TEXT_LAYER:
		clear_text_layer();
		break;
	case JOB_CLEAR_LAYER_A:
		clear_layer_a();
		break;
	case JOB_CLEAR_LAYER_B:
		clear_layer_b();
		break;
	}
	game.layer_clear_pending = 0;
}

/* The job JOB_PRINT_GAME_TEXT: prints the game's text of the number given in the colour
   JOB_SET_TEXT_COLOUR set. */
void job_print_game_text(uint8_t game_text)
{
	print_game_text(game.text_colour, game_text);
}

/* Job 2: sets the colour job 1 prints in. */
void job_set_text_colour(uint8_t colour)
{
	game.text_colour = colour;
}

/* The job JOB_ADD_MARGE_SCORE: adds score_additions' entry of the number given to Marge's score (player
   1). */
void job_add_marge_score(uint8_t addition)
{
	add_score(&game.player_variables[0].score, addition);
}

/* The job JOB_ADD_HOMER_SCORE: adds score_additions' entry of the number given to Homer's score (player
   2). */
void job_add_homer_score(uint8_t addition)
{
	add_score(&game.player_variables[1].score, addition);
}

/* The job JOB_ADD_BART_SCORE: adds score_additions' entry of the number given to Bart's score (player
   3). */
void job_add_bart_score(uint8_t addition)
{
	add_score(&game.player_variables[2].score, addition);
}

/* The job JOB_ADD_LISA_SCORE: adds score_additions' entry of the number given to Lisa's score (player
   4). */
void job_add_lisa_score(uint8_t addition)
{
	add_score(&game.player_variables[3].score, addition);
}

/* Jobs 7 to 15: nothing. */
void job_none(void)
{
}
