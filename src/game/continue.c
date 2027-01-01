/**
 *    Name:        game/continue.c
 *    Description: the continue
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    01-01-2027
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (Konami, 1991), decompiled into C by tools/decompile.py with the names of
 *    symbols.txt.
 */
#include "game.h"

/* The game's continue phase: the objects frozen, the players' handling and the continue screen */
void game_continue_phase(void)
{
	game.objects_frozen = true;
	update_players();
	game_phase_check();
}

/* By mode_phase: while the stages play, the check that someone still plays; in the continue phase, the
   continue screen */
void game_phase_check(void)
{
	switch (game.mode_phase)
	{
	case GAME_START_PHASE:
	case GAME_OVER_PHASE:
	case NAME_ENTRY_PHASE:
		game_phase_check_none();
		return;
	case GAME_RUN_STEP:
		check_players_out();
		return;
	case GAME_CONTINUE_PHASE:
		continue_screen();
		return;
	case GAME_CHOOSING_PHASE:
		check_seat_choosing();
		return;
	}
	unreachable();
}

/* Nothing to check in this phase */
void game_phase_check_none(void)
{
}

/* When no player is playing any more: the continue's music, the stall object freed, the objects frozen
   and the game's continue phase */
void check_players_out(void)
{
	if (game.play_statuses[0] == PLAY_STATUS_PLAYING || game.play_statuses[1] == PLAY_STATUS_PLAYING || game.play_statuses[2] == PLAY_STATUS_PLAYING || game.play_statuses[3] == PLAY_STATUS_PLAYING)
		return;
	if (!game_rules.later_fixes)
		queue_sound_always(SOUND_STOP);
	queue_sound_always(SONG_CONTINUE);
	if (game.hurry_up_out)
	{
		game.hurry_up_out = false;
		game.hurry_up_object->flags = OBJECT_FREE;
	}
	game.hurry_up_frames = 0;
	game.objects_frozen = true;
	game.mode_phase = GAME_CONTINUE_PHASE;
}

/* The continue screen's count is over: the players who still waited are out, and the game over begins with
   its sounds and its song. */
static void continue_time_over(void)
{
	struct player_values *player_vars = &game.player_variables[0];

	for (uint8_t player_number = 0; player_number < 4; player_number++)
	{
		if (player_vars->state == PLAYER_CONTINUE_COUNTDOWN)
		{
			const struct player *player_record = player_records[player_number];
			struct player_counters *countdown = player_countdown_of(player_record);

			countdown->seconds = 0;
			countdown->frames = 0;
			*player_credit_given_of(player_record) = 0;
			player_vars->state = PLAYER_GAME_OVER;
		}
		player_vars = player_vars + 1;
	}
	queue_sound_always(SOUND_STOP);
	queue_sound_always(SOUND_CONTINUE_OVER);
	queue_sound_always(SONG_GAME_OVER);
	game.continue_seconds = 0;
	game.continue_player = 0;
	game.mode_phase = GAME_OVER_PHASE;
	game.game_step = 0;
}

/* No waiting player's own count is longer than the screen's. */
static void continue_shorten_countdowns(void)
{
	struct player_values *player_vars = &game.player_variables[0];

	for (uint8_t player_number = 0; player_number < 4; player_number++)
	{
		if (player_vars->state == PLAYER_CONTINUE_COUNTDOWN)
		{
			struct player_counters *countdown = player_countdown_of(player_records[player_number]);
			uint8_t seconds = game.continue_seconds;

			if (seconds <= countdown->seconds)
			{
				countdown->seconds = seconds;
				countdown->frames = 0;
			}
		}
		player_vars = player_vars + 1;
	}
}

/* A frame of the continue screen: CONTINUE and its count, a second each 60 frames or each press of
   attack; a player who joins resumes the game and its music; when the count goes below 0 the waiting
   players are out and the game over phase starts */
void continue_screen(void)
{
	if (game_rules.choose_character && (game.play_statuses[0] != PLAY_STATUS_OUT || game.play_statuses[1] != PLAY_STATUS_OUT))
	{
		continue_end();
		resume_stage_music();
		game.mode_phase = GAME_CHOOSING_PHASE;
		clear_text_layer();
		return;
	}
	if (game.play_statuses[0] == PLAY_STATUS_PLAYING || game.play_statuses[1] == PLAY_STATUS_PLAYING || game.play_statuses[2] == PLAY_STATUS_PLAYING || game.play_statuses[3] == PLAY_STATUS_PLAYING)
	{
		continue_end();
		resume_stage_music();
		game.mode_phase = GAME_RUN_STEP;
		game.objects_frozen = false;
		clear_text_layer();
		return;
	}
	continue_draw();
	if (++game.continue_frames == 60)
	{
		if (game.continue_seconds == 0)
		{
			continue_time_over();
			return;
		}
		game.continue_seconds--;
		game.continue_frames = 0;
	}
	uint8_t pressed = game.player_controls[0].pressed | game.player_controls[1].pressed | game.player_controls[2].pressed | game.player_controls[3].pressed;
	if (game_rules.choose_character)
		pressed = game.seats.inputs[0].pressed | game.seats.inputs[1].pressed;
	if (pressed & BUTTON_ATTACK)
	{
		struct player_counters *countdown = player_countdown_of(player_records[game.continue_player]);

		if (game.continue_seconds == 0)
		{
			continue_time_over();
			return;
		}
		game.continue_frames = 0;
		game.continue_seconds--;
		countdown->seconds = game.continue_seconds;
		continue_shorten_countdowns();
	}
	if (game.continue_seconds != game.continue_seconds_heard)
		queue_sound_always(SOUND_CONTINUE_COUNT);
	game.continue_seconds_heard = game.continue_seconds;
}

/* Once one of the seats plays again the objects move and the stage goes on. */
void check_seat_choosing(void)
{
	if (game.play_statuses[0] != PLAY_STATUS_PLAYING && game.play_statuses[1] != PLAY_STATUS_PLAYING)
		return;
	game.objects_frozen = false;
	game.mode_phase = GAME_RUN_STEP;
}
