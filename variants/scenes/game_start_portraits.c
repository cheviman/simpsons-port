/**
 *    Name:        scenes/game_start_portraits.c
 *    Description: the screen of the game's start where the two seats choose their characters, over the four portraits
 *    Version:     0.1.0
 *    Created:     31-12-2026
 *    Modified:    31-12-2026
 *    Author:      Sebastian Toyos
 *
 *    The 2 players versions' (simpsons2p, simpsons2pj), written from their decompiled C.
 */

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
			/* (the original takes one more of its two decimal digits) */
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
