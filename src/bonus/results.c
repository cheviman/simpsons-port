/**
 *    Name:        bonus/results.c
 *    Description: the bonuses' READY and GO signs, the ranking of the results and the portraits row
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    01-01-2027
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (Konami, 1991), decompiled into C by tools/decompile.py with the names of
 *    symbols.txt.
 */
#include "game.h"

/* The bonuses: puts up the READY sign with its voice, if it is not up yet, and sets the 160 frames the
   GO sign will last. */
void bonus_show_ready(void)
{
	struct object *object = &game.objects[30];

	if (!(game.objects[30].flags & OBJECT_SHOWN))
	{
		object->flags = OBJECT_SHOWN;
		object->x = 232;
		object->y = game_rules.later_fixes ? 156 : 284;
		if (game_rules.later_fixes)
			object->z = 128;
		object->type = 0;
		object->state = 0xA0;
		object->kind = KIND_SCREEN_PIECES;
		object->animation = ANIMATION_RESTART | 6;
		queue_sound(VOICE_READY);
	}
}

/* The bonuses: turns the READY sign into GO with its voice, counts its time down and takes it away when
   it runs out. */
void bonus_show_go(void)
{
	struct object *object = &game.objects[30];

	if (object->state == 0)
		return;
	if (object->state == 160)
		queue_sound(VOICE_GO);
	object->state--;
	if (object->state != 0)
	{
		object->x = 232;
		object->y = game_rules.later_fixes ? 156 : 284;
		if (game_rules.later_fixes)
			object->z = 128;
		object->kind = KIND_SCREEN_PIECES;
		object->animation = ANIMATION_RESTART | 7;
		return;
	}
	object->flags = OBJECT_FREE;
	object->x = 0;
	object->y = 0;
}

/* The bonuses' results by their state: the places one after the other, then the points counted up; true
   when done. */
bool bonus_results(void)
{
	switch (game.bonus_results_state)
	{
	case BONUS_RESULTS_START:
		return bonus_results_start();
	case BONUS_RESULTS_FIRST:
		return bonus_results_first();
	case BONUS_RESULTS_SECOND:
		return bonus_results_second();
	case BONUS_RESULTS_THIRD:
		return bonus_results_third();
	case BONUS_RESULTS_FOURTH:
		return bonus_results_fourth();
	case BONUS_RESULTS_WAIT:
		return bonus_results_wait();
	case BONUS_RESULTS_WAIT_COUNT:
		return bonus_results_wait_count();
	case BONUS_RESULTS_COUNT_POINTS:
		return bonus_results_count_points();
	}
	unreachable();
}

/* The bonuses' results: prepares the four result boxes, then ranks the winners. */
bool bonus_results_start(void)
{
	game.bonus_results_state = BONUS_RESULTS_FIRST;
	game.results_last_result = 0xFF;
	struct object *object = &game.objects[14];
	game.results_print_column = 16;
	game.results_print_row = 12;
	for (uint8_t results_boxes_left = 4; results_boxes_left != 0; results_boxes_left--)
	{
		object->parameter = 0;
		object->blocked = 0;
		object->bonus_results.text_column = 16 + 9 * bonus_place_of(4 - results_boxes_left);
		object->bonus_results.text_row = 12;
		object->enemy_class = -1;
		object = object + 2;
	}
	game.results_place = 1;
	game.results_boxes_placed = 0;
	return bonus_results_first();
}

/* The bonuses' results: puts the winners (first place sign). */
bool bonus_results_first(void)
{
	bonus_results_place_next(KIND_SCREEN_PIECES, ANIMATION_RESTART | 11);
	return bonus_results_animate();
}

/* Runs the results; after a wait, puts the players in the next place, with its text. */
static bool bonus_results_place_after_wait(uint8_t sign_kind, uint8_t sign_animation)
{
	if (--game.bonus_results_timer != 0)
		return bonus_results_animate();
	game.bonus_results_timer++;
	bonus_results_place_next(sign_kind, sign_animation);
	return bonus_results_animate();
}

/* The bonuses' results: after a wait, puts the players in second place. */
bool bonus_results_second(void)
{
	return bonus_results_place_after_wait(KIND_SCREEN_PIECES, ANIMATION_RESTART | 12);
}

/* The bonuses' results: after a wait, puts the players in third place. */
bool bonus_results_third(void)
{
	return bonus_results_place_after_wait(KIND_SCREEN_PIECES, ANIMATION_RESTART | 13);
}

/* The bonuses' results: after a wait, puts the players in fourth place. */
bool bonus_results_fourth(void)
{
	return bonus_results_place_after_wait(KIND_SCREEN_PIECES, ANIMATION_RESTART | 14);
}

/* The bonuses' results: waits before counting the points. */
bool bonus_results_wait(void)
{
	if (--game.bonus_results_timer != 0)
		return bonus_results_animate();
	game.bonus_results_state = BONUS_RESULTS_WAIT_COUNT;
	game.bonus_results_timer = 60;
	return bonus_results_animate();
}

/* The bonuses' results: a last short wait before the points. */
bool bonus_results_wait_count(void)
{
	if (--game.bonus_results_timer != 0)
		return bonus_results_animate();
	game.bonus_results_state = BONUS_RESULTS_COUNT_POINTS;
	game.bonus_results_timer = 4;
	return bonus_results_animate();
}

/* The bonuses' results: types each box's text, makes the newly placed ones hop and reads the places. */
bool bonus_results_animate(void)
{
	struct object *box = &game.objects[14];

	for (uint8_t results_typed_boxes_left = 4; results_typed_boxes_left != 0; results_typed_boxes_left--)
	{
		if (box->blocked != 0)
		{
			if (--box->blocked == 0)
				box->bonus_results.text_wait = 4;
		}
		game.results_number = 0;
		bonus_results_type_text(box);
		uint8_t hop = box->bonus_results.hop;
		if (hop != 0)
		{
			box->bonus_results.hop--;
			uint8_t z_speed = bonus_results_hop_speeds[hop];
			box->z_speed = PIXELS(z_speed) + PART_OF_PIXEL(box->z_speed);
			box[1].z_speed = PIXELS(z_speed) + PART_OF_PIXEL(box[1].z_speed);
		}
		box = box + 2;
	}
	bonus_results_read_places();
	return false;
}

/* The bonuses' results: counts each player's points up on its box with a tick sound, a sound when it is
   done; true when all are. */
bool bonus_results_count_points(void)
{
	if (--game.bonus_results_timer != 0)
		return false;
	game.bonus_results_timer = 4;
	struct object *box = &game.objects[14];
	uint8_t column = game_rules.bonus_details ? 16 : 17;
	game.results_print_column = column;
	game.results_print_row = 16;
	uint8_t results_counts_done = 0;
	for (uint8_t results_boxes_left = 4; results_boxes_left != 0; results_boxes_left--)
	{
		uint8_t points = box->bonus_results.points_shown + 1;
		uint8_t player_result = box[-14].bonus_player.result >> 8;

		if (points == player_result)
		{
			results_counts_done++;
			if (!box->bonus_results.counted)
			{
				queue_sound(SOUND_RESULTS_COUNTED);
				box->bonus_results.counted++;
			}
		}
		else
		{
			box->bonus_results.points_shown = points;
			if (game_rules.choose_character)
				game.results_print_column = (game_rules.bonus_details ? 16 : 17) + 9 * game.seats.bonus_places[4 - results_boxes_left];
			if (game_rules.bonus_details)
			{
				bonus_results_print_hundreds(points);
				set_cell_tile(LAYER_TEXT, game.results_print_column + 3, game.results_print_row, 0);
				if (box->bonus_results.look == 3)
					bonus_results_add_to_score(4 - results_boxes_left, 1);
			}
			else
				bonus_results_print_number(points);
		}
		column += 9;
		game.results_print_column = column;
		game.results_print_row = 16;
		box = box + 2;
	}
	queue_sound(SOUND_RESULTS_COUNT);
	bonus_results_read_places();
	if (results_counts_done == 4)
	{
		if (game_rules.bonus_details)
			bonus_results_give_time();
		game.bonus_results_state = BONUS_RESULTS_START;
		game.bonus_results_timer = 0;
		return true;
	}
	return false;
}

/* The bonuses' results: keeps the four players' places (for bonus 1's flight waits). */
void bonus_results_read_places(void)
{
	game.results_places[0] = game.objects[14].bonus_results.place;
	game.results_places[1] = game.objects[16].bonus_results.place;
	game.results_places[2] = game.objects[18].bonus_results.place;
	game.results_places[3] = game.objects[20].bonus_results.place;
}

/* Shows a player's place: its sign hops in, and its box and text appear. */
static void bonus_results_show_place(struct object *box, uint16_t box_x, uint8_t look)
{
	box->flags = OBJECT_SHOWN;
	box[1].flags = OBJECT_SHOWN;
	box->x = box_x;
	box[1].x = box_x;
	box->y = 96;
	box[1].y = 96;
	box->z = 208;
	box[1].z = 208;
	box->kind = game.placed_kind;
	box->animation = game.placed_animation;
	box[1].kind = game.placed_kind;
	box[1].animation = game.placed_animation + 5;
	box->bonus_results.hop = 31;
	box->blocked = 0xA;
	uint8_t place = game.results_place;
	const uint8_t *text;
	if (look == 3)
	{
		text = bonus_result_player_text;
		if (box[-14].bonus_player.result >> 8 == 0)
		{
			text = bonus_result_no_points_text;
			box->bonus_results.no_points = true;
			place = 4;
		}
	}
	else
		text = bonus_result_text;
	box->bonus_results.text = text;
	box->bonus_results.place = place;
	bonus_results_draw_box(box_x, box, look);
	box[-14].bonus_player.result += 0x100;
	game.results_boxes_placed++;
}

/* The bonuses' results: finds the best result not placed yet and puts every player who has it in that
   place: its sign hops in and its box and text appear. */
void bonus_results_place_next(uint8_t sign_kind, uint8_t sign_animation)
{
	game.placed_kind = sign_kind;
	game.placed_animation = sign_animation;
	uint8_t placed_count = 0;
	uint8_t placed_result = 0;
	struct object *object = &game.objects[0];
	for (uint8_t players_left = 4; players_left != 0; players_left--)
	{
		uint8_t result = object->bonus_player.result >> 8;

		if (result < game.results_last_result && placed_result <= result)
		{
			placed_count++;
			placed_result = result;
		}
		object = object + 2;
	}
	if (placed_count == 0)
		return;
	game.results_last_result = placed_result;
	placed_count = 0;
	struct object *box = &game.objects[14];
	for (placed_result = 4; placed_result != 0; placed_result--)
	{
		placed_count++;
		uint8_t player_result = box[-14].bonus_player.result >> 8;
		if (player_result == game.results_last_result)
			bonus_results_show_place(box, 120 + 72 * bonus_place_of(4 - placed_result), box->bonus_results.look);
		box = box + 2;
	}
	game.bonus_results_state = game.results_boxes_placed;
	if (game.bonus_results_state == placed_count)
		game.bonus_results_state = BONUS_RESULTS_WAIT;
	else
		game.bonus_results_state++;
	game.bonus_results_timer = 14;
	game.results_place++;
}

/* The bonuses: puts up the row of the players' portraits (a sign for an absent player) at bonus_draw_x
   and bonus_draw_y; a portrait goes after 255 frames, and an absent player who joins before the results
   gets another sign. */
void bonus_show_player_portraits(void)
{
	struct object *portrait = &game.objects[14];
	uint8_t player_bits = game.players_playing;

	for (game.bonus_portrait_player = 0; game.bonus_portrait_player < 4; game.bonus_portrait_player++)
	{
		uint8_t current_look = portrait->bonus_results.look;

		if (current_look != 0)
		{
			uint8_t old_look = current_look - 1;

			if (current_look != 1)
			{
				if (old_look != 1)
				{
					if (portrait->kind != KIND_SCREEN_PIECES)
					{
						if (--portrait->state == 0)
							portrait->flags = OBJECT_FREE;
					}
				}
				else if (game.bonus_results_state == 0 && game_rules.choose_character)
					bonus_show_joined_seat(game.bonus_portrait_player);
				else if (game.bonus_results_state == 0 && (player_bits & 1))
				{
					portrait->bonus_results.look = 1;
					portrait->kind = KIND_SCREEN_PIECES;
					portrait->animation = ANIMATION_RESTART | 66;
					portrait->flags = OBJECT_SHOWN;
					portrait->x = game.bonus_portrait_player * 72 + game.bonus_draw_x;
					portrait->y = game.bonus_draw_y;
					portrait->z = 0;
				}
			}
		}
		else
		{
			if (player_bits & 1)
			{
				portrait->state = 0xFF;
				/* (the portraits of a player's number: a seat's is its own) */
				portrait->kind = bonus_place_of(game.bonus_portrait_player) + (game_rules.choose_character ? 9 : 0xA);
				portrait->animation = game.portrait_animation;
				portrait->bonus_results.look = 3;
			}
			else
			{
				portrait->bonus_results.look = 2;
				portrait->kind = KIND_SCREEN_PIECES;
				portrait->animation = ANIMATION_RESTART | 46;
			}
			portrait->flags = OBJECT_SHOWN;
			portrait->x = bonus_place_of(game.bonus_portrait_player) * 72 + game.bonus_draw_x;
			portrait->y = game.bonus_draw_y;
			portrait->z = 0;
		}
		player_bits >>= 1;
		portrait = portrait + 2;
	}
}

/* The bonuses' results: types a box's text one letter every 4 frames into the tiles ('$' moves, '%'
   prints the points). */
void bonus_results_type_text(struct object *box)
{
	if (box->bonus_results.text_wait >= 0)
	{
		if (--box->bonus_results.text_wait != 0)
			return;
		uint8_t letter;
		for (;;)
		{
			letter = *box->bonus_results.text;
			if (letter == 0)
			{
				box->bonus_results.text_wait = -1;
				return;
			}
			if (letter != 0x24)
				break;
			uint16_t cursor_move = data_word(box->bonus_results.text + 1);
			uint8_t column = box->bonus_results.text_column + cells_across(cursor_move);
			uint8_t row = box->bonus_results.text_row + cells_down(cursor_move);
			box->bonus_results.text = box->bonus_results.text + 3;
			box->bonus_results.text_column = column;
			box->bonus_results.text_row = row;
		}
		box->bonus_results.text = box->bonus_results.text + 1;
		if (letter == 0x25)
		{
			game.results_print_column = box->bonus_results.text_column;
			game.results_print_row = box->bonus_results.text_row;
			if (!game_rules.bonus_details)
				bonus_results_print_number(game.results_number);
		}
		else
		{
			uint8_t column = box->bonus_results.text_column;
			uint8_t row = box->bonus_results.text_row;

			set_cell_tile(LAYER_TEXT, column, row, letter - '0');
			box->bonus_results.text_column = column + 1;
			box->bonus_results.text_row = row;
		}
		box->bonus_results.text_wait = 4;
	}
}

/* The bonuses' results: writes the given number as up to three digits. */
void bonus_results_print_number(uint8_t number)
{
	uint8_t column = game.results_print_column + 1;
	uint8_t row = game.results_print_row;

	if (number < 10)
	{
		set_cell_tile(LAYER_TEXT, column, row, number);
		return;
	}
	if (number >= 100)
	{
		number -= 100;
		uint8_t hundreds = 1;
		if (number >= 100)
		{
			number -= 100;
			hundreds++;
		}
		set_cell_tile(LAYER_TEXT, column, row, hundreds);
		column++;
	}
	uint8_t tens = 0;
	while (number >= 10)
	{
		number -= 10;
		tens++;
	}
	set_cell_tile(LAYER_TEXT, column, row, tens);
	set_cell_tile(LAYER_TEXT, column + 1, row, number);
}

/* The bonuses: the number of the first player in the game. */
uint8_t bonus_first_player_in_game(void)
{
	uint8_t player_bits = game.players_playing;
	uint8_t first_player_slots_left;

	for (first_player_slots_left = 4; first_player_slots_left != 0; first_player_slots_left--)
	{
		uint8_t bits_before = player_bits;

		player_bits >>= 1;
		if (bits_before & 1)
			break;
	}
	return 4 - first_player_slots_left;
}

/* The bonuses' results: draws a player's box of tiles under its sign (shorter for a player who got no
   points). */
void bonus_results_draw_box(uint16_t box_x, struct object *box, uint8_t look)
{
	uint8_t colour = 0xB2;

	if (look != 3)
		colour = 0xF2;
	uint8_t rows = 7;
	if (box[-14].bonus_player.result >> 8 == 0)
		rows = 4;
	draw_cells(LAYER_TEXT, box_x / 8, 11, 8, rows, bonus_result_box_tiles, colour);
}

/* The bonuses: shows that the seat which now has a character that was out has joined, in the seat's place. */
void bonus_show_joined_seat(uint8_t character)
{
	uint8_t seat = game.seats.of_characters[character];

	if (seat == NO_SEAT)
		return;
	struct object *portrait = &game.objects[14 + 2 * game.seats.bonus_characters[seat + 1]];
	portrait->bonus_results.look = 1;
	portrait->kind = KIND_SCREEN_PIECES;
	portrait->animation = ANIMATION_RESTART | 66;
	portrait->flags = OBJECT_SHOWN;
	portrait->x = (seat + 1) * 72 + game.bonus_draw_x;
	portrait->y = game.bonus_draw_y;
	portrait->z = 0;
}
