/**
 *    Name:        play_record.c
 *    Description: a play's recording (game/play_record.h)
 *    Version:     0.1.0
 *    Created:     01-01-2027
 *    Modified:    01-01-2027
 *    Author:      Sebastian Toyos
 *
 *    license:BSD-3-Clause
 */
#include "game/play_record.h"

#include "game.h"

#include <inttypes.h>

#define DIGEST_START 0xcbf29ce484222325ull
#define DIGEST_PRIME 0x100000001b3ull

static uint64_t g_pictures = DIGEST_START, g_states = DIGEST_START, g_sounds = DIGEST_START;

static void take(uint64_t *digest, uint64_t value)
{
	*digest = (*digest ^ value) * DIGEST_PRIME;
}

static void take_object(const struct object *object)
{
	take(&g_states, object->flags);
	if (object->flags == OBJECT_FREE)
		return;
	take(&g_states, (uint8_t)object->type);
	take(&g_states, object->state);
	take(&g_states, object->kind);
	take(&g_states, object->animation);
	take(&g_states, object->frame);
	take(&g_states, object->frame_time);
	take(&g_states, object->attributes);
	take(&g_states, object->x);
	take(&g_states, (uint16_t)object->y);
	take(&g_states, (uint16_t)object->z);
	take(&g_states, (uint16_t)object->x_speed);
	take(&g_states, (uint16_t)object->y_speed);
	take(&g_states, (uint16_t)object->z_speed);
	take(&g_states, object->vitality);
	take(&g_states, object->damage);
	take(&g_states, object->attack);
	take(&g_states, object->hit);
	take(&g_states, object->points);
}

/* How the game stands: where it is, each object, each player */
static void take_state(void)
{
	take(&g_states, game.game_step);
	take(&g_states, game.mode_step);
	take(&g_states, game.mode_phase);
	take(&g_states, game.step_phase);
	take(&g_states, game.step_subphase);
	take(&g_states, game.stage_part);
	take(&g_states, (uint16_t)game.random_state);
	take(&g_states, game.camera_x);
	take(&g_states, game.camera_y);
	for (size_t index = 0; index < sizeof(game.objects) / sizeof(game.objects[0]); index++)
		take_object(&game.objects[index]);
	for (size_t index = 0; index < sizeof(game.player_variables) / sizeof(game.player_variables[0]); index++)
	{
		const struct player_values *player = &game.player_variables[index];

		take(&g_states, player->state);
		take(&g_states, player->lives);
		take(&g_states, player->score);
		take(&g_states, player->kept_life);
	}
}

void play_record_frame(FILE *file, uint64_t frame, uint64_t picture, uint64_t sound)
{
	take(&g_pictures, picture);
	take(&g_sounds, sound);
	take_state();
	if (frame % PLAY_RECORD_FRAMES == 0)
		fprintf(file, "%" PRIu64 " %016" PRIx64 " %016" PRIx64 " %016" PRIx64 "\n", frame, g_pictures, g_states, g_sounds);
}

uint64_t play_state_hash(void)
{
	const uint64_t kept = g_states;
	uint64_t hash;

	g_states = DIGEST_START;
	take_state();
	hash = g_states;
	g_states = kept;
	return hash;
}
