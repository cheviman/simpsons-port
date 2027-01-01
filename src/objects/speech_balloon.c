/**
 *    Name:        objects/speech_balloon.c
 *    Description: a speech balloon that follows its speaker
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    01-01-2027
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (Konami, 1991), decompiled into C by tools/decompile.py with the names of
 *    symbols.txt.
 */
#include "game.h"

/* A speech balloon: puts it above its speaker and goes along with it. */
void speech_balloon_start(struct object *object)
{
	object->flags = OBJECT_SHOWN;
	struct object *speaker = object->speech_balloon.speaker;
	object->x = speaker->x - 32;
	object->y = speaker->y - 2;
	object->z = speaker->z + 108;
	object->state++;
	object->x_speed = speaker->x_speed;
	object->y_speed = speaker->y_speed;
}

/* A speech balloon: moves with its speaker until its time runs out, then disappears. */
void speech_balloon_follow(struct object *object)
{
	struct object *speaker = object->speech_balloon.speaker;

	if (--object->speech_balloon.time != 0)
	{
		object->x_speed = speaker->x_speed;
		object->y_speed = speaker->y_speed;
		return;
	}
	object->flags = OBJECT_FREE;
}
