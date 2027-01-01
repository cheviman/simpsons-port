/**
 *    Name:        sound_voices.h
 *    Description: the sound layer's voices: a synthesizer's and a sampler's, as they are between two blocks of samples
 *    Version:     0.1.0
 *    Created:     30-12-2026
 *    Modified:    01-01-2027
 *    Author:      Sebastian Toyos
 *
 *    license:BSD-3-Clause
 *    What the sound program asks of them is sound/layer.h's: sound_synth.c has the synthesizer's part and sound_sampler.c
 *    the sampler's; native_sound.c adds them up.
 */
#ifndef SOUND_VOICES_H
#define SOUND_VOICES_H

#include <stdbool.h>
#include <stdint.h>

#define SYNTH_VOICES         8
#define SAMPLE_VOICES        4
#define SAMPLE_VOICE_FIRST   8u     /* the number of the sampler's first one in the layer */

/* The mix is made in blocks of 16 samples: what changes over time (the envelopes, the vibrato, what the program does)
   changes from one block to the next */
#define SOUND_BLOCK_SHIFT    4
#define SOUND_BLOCK          (1 << SOUND_BLOCK_SHIFT)

/* ---- the synthesizer ---- */

typedef struct
{
	uint8_t multiple;           /* the pitch times this; 0: half */
	int8_t detune;              /* -3 to 3, a little off by the pitch (sound_synth.c's DETUNE_STEPS) */
	uint16_t above;             /* 768ths of an octave over the voice's pitch */
	uint16_t level;             /* taken off its output: 0 to 1016, in 3/32 dB */
	uint16_t sustain;           /* where the decay gives way to the fade, the same unit */
	uint8_t attack, decay, decay_2, release;   /* the envelope's rates, 0 to 62 */
	uint8_t key_shift;          /* the higher the note the faster: a step every three semitones >> this, on every rate */
} synth_operator;

typedef struct
{
	uint32_t phase, step;
	uint32_t attenuation;       /* the envelope, 16.16, in 3/32 dB */
	int32_t gain;               /* at the end of the last block, 0 to 65536 */
	uint8_t stage;              /* sound_synth.c's */
	uint8_t rates[4];           /* by stage, the key's part in */
} synth_wave;

typedef struct
{
	synth_operator operators[4];
	synth_wave waves[4];
	uint16_t pitch;             /* 768ths of an octave, from the C#0 at 17.3 Hz */
	int16_t swing;              /* where the vibrato has the pitch, the same unit */
	int16_t last[2];            /* operator 1's last two outputs */
	uint8_t routing;            /* which operator bends which, and which are heard (sound_synth.c's ROUTINGS) */
	uint8_t feedback;           /* 0 none; 1 to 7, how much operator 1 bends itself */
	uint8_t vibrato;            /* 0 none, 1 to 7: how much of the shared wave it takes */
	bool heard;                 /* it reaches the speakers */
	bool right;                 /* ... and by the right output, which the cabinet does not have wired */
	bool on;                    /* its key */
	bool struck;                /* the key went on, and no block has been made since */
	bool retune;                /* the pitch or the instrument changed: the steps and the rates again */
} synth_voice;

extern synth_voice synth_voices[SYNTH_VOICES];

/* The voices and the shared wave from their start, for an output of 'rate' samples a second */
void synth_reset(uint32_t rate);
/* A block of the shared wave's time, then of each voice's added to 'mix'; or, with 'right', its two outputs to the two sides */
void synth_lfo_block(void);
void synth_block(synth_voice *voice, int32_t mix[SOUND_BLOCK], int32_t *right);

/* ---- the sampler ---- */

typedef struct
{
	const int8_t *levels;       /* the sample, NULL: none yet */
	uint32_t count;
	uint32_t position, fraction, step;      /* its place; fraction and step in 65536ths */
	int32_t gain_left, gain_right;
	bool playing;
} sample_sound;

typedef struct
{
	sample_sound now;           /* as the program has it */
	sample_sound before;        /* what is heard until 'now' starts */
	uint32_t wait;              /* how many of the output's samples that is */
	uint8_t volume, pan;
} sample_voice;

extern sample_voice sample_voices[SAMPLE_VOICES];

/* The voices from their start, for an output of 'rate' samples a second */
void sampler_open(uint32_t rate);
/* A block of the voices added to the two sides */
void sampler_block(int32_t left[SOUND_BLOCK], int32_t right[SOUND_BLOCK]);

#endif
