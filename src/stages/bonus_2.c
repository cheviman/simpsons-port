/**
 *    Name:        stages/bonus_2.c
 *    Description: bonus stage 2
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    01-01-2027
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (Konami, 1991), decompiled into C by tools/decompile.py with the names of
 *    symbols.txt.
 */
#include "game.h"

/* Step 12, bonus stage 2, by step_phase, the gauges hidden */
void step_bonus_2(void)
{
	game.gauges_shown = false;
	switch (game.step_phase)
	{
	case BONUS_2_SETUP:
		bonus_2_setup();
		return;
	case BONUS_2_DRAW:
		bonus_2_draw();
		return;
	case BONUS_2_INTRO_PHASE:
		bonus_2_intro_phase();
		return;
	case BONUS_2_RUN:
		bonus_2_run();
		return;
	case BONUS_2_WAIT:
		bonus_2_wait();
		return;
	case BONUS_2_END_PHASE:
		bonus_2_end_phase();
		return;
	}
}

/* Bonus stage 2's setup: the sprites, the scene's variables, the palettes, the scroll and the step's
   scene, the tile layers' clear queued */
void bonus_2_setup(void)
{
	scroll_layer_a_by_lines(false);
	bonus_clear_for_setup();
	set_step_scene();
	game.step_phase++;
}

/* Once the layers are clear: draws bonus stage 2's scene on both layers and sets scene_timer to 384
   frames. */
void bonus_2_draw(void)
{
	if (game.layer_clear_pending)
		return;
	game.map_scene = MAP_BONUS_2;
	draw_map_screen();
	game.layer_a_scroll_y = -208;
	game.scene_timer = 384;
	game.seats.seconds_to_choose = 0;
	game.step_phase++;
}

/* A frame of bonus stage 2's instructions; when scene_timer runs out or a button skips them, the objects
   are cleared and the bonus stage's playing area is drawn. */
void bonus_2_intro_phase(void)
{
	if (!check_skip(208))
	{
		show_screen();
		if (--game.scene_timer != 0)
		{
			bonus_2_intro();
			update_players();
			return;
		}
	}
	bonus_draw_playing_area();
	queue_sound_always(SOUND_STOP);
	game.step_phase++;
}

/* A frame of bonus stage 2's game. */
void bonus_2_run(void)
{
	bonus_2_contest();
	update_players();
}

/* Waits after bonus stage 2's game, then notes players_present: 64 frames, or, when a button skipped the instructions, as many as there are
   from what was left of their time to the next 64 of each 256. */
void bonus_2_wait(void)
{
	if ((++game.scene_timer & 0xFF) == 64)
	{
		game.players_present = game.players_playing;
		game.scene_timer = 0;
		game.step_phase++;
	}
}

/* Bonus stage 2's end scene, which a button skips after 192 frames; then goes to the next game step. */
void bonus_2_end_phase(void)
{
	if (check_skip(192))
	{
		game.game_step++;
		game.step_phase = STAGE_7_SETUP;
		game.step_subphase = 0;
		game.step_countdown = 0;
	}
	else
	{
		game.scene_running = 1;
		post_bonus_2_scene();
		if (!game.scene_running)
		{
			game.game_step++;
			game.step_phase = STAGE_7_SETUP;
			game.step_subphase = 0;
			game.step_countdown = 0;
		}
	}
}
