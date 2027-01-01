/**
 *    Name:        data_names.h
 *    Description: the numbers of what the game's data name: an object, a variable of the game's, a field of an object's
 *    Version:     0.1.0
 *    Created:     31-12-2026
 *    Modified:    31-12-2026
 *    Author:      Sebastian Toyos
 *
 *    license:BSD-3-Clause
 *    A story's script says which variable an operation reads or sets, a page of the test mode which cursor it has, a profile's
 *    text which count types it. The files have its name, and the loader (runtime/src/data_lists.c) gives the game the number that is
 *    here. tools/data_names.py has the same names for the extractor.
 */
#ifndef GAME_DATA_NAMES_H
#define GAME_DATA_NAMES_H

/* A record's object: its number in game.objects, or the one the caller gives */
#define GAME_OBJECTS   33
#define CALLERS_OBJECT 0xFFFF

enum data_name
{
	NAME_NONE,

	/* those that lead to an object */
	NAME_STAGE_KEPT_OBJECT,
	NAME_STAGE_KEPT_OBJECT_2,
	NAME_POLICE_CAR_PART_1,

	/* bytes */
	NAME_PLAYERS_ALL_IDLE,
	NAME_STAGE_8_DOOR_ORDER,
	NAME_BOSS_BEATEN,
	NAME_STAGE_CUE,
	NAME_STAGE_CUE_TIMER,
	NAME_PROFILE_TYPED,
	NAME_PROFILE_ALIAS_TYPED,
	NAME_TEST_MENU_CURSOR,
	NAME_TEST_OPTIONS_CURSOR,
	NAME_TEST_CHECK_CURSOR,
	NAME_TEST_CURSOR,
	NAME_TEST_MUSIC_NUMBER,
	NAME_TEST_SOUND_NUMBER,
	DATA_NAMES
};

/* A field of an object's: the object's number, one more, in the high byte, and which field in the low one */
#define NAME_OF_FIELD(object, field) ((((object) + 1u) << 8) | (field))

enum data_field_name
{
	FIELD_FLAGS,
	FIELD_ANIMATION,
	FIELD_ATTRIBUTES,
	FIELD_Y,
	FIELD_Y_SPEED,
	FIELD_Z,
	FIELD_CHILD_1,
	FIELD_CHILD_2,
	DATA_FIELD_NAMES
};

#endif
