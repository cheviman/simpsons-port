/**
 *    Name:        sound_calls.c
 *    Description: every song and every effect played by itself, and what the sound program tells its voices in each (tools/check_sounds.py)
 *    Version:     0.1.0
 *    Created:     01-01-2027
 *    Modified:    01-01-2027
 *    Author:      Sebastian Toyos
 *
 *    license:BSD-3-Clause
 *    Usage: simpsons_sound_calls [--assets FOLDER] [--list] [NAME ...]
 *    A line for each sound: "NAME END PASSES MS CALLS MS:DIGEST ...". NAME is the sound's number and its argument (80:00), or a scene's
 *    name; "later:" goes before the ones of the later version's sound, when the assets have it. END says how it ended: "ends", "round" (a
 *    song whose tracks have all come back to where they had been) or "on" (an effect that goes on until it is told to stop: it is left after
 *    EFFECT_PASSES). MS is the time of the last call, from the first. Then, for each CHUNK calls, when the last of them was and the digest
 *    of all until then. --list writes the calls themselves, one a line, with their times.
 *
 *    A call is one of sound/layer.h's. Those that tell a voice what it already has are left out: they change nothing that is heard. The
 *    program's C is built here once more, with each call of the layer under another name (heard_...), which writes it down and makes it.
 */
#include "game/assets.h"
#include "game/native_sound.h"
#include "sound.h"

#include <inttypes.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define RATE            48000u
#define STEP            16u         /* samples at a time: never two passes in one */
#define CHUNK           1024u
#define EFFECT_PASSES   10000u
#define SONG_PASSES     300000u
#define LAST_PASSES     32u         /* after the end */
#define TURN_PASSES     16u         /* until every channel has had its turn */
#define EFFECTS_3F      60u
#define PLACES_7F       8u
#define KINDS           19
#define VOICES          12
#define STATES          0x40000u    /* a track's places, at most */
#define NOT_TOLD        0xFFFFFFFFu
#define FOR_EVER        0x40u

enum kind
{
	INSTRUMENT, LEVEL, PITCH, KEY_ON, KEY_OFF, FAST_RELEASE, CONNECTION, LFO_FREQUENCY, LFO_WAVEFORM, VIBRATO_DEPTH, TREMOLO_DEPTH,
	LFO_SENSITIVITY, SAMPLER_RESET, CHOOSE, VOLUME, SAMPLE_PITCH, PAN, START, STOP
};

static const char *const k_names[KINDS] =
{
	"instrument", "level", "pitch", "key_on", "key_off", "fast_release", "connection", "lfo_frequency", "lfo_waveform", "vibrato_depth",
	"tremolo_depth", "lfo_sensitivity", "sampler_reset", "sample_choose", "sample_volume", "sample_pitch", "sample_pan", "sample_start",
	"sample_stop"
};

static struct
{
	bool listening, list;
	uint64_t now, first, last;      /* samples: now, and of the first and the last call */
	uint32_t calls;
	uint64_t digest;
	uint32_t told[KINDS][VOICES][4];
	struct { uint64_t when, digest; } chunks[4096];
	uint32_t chunk_count;
} g_heard;

/* ---- the calls ---- */

static void digest(uint32_t value)
{
	for (int shift = 0; shift < 32; shift += 8)
		g_heard.digest = (g_heard.digest ^ (value >> shift & 0xFFu)) * 0x100000001b3ull;
}

static double milliseconds(uint64_t time)
{
	return (double)time * 1000.0 / RATE;
}

static void heard(enum kind kind, uint32_t voice, uint32_t part, uint32_t value)
{
	if (!g_heard.listening)
		return;
	if (g_heard.calls == 0)
		g_heard.first = g_heard.now;
	g_heard.last = g_heard.now;
	digest((uint32_t)kind << 16 | voice << 8 | part);
	digest(value);
	if (g_heard.list)
		printf("%10.1f  %2u %s%s%.0u %X\n", milliseconds(g_heard.now - g_heard.first), (unsigned)voice, k_names[kind], part ? " " : "",
			(unsigned)part, (unsigned)value);
	if (++g_heard.calls % CHUNK == 0 && g_heard.chunk_count < sizeof(g_heard.chunks) / sizeof(g_heard.chunks[0]))
	{
		g_heard.chunks[g_heard.chunk_count].when = g_heard.now - g_heard.first;
		g_heard.chunks[g_heard.chunk_count++].digest = g_heard.digest;
	}
}

/* A value a voice keeps until it is told another */
static void told(enum kind kind, uint32_t voice, uint32_t part, uint32_t value)
{
	if (g_heard.told[kind][voice][part] == value)
		return;
	g_heard.told[kind][voice][part] = value;
	heard(kind, voice, part, value);
}

void heard_synth_instrument(uint8_t voice, const struct fm_patch *patch)
{
	const uint8_t *bytes = (const uint8_t *)patch;
	uint32_t sum = 0x811C9DC5u;

	for (size_t at = 0; at < sizeof(*patch); at++)
		sum = (sum ^ bytes[at]) * 0x01000193u;
	heard(INSTRUMENT, voice, 0, sum);
	g_heard.told[CONNECTION][voice][0] = NOT_TOLD;
	synth_instrument(voice, patch);
}

void heard_synth_level(uint8_t voice, uint8_t operator_number, uint8_t attenuation)
{
	told(LEVEL, voice, operator_number, attenuation);
	synth_level(voice, operator_number, attenuation);
}

void heard_synth_pitch(uint8_t voice, uint8_t key_code, uint8_t fraction)
{
	told(PITCH, voice, 0, (uint32_t)key_code << 8 | fraction);
	synth_pitch(voice, key_code, fraction);
}

void heard_synth_key_on(uint8_t voice)
{
	heard(KEY_ON, voice, 0, 0);
	synth_key_on(voice);
}

void heard_synth_key_off(uint8_t voice)
{
	heard(KEY_OFF, voice, 0, 0);
	synth_key_off(voice);
}

void heard_synth_fast_release(uint8_t voice)
{
	heard(FAST_RELEASE, voice, 0, 0);
	synth_fast_release(voice);
}

void heard_synth_connection(uint8_t voice, uint8_t connection)
{
	told(CONNECTION, voice, 0, connection);
	synth_connection(voice, connection);
}

void heard_synth_lfo_frequency(uint8_t frequency)
{
	told(LFO_FREQUENCY, 0, 0, frequency);
	synth_lfo_frequency(frequency);
}

void heard_synth_lfo_waveform(uint8_t waveform)
{
	told(LFO_WAVEFORM, 0, 0, waveform);
	synth_lfo_waveform(waveform);
}

void heard_synth_vibrato_depth(uint8_t depth)
{
	told(VIBRATO_DEPTH, 0, 0, depth);
	synth_vibrato_depth(depth);
}

void heard_synth_tremolo_depth(uint8_t depth)
{
	told(TREMOLO_DEPTH, 0, 0, depth);
	synth_tremolo_depth(depth);
}

void heard_synth_lfo_sensitivity(uint8_t voice, uint8_t sensitivity)
{
	told(LFO_SENSITIVITY, voice, 0, sensitivity);
	synth_lfo_sensitivity(voice, sensitivity);
}

void heard_sampler_reset(void)
{
	heard(SAMPLER_RESET, 0, 0, 0);
	for (uint32_t voice = PCM_0; voice <= PCM_3; voice++)
		g_heard.told[VOLUME][voice][0] = g_heard.told[SAMPLE_PITCH][voice][0] = NOT_TOLD;
	sampler_reset();
}

void heard_sample_choose(uint8_t voice, const struct sample *sample)
{
	heard(CHOOSE, voice, 0, (uint32_t)(sample - samples));
	g_heard.told[SAMPLE_PITCH][voice][0] = NOT_TOLD;
	sample_choose(voice, sample);
}

void heard_sample_volume(uint8_t voice, uint8_t volume)
{
	told(VOLUME, voice, 0, volume);
	sample_volume(voice, volume);
}

void heard_sample_pitch(uint8_t voice, uint16_t pitch)
{
	told(SAMPLE_PITCH, voice, 0, pitch);
	sample_pitch(voice, pitch);
}

void heard_sample_pan(uint8_t voice, uint8_t pan)
{
	told(PAN, voice, 0, pan);
	sample_pan(voice, pan);
}

void heard_sample_start(uint8_t voice)
{
	heard(START, voice, 0, 0);
	sample_start(voice);
}

void heard_sample_stop(uint8_t voice)
{
	heard(STOP, voice, 0, 0);
	sample_stop(voice);
}

/* ---- where a song's tracks are ---- */

static uint64_t g_places[CHANNELS][STATES];
static const uint8_t *g_last_track[CHANNELS];
static uint16_t g_last_time[CHANNELS];
static bool g_round[CHANNELS];

/* How many times a loop or a part has still to be played. One of very many is a song's way to go on for ever: how many are left says
   nothing */
static uint64_t left_of(uint8_t count, const uint8_t *from, const uint8_t *data)
{
	return count == 0 ? 0u : (uint64_t)(from - data + 1) << 8 | (count < FOR_EVER ? count : 0u);
}

/* Whether the track has been in this same place, with the same left of each of its loops */
static bool been_there(int number)
{
	const struct channel *channel = &driver.channels[number];
	const uint8_t *data = songs[channel->song - FIRST_SONG].data;
	uint64_t key = (uint64_t)(channel->track - data) + 1u;
	uint32_t at;

	key = key * 0x100000001b3ull + channel->jump_count;
	key = key * 0x100000001b3ull + left_of(channel->loop_count, channel->loop_start, data);
	key = key * 0x100000001b3ull + left_of(channel->loop_2_count, channel->loop_2_start, data);
	key = key * 0x100000001b3ull + left_of(channel->part_count, channel->part_return, data);
	for (at = (uint32_t)(key >> 20) % STATES; g_places[number][at]; at = (at + 1u) % STATES)
		if (g_places[number][at] == key)
			return true;
	g_places[number][at] = key;
	return false;
}

/* Whether every track has come round or ended */
static bool tracks_done(void)
{
	bool done = true;

	for (int number = 0; number < CHANNELS; number++)
	{
		const struct channel *channel = &driver.channels[number];

		if (channel->song == 0 || g_round[number])
			continue;
		/* (a step read takes its time back; its place may be the same, a rest that is jumped to again and again) */
		if (channel->track != g_last_track[number] || channel->time < g_last_time[number])
			g_round[number] = been_there(number);
		g_last_track[number] = channel->track;
		g_last_time[number] = channel->time;
		done = done && g_round[number];
	}
	return done;
}

static bool silent(void)
{
	for (int number = 0; number < CHANNELS; number++)
		if (driver.channels[number].sound != 0 || driver.channels[number].song != 0)
			return false;
	return true;
}

/* ---- the sounds ---- */

typedef struct
{
	uint32_t pass;      /* when it is asked for */
	uint8_t sound, argument;
} request;

typedef struct
{
	const char *name;
	uint32_t passes;    /* until here, whatever plays */
	request requests[10];
} scene;

static const scene k_scenes[] =
{
	{ "song_fades_out", 12000, { { 0, 0x81, 0 }, { 2000, 0xFD, 0 } } },
	{ "song_after_another", 12000, { { 0, 0x81, 0 }, { 2000, 0xC2, 0 } } },
	{ "song_after_none", 3000, { { 0, 0xC2, 0 } } },
	{ "everything_stops", 3000, { { 0, 0x81, 0 }, { 1000, 0x40, 2 }, { 1020, 0x6F, 0 }, { 1100, 0x00, 0 } } },
	{ "effects_over_a_song", 9000, { { 0, 0x81, 0 }, { 800, 0x1E, 0 }, { 1100, 0x63, 0 }, { 1300, 0x65, 1 }, { 1500, 0x3F, 0x20 },
		{ 1900, 0x6F, 0 }, { 2500, 0x20, 0 }, { 2900, 0x40, 2 }, { 4000, 0x24, 1 } } },
	{ "a_sound_that_moves", 3000, { { 0, 0x7F, 1 }, { 300, 0x7F, 3 }, { 600, 0x7F, 7 }, { 900, 0x7F, 4 }, { 1200, 0x7F, 0 } } },
};

/* The ones the game asks for together: as many more as the argument says */
static const uint16_t k_groups[] =
{
	0x0101, 0x0301, 0x0501, 0x0801, 0x0A01, 0x0C01, 0x1601, 0x2401, 0x2A01, 0x2C02, 0x3003, 0x4002, 0x6501
};

static uint32_t g_passes;
static char **g_wanted;
static int g_wanted_count;

static void run_a_pass(void)
{
	static int16_t output[2 * STEP];
	const uint8_t before = driver.pass_count;

	while (driver.pass_count == before)
	{
		native_sound_render(output, STEP);
		g_heard.now += STEP;
	}
	g_passes++;
}

static bool wanted(const char *name)
{
	for (int index = 0; index < g_wanted_count; index++)
		if (!strcmp(g_wanted[index], name))
			return true;
	return g_wanted_count == 0;
}

static void play(const char *prefix, const char *sound, const request *requests, uint32_t count, uint32_t fixed)
{
	const char *end = "on";
	char name[64];
	uint32_t next = 0;
	const bool song = requests[0].sound >= FIRST_SONG;

	snprintf(name, sizeof(name), "%s%s", prefix, sound);
	if (!wanted(name))
		return;
	memset(g_places, 0, sizeof(g_places));
	memset(g_last_track, 0, sizeof(g_last_track));
	memset(g_last_time, 0, sizeof(g_last_time));
	memset(g_round, 0, sizeof(g_round));
	g_heard.listening = false;
	g_heard.calls = g_heard.chunk_count = 0;
	g_heard.now = g_heard.first = g_heard.last = 0;
	g_heard.digest = 0xcbf29ce484222325ull;
	memset(g_heard.told, 0xFF, sizeof(g_heard.told));
	native_sound_reset(RATE);
#ifdef SOUND_CALLS_START
	SOUND_CALLS_START
#endif
	/* (each voice has had its turn: it has been told that it is silent) */
	for (g_passes = 0; g_passes < TURN_PASSES;)
		run_a_pass();
	g_passes = 0;
	g_heard.now = g_heard.first = g_heard.last = 0;
	g_heard.listening = true;
	for (;;)
	{
		for (; next < count && requests[next].pass == g_passes; next++)
			native_sound_play(requests[next].sound, requests[next].argument);
		if (next == count && fixed ? g_passes == fixed : g_passes > EFFECT_PASSES && !song)
			break;
		if (!fixed && song ? tracks_done() || g_passes > SONG_PASSES : !fixed && silent())
		{
			end = silent() ? "ends" : g_passes > SONG_PASSES ? "on" : "round";
			break;
		}
		run_a_pass();
	}
	if (!strcmp(end, "ends"))
		for (uint32_t pass = 0; pass < LAST_PASSES; pass++)
			run_a_pass();
	printf("%s %s %" PRIu32 " %.1f %" PRIu32, name, fixed ? "scene" : end, g_passes, milliseconds(g_heard.last - g_heard.first),
		g_heard.calls);
	for (uint32_t chunk = 0; chunk < g_heard.chunk_count; chunk++)
		printf(" %.1f:%016" PRIx64, milliseconds(g_heard.chunks[chunk].when), g_heard.chunks[chunk].digest);
	printf(" %.1f:%016" PRIx64 "\n", milliseconds(g_heard.last - g_heard.first), g_heard.digest);
	fflush(stdout);
}

static void play_one(const char *prefix, uint32_t sound, uint32_t argument)
{
	const request one = { 0, (uint8_t)sound, (uint8_t)argument };
	char name[16];

	snprintf(name, sizeof(name), "%02X:%02X", (unsigned)sound, (unsigned)argument);
	play(prefix, name, &one, 1, 0);
}

static void play_all(const char *prefix, uint32_t effects)
{
	for (uint32_t song = 0; song < SONGS; song++)
		play_one(prefix, FIRST_SONG + song, 0);
	for (uint32_t effect = 1; effect <= effects; effect++)
		play_one(prefix, effect, 0);
	for (uint32_t effect = 0; effect < EFFECTS_3F; effect++)
		play_one(prefix, 0x3F, effect);
	for (uint32_t effect = 0x40; effect < 0x7F; effect++)
		play_one(prefix, effect, 0);
	for (uint32_t place = 0; place < PLACES_7F; place++)
		play_one(prefix, 0x7F, place);
	for (size_t group = 0; group < sizeof(k_groups) / sizeof(k_groups[0]); group++)
		play_one(prefix, k_groups[group] >> 8, k_groups[group] & 0xFFu);
	for (size_t index = 0; index < sizeof(k_scenes) / sizeof(k_scenes[0]); index++)
	{
		uint32_t count = 1;

		while (count < sizeof(k_scenes[index].requests) / sizeof(k_scenes[index].requests[0]) && k_scenes[index].requests[count].pass)
			count++;
		play(prefix, k_scenes[index].name, k_scenes[index].requests, count, k_scenes[index].passes);
	}
}

static void must(const char *problem)
{
	if (!problem)
		return;
	fprintf(stderr, "%s\n", problem);
	exit(1);
}

int main(int argc, char **argv)
{
	const char *assets = "assets";
	char later[1024];
	int at = 1;

	for (; at < argc && argv[at][0] == '-'; at++)
	{
		if (!strcmp(argv[at], "--assets") && at + 1 < argc)
			assets = argv[++at];
		else if (!strcmp(argv[at], "--list"))
			g_heard.list = true;
		else
		{
			fprintf(stderr, "Usage: simpsons_sound_calls [--assets FOLDER] [--list] [NAME ...]\n");
			return 1;
		}
	}
	g_wanted = &argv[at];
	g_wanted_count = argc - at;
	must(game_assets_load(assets));
	must(native_sound_load(assets, NULL, false));
	play_all("", 0x38);
	game_assets_version_folder(later, sizeof(later), assets, 1);
	if (native_sound_load(assets, later, true))
	{
		fprintf(stderr, "the assets have no later version's sound\n");
		return 0;
	}
	play_all("later:", 0x3C);
	return 0;
}
