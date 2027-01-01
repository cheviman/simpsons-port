/**
 *    Name:        rules.h
 *    Description: what the game's three versions do differently, each thing a rule that is on or off by itself
 *    Version:     0.1.0
 *    Created:     31-12-2026
 *    Modified:    31-12-2026
 *    Author:      Sebastian Toyos
 *
 *    license:BSD-3-Clause
 *    The game is the 4 players World version's (MAME's simpsons). What the 2 players World one (simpsons2p) and the 2
 *    players Japan one (simpsons2pj) do otherwise is in the same C, where it asks a rule. With all of them off it is the
 *    4 players one; each version is some of them on (game_rules_of_version), and any others together are a game of one's own.
 *
 *    Some rules need data that only a version's ROM set has: its assets are by the game's own ones, in versions/SET
 *    (tools/extract_assets.py --version-of), or are the game's own.
 */
#ifndef GAME_RULES_H
#define GAME_RULES_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

struct game_rules
{
	/* ---- the 2 players World version's, which the Japan one has too ---- */
	bool choose_character;          /* two seats, and each player chooses a character: on a screen of its own as the game
	                                   starts, by its gauge as it joins later */
	bool later_fixes;               /* the small corrections of the later program: a blow that was not forgotten, scrolls
	                                   left from the scene before, a weaker shake of the screen */
	bool later_sound;               /* the later sound program's music and effects: some songs' instruments and volumes */
	/* ---- the 2 players Japan version's ---- */
	bool enemy_balance;             /* the enemies' strength: how long they wait between strikes, the robots' life, who comes in */
	bool boss_balance;              /* the bosses' strength: speeds, chances, reach, the hits that each form takes */
	bool open_bosses;               /* a boss can be hurt as it winds up an attack, and does not strike back for having been hurt */
	bool player_balance;            /* the players' moves: turning in a throw, the blows of a weapon, a team that hits only as it moves */
	bool knock_far;                 /* a fifth kind of blow, that sends an enemy far */
	bool score_by_enemy;            /* each enemy and boss gives points of its own, and the score is shown with two zeros more */
	bool vital_bonus;               /* the health left at a stage's end is points, each stage starts with it full, food heals past full */
	bool hidden_items;              /* what the stages hide: items, bombs, droppers, rocks with food */
	bool object_details;            /* small things of objects: a thrown animal falls into a pit, food jumps out to any side and lies longer */
	bool straight_hats;             /* a goon's thrown hat flies on and does not come back */
	bool no_wandering_zombie;       /* stage 3 has no wandering zombie */
	bool bonus_details;             /* the bonus rounds' timer, signs and time left are shown, and the first gets no health */
	bool longer_ending;             /* more characters at the end, Maggies that jump at the initials, and the game over after it */
	bool four_demos;                /* the attract mode plays its demos one after the other, four of them with two seats, and shows the
	                                   warning about its export */
};

extern struct game_rules game_rules;

/* A rule by its name, as the ports' options say it */
typedef struct
{
	const char *name;
	size_t at;                      /* in struct game_rules */
	int from;                       /* the first version that has it: 1 simpsons2p, 2 simpsons2pj */
} game_rule;

extern const game_rule game_rule_names[];
extern const size_t game_rule_count;

/* The rules of a version: 0 simpsons (none), 1 simpsons2p, 2 simpsons2pj */
void game_rules_of_version(int version);

/* Turns on the rules of a list, "choose_character,later_fixes", or turns off those with a '-' before; a version's name
   stands for all of its own. NULL, or the name that is no rule's */
const char *game_rules_set(const char *list);

/* A table of the game's data that a rule takes from a version's (src/table.c) */
typedef struct
{
	const char *table;
	size_t rule;
	size_t also;                    /* another rule that has to be on with it, or the same */
	int version;
} game_rule_table;

extern const game_rule_table game_rule_tables[];
extern const size_t game_rule_table_count;

/* The version whose data a table is from: 0, the game's own; 'known', whether some rule names the table */
int game_rules_version_of_table(const char *table, bool *known);

#ifdef __cplusplus
}
#endif

#endif
