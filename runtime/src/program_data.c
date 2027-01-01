/**
 *    Name:        program_data.c
 *    Description: the game's tables, each by its name from the assets' data (game/program_data.h)
 *    Version:     0.2.0
 *    Created:     30-12-2026
 *    Modified:    01-01-2027
 *    Author:      Sebastian Toyos
 *
 *    license:BSD-3-Clause
 */
#include "game/program_data.h"

#include "assets_source.h"
#include "game/assets.h"
#include "game/rules.h"

#include <stdbool.h>
#include <stdio.h>

#define VERSIONS 3

/* The data of each version that a table is taken from */
static data_lists *g_versions[VERSIONS];

static const char *load_version(const char *folder, int version)
{
	const char *problem = NULL;
	char own[1024], path[1032];
	rom_version rom;

	if (!folder)                    /* (the player's ROM set) */
	{
		if (!assets_source_version(version, &rom))
			return "the game's rules need the Japanese version's ROM set (simpsons2pj.zip)";
		g_versions[version] = rom_data_lists(&rom, game_records, game_record_count, &problem);
		return g_versions[version] ? NULL : problem;
	}
	game_assets_version_folder(own, sizeof(own), folder, version);
	snprintf(path, sizeof(path), "%s/data", own);
	g_versions[version] = data_lists_read(path, game_records, game_record_count, &problem);
	return g_versions[version] ? NULL : problem;
}

const char *game_data_load(const char *folder)
{
	static char missing[160];
	const int own = game_assets_set();

	for (int version = 0; version < VERSIONS; version++)
	{
		data_lists_forget(g_versions[version]);
		g_versions[version] = NULL;
	}
	for (size_t index = 0; index < game_table_count; index++)
	{
		const game_table *table = &game_tables[index];
		bool of_a_rule;
		int version = game_rules_version_of_table(table->name, &of_a_rule);

		if (version < own)
			version = own;
		if (!g_versions[version])
		{
			const char *problem = load_version(folder, version);

			if (problem)
				return problem;
		}
		*table->data = data_lists_find(g_versions[version], table->name, table->kind, NULL);
		/* (one that no rule asks for may not be there, nor one that the version the assets are of does not read) */
		if (!*table->data && (version > own || (own == 0 && !of_a_rule)))
		{
			snprintf(missing, sizeof(missing), "the game's table %s is in no asset", table->name);
			return missing;
		}
	}
	return NULL;
}

/* ---- for the save states (runtime/src/game_state.c) ---- */

/* A list's number with its version's: which of them a pointer leads to */
#define VERSION_SHIFT 24

bool game_data_place(const void *pointer, uint32_t *which, uint32_t *at)
{
	for (uint32_t version = 0; version < VERSIONS; version++)
		if (g_versions[version] && data_lists_place(g_versions[version], pointer, which, at))
		{
			*which |= version << VERSION_SHIFT;
			return true;
		}
	return false;
}

void *game_data_at(uint32_t which, uint32_t at)
{
	const uint32_t version = which >> VERSION_SHIFT;

	if (version >= VERSIONS || !g_versions[version])
		return NULL;
	return data_lists_at(g_versions[version], which & ((1u << VERSION_SHIFT) - 1u), at);
}

uint32_t game_data_sum(void)
{
	uint32_t sum = 2166136261u;

	for (uint32_t version = 0; version < VERSIONS; version++)
	{
		sum = (sum ^ (g_versions[version] != NULL)) * 16777619u;
		if (g_versions[version])
			sum = data_lists_sum(g_versions[version], sum);
	}
	return sum;
}

size_t game_data_left(const void *pointer)
{
	size_t left = 0;

	for (uint32_t version = 0; version < VERSIONS && !left; version++)
		if (g_versions[version])
			left = data_lists_left(g_versions[version], pointer);
	return left;
}
