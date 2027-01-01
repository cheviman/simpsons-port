/**
 *    Name:        main.c
 *    Description: the game with no screen or sound: the controls a script drives, and a recording of the play
 *    Version:     0.2.0
 *    Created:     06-11-2026
 *    Modified:    01-01-2027
 *    Author:      Sebastian Toyos
 *
 *    license:BSD-3-Clause
 *    Usage: simpsons_game_headless [--script FILE] [--frames N] [--record FILE] [--sound-wav FILE] [--service]
 *                                  [--assets FOLDER] [--version SET] [--rules LIST] [--draw] [--check-view]
 *                                  [--hashes FILE] [--save-state FRAME FILE] [--load-state FILE]
 *    The game (game/game.h) from its assets (--assets, assets/ by default). The script (simpsons/script.h) is applied when each frame
 *    is done. --record writes what the play shows, sounds and how it stands (game/play_record.h): tools/check_plays.py compares it
 *    with the one kept of the same script. --sound-wav writes the sound the ports play (stereo, 16 bits). --service holds the
 *    test switch from the start.
 *    --draw draws every frame, as a port does, with nothing of it written (to measure it). --check-view draws each frame with the
 *    decompilation's own drawing too (screen_draw) and stops at the first pixel the ports' (game/view.h) has different.
 *    --hashes writes a line for each frame: its number and the hashes of its picture, of how the game stands and of its sound. --save-state writes a save
 *    state (game/state.h) at a frame, and --load-state puts one back at the first frame that can take it: the frames after it are
 *    those of the play that wrote it (tools/check_states.py).
 *    --rules: what of the other versions the game has, by the names game/rules.h gives ("choose_character,later_fixes");
 *    a version's name stands for all of its own. --version takes the assets of another version whole, its rules with them.
 *    The assets are a folder of them (tools/extract_assets.py), the ROM set's .zip or a pack (game/assets.h).
 *    The port's own options are in port_options.c.
 */
#include "game/game.h"
#include "game/play_record.h"
#include "game/rules.h"
#include "game/state.h"
#include "port_options.h"
#include "simpsons/script.h"

#include <inttypes.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define STATES_MOST 16
#define USAGE "Usage: simpsons_game_headless [--script FILE] [--frames N] [--record FILE] [--sound-wav FILE] [--service]" \
	" [--assets FOLDER|ROM|PACK] [--version SET] [--rules LIST] [--draw] [--check-view] [--hashes FILE] [--save-state FRAME FILE]" \
	" [--load-state FILE]"

static uint64_t g_frames = 600;
static FILE *g_record;
static FILE *g_hashes;
static const char *g_state_loaded;     /* --load-state's file, until it is */
static struct { uint64_t frame; const char *file; } g_states_saved[STATES_MOST];    /* --save-state's */
static int g_state_count;
static simpsons_script *g_script;
static FILE *g_wav;
static uint32_t g_wav_bytes;

static FILE *open_output(const char *path)
{
	FILE *file = fopen(path, "w");

	if (!file)
	{
		fprintf(stderr, "%s: cannot be written\n", path);
		exit(1);
	}
	return file;
}

static void put_le(FILE *file, uint32_t value, int bytes)
{
	for (int index = 0; index < bytes; index++)
		fputc((int)(value >> (8 * index)) & 0xFF, file);
}

/* The WAV's header, 16-bit stereo at the sound's rate: written first with no length, then again with it */
static void wav_header(void)
{
	const uint32_t rate = game_audio_rate();

	fseek(g_wav, 0, SEEK_SET);
	fwrite("RIFF", 1, 4, g_wav);
	put_le(g_wav, 36u + g_wav_bytes, 4);
	fwrite("WAVEfmt ", 1, 8, g_wav);
	put_le(g_wav, 16, 4);
	put_le(g_wav, 1, 2);
	put_le(g_wav, 2, 2);
	put_le(g_wav, rate, 4);
	put_le(g_wav, rate * 4u, 4);
	put_le(g_wav, 4, 2);
	put_le(g_wav, 16, 2);
	fwrite("data", 1, 4, g_wav);
	put_le(g_wav, g_wav_bytes, 4);
}

static void finish(void)
{
	if (g_wav)
	{
		wav_header();
		fclose(g_wav);
	}
	if (g_record)
		fclose(g_record);
	if (g_hashes)
		fclose(g_hashes);
	port_finish();
	printf("frames:            %" PRIu64 "\n", game_frame_number());
	printf("coins counted:     %u and %u\n", (unsigned)game_coins_counted(0), (unsigned)game_coins_counted(1));
	fflush(stdout);
	exit(0);
}

/* --check-view: the frame just drawn (game_frame_drawn: the screen is still the one it was drawn from) */
static void check_view(void)
{
	static struct picture reference;
	const struct picture *drawn = game_picture();

	screen_draw(&game_screen, &reference);
	for (int index = 0; index < SCREEN_WIDTH * SCREEN_HEIGHT; index++)
		if (reference.pixels[index] != drawn->pixels[index])
		{
			fprintf(stderr, "frame %" PRIu64 ", %d, %d: %06X, and it is %06X\n", game_frame_number() + 1, index % SCREEN_WIDTH,
				index / SCREEN_WIDTH, (unsigned)drawn->pixels[index], (unsigned)reference.pixels[index]);
			exit(4);
		}
}

static void set_nothing(enum simpsons_script_what what, unsigned player, unsigned value)
{
	(void)what;
	(void)player;
	(void)value;
}

static void state_done(const char *path, simpsons_state_result result)
{
	if (result == SIMPSONS_STATE_DONE)
		return;
	fprintf(stderr, "%s: %s\n", path, simpsons_state_problem(result));
	exit(1);
}

/* A frame is done: the controls change, the frame's sound closes and the recording takes it */
static void frame_done(void)
{
	uint64_t number;

	if (g_state_loaded && game_state_possible())
	{
		struct controls passed = game_controls;
		uint64_t frame = game_frame_number();

		state_done(g_state_loaded, game_state_load(g_state_loaded, port_state));
		g_state_loaded = NULL;
		/* (the script up to the state's frame, which had been done: what it did is in the state) */
		while (++frame <= game_frame_number())
			simpsons_script_apply(g_script, frame, &passed, set_nothing);
		return;
	}
	number = game_frame_number();
	simpsons_script_apply(g_script, number, port_script_controls(), game_set);
	port_frame(number);
	game_end_frame();
	if (g_wav)
	{
		size_t count;
		const int16_t *samples = game_audio(&count);

		for (size_t index = 0; index < 2u * count; index++)
			put_le(g_wav, (uint16_t)samples[index], 2);
		g_wav_bytes += (uint32_t)(4u * count);
	}
	if (g_record)
		play_record_frame(g_record, number, picture_hash(game_picture()), game_sound_samples_hash());
	if (g_hashes)
		fprintf(g_hashes, "%" PRIu64 " %016" PRIx64 " %016" PRIx64 " %016" PRIx64 "\n", number, picture_hash(game_picture()),
			play_state_hash(), game_sound_samples_hash());
	port_frame_written(number);
	for (int index = 0; index < g_state_count; index++)
		if (number == g_states_saved[index].frame)
			state_done(g_states_saved[index].file, game_state_save(g_states_saved[index].file, port_state));
	if (number >= g_frames)
		finish();
}

int main(int argc, char **argv)
{
	const char *assets = "assets", *script_path = NULL, *problem, *version = NULL;
	char version_path[1100];
	bool frames_given = false, service = false, draw = false;

	for (int index = 1; index < argc; index++)
	{
		const bool has_value = index + 1 < argc;

		if (!strcmp(argv[index], "--frames") && has_value)
		{
			g_frames = strtoull(argv[++index], NULL, 10);
			frames_given = true;
		}
		else if (!strcmp(argv[index], "--record") && has_value)
			g_record = open_output(argv[++index]);
		else if (!strcmp(argv[index], "--hashes") && has_value)
			g_hashes = open_output(argv[++index]);
		else if (!strcmp(argv[index], "--save-state") && index + 2 < argc && g_state_count < STATES_MOST)
		{
			g_states_saved[g_state_count].frame = strtoull(argv[++index], NULL, 10);
			g_states_saved[g_state_count++].file = argv[++index];
		}
		else if (!strcmp(argv[index], "--load-state") && has_value)
			g_state_loaded = argv[++index];
		else if (!strcmp(argv[index], "--sound-wav") && has_value)
		{
			if (!(g_wav = fopen(argv[++index], "wb")))
			{
				fprintf(stderr, "%s: cannot be written\n", argv[index]);
				return 1;
			}
		}
		else if (!strcmp(argv[index], "--script") && has_value)
			script_path = argv[++index];
		else if (!strcmp(argv[index], "--assets") && has_value)
			assets = argv[++index];
		else if (!strcmp(argv[index], "--version") && has_value)
			version = argv[++index];
		else if (!strcmp(argv[index], "--rules") && has_value)
			game_choose_rules(argv[++index]);
		else if (!strcmp(argv[index], "--service"))
			service = true;
		else if (!strcmp(argv[index], "--draw"))
			draw = true;
		else if (!strcmp(argv[index], "--check-view"))
		{
			draw = true;
			game_frame_drawn = check_view;
		}
		else if (!port_option(argc, argv, &index))
		{
			fprintf(stderr, "%s%s\n", USAGE, port_usage);
			return 1;
		}
	}
	/* (another version than the one the assets are of: its own assets in their versions/SET, the rest theirs) */
	if (version)
	{
		snprintf(version_path, sizeof(version_path), "%s/versions/%s", assets, version);
		assets = version_path;
	}
	if ((problem = game_load(assets)) != NULL)
	{
		fprintf(stderr, "The game's assets in %s cannot be read: %s\n", assets, problem);
		return 1;
	}
	if ((problem = game_reset(service, draw || port_draws() || g_record != NULL || g_hashes != NULL)) != NULL)
	{
		fprintf(stderr, "The game does not start: %s\n", problem);
		return 1;
	}
	port_start(argv[0]);
	if (script_path)
	{
		char error[256];

		g_script = simpsons_script_load(script_path, error, sizeof(error));
		if (!g_script)
		{
			fprintf(stderr, "%s\n", error);
			return 1;
		}
		if (!frames_given && simpsons_script_frames(g_script))
			g_frames = simpsons_script_frames(g_script);
		simpsons_script_apply(g_script, 0, port_script_controls(), game_set);
	}
	if (g_wav)
		wav_header();
	game_frame_done = frame_done;
	game_run();
	return 3;
}
