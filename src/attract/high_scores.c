/**
 *    Name:        attract/high_scores.c
 *    Description: the attract's high score table
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    01-01-2027
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (Konami, 1991), decompiled into C by tools/decompile.py with the names of
 *    symbols.txt.
 */
#include "game.h"

/* The attract's high score table: puts its heading, then takes 8 objects' sprites to draw with and sets
   the page's time (192 frames). */
void high_scores_set_up(void)
{
	game.objects[14].flags = OBJECT_SHOWN;
	game.objects[14].animation_flags = ANIMATION_HELD;
	game.objects[14].kind = KIND_STAGE_SCENERY;
	game.objects[14].animation = ANIMATION_RESTART | 31;
	game.objects[14].x = 312;
	game.objects[14].y = 152;
	high_scores_reserve_sprites();
}

/* The attract's high score table: takes 8 objects' sprites to draw the table with and sets the page's
   time (192 frames). */
void high_scores_reserve_sprites(void)
{
	reserve_objects_for_sprites(&game.objects[0], 8);
	game.page_wait = 192;
	game.game_step++;
}

/* When the table's time is up, starts its wavy exit with its sound. */
static void high_scores_start_wave(void)
{
	if (--game.page_wait != 0)
		return;
	scroll_layer_a_by_lines(true);
	game.page_wait = 128;
	queue_sound(SOUND_WAVE_OUT);
	game.game_step++;
}

/* The attract's high score table: shows places 1 to 5; when its time is up, starts the wavy exit with
   its sound. */
void high_scores_show_first(void)
{
	game.objects[14].animation_flags = ANIMATION_HELD;
	high_scores_print_entries(1);
	high_scores_start_wave();
}

/* The attract's high score table: waves the page line by line and wobbles its sprites' width, then
   clears them. */
void high_scores_wave_out(void)
{
	if (--game.page_wait == 0)
	{
		queue_sound(SOUND_STOP);
		scroll_layer_a_by_lines(false);
		clear_sprites();
		game.game_step++;
		return;
	}
	uint16_t row = 0;
	uint8_t wave_lines_left = 0;
	uint8_t table_wave_offset = 13 * game.frame_count;
	do
	{
		uint16_t row_scroll = 13 * table_wave_offset - 0x7001;

		set_line_scroll(row, ((row_scroll & 1) << 8) | (row_scroll >> 8));
		row++;
		table_wave_offset = row_scroll;
		wave_lines_left--;
	} while (wave_lines_left != 0);
	table_wave_offset = 13 * game.frame_count;
	struct sprite_entry *sprite = &game.sprites[0];
	while (sprite_is_on(sprite))
	{
		uint8_t width = 13 * table_wave_offset;

		if (width < (NORMAL_SIZE * 3) / 4)
			width = (NORMAL_SIZE * 3) / 4;
		set_sprite_width(sprite, width);
		sprite = sprite + 1;
	}
}

/* The attract's high score table: shows places 6 to 10; when its time is up, starts the wavy exit. */
void high_scores_show_second(void)
{
	game.objects[14].animation_flags = ANIMATION_HELD;
	high_scores_print_entries(6);
	high_scores_start_wave();
}

/* The attract's high score table: sets the background colour to black, clears layer A and waits 64
   frames. */
void high_scores_clear_background(void)
{
	request_background_colour(0);
	clear_layer_a();
	game.page_wait = 64;
	game.game_step++;
}

/* The attract's high score table: after its wait, clears the objects and goes on to the attract's next
   part. */
void high_scores_end(void)
{
	game.objects[14].animation_flags = ANIMATION_HELD;
	if (--game.page_wait != 0)
		return;
	clear_objects();
	game.mode_phase++;
	game.game_step = 0;
	game.step_phase = 0;
	game.step_subphase = 0;
	game.step_countdown = 0;
}

/* The high score table: prints five entries, numbered from the given place: place, initials, score and
   the player's little animated face. */
void high_scores_print_entries(uint8_t first_place)
{
	struct sprite_entry *sprite = &game.sprites[0];
	struct high_score_record *score_record = &game_high_scores[first_place - 1];
	uint8_t table_place = first_place;

	game.sprite_text_x = 136;
	game.sprite_text_y = 304;
	for (uint8_t table_entries_left = 5; table_entries_left != 0; table_entries_left--)
	{
		uint8_t place_tens = table_place / 10;

		if (place_tens != 0)
			sprite = print_sprite_letter(sprite, place_tens + '0', 0);
		game.sprite_text_x += 16;
		sprite = print_sprite_letter(sprite, table_place % 10 + '0', 0);
		game.sprite_text_x = 184;
		uint8_t *initial_at = score_record->initials;
		for (uint8_t table_characters_left = 3; table_characters_left != 0; table_characters_left--)
		{
			uint8_t letter = *initial_at;

			initial_at = initial_at + 1;
			sprite = print_sprite_letter(sprite, letter, 0);
			game.sprite_text_x += 16;
		}
		game.sprite_text_x = game_rules.score_by_enemy ? 236 : 224;
		uint16_t digit_value = 1000;
		uint8_t table_digit_shown = 0;
		for (uint8_t table_characters_left = 4; table_characters_left != 0; table_characters_left--)
		{
			uint8_t digit = score_record->score / digit_value % 10;

			if (table_digit_shown || table_characters_left == 1 || digit != 0)
			{
				sprite = print_sprite_letter(sprite, digit + '0', 0);
				table_digit_shown++;
			}
			digit_value /= 10;
			game.sprite_text_x += 16;
		}
		if (game_rules.score_by_enemy)
			sprite = print_sprite_hundreds(sprite);
		game.sprite_text_x = game_rules.score_by_enemy ? 168 : 296;
		uint8_t icon_frame = (2 * sprite_number(sprite) + game.frame_count) >> 4;
		if (!(icon_frame & 4))
			icon_frame = 0;
		sprite = print_sprite_letter(sprite, (icon_frame & 3) + high_score_icons[score_record->icon], 0);
		game.sprite_text_x = 136;
		game.sprite_text_y -= 24;
		table_place++;
		score_record = score_record + 1;
	}
}

/* Puts a letter as a sprite of the given colour at the current place, into the next free sprite. */
struct sprite_entry *print_sprite_letter(struct sprite_entry *sprite, uint8_t letter, uint8_t colour)
{
	game.sprite_text_code = (sprite_font_code_high[0] << 8) | sprite_font_codes[letter - '0'];
	return put_sprite(sprite, colour);
}

/* Unused: would put a sprite code taken from a table, colour 15, into the next sprite. */
void unused_print_sprite_code(const uint16_t *sprite_codes, struct sprite_entry *sprite)
{
	game.sprite_text_code = sprite_codes[game.sprite_code_index];
	put_sprite(sprite, 0xF);
}

/* Writes a sprite straight into the sprites: the code, the current place, the given colour, at normal
   size; then moves on to the next sprite. */
struct sprite_entry *put_sprite(struct sprite_entry *sprite, uint16_t colour)
{
	set_sprite_picture(sprite, game.sprite_text_code, (colour >> 8) | SPRITE_SHOWN);
	set_sprite_colours(sprite, colour | 0x20, game_rules.bonus_details ? (colour >> 8) | 2 : colour >> 8);
	place_sprite(sprite, game.sprite_text_x, game.sprite_text_y);
	set_sprite_width(sprite, NORMAL_SIZE);
	set_sprite_height(sprite, NORMAL_SIZE);
	return sprite + 1;
}

/* The attract's high score step, by mode_phase */
void attract_high_scores(void)
{
	switch (game.mode_phase)
	{
	case HIGH_SCORES_START:
		high_scores_start();
		return;
	case HIGH_SCORES_DRAW_BACKGROUND:
		high_scores_draw_background();
		return;
	case HIGH_SCORES_SHOW:
		high_scores_show();
		return;
	case HIGH_SCORES_CLOSE:
		high_scores_close();
		return;
	}
}

/* Starts the high score screen: queues the tile layers' clear, sets the background colour, the scroll
   and the palettes */
void high_scores_start(void)
{
	queue_job(0, 0);
	request_background_colour(0);
	game.layer_a_scroll_x = -16;
	game.layer_b_scroll_x = -16;
	request_palette_sets(0xF, 1);
	game.attract_timer = 64;
	game.mode_phase++;
}

/* Once the layers are clear, draws the high score screen's background map on both tile layers. */
void high_scores_draw_background(void)
{
	if (game.layer_clear_pending)
		return;
	game.map_scene = MAP_HIGH_SCORES;
	draw_map_screen();
	show_screen();
	request_background_colour(0x7A53);
	game.mode_phase++;
}

/* Runs the high score table for the frame, by its current game step. */
void high_scores_show(void)
{
	switch (game.game_step)
	{
	case HIGH_SCORES_SET_UP:
		high_scores_set_up();
		return;
	case HIGH_SCORES_SHOW_FIRST:
		high_scores_show_first();
		return;
	case HIGH_SCORES_WAVE_OUT:
	case HIGH_SCORES_WAVE_OUT_2:
		high_scores_wave_out();
		return;
	case HIGH_SCORES_RESERVE_SPRITES:
		high_scores_reserve_sprites();
		return;
	case HIGH_SCORES_SHOW_SECOND:
		high_scores_show_second();
		return;
	case HIGH_SCORES_CLEAR_BACKGROUND:
		high_scores_clear_background();
		return;
	case HIGH_SCORES_END:
		high_scores_end();
		return;
	}
}

/* Ends the high score screen: the background colour, the sprites, the palettes and the scroll reset, and
   the attract's next step */
void high_scores_close(void)
{
	request_background_colour(0);
	clear_sprites();
	request_palette_sets(0xF, 0);
	game.layer_a_scroll_x = 0;
	game.layer_b_scroll_x = 0;
	game.mode_step++;
	game.mode_phase = WARNING_SKIP;
	game.game_step = 0;
	game.step_phase = 0;
	game.step_subphase = 0;
	game.step_countdown = 0;
}

/* The two zeros after a score's digits, where the scores are shown a hundred times what they are. */
struct sprite_entry *print_sprite_hundreds(struct sprite_entry *sprite)
{
	for (uint8_t zero = 0; zero < 2; zero++)
	{
		sprite = print_sprite_letter(sprite, '0', 0);
		game.sprite_text_x += 16;
	}
	return sprite;
}
