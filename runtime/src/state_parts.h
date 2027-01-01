/**
 *    Name:        state_parts.h
 *    Description: what each file of the runtime keeps of its own, for the save states (game_state.c)
 *    Version:     0.1.0
 *    Created:     01-01-2027
 *    Modified:    01-01-2027
 *    Author:      Sebastian Toyos
 *
 *    license:BSD-3-Clause
 */
#ifndef GAME_STATE_PARTS_H
#define GAME_STATE_PARTS_H

#include "simpsons/state.h"

#include <stdbool.h>

/* Whether the game waits for its frames in its main loop, and not in its start (game_program.c) */
bool game_in_main_loop(void);

/* The controls, the frame's number and the coins (cabinet.c) */
void cabinet_state(simpsons_state *state);

/* How much sound has been made (game_sound.c), and what there is between one block and the next (native_sound.c): the
   synthesizer's voices and the shared wave (sound_synth.c), the sampler's (sound_sampler.c) */
void game_sound_state(simpsons_state *state);
void native_sound_state(simpsons_state *state);
void synth_state(simpsons_state *state);
void sampler_state(simpsons_state *state);

#endif
