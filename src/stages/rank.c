/**
 *    Name:        stages/rank.c
 *    Description: the game's rank (direct page 61) and the HURRY UP's timer
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    01-01-2027
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (Konami, 1991), decompiled into C by tools/decompile.py with the names of
 *    symbols.txt.
 */
#include "game.h"

/* Works out the game's rank (at most 31) from its terms, each frame of play. */
void rank_update(void)
{
	game.rank = 0;
	rank_count_frame();
	rank_add_base();
	rank_add_players();
	rank_add_time_step();
	rank_add_scene();
	set_spawn_level();
	hurry_up_timer();
	if (game.rank > 31)
		game.rank = 31;
}

/* Counts the frames toward the rank's next time step */
void rank_count_frame(void)
{
	game.rank_frames++;
}

/* Adds the difficulty's base (the attract's is 1) */
void rank_add_base(void)
{
	uint8_t setting;

	if (game.in_attract)
		setting = 1;
	else
		setting = game_settings.difficulty;
	game.rank += rank_base[setting];
}

/* Adds the term for the players in the game */
void rank_add_players(void)
{
	game.rank += rank_by_players[game.player_count - 1];
}

/* Raises the time step (up to 5) each time the scene's time passes, and adds it */
void rank_add_time_step(void)
{
	if (game.rank_frames >= rank_step_times[game.scene])
	{
		if (++game.rank_time_step > 5)
			game.rank_time_step = 5;
		game.rank_frames = 0;
	}
	game.rank += game.rank_time_step;
}

/* Adds the scene's term */
void rank_add_scene(void)
{
	game.rank += rank_by_scene[game.scene];
}

/* Counts idle frames; after 256 puts in the HURRY UP */
void hurry_up_timer(void)
{
	game.hurry_up_frames++;
	if (game.hurry_up_out)
		game.hurry_up_frames = 0;
	if (game.enemies_entered != 0)
		game.hurry_up_frames = 0;
	if (!game.stage_scrolls_on)
		game.hurry_up_frames = 0;
	if (game.camera_x_held)
		game.hurry_up_frames = 0;
	if (game.camera_y_held)
		game.hurry_up_frames = 0;
	if (game.camera_x_speed != 0)
		game.hurry_up_frames = 0;
	if (game.hurry_up_frames < 256)
		return;
	struct object *hurry_object;
	take_free_object(&hurry_object, 2);
	game.hurry_up_object = hurry_object;
	game.hurry_up_out = true;
	hurry_object->type = 8;
	game.hurry_up_frames = 0;
}

/* The level of the spawns the stage puts in: the players less one, plus the difficulty (1 in the
   attract) */
void set_spawn_level(void)
{
	game.difficulty = (game.player_count - 1) & 3;
	if (game.in_attract)
		game.difficulty++;
	else
		game.difficulty += game_settings.difficulty;
}
