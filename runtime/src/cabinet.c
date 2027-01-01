/**
 *    Name:        cabinet.c
 *    Description: the game's controls, coin counters and frames
 *    Version:     0.1.0
 *    Created:     30-12-2026
 *    Modified:    01-01-2027
 *    Author:      Sebastian Toyos
 *
 *    license:BSD-3-Clause
 */
#include "game/cabinet.h"

#include "state_parts.h"

#include "game/support.h"

#include <string.h>

#define COIN_COUNTERS 2

struct controls game_controls = CONTROLS_IDLE;

static uint64_t g_frame;
static uint32_t g_outputs;
static uint32_t g_coins[COIN_COUNTERS];

/* ---- the ports' and the runtime's ---- */

uint64_t game_frame_number(void)
{
	return g_frame;
}

uint32_t game_coins_counted(int counter)
{
	return g_coins[counter];
}

void cabinet_reset(bool service)
{
	static const struct controls k_idle = CONTROLS_IDLE;

	memcpy(&game_controls, &k_idle, sizeof(game_controls));
	if (service)
		game_controls.test &= (uint8_t)~CONTROL_TEST;
	g_frame = 0;
	g_outputs = 0;
	memset(g_coins, 0, sizeof(g_coins));
}

void cabinet_next_frame(void)
{
	g_frame++;
}

/* ---- the game's (game/support.h) ---- */

uint32_t coin_switches(void)
{
	return game_controls.coins;
}

uint32_t player_switches(uint32_t player)
{
	return game_controls.players[player & 3u];
}

uint32_t test_switch_held(void)
{
	return (game_controls.test & CONTROL_TEST) == 0u;
}

/* (a counter counts when its output goes up) */
void set_cabinet_outputs(uint32_t outputs)
{
	for (int counter = 0; counter < COIN_COUNTERS; counter++)
		if ((outputs & ~g_outputs) >> counter & 1u)
			g_coins[counter]++;
	g_outputs = outputs;
}

void cabinet_state(simpsons_state *state)
{
	simpsons_state_part(state, "cabinet");
	simpsons_state_bytes(state, &game_controls, sizeof(game_controls));
	simpsons_state_bytes(state, &g_frame, sizeof(g_frame));
	simpsons_state_bytes(state, &g_outputs, sizeof(g_outputs));
	simpsons_state_bytes(state, g_coins, sizeof(g_coins));
}
