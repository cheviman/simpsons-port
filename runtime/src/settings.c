/**
 *    Name:        settings.c
 *    Description: the game's settings and high scores, and the text they are kept as (game/settings.h)
 *    Version:     0.1.0
 *    Created:     01-01-2027
 *    Modified:    01-01-2027
 *    Author:      Sebastian Toyos
 *
 *    license:BSD-3-Clause
 */
#include "game/settings.h"

#include "game/assets.h"

#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MOST_WORDS    4
#define HIGHEST_SCORE 9999
#define FIRST_LETTER  '@'
#define LAST_LETTER   'b'

struct settings game_settings;
struct high_score_record game_high_scores[HIGH_SCORES];

/* A setting: its name in the text, where it is, and the numbers it can be, or their words, the first one's being 0 */
static const struct setting
{
	const char *name;
	size_t at;
	int least, most;
	const char *words[MOST_WORDS];
} SETTINGS[] =
{
	{ "coins", offsetof(struct settings, coinage[0].coins), 1, 9, { NULL } },
	{ "credits", offsetof(struct settings, coinage[0].credits), 1, 9, { NULL } },
	{ "second_slot_coins", offsetof(struct settings, coinage[1].coins), 1, 9, { NULL } },
	{ "second_slot_credits", offsetof(struct settings, coinage[1].credits), 1, 9, { NULL } },
	{ "first_credit_extra_coins", offsetof(struct settings, first_credit_extra_coins), 0, 5, { NULL } },
	{ "separate_coin_slots", offsetof(struct settings, separate_coin_slots), 0, 1, { "off", "on" } },
	{ "lives_per_credit", offsetof(struct settings, lives_per_credit), 1, 7, { NULL } },
	{ "difficulty", offsetof(struct settings, difficulty), 0, 3, { "easy", "normal", "difficult", "very_difficult" } },
	{ "attract_sound", offsetof(struct settings, attract_sound), 0, 1, { "off", "on" } },
	{ "flip_screen", offsetof(struct settings, flip_screen), 0, 1, { "off", "on" } },
	{ "stereo", offsetof(struct settings, stereo), 0, 1, { "off", "on" } },
};

#define SETTINGS_COUNT (sizeof(SETTINGS) / sizeof(SETTINGS[0]))

static const char *const CHARACTERS[] = { "marge", "homer", "bart", "lisa" };

#define CHARACTERS_COUNT ((int)(sizeof(CHARACTERS) / sizeof(CHARACTERS[0])))

void settings_to_factory(void)
{
	game_settings = *game_assets_factory_settings();
}

/* ---- from a text ---- */

/* The first thing wrong is the one told */
static void wrong(char problem[160], const char *what, const char *name)
{
	if (!problem[0])
		snprintf(problem, 160, what, name);
}

/* The number 'word' is, from 'least' to 'most'; -1, it is none */
static int number_of(const char *word, int least, int most)
{
	char *end;
	const long number = strtol(word, &end, 10);

	return end != word && !*end && number >= least && number <= most ? (int)number : -1;
}

/* Which of the words it is; -1, none */
static int word_of(const char *word, const char *const *words, int count)
{
	for (int index = 0; index < count; index++)
		if (words[index] && !strcmp(words[index], word))
			return index;
	return -1;
}

static bool read_high_score(struct high_score_record *record, const char *initials, const char *score, const char *character)
{
	const int points = score ? number_of(score, 0, HIGHEST_SCORE) : -1;
	const int icon = character ? word_of(character, CHARACTERS, CHARACTERS_COUNT) : -1;

	if (!initials || strlen(initials) != sizeof(record->initials) || points < 0 || icon < 0)
		return false;
	for (size_t letter = 0; letter < sizeof(record->initials); letter++)
		if (initials[letter] < FIRST_LETTER || initials[letter] > LAST_LETTER)
			return false;
	memcpy(record->initials, initials, sizeof(record->initials));
	record->score = (uint16_t)points;
	record->icon = (uint8_t)icon;
	return true;
}

/* The next word of a line, or NULL */
static char *next_word(char **at)
{
	char *word = *at + strspn(*at, " \t\r"), *end = word + strcspn(word, " \t\r");

	*at = *end ? end + 1 : end;
	*end = 0;
	return *word ? word : NULL;
}

const char *settings_from_text(char *text, struct settings *settings, struct high_score_record *high_scores, bool all)
{
	static char problem[160];
	bool given[SETTINGS_COUNT] = { false };
	int place = 0;

	problem[0] = 0;
	while (*text)
	{
		char *line = text, *name, *value;
		size_t which = 0;

		text += strcspn(text, "\n");
		if (*text)
			*text++ = 0;
		line[strcspn(line, "#")] = 0;
		if (!(name = next_word(&line)))
			continue;
		value = next_word(&line);
		if (!strcmp(name, "high_score"))
		{
			const char *score = next_word(&line), *character = next_word(&line);

			if (high_scores && place < HIGH_SCORES && read_high_score(&high_scores[place], value, score, character))
				place++;
			else if (high_scores)
				wrong(problem, "%s: one that is no high score", name);
			continue;
		}
		while (which < SETTINGS_COUNT && strcmp(SETTINGS[which].name, name))
			which++;
		if (which == SETTINGS_COUNT)
			wrong(problem, "%s: no setting has that name", name);
		else
		{
			const struct setting *setting = &SETTINGS[which];
			const int number = !value ? -1 : setting->words[0] ? word_of(value, setting->words, MOST_WORDS)
				: number_of(value, setting->least, setting->most);

			if (number < 0)
				wrong(problem, "%s: it cannot be that", name);
			else
			{
				((uint8_t *)settings)[setting->at] = (uint8_t)number;
				given[which] = true;
			}
		}
	}
	for (size_t which = 0; all && which < SETTINGS_COUNT; which++)
		if (!given[which])
			wrong(problem, "%s: it is not there", SETTINGS[which].name);
	return problem[0] ? problem : NULL;
}

/* ---- to a text ---- */

static size_t add(char *text, size_t size, size_t length, const char *format, ...)
{
	va_list arguments;
	int more;

	if (length >= size)
		return size;
	va_start(arguments, format);
	more = vsnprintf(text + length, size - length, format, arguments);
	va_end(arguments);
	return more < 0 || (size_t)more >= size - length ? size : length + (size_t)more;
}

size_t settings_to_text(char *text, size_t size)
{
	size_t length = add(text, size, 0, "# The Simpsons: the settings, which the game's options change, and the high scores, the best first\n");

	for (size_t which = 0; which < SETTINGS_COUNT; which++)
	{
		const struct setting *setting = &SETTINGS[which];
		const uint8_t value = ((const uint8_t *)&game_settings)[setting->at];

		if (setting->words[0])
			length = add(text, size, length, "%s %s\n", setting->name, setting->words[value]);
		else
			length = add(text, size, length, "%s %d\n", setting->name, value);
	}
	for (int place = 0; place < HIGH_SCORES; place++)
	{
		const struct high_score_record *record = &game_high_scores[place];

		length = add(text, size, length, "high_score %.3s %u %s\n", (const char *)record->initials, (unsigned)record->score,
			CHARACTERS[record->icon]);
	}
	return length < size ? length : 0;
}
