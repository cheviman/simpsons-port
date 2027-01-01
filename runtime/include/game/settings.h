/**
 *    Name:        settings.h
 *    Description: what the game keeps from one day to the next: its settings, which its options change, and its high scores
 *    Version:     0.1.0
 *    Created:     01-01-2027
 *    Modified:    01-01-2027
 *    Author:      Sebastian Toyos
 *
 *    license:BSD-3-Clause
 *    The game and its options read and write both where they are. A port that keeps them writes them as a text
 *    (settings_to_text) and puts them back after the game's reset (settings_from_text); one that does not plays with the
 *    factory's every time. The assets' settings.txt, which the factory's settings are read from, is such a text.
 *
 *    The text: a line for each, its name and its value ("lives_per_credit 2", "difficulty normal", "stereo on"); a line
 *    "high_score INITIALS SCORE CHARACTER" for each high score, the best first; '#' starts a comment.
 */
#ifndef GAME_SETTINGS_H
#define GAME_SETTINGS_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* What credits cost: so many coins give so many credits */
struct coinage
{
	uint8_t coins;                      /* 1 to 9 */
	uint8_t credits;                    /* 1 to 9 */
};

struct settings
{
	struct coinage coinage[2];          /* of each coin slot; the game of four seats goes by the first one alone */
	uint8_t first_credit_extra_coins;   /* the coins a player's first credit takes beyond the others: 0 to 5 */
	uint8_t separate_coin_slots;        /* each player has a coin slot and credits of its own; off, they share the credits */
	uint8_t lives_per_credit;           /* 1 to 7 */
	uint8_t difficulty;                 /* 0 easy, 1 normal, 2 difficult, 3 very difficult */
	uint8_t attract_sound;              /* the attract mode sounds */
	uint8_t flip_screen;                /* the screen is upside down */
	uint8_t stereo;                     /* the sound output, which is monaural otherwise */
};

extern struct settings game_settings;

#define HIGH_SCORES 10

struct high_score_record
{
	uint8_t initials[3];                /* the three letters, as characters of the sprite font: 64 (a blank) to 98, A is 65 */
	uint16_t score;                     /* up to 9999 */
	uint8_t icon;                       /* 0 to 3, the player who set it: Marge, Homer, Bart, Lisa */
};

/* The high scores, the best first */
extern struct high_score_record game_high_scores[HIGH_SCORES];

/* The settings as the game leaves the factory: the assets' (game/assets.h) */
void settings_to_factory(void);

/* Takes what the text says, over what 'settings' and 'high_scores' have (NULL: its high scores are passed over). Each line by
   itself: one that is wrong changes nothing. NULL, or what the first wrong one is; with 'all' it is wrong too that a setting is
   not in the text. The text is taken apart */
const char *settings_from_text(char *text, struct settings *settings, struct high_score_record *high_scores, bool all);

/* The game's settings and high scores as a text: its length; 0, it does not fit in 'size' */
size_t settings_to_text(char *text, size_t size);

/* The most such a text takes */
#define SETTINGS_TEXT_SIZE 2048

#ifdef __cplusplus
}
#endif

#endif
