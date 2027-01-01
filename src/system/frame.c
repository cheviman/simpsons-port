/**
 *    Name:        system/frame.c
 *    Description: the game's own code of each frame (the inputs, the coin counters, the scrolls, the jobs) and what follows the screen's taking the sprites
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    01-01-2027
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (Konami, 1991), decompiled into C by tools/decompile.py with the names of
 *    symbols.txt.
 */
#include "game.h"

/* Pulses the cabinet's coin counters, once for each coin still to count. */
static void pulse_coin_counters(void)
{
	if (game.coin_slots[0].counter_time == 0)
	{
		if (game.coin_slots[0].counter_pulses != 0)
		{
			game.coin_slots[0].counter_pulses--;
			game.cabinet_outputs |= 1;
			set_cabinet_outputs(game.cabinet_outputs);
			game.coin_slots[0].counter_time = 8;
		}
	}
	else if (--game.coin_slots[0].counter_time != 4)
	{
		game.cabinet_outputs &= ~1;
		set_cabinet_outputs(game.cabinet_outputs);
	}
	if (!game_settings.separate_coin_slots)
	{
		if (game.coin_slots[1].counter_time == 0)
		{
			if (game.coin_slots[1].counter_pulses != 0)
			{
				game.coin_slots[1].counter_pulses--;
				game.cabinet_outputs |= 2;
				set_cabinet_outputs(game.cabinet_outputs);
				game.coin_slots[1].counter_time = 8;
			}
		}
		else if (--game.coin_slots[1].counter_time != 4)
		{
			game.cabinet_outputs &= ~2;
			set_cabinet_outputs(game.cabinet_outputs);
		}
	}
}

/* Adds the coins that went in to the credits of their slots. */
static void take_coins(void)
{
	if (coin_inserted(1))
		add_coin(&game.coin_slots[0]);
	if (coin_inserted(2))
		add_coin(&game.coin_slots[1]);
	if (game_rules.choose_character)
	{
		take_service_credit();
		return;
	}
	if (game_settings.separate_coin_slots)
	{
		if (coin_inserted(4))
			add_coin(&game.coin_slots[2]);
		if (coin_inserted(8))
			add_coin(&game.coin_slots[3]);
	}
}

/* Plays one of the sounds the queue holds. */
static void send_queued_sound(void)
{
	struct queued_sound *queue_place = game.sound_queue_read;

	if (queue_place != game.sound_queue_write)
	{
		queue_place = queue_place + 1;
		play_sound(game.sound_queue_read->command);
		if (queue_place == game.sound_queue + 30)
			queue_place = &game.sound_queue[0];
		game.sound_queue_read = queue_place;
	}
}

/* Keeps the scrolls and the camera's place, for the next frame to see what they moved. */
static void keep_last_scrolls(void)
{
	game.layer_a_last_scroll_x = game.layer_a_scroll_x;
	game.layer_a_last_scroll_y = game.layer_a_scroll_y;
	game.layer_b_last_scroll_x = game.layer_b_scroll_x;
	game.layer_b_last_scroll_y = game.layer_b_scroll_y;
	game.last_stage_scroll_x = game.camera_x;
	game.last_stage_scroll_y = game.camera_y;
}

/* The game's own code of each frame: counts the coins and pulses the coin counters, enters the test mode
   when its switch is pressed, plays one queued sound, then runs the palette jobs, reads the
   controls, sets the tile layers' scrolls, runs the routine of the game's state (test mode, attract or
   game) and updates the sprites the screen will take. A frame that comes with the last one's code
   unfinished only does the first part. */
void run_frame(void)
{
	game.coins_inserted = 0;
	game.coin_inputs_before = game.coin_inputs_last;
	game.coin_inputs_last = game.coin_inputs;
	game.coin_inputs = ~coin_switches();
	if (game_rules.choose_character)
		game.players_joined = (~player_switches(0) & BUTTON_START) >> 1 | (~player_switches(1) & BUTTON_START);
	if (game.game_mode != MODE_TEST)
	{
		pulse_coin_counters();
		take_coins();
		if (test_switch_held())
		{
			request_background_colour(0);
			game.in_attract = false;
			game.game_mode = MODE_TEST;
			game.mode_step = 0;
			game.mode_phase = 0;
			game.game_step = 0;
		}
	}
	send_queued_sound();
	game.frame_count++;
	run_palette_jobs();
	if (game_rules.choose_character)
	{
		read_seat_controls(0);
		read_seat_controls(1);
	}
	else
	{
		read_controls(0);
		read_controls(1);
		read_controls(2);
		read_controls(3);
	}
	scroll_layer_a(game.layer_a_scroll_x - 90, game.layer_a_scroll_y - 16);
	scroll_layer_b(game.layer_b_scroll_x - 90, game.layer_b_scroll_y - 16);
	keep_last_scrolls();
	game.sprites_pending = true;
	switch (game.game_mode)
	{
	case MODE_TEST:
		test_mode();
		break;
	case MODE_ATTRACT:
		attract();
		break;
	case MODE_GAME:
		game_mode_frame();
		break;
	}
	draw_scrolled_layer_edges();
	update_sprites();
}

/* The test mode's routine at each frame: starts it first, then runs it, by mode_step. */
void test_mode(void)
{
	switch (game.mode_step)
	{
	case TEST_MODE_START:
		test_mode_start();
		return;
	case TEST_MODE_RUN:
		if (game_rules.choose_character)
		{
			/* (the two seats have Marge's and Homer's controls) */
			game.seats.characters[0] = 0;
			game.seats.characters[1] = 1;
		}
		test_run_page();
		return;
	}
}

/* Starts the test mode: clears the tile layers, the scores, the game's variables and the test mode's
   own. */
void test_mode_start(void)
{
	clear_tile_layers();
	reset_for_game();
	clear_test_mode_variables();
	game.test_page = 22;
	game.mode_step++;
}

/* Once the screen has taken the frame's sprites: clears sprites_pending, which lets the next frame's be
   written. */
void sprites_taken(void)
{
	game.sprites_pending = false;
}
