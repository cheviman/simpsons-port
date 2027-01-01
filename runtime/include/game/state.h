/**
 *    Name:        state.h
 *    Description: the game's save states: the whole game's state into a file and back, where the program waits for
 *                 its next frame in its main loop
 *    Version:     0.1.0
 *    Created:     13-11-2026
 *    Modified:    01-01-2027
 *    Author:      Sebastian Toyos
 *
 *    license:BSD-3-Clause
 *    The parts (simpsons/state.h): struct game, the screen, the settings and the high scores, the cabinet's frame and
 *    controls, the sound; then the port's own ('more': The Simpsons' console, the picture it showed). Its version is the
 *    data's the game runs on (game_state.c) with the rules it is played by: a state of WORLD is none of JAPAN's.
 *
 *    Where: the game keeps its control flow on the C stack, and the port has it only where the game waits for its next
 *    frame (next_frame). It waits there in two places: in its start, and in its main loop from the start's end on, whatever
 *    it is doing: the attract mode, a stage, a boss, a bonus stage, the continue, a story, the name entry, the test mode.
 *    All of that runs in the frame's two routines, which have come back before it waits again, so in the main loop the C
 *    stack is always the same, and the loop keeps nothing of its own past the wait. A state is taken and put back there
 *    alone (game_state_possible).
 */
#ifndef GAME_SAVE_STATE_H
#define GAME_SAVE_STATE_H

#include "simpsons/state.h"

#include <stdbool.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Whether a state can be taken or put back now: the game waits for its next frame in its main loop */
bool game_state_possible(void);

/* The game's state, with the port's part 'more' visits (NULL: none), into 'path' or back from it */
simpsons_state_result game_state_save(const char *path, void (*more)(simpsons_state *state));
simpsons_state_result game_state_load(const char *path, void (*more)(simpsons_state *state));

/* For that part: the pointer at 'slot' (visited after the bytes it is in), into the game's state or its data, or NULL */
void game_state_pointer(simpsons_state *state, void *slot);

#ifdef __cplusplus
}
#endif

#endif
