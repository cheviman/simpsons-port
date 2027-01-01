/**
 *    Name:        players/second_sprite.c
 *    Description: each player's second sprite (balloons, thrown things)
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    01-01-2027
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (Konami, 1991), decompiled into C by tools/decompile.py with the names of
 *    symbols.txt.
 */
#include "game.h"

/* Runs each player's second sprite; with two or more players at the heavy object, moves them on to
   lifting it, and evens their up or down push. */
void CONSOLE_ORIGINAL(players_update_second_sprites)(void)
{
	player_second_sprite_run(&game.objects[0]);
	player_second_sprite_run(&game.objects[2]);
	player_second_sprite_run(&game.objects[4]);
	player_second_sprite_run(&game.objects[6]);
	if (game.heavy_object_workers >= 2)
	{
		struct object *player = &game.objects[0];

		for (uint8_t second_sprites_left = 4; second_sprites_left != 0; second_sprites_left--)
		{
			if (player->player.player_state == PLAYER_WORK_HEAVY_OBJECT)
			{
				player->player.player_state = PLAYER_HEAVE_HEAVY_OBJECT;
				player->player.state_timer = 15;
				struct object *held_object = player->player.held;
				held_object->state = 3;
				held_object->z = 32;
				player->animation = ANIMATION_RESTART | 75;
				player->flags = OBJECT_SHOWN;
				player->player.heavy_object_presses = 0;
			}
			player = player + 2;
		}
	}
	if (game.players_push_y == 0)
		return;
	if (game.players_push_y >= 0)
		game.players_push_y = PIXELS(2);
	else
		game.players_push_y = -PIXELS(2);
}

/* Runs a player's second sprite by its parameter (balloon, prompt, throw, fall and so on); when it is
   off or idle, only updates the player's class. */
void player_second_sprite_run(struct object *object)
{
	if (object[1].flags == OBJECT_FREE)
	{
		player_update_class(object);
		return;
	}
	switch (object[1].parameter)
	{
	case PLAYER_UPDATE_CLASS:
	case PLAYER_UPDATE_CLASS_2:
		player_update_class(object);
		return;
	case PLAYER_SECOND_SPRITE_BALLOON:
		player_second_sprite_balloon(object);
		return;
	case PLAYER_SECOND_SPRITE_START_BALLOON:
		player_second_sprite_start_balloon(object);
		return;
	case PLAYER_SECOND_SPRITE_BLINK:
		player_second_sprite_blink(object);
		return;
	case PLAYER_SECOND_SPRITE_PROMPT:
		player_second_sprite_prompt(object);
		return;
	case PLAYER_SECOND_SPRITE_START_PROMPT:
		player_second_sprite_start_prompt(object);
		return;
	case PLAYER_SECOND_SPRITE_WAIT_ANIMATION:
		player_second_sprite_wait_animation(object);
		return;
	case PLAYER_SECOND_SPRITE_FLY:
		player_second_sprite_fly(object);
		return;
	case PLAYER_SECOND_SPRITE_THROW_FAST:
		player_second_sprite_throw_fast(object);
		return;
	case PLAYER_SECOND_SPRITE_FLY_LEVEL:
		player_second_sprite_fly_level(object);
		return;
	case PLAYER_SECOND_SPRITE_THROW_SLOW:
		player_second_sprite_throw_slow(object);
		return;
	case PLAYER_SECOND_SPRITE_OVERHEAD:
		player_second_sprite_overhead(object);
		return;
	case PLAYER_SECOND_SPRITE_OFF:
		player_second_sprite_off(object);
		return;
	}
}

/* Puts the second sprite over the player's head */
void player_second_sprite_follow(struct object *object)
{
	object[1].x = object->x;
	object[1].y = object->y - 64;
	object[1].z = object->z + 128;
}

/* Gives the second sprite the player's speeds */
void player_second_sprite_match_speeds(struct object *object)
{
	object[1].x_speed = object->x_speed;
	object[1].y_speed = object->y_speed;
	object[1].z_speed = object->z_speed;
}

/* Holds the second sprite above the player at its character's height */
void player_second_sprite_overhead(struct object *object)
{
	object[1].x = object->x;
	object[1].y = object->y - 127;
	object[1].z = object->z + player_overhead_heights[object->kind] + 127;
	player_second_sprite_match_speeds(object);
	player_update_class(object);
}

/* Throws the second sprite fast, at 10 pixels a frame. */
void player_second_sprite_throw_fast(struct object *object)
{
	object[1].flags = OBJECT_SHOWN | OBJECT_HITTABLE;
	player_second_sprite_throw(10, object, game_rules.player_balance ? 12 : 4);
}

/* Throws the second sprite slowly, at 3 pixels a frame. */
void player_second_sprite_throw_slow(struct object *object)
{
	object[1].flags = OBJECT_SHOWN | OBJECT_HITTABLE | OBJECT_IN_AIR;
	player_second_sprite_throw(game_rules.player_balance ? 6 : 3, object, 8);
}

/* Starts the thrown thing from the player's side at its character's height */
void player_second_sprite_throw(uint8_t speed, struct object *object, uint8_t damage)
{
	object[1].damage = damage;
	object[1].attack = HIT_FLINCH;
	int8_t dx = 4;
	uint8_t facing_left = object->attributes & OBJECT_FACES_LEFT;
	if (facing_left != 0)
	{
		speed = -speed;
		dx = -dx;
	}
	object[1].attributes = (object[1].attributes & ~OBJECT_FACES_LEFT) | facing_left;
	object[1].x_speed = PIXELS(speed);
	object[1].y_speed = 0;
	object[1].z_speed = 0;
	object[1].x = dx + object->x;
	object[1].y = object->y;
	object[1].z = object->z + player_throw_heights[object->kind];
	object[1].box_width = 4;
	object[1].box_depth = 4;
	object[1].box_height = 4;
	object[1].parameter--;
	player_second_sprite_fly(object);
}

/* The thrown thing flies until it hits something */
void player_second_sprite_fly(struct object *object)
{
	if (!(object[1].flags & OBJECT_WAS_HIT))
	{
		player_second_sprite_fly_level(object);
		return;
	}
	player_second_sprite_land(object);
}

/* The thrown thing lands, turns into a spark and waits for that animation to end. */
void player_second_sprite_land(struct object *object)
{
	object[1].parameter = 6;
	object[1].kind = KIND_SCREEN_PIECES;
	object[1].animation = ANIMATION_RESTART | 63;
	object[1].y -= 16;
	object[1].z += 16;
	object[1].x_speed = 0;
	object[1].y_speed = 0;
	object[1].z_speed = 0;
	player_update_class(object);
}

/* The thrown thing flies level until it leaves the screen; it lands where the floor ahead is higher than
   it or there is none. */
void player_second_sprite_fly_level(struct object *object)
{
	int16_t sprite_x = object[1].x;

	if (sprite_x <= PAST_LEFT(-4) || sprite_x >= PAST_RIGHT(-4))
	{
		player_second_sprite_off(object);
		return;
	}
	uint8_t cell = floor_ahead_x(object + 1);
	if (!(cell & 0x80))
	{
		uint16_t floor_height = FLOOR_HEIGHT(cell);

		if (floor_height <= object[1].z)
		{
			player_update_class(object);
			return;
		}
	}
	player_second_sprite_land(object);
}

/* Off when its animation ends */
void player_second_sprite_wait_animation(struct object *object)
{
	if (!(object[1].animation_flags & ANIMATION_ENDED))
	{
		player_update_class(object);
		return;
	}
	player_second_sprite_off(object);
}

/* Starts the two-picture prompt over the player */
void player_second_sprite_start_prompt(struct object *player)
{
	player_second_sprite_follow(player);
	player[1].x_speed = 0;
	player[1].y_speed = 0;
	player[1].z_speed = 0;
	player[1].player_second_sprite.player_state = 4;
	player[1].player_second_sprite.prompt_frames = 1;
	player_second_sprite_prompt(player);
}

/* Alternates the balloon's first two pictures over the player every 30 frames */
void player_second_sprite_prompt(struct object *player)
{
	player[1].attributes = 0;
	if (--player[1].player_second_sprite.prompt_frames == 0)
	{
		player[1].player_second_sprite.prompt_frames = 60;
		player[1].kind = KIND_SPEECH_BALLOONS_2;
		player[1].animation = ANIMATION_RESTART;
		player->animation_flags &= ~ANIMATION_MARK;
		player_update_class(player);
		return;
	}
	if (player[1].player_second_sprite.prompt_frames == 30)
	{
		player[1].kind = KIND_SPEECH_BALLOONS_2;
		player[1].animation = ANIMATION_RESTART | 1;
		player->animation_flags &= ~ANIMATION_MARK;
	}
	player_update_class(player);
}

/* Follows the player blinking until its time runs out */
void player_second_sprite_blink(struct object *player)
{
	player_second_sprite_follow(player);
	player_second_sprite_match_speeds(player);
	if (--player[1].player_second_sprite.blink_frames == 0)
	{
		player_second_sprite_off(player);
		return;
	}
	uint8_t blink_phase = player[1].player_second_sprite.blink_frames & 0x3F;
	if (blink_phase == 0)
		player[1].flags = OBJECT_SHOWN;
	else if (blink_phase == 16)
		player[1].flags = OBJECT_HIDDEN;
	player_update_class(player);
}

/* Shows a speech balloon over the player (or over the pair's speaker) */
void player_second_sprite_start_balloon(struct object *player)
{
	if (game.player_balloons_off)
	{
		player_second_sprite_off(player);
		return;
	}
	uint8_t balloon = player[1].second_sprite.balloon;
	player[1].animation = player_balloon_animations[balloon];
	if (balloon != 3)
		player[1].animation += player->kind;
	else
	{
		struct object *partner = player->player.partner;

		partner[1].flags = OBJECT_FREE;
		partner[1].parameter = 0;
		player[1].animation += pair_balloon_players[partner->kind * 4 + player->kind];
	}
	player[1].kind = KIND_SPEECH_BALLOONS_2;
	player[1].player.player_state = 1;
	player[1].player.heavy_object_presses = 80;
	player_second_sprite_follow(player);
	player[1].attributes = 0;
	player_update_class(player);
}

/* Keeps the balloon over its speaker until its time runs out */
void player_second_sprite_balloon(struct object *player)
{
	if (--player[1].player.heavy_object_presses == 0)
	{
		player_second_sprite_off(player);
		return;
	}
	if (player->player.teamed >= 0 || player->player.team_lead != 0)
	{
		player_second_sprite_follow(player);
		player_second_sprite_match_speeds(player);
		player_update_class(player);
		return;
	}
	struct object *speaker_object = &game.objects[2 * pair_balloon_players[player->player.partner->kind * 4 + player->kind]];
	player[1].x = speaker_object->x;
	player[1].y = speaker_object->y - 64;
	player[1].z = speaker_object->z + 128;
	player[1].x_speed = speaker_object->x_speed;
	player[1].y_speed = speaker_object->y_speed;
	player[1].z_speed = speaker_object->z_speed;
	player_update_class(player);
}

/* Turns the second sprite off */
void player_second_sprite_off(struct object *object)
{
	object[1].flags = OBJECT_FREE;
	object[1].parameter = 0;
	player_update_class(object);
}

/* Each frame: sets the player's state field to the class of its player state, from player_state_classes. */
void player_update_class(struct object *player)
{
	player[1].shadow_player = player->shadow_player & OF_PLAYER;
	player->player.last_life = player->vitality;
	player->state = player_state_classes[player->player.player_state];
}
