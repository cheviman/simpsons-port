/**
 *    Name:        cabinet.h
 *    Description: what the game has around it: its controls, its coin counters and its frames
 *    Version:     0.1.0
 *    Created:     30-12-2026
 *    Modified:    01-01-2027
 *    Author:      Sebastian Toyos
 *
 *    license:BSD-3-Clause
 *    A port sets the controls when a frame is done (game/game.h: game_frame_done). The game's C reaches all this through
 *    game/support.h.
 *
 *    The game's time is its frames: each has a number, and all last the same.
 */
#ifndef GAME_CABINET_H
#define GAME_CABINET_H

#include "game/controls.h"

#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* ---- for the ports ---- */

extern struct controls game_controls;

/* How long a frame is, in microseconds: 59.19 a second */
#define GAME_FRAME_TIME 16896u

/* The frames since the reset: the first the game waits for is 1 */
uint64_t game_frame_number(void);

/* How many coins each of the two counters has counted since the reset */
uint32_t game_coins_counted(int counter);

/* ---- for the runtime ---- */

/* The controls let go (the test switch on if 'service'), no frame yet */
void cabinet_reset(bool service);

/* One more frame */
void cabinet_next_frame(void);

/* The frame the game waits for, up to the port's part of it (runtime/src/game.c), which next_frame begins with */
void game_make_frame(void);

/* The game before its start, with its frame routine not started (runtime/src/game_program.c): NULL, or
   what failed */
const char *game_program_reset(void);

#ifdef __cplusplus
}
#endif

#endif
