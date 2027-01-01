/**
 *    Name:        port_options.c
 *    Description: the port's options of the game with no screen: frames as pictures, the console version's menus and WIDE
 *    Version:     0.1.0
 *    Created:     01-01-2027
 *    Modified:    01-01-2027
 *    Author:      Sebastian Toyos
 *
 *    license:BSD-3-Clause
 *    Options: [--video-dump FRAME ... --video-dir DIR] [--stereo]
 *             (simpsons_console_headless: [--actions FILE] [--wide KIND] [--wide-check] [--wide-hashes FILE] [--arcade-start])
 *    --video-dump writes the frames FRAME ... as pictures into DIR (frame_FRAME.bmp). --stereo gives the sound as The
 *    Simpsons' SOUND: STEREO does (native_sound_set_wide).
 *
 *    The console version's build (SIMPSONS_CONSOLE: simpsons_console_headless, The Simpsons Mr. Plow Edition with no
 *    window, for quick checks: Sebas, "Hace un headless para probar rápido") runs the console's front end with its
 *    settings the defaults: the script's controls are the players' (the console puts them on their characters' slots), and
 *    --actions FILE gives the menus' actions and the players' own as the window's --actions does, a line each: the frame,
 *    then up, down, left, right, accept, back, start, pause or dump, and a player (1-4) for his own stick, buttons or START
 *    (start: player 1's when none); "pause" shows the pause's picture over the frames written from then on, CONTINUE chosen
 *    (the game goes on meanwhile: the window's pause holds it), and "dump" is the window's (none here). --wide KIND (off,
 *    16:10, 16:9, 20:9, auto, or its number: auto is OFF here, no screen) plays it with OPTIONS > VIDEO > WIDE so, the
 *    pictures written as wide as WIDE draws them, the console's picture over them; --wide-check says, each frame, which
 *    columns of WIDE's sides are not their layer's map's and what was put in there in sight; --wide-hashes FILE writes, each
 *    frame, the hash of the picture WIDE draws, before the console's own picture over it ("FRAME HASH WIDTH LEFT": FNV-1a
 *    over its columns' red, green and blue, row by row), so a change is seen in every frame of it; --arcade-start runs the
 *    arcade's own attract mode and controls (a script's coins and buttons straight into the game). Each picture written says
 *    where the console stands, on the standard output. Its letters: font.bmp beside it.
 */
#include "port_options.h"

#include "game/native_sound.h"
#include "game/screen.h"
#include "game/view.h"
#ifdef SIMPSONS_CONSOLE
#include "console.h"
#include "game/controls.h"
#endif

#include <inttypes.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define PICTURES_MOST 64

static uint64_t g_pictures[PICTURES_MOST];    /* --video-dump's frames */
static int g_picture_count;
static const char *g_picture_folder = ".";

static void stop(const char *what, const char *why)
{
	fprintf(stderr, "%s%s\n", what, why);
	exit(1);
}

/* ---- pictures ---- */

static void write_bmp(const char *path, const uint32_t *pixels, int width, int stride)
{
	const int height = SCREEN_HEIGHT;
	const uint32_t row_bytes = ((uint32_t)width * 3u + 3u) & ~3u, size = 54u + row_bytes * (uint32_t)height;
	uint8_t header[54] = { 'B', 'M' };
	FILE *output = fopen(path, "wb");

	if (!output)
		stop(path, ": cannot be written");
	for (int byte = 0; byte < 4; byte++)
	{
		header[2 + byte] = (uint8_t)(size >> (8 * byte));
		header[18 + byte] = (uint8_t)((uint32_t)width >> (8 * byte));
		header[22 + byte] = (uint8_t)((uint32_t)height >> (8 * byte));
		header[34 + byte] = (uint8_t)((row_bytes * (uint32_t)height) >> (8 * byte));
	}
	header[10] = 54;
	header[14] = 40;
	header[26] = 1;
	header[28] = 24;
	fwrite(header, 1, sizeof(header), output);
	for (int y = height - 1; y >= 0; y--)
	{
		static const uint8_t pad[3] = { 0, 0, 0 };

		for (int x = 0; x < width; x++)
		{
			const uint32_t pixel = pixels[y * stride + x];
			const uint8_t bgr[3] = { (uint8_t)pixel, (uint8_t)(pixel >> 8), (uint8_t)(pixel >> 16) };

			fwrite(bgr, 1, 3, output);
		}
		fwrite(pad, 1, row_bytes - (uint32_t)width * 3u, output);
	}
	fclose(output);
}

#ifdef SIMPSONS_CONSOLE
/* ---- the console's ---- */

#define ACTIONS_MOST    4096
#define KIND_PAUSE      ACTIONS          /* (past the menus' actions) */
#define KIND_DUMP       (ACTIONS + 1)
#define KINDS           (ACTIONS + 2)

static struct
{
	uint64_t frame;
	int kind;        /* ACTION_*, KIND_PAUSE or KIND_DUMP */
	int player;
	bool own;        /* (a player given: up ... back are that player's stick and buttons, not the menus' keys) */
} g_actions[ACTIONS_MOST];
static size_t g_action_count;
static bool g_pause_shown;    /* "pause": the pause's picture over the frames written from then on */
static bool g_wide_check, g_arcade_start;
static FILE *g_wide_hashes;
static struct controls g_players;    /* the script's controls: the players', not yet their characters' */

static void load_actions(const char *path)
{
	static const char *const names[KINDS] = { "up", "down", "left", "right", "accept", "back", "start", "pause", "dump" };
	char line[256], name[32];
	unsigned long long frame;
	int player;
	FILE *input = fopen(path, "r");

	if (!input)
		stop(path, ": cannot be read");
	while (fgets(line, sizeof(line), input) && g_action_count < ACTIONS_MOST)
	{
		int kind, read;

		if (line[0] == '#' || (read = sscanf(line, "%llu %31s %d", &frame, name, &player)) < 2)
			continue;
		for (kind = 0; kind < KINDS && strcmp(name, names[kind]) != 0; kind++)
			;
		if (kind == KINDS)
			stop(name, " is not one of up, down, left, right, accept, back, start, pause, dump");
		g_actions[g_action_count].frame = frame;
		g_actions[g_action_count].kind = kind;
		g_actions[g_action_count].player = read == 3 && player >= 1 && player <= CONSOLE_PLAYERS ? player - 1 : 0;
		g_actions[g_action_count].own = read == 3;
		g_action_count++;
	}
	fclose(input);
}

/* The players' controls, the script's and the frame's actions, into the console: it puts them in the game for the next
   frame. A START that would pause shows the pause's picture (the game goes on) */
static void console_inputs(uint64_t frame)
{
	static const uint8_t controls[ACTIONS] = { CONTROL_UP, CONTROL_DOWN, CONTROL_LEFT, CONTROL_RIGHT, CONTROL_ATTACK,
		CONTROL_JUMP, 0 };
	const struct controls *held = port_script_controls();
	uint8_t pressed[CONSOLE_PLAYERS], starts = 0;
	uint32_t menu_actions = 0;

	for (int player = 0; player < CONSOLE_PLAYERS; player++)
		pressed[player] = (uint8_t)~held->players[player];
	for (size_t index = 0; index < g_action_count; index++)
	{
		const int kind = g_actions[index].kind, player = g_actions[index].player;

		if (g_actions[index].frame != frame || kind == KIND_DUMP)
			continue;
		if (kind == KIND_PAUSE)
			g_pause_shown = console_can_pause();
		else if (kind == ACTION_START)
		{
			if (console_start_pauses(player))
				g_pause_shown = true;
			else
				starts |= (uint8_t)(1u << player);
		}
		else if (g_actions[index].own)
			pressed[player] |= controls[kind];
		else if (g_pause_shown && (kind == ACTION_BACK || kind == ACTION_ACCEPT))
			g_pause_shown = false;    /* (the pause's CONTINUE) */
		else
			menu_actions |= ACTION_BIT(kind);
	}
	console_actions(console_controls_waiting() >= 0 ? 0 : menu_actions);
	console_controls(pressed, starts);
}

static void write_wide_hash(uint64_t frame)
{
	const struct view_picture picture = view_picture();
	uint64_t hash = 0xcbf29ce484222325ull;

	for (int index = 0; index < picture.width * SCREEN_HEIGHT; index++)
		for (int shift = 16; shift >= 0; shift -= 8)
			hash = (hash ^ ((picture.pixels[index] >> shift) & 0xFFu)) * 0x100000001b3ull;
	fprintf(g_wide_hashes, "%" PRIu64 " %016" PRIx64 " %d %d\n", frame, hash, picture.width, picture.left);
}

static void set_wide(const char *kind)
{
	int wide = -1;

	for (int known = 0; known < WIDE_KINDS; known++)
		if (!strcmp(kind, console_wide_names[known]) || (kind[0] == '0' + known && !kind[1]))
			wide = known;
	if (wide < 0)
		stop(kind, ": WIDE is one of off, 16:10, 16:9, 20:9, auto (or 0-4)");
	console_settings.wide = wide;    /* (OPTIONS > VIDEO > WIDE) */
}
#endif

/* The picture as the window shows it: the console's own over it in its build, and where it stands said */
static void write_picture(uint64_t frame)
{
	static uint32_t pixels[VIEW_MAX_WIDTH * SCREEN_HEIGHT];
	const struct view_picture picture = view_picture();
	char path[1100];

	memcpy(pixels, picture.pixels, (size_t)picture.width * SCREEN_HEIGHT * sizeof(pixels[0]));
#ifdef SIMPSONS_CONSOLE
	{
		console_picture shown = { pixels, picture.width, picture.left, picture.width - SCREEN_WIDTH - picture.left };
		char text[1024];

		console_overlay(&shown);
		if (g_pause_shown)
			console_pause_overlay(&shown, CONSOLE_PAUSE_CONTINUE);
		console_describe(text, sizeof(text));
		printf("frame_%" PRIu64 ": %s\n", frame, text);
	}
#endif
	snprintf(path, sizeof(path), "%s/frame_%" PRIu64 ".bmp", g_picture_folder, frame);
	write_bmp(path, pixels, picture.width, picture.width);
}

/* ---- what main.c calls ---- */

const char port_usage[] = " [--video-dump FRAME ... --video-dir DIR] [--stereo]"
#ifdef SIMPSONS_CONSOLE
	" [--actions FILE] [--wide KIND] [--wide-check] [--wide-hashes FILE] [--arcade-start]"
#endif
	;

#ifdef SIMPSONS_CONSOLE
static void console_and_players(simpsons_state *state)
{
	console_state_part(state);
	simpsons_state_bytes(state, &g_players, sizeof(g_players));    /* (the script's, as it left them) */
	if (simpsons_state_loading(state))
	{
		uint8_t pressed[CONSOLE_PLAYERS];

		for (int player = 0; player < CONSOLE_PLAYERS; player++)
			pressed[player] = (uint8_t)~g_players.players[player];
		console_controls_held(pressed);    /* (what is held is no new press, as the window does after its pause) */
	}
}

void (*const port_state)(simpsons_state *state) = console_and_players;
#else
void (*const port_state)(simpsons_state *state) = NULL;
#endif

bool port_option(int argc, char **argv, int *index)
{
	const char *option = argv[*index];
	const bool has_value = *index + 1 < argc;

	if (!strcmp(option, "--stereo"))
		native_sound_set_wide(true);
	else if (!strcmp(option, "--video-dump") && has_value)
		while (*index + 1 < argc && argv[*index + 1][0] != '-' && g_picture_count < PICTURES_MOST)
			g_pictures[g_picture_count++] = strtoull(argv[++*index], NULL, 10);
	else if (!strcmp(option, "--video-dir") && has_value)
		g_picture_folder = argv[++*index];
#ifdef SIMPSONS_CONSOLE
	else if (!strcmp(option, "--actions") && has_value)
		load_actions(argv[++*index]);
	else if (!strcmp(option, "--wide") && has_value)
		set_wide(argv[++*index]);
	else if (!strcmp(option, "--wide-check"))
		g_wide_check = true;
	else if (!strcmp(option, "--wide-hashes") && has_value)
	{
		if (!(g_wide_hashes = fopen(argv[++*index], "w")))
			stop(argv[*index], ": cannot be written");
	}
	else if (!strcmp(option, "--arcade-start"))
		g_arcade_start = true;
#endif
	else
		return false;
	return true;
}

bool port_draws(void)
{
#ifdef SIMPSONS_CONSOLE
	if (g_wide_hashes)
		return true;
#endif
	return g_picture_count > 0;
}

void port_start(const char *program)
{
#ifdef SIMPSONS_CONSOLE
	char folder[1024];
	const char *slash = strrchr(program, '/'), *backslash = strrchr(program, '\\');
	const char *last = slash > backslash ? slash : backslash;

	g_players = game_controls;    /* (nothing pressed) */
	snprintf(folder, sizeof(folder), "%.*s", last ? (int)(last - program + 1) : 0, program);
	if (!console_attach(folder))
		fprintf(stderr, "%sfont.bmp cannot be read: the menus have no letters\n", folder);
	if (g_arcade_start)
		console_arcade_test();    /* (the arcade's scenarios in the console's build) */
	console_scores_open(NULL);    /* (none kept: a check's) */
#else
	(void)program;
#endif
}

struct controls *port_script_controls(void)
{
#ifdef SIMPSONS_CONSOLE
	if (!g_arcade_start)
		return &g_players;
#endif
	return &game_controls;
}

void port_frame(uint64_t frame)
{
#ifdef SIMPSONS_CONSOLE
	char text[512];

	console_inputs(frame);
	console_wide_frame();    /* (--wide: from the next frame drawn) */
	if (!g_wide_check)
		return;
	if (console_wide_check(text, sizeof(text)))
		printf("frame %" PRIu64 ": WIDE's sides not their map's: %s\n", frame, text);
	if (console_wide_spawn_check(text, sizeof(text)))
		printf("frame %" PRIu64 ": put in in WIDE's sides' sight: %s\n", frame, text);
#else
	(void)frame;
#endif
}

void port_frame_written(uint64_t frame)
{
#ifdef SIMPSONS_CONSOLE
	if (g_wide_hashes)
		write_wide_hash(frame);
#endif
	for (int index = 0; index < g_picture_count; index++)
		if (g_pictures[index] == frame)
			write_picture(frame);
}

void port_finish(void)
{
#ifdef SIMPSONS_CONSOLE
	if (g_wide_hashes)
		fclose(g_wide_hashes);
#endif
}
