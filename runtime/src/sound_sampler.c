/**
 *    Name:        sound_sampler.c
 *    Description: the sound layer's sampler: four voices that play the assets' samples
 *    Version:     0.3.0
 *    Created:     29-12-2026
 *    Modified:    01-01-2027
 *    Author:      Sebastian Toyos
 *
 *    license:BSD-3-Clause
 *    What the sound program asks of its voices 8 to 11 (sound/layer.h). A voice plays its sample's levels once, each held
 *    until the next one's turn (as they were recorded to be heard: nothing smooths them). Its pitch is a divisor:
 *    3579545 / (1000 - pitch) levels a second, in hex.
 */
#include "sound_voices.h"
#include "state_parts.h"

#include "sound.h"      /* (struct sample) */
#include "sound/layer.h"

#include <string.h>

#define LEVELS_CLOCK        3579545u    /* the levels a second of a divisor of 1 */
#define PITCH_RANGE         0x1000u
#define APART               345u        /* microseconds between two samples started together */

/* A pan's part of the left and of the right, in 65536ths: 0 none, 1 the left to 7 the right */
static const int32_t PANS[8][2] =
{
	{ 0, 0 }, { 65536, 0 }, { 59870, 26656 }, { 53684, 37950 }, { 46341, 46341 }, { 37950, 53684 }, { 26656, 59870 },
	{ 0, 65536 }
};

sample_voice sample_voices[SAMPLE_VOICES];

static uint32_t g_rate;
static uint32_t g_together;             /* the samples started since the last block */

void sampler_open(uint32_t rate)
{
	g_rate = rate;
	g_together = 0;
	memset(sample_voices, 0, sizeof(sample_voices));
}

void sampler_reset(void)
{
	for (int index = 0; index < SAMPLE_VOICES; index++)
	{
		/* (where it plays is not one of the things the program clears) */
		const uint8_t pan = sample_voices[index].pan;

		memset(&sample_voices[index], 0, sizeof(sample_voices[index]));
		sample_voices[index].pan = pan;
	}
}

static sample_voice *voice_of(uint8_t number)
{
	return &sample_voices[number - SAMPLE_VOICE_FIRST];
}

static void set_gains(sample_voice *voice)
{
	voice->now.gain_left = voice->volume * PANS[voice->pan][0];
	voice->now.gain_right = voice->volume * PANS[voice->pan][1];
}

void sample_volume(uint8_t number, uint8_t volume)
{
	sample_voice *voice = voice_of(number);

	voice->volume = volume & 0x7Fu;
	set_gains(voice);
}

void sample_pan(uint8_t number, uint8_t pan)
{
	sample_voice *voice = voice_of(number);

	voice->pan = pan & 7u;
	set_gains(voice);
}

void sample_pitch(uint8_t number, uint16_t pitch)
{
	const uint32_t divisor = PITCH_RANGE - (pitch & (PITCH_RANGE - 1u));

	voice_of(number)->now.step = (uint32_t)(((uint64_t)LEVELS_CLOCK << 16) / ((uint64_t)divisor * g_rate));
}

void sample_choose(uint8_t number, const struct sample *sample)
{
	sample_voice *voice = voice_of(number);

	sample_pitch(number, sample->pitch);
	voice->now.levels = sample->levels;
	voice->now.count = sample->count;
	if (!sample->levels)
		voice->now.playing = false;
}

void sample_start(uint8_t number)
{
	sample_voice *voice = voice_of(number);

	/* (two that start together are heard one after the other, as the coin's three: at the very same time they would be another
	   sound, louder) */
	voice->wait = g_together++ * (APART * g_rate / 1000000u);
	voice->now.position = 0;
	voice->now.fraction = 0;
	voice->now.playing = voice->now.levels != NULL && voice->now.count != 0;
}

void sample_stop(uint8_t number)
{
	voice_of(number)->now.playing = false;
}

bool sample_playing(uint8_t number)
{
	return voice_of(number)->now.playing;
}

/* A sound's part of a block, from its sample 'from' to the one before 'to' */
static void play(sample_sound *sound, int from, int to, int32_t left[SOUND_BLOCK], int32_t right[SOUND_BLOCK])
{
	for (int sample = from; sample < to && sound->playing; sample++)
	{
		const int32_t level = sound->levels[sound->position];

		left[sample] += (level * sound->gain_left) >> 15;
		right[sample] += (level * sound->gain_right) >> 15;
		sound->fraction += sound->step;
		sound->position += sound->fraction >> 16;
		sound->fraction &= 0xFFFFu;
		if (sound->position >= sound->count)
			sound->playing = false;
	}
}

void sampler_block(int32_t left[SOUND_BLOCK], int32_t right[SOUND_BLOCK])
{
	g_together = 0;
	for (int index = 0; index < SAMPLE_VOICES; index++)
	{
		sample_voice *voice = &sample_voices[index];
		const int start = voice->wait < SOUND_BLOCK ? (int)voice->wait : SOUND_BLOCK;

		play(&voice->before, 0, start, left, right);
		play(&voice->now, start, SOUND_BLOCK, left, right);
		voice->wait -= (uint32_t)start;
		if (voice->wait == 0)
			voice->before = voice->now;
	}
}

void sampler_state(simpsons_state *state)
{
	simpsons_state_bytes(state, sample_voices, sizeof(sample_voices));
	simpsons_state_bytes(state, &g_together, sizeof(g_together));
}
