/**
 *    Name:        players/effects.c
 *    Description: a player's blinking, hit sparks, balloons and voices: its second sprite and the sounds by character
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    01-01-2027
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (Konami, 1991), decompiled into C by tools/decompile.py with the names of
 *    symbols.txt.
 */
#include "game.h"

/* Makes the player safe and blinking for 120 frames after it joins, with its character's mark above it. */
void player_start_blinking(struct object *player)
{
	player->attributes &= ~(OBJECT_OWN_COLOUR | OBJECT_PRIORITY);
	player->player.blink_frames = 120;
	player[1].player.player_state = 12;
	player[1].flags = OBJECT_SHOWN;
	player[1].kind = player->kind;
	player[1].animation = ANIMATION_RESTART | 7;
	if (game_rules.choose_character)
	{
		/* (the mark says the seat, not the character) */
		player[1].kind = game.seats.of_characters[player->kind];
		player[1].animation = ANIMATION_RESTART | 79;
	}
	player[1].attributes = 0;
	player->flags = OBJECT_SHOWN | OBJECT_HITTABLE | OBJECT_INVULNERABLE;
}

/* Compares the player's height after its height speed with its floor (above, at or below). */
int32_t player_next_height_against_floor(struct object *player)
{
	uint32_t moved_z = PIXELS(player->z) + player->z_fraction + player->z_speed;
	int16_t next_z = moved_z >> 8;

	return next_z - player->floor_z;
}

/* Shows or hides the player every other call, safe meanwhile. */
void player_blink(struct object *player)
{
	player->flags = (player->flags | OBJECT_INVULNERABLE) ^ OBJECT_SHOWN;
}

/* Turns the player left when it is past the point 24 pixels left of the heavy object it works at, and
   shows the animation after the one given; the given one itself, meant for the case in between, never
   shows. */
void player_face_heavy_object(struct object *player, uint8_t first_animation)
{
	uint8_t animation = first_animation;
	int16_t left_of_held = player->player.held->x - 24;
	int16_t player_x = player->x;

	player_x = player->x;
	if (player_x <= left_of_held)
		animation++;
	else if (left_of_held <= player_x)
	{
		player->attributes |= OBJECT_FACES_LEFT;
		animation++;
	}
	player->animation = animation;
}

/* The player's hurt voice and a spark where it was hit. */
void player_hurt_voice(struct object *player)
{
	player_play_voice(player, VOICE_HURT);
	player_show_hurt_spark(player, NULL);
}

/* Flashes the player's palette (palette effect 34 plus its character). */
void CONSOLE_ORIGINAL(player_flash_palette)(struct object *player)
{
	uint8_t palette = 0x22 + player->kind;

	request_palette_effect(palette);
}

/* Marks the player in the air. */
void player_set_in_air(struct object *player)
{
	player->flags |= OBJECT_IN_AIR;
}

/* Marks the player on the floor. */
void player_set_on_floor(struct object *player)
{
	player->flags &= ~OBJECT_IN_AIR;
}

/* Gives the player no attack or damage and puts its box back to its body's, 14 wide and 6 deep. */
void player_reset_box(struct object *player)
{
	player->damage = 0;
	player->attack = HIT_NONE;
	player->box_dx = 0;
	player->box_width = 14;
	player->box_depth = 6;
	if (game_rules.player_balance)
	{
		player->box_height = 24;
		player->box_dz = 24;
	}
}

/* Shows a spark on the side of the player that faces its hitter. */
struct object *player_show_hurt_spark(struct object *player, struct object *object)
{
	bool effect_busy = player_start_effect(KIND_SCREEN_PIECES, ANIMATION_RESTART | 63, player, 6);
	int8_t running_effect = player[1].player.player_state;

	if (!effect_busy && running_effect <= 6)
	{
		object = player->hit_by;
		uint16_t spark_x = player->x;
		if (!is_left_of(player, object))
			spark_x -= 16;
		else
			spark_x += 16;
		player[1].x = spark_x;
		player[1].y = player->box_dz + player->y - 64;
		player[1].z = player->z + 64;
	}
	return object;
}

/* A spark where the player's blow landed: at the x of the object it hit, at the player's height plus 32
   and the height given. */
void CONSOLE_ORIGINAL(player_show_hit_spark)(const uint8_t *spark_height, struct object *player)
{
	player->player.blow_landed = 0;
	if (player_start_effect(KIND_SCREEN_PIECES, ANIMATION_RESTART | 63, player, 6))
		return;
	player[1].y = player->y - 32;
	player[1].z = *spark_height + player->z + 32;
	player[1].x = player->player.object_hit->x;
}

/* Shows speech balloon balloon_kind above the player. */
void player_show_balloon(struct object *player, uint8_t balloon_kind)
{
	player[1].second_sprite.balloon = balloon_kind;
	player_start_effect(KIND_SPEECH_BALLOONS_2, ANIMATION_RESTART, player, 2);
}

/* Starts the player's second sprite as the effect asked for with its kind and animation, unless a higher
   ranked effect is running, which it reports. */
bool player_start_effect(uint8_t effect_kind, uint8_t effect_animation, struct object *player, int8_t effect_state)
{
	int8_t running_effect = player[1].player.player_state;

	if (effect_state < running_effect)
		return true;
	player[1].player.player_state = effect_state;
	player[1].kind = effect_kind;
	player[1].animation = effect_animation;
	player[1].flags = OBJECT_SHOWN;
	player[1].animation_flags = 0;
	player[1].x_speed = 0;
	player[1].y_speed = 0;
	player[1].z_speed = 0;
	return false;
}

/* Plays the version of a sound that belongs to the player's character. */
void player_play_voice(struct object *player, uint16_t command)
{
	queue_sound(command + player->kind);
}

/* Unused: queues a sound command plus the player's character. */
void unused_player_play_character_sound(struct object *object, uint16_t command)
{
	command += object->kind << 8;
	queue_sound(command);
}
