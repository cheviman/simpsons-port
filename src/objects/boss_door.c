/**
 *    Name:        objects/boss_door.c
 *    Description: the door stage 3's boss comes out of
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    01-01-2027
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (Konami, 1991), decompiled into C by tools/decompile.py with the names of
 *    symbols.txt.
 */
#include "game.h"

/* The door stage 3's boss comes out of in the cemetery: runs its state (set up, closed, open). */
void boss_door(struct object *object)
{
	switch (object->state)
	{
	case BOSS_DOOR_SET_UP:
		boss_door_set_up(object);
		return;
	case BOSS_DOOR_CLOSED:
		boss_door_closed(object);
		return;
	case BOSS_DOOR_OPEN:
		boss_door_open(object);
		return;
	}
	unreachable();
}

/* The same door at the start of stage 8: runs its state and goes once the camera's x reaches 800. */
void boss_door_stage_8(struct object *object)
{
	switch (object->state)
	{
	case BOSS_DOOR_STAGE_8_SET_UP:
		boss_door_stage_8_set_up(object);
		break;
	case BOSS_DOOR_CLOSED:
		boss_door_closed(object);
		break;
	case BOSS_DOOR_OPEN:
		boss_door_open(object);
		break;
	}
	int16_t camera_x = game.camera_x;
	if (camera_x >= 800)
		object->flags = OBJECT_FREE;
}

/* Puts the door's other half in front of it, both of them closed. */
static void boss_door_close(struct object *object, struct object *other_half)
{
	object->z = -32;
	other_half->z = 32;
	object->kind = KIND_BOSS_DOORS_AND_RUBBLE;
	other_half->kind = KIND_BOSS_DOORS_AND_RUBBLE;
	object->animation = ANIMATION_RESTART | 5;
}

/* Keeps itself as the stage's kept object and puts in the door's other half in front of it, both closed. */
void boss_door_set_up(struct object *object)
{
	game.stage_kept_object = object;
	struct object *other_half;
	if (take_free_object(&other_half, 1))
	{
		other_half->type = -12;
		object->boss_door.other_half = other_half;
		object->flags = OBJECT_SHOWN;
		object->x = 736 - game.camera_x;
		other_half->x = 744 - game.camera_x;
		object->y = 264 + game.camera_y;
		other_half->y = 200 + game.camera_y;
		boss_door_close(object, other_half);
		object->attributes = OBJECT_FACES_LEFT | OBJECT_PRIORITY_2;
		other_half->attributes = OBJECT_FACES_LEFT | OBJECT_PRIORITY_2;
		object->state++;
	}
}

/* Closed: once its open field is set, the door plays its opening animation and shows its other half. */
void boss_door_closed(struct object *object)
{
	if (object->boss_door.open)
	{
		object->animation = ANIMATION_RESTART | 6;
		struct object *half = object->boss_door.other_half;
		half->flags = OBJECT_SHOWN;
		half->animation = ANIMATION_RESTART | 7;
		object->state++;
	}
}

/* Open: once its open field is clear, the door closes and hides its other half. */
void boss_door_open(struct object *object)
{
	if (!object->boss_door.open)
	{
		object->animation = ANIMATION_RESTART | 5;
		object->boss_door.other_half->flags = OBJECT_HIDDEN;
		object->state--;
	}
}

/* Stage 8's door: keeps itself as the stage's kept object and puts in its other half, among what the
   others put in, both closed. */
void boss_door_stage_8_set_up(struct object *object)
{
	game.stage_kept_object = object;
	struct object *other_half;
	if (take_free_object(&other_half, 2))
	{
		object->boss_door.other_half = other_half;
		object->flags = OBJECT_SHOWN;
		object->x = 816 - game.camera_x;
		other_half->x = 808 - game.camera_x;
		object->y = 208 + game.camera_y;
		other_half->y = 144 + game.camera_y;
		boss_door_close(object, other_half);
		object->attributes = OBJECT_PRIORITY_2;
		other_half->attributes = OBJECT_PRIORITY_2;
		object->state++;
	}
}
