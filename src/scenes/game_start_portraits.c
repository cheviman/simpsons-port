/**
 *    Name:        scenes/game_start_portraits.c
 *    Description: the game start's four portraits
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    01-01-2027
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (Konami, 1991), decompiled into C by tools/decompile.py with the names of
 *    symbols.txt.
 */
#include "game.h"

/* Runs the game start's portraits screen and counts the players' presses */
void game_start_portraits(void)
{
	game.scene_running = 0;
	game_start_join_players();
	switch (game.step_subphase)
	{
	case GAME_START_DRAW_PORTRAITS:
		game_start_draw_portraits();
		break;
	case GAME_START_RUN_PORTRAITS:
		game_start_run_portraits();
		break;
	}
	uint8_t old_skip_wait = game.skip_wait;
	game.skip_wait = old_skip_wait + 1;
	if (old_skip_wait == 0xFF)
		game.skip_wait = 255;
	if (game.skip_wait < 32)
		return;
	struct player_input *controls = &game.player_controls[0];
	uint8_t portrait_player_bit = 1;
	for (uint8_t portrait_players_left = 4; portrait_players_left != 0; portrait_players_left--)
	{
		if (game.players_joined & portrait_player_bit)
		{
			if (controls->pressed & 0xB0)
			{
				game.skip_wait = 0;
				game.scene_running++;
			}
		}
		controls = controls + 1;
		portrait_player_bit <<= 1;
	}
}

/* Marks which players join: with separate coin slots those with credit in theirs, else, if there are
   credits, those pressing a button. */
void game_start_join_players(void)
{
	if (game_settings.separate_coin_slots)
	{
		struct coin_slot *slot_credit = &game.coin_slots[0];
		uint8_t join_slot_bit = 1;

		for (uint8_t join_bit_or_slots = 4; join_bit_or_slots != 0; join_bit_or_slots--)
		{
			if (slot_credit->own_credits != 0)
				game.players_joined |= join_slot_bit;
			slot_credit = slot_credit + 1;
			join_slot_bit <<= 1;
		}
		return;
	}
	if (game.credits == 0)
		return;
	struct player_input *controls = &game.player_controls[0];
	uint8_t join_bit_or_slots = 1;
	for (uint8_t count = 0; count < 4; count++)
	{
		if (controls->pressed & 0xB0)
			game.players_joined |= join_bit_or_slots;
		controls = controls + 1;
		join_bit_or_slots <<= 1;
	}
}

/* Draws the portraits' screen: its palettes, the MAP_PORTRAITS screen and each portrait's colours. */
void game_start_draw_portraits(void)
{
	blank_screen();
	request_palette_sets(4, 8);
	request_palette_effect(27);
	game.map_scene = MAP_PORTRAITS;
	game.map_area = 0;
	set_area_tile_banks();
	draw_layer_columns(0, 44);
	draw_layer_columns(1, 44);
	for (uint8_t portrait_number = 0; portrait_number != 4; portrait_number++)
	{
		const struct portrait_area *area_record = &portrait_areas[portrait_number];
		uint8_t column = cell_column(area_record->tiles);
		uint8_t row = cell_row(area_record->tiles);

		for (uint8_t portrait_rows_left = 20; portrait_rows_left != 0; portrait_rows_left--)
		{
			for (uint8_t portrait_columns_left = 9; portrait_columns_left != 0; portrait_columns_left--)
			{
				set_cell_colours(LAYER_A, column, row, area_record->colour);
				column++;
			}
			column -= 9;
			row++;
		}
	}
	show_screen();
	if (game_rules.choose_character)
		game_start_put_cursors();
	game.step_subphase++;
}

/* Runs the four portrait objects */
void game_start_run_portraits(void)
{
	struct object *object = &game.objects[14];

	for (uint8_t portrait_index = 0; portrait_index < 4; portrait_index++)
	{
		portrait_run(object, portrait_records[portrait_index]);
		object = object + 2;
	}
}

/* Runs a portrait by its step */
void portrait_run(struct object *object, const struct portrait_record *portrait_record)
{
	if (game_rules.choose_character)
	{
		portrait_run_choice(object, portrait_record);
		return;
	}
	switch (object->portrait.step)
	{
	case PORTRAIT_START:
		portrait_start(object, portrait_record);
		return;
	case PORTRAIT_WAIT_JOIN:
		portrait_wait_join(object, portrait_record);
		return;
	case PORTRAIT_WAIT:
		portrait_wait(object);
		return;
	case PORTRAIT_COME_ALIVE:
		portrait_come_alive(object, portrait_record);
		return;
	case PORTRAIT_BLINK_NOW_AND_THEN:
		portrait_blink_now_and_then(object);
		return;
	case PORTRAIT_WAIT_ANIMATION:
		portrait_wait_animation(object);
		return;
	}
}

/* Sets the portrait and its shadow up from its record */
void portrait_start(struct object *object, const struct portrait_record *portrait_record)
{
	object->flags = OBJECT_SHOWN;
	object->kind = portrait_record->kind;
	object->animation = portrait_record->animation | ANIMATION_RESTART;
	object->x = portrait_record->x;
	object->y = 128;
	object->z = portrait_record->z;
	object[1].kind = portrait_record->shadow_kind;
	object[1].animation = portrait_record->shadow_animation;
	object[1].x = portrait_record->shadow_x;
	object[1].y = 128;
	object[1].z = 88;
	if (!game_rules.choose_character)
	{
		object->portrait.step++;
		return;
	}
	object[1].flags = OBJECT_FREE;
	object->portrait.portrait_frame = 17;
	object->portrait.frame_wait = 2;
	object->state = PORTRAIT_TURNS;
}

/* Waits for its player to join */
void portrait_wait_join(struct object *object, const struct portrait_record *portrait_record)
{
	if (portrait_record->player_bit & game.players_joined)
	{
		object->portrait.wait = 32;
		object->portrait.step++;
	}
}

/* Goes on at once after its player joins (its 32-frame count is tested the wrong way round), readying
   the coming-alive animation. */
void portrait_wait(struct object *object)
{
	if (--object->portrait.wait != 0)
	{
		object->portrait.portrait_frame = 17;
		object->portrait.frame_wait = 3;
		object->portrait.step++;
	}
}

/* Animates the portrait coming alive, then its colours and its voice */
void portrait_come_alive(struct object *object, const struct portrait_record *portrait_record)
{
	if (--object->portrait.frame_wait != 0)
		return;
	object->portrait.frame_wait = 3;
	object->portrait.portrait_frame++;
	uint8_t frame = object->portrait.portrait_frame;
	if (frame != 22)
	{
		object->animation = frame | ANIMATION_RESTART;
		return;
	}
	object[1].flags = OBJECT_SHOWN;
	request_palette_sets(6, portrait_record->palette_set);
	request_palette_effect(portrait_record->palette_effect);
	queue_sound_always(portrait_record->sound);
	object->portrait.step++;
	object->animation = frame | ANIMATION_RESTART;
}

/* Now and then (at random) plays its idle animation */
void portrait_blink_now_and_then(struct object *object)
{
	if (!((96 * object_number(object) + 64 + random_byte()) & 0xF7))
	{
		object->animation = ANIMATION_RESTART | 11;
		if (game_rules.choose_character)
			object->state++;
		else
			object->portrait.step++;
	}
}

/* Waits for the idle animation's end, then waits for the next */
void portrait_wait_animation(struct object *object)
{
	if (!(object->animation_flags & ANIMATION_ENDED))
		return;
	if (game_rules.choose_character)
		object->state--;
	else
		object->portrait.step--;
}

/* Puts the hands of the two seats and the portraits on the screen, with 10 seconds to choose. */
void game_start_put_cursors(void)
{
	for (uint8_t seat = 0; seat < SEATS; seat++)
	{
		struct object *cursor = &game.objects[22 + seat];

		cursor->kind = KIND_POINTING_HAND;
		cursor->animation = ANIMATION_RESTART | seat;
		cursor->y = 160;
		cursor->z = 0;
	}
	for (uint8_t character = 0; character < 4; character++)
		portrait_start(&game.objects[14 + 2 * character], portrait_records[character]);
	game.page_wait = 0;
	game.seats.seconds_to_choose = 10;
	game.step_wait = 0;
}

/* Shows each seat's hand over the character it has, and which portraits a hand is over and which are taken, and runs them. */
static void game_start_show_choices(void)
{
	for (uint8_t seat = 0; seat < SEATS; seat++)
	{
		uint8_t character = game.seats.characters[seat];
		struct object *cursor = &game.objects[22 + seat];

		if (character == NO_CHARACTER)
			continue;
		cursor->flags = OBJECT_SHOWN;
		cursor->animation_flags = ANIMATION_DRAW_NOW;
		cursor->x = 116 + 72 * character;
	}
	for (uint8_t character = 0; character < 4; character++)
		game.objects[14 + 2 * character].portrait.step = PORTRAIT_FREE;
	for (uint8_t seat = 0; seat < SEATS; seat++)
	{
		uint8_t character = game.seats.characters[seat];

		if (character == NO_CHARACTER)
			continue;
		struct object *portrait = &game.objects[14 + 2 * character];
		if (game.player_variables[seat].state != PLAYER_PLAYING)
			portrait->portrait.step = PORTRAIT_UNDER_CURSOR;
		else
		{
			portrait->portrait.step = PORTRAIT_TAKEN;
			if (portrait->blocked != 0xFF)
				portrait->blocked = 0;
		}
	}
	game_start_run_portraits();
}

/* A frame of the choice: counts its seconds, which both gauges show, while a seat is still choosing; at the last one each is
   given the character it is on. */
static void game_start_count_down(void)
{
	if (game.player_variables[0].state != PLAYER_CHOOSING && game.player_variables[1].state != PLAYER_CHOOSING)
	{
		game.step_subphase++;
		game.scene_running = 1;
		return;
	}
	if (++game.step_wait >= 60)
	{
		game.step_wait = 0;
		if (game.seats.seconds_to_choose == 0)
		{
			game.seats.seconds_to_choose = 99;
			game.seats.inputs[0].pressed = BUTTON_ATTACK;
			game.seats.inputs[1].pressed = BUTTON_ATTACK;
			game.step_subphase++;
			game.scene_running = 1;
			return;
		}
		game.seats.seconds_to_choose--;
	}
	game.player_gauges[0].seconds = game.seats.seconds_to_choose;
	game.player_gauges[1].seconds = game.seats.seconds_to_choose;
	game_start_show_choices();
}

/* Runs the screen where the seats choose their characters. */
void game_start_choose_characters(void)
{
	game.scene_running = 0;
	switch (game.step_subphase)
	{
	case GAME_START_DRAW_PORTRAITS:
		game_start_draw_portraits();
		break;
	case GAME_START_RUN_PORTRAITS:
		game_start_count_down();
		break;
	case GAME_START_SHOW_CHOICES:
		game_start_show_choices();
		break;
	}
}

/* A portrait under a hand turns to the player, and then blinks now and then. */
static void portrait_turn_and_blink(struct object *object)
{
	switch (object->state)
	{
	case PORTRAIT_TURNS:
		if (--object->portrait.frame_wait != 0)
			return;
		object->portrait.frame_wait = 2;
		object->portrait.portrait_frame++;
		if (object->portrait.portrait_frame == 22)
		{
			object[1].flags = OBJECT_SHOWN;
			object->state++;
		}
		object->animation = object->portrait.portrait_frame | ANIMATION_RESTART;
		return;
	case PORTRAIT_BLINKS:
		portrait_blink_now_and_then(object);
		return;
	case PORTRAIT_BLINKING:
		portrait_wait_animation(object);
		return;
	}
}

/* Runs a portrait by what the seats have chosen: free, it goes back to how it was; under a hand, or taken, it is turned to the
   player; and as it is taken it gets its colours. */
void portrait_run_choice(struct object *object, const struct portrait_record *portrait_record)
{
	switch (object->portrait.step)
	{
	case PORTRAIT_FREE:
		portrait_start(object, portrait_record);
		return;
	case PORTRAIT_TAKEN:
		if (object->blocked == 0)
		{
			request_palette_sets(6, portrait_record->palette_set);
			request_palette_effect(portrait_record->palette_effect);
			object->blocked = 0xFF;
		}
		break;
	}
	portrait_turn_and_blink(object);
}
