/**
 *    Name:        native_sound.c
 *    Description: the game's sound: the sound program run as its samples are taken, and the mix of its voices
 *    Version:     0.4.0
 *    Created:     29-12-2026
 *    Modified:    01-01-2027
 *    Author:      Sebastian Toyos
 *
 *    license:BSD-3-Clause
 *    The program is a pass that moves every voice on, again and again, each a fixed time after the one before
 *    (sound_pass_time). The passes due are run as a block of the mix starts, so that what they change is heard from there on.
 *    The mix is half the synthesizer, the same on both sides (or each of its two outputs on its own:
 *    native_sound_set_wide), and half the samples, each where its pan has it.
 */
#include "game/native_sound.h"

#include "sound.h"
#include "sound_program.h"
#include "sound_voices.h"
#include "state_parts.h"

#include <string.h>

static uint32_t g_rate;
static int32_t g_block_time;            /* how long a block is, in nanoseconds */
static int32_t g_next_pass;             /* ... and how long it is until the next pass */
static int16_t g_block[2 * SOUND_BLOCK];
static bool g_wide;                     /* the synthesizer's two outputs apart */
static size_t g_left;                   /* the ones of the last block not given out yet */

const char *native_sound_load(const char *folder, const char *later, bool later_chosen)
{
	return sound_program_load(folder, later, later_chosen);
}

void native_sound_reset(uint32_t rate)
{
	g_rate = rate;
	g_block_time = (int32_t)(SOUND_BLOCK * 1000000000ull / rate);
	g_next_pass = 0;
	g_left = 0;
	synth_reset(rate);
	sampler_open(rate);
	sound_start();
}

uint32_t native_sound_rate(void)
{
	return g_rate;
}

void native_sound_play(uint8_t sound, uint8_t argument)
{
	ask_sound(sound, argument);
}

static int16_t to_output(int32_t sum)
{
	sum >>= 1;
	return (int16_t)(sum < -32768 ? -32768 : sum > 32767 ? 32767 : sum);
}

static void make_block(void)
{
	int32_t middle[SOUND_BLOCK], left[SOUND_BLOCK], right[SOUND_BLOCK];

	memset(middle, 0, sizeof(middle));
	memset(left, 0, sizeof(left));
	memset(right, 0, sizeof(right));
	synth_lfo_block();
	for (int voice = 0; voice < SYNTH_VOICES; voice++)
		synth_block(&synth_voices[voice], g_wide ? left : middle, g_wide ? right : NULL);
	sampler_block(left, right);
	for (int sample = 0; sample < SOUND_BLOCK; sample++)
	{
		g_block[2 * sample] = to_output(middle[sample] + left[sample]);
		g_block[2 * sample + 1] = to_output(middle[sample] + right[sample]);
	}
}

/* The passes until a block's start, and the block */
static void next_block(void)
{
	for (; g_next_pass <= 0; g_next_pass += (int32_t)sound_pass_time())
		sound_pass();
	make_block();
	g_next_pass -= g_block_time;
	g_left = SOUND_BLOCK;
}

void native_sound_render(int16_t *output, size_t count)
{
	while (count)
	{
		size_t taken;

		if (g_left == 0)
			next_block();
		taken = count < g_left ? count : g_left;
		memcpy(output, &g_block[2u * (SOUND_BLOCK - g_left)], taken * 2u * sizeof(*output));
		output += 2u * taken;
		count -= taken;
		g_left -= taken;
	}
}

void native_sound_state(simpsons_state *state)
{
	simpsons_state_bytes(state, &g_next_pass, sizeof(g_next_pass));
	simpsons_state_bytes(state, g_block, sizeof(g_block));
	simpsons_state_bytes(state, &g_left, sizeof(g_left));
	synth_state(state);
	sampler_state(state);
}

bool native_sound_song_playing(void)
{
	for (int channel = 0; channel < CHANNELS; channel++)
		if (driver.channels[channel].sound >= FIRST_SONG)
			return true;
	return false;
}

void native_sound_set_wide(bool wide)
{
	g_wide = wide;
}
