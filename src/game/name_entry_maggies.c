/**
 *    Name:        game/name_entry_maggies.c
 *    Description: the Maggies of the name entry, who jump as a letter is chosen
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    01-01-2027
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (Konami, 1991), decompiled into C by tools/decompile.py with the names of
 *    symbols.txt.
 */
#include "game.h"

/* One of them: walks until a letter is chosen; then it stops and jumps, all with one sound, stands for 64 frames and walks on. */
static void name_entry_maggie_run(struct object *maggie)
{
	switch (maggie->type)
	{
	case MAGGIE_WALKS:
		if (!game.name_entry_maggies.letter_chosen)
			return;
		maggie->kind = KIND_MAGGIE;
		maggie->animation = ANIMATION_RESTART | 8;
		maggie->x_speed = 0;
		break;
	case MAGGIE_STOPS:
		if (!(maggie->animation_flags & ANIMATION_ENDED))
			return;
		if (!game.name_entry_maggies.heard)
			queue_sound(SOUND_MAGGIE_JUMPS);
		game.name_entry_maggies.heard = 1;
		maggie->animation = ANIMATION_RESTART | 9;
		break;
	case MAGGIE_JUMPS:
		if (!(maggie->animation_flags & ANIMATION_ENDED))
			return;
		game.name_entry_maggies.heard = 0;
		maggie->animation = ANIMATION_RESTART | 7;
		maggie->action = 64;
		break;
	case MAGGIE_STANDS:
		if (--maggie->action != 0)
			return;
		maggie->animation = ANIMATION_RESTART | 1;
		maggie->x_speed = PIXELS(1);
		maggie->type = MAGGIE_WALKS;
		return;
	}
	maggie->type++;
}

/* Runs the seven of them, each coming in again at the left once it is past the right. */
void name_entry_run_maggies(void)
{
	for (uint8_t number = 0; number < 7; number++)
	{
		struct object *maggie = &game.objects[8 + number];

		if (maggie->x >= 384)
			maggie->x = 48;
		name_entry_maggie_run(maggie);
	}
	game.name_entry_maggies.letter_chosen = 0;
}
