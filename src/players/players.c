/**
 *    Name:        players/players.c
 *    Description: the four players run each frame with their controls, and how a player joins the stage
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    01-01-2027
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (Konami, 1991), decompiled into C by tools/decompile.py with the names of
 *    symbols.txt.
 */
#include "game.h"

/* Runs the four players with their controls, adding up their scroll requests; when they are asked to
   stop (at a stage's end or for a scene), once all four stand idle, says so and removes what they carry. */
void CONSOLE_ORIGINAL(player_run_all)(void)
{
	game.players_idle_count = 0;
	game.heavy_object_workers = 0;
	game.players_push_y = 0;
	uint8_t buttons_now = game.player_controls[0].now;
	uint8_t pressed_buttons = game.player_controls[0].pressed;
	game.running_player_values = &game.player_variables[0];
	player_run(&game.player_variables[0], buttons_now, pressed_buttons, &game.objects[0], 1, 0);
	buttons_now = game.player_controls[1].now;
	pressed_buttons = game.player_controls[1].pressed;
	game.running_player_values = &game.player_variables[1];
	player_run(&game.player_variables[1], buttons_now, pressed_buttons, &game.objects[2], 2, 1);
	buttons_now = game.player_controls[2].now;
	pressed_buttons = game.player_controls[2].pressed;
	game.running_player_values = &game.player_variables[2];
	player_run(&game.player_variables[2], buttons_now, pressed_buttons, &game.objects[4], 4, 2);
	buttons_now = game.player_controls[3].now;
	pressed_buttons = game.player_controls[3].pressed;
	game.running_player_values = &game.player_variables[3];
	player_run(&game.player_variables[3], buttons_now, pressed_buttons, &game.objects[6], 8, 3);
	game.players_all_idle = 0;
	if (game.players_stop_request)
	{
		uint8_t idle_players = game.players_idle_count;

		if (idle_players != 4)
			return;
		game.players_all_idle = idle_players;
		struct object *player = &game.objects[0];
		for (uint8_t players_left = 4; players_left != 0; players_left--)
		{
			if (player->flags != OBJECT_FREE)
			{
				if (holds_object(player))
					player->player.held->flags = OBJECT_FREE;
			}
			player = player + 2;
		}
	}
}

/* Runs one player: brings one that is not in yet in (full life unless it comes back from a story scene),
   jumping in, dropping from above or blinking, and else takes its controls and runs its state. */
void player_run(struct player_values *record, uint8_t buttons_now, uint8_t pressed_buttons, struct object *player, uint8_t bit, uint8_t number)
{
	if (!(bit & game.players_playing))
	{
		game.players_idle_count++;
		return;
	}
	if (record->entry_status == 0)
	{
		if (game.players_all_idle)
		{
			game.players_idle_count++;
			return;
		}
		uint8_t status = player->player.status;
		player->animation = ANIMATION_RESTART;
		clear_object_doings(player);
		player->player.status = status;
		if (!(status & 2))
		{
			player->attributes = 0;
			player->vitality = 40;
			record->kept_life = 40;
		}
		player->shadow_player |= number << 4;
		player[1].shadow_player = player->shadow_player;
		player->vitality = record->kept_life;
		record->entry_status = 1;
		if (player->player.status & 2)
		{
			player_start_blinking(player);
			player_entered(player);
			return;
		}
		uint8_t scene_number = game.scene;
		if (scene_number == SCENE_CEMETERY || scene_number == SCENE_STAGE_8)
		{
			player_start_drop_in(player);
			return;
		}
		player->y = 184;
		for (uint8_t entry_tries_left = 4; entry_tries_left != 0; entry_tries_left--)
		{
			if (!player_find_entry_floor(player))
			{
				player_start_jump_in(player);
				return;
			}
			player->y -= 8;
		}
		player->y = 184;
		for (uint8_t entry_tries_left = 9; entry_tries_left != 0; entry_tries_left--)
		{
			if (!player_find_entry_floor(player))
			{
				player_start_jump_in(player);
				return;
			}
			player->y += 8;
		}
		player_start_drop_in(player);
		return;
	}
	if (!game.players_stop_request)
	{
		player->player.controls = buttons_now;
		player->player.controls_pressed = pressed_buttons;
		player_run_state(player);
		return;
	}
	if (player->player.blink_frames != 0)
	{
		player->player.blink_frames = 0;
		player->flags = OBJECT_SHOWN;
	}
	player[1].flags = OBJECT_FREE;
	player[1].animation_flags |= ANIMATION_ENDED;
	player->player.controls = 0;
	player->player.controls_pressed = 0;
	if (player->player.teamed >= 0)
	{
		player_run_state(player);
		return;
	}
	struct object *partner_object = player->player.partner;
	player_team_split(partner_object, player);
	player->player.state_frames = 0;
	partner_object->player.state_frames = 0;
	player_run_state(player);
}

/* Has the player come in falling from above, over the first place with a floor: to the left of where it comes in, then to the right as
   far as the floor's map goes round, and then the same in the next row, nearer. (The arcade never came out of a row with none.) */
void player_start_drop_in(struct object *player)
{
	int8_t drop_offset = player->kind * 32;

	game.player_drop_x = drop_offset + 208;
	player->z = 208;
	for (uint8_t row = 0; row < LAYER_ROWS; row++)
	{
		player->x = game.player_drop_x;
		player->y = 192 - 8 * row;
		for (uint8_t entry_tries_left = 8; entry_tries_left != 0; entry_tries_left--)
		{
			if (floor_ahead(player) != 0xFF)
			{
				player_drop_in_here(player);
				return;
			}
			player->x -= 16;
		}
		player->x = game.player_drop_x;
		for (uint8_t entry_tries_left = LAYER_COLUMNS / 2; entry_tries_left != 0; entry_tries_left--)
		{
			player->x += 16;
			if (floor_ahead(player) != 0xFF)
			{
				player_drop_in_here(player);
				return;
			}
		}
	}
	player_drop_in_here(player);
}

/* Has the player fall in over the place it is at, with a sound. */
void player_drop_in_here(struct object *player)
{
	player->z_speed = -PIXELS(4);
	player->attributes = OBJECT_FACES_LEFT;
	player->player.player_state = PLAYER_DROP_IN;
	player->animation = ANIMATION_RESTART | 59;
	queue_sound(SOUND_PLAYER_COMES_IN);
	player_entered(player);
}

/* Looks for a way in at the player's depth, checking 8 places 8 pixels apart: reports a wall if one is
   met and keeps the highest floor. */
bool player_find_entry_floor(struct object *player)
{
	player->x = 64;
	game.entry_floor_height = 0;
	bool wall = false;
	for (uint8_t entry_places_left = 8; entry_places_left != 0; entry_places_left--)
	{
		int8_t floor_height;

		wall = player_floor_at_next_place(player, &floor_height);
		if (wall)
			return true;
		if (game.entry_floor_height < floor_height)
			game.entry_floor_height = floor_height;
		player->x += 8;
	}
	return wall;
}

/* Has the player come in jumping from the left. */
void player_start_jump_in(struct object *player)
{
	player->z = game.entry_floor_height + 32;
	player->z_speed = PIXELS(1);
	int8_t kind_offset = player->kind * 32;
	player->x = kind_offset - 16;
	player->x_speed = PIXELS(14);
	player->player.player_state = PLAYER_JUMP_IN;
	player->animation = ANIMATION_RESTART | 58;
	queue_sound(SOUND_PLAYER_COMES_IN);
	player_entered(player);
}

/* The player is in: its box and flags, then its state. */
void player_entered(struct object *player)
{
	player->flags = OBJECT_SHOWN | OBJECT_HITTABLE | OBJECT_INVULNERABLE;
	player->player.status &= ~2;
	player_reset_box(player);
	player->box_height = 24;
	player->box_dz = 24;
	player->player.state_frames++;
	player->damage = 0;
	player->attack = HIT_SEND_FLYING;
	player_run_state(player);
}

/* Runs the player's state. */
void player_run_state(struct object *player)
{
	if (player->player.frames_since_press >= 0 && player->player.frames_since_press < 14)
		player->player.frames_since_press++;
	switch (player->player.player_state)
	{
	case PLAYER_STAND:
		player_stand(player);
		return;
	case PLAYER_HOLDS_BALLOON:
	case PLAYER_KEEP_LIFE:
	case PLAYER_KEEP_LIFE_2:
	case PLAYER_KEEP_LIFE_3:
		player_keep_life(player);
		return;
	case PLAYER_JUMP:
		player_jump(player);
		return;
	case PLAYER_FALL:
		player_fall(player);
		return;
	case PLAYER_THROW_THROWABLE:
		player_throw_throwable(player);
		return;
	case PLAYER_THROW_OBSTACLE:
		player_throw_throwable(player);
		return;
	case PLAYER_BROOM_SWING:
		player_attack_move(player);
		return;
	case PLAYER_HAMMER_SWING:
		if (game_rules.player_balance)
			player_attack_move(player);
		else
			player_hammer_swing(player);
		return;
	case PLAYER_SLINGSHOT_SHOT:
		player_slingshot_shot(player);
		return;
	case PLAYER_ATTACK_1:
		player_attack_walking(player);
		return;
	case PLAYER_ATTACK_2:
		player_attack_walking(player);
		return;
	case PLAYER_ATTACK_3:
		player_attack_move(player);
		return;
	case PLAYER_ATTACK_FINISH:
		player_attack_move(player);
		return;
	case PLAYER_JUMP_KICK:
		player_jump_kick(player);
		return;
	case PLAYER_DROP_AFTER_CRASH:
	case PLAYER_CRASHED:
	case PLAYER_DROP_AFTER_CRASH_2:
		player_drop_after_crash(player);
		return;
	case PLAYER_FLUNG_AT_SCREEN:
		player_flung_at_screen(player);
		return;
	case PLAYER_WAIT_FOR_ANIMATION:
	case PLAYER_WAIT_FOR_ANIMATION_2:
	case PLAYER_WAIT_FOR_ANIMATION_3:
	case PLAYER_PICKS_UP:
	case PLAYER_WAIT_FOR_ANIMATION_4:
	case PLAYER_WAIT_FOR_ANIMATION_5:
	case PLAYER_WAIT_FOR_ANIMATION_6:
		player_wait_for_animation(player);
		return;
	case PLAYER_SQUASHED:
		player_squashed(player);
		return;
	case PLAYER_KNOCKED_FLYING:
		player_knocked_flying(player);
		return;
	case PLAYER_KNOCKED_DOWN:
		player_knocked_down(player);
		return;
	case PLAYER_LYING_DOWN:
		player_lying_down(player);
		return;
	case PLAYER_KNOCKED_UP:
	case PLAYER_KNOCKED_UP_2:
		player_knocked_up(player);
		return;
	case PLAYER_STUNNED:
	case PLAYER_STUNNED_2:
		player_stunned(player);
		return;
	case PLAYER_HELD:
		player_grabbed(player);
		return;
	case PLAYER_LOSE_LIFE:
		player_lose_life(player);
		return;
	case PLAYER_GAME_OVER_START:
		player_game_over_start(player);
		return;
	case PLAYER_GAME_OVER_RISE:
		player_game_over_rise(player);
		return;
	case PLAYER_GAME_OVER_END:
		player_game_over_end(player);
		return;
	case PLAYER_IDLE:
		player_keep_life(player);
		return;
	case PLAYER_JUMP_IN:
		player_jump_in(player);
		return;
	case PLAYER_DROP_IN:
		player_drop_in(player);
		return;
	case PLAYER_CHOOSE_ATTACK:
		player_choose_attack(player);
		return;
	case PLAYER_HOLD_POSE:
		player_hold_pose(player);
		return;
	case PLAYER_THROW_WEAPON_AWAY:
		player_throw_weapon_away(player);
		return;
	case PLAYER_WORK_HEAVY_OBJECT:
		player_work_heavy_object(player);
		return;
	case PLAYER_HEAVE_HEAVY_OBJECT:
		player_heave_heavy_object(player);
		return;
	case PLAYER_END_ON_ANIMATION:
		player_end_on_animation(player);
		return;
	case PLAYER_TEAM_READY:
		player_team_ready(player);
		return;
	case PLAYER_TEAM_START:
		player_team_start(player);
		return;
	case PLAYER_TEAM_MOVE:
		player_team_move(player);
		return;
	case PLAYER_TEAM_JUMP:
		player_team_jump(player);
		return;
	case PLAYER_TEAM_FALL:
		player_team_fall(player);
		return;
	case PLAYER_ATTACK_FALL:
	case PLAYER_ATTACK_FALL_2:
		player_attack_fall(player);
		return;
	case PLAYER_TEAM_THROWN:
		player_team_thrown(player);
		return;
	case PLAYER_TEAM_ATTACK_HOMER:
		player_team_attack_homer(player);
		return;
	case PLAYER_GRABBED_AND_HIT:
		player_grabbed_and_hit(player);
		return;
	case PLAYER_ESCAPE:
		player_escape(player);
		return;
	case PLAYER_STUCK_ON_SCREEN:
		player_stuck_on_screen(player);
		return;
	case PLAYER_SLIDE_DOWN_SCREEN:
		player_slide_down_screen(player);
		return;
	case PLAYER_PEEL_OFF_SCREEN:
		player_peel_off_screen(player);
		return;
	case PLAYER_NEXT_STATE_AT_ANIMATION_END:
		player_next_state_at_animation_end(player);
		return;
	case PLAYER_LAND_AT_ANIMATION_END:
		player_land_at_animation_end(player);
		return;
	}
}

/* Player state: when its animation ends, moves on to the next state and clears one of its flags;
   meanwhile takes its touches. */
void player_next_state_at_animation_end(struct object *object)
{
	if (object->animation_flags & ANIMATION_ENDED)
	{
		object->player.player_state++;
		object->flags &= ~OBJECT_INVULNERABLE;
	}
	player_take_touches(object);
}

/* Player state: lands the player when its animation ends; until then takes its touches. */
void player_land_at_animation_end(struct object *object)
{
	if (!(object->animation_flags & ANIMATION_ENDED))
	{
		player_take_touches(object);
		return;
	}
	player_land(object);
}

/* Runs each player's state: out, joining, playing, the continue's countdown, game over */
void update_players(void)
{
	if (game_rules.choose_character)
	{
		update_seats();
		return;
	}
	struct coin_slot *coin = &game.coin_slots[0];

	for (uint8_t player_counter = 0; player_counter < 4; player_counter++)
	{
		const struct player *player = player_records[player_counter];

		switch (*player_state_of(player))
		{
		case PLAYER_OUT:
			player_out(player, coin);
			break;
		case PLAYER_JOIN:
		case PLAYER_JOIN_AGAIN:
			player_join(player, coin);
			break;
		case PLAYER_PLAYING:
			player_playing(player, coin);
			break;
		case PLAYER_CONTINUE_COUNTDOWN:
			player_continue_countdown(player, coin);
			break;
		case PLAYER_GAME_OVER:
			player_game_over(player, coin);
			break;
		}
		coin = coin + 1;
	}
}

/* A player out of the game: not playing; a credit (its slot's own with separate coin slots) lets it join */
void player_out(const struct player *player, struct coin_slot *slot)
{
	*player_play_status_of(player) = PLAY_STATUS_OUT;
	if (game_settings.separate_coin_slots)
	{
		if (slot->own_credits != 0)
			*player_state_of(player) = PLAYER_JOIN;
		return;
	}
	if (game.credits != 0)
		*player_state_of(player) = PLAYER_JOIN;
}

/* Turns all the credits of the player's coin slot into lives, up to 255. */
static void player_turn_credits_into_lives(const struct player *player, struct coin_slot *slot)
{
	uint8_t new_lives = *player_lives_of(player);
	uint16_t coins = slot->own_credits;

	do
	{
		uint8_t lives_added = game_settings.lives_per_credit;
		uint8_t lives_before = new_lives;

		new_lives += lives_added;
		if (lives_before + lives_added > 0xFF)
			new_lives = 0xFF;
		coins--;
	} while (coins != 0);
	*player_lives_of(player) = new_lives;
	slot->own_credits = 0;
}

/* A player who may join: start or a button with a credit gives it its lives, its place in
   players_playing and a full life; a new player's last score goes into the high scores first; then it
   plays. */
void player_join(const struct player *player, struct coin_slot *slot)
{
	*player_play_status_of(player) = PLAY_STATUS_OUT;
	if (game_settings.separate_coin_slots)
	{
		if (!(*player_pressed_of(player) & BUTTONS_START_ATTACK_JUMP))
			return;
		player_turn_credits_into_lives(player, slot);
	}
	else
	{
		if (game.credits == 0)
		{
			*player_state_of(player) = PLAYER_OUT;
			return;
		}
		if (!(*player_pressed_of(player) & BUTTONS_START_ATTACK_JUMP))
			return;
		game.credits--;
		*player_lives_of(player) += game_settings.lives_per_credit;
	}
	game.players_playing |= player->bit;
	*player_life_of(player) = 40;
	player_object_of(player)->vitality = 40;
	player_countdown_of(player)->seconds = 0;
	player_countdown_of(player)->game_over_frames = 0;
	player_countdown_of(player)->frames = 0;
	if (*player_state_of(player) != PLAYER_JOIN_AGAIN)
	{
		uint16_t last_score = *player_score_of(player);

		game.new_high_score_points = last_score;
		*player_score_of(player) = 0;
		if (high_score_rank(last_score))
		{
			game.new_high_score_initial_1 = player->initial_1;
			game.new_high_score_initial_2 = player->initial_2;
			game.new_high_score_initial_3 = player->initial_3;
			game.new_high_score_player = player->number;
			insert_high_score(game.high_score_place_found);
		}
	}
	*player_play_status_of(player) = PLAY_STATUS_PLAYING;
	*player_state_of(player) = PLAYER_PLAYING;
}

/* A player playing: when its lives run out it leaves players_playing and its continue's countdown starts
   at 20 seconds, which the continue screen shows; with separate coin slots its slot's credits add lives. */
void player_playing(const struct player *player, struct coin_slot *slot)
{
	*player_play_status_of(player) = PLAY_STATUS_PLAYING;
	if (*player_lives_of(player) == 0)
	{
		game.players_playing &= ~player->bit;
		game.continue_player = player->number;
		player_countdown_of(player)->seconds = 0;
		player_countdown_of(player)->frames = 0;
		player_countdown_of(player)->seconds = 20;
		game.continue_seconds = 20;
		game.continue_frames = 0;
		*player_play_status_of(player) = PLAY_STATUS_CONTINUING;
		*player_state_of(player) = PLAYER_CONTINUE_COUNTDOWN;
		return;
	}
	if (!game_settings.separate_coin_slots || slot->own_credits == 0)
		return;
	player_turn_credits_into_lives(player, slot);
}

/* A player whose lives ran out: a credit lets it join again; else its countdown loses a second each 60
   frames while the gauges are shown, and when it would go below 0 it is game over. */
void player_continue_countdown(const struct player *player, struct coin_slot *slot)
{
	*player_play_status_of(player) = PLAY_STATUS_CONTINUING;
	if (game_settings.separate_coin_slots)
	{
		if (slot->own_credits != 0)
		{
			*player_play_status_of(player) = PLAY_STATUS_OUT;
			*player_state_of(player) = PLAYER_JOIN_AGAIN;
			return;
		}
	}
	else if (game.credits != 0)
	{
		*player_play_status_of(player) = PLAY_STATUS_OUT;
		*player_state_of(player) = PLAYER_JOIN_AGAIN;
		return;
	}
	if (game.gauges_shown)
	{
		struct player_counters *countdown = player_countdown_of(player);

		if (++countdown->frames == 60)
		{
			countdown->frames = 0;
			if (countdown->seconds != 0)
				countdown->seconds--;
			else
			{
				*player_credit_given_of(player) = 0;
				*player_play_status_of(player) = PLAY_STATUS_OUT;
				*player_state_of(player) = PLAYER_GAME_OVER;
			}
		}
	}
}

/* A player's game over: 192 frames during which a credit still lets it in, then it is out of the game. */
void player_game_over(const struct player *player, struct coin_slot *slot)
{
	*player_play_status_of(player) = PLAY_STATUS_OUT;
	slot->credit_given = false;
	player_countdown_of(player)->game_over_frames++;
	if (player_countdown_of(player)->game_over_frames < 0xC0)
	{
		player_out(player, slot);
		return;
	}
	player_countdown_of(player)->game_over_frames = 0;
	player_countdown_of(player)->frames = 0;
	*player_state_of(player) = PLAYER_OUT;
}

/* Counts the players in players_playing into player_count, at least 1. */
void CONSOLE_ORIGINAL(count_players_in_game)(void)
{
	game.player_count = 0;
	uint8_t playing_bits = game.players_playing;
	for (uint8_t players_left = 4; players_left != 0; players_left--)
	{
		if (playing_bits & 1)
			game.player_count++;
		playing_bits >>= 1;
	}
	if (game.player_count == 0)
		game.player_count++;
}

/* Outside the attract, gives the points of each beaten enemy to the player who beat it, through the
   score jobs */
void award_enemy_points(void)
{
	if (game.in_attract)
		return;
	struct object *object = &game.objects[14];
	for (uint8_t points_objects_left = 8; points_objects_left != 0; points_objects_left--)
	{
		uint8_t points = object->points;

		if ((points & 0x80) && !(points & 0x40))
		{
			uint8_t winner = (points & 0x30) >> 4;
			if (game_rules.choose_character)
				winner = game.seats.of_characters[winner];
			if (winner != NO_SEAT)
			{
				queue_job(winner + 3, points & 0xF);
				object->points = 0;
			}
		}
		object = object + 1;
	}
}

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
	if (game_settings.separate_coin_slots ? slot->own_credits != 0 : game.credits != 0)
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
	if (!game_settings.separate_coin_slots && game.credits == 0)
	{
		game.player_variables[seat].state = PLAYER_OUT;
		return;
	}
	if (!(game.seats.inputs[seat].pressed & BUTTON_START))
		return;
	if (!game_settings.separate_coin_slots)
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
	game.seats.of_characters[character] = seat;
	const struct player *player = player_records[character];
	*player_life_of(player) = 40;
	player_object_of(player)->vitality = 40;
	if (game_settings.separate_coin_slots)
		player_turn_credits_into_lives(player, slot);
	else
		*player_lives_of(player) += game_settings.lives_per_credit;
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
	if (game_settings.separate_coin_slots && slot->own_credits != 0)
		player_turn_credits_into_lives(player_records[character], slot);
}

/* A seat whose character's lives ran out: a credit lets it join again; else its count loses a second each 60 frames while the
   gauges are shown, and when it would go below 0 it is game over. */
void seat_continue_countdown(uint8_t seat, struct coin_slot *slot)
{
	struct player_counters *count = &game.player_gauges[seat];

	game.play_statuses[seat] = PLAY_STATUS_OUT;
	if (game_settings.separate_coin_slots ? slot->own_credits != 0 : game.credits != 0)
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
