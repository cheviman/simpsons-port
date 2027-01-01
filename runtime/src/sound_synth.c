/**
 *    Name:        sound_synth.c
 *    Description: the sound layer's synthesizer: eight voices of four operators that bend each other's phase
 *    Version:     0.2.0
 *    Created:     29-12-2026
 *    Modified:    01-01-2027
 *    Author:      Sebastian Toyos
 *
 *    license:BSD-3-Clause
 *    What the sound program asks of its voices 0 to 7 (sound/layer.h). The assets' synthesizer instruments
 *    (sound_data/patches.txt) are frequency modulation: an operator is a sine with an envelope, whose output either is
 *    heard or is added to another operator's phase. An envelope is an attenuation
 *    in 3/32 dB: the attack goes to 0 by a part of what is left, the decay to the sustain's level, the fade on from
 *    there, the release from wherever it is when the key goes off, each at its rate, the faster the higher the note.
 *    The numbers are the ones the instruments were written for (what their rates, levels, detunes and multiples mean);
 *    how it is made is this file's own: it runs at the output's rate, its phases have 32 bits, and its envelopes and
 *    vibrato move once a block (SOUND_BLOCK samples) with the gain in a straight line in between.
 *    What the program never uses is not made: the noise, a tremolo (the shared wave on the level) and a wave of noise.
 *    tools/check_sounds.py looks at every value each song and effect gives these functions.
 */
#include "sound_voices.h"
#include "state_parts.h"

#include "sound.h"      /* (the assets' instruments: struct fm_patch) */
#include "sound/layer.h"

#include <string.h>

/* The pitches: the first one's frequency seven octaves up (C#7), in 2^-16 Hz; the last pitch */
#define TOP_OCTAVE_HZ       145323528u
#define TOP_OCTAVE          7
#define OCTAVE              768
#define PITCHES             (8 * OCTAVE)

/* An envelope's clock: 18643.46 a second (3579545 / 192), as clocks a block in 65536ths once divided by the rate */
#define CLOCKS_A_BLOCK      ((uint64_t)3579545u * SOUND_BLOCK * 65536u / 192u)
/* A detune's unit: 3579545 / 64 / 2^20 Hz, as a phase step once divided by the rate */
#define DETUNE_UNIT         (3579545u * 64u)
/* The shared wave's clock: a unit of its rate is a 2^30th of a turn, 3579545 / 64 times a second; this many 2^-32 turns a
   block, once divided by the rate */
#define LFO_CLOCK           ((uint64_t)3579545u / 64u * 4u * SOUND_BLOCK)

#define ATTENUATION_ONE     65536u
#define ATTENUATION_LAST    (1023u * ATTENUATION_ONE)
/* past this an operator is off (its envelope, before its level) */
#define ATTENUATION_QUIET   (0x380u * ATTENUATION_ONE)
/* the attack's steps are whole units and round up: it aims this far past the top */
#define ATTACK_PAST         (17u * ATTENUATION_ONE / 2u)
#define INSTANT_ATTACK      62u
#define LEVEL_UNITS         8u          /* a level's step (3/4 dB) in the attenuation's */

/* A connection's bits, past the three of the routing */
#define CONNECTION_FEEDBACK 3
#define CONNECTION_HEARD    0x40u       /* the output that is wired: the left one */
#define CONNECTION_RIGHT    0x80u

enum { ATTACK, DECAY, FADE, RELEASE };

enum { M1, C1, M2, C2 };                /* the operators as an instrument has them, each bending the next */

enum { WAVE_RAMP, WAVE_SQUARE, WAVE_TRIANGLE };

synth_voice synth_voices[SYNTH_VOICES];

/* Which operators bend operators 2, 3 and 4: 0 none, 1 to 3 that one, 5 the sum of 1 and 2, 6 of 1 and 3, 7 of 2
   and 3 */
static const uint8_t ROUTINGS[8][3] =
{
	{ 1, 2, 3 },        /* 1 > 2 > 3 > 4 */
	{ 0, 5, 3 },        /* (1 + 2) > 3 > 4 */
	{ 0, 2, 6 },        /* (1 + (2 > 3)) > 4 */
	{ 1, 0, 7 },        /* ((1 > 2) + 3) > 4 */
	{ 1, 0, 3 },        /* 1 > 2, 3 > 4 */
	{ 1, 1, 1 },        /* 1 > 2, 1 > 3, 1 > 4 */
	{ 1, 0, 0 },        /* 1 > 2, 3, 4 */
	{ 0, 0, 0 }         /* 1, 2, 3, 4 */
};

/* and which are heard, operator 1 the lowest bit */
static const uint8_t CARRIERS[8] = { 0x8, 0x8, 0x8, 0x8, 0xA, 0xE, 0xE, 0xF };

/* A detune of 1 to 3, by the note (a step every three semitones), in its unit */
static const uint8_t DETUNE_STEPS[32][3] =
{
	{ 0, 1, 2 }, { 0, 1, 2 }, { 0, 1, 2 }, { 0, 1, 2 }, { 1, 2, 2 }, { 1, 2, 3 }, { 1, 2, 3 }, { 1, 2, 3 },
	{ 1, 2, 4 }, { 1, 3, 4 }, { 1, 3, 4 }, { 1, 3, 5 }, { 2, 4, 5 }, { 2, 4, 6 }, { 2, 4, 6 }, { 2, 5, 7 },
	{ 2, 5, 8 }, { 3, 6, 8 }, { 3, 6, 9 }, { 3, 7, 10 }, { 4, 8, 11 }, { 4, 8, 12 }, { 4, 9, 13 }, { 5, 10, 14 },
	{ 5, 11, 16 }, { 6, 12, 17 }, { 6, 13, 19 }, { 7, 14, 20 }, { 8, 16, 22 }, { 8, 16, 22 }, { 8, 16, 22 }, { 8, 16, 22 }
};

/* A quarter of the sine, at the middle of each of its 256 parts: 8168 sin((n + 1/2) pi / 512) */
static const int16_t QUARTER_SINE[256] =
{
	  25,   75,  125,  175,  226,  276,  326,  376,  426,  476,  526,  576,  626,  676,  726,  776,
	 826,  875,  925,  975, 1025, 1074, 1124, 1174, 1223, 1273, 1322, 1372, 1421, 1470, 1520, 1569,
	1618, 1667, 1716, 1765, 1814, 1863, 1912, 1960, 2009, 2058, 2106, 2154, 2203, 2251, 2299, 2347,
	2395, 2443, 2491, 2538, 2586, 2633, 2681, 2728, 2775, 2822, 2869, 2916, 2963, 3010, 3056, 3103,
	3149, 3195, 3241, 3287, 3333, 3379, 3424, 3470, 3515, 3560, 3605, 3650, 3695, 3739, 3784, 3828,
	3872, 3917, 3960, 4004, 4048, 4091, 4135, 4178, 4221, 4263, 4306, 4349, 4391, 4433, 4475, 4517,
	4559, 4600, 4642, 4683, 4724, 4764, 4805, 4846, 4886, 4926, 4966, 5005, 5045, 5084, 5123, 5162,
	5201, 5240, 5278, 5316, 5354, 5392, 5429, 5467, 5504, 5541, 5577, 5614, 5650, 5686, 5722, 5758,
	5793, 5829, 5864, 5898, 5933, 5967, 6001, 6035, 6069, 6102, 6136, 6168, 6201, 6234, 6266, 6298,
	6330, 6361, 6393, 6424, 6455, 6485, 6516, 6546, 6575, 6605, 6634, 6664, 6692, 6721, 6749, 6777,
	6805, 6833, 6860, 6887, 6914, 6941, 6967, 6993, 7019, 7044, 7070, 7094, 7119, 7144, 7168, 7192,
	7215, 7239, 7262, 7285, 7307, 7329, 7351, 7373, 7394, 7416, 7436, 7457, 7477, 7497, 7517, 7537,
	7556, 7575, 7593, 7612, 7630, 7647, 7665, 7682, 7699, 7716, 7732, 7748, 7764, 7779, 7794, 7809,
	7824, 7838, 7852, 7865, 7879, 7892, 7905, 7917, 7929, 7941, 7953, 7964, 7975, 7986, 7996, 8006,
	8016, 8025, 8035, 8043, 8052, 8060, 8068, 8076, 8083, 8090, 8097, 8103, 8110, 8115, 8121, 8126,
	8131, 8136, 8140, 8144, 8148, 8151, 8154, 8157, 8159, 8162, 8163, 8165, 8166, 8167, 8168, 8168
};

/* 65536 / 2^(n / 64): what n of the attenuation's units (3/32 dB) leave of a level */
static const uint32_t GAINS[64] =
{
	65536, 64830, 64132, 63441, 62757, 62081, 61413, 60751, 60097, 59449, 58809, 58176, 57549, 56929, 56316, 55709,
	55109, 54515, 53928, 53347, 52773, 52204, 51642, 51085, 50535, 49991, 49452, 48920, 48393, 47871, 47356, 46846,
	46341, 45842, 45348, 44859, 44376, 43898, 43425, 42958, 42495, 42037, 41584, 41136, 40693, 40255, 39821, 39392,
	38968, 38548, 38133, 37722, 37316, 36914, 36516, 36123, 35734, 35349, 34968, 34591, 34219, 33850, 33486, 33125
};

/* 2^30 2^(n / 12), the semitones; 2^30 2^(n / 768), the 64ths of one */
static const uint32_t SEMITONES[12] =
{
	1073741824, 1137589835, 1205234447, 1276901417, 1352829926, 1433273380,
	1518500250, 1608794974, 1704458901, 1805811301, 1913190429, 2026954652
};
static const uint32_t FINE_STEPS[64] =
{
	1073741824, 1074711351, 1075681754, 1076653033, 1077625190, 1078598223, 1079572136, 1080546928,
	1081522600, 1082499153, 1083476588, 1084454905, 1085434106, 1086414191, 1087395161, 1088377016,
	1089359758, 1090343388, 1091327906, 1092313312, 1093299609, 1094286796, 1095274874, 1096263845,
	1097253708, 1098244466, 1099236118, 1100228665, 1101222108, 1102216449, 1103211687, 1104207825,
	1105204861, 1106202798, 1107201636, 1108201375, 1109202018, 1110203564, 1111206014, 1112209370,
	1113213631, 1114218799, 1115224875, 1116231859, 1117239753, 1118248556, 1119258271, 1120268897,
	1121280436, 1122292888, 1123306254, 1124320536, 1125335733, 1126351846, 1127368878, 1128386827,
	1129405696, 1130425485, 1131446194, 1132467826, 1133490379, 1134513856, 1135538257, 1136563583
};

/* What a rate (0 to 63) takes off a level in an envelope's clock, in 65536ths of the attenuation's unit */
static const uint32_t FALLS[64] =
{
	     0,      0,     16,     16,     32,     32,     48,     48,
	    64,     80,     96,    112,    128,    160,    192,    224,
	   256,    320,    384,    448,    512,    640,    768,    896,
	  1024,   1280,   1536,   1792,   2048,   2560,   3072,   3584,
	  4096,   5120,   6144,   7168,   8192,  10240,  12288,  14336,
	 16384,  20480,  24576,  28672,  32768,  40960,  49152,  57344,
	 65536,  81920,  98304, 114688, 131072, 163840, 196608, 229376,
	262144, 327680, 393216, 458752, 524288, 524288, 524288, 524288
};

/* An attack goes a part of the way that is left at each clock: what is left over it, as the 768ths of an octave it
   shrinks by, in 65536ths (62 and 63 are at the top from the start) */
static const uint32_t RISES[64] =
{
	       0,        0,     1144,     1144,     2288,     2288,     3432,     3432,
	    4577,     5721,     6865,     8009,     9153,    11441,    13730,    16018,
	   18306,    22883,    27459,    32036,    36612,    45765,    54918,    64071,
	   73224,    91530,   109836,   128142,   146448,   183061,   219673,   256285,
	  292897,   366121,   439345,   512570,   585794,   732242,   878691,  1025139,
	 1171587,  1464484,  1757381,  2050278,  2343175,  2928969,  3514762,  4100556,
	 4686350,  5938798,  7191247,  8443696,  9696144, 12494489, 15292833, 18091177,
	20889521, 28250053, 35610585, 42971116, 50331648, 50331648,        0,        0
};

/* the wave whole, and what depends on the output's rate */
static int16_t g_sine[1024];
static uint32_t g_rate;
static uint32_t g_top_step;             /* the first pitch's phase step seven octaves up */
static uint32_t g_detune_step;
static uint32_t g_falls[64];            /* a block's */
static uint32_t g_keeps[64];            /* what an attack leaves after a block, in 2^-30 */

/* the shared wave: -128 to 127 by its depth */
static uint32_t g_lfo_phase, g_lfo_step;
static uint8_t g_lfo_shape, g_vibrato_depth;
static int32_t g_vibrato_level;

/* 2^(units / 768) in 2^-30, for units under an octave */
static uint32_t ratio(uint32_t units)
{
	return (uint32_t)(((uint64_t)SEMITONES[units >> 6] * FINE_STEPS[units & 63u]) >> 30);
}

/* 2^(-units / 768 / 65536) in 2^-30 */
static uint32_t shrink(uint64_t units)
{
	const uint32_t whole = (uint32_t)(units >> 16), fraction = (uint32_t)units & 0xFFFFu;
	const uint32_t octaves = whole / OCTAVE, rest = whole % OCTAVE;
	uint32_t kept;

	if (octaves >= 30)
		return 0;
	kept = rest ? ratio(OCTAVE - rest) >> (octaves + 1) : (1u << 30) >> octaves;
	/* (under a 768th of an octave a straight line does: ln 2 / 768, in 2^-48) */
	return kept - (uint32_t)(((uint64_t)kept * (((uint64_t)fraction * 3876390u) >> 16)) >> 32);
}

/* The sustain's level and the release, as an instrument has them in one byte */
static void set_release(synth_operator *shape, uint8_t byte)
{
	const uint8_t sustain = byte >> 4;

	shape->sustain = (uint16_t)((sustain == 15u ? 31u : sustain) * 32u);
	shape->release = (uint8_t)((byte & 0x0Fu) * 4u + 2u);
}

static void set_operator(synth_operator *shape, uint8_t pitch, uint8_t attack, uint8_t decay, uint8_t decay_2,
	uint8_t release)
{
	/* 0, 6, 7.8 and 9.5 semitones */
	static const uint16_t ABOVE[4] = { 0, 384, 500, 608 };

	shape->multiple = pitch & 0x0Fu;
	shape->detune = (int8_t)(pitch >> 4 & 3u);
	if (pitch & 0x40u)
		shape->detune = (int8_t)-shape->detune;
	shape->above = ABOVE[decay_2 >> 6];
	shape->attack = (uint8_t)((attack & 0x1Fu) * 2u);
	shape->decay = (uint8_t)((decay & 0x1Fu) * 2u);
	shape->decay_2 = (uint8_t)((decay_2 & 0x1Fu) * 2u);
	shape->key_shift = (uint8_t)(3u - (attack >> 6));
	set_release(shape, release);
}

void synth_reset(uint32_t rate)
{
	const uint64_t clocks = CLOCKS_A_BLOCK / rate;

	for (int index = 0; index < 256; index++)
	{
		g_sine[index] = QUARTER_SINE[index];
		g_sine[511 - index] = QUARTER_SINE[index];
		g_sine[512 + index] = (int16_t)-QUARTER_SINE[index];
		g_sine[1023 - index] = (int16_t)-QUARTER_SINE[index];
	}
	g_rate = rate;
	g_top_step = (uint32_t)(((uint64_t)TOP_OCTAVE_HZ << 16) / rate);
	g_detune_step = DETUNE_UNIT / rate;
	for (int index = 0; index < 64; index++)
	{
		g_falls[index] = (uint32_t)((FALLS[index] * clocks) >> 16);
		g_keeps[index] = shrink((RISES[index] * clocks) >> 16);
	}
	g_lfo_phase = 0;
	synth_lfo_frequency(0u);
	g_lfo_shape = WAVE_RAMP;
	g_vibrato_depth = 0;
	g_vibrato_level = 0;
	memset(synth_voices, 0, sizeof(synth_voices));
	for (int voice = 0; voice < SYNTH_VOICES; voice++)
		for (int index = 0; index < 4; index++)
		{
			set_operator(&synth_voices[voice].operators[index], 0u, 0u, 0u, 0u, 0u);
			synth_voices[voice].waves[index].stage = RELEASE;
			synth_voices[voice].waves[index].attenuation = ATTENUATION_LAST;
		}
}

/* ---- the wave the voices share: each takes its part of it ---- */

void synth_lfo_frequency(uint8_t frequency)
{
	/* (the low half is 16 to 31 units, doubled by the high half) */
	g_lfo_step = (uint32_t)((((uint64_t)(0x10u | (frequency & 0x0Fu)) << (frequency >> 4)) * LFO_CLOCK) / g_rate);
}

void synth_lfo_waveform(uint8_t waveform)
{
	g_lfo_shape = waveform & 3u;
}

void synth_vibrato_depth(uint8_t depth)
{
	g_vibrato_depth = depth & 0x7Fu;
}

void synth_tremolo_depth(uint8_t depth)
{
	(void)depth;
}

void synth_lfo_sensitivity(uint8_t voice, uint8_t sensitivity)
{
	synth_voices[voice].vibrato = sensitivity >> 4 & 7u;
}

void synth_lfo_block(void)
{
	int32_t wave;

	g_lfo_phase += g_lfo_step;
	wave = (int32_t)(g_lfo_phase >> 24);
	switch (g_lfo_shape)
	{
	case WAVE_RAMP:
		wave = wave < 128 ? wave : wave - 256;
		break;
	case WAVE_SQUARE:
		wave = wave < 128 ? 127 : -128;
		break;
	case WAVE_TRIANGLE:
		if (wave < 64)
			wave = 2 * wave + 1;
		else if (wave < 128)
			wave = 254 - 2 * wave;
		else if (wave < 192)
			wave = 255 - 2 * wave;
		else
			wave = 2 * wave - 512;
		break;
	default:
		wave = 0;
		break;
	}
	g_vibrato_level = (wave * g_vibrato_depth) >> 7;
}

/* Where it takes a voice's pitch, in its units */
static int16_t swing_of(const synth_voice *voice)
{
	if (voice->vibrato == 0)
		return 0;
	if (voice->vibrato < 6)
		return (int16_t)(g_vibrato_level >> (6 - voice->vibrato));
	return (int16_t)(g_vibrato_level * (1 << (voice->vibrato - 5)));
}

/* ---- a voice ---- */

static void connect(synth_voice *voice, uint8_t connection)
{
	voice->routing = connection & 7u;
	voice->feedback = connection >> CONNECTION_FEEDBACK & 7u;
	voice->heard = (connection & CONNECTION_HEARD) != 0;
	voice->right = (connection & CONNECTION_RIGHT) != 0;
}

void synth_instrument(uint8_t number, const struct fm_patch *patch)
{
	synth_voice *voice = &synth_voices[number];
	synth_operator *operators = voice->operators;

	connect(voice, patch->connection);
	set_operator(&operators[M1], patch->m1_detune_multiple, patch->m1_attack, patch->m1_decay_1, patch->m1_decay_2,
		patch->m1_release);
	set_operator(&operators[C1], patch->c1_detune_multiple, patch->c1_attack, patch->c1_decay_1, patch->c1_decay_2,
		patch->c1_release);
	set_operator(&operators[M2], patch->m2_detune_multiple, patch->m2_attack, patch->m2_decay_1, patch->m2_decay_2,
		patch->m2_release);
	set_operator(&operators[C2], patch->c2_detune_multiple, patch->c2_attack, patch->c2_decay_1, patch->c2_decay_2,
		patch->c2_release);
	voice->retune = true;
}

void synth_level(uint8_t voice, uint8_t operator_number, uint8_t attenuation)
{
	/* (the layer's numbers go M1, M2, C1, C2) */
	static const uint8_t OPERATORS[4] = { M1, M2, C1, C2 };

	synth_voices[voice].operators[OPERATORS[operator_number & 3u]].level = (uint16_t)((attenuation & 0x7Fu) * LEVEL_UNITS);
}

void synth_pitch(uint8_t voice, uint8_t key_code, uint8_t fraction)
{
	const uint32_t note = key_code & 0x0Fu;

	/* (a note's number skips one in four) */
	synth_voices[voice].pitch = (uint16_t)((key_code >> 4 & 7u) * OCTAVE + (note - (note >> 2)) * 64u + (fraction >> 2));
	synth_voices[voice].retune = true;
}

void synth_key_on(uint8_t number)
{
	synth_voice *voice = &synth_voices[number];

	if (voice->on)
		return;
	voice->on = true;
	voice->struck = true;
	for (int index = 0; index < 4; index++)
	{
		voice->waves[index].stage = ATTACK;
		voice->waves[index].phase = 0;
	}
}

void synth_key_off(uint8_t number)
{
	synth_voice *voice = &synth_voices[number];

	voice->on = false;
	voice->struck = false;
	for (int index = 0; index < 4; index++)
		voice->waves[index].stage = RELEASE;
}

void synth_fast_release(uint8_t number)
{
	synth_voice *voice = &synth_voices[number];

	for (int index = 0; index < 4; index++)
		set_release(&voice->operators[index], 0xFFu);
	voice->retune = true;
}

void synth_connection(uint8_t voice, uint8_t connection)
{
	connect(&synth_voices[voice], connection);
}

/* A pitch's phase step a sample */
static uint32_t step_of(int32_t pitch)
{
	const uint32_t at = pitch < 0 ? 0u : pitch >= PITCHES ? PITCHES - 1u : (uint32_t)pitch;

	return (uint32_t)(((uint64_t)g_top_step * ratio(at % OCTAVE)) >> 30) >> (TOP_OCTAVE - at / OCTAVE);
}

/* A rate with the note's part, a 0 stays */
static uint8_t rate_of(uint8_t rate, uint32_t key)
{
	if (rate == 0)
		return 0;
	return (uint8_t)(rate + key < 63u ? rate + key : 63u);
}

/* The steps and the rates of the voice's note */
static void tune(synth_voice *voice)
{
	const uint32_t pitch = voice->pitch;
	const uint32_t key = pitch < PITCHES ? pitch / 192u : 31u;      /* a step every three semitones: 0 to 31 */

	for (int index = 0; index < 4; index++)
	{
		const synth_operator *shape = &voice->operators[index];
		synth_wave *wave = &voice->waves[index];
		const uint32_t faster = key >> shape->key_shift;
		uint32_t step = step_of((int32_t)pitch + shape->above + voice->swing);

		if (shape->detune > 0)
			step += DETUNE_STEPS[key][shape->detune - 1] * g_detune_step;
		else if (shape->detune < 0)
			step -= DETUNE_STEPS[key][-shape->detune - 1] * g_detune_step;
		wave->step = shape->multiple ? step * shape->multiple : step >> 1;
		wave->rates[ATTACK] = rate_of(shape->attack, faster);
		wave->rates[DECAY] = rate_of(shape->decay, faster);
		wave->rates[FADE] = rate_of(shape->decay_2, faster);
		wave->rates[RELEASE] = rate_of(shape->release, faster);
	}
	voice->retune = false;
}

/* An envelope a block on: the operator's gain at its end */
static int32_t envelope_block(synth_wave *wave, const synth_operator *shape)
{
	const uint8_t rate = wave->rates[wave->stage];
	uint32_t level;

	if (wave->stage == ATTACK)
	{
		if (wave->attenuation && rate < INSTANT_ATTACK)
		{
			const uint32_t left = (uint32_t)(((uint64_t)(wave->attenuation + ATTACK_PAST) * g_keeps[rate]) >> 30);

			wave->attenuation = left > ATTACK_PAST ? left - ATTACK_PAST : 0u;
		}
		if (wave->attenuation == 0)
			wave->stage = DECAY;
	}
	else
	{
		wave->attenuation += g_falls[rate];
		if (wave->attenuation > ATTENUATION_LAST)
			wave->attenuation = ATTENUATION_LAST;
	}
	if (wave->stage == DECAY && wave->attenuation >= shape->sustain * ATTENUATION_ONE)
	{
		if (rate && wave->attenuation > shape->sustain * ATTENUATION_ONE)
			wave->attenuation = shape->sustain * ATTENUATION_ONE;
		wave->stage = FADE;
	}
	if (wave->attenuation > ATTENUATION_QUIET)
		return 0;
	level = shape->level + wave->attenuation / ATTENUATION_ONE;
	return level < 1023u ? (int32_t)(GAINS[level & 63u] >> (level >> 6)) : 0;
}

/* An operator's sample: its phase bent by 'bend' (2^-32 turns), its gain a step on */
static int32_t wave_sample(synth_wave *wave, uint32_t bend, int32_t *gain, int32_t change)
{
	const int32_t output = (g_sine[(wave->phase + bend) >> 22] * (*gain >> SOUND_BLOCK_SHIFT)) >> 16;

	wave->phase += wave->step;
	*gain += change;
	return output;
}

void synth_block(synth_voice *voice, int32_t mix[SOUND_BLOCK], int32_t *right)
{
	synth_wave *waves = voice->waves;
	const uint8_t carriers = CARRIERS[voice->routing];
	const uint8_t *from;
	int32_t gains[4], changes[4], outputs[8];
	bool sounds = false;

	if (voice->swing != swing_of(voice))
	{
		voice->swing = swing_of(voice);
		voice->retune = true;
	}
	if (voice->retune)
		tune(voice);
	if (voice->struck)
	{
		for (int index = 0; index < 4; index++)
			if (waves[index].rates[ATTACK] >= INSTANT_ATTACK)
				waves[index].attenuation = 0;
		voice->struck = false;
	}
	/* the gains in 16 times their unit: a block's change a sample is then a whole number */
	for (int index = 0; index < 4; index++)
	{
		const int32_t before = waves[index].gain;

		waves[index].gain = envelope_block(&waves[index], &voice->operators[index]);
		gains[index] = before * SOUND_BLOCK;
		changes[index] = waves[index].gain - before;
		if ((carriers >> index & 1u) && (before || waves[index].gain))
			sounds = true;
	}
	if (!sounds || !(voice->heard || (right && voice->right)))
		return;
	from = ROUTINGS[voice->routing];
	outputs[0] = 0;
	for (int sample = 0; sample < SOUND_BLOCK; sample++)
	{
		uint32_t bend = 0;
		int32_t heard = 0;

		/* (an output of 2048 is a turn; operator 1 bends itself by up to two, from its last two samples) */
		if (voice->feedback)
			bend = (uint32_t)(voice->last[0] + voice->last[1]) << (12 + voice->feedback);
		outputs[1] = wave_sample(&waves[0], bend, &gains[0], changes[0]);
		voice->last[0] = voice->last[1];
		voice->last[1] = (int16_t)outputs[1];
		outputs[2] = wave_sample(&waves[1], (uint32_t)outputs[from[0]] << 21, &gains[1], changes[1]);
		outputs[5] = outputs[1] + outputs[2];
		outputs[3] = wave_sample(&waves[2], (uint32_t)outputs[from[1]] << 21, &gains[2], changes[2]);
		outputs[6] = outputs[1] + outputs[3];
		outputs[7] = outputs[2] + outputs[3];
		outputs[4] = wave_sample(&waves[3], (uint32_t)outputs[from[2]] << 21, &gains[3], changes[3]);
		for (int index = 0; index < 4; index++)
			if (carriers >> index & 1u)
				heard += outputs[index + 1];
		if (voice->heard)
			mix[sample] += heard;
		if (right && voice->right)
			right[sample] += heard;
	}
}

void synth_state(simpsons_state *state)
{
	simpsons_state_bytes(state, synth_voices, sizeof(synth_voices));
	simpsons_state_bytes(state, &g_lfo_phase, sizeof(g_lfo_phase));
	simpsons_state_bytes(state, &g_lfo_step, sizeof(g_lfo_step));
	simpsons_state_bytes(state, &g_lfo_shape, sizeof(g_lfo_shape));
	simpsons_state_bytes(state, &g_vibrato_depth, sizeof(g_vibrato_depth));
	simpsons_state_bytes(state, &g_vibrato_level, sizeof(g_vibrato_level));
}
