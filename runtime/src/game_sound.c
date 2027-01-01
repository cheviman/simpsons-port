/**
 *    Name:        game_sound.c
 *    Description: the game's sound: the sounds the game asks for, and the samples of each frame
 *    Version:     0.4.0
 *    Created:     29-12-2026
 *    Modified:    01-01-2027
 *    Author:      Sebastian Toyos
 *
 *    license:BSD-3-Clause
 *    A sound the game asks for starts where its frame does: with the first sample after the ones handed out.
 */
#include "game_sound.h"

#include "game/cabinet.h"
#include "game/native_sound.h"
#include "state_parts.h"

#include <stdio.h>
#include <stdlib.h>

static uint64_t g_made;                 /* stereo samples, since the reset */
static int16_t *g_samples;              /* the last frame's */
static size_t g_capacity;

void game_sound_reset(uint32_t rate)
{
	g_made = 0;
	native_sound_reset(rate);
}

void play_sound(uint32_t sound)
{
	native_sound_play((uint8_t)(sound >> 8), (uint8_t)sound);
}

const int16_t *game_sound_until(uint64_t frame, size_t *count)
{
	const uint64_t due = frame * GAME_FRAME_TIME * native_sound_rate() / 1000000u;

	*count = (size_t)(due - g_made);
	if (*count > g_capacity)
	{
		int16_t *grown = realloc(g_samples, *count * 2u * sizeof(*g_samples));

		if (!grown)
		{
			fprintf(stderr, "No memory for the sound\n");
			exit(1);
		}
		g_samples = grown;
		g_capacity = *count;
	}
	native_sound_render(g_samples, *count);
	g_made = due;
	return g_samples;
}

void game_sound_state(simpsons_state *state)
{
	simpsons_state_part(state, "sound");
	simpsons_state_bytes(state, &g_made, sizeof(g_made));
	native_sound_state(state);
}
