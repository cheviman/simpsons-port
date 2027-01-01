/**
 *    Name:        game_program.c
 *    Description: the game (src/) as the runtime runs it: its start and its frames
 *    Version:     0.2.0
 *    Created:     06-11-2026
 *    Modified:    01-01-2027
 *    Author:      Sebastian Toyos
 *
 *    license:BSD-3-Clause
 *    Nothing the game does takes time: a frame comes where the game finds nothing to do until the next one, and says so
 *    (next_frame). The runtime makes the frame there (runtime/src/game.c) and runs the game's two routines of it: the
 *    one that follows the sprites' taking (sprites_taken) and, once the game has asked for it (start_frames), the
 *    frame's (run_frame).
 *
 *    Its data is the assets', which the loader makes the tables and records of its C of (program_data.c).
 */
#include "game/support.h"

#include "game/game.h"
#include "state_parts.h"

#include <stdio.h>
#include <stdlib.h>

static bool g_frames_started;

GAME_NORETURN void game_stop(const char *what, uint32_t value)
{
	fprintf(stderr, "The game stopped: %s %06X (frame %llu)\n", what, (unsigned)value,
		(unsigned long long)game_frame_number());
	exit(3);
}

/* ---- the run ---- */

void next_frame(void)
{
	game_make_frame();
	sprites_taken();
	if (g_frames_started)
		run_frame();
}

void start_frames(void)
{
	g_frames_started = true;
}

void stop_frames(void)
{
	g_frames_started = false;
}

const char *game_program_reset(void)
{
	g_frames_started = false;
	return NULL;
}

bool game_in_main_loop(void)
{
	return g_frames_started;
}

void game_run(void)
{
	for (;;)
		boot();
}
