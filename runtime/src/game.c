/**
 *    Name:        game.c
 *    Description: the game as the ports run it: its assets, its reset, its screen drawn each frame, its sound, its state
 *    Version:     0.2.0
 *    Created:     06-11-2026
 *    Modified:    01-01-2027
 *    Author:      Sebastian Toyos
 *
 *    license:BSD-3-Clause
 *    A frame, when the game waits for it (runtime/src/game_program.c: next_frame): the screen is drawn, with the
 *    sprites it took the last time; it takes the ones the game has written since; the frame counts; and the port does
 *    its part (game_frame_done). So the picture shows a frame's sprites over the layers of the one after it, as the
 *    arcade does.
 */
#include "game/game.h"

#include "game/assets.h"
#include "game/native_sound.h"
#include "game/support.h"
#include "game/view.h"
#include "game.h"
#include "game_sound.h"

#include <stdio.h>
#include <string.h>

struct game game;
struct screen game_screen;

static bool g_draw;
static const int16_t *g_audio;
static size_t g_audio_count;

void (*game_frame_done)(void);
void (*game_frame_drawn)(void);

static void take_sprites(void)
{
	game_screen.sprites = 0;
	for (size_t number = 0; number < sizeof(game.sprites) / sizeof(game.sprites[0]); number++)
		screen_take_sprite(&game_screen, &game.sprites[number]);
}

void game_make_frame(void)
{
	if (g_draw)
	{
		view_draw(&game_screen);
		if (game_frame_drawn)
			game_frame_drawn();
	}
	take_sprites();
	cabinet_next_frame();
	if (game_frame_done)
		game_frame_done();
}

static const char *g_rules = "";

void game_choose_rules(const char *list)
{
	g_rules = list;
}

static const char *g_folder;            /* the assets' (NULL: the ROM set's), for other rules */
static char g_folder_path[1024];

/* The game's data and its sound's, by the rules chosen */
static const char *load_by_rules(const char *folder)
{
	static char unknown[160];
	char later[1024];
	bool other;
	const char *problem;

	game_rules_of_version(game_assets_set());
	if ((problem = game_rules_set(g_rules)) != NULL)
	{
		snprintf(unknown, sizeof(unknown), "no rule or version is named %s", problem);
		return unknown;
	}
	if (game_assets_set() != 0 && !game_rules.choose_character)
		return "with these assets each player chooses a character: the game of four seats needs the ones of simpsons";
	if ((problem = game_data_load(folder)) != NULL)
		return problem;
	/* (the cursor's sound and the VITAL BONUS' are the later versions') */
	other = game_assets_set() == 0 && (game_rules.later_sound || game_rules.choose_character || game_rules.vital_bonus);
	game_assets_version_folder(later, sizeof(later), folder, game_rules.later_sound || game_rules.choose_character ? 1 : 2);
	return native_sound_load(folder, other ? later : NULL, game_rules.later_sound);
}

static bool is_zip(const char *path)
{
	const size_t length = strlen(path);

	return length > 4 && path[length - 4] == '.' && (path[length - 3] | 0x20) == 'z' && (path[length - 2] | 0x20) == 'i'
		&& (path[length - 1] | 0x20) == 'p';
}

const char *game_load(const char *folder)
{
	const char *problem = NULL;

	if (folder && (game_assets_is_pack(folder) || is_zip(folder)))
	{
		problem = game_assets_is_pack(folder) ? game_assets_pack_take(folder) : game_assets_rom_set_take(folder, NULL);
		folder = NULL;
	}
	if (problem || (problem = game_assets_load(folder)) != NULL)
		return problem;
	g_folder = NULL;
	if (folder)
	{
		snprintf(g_folder_path, sizeof(g_folder_path), "%s", folder);
		g_folder = g_folder_path;
	}
	return load_by_rules(folder);
}

const char *game_change_rules(const char *list)
{
	const char *const before = g_rules, *problem;

	g_rules = list;
	if ((problem = load_by_rules(g_folder)) == NULL)
		return NULL;
	g_rules = before;
	load_by_rules(g_folder);
	return problem;
}

bool game_has_japan(void)
{
	char own[1024], file[1100];
	FILE *probe;

	if (!g_folder)
		return game_assets_have_japan();
	game_assets_version_folder(own, sizeof(own), g_folder, 2);
	snprintf(file, sizeof(file), "%s/set.txt", own);
	if (!(probe = fopen(file, "rb")))
		return false;
	fclose(probe);
	return true;
}

const char *game_reset(bool service, bool draw)
{
	const char *problem = game_program_reset();

	if (problem)
		return problem;
	memset(&game, 0, sizeof(game));
	memset(&game_screen, 0, sizeof(game_screen));
	view_reset();
	cabinet_reset(service);
	settings_to_factory();
	high_scores_to_factory();
	game_sound_reset(GAME_AUDIO_RATE);
	g_audio_count = 0;
	g_draw = draw;
	return NULL;
}

void game_end_frame(void)
{
	g_audio = game_sound_until(game_frame_number(), &g_audio_count);
}

void game_set_draw(bool draw)
{
	g_draw = draw;
}

const struct picture *game_picture(void)
{
	return (const struct picture *)view_picture().pixels;
}

void game_set(enum simpsons_script_what what, unsigned player, unsigned value)
{
	switch (what)
	{
	case SCRIPT_STEP:
		game.game_step = (uint8_t)value;
		game.step_phase = game.step_subphase = game.step_countdown = 0;
		break;
	case SCRIPT_LIVES:
		game.player_variables[player].lives = (uint16_t)value;
		break;
	case SCRIPT_ATTACKERS:
		game.objects[2 * player].player.attackers = (uint8_t)value;
		break;
	}
}

const int16_t *game_audio(size_t *count)
{
	*count = g_audio_count;
	return g_audio;
}

uint32_t game_audio_rate(void)
{
	return native_sound_rate();
}

uint64_t game_sound_samples_hash(void)
{
	uint64_t hash = 0xcbf29ce484222325ull;

	/* (each sample's low byte first, whatever the computer's order) */
	for (size_t index = 0; index < 2u * g_audio_count; index++)
	{
		const uint16_t sample = (uint16_t)g_audio[index];

		hash = (hash ^ (sample & 0xFFu)) * 0x100000001b3ull;
		hash = (hash ^ (sample >> 8)) * 0x100000001b3ull;
	}
	return hash;
}
