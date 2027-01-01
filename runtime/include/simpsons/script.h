/**
 *    Name:        script.h
 *    Description: scripted controls for test runs: coins, the test switch, the four players' joysticks,
 *                 buttons and start buttons, and what a test puts in the game, each in the frame a text script names
 *    Version:     0.1.0
 *    Created:     05-11-2026
 *    Modified:    30-12-2026
 *    Author:      Sebastian Toyos
 *
 *    license:BSD-3-Clause
 *    A run that applies the same script sees the same inputs, and plays the same: tests/controls/ has the plays and
 *    tests/recordings/ what each gives (game/play_record.h).
 *
 *    Script format, one event per line, '#' starts a comment:
 *      FRAME ACTION [ARGUMENTS]        FRAME is a frame's number (the first is 1), or +N for N frames
 *                                      after the previous event
 *      press INPUT [FRAMES]            pressed for FRAMES frames (4 by default), then released
 *      hold INPUT / release INPUT      pressed / released until another event changes it
 *      step NUMBER                     the game goes on at that step of its stories, stages and bonuses, from its start
 *      lives PLAYER NUMBER             the lives a player has left
 *      attackers PLAYER NUMBER         how many enemies are going after a player
 *      end                             the run ends with this frame
 *    INPUT: coin1-coin4, service (the test switch), and for players 1-4 leftN rightN upN downN attackN jumpN startN
 *    (player 1 is Marge, 2 Homer, 3 Bart, 4 Lisa)
 */
#ifndef SIMPSONS_SCRIPT_H
#define SIMPSONS_SCRIPT_H

#include "game/controls.h"

#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef struct simpsons_script simpsons_script;

/* NULL if the script cannot be read or parsed; 'error' then says what and where */
simpsons_script *simpsons_script_load(const char *path, char *error, size_t error_size);
void simpsons_script_free(simpsons_script *script);

/* What a script puts in the game, which the game's own function (game_set) does */
enum simpsons_script_what
{
	SCRIPT_STEP,
	SCRIPT_LIVES,
	SCRIPT_ATTACKERS
};

typedef void (*simpsons_script_set)(enum simpsons_script_what what, unsigned player, unsigned value);

/* Applies what is due in 'frame': call it as each frame starts, with the frames so far (frame 0 before the game starts). No script (NULL)
   does nothing */
void simpsons_script_apply(simpsons_script *script, uint64_t frame, struct controls *controls, simpsons_script_set set);

/* Frames the script asks to run ('end'), or 0 if it does not say */
uint64_t simpsons_script_frames(const simpsons_script *script);

#ifdef __cplusplus
}
#endif

#endif
