/**
 *    Name:        attract/title.c
 *    Description: the attract's title screen (its end) and the title shown after a coin
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    01-01-2027
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (Konami, 1991), decompiled into C by tools/decompile.py with the names of
 *    symbols.txt.
 */
#include "game.h"

/* The title's second phase: the layers keep sliding; when attract_timer runs out the copyright gives way
   to the Binky and Bongo notices */
void title_show_notices(void)
{
	title_scroll_layers();
	if (--game.attract_timer != 0)
		return;
	print_game_text(0, 0x82);
	print_game_text(0, 16);
	print_game_text(0, 17);
	game.mode_phase++;
}

/* The title's last phase: when attract_timer runs out again, the scroll, the objects and the background
   colour are reset and the attract moves to its next step */
void title_end(void)
{
	title_scroll_layers();
	if (--game.attract_timer != 0)
		return;
	game.layer_a_scroll_y = 0;
	game.layer_b_scroll_y = 0;
	clear_objects();
	request_background_colour(0);
	game.mode_step++;
	game.mode_phase = HIGH_SCORES_START;
	game.game_step = 0;
	game.step_phase = 0;
	game.step_subphase = 0;
	game.step_countdown = 0;
}

/* Slides the two tile layers so much of a pixel (of 256) a frame, layer A one way and layer B the other. */
void scroll_layers_apart(uint32_t step)
{
	uint32_t moved_layer_a_x = PIXELS(game.layer_a_scroll_x) + game.layer_a_scroll_x_fraction - step;

	game.layer_a_scroll_x = moved_layer_a_x >> 8;
	game.layer_a_scroll_x_fraction = moved_layer_a_x;
	uint32_t moved_layer_b_x = PIXELS(game.layer_b_scroll_x) + game.layer_b_scroll_x_fraction + step;
	game.layer_b_scroll_x = moved_layer_b_x >> 8;
	game.layer_b_scroll_x_fraction = moved_layer_b_x;
}

/* Slides the title's two tile layers a quarter of a pixel a frame, layer A one way and layer B the other */
void title_scroll_layers(void)
{
	scroll_layers_apart(PIXELS(1) / 4);
}

/* The attract's step after a coin that gave no credit yet: the title with INSERT COIN, by mode_phase */
void attract_coin_title(void)
{
	switch (game.mode_phase)
	{
	case COIN_TITLE_START:
		coin_title_start();
		return;
	case COIN_TITLE_DRAW:
		coin_title_draw();
		return;
	case COIN_TITLE_BLINK:
		coin_title_blink();
		return;
	}
}

/* Queues the tile layers' clear for the title after a coin */
void coin_title_start(void)
{
	if (!game_rules.choose_character || !game.layer_clear_pending)
		queue_job(0, 0);
	game.mode_phase++;
}

/* Once the layers are clear, clears the scores, the sound and the objects and draws the title with its
   two halves apart */
void coin_title_draw(void)
{
	if (game.layer_clear_pending)
		return;
	reset_for_game();
	scroll_layer_a_by_lines(false);
	queue_sound(SOUND_STOP);
	clear_objects();
	attract_title_draw();
	if (game_rules.choose_character)
		coin_title_show_credits();
	game.layer_a_scroll_x = -128;
	game.layer_b_scroll_x = 128;
}

/* Makes INSERT COIN blink: printed or erased every 32 frames by frame_count */
void coin_title_blink(void)
{
	uint8_t erase = 0;

	if (game.frame_count & 0x20)
		erase = 0x80;
	if (game_rules.choose_character && game.credits != 0)
		erase++;
	print_game_text(0x80, erase + 18);
}

/* Writes CREDIT and how many there are under the title, unless each seat has its own coin slot. */
void coin_title_show_credits(void)
{
	if (game_settings.separate_coin_slots)
		return;
	print_game_text(0, 20);
	print_two_digits(22, 29, gauges_at_most_99(game.credits > 0xFF ? 0xFF : game.credits));
}
