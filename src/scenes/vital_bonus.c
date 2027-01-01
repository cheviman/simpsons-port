/**
 *    Name:        scenes/vital_bonus.c
 *    Description: the health left at a stage's end, counted down into points as its story goes on
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    01-01-2027
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (Konami, 1991), decompiled into C by tools/decompile.py with the names of
 *    symbols.txt.
 */
#include "game.h"

/* How many columns there are from a player's box to the next one's, and the first's: under the four gauges, or under the two seats' */
static uint8_t vital_bonus_column(uint8_t character)
{
	return game_rules.choose_character ? 17 + 23 * game.seats.of_characters[character] : 15 + 9 * character;
}

/* Whether a player is there to be counted. */
static bool vital_bonus_has_player(uint8_t character)
{
	return (game.players_present & 1 << character) && (!game_rules.choose_character || game.seats.of_characters[character] != NO_SEAT);
}

/* A story's script says that the health is to be counted: the main actor's own work from here on. */
void story_actor_count_vitality(const uint8_t *script, struct object *object)
{
	object->story_actor.vital_step = VITAL_BONUS_START;
	story_actor_next_operation(script, object);
}

/* Takes the players' boxes away. */
void vital_bonus_erase(void)
{
	for (uint8_t row = 7; row < 12; row++)
		for (uint8_t column = 15; column < 49; column++)
			set_cell_tile(LAYER_TEXT, column, row, BLANK_TILE);
}

/* Puts a box for each player, with nothing counted. */
static void vital_bonus_start(void)
{
	for (uint8_t character = 0; character < 4; character++)
	{
		if (vital_bonus_has_player(character))
			draw_cells(LAYER_TEXT, vital_bonus_column(character), 7, 7, 5, vital_bonus_box_tiles, 0xF2);
		game.objects[2 * character].vital_bonus.counted = 0;
	}
	game.story_players_left = 0;
}

/* Takes two of a player's health and gives it a point, which the box shows as a hundred; false when it has none left. */
static bool vital_bonus_count_player(uint8_t character)
{
	struct object *player = &game.objects[2 * character];
	struct player_values *values = &game.player_variables[character];
	uint8_t column = vital_bonus_column(character) + 3;

	if (player->vitality == 0 || !vital_bonus_has_player(character))
		return player->vitality != 0 && (game.players_present & 1 << character);
	player->vitality -= player->vitality == 1 ? 1 : 2;
	/* (in two digits) */
	player->vital_bonus.counted += (player->vital_bonus.counted & 0xF) == 9 ? 7 : 1;
	if (player->vital_bonus.counted >= 0x10)
		draw_cell(LAYER_TEXT, column - 1, 10, player->vital_bonus.counted >> 4, 0xF2);
	draw_cell(LAYER_TEXT, column, 10, player->vital_bonus.counted & 0xF, 0xF2);
	set_cell_tile(LAYER_TEXT, column + 1, 10, 0);
	values->kept_life -= values->kept_life == 1 ? 1 : 2;
	values = &game.player_variables[game_rules.choose_character ? game.seats.of_characters[character] : character];
	values->score = (values->score + 1) % 10000;
	return true;
}

/* Counts the health, a frame of it: the boxes, after a while the health of all every 4 frames, and a while later nothing. */
void vital_bonus_run(struct object *object)
{
	if (object->story_actor.vital_step == VITAL_BONUS_START)
		vital_bonus_start();
	else if (object->story_actor.vital_step == VITAL_BONUS_COUNT)
	{
		bool counting = false;

		if (game.frame_count & 3)
			return;
		for (uint8_t character = 0; character < 4; character++)
			counting |= vital_bonus_count_player(character);
		game.story_players_left = 0;
		if (!(game.frame_count & 7))
			queue_sound(SOUND_VITAL_BONUS);
		if (counting)
			return;
	}
	else if (object->story_actor.vital_step == VITAL_BONUS_END)
	{
		object->story_actor.vital_step = 0;
		vital_bonus_erase();
		return;
	}
	object->story_actor.vital_step++;
}
