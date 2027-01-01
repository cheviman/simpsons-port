/**
 *    Name:        attract/warning.c
 *    Description: the attract's export warning (skipped in this set)
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    01-01-2027
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (Konami, 1991), decompiled into C by tools/decompile.py with the names of
 *    symbols.txt.
 */
#include "game.h"

/* The attract's export warning step, by mode_phase */
void attract_warning(void)
{
	switch (game.mode_phase)
	{
	case WARNING_SKIP:
		if (game_rules.four_demos)
			warning_start();
		else
			attract_restart();
		return;
	case WARNING_FIRST_PAGE:
		warning_first_page();
		return;
	case WARNING_SECOND_PAGE:
		warning_second_page();
		return;
	case WARNING_END:
		warning_end();
		return;
	}
}

/* Unused: would start the export warning, with its palettes and the tile layers' clear */
void warning_start(void)
{
	request_palette_sets(0xF, 7);
	queue_job(0, 0);
	game.mode_phase++;
}

/* Never reached: prints WARNING and the first page of the export warning once the layers are clear */
void warning_first_page(void)
{
	if (game.layer_clear_pending)
		return;
	print_game_text(0, 0);
	print_game_text(0x80, 13);
	print_game_text(0, 14);
	request_background_colour(0x6D6B);
	game.attract_timer = 0;
	game.mode_phase++;
}

/* Never reached: after attract_timer's frames, the export warning's second page in place of the first */
void warning_second_page(void)
{
	if (--game.attract_timer != 0)
		return;
	print_game_text(0, 0x8E);
	print_game_text(0, 15);
	game.mode_phase++;
}

/* Never reached: after attract_timer's frames, the warning ends and the attract starts over */
void warning_end(void)
{
	if (--game.attract_timer != 0)
		return;
	attract_restart();
}

/* Starts the attract over from its first step, the characters' profiles */
void attract_restart(void)
{
	request_background_colour(0);
	game.mode_step++;
	game.mode_phase = ATTRACT_CLEAR_SCREEN;
	game.game_step = ATTRACT_OPENING;
	game.step_phase = 0;
	game.step_subphase = 0;
	game.step_countdown = 0;
	game.mode_step = ATTRACT_OPENING_SCENE;
}
