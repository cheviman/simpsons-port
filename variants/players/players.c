/**
 *    Name:        players/players.c
 *    Description: the two seats where each player chooses a character: a seat's states, from one that waits for a credit to its game over
 *    Version:     0.1.0
 *    Created:     31-12-2026
 *    Modified:    31-12-2026
 *    Author:      Sebastian Toyos
 *
 *    The 2 players versions' (simpsons2p, simpsons2pj), written from their decompiled C: tools/core/decompiler/variants.py
 *    adds it to the program's file of this name.
 */

/* Runs the two seats, by the state of each; before it the characters nobody plays go to grey, for the faces of the gauges
   and of the screen where they are chosen. */
void update_seats(void)
{
	for (uint8_t character = 0; character < 4; character++)
		if (!(game.players_playing & 1 << character))
			request_palette_effect(character + 0x4D);
	for (uint8_t seat = 0; seat < SEATS; seat++)
	{
		struct coin_slot *slot = &game.coin_slots[seat];

		switch (game.player_variables[seat].state)
		{
		case PLAYER_OUT:
			seat_out(seat, slot);
			break;
		case PLAYER_JOIN:
		case PLAYER_JOIN_AGAIN:
			seat_join(seat);
			break;
		case PLAYER_CHOOSING:
			seat_choose_character(seat, slot);
			break;
		case PLAYER_PLAYING:
			seat_playing(seat, slot);
			break;
		case PLAYER_CONTINUE_COUNTDOWN:
			seat_continue_countdown(seat, slot);
			break;
		case PLAYER_GAME_OVER:
			seat_game_over(seat, slot);
			break;
		}
	}
}

/* A seat out of the game: a credit (its slot's own with separate coin slots) lets it join. */
void seat_out(uint8_t seat, const struct coin_slot *slot)
{
	game.play_statuses[seat] = PLAY_STATUS_OUT;
	if (game.separate_coin_slots ? slot->own_credits != 0 : game.credits != 0)
		game.player_variables[seat].state = PLAYER_JOIN;
}

/* Puts the score a seat left in the high scores, if it is one of them, with the initials its character entered. */
static void seat_keep_last_score(uint8_t seat)
{
	uint16_t last_score = game.player_variables[seat].score;

	game.new_high_score_points = last_score;
	game.player_variables[seat].score = 0;
	if (!high_score_rank(last_score))
		return;
	uint8_t character = game.seats.chosen_characters[seat];
	const struct player *player = player_records[character];
	game.new_high_score_player = character;
	game.new_high_score_initial_1 = player->initial_1;
	game.new_high_score_initial_2 = player->initial_2;
	game.new_high_score_initial_3 = player->initial_3;
	insert_high_score(game.high_score_place_found);
}

/* A seat that may join: start, with a credit, has it choose its character, from the one it had last or the next one free, for 5
   seconds; the last score of one who does not go on with its game goes into the high scores first. */
void seat_join(uint8_t seat)
{
	game.play_statuses[seat] = PLAY_STATUS_OUT;
	if (!game.separate_coin_slots && game.credits == 0)
	{
		game.player_variables[seat].state = PLAYER_OUT;
		return;
	}
	if (!(game.seats.inputs[seat].pressed & BUTTON_START))
		return;
	if (!game.separate_coin_slots)
		game.credits--;
	game.player_gauges[seat].seconds = 0;
	game.player_gauges[seat].game_over_frames = 0;
	game.player_gauges[seat].frames = 0;
	if (game.player_variables[seat].state != PLAYER_JOIN_AGAIN)
		seat_keep_last_score(seat);
	uint8_t character = game.seats.chosen_characters[seat];
	for (uint8_t tries_left = 4; tries_left != 0; tries_left--)
	{
		if (!((game.players_playing | game.seats.characters_taken) & 1 << character))
			break;
		character = (character + 1) % 4;
	}
	game.seats.characters[seat] = character;
	game.seats.characters_taken |= 1 << character;
	game.player_gauges[seat].seconds = 5;
	game.player_gauges[seat].frames = 0;
	game.play_statuses[seat] = PLAY_STATUS_CONTINUING;
	game.player_variables[seat].state = PLAYER_CHOOSING;
}

/* Moves a seat's cursor to the next character that is free, to one side or the other, with a sound. */
static void seat_move_cursor(uint8_t seat, int8_t step)
{
	uint8_t character = game.seats.characters[seat];

	queue_sound(SOUND_CURSOR);
	game.seats.characters_taken &= ~(1 << character);
	do
		character = (character + step) & 3;
	while (game.seats.characters_taken & 1 << character);
	game.seats.characters_taken |= 1 << character;
	game.seats.characters[seat] = character;
}

/* A seat starts playing with the character it has its cursor on: the character's colours and its voice, a full life and the
   lives of a credit, or of all its slot has. */
static void seat_take_character(uint8_t seat, struct coin_slot *slot)
{
	uint8_t character = game.seats.characters[seat];

	request_palette_effect(character + 0x49);
	queue_sound(SOUND_CHARACTER_CHOSEN + character);
	game.players_playing |= 1 << character;
	game.seats.playing |= 1 << seat;
	game.play_statuses[seat] = PLAY_STATUS_PLAYING;
	game.player_variables[seat].state = PLAYER_PLAYING;
	game.seats.chosen_characters[seat] = character;
	/* (the original has the seat of the character from a place it takes for another's: the colours of a cell of the text's layer.
	   It is right again at the next frame: game_mode_frame) */
	game.seats.of_characters[character] = cell_colours(LAYER_TEXT, 9, seat * 4 + 1);
	const struct player *player = player_records[character];
	*player_life_of(player) = 40;
	player_object_of(player)->vitality = 40;
	if (game.separate_coin_slots)
		player_turn_credits_into_lives(player, slot);
	else
		*player_lives_of(player) += game.lives_per_credit;
}

/* A seat choosing its character, on the screen of the game's start or by its gauge as it joins later (there with a count of its
   own): the joystick moves its cursor over the characters that are free, and a button, or the end of the count, takes the one it
   is on. */
void seat_choose_character(uint8_t seat, struct coin_slot *slot)
{
	struct player_counters *count = &game.player_gauges[seat];

	game.play_statuses[seat] = PLAY_STATUS_CONTINUING;
	if (!game.gauges_shown)
		return;
	if (game.game_mode != MODE_GAME || game.game_step != STEP_PORTRAITS)
	{
		if (++count->frames == 60)
		{
			if (count->seconds == 0)
			{
				seat_take_character(seat, slot);
				return;
			}
			count->seconds--;
			count->frames = 0;
		}
	}
	uint8_t pressed = game.seats.inputs[seat].pressed;
	if (pressed & BUTTONS_ATTACK_JUMP)
		seat_take_character(seat, slot);
	else if (pressed & JOYSTICK_LEFT)
		seat_move_cursor(seat, -1);
	else if (pressed & JOYSTICK_RIGHT)
		seat_move_cursor(seat, 1);
}

/* A seat playing: when its character's lives run out the character is free again and the seat's count to continue starts, 20
   seconds that the continue screen shows; with separate coin slots its slot's credits add lives. */
void seat_playing(uint8_t seat, struct coin_slot *slot)
{
	uint8_t character = game.seats.characters[seat];

	game.play_statuses[seat] = PLAY_STATUS_PLAYING;
	if (*player_lives_of(player_records[character]) == 0)
	{
		game.players_playing &= ~(1 << character);
		game.seats.characters_taken &= ~(1 << character);
		game.seats.playing &= ~(1 << seat);
		game.continue_player = seat;
		game.player_gauges[seat].seconds = 20;
		game.player_gauges[seat].game_over_frames = 0;
		game.player_gauges[seat].frames = 0;
		game.continue_seconds = 20;
		game.continue_frames = 0;
		game.seats.characters[seat] = NO_CHARACTER;
		game.play_statuses[seat] = PLAY_STATUS_OUT;
		game.player_variables[seat].state = PLAYER_CONTINUE_COUNTDOWN;
		return;
	}
	if (game.separate_coin_slots && slot->own_credits != 0)
		player_turn_credits_into_lives(player_records[character], slot);
}

/* A seat whose character's lives ran out: a credit lets it join again; else its count loses a second each 60 frames while the
   gauges are shown, and when it would go below 0 it is game over. */
void seat_continue_countdown(uint8_t seat, struct coin_slot *slot)
{
	struct player_counters *count = &game.player_gauges[seat];

	game.play_statuses[seat] = PLAY_STATUS_OUT;
	if (game.separate_coin_slots ? slot->own_credits != 0 : game.credits != 0)
	{
		game.player_variables[seat].state = PLAYER_JOIN_AGAIN;
		return;
	}
	if (!game.gauges_shown || ++count->frames != 60)
		return;
	count->frames = 0;
	if (count->seconds != 0)
	{
		count->seconds--;
		return;
	}
	slot->credit_given = false;
	game.player_variables[seat].state = PLAYER_GAME_OVER;
}

/* A seat's game over: 192 frames during which a credit still lets it in, then it is out of the game. */
void seat_game_over(uint8_t seat, const struct coin_slot *slot)
{
	struct player_counters *count = &game.player_gauges[seat];

	game.play_statuses[seat] = PLAY_STATUS_OUT;
	if (++count->game_over_frames < 0xC0)
	{
		seat_out(seat, slot);
		return;
	}
	count->game_over_frames = 0;
	count->frames = 0;
	game.player_variables[seat].state = PLAYER_OUT;
}

/* Finds the seat of each character, at each frame, by the characters the seats have. */
void find_seats_of_characters(void)
{
	memset(game.seats.of_characters, NO_SEAT, sizeof(game.seats.of_characters));
	for (uint8_t seat = 0; seat < SEATS; seat++)
		if (game.seats.characters[seat] != NO_CHARACTER)
			game.seats.of_characters[game.seats.characters[seat]] = seat;
}
