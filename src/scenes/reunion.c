/**
 *    Name:        scenes/reunion.c
 *    Description: the seven more who come to the reunion after stage 8's last boss
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    01-01-2027
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (Konami, 1991), decompiled into C by tools/decompile.py with the names of
 *    symbols.txt.
 */
#include "game.h"

/* Puts them in, each by its record. */
void reunion_place_crowd(void)
{
	for (uint8_t number = 0; number < 7; number++)
	{
		const struct stage_8_end_crowd_record *record = &stage_8_end_crowd_records[number];
		struct object *member = &game.objects[8 + number];

		member->flags = OBJECT_SHOWN;
		member->kind = record->kind;
		member->animation = record->animation | ANIMATION_RESTART;
		member->reunion_crowd.resting_animation = record->resting_animation;
		member->x = game.reunion_spot_x + record->x_offset;
		member->y = game.reunion_spot_y + record->y_offset;
		member->reunion_crowd.wait = record->wait;
		member->reunion_crowd.walk_frames = record->walk_frames;
		member->state = STAGE_8_END_CROWD;
	}
}

/* One of them: waits, walks in, and stands from then on. */
static void reunion_crowd_step(struct object *member)
{
	if (member->action == 0 && --member->reunion_crowd.wait == 0)
	{
		member->x_speed = PIXELS(5) / 4;
		member->action++;
	}
	else if (member->action == 1 && --member->reunion_crowd.walk_frames == 0)
	{
		member->animation = member->reunion_crowd.resting_animation | ANIMATION_RESTART;
		member->x_speed = 0;
		member->action++;
	}
}

/* Runs them all. */
void reunion_run_crowd(void)
{
	for (uint8_t number = 8; number < 22; number++)
		if ((game.objects[number].flags & OBJECT_SHOWN) && game.objects[number].state == STAGE_8_END_CROWD)
			reunion_crowd_step(&game.objects[number]);
}

/* As the ending starts, those who played have no lives nor credits left: the game is over after it. */
void ending_forget_players(void)
{
	for (uint8_t slot = 0; slot < 2; slot++)
	{
		game.coin_slots[slot].own_credits = 0;
		game.coin_slots[slot].credit_given = 0;
		game.player_variables[slot].state = PLAYER_OUT;
	}
	for (uint8_t player = 0; player < 4; player++)
	{
		game.player_variables[player].lives = 0;
		game.play_statuses[player] = 0;
	}
}
