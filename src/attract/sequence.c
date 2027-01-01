/**
 *    Name:        attract/sequence.c
 *    Description: the attract mode: its scenes until a credit starts the game
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    01-01-2027
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (Konami, 1991), decompiled into C by tools/decompile.py with the names of
 *    symbols.txt.
 */
#include "game.h"

/* Runs the scene the attract is at; a coin put in skips to the title it has for coins. */
static void attract_run_scene(void)
{
	bool credit_waits = game_rules.choose_character && !game_settings.separate_coin_slots && game.credits != 0;

	if (game.coins_inserted != 0 || credit_waits && attract_scene() != ATTRACT_COIN_TITLE)
	{
		game.mode_step++;
		game_mode_start_over();
		game.mode_step = attract_step_of(ATTRACT_COIN_TITLE);
	}
	switch (attract_scene())
	{
	case ATTRACT_OPENING_SCENE:
		attract_opening_scene();
		break;
	case ATTRACT_DEMO:
		attract_demo();
		break;
	case ATTRACT_TITLE:
		attract_title();
		break;
	case ATTRACT_HIGH_SCORES:
		attract_high_scores();
		break;
	case ATTRACT_WARNING:
		attract_warning();
		break;
	case ATTRACT_COIN_TITLE:
		attract_coin_title();
		break;
	}
}

/* Leaves the attract for the game (state 2), with no player in it yet. */
static void attract_start_game(void)
{
	game.player_variables[0].lives = 0;
	game.player_variables[1].lives = 0;
	game.player_variables[2].lives = 0;
	game.player_variables[3].lives = 0;
	game.player_variables[0].state = 0;
	game.player_variables[1].state = 0;
	game.player_variables[2].state = 0;
	game.player_variables[3].state = 0;
	game.in_attract = false;
	game.players_playing = 0;
	game.game_mode++;
	game.mode_step = 0;
	game_mode_start_over();
	game.game_mode = MODE_GAME;
	game.attract_timer = 0;
	game.page_wait = 0;
	game.step_wait = 0;
	game.scene_timer = 0;
	game.step_timer = 0;
}

/* The attract, at each frame: with no credits runs its scene (a coin skips to the title it has for
   coins), with credits starts the game. */
void CONSOLE_ORIGINAL(attract)(void)
{
	game.in_attract = true;
	game.gauges_shown = false;
	if (game_rules.choose_character)
	{
		attract_seats();
		return;
	}
	uint16_t credit_count;
	if (game_settings.separate_coin_slots)
	{
		credit_count = game.coin_slots[0].own_credits;
		if (credit_count == 0)
			credit_count = game.coin_slots[1].own_credits;
		if (credit_count == 0)
			credit_count = game.coin_slots[2].own_credits;
		if (credit_count == 0)
			credit_count = game.coin_slots[3].own_credits;
		if (credit_count == 0)
		{
			attract_run_scene();
			return;
		}
	}
	else
	{
		credit_count = game.credits;
		if (credit_count == 0)
		{
			attract_run_scene();
			return;
		}
		game.players_joined = 0;
	}
	game.players_joined = credit_count >> 8;
	attract_start_game();
}

/* The attract's first scene by its step: the screens cleared, then the opening run step by step, then
   the next scene. */
void attract_opening_scene(void)
{
	switch (game.mode_phase)
	{
	case ATTRACT_CLEAR_SCREEN:
		attract_clear_screen();
		return;
	case ATTRACT_WAIT_CLEAR:
		attract_wait_clear();
		return;
	case ATTRACT_OPENING_RUN:
		attract_opening_run();
		return;
	case ATTRACT_NEXT_SCENE:
		attract_next_scene();
		return;
	}
}

/* Queues the clearing of the three layers and scrolls both layers 16 pixels back. */
void attract_clear_screen(void)
{
	queue_job(0, 0);
	game.layer_a_scroll_x = -16;
	game.layer_b_scroll_x = -16;
	game.mode_phase++;
}

/* Waits until the screen is cleared, then sets the tile banks for the map's scene 0, area 0. */
void attract_wait_clear(void)
{
	if (game.layer_clear_pending)
		return;
	game.map_scene = MAP_ATTRACT;
	game.map_area = 0;
	set_area_tile_banks();
	game.mode_phase++;
}

/* Runs the attract's opening for its current game step. */
void attract_opening_run(void)
{
	switch (game.game_step)
	{
	case ATTRACT_OPENING:
		attract_opening();
		return;
	case ATTRACT_OPENING_END:
		attract_opening_end();
		return;
	case ATTRACT_BART:
		attract_bart();
		return;
	case ATTRACT_HOMER:
		attract_homer();
		return;
	case ATTRACT_LISA:
		attract_lisa();
		return;
	case ATTRACT_MARGE:
		attract_marge();
		return;
	case ATTRACT_LEAP:
		attract_leap();
		return;
	case ATTRACT_LAST_SCREEN:
		attract_last_screen();
		return;
	}
}

/* Puts the layers back at 0, silences the sound and goes on to the attract's next scene. */
void attract_next_scene(void)
{
	game.layer_a_scroll_x = 0;
	game.layer_b_scroll_x = 0;
	queue_sound(SOUND_STOP);
	game.mode_step++;
	game.mode_phase = DEMO_START;
	game.game_step = 0;
	game.step_phase = 0;
	game.step_subphase = 0;
	game.step_countdown = 0;
}

/* The attract's scene 2 by its step: the title screen with the copyright, then the Life in Hell
   characters' credits. */
void attract_title(void)
{
	switch (game.mode_phase)
	{
	case ATTRACT_TITLE_CLEAR:
		attract_title_clear();
		return;
	case ATTRACT_TITLE_WAIT:
		attract_title_wait();
		return;
	case TITLE_SHOW_NOTICES:
		title_show_notices();
		return;
	case TITLE_END:
		title_end();
		return;
	}
}

/* Silences the sound, clears the objects and queues the clearing of the layers. */
void attract_title_clear(void)
{
	queue_sound(SOUND_STOP);
	clear_objects();
	queue_job(0, 0);
	game.mode_phase++;
}

/* Waits until the screen is cleared, then draws the title. */
void attract_title_wait(void)
{
	if (game.layer_clear_pending)
		return;
	attract_title_draw();
}

/* Draws the first area of the scene's map on both layers, a screen wide, with the screen blank. */
void draw_map_screen(void)
{
	game.map_area = 0;
	set_area_tile_banks();
	blank_screen();
	draw_layer_columns(0, 38);
	draw_layer_columns(1, 38);
}

/* Draws the title screen: both layers' picture, the title object, the logo's tiles, MATT GROENING and
   the copyright, and darkens some of their colours over 64 frames. */
void attract_title_draw(void)
{
	set_scroll_x(16);
	set_scroll_y(0);
	request_background_colour(0x7A53);
	request_palette_sets(0xF, 7);
	game.map_scene = MAP_ATTRACT;
	draw_map_screen();
	game.layer_a_scroll_y = 32;
	game.layer_b_scroll_y = 32;
	show_screen();
	game.objects[14].flags = OBJECT_SHOWN;
	game.objects[14].animation_flags = ANIMATION_DRAW_NOW;
	game.objects[14].kind = KIND_SCREEN_PIECES;
	game.objects[14].animation = ANIMATION_RESTART | 31;
	game.objects[14].x = 208;
	game.objects[14].y = 296;
	print_game_text(0, 0);
	print_game_text(0, 5);
	print_game_text(0, 2);
	print_game_text(1, 3);
	print_game_text(0x73, 4);
	request_palette_fade(PALETTE_REQUEST_DARKEN, 0x16, 0x40);
	game.attract_timer = 0;
	game.mode_phase++;
}

/* Leaves the attract for the game, with one of the seats choosing its character and its cursor on one. */
static void attract_start_seat(uint8_t seat, uint8_t character)
{
	game.seats.characters[0] = NO_CHARACTER;
	game.seats.characters[1] = NO_CHARACTER;
	game.seats.characters[seat] = character;
	game.seats.characters_taken = 1 << character;
	game.seats.of_characters[character] = seat;
	game.seats.playing = 0;
	attract_start_game();
	game.player_variables[seat].state = PLAYER_CHOOSING;
}

/* The attract of the two seats' game: a start button takes a credit and starts the game, the first seat's from Marge and the
   second's from Lisa (with separate coin slots, a slot's credit does); with a credit and no start, the title asks for it. */
void attract_seats(void)
{
	if (game_settings.separate_coin_slots)
	{
		if (game.coin_slots[0].own_credits != 0)
			attract_start_seat(0, 0);
		else if (game.coin_slots[1].own_credits != 0)
			attract_start_seat(1, 3);
		else
			attract_run_scene();
		return;
	}
	if (game.credits != 0 && (game.players_joined & 0x40))
	{
		game.credits--;
		attract_start_seat(0, 0);
	}
	else if (game.credits != 0 && (game.players_joined & 0x80))
	{
		game.credits--;
		attract_start_seat(1, 3);
	}
	else
		attract_run_scene();
}

/* The attract's scene by its step: with the demos one after the other (game_rules.four_demos), those after them are 3 steps
   further. */
uint8_t attract_scene(void)
{
	if (!game_rules.four_demos || game.mode_step <= ATTRACT_DEMO)
		return game.mode_step;
	return game.mode_step <= ATTRACT_DEMO + 3 ? ATTRACT_DEMO : game.mode_step - 3;
}

/* The attract's step that shows a scene: with four demos, the ones after the demo come three steps later. */
uint8_t attract_step_of(uint8_t scene)
{
	return game_rules.four_demos && scene > ATTRACT_DEMO ? scene + 3 : scene;
}

/* The demo that plays: the next of the three each time round, or one by step (of the four there are for two seats). */
uint8_t demo_to_play(void)
{
	if (!game_rules.four_demos)
		return game.demo_number;
	return (game.mode_step - ATTRACT_DEMO) % (game_rules.choose_character ? 4 : 3);
}
