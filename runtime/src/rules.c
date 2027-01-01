/**
 *    Name:        rules.c
 *    Description: the rules the game is played by (game/rules.h)
 *    Version:     0.1.0
 *    Created:     31-12-2026
 *    Modified:    31-12-2026
 *    Author:      Sebastian Toyos
 *
 *    license:BSD-3-Clause
 */
#include "game/rules.h"

#include <string.h>

struct game_rules game_rules;

#define RULE(name, from) { #name, offsetof(struct game_rules, name), from }

const game_rule game_rule_names[] =
{
	RULE(choose_character, 1),
	RULE(later_fixes, 1),
	RULE(later_sound, 1),
	RULE(enemy_balance, 2),
	RULE(boss_balance, 2),
	RULE(open_bosses, 2),
	RULE(player_balance, 2),
	RULE(knock_far, 2),
	RULE(score_by_enemy, 2),
	RULE(vital_bonus, 2),
	RULE(hidden_items, 2),
	RULE(object_details, 2),
	RULE(straight_hats, 2),
	RULE(no_wandering_zombie, 2),
	RULE(bonus_details, 2),
	RULE(longer_ending, 2),
	RULE(four_demos, 2),
};

const size_t game_rule_count = sizeof(game_rule_names) / sizeof(game_rule_names[0]);

static const char *const VERSIONS[] = { "simpsons", "simpsons2p", "simpsons2pj" };

static bool *rule_at(size_t at)
{
	return (bool *)((char *)&game_rules + at);
}

void game_rules_of_version(int version)
{
	for (size_t index = 0; index < game_rule_count; index++)
		*rule_at(game_rule_names[index].at) = version >= game_rule_names[index].from;
}

/* One name of a list: false, it is no rule's */
static bool set_one(const char *name, size_t length, bool on)
{
	for (int version = 0; version < 3; version++)
		if (strlen(VERSIONS[version]) == length && !strncmp(VERSIONS[version], name, length))
		{
			if (on)
				game_rules_of_version(version);
			return on;
		}
	for (size_t index = 0; index < game_rule_count; index++)
		if (strlen(game_rule_names[index].name) == length && !strncmp(game_rule_names[index].name, name, length))
		{
			*rule_at(game_rule_names[index].at) = on;
			return true;
		}
	return false;
}

const char *game_rules_set(const char *list)
{
	while (*list)
	{
		const size_t length = strcspn(list, ",");
		const bool off = *list == '-';

		if (length && !set_one(list + off, length - off, !off))
			return list;
		list += length + (list[length] == ',');
	}
	return NULL;
}

int game_rules_version_of_table(const char *table, bool *known)
{
	int version = 0;

	*known = false;
	for (size_t index = 0; index < game_rule_table_count; index++)
		if (!strcmp(game_rule_tables[index].table, table))
		{
			*known = true;
			if (*rule_at(game_rule_tables[index].rule) && *rule_at(game_rule_tables[index].also) && game_rule_tables[index].version > version)
				version = game_rule_tables[index].version;
		}
	return version;
}
