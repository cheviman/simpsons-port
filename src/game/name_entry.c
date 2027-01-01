/**
 *    Name:        game/name_entry.c
 *    Description: the name entry for a high score
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    01-01-2027
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (Konami, 1991), decompiled into C by tools/decompile.py with the names of
 *    symbols.txt.
 */
#include "game.h"

/* Runs the high scores' name entry by its state: set up, the players typing their initials, a last wait,
   then the scores saved; returns nonzero when done. */
bool name_entry(void)
{
	switch (game.name_entry_state)
	{
	case NAME_ENTRY_SET_UP:
		return name_entry_set_up();
	case NAME_ENTRY_TYPE_INITIALS:
		if (game_rules.longer_ending)
			name_entry_run_maggies();
		return name_entry_type_initials();
	case NAME_ENTRY_LINGER:
		if (game_rules.longer_ending)
			name_entry_run_maggies();
		return name_entry_linger();
	}
	unreachable();
}

/* Prints a digit of a score, a 0 before the first other digit as a blank. Gives where the next sprite goes. */
static struct sprite_entry *name_entry_print_score_digit(struct sprite_entry *sprite, uint8_t digit)
{
	if (digit == 0)
	{
		if (--game.entry_digit_state == 0)
			digit = 0x10;
	}
	sprite = name_entry_print_tall_letter(sprite, digit + '0', 0xA + name_entry_character(game.entry_player));
	game.sprite_text_x += 16;
	return sprite;
}

/* Finds each player's place in the high score table, in the order of their scores; past the tenth there is
   none. */
static void name_entry_find_places(void)
{
	struct name_entry_rank *ranked = &game.name_entry_ranking[0];

	for (uint8_t players_ranked = 0; players_ranked != name_entry_count(); players_ranked++)
	{
		const struct name_entry_player *player_record = name_entry_player_records[ranked->player];
		struct name_entry_slot *no_place_entry = &game.name_entry_records[ranked->player];

		high_score_rank(*name_entry_player_score_of(player_record));
		uint8_t place = game.high_score_place_found;
		place += players_ranked;
		if (place > 9)
		{
			ranked->place = -1;
			ranked = ranked + 1;
			no_place_entry->place = 0xFF;
		}
		else
		{
			ranked->place = place;
			ranked = ranked + 1;
			no_place_entry->place = place;
		}
	}
}

/* Draws the column of a player who made the table: its face, its place and its score. */
static void name_entry_draw_column(const struct name_entry_player *player_record, struct name_entry_slot *entry, struct sprite_entry *sprite)
{
	uint8_t colour = 0xA + name_entry_character(game.entry_player);

	if (game_rules.choose_character)
		name_entry_draw_seat(game.entry_player);
	else
	{
		name_entry_draw_picture(0, game.entry_player);
		name_entry_draw_picture(game.entry_player, 4 + game.entry_player);
	}
	game.sprite_text_x = game_rules.choose_character ? 136 + 112 * game.entry_player : player_record->place_x;
	game.sprite_text_y = player_record->place_y;
	uint8_t place = entry->place + 1;
	uint8_t place_tens = place / 10;
	if (place_tens != 0)
		sprite = print_sprite_letter(sprite, place_tens + '0', colour);
	game.sprite_text_x += 16;
	sprite = print_sprite_letter(sprite, place % 10 + '0', colour);
	game.sprite_text_x += 16;
	const struct place_suffix *suffix = &place_suffixes[entry->place];
	sprite = print_sprite_letter(sprite, suffix->first, colour);
	game.sprite_text_x += 16;
	sprite = print_sprite_letter(sprite, suffix->second, colour);
	if (game_rules.score_by_enemy)
	{
		name_entry_print_score(player_record, place);
		return;
	}
	game.entry_digit_state = 0;
	player_record = game.entry_player_record;
	game.sprite_text_x = game_rules.choose_character ? 128 + 112 * game.entry_player : player_record->score_x;
	game.sprite_text_y = player_record->score_y;
	game.entry_digit_state++;
	sprite = name_entry_print_score_digit(sprite, game.entry_score / 1000);
	game.entry_digit_state++;
	sprite = name_entry_print_score_digit(sprite, game.entry_score / 100 % 10);
	game.entry_digit_state++;
	sprite = name_entry_print_score_digit(sprite, game.entry_score / 10 % 10);
	name_entry_print_tall_letter(sprite, game.entry_score % 10 + '0', colour);
}

/* Starts every player's initials at the letter A. */
static void name_entry_start_initials(void)
{
	struct name_initials *player_initials = &game.name_entry_initials[0];

	for (game.entry_player = 4; game.entry_player != 0; game.entry_player--)
	{
		player_initials->initials[0] = 'A';
		player_initials->initials[1] = '@';
		player_initials->initials[2] = '@';
		player_initials = player_initials + 1;
	}
}

/* Puts in the seven Maggies that walk along the bottom. */
static void name_entry_put_maggies(void)
{
	uint16_t maggie_x_offset = 0;
	struct object *object = &game.objects[8];

	for (game.entry_player = 7; game.entry_player != 0; game.entry_player--)
	{
		object->flags = OBJECT_SHOWN;
		object->attributes = OBJECT_PRIORITY_2;
		object->kind = KIND_MAGGIE;
		object->animation = 1;
		object->x = 48 + maggie_x_offset;
		object->y = 160;
		object->x_speed = PIXELS(1);
		maggie_x_offset += 48;
		object = object + 1;
	}
}

/* The name entry: ranks the players by score, draws each one who made the table a column with its face,
   place and score, starts its initials at the letter A, and sets Maggies walking along the bottom. */
bool name_entry_set_up(void)
{
	reserve_objects_for_sprites(&game.objects[0], 8);
	name_entry_rank_players();
	name_entry_find_places();
	struct name_entry_slot *entry = &game.name_entry_records[0];
	for (game.entry_player = 0; game.entry_player != name_entry_count(); game.entry_player++)
	{
		const struct name_entry_player *player_record = name_entry_player_records[game.entry_player];

		game.entry_player_record = player_record;
		struct sprite_entry *sprite = name_entry_player_sprites_of(player_record);
		game.entry_score = *name_entry_player_score_of(player_record);
		if (!(entry->place & 0x80))
			name_entry_draw_column(player_record, entry, sprite);
		entry = entry + 1;
	}
	name_entry_start_initials();
	name_entry_put_maggies();
	game.name_entry_time = 0;
	game.name_entry_state++;
	return false;
}

/* The players type their initials until all are done or the time (1,792 frames) runs out, with the music
   fading out near the end. */
bool name_entry_type_initials(void)
{
	int16_t timer = game.name_entry_time + 1;

	game.name_entry_time = timer;
	if (timer == 1792)
		return name_entry_save();
	if (timer == 1728)
		queue_sound_always(0xFD00);
	if (timer <= 1408)
	{
		struct object *object = &game.objects[8];

		for (game.entry_player = 7; game.entry_player != 0; game.entry_player--)
		{
			int16_t object_x = object->x;

			if (object_x >= 384)
				object->x = 48;
			object = object + 1;
		}
	}
	struct name_entry_slot *entry = &game.name_entry_records[0];
	uint8_t all_done = 0x80;
	for (uint8_t count = 0; count < name_entry_count(); count++)
	{
		all_done &= entry->place;
		entry = entry + 1;
	}
	if (all_done & 0x80)
	{
		game.name_entry_time = 0;
		game.name_entry_state++;
		return false;
	}
	entry = &game.name_entry_records[0];
	game.sprite_text_x = game_rules.choose_character ? 152 : 96;
	game.sprite_text_y = 216;
	for (game.entry_player = 0; game.entry_player != name_entry_count(); game.entry_player++)
	{
		uint16_t sprite_text_x = game.sprite_text_x;

		if (!(entry->place & 0x80))
			name_entry_edit_initials(entry, name_entry_player_records[game.entry_player]);
		game.sprite_text_x = sprite_text_x + (game_rules.choose_character ? 112 : 72);
		entry = entry + 1;
	}
	return false;
}

/* The name entry: everyone done, waits 256 frames before saving, fading the music out at 192. */
bool name_entry_linger(void)
{
	if (++game.name_entry_time == 256)
		return name_entry_save();
	if (game.name_entry_time == 192)
		queue_sound_always(0xFD00);
	return false;
}

/* The name entry: puts each player who made the table into it with its initials and score (true: done). */
bool name_entry_save(void)
{
	struct name_entry_rank *ranked = &game.name_entry_ranking[0];

	for (uint8_t entries_to_save = 0; entries_to_save < name_entry_count(); entries_to_save++)
	{
		if (ranked->place >= 0)
		{
			game.new_high_score_player = name_entry_character(ranked->player);
			const struct name_entry_player *name_entry_player = name_entry_player_records[ranked->player];
			struct name_initials *initials_at = name_entry_player_initials_of(name_entry_player);
			game.new_high_score_initial_1 = initials_at->initials[0];
			game.new_high_score_initial_2 = initials_at->initials[1];
			game.new_high_score_initial_3 = initials_at->initials[2];
			game.new_high_score_points = *name_entry_player_score_of(name_entry_player);
			insert_high_score(ranked->place);
		}
		ranked = ranked + 1;
	}
	return true;
}

/* The name entry: orders the four players by their scores, best first. */
void name_entry_rank_players(void)
{
	if (game_rules.choose_character)
	{
		name_entry_rank_seats();
		return;
	}
	struct name_entry_rank *ranked = &game.name_entry_ranking[0];

	game.name_entry_ranking[0].player = 0;
	game.name_entry_ranking[1].player = 1;
	game.name_entry_ranking[2].player = 2;
	game.name_entry_ranking[3].player = 3;
	for (uint8_t rank_place = 0; rank_place != 4; rank_place++)
	{
		struct name_entry_rank *other = ranked + 1;
		uint8_t next_place = rank_place + 1;

		if (next_place != 4)
		{
			uint8_t rank_other_place = next_place;

			do
			{
				if (game.player_variables[ranked->player].score <= game.player_variables[other->player].score)
				{
					uint8_t player = ranked->player;

					ranked->player = other->player;
					other->player = player;
				}
				other = other + 1;
				rank_other_place++;
			} while (rank_other_place != 4);
		}
		ranked = ranked + 1;
	}
}

/* The name entry: one player's initials: right and left change the letter (held, they repeat), a button
   takes it and moves on; draws them with the current letter pulsing. */
void name_entry_edit_initials(struct name_entry_slot *entry, const struct name_entry_player *player_record)
{
	if (*name_entry_player_repeat_wait_of(player_record) != 0)
		(*name_entry_player_repeat_wait_of(player_record))--;
	if ((*name_entry_player_controls_pressed_of(player_record) & 2) || (*name_entry_player_repeat_wait_of(player_record) == 0 && name_entry_holds(player_record, 2)))
	{
		*name_entry_player_repeat_wait_of(player_record) = 15;
		queue_sound_always(0x4500);
		uint8_t *letter_at = &name_entry_player_initials_of(player_record)->initials[entry->initial];
		if (++*letter_at > 0x62)
			*letter_at = 0x40;
	}
	if ((*name_entry_player_controls_pressed_of(player_record) & 1) || (*name_entry_player_repeat_wait_of(player_record) == 0 && name_entry_holds(player_record, 1)))
	{
		*name_entry_player_repeat_wait_of(player_record) = 15;
		queue_sound_always(0x4500);
		uint8_t *letter_at = &name_entry_player_initials_of(player_record)->initials[entry->initial];
		if (--*letter_at < 0x40)
			*letter_at = 0x62;
	}
	if (*name_entry_player_controls_pressed_of(player_record) & BUTTONS_ATTACK_JUMP)
	{
		queue_sound_always(0x4400);
		if (game_rules.longer_ending)
			game.name_entry_maggies.letter_chosen++;
		int8_t initial = entry->initial;
		if (initial == 2)
			entry->place = 0xFF;
		else
		{
			initial++;
			name_entry_player_initials_of(player_record)->initials[initial] = 0x41;
			entry->initial = initial;
		}
	}
	game.entry_player_record = player_record;
	const uint8_t *letter_at = name_entry_player_initials_of(player_record)->initials;
	struct sprite_entry *sprite = name_entry_player_sprites_of(player_record) + 8;
	uint8_t initials_left = entry->initial + 1;
	do
	{
		uint8_t letter = *letter_at;

		letter_at = letter_at + 1;
		sprite = print_sprite_letter(sprite, letter, name_entry_character(game.entry_player_record->colour) + 0xA);
		if (entry->place != 0xFF && initials_left == 1)
			set_sprite_height(sprite - 1, name_entry_cursor_zooms[(game.frame_count & 0x1F) / 2]);
		game.sprite_text_x += 16;
		initials_left--;
	} while (initials_left != 0);
}

/* The name entry: prints a letter as a taller sprite (the scores' digits). */
struct sprite_entry *name_entry_print_tall_letter(struct sprite_entry *sprite, uint8_t letter, uint8_t colour)
{
	sprite = print_sprite_letter(sprite, letter, colour);
	set_sprite_height(sprite - 1, (NORMAL_SIZE * 3) / 4);
	return sprite;
}

/* The name entry: draws one of the pictures of tiles (a box or a player's face) in a player's column, or
   blanks it. */
void CONSOLE_ORIGINAL(name_entry_draw_picture)(uint8_t column, uint8_t picture)
{
	uint8_t column_number = column & 0x7F;
	int8_t column_tiles = name_entry_columns[column_number].column;
	uint8_t column_palette = name_entry_columns[column_number].palette;

	draw_player_picture(column, name_entry_pictures[picture], column_tiles, column_palette);
}

/* The name entry phase, by game_step, the gauges hidden */
void name_entry_phase(void)
{
	game.gauges_shown = false;
	switch (game.game_step)
	{
	case NAME_ENTRY_START:
		name_entry_start();
		return;
	case NAME_ENTRY_RUN:
		name_entry_run();
		return;
	case NAME_ENTRY_END:
		name_entry_end();
		return;
	}
}

/* Starts the name entry: its music, the objects running again, its palettes and background and its scene
   drawn. */
void name_entry_start(void)
{
	queue_sound_always(SONG_NAME_ENTRY);
	game.objects_frozen = false;
	set_scroll_x(-16);
	set_scroll_y(0);
	request_palette_sets(7, 13);
	request_palette_sets(8, 128);
	request_palette_sets(8, 134);
	request_background_colour(0x3E36);
	game.map_scene = MAP_NAME_ENTRY;
	game.map_area = 0;
	set_area_tile_banks();
	blank_screen();
	draw_layer_columns(0, 44);
	show_screen();
	game.game_step++;
}

/* A frame of the name entry; when it is done the game goes on to its next step. */
void name_entry_run(void)
{
	if (name_entry())
		game.game_step++;
}

/* Ends the name entry: the sprites and the sound stopped, the game's end, and the attract set to show
   the high scores */
void name_entry_end(void)
{
	clear_sprites();
	queue_sound_always(SOUND_STOP);
	end_game();
	request_background_colour(0);
	game.mode_step = attract_step_of(ATTRACT_HIGH_SCORES);
}

/* How many players may enter their names. */
uint8_t name_entry_count(void)
{
	return game_rules.choose_character ? SEATS : 4;
}

/* The character whose face and colours a player has. */
uint8_t name_entry_character(uint8_t player)
{
	return game_rules.choose_character ? game.seats.chosen_characters[player] : player;
}

/* Whether a player holds the joystick to a side (a seat's has to have been there the frame before too). */
bool name_entry_holds(const struct name_entry_player *player_record, uint8_t side)
{
	uint8_t held = *name_entry_player_controls_held_of(player_record);

	if (game_rules.choose_character)
		held &= game.seats.inputs[player_record->colour].last;
	return held & side;
}

/* The name entry: orders the two seats by their scores, the best first. */
void name_entry_rank_seats(void)
{
	uint8_t first = game.player_variables[0].score < game.player_variables[1].score;

	game.name_entry_ranking[0].player = first;
	game.name_entry_ranking[1].player = 1 - first;
}

/* The name entry: draws a seat's box, and the face of its character in it. */
void name_entry_draw_seat(uint8_t seat)
{
	uint8_t character = game.seats.chosen_characters[seat];

	draw_player_picture(0, name_entry_pictures[0], seat * 14, 0);
	draw_player_picture(0, name_entry_pictures[1 + character], seat * 14, character << 6);
}

/* The score of who made the table, with the two zeros of its hundreds, in tiles under the face */
void name_entry_print_score(const struct name_entry_player *player_record, uint8_t place)
{
	uint8_t column = game_rules.choose_character ? 22 + 14 * game.entry_player : 22 + (player_record->score_x - 128) / 8;

	print_four_digits(column, 14, game.entry_score);
	print_hex_byte(column + 4, 14, 0, 0);
	game.entry_digit_state = place / 10 << 4 | place % 10;
}
