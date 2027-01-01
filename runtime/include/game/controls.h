/**
 *    Name:        controls.h
 *    Description: the cabinet's controls: the coins, the operator's switch and four players'
 *    Version:     0.1.0
 *    Created:     30-12-2026
 *    Modified:    30-12-2026
 *    Author:      Sebastian Toyos
 *
 *    license:BSD-3-Clause
 *    A control is a bit, 0 while it is pressed: so the cabinet's switches are wired, and so the game reads them.
 */
#ifndef GAME_CONTROLS_H
#define GAME_CONTROLS_H

#include <stdint.h>

enum
{
	CONTROL_COIN_1 = 0x01, CONTROL_COIN_2 = 0x02, CONTROL_COIN_3 = 0x04, CONTROL_COIN_4 = 0x08
};
enum
{
	CONTROL_LEFT = 0x01, CONTROL_RIGHT = 0x02, CONTROL_UP = 0x04, CONTROL_DOWN = 0x08,
	CONTROL_ATTACK = 0x10, CONTROL_JUMP = 0x20, CONTROL_START = 0x80
};
#define CONTROL_TEST 0x01

struct controls
{
	uint8_t coins;
	uint8_t test;               /* CONTROL_TEST: the test mode's switch; its other bits are 1 */
	uint8_t players[4];
};

/* every control let go */
#define CONTROLS_IDLE { 0xFF, 0xFF, { 0xFF, 0xFF, 0xFF, 0xFF } }

#endif
