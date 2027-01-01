/**
 *    Name:        game_state.c
 *    Description: the game's save states: each part of it visited (game/state.h)
 *    Version:     0.1.0
 *    Created:     13-11-2026
 *    Modified:    01-01-2027
 *    Author:      Sebastian Toyos
 *
 *    license:BSD-3-Clause
 *    The pointers of each part are visited after its bytes, one by one: struct game's own are state_lists.h's, which
 *    tools/state_lists.py writes and whose records' it checks against src/state.h.
 */
#include "game/state.h"

#include "game/cabinet.h"
#include "game/program_data.h"
#include "game/rules.h"
#include "game/screen.h"
#include "game/settings.h"
#include "sound.h"
#include "sound_program.h"
#include "sound_voices.h"
#include "state.h"
#include "state_lists.h"
#include "state_parts.h"

#include <stddef.h>

#define COUNT(array) (sizeof(array) / sizeof((array)[0]))

static void (*g_more)(simpsons_state *state);

/* ---- what the pointers lead to ---- */

static bool in_game(const void *pointer, uint32_t *which, uint32_t *at)
{
	const uintptr_t start = (uintptr_t)&game, place = (uintptr_t)pointer;

	if (place < start || place - start >= sizeof(game))
		return false;
	*which = 0;
	*at = (uint32_t)(place - start);
	return true;
}

static void *of_game(uint32_t which, uint32_t at)
{
	return which == 0 && at < sizeof(game) ? (uint8_t *)&game + at : NULL;
}

static const simpsons_state_place GAME_PLACES[] = { { in_game, of_game }, { game_data_place, game_data_at } };

/* a drum kit: the synthesizer's, then the sampler's */
static bool drum_kit_place(const void *pointer, uint32_t *which, uint32_t *at)
{
	*at = 0;
	for (*which = 0; *which < COUNT(fm_drum_kits) + COUNT(pcm_drum_kits); ++*which)
		if (pointer == (*which < COUNT(fm_drum_kits) ? fm_drum_kits[*which] : pcm_drum_kits[*which - COUNT(fm_drum_kits)]))
			return true;
	return false;
}

static void *drum_kit_at(uint32_t which, uint32_t at)
{
	(void)at;
	if (which >= COUNT(fm_drum_kits) + COUNT(pcm_drum_kits))
		return NULL;
	return (void *)(uintptr_t)(which < COUNT(fm_drum_kits) ? fm_drum_kits[which] : pcm_drum_kits[which - COUNT(fm_drum_kits)]);
}

static const simpsons_state_place SOUND_PLACES[] = { { sound_data_place, sound_data_at }, { drum_kit_place, drum_kit_at } };

/* ---- the parts ---- */

#define GAME_POINTER(slot) simpsons_state_pointer(state, &(slot), GAME_PLACES, COUNT(GAME_PLACES))
#define SOUND_POINTER(slot) simpsons_state_pointer(state, &(slot), SOUND_PLACES, COUNT(SOUND_PLACES))

void game_state_pointer(simpsons_state *state, void *slot)
{
	simpsons_state_pointer(state, slot, GAME_PLACES, COUNT(GAME_PLACES));
}

/* The pointers of an object's own kind: a tail of them alone, the same in every view (tools/state_lists.py) */
#define OBJECT_TAIL       offsetof(struct object, attract_marge_profile.pad_3)
#define OBJECT_POINTERS   ((sizeof(struct object) - OBJECT_TAIL) / sizeof(void *))

static void game_part(simpsons_state *state)
{
	simpsons_state_part(state, "game");
	simpsons_state_bytes(state, &game, sizeof(game));
#define OWN_POINTER(name) GAME_POINTER(game.name);
	GAME_POINTERS(OWN_POINTER)
#undef OWN_POINTER
	for (size_t number = 0; number < COUNT(game.objects); number++)
	{
		struct object *object = &game.objects[number];
		void **tail = (void **)((uint8_t *)object + OBJECT_TAIL);

		GAME_POINTER(object->sprites);
		GAME_POINTER(object->draw_next);
		GAME_POINTER(object->hit_by);
		GAME_POINTER(object->hit_box);
		for (size_t slot = 0; slot < OBJECT_POINTERS; slot++)
			GAME_POINTER(tail[slot]);
	}
	for (size_t number = 0; number < COUNT(game.sprites); number++)
		GAME_POINTER(game.sprites[number].borrowed_object);
	for (size_t number = 0; number < COUNT(game.depth_rows); number++)
		GAME_POINTER(game.depth_rows[number].first);
	for (size_t number = 0; number < COUNT(game.palette_job_slots); number++)
		GAME_POINTER(game.palette_job_slots[number].effect.step);
	for (size_t number = 0; number < COUNT(game.demo_playbacks); number++)
		GAME_POINTER(game.demo_playbacks[number].input);
}

static void screen_part(simpsons_state *state)
{
	simpsons_state_part(state, "screen");
	simpsons_state_bytes(state, &game_screen, sizeof(game_screen));
	for (size_t number = 0; number < COUNT(game_screen.sprite); number++)
		GAME_POINTER(game_screen.sprite[number].borrowed_object);
}

static void settings_part(simpsons_state *state)
{
	simpsons_state_part(state, "settings");
	simpsons_state_bytes(state, &game_settings, sizeof(game_settings));
	simpsons_state_bytes(state, game_high_scores, sizeof(game_high_scores));
}

/* A channel's handler, by its number in the list (none: 0xFFFFFFFF) */
static channel_handler const HANDLERS[] = {
#define HANDLER(name) name,
	SOUND_HANDLERS(HANDLER)
#undef HANDLER
};

static void handler_of(simpsons_state *state, struct channel *channel)
{
	uint32_t number = 0;

	while (number < COUNT(HANDLERS) && HANDLERS[number] != channel->handler)
		number++;
	simpsons_state_bytes(state, &number, sizeof(number));
	if (simpsons_state_loading(state))
		channel->handler = number < COUNT(HANDLERS) ? HANDLERS[number] : NULL;
}

static void sound_part(simpsons_state *state)
{
	game_sound_state(state);
	for (size_t number = 0; number < COUNT(sample_voices); number++)
	{
		SOUND_POINTER(sample_voices[number].now.levels);
		SOUND_POINTER(sample_voices[number].before.levels);
	}
	simpsons_state_part(state, "sound program");
	simpsons_state_bytes(state, &driver, sizeof(driver));
	for (size_t number = 0; number < COUNT(driver.channels); number++)
	{
		struct channel *channel = &driver.channels[number];

		handler_of(state, channel);
#define CHANNEL_POINTER(name) SOUND_POINTER(channel->name);
		CHANNEL_POINTERS(CHANNEL_POINTER)
#undef CHANNEL_POINTER
	}
}

static void visit(simpsons_state *state)
{
	game_part(state);
	screen_part(state);
	settings_part(state);
	cabinet_state(state);
	sound_part(state);
	if (g_more)
		g_more(state);
}

/* ---- the states ---- */

/* The data the game runs on, the rules it is played by and the handlers there are: a state of others is another version's */
static uint32_t version(void)
{
	static const char handlers[] =
#define NAME(name) #name " "
		SOUND_HANDLERS(NAME);
#undef NAME
	const uint8_t *rules = (const uint8_t *)&game_rules;
	uint32_t sum = game_data_sum();

	for (size_t index = 0; index < sizeof(game_rules); index++)
		sum = (sum ^ rules[index]) * 16777619u;
	for (size_t index = 0; index < sizeof(handlers); index++)
		sum = (sum ^ (uint8_t)handlers[index]) * 16777619u;
	return sum;
}

bool game_state_possible(void)
{
	return game_in_main_loop();
}

simpsons_state_result game_state_save(const char *path, void (*more)(simpsons_state *state))
{
	if (!game_state_possible())
		return SIMPSONS_STATE_NOT_HERE;
	g_more = more;
	return simpsons_state_write(path, version(), game_frame_number(), visit);
}

simpsons_state_result game_state_load(const char *path, void (*more)(simpsons_state *state))
{
	if (!game_state_possible())
		return SIMPSONS_STATE_NOT_HERE;
	g_more = more;
	return simpsons_state_read(path, version(), visit);
}
