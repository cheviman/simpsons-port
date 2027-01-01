/**
 *    Name:        bonus/wake_up.c
 *    Description: bonus 2: wake up (the step after stage 6), yelling to fill a level
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    01-01-2027
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (Konami, 1991), decompiled into C by tools/decompile.py with the names of
 *    symbols.txt.
 */
#include "game.h"

/* The second bonus's introduction: starts its music. */
void bonus_2_start_music(void)
{
	queue_sound(SONG_BONUS_START);
	game.bonus_2_state++;
}

/* Bonus 2's introduction: the title and the camera's pan, then the first player in the game is put in
   the middle to show how it goes. */
void bonus_2_intro_set_up(void)
{
	bonus_title(1);
	if (!bonus_pan())
		return;
	bonus_keep_backdrop();
	uint8_t player_number = bonus_first_player_in_game();
	if (player_number & 0x80)
	{
		game.bonus_2_state++;
		return;
	}
	game.bonus_2_player_number = player_number;
	game.bonus_2_player_bits = 0xF;
	struct object *object = &game.objects[0];
	bonus_2_put_player(object);
	object->parameter = 1;
	bonus_2_move_player(168 - game.objects[0].x, false);
	bonus_2_move_player(40, true);
	object->attributes = OBJECT_PRIORITY_3;
	game.bonus_2_state++;
}

/* Bonus 2: moves the first player's object and its two partners by an amount, across or up. */
void bonus_2_move_player(uint16_t amount, bool up)
{
	if (up)
	{
		game.objects[0].z += amount;
		game.objects[1].z += amount;
		game.objects[22].z += amount;
	}
	else
	{
		game.objects[0].x += amount;
		game.objects[1].x += amount;
		game.objects[22].x += amount;
	}
}

/* Bonus 2's introduction: the shown player yells on its own, its presses of attack drawn at random,
   while the hints blink. */
void bonus_2_intro_try(void)
{
	bonus_blink_hints();
	bonus_title(1);
	game.bonus_2_player_number = 0;
	uint8_t controls = game.player_controls[0].pressed;
	uint8_t bit = 0;
	bonus_2_player(&game.objects[0], &controls, &bit);
}

/* Bonus 2's contest: puts the four players, shows READY and sets the timer to 10 seconds. */
void bonus_2_set_up(void)
{
	if (game_rules.choose_character)
		bonus_number_characters();
	struct object *player_object = &game.objects[0];

	game.bonus_2_player_bits = game.players_playing;
	for (game.bonus_2_player_number = 0; game.bonus_2_player_number < 4; game.bonus_2_player_number++)
	{
		bonus_2_put_player(player_object);
		player_object = player_object + 2;
	}
	game.player_variables[0].entry_status = 0;
	game.player_variables[1].entry_status = 0;
	game.player_variables[2].entry_status = 0;
	game.player_variables[3].entry_status = 0;
	bonus_2_all_players(NULL, NULL);
	game.bonus_2_state = BONUS_2_COUNTDOWN;
	game.bonus_2_timer = 100;
	bonus_show_ready();
	game.bonus_seconds = 10;
	if (!game_rules.bonus_details)
	{
		game.bonus_draw_x = 224;
		game.bonus_draw_y = 184;
	}
	bonus_2_draw_sign();
	bonus_draw_timer();
	bonus_2_show_portraits();
}

/* Bonus 2: puts a player's portrait, its level meter and the sign beside it (another one for an absent
   player). */
void bonus_2_put_player(struct object *player)
{
	player->flags = OBJECT_SHOWN;
	player[1].flags = OBJECT_SHOWN;
	player[22].flags = OBJECT_SHOWN;
	player->kind = game.bonus_2_player_number + 0xA;
	player[1].kind = player->kind;
	player->animation = ANIMATION_RESTART | 8;
	player[1].animation = ANIMATION_RESTART | 17;
	player->x = bonus_2_portrait_x();
	player->y = 0xC0;
	game.bonus_2_meter_offset = 0;
	uint16_t placed_x = bonus_2_place_meter(player);
	player[22].kind = KIND_SCREEN_PIECES;
	player[22].x = placed_x + bonus_2_side_object_x_offsets[game.bonus_2_player_number];
	player[22].y = 0x90;
	player[22].z = 0x30;
	player[22].animation = ANIMATION_RESTART | 8;
	uint8_t player_bits_before = game.bonus_2_player_bits;
	game.bonus_2_player_bits = player_bits_before >> 1;
	if (!(player_bits_before & 1))
		player[22].animation = ANIMATION_RESTART | 69;
	player[22].bonus_2.sign_kept_animation = player[22].animation;
}

/* The second bonus's contest: waits 100 frames with the players reacting, then starts the music and the
   yelling. */
void bonus_2_countdown(void)
{
	bonus_2_all_players(NULL, NULL);
	if (--game.bonus_2_timer == 0)
	{
		queue_sound(SONG_BONUS_2);
		game.bonus_2_state = BONUS_2_YELL;
	}
	bonus_2_show_portraits();
}

/* Bonus 2's contest: the players yell to fill their levels while the time runs; when a level is full or
   the time is up, the results' music. */
void bonus_2_yell(void)
{
	bonus_show_go();
	if (bonus_2_all_players(NULL, NULL) || bonus_timer_tick())
	{
		queue_sound(SONG_BONUS_END);
		game.bonus_2_state = BONUS_2_RESULTS;
		game.bonus_2_timer = 40;
	}
	else
	{
		game.bonus_draw_x = 224;
		game.bonus_draw_y = 184;
		bonus_draw_timer();
	}
	bonus_2_show_portraits();
}

/* Bonus 2's end: shows the results; when they are done, the players take their end pose. */
void bonus_2_results(void)
{
	if (game.bonus_2_timer != 0)
		game.bonus_2_timer--;
	bonus_2_all_players(NULL, NULL);
	if (bonus_results())
	{
		game.bonus_2_state = BONUS_2_END;
		game.bonus_2_timer = game_rules.bonus_details ? 20 : 10;
		game.objects[0].parameter = 6;
		game.objects[2].parameter = 6;
		game.objects[4].parameter = 6;
		game.objects[6].parameter = 6;
	}
	bonus_2_show_portraits();
}

/* Bonus 2's last state: after a wait, gives each player in first place with points 20 health, up to 40,
   and goes on to the step's next part. */
void bonus_2_end(void)
{
	uint8_t step_offset = 0, step_countdown = 0;

	bonus_2_all_players(&step_offset, &step_countdown);
	if (--game.bonus_2_timer == 0)
	{
		bonus_reward_winners();
		game.step_phase++;
		game.step_subphase = step_offset;
		game.step_countdown = step_countdown;
	}
	bonus_2_show_portraits();
}

/* Bonus 2: shows the players' portraits along the bottom. */
void bonus_2_show_portraits(void)
{
	game.bonus_draw_x = 120;
	game.bonus_draw_y = 168;
	game.portrait_animation = ANIMATION_RESTART | 16;
	bonus_show_player_portraits();
}

/* Bonus 2: runs each player's reactions with its presses, until one has filled its level (true). */
bool bonus_2_all_players(uint8_t *p_last_controls, uint8_t *p_bit)
{
	game.bonus_2_player_number = 0;
	uint8_t controls = game.player_controls[0].pressed;
	uint8_t bit = 1;
	bool level_full = bonus_2_player(&game.objects[0], &controls, &bit);
	if (!level_full)
	{
		game.bonus_2_player_number = 1;
		controls = game.player_controls[1].pressed;
		bit = 2;
		level_full = bonus_2_player(&game.objects[2], &controls, &bit);
		if (!level_full)
		{
			game.bonus_2_player_number = 2;
			controls = game.player_controls[2].pressed;
			bit = 4;
			level_full = bonus_2_player(&game.objects[4], &controls, &bit);
			if (!level_full)
			{
				game.bonus_2_player_number = 3;
				controls = game.player_controls[3].pressed;
				bit = 8;
				level_full = bonus_2_player(&game.objects[6], &controls, &bit);
			}
		}
	}
	if (p_last_controls != NULL)
		*p_last_controls = controls;
	if (p_bit != NULL)
		*p_bit = bit;
	return level_full;
}

/* The second bonus, one player: takes its presses (an absent player presses at random), plays the sign's
   sound on its marked frame and runs its reaction. */
bool bonus_2_player(struct object *player, uint8_t *p_controls, uint8_t *p_bit)
{
	uint8_t bit = *p_bit;
	uint8_t controls = *p_controls;

	game.bonus_2_meter_offset = 0;
	player->player.controls_pressed = controls;
	if (player[14].bonus_results.look != 3)
	{
		player->player.controls_pressed = 0;
		if ((((player->kind - 0xA) ^ random_byte()) & 0xF) < (game_rules.bonus_details ? 3 : 2))
			player->player.controls_pressed = BUTTON_ATTACK;
	}
	if (player[22].animation_flags & ANIMATION_MARK)
	{
		controls = 0x49;
		bit = 0;
		queue_sound(SOUND_BONUS_2_SHAKE);
	}
	bool level_full = false;
	switch (player->bonus_2.reaction & 0x7F)
	{
	case BONUS_2_WAIT_START:
		bonus_2_wait_start(player);
		level_full = false;
		controls = 0;
		break;
	case BONUS_2_LEVEL:
		level_full = bonus_2_level(player, &controls, &bit);
		break;
	case BONUS_2_NOT_FULL:
	case BONUS_2_NOT_FULL_2:
	case BONUS_2_NOT_FULL_3:
	case BONUS_2_NOT_FULL_4:
		bonus_2_not_full();
		level_full = false;
		controls = 0;
		break;
	case BONUS_2_END_POSE:
		level_full = bonus_2_end_pose(player, &controls, &bit);
		break;
	case BONUS_2_FULL:
		bonus_2_full(player);
		level_full = false;
		controls = 0;
		break;
	case BONUS_2_SHAKE:
		level_full = bonus_2_shake(player, &controls, &bit);
		break;
	case BONUS_2_SQUASH:
		level_full = bonus_2_squash(player, &controls, &bit);
		break;
	case BONUS_2_METER_JUMPS:
		level_full = bonus_2_meter_jumps(player, &controls, &bit);
		break;
	case BONUS_2_BOUNCE:
		level_full = bonus_2_bounce(player, &controls, &bit);
		break;
	}
	*p_controls = controls;
	*p_bit = bit;
	return level_full;
}

/* Bonus 2: a player waits for the yelling to start. */
void bonus_2_wait_start(struct object *player)
{
	if (game.bonus_2_state == BONUS_2_YELL)
		player->bonus_2.reaction = BONUS_2_LEVEL;
}

/* Bonus 2: a player's end pose. */
bool bonus_2_end_pose(struct object *player, uint8_t *p_controls, uint8_t *p_bit)
{
	player->bonus_2.reaction++;
	player->bonus_2.level = 92 * 256;
	if (player[14].bonus_2.result_place == 1)
	{
		player->animation = ANIMATION_RESTART | 10;
		player[22].animation = player[22].bonus_2.sign_kept_animation + 2;
	}
	return bonus_2_level(player, p_controls, p_bit);
}

/* Bonus 2: a player whose level is full: its meter shows it. */
void bonus_2_full(struct object *player)
{
	uint8_t roll = random_byte() + player->kind;

	if (roll == 0)
		player[1].animation = ANIMATION_RESTART | 11;
	bonus_2_not_full();
}

/* Bonus 2: a reaction to yelling: the player shakes from side to side. */
bool bonus_2_shake(struct object *player, uint8_t *p_controls, uint8_t *p_bit)
{
	if (--player->bonus_2.reaction_time == 0)
	{
		player->bonus_2.reaction = BONUS_2_LEVEL;
		player->x = bonus_2_portrait_x();
		player[22].animation = player[22].bonus_2.sign_kept_animation;
	}
	else
	{
		player->x = bonus_2_portrait_x() + bonus_2_shake_x_offsets[player->bonus_2.reaction_time / 2];
		player->animation |= ANIMATION_RESTART;
	}
	return bonus_2_level(player, p_controls, p_bit);
}

/* Bonus 2: a reaction to yelling: the player squashes and stretches, once its level is past 48 of the 84
   that fill it. */
bool bonus_2_squash(struct object *player, uint8_t *p_controls, uint8_t *p_bit)
{
	if (--player->bonus_2.reaction_time == 0)
	{
		player->bonus_2.reaction = BONUS_2_LEVEL;
		player->x = bonus_2_portrait_x();
		player[22].animation = player[22].bonus_2.sign_kept_animation;
	}
	else
	{
		int8_t level = player->bonus_2.level >> 8;

		if (level > 48)
		{
			player->flags = OBJECT_SHOWN | OBJECT_ZOOMED;
			player[1].flags = OBJECT_SHOWN | OBJECT_ZOOMED;
			uint8_t zoom_index = player->bonus_2.reaction_time / 2;
			player->zoom_y = bonus_2_squash_zooms_y[zoom_index];
			player->zoom_x = bonus_2_squash_zooms_x[zoom_index];
			player[1].zoom_x = player->zoom_x;
			player[1].zoom_y = player->zoom_y;
		}
	}
	return bonus_2_level(player, p_controls, p_bit);
}

/* Bonus 2: a reaction to yelling: the level meter moves aside, once the level is past 72 of the 84 that
   fill it. */
bool bonus_2_meter_jumps(struct object *player, uint8_t *p_controls, uint8_t *p_bit)
{
	if (--player->bonus_2.reaction_time == 0)
	{
		player->bonus_2.reaction = BONUS_2_LEVEL;
		player->x = bonus_2_portrait_x();
		player[22].animation = player[22].bonus_2.sign_kept_animation;
	}
	else
	{
		int8_t level = player->bonus_2.level >> 8;

		if (level > 72)
		{
			uint8_t jump_step = player->bonus_2.reaction_time / 2;

			game.bonus_2_meter_offset = bonus_2_level_object_x_moves[jump_step + game.bonus_2_player_number * 8];
			if (jump_step == 7)
				player->animation = ANIMATION_RESTART | 9;
		}
	}
	return bonus_2_level(player, p_controls, p_bit);
}

/* Bonus 2: a reaction to yelling: the player bounces up and down, once its level is past 24 of the 84
   that fill it. */
bool bonus_2_bounce(struct object *player, uint8_t *p_controls, uint8_t *p_bit)
{
	if (--player->bonus_2.reaction_time == 0)
	{
		player->bonus_2.reaction = BONUS_2_LEVEL;
		player->x = bonus_2_portrait_x();
		player[22].animation = player[22].bonus_2.sign_kept_animation;
	}
	else
	{
		int8_t level = player->bonus_2.level >> 8;

		if (level > 24)
		{
			player->y = 192 + (((player->bonus_2.reaction_time & 2) << 2) - 4);
			player->animation |= ANIMATION_RESTART;
		}
	}
	return bonus_2_level(player, p_controls, p_bit);
}

/* Bonus 2: a player's level: shows it on the meter; it falls each frame, a press raises it and sometimes
   starts a reaction, and a long silence drops it. True when it is full. */
bool bonus_2_level(struct object *player, uint8_t *p_controls, uint8_t *p_bit)
{
	bonus_2_place_meter(player);
	uint8_t level_quarter = player->bonus_2.level >> 10;
	player[1].animation = level_quarter / 4 - 111;
	bool level_full;
	uint8_t controls, bit;
	if (level_quarter <= 20)
	{
		uint8_t wake_up_state = game.bonus_2_state;

		if (wake_up_state == BONUS_2_INTRO_TRY || wake_up_state == BONUS_2_YELL)
		{
			if (player->bonus_2.level < 8)
				player->bonus_2.level = 0;
			else
				player->bonus_2.level -= 8;
			if (!(player->player.controls_pressed & BUTTONS_ATTACK_JUMP))
			{
				if (player->bonus_2.quiet_frames == 15)
				{
					if (player->bonus_2.level < 176)
					{
						player->bonus_2.level = 0;
						player->bonus_2.quiet_frames = 0;
					}
					else
						player->bonus_2.level -= 176;
				}
				else
					player->bonus_2.quiet_frames++;
				bonus_2_not_full();
				level_full = false;
				controls = 0;
				bit = player->bonus_2.level;
			}
			else
			{
				player->bonus_2.level += 384;
				uint8_t level = player->bonus_2.level;
				player->bonus_2.quiet_frames = 0;
				if (player->bonus_2.reaction < BONUS_2_NOT_FULL_2)
				{
					level &= 3;
					if (level == 0)
					{
						level = 16;
						player->bonus_2.reaction = (random_byte() >> 6) + 8;
						player->bonus_2.reaction_time = 16;
						player->animation = ANIMATION_RESTART | 8;
						player[22].animation = player[22].bonus_2.sign_kept_animation + 1;
						player->y = 192;
					}
				}
				bit = level;
				bonus_2_not_full();
				level_full = false;
				controls = 0;
			}
		}
		else
		{
			bit = level_quarter;
			bonus_2_not_full();
			level_full = false;
			controls = 0;
		}
	}
	else
	{
		uint8_t reaction = player->bonus_2.reaction;

		if (reaction < BONUS_2_SHAKE)
		{
			level_quarter = 7;
			player->bonus_2.reaction = BONUS_2_FULL;
		}
		level_full = true;
		controls = ~reaction;
		bit = level_quarter;
	}
	*p_controls = controls;
	*p_bit = bit;
	return level_full;
}

/* Bonus 2: a player's state that only says its level is not full. */
void bonus_2_not_full(void)
{
}

/* Bonus 2: the x of the current player's portrait (the middle while it shows how it goes). */
uint16_t bonus_2_portrait_x(void)
{
	if (game.bonus_2_state != BONUS_2_INTRO_TRY)
		return bonus_2_player_x[bonus_place_of(game.bonus_2_player_number)];
	return 168;
}

/* Bonus 2: places a player's level meter beside its portrait. */
uint16_t bonus_2_place_meter(struct object *player)
{
	player[1].x = player->x + bonus_2_level_object_offsets[player->kind].dx + game.bonus_2_meter_offset;
	player[1].y = player->y - 2;
	player[1].z = player->z + bonus_2_level_object_offsets[player->kind].dz;
	return player[1].x;
}

/* Does nothing: the sign that would go with bonus 2 (unused_bonus_2_put_sign, right after it) is not
   put. */
void bonus_2_draw_sign(void)
{
	if (game_rules.bonus_details)
		print_big_text(bonus_time_text, 0);
}

/* Unused: would put a sign 40 pixels left of the bonus screen's drawing position. */
void unused_bonus_2_put_sign(void)
{
	game.objects[31].flags = OBJECT_SHOWN;
	game.objects[31].x = game.bonus_draw_x - 40;
	game.objects[31].y = 160;
	game.objects[31].z = game.bonus_draw_y;
	game.objects[31].kind = KIND_SCREEN_PIECES;
	game.objects[31].animation = ANIMATION_RESTART | 15;
}

/* Unused: a bare return. */
void unused_bonus_rts(void)
{
}

/* Unreached: would take the sign of unused_bonus_2_put_sign off. */
void unreached_bonus_clear_sign(void)
{
	game.objects[31].flags = OBJECT_FREE;
}
