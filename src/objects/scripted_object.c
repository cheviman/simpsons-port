/**
 *    Name:        objects/scripted_object.c
 *    Description: the object that runs a script of commands
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    01-01-2027
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (Konami, 1991), decompiled into C by tools/decompile.py with the names of
 *    symbols.txt.
 */
#include "game.h"

/* Takes a scripted object's speeds and accelerations away. */
static void scripted_object_stand(struct object *object)
{
	object->x_speed = 0;
	object->y_speed = 0;
	object->z_speed = 0;
	object->scripted_object.acceleration_x = 0;
	object->scripted_object.acceleration_y = 0;
	object->scripted_object.acceleration_z = 0;
}

/* Runs a scripted object: moves it, then runs its script's commands until one waits */
void scripted_object(struct object *object)
{
	int16_t object_x = object->x;

	if (!X_BETWEEN(object_x, PAST_LEFT(64), PAST_RIGHT(33)) || object_x < PAST_LEFT(32))
	{
		object->flags = OBJECT_FREE;
		return;
	}
	if (object->kind == KIND_MARGE)
	{
		object->scripted_object.script = scripted_object_scripts[object->parameter & 0x7F];
		object->flags = OBJECT_SHOWN;
		object->scripted_object.landing_floor = -1;
		scripted_object_run_script(object);
		return;
	}
	object->x_speed += object->scripted_object.acceleration_x;
	object->y_speed += object->scripted_object.acceleration_y;
	object->z_speed += object->scripted_object.acceleration_z;
	uint8_t zoom_flags = object->scripted_object.zoom_flags;
	if (zoom_flags != 0)
	{
		object->flags |= zoom_flags;
		object->zoom_x += object->scripted_object.zoom_step;
		object->zoom_y = object->zoom_x;
	}
	uint8_t cell = floor_ahead(object);
	int8_t floor_height = 0;
	if (!(cell & 0x80))
		floor_height = FLOOR_HEIGHT(cell);
	object->floor_z = floor_height;
	int16_t wait_x = object->scripted_object.wait_x;
	if (wait_x != 0)
	{
		if (wait_x < object_x)
			return;
		object->scripted_object.wait_x = 0;
		scripted_object_run_script(object);
		return;
	}
	int8_t landing_floor = object->scripted_object.landing_floor;
	if (landing_floor < 0)
	{
		if (--object->scripted_object.wait == 0)
			scripted_object_run_script(object);
		return;
	}
	if (object->z_speed > 0)
		return;
	int16_t landing_z = landing_floor;
	if (landing_z < object->z)
		return;
	object->z = landing_z;
	object->scripted_object.landing_floor = -1;
	scripted_object_stand(object);
	scripted_object_run_script(object);
}

/* Runs a command of a scripted object's script by its number; the script is past it, at what it takes. Each
   command runs the next one, until one waits. */
static void scripted_object_do_command(struct object *object, const uint8_t *script, uint8_t command)
{
	switch (command)
	{
	case SCRIPTED_OBJECT_SET_ATTRIBUTES:
		scripted_object_set_attributes(object, script);
		return;
	case SCRIPTED_OBJECT_WAIT:
		scripted_object_wait(object, script);
		return;
	case SCRIPTED_OBJECT_END:
		scripted_object_end(object);
		return;
	case SCRIPTED_OBJECT_SET_KIND:
		scripted_object_set_kind(object, script);
		return;
	case SCRIPTED_OBJECT_SET_ANIMATION:
		scripted_object_set_animation(object, script);
		return;
	case SCRIPTED_OBJECT_SET_PLACE:
		scripted_object_set_place(object, script);
		return;
	case SCRIPTED_OBJECT_SET_SPEEDS:
		scripted_object_set_speeds(object, script);
		return;
	case SCRIPTED_OBJECT_SET_ACCELERATIONS:
		scripted_object_set_accelerations(object, script);
		return;
	case SCRIPTED_OBJECT_TOGGLE_AIRBORNE:
		scripted_object_toggle_airborne(object, script);
		return;
	case SCRIPTED_OBJECT_SET_SHADOW:
		scripted_object_set_shadow(object, script);
		return;
	case SCRIPTED_OBJECT_WAIT_LANDING:
		scripted_object_wait_landing(object, script);
		return;
	case SCRIPTED_OBJECT_PLAY_SOUND:
		scripted_object_play_sound(object, script);
		return;
	case SCRIPTED_OBJECT_SET_ZOOM:
		scripted_object_set_zoom(object, script);
		return;
	case SCRIPTED_OBJECT_SET_ZOOM_STEP:
		scripted_object_set_zoom_step(object, script);
		return;
	case SCRIPTED_OBJECT_STOP:
		scripted_object_stop(object, script);
		return;
	case SCRIPTED_OBJECT_WAIT_X:
		break;
	}
	scripted_object_wait_x(object, script);
}

/* Runs the object's script from where it was, command by command until one waits. */
void scripted_object_run_script(struct object *object)
{
	const uint8_t *script = object->scripted_object.script;
	uint8_t command = *script;

	script++;
	scripted_object_do_command(object, script, command);
}

/* Script command: sets the object's sprite attributes, then runs the next command. */
void scripted_object_set_attributes(struct object *object, const uint8_t *script)
{
	object->attributes = *script;
	uint8_t command = script[1];
	script += 2;
	scripted_object_do_command(object, script, command);
}

/* Script command: waits the given number of frames. */
void scripted_object_wait(struct object *object, const uint8_t *script_cursor)
{
	object->scripted_object.wait = *script_cursor;
	object->scripted_object.script = script_cursor + 1;
}

/* Script command: removes the object. */
void scripted_object_end(struct object *object)
{
	object->flags = OBJECT_FREE;
}

/* Script command: sets the object's kind and animation, then runs the next command. */
void scripted_object_set_kind(struct object *object, const uint8_t *script)
{
	object->kind = *script;
	object->animation = script[1];
	uint8_t command = script[2];
	script += 3;
	scripted_object_do_command(object, script, command);
}

/* Script command: sets the object's animation, then runs the next command. */
void scripted_object_set_animation(struct object *object, const uint8_t *script)
{
	object->animation = *script;
	uint8_t command = script[1];
	script += 2;
	scripted_object_do_command(object, script, command);
}

/* Script command: puts the object at a place, with y counted from the camera's, then runs the next
   command. */
void scripted_object_set_place(struct object *object, const uint8_t *script)
{
	object->x = data_word(script);
	object->y = data_word(script + 2) + game.camera_y;
	object->z = data_word(script + 4);
	uint8_t command = script[6];
	script += 7;
	scripted_object_do_command(object, script, command);
}

/* Script command: sets the object's three speeds, then runs the next command. */
void scripted_object_set_speeds(struct object *object, const uint8_t *script)
{
	object->x_speed = data_word(script);
	object->y_speed = data_word(script + 2);
	object->z_speed = data_word(script + 4);
	uint8_t command = script[6];
	script += 7;
	scripted_object_do_command(object, script, command);
}

/* Script command: sets what is added to the object's speeds each frame, then runs the next command. */
void scripted_object_set_accelerations(struct object *object, const uint8_t *script)
{
	object->scripted_object.acceleration_x = data_word(script);
	object->scripted_object.acceleration_y = data_word(script + 2);
	object->scripted_object.acceleration_z = data_word(script + 4);
	uint8_t command = script[6];
	script += 7;
	scripted_object_do_command(object, script, command);
}

/* Script command: flips the in-the-air flag of the object, then runs the next command. */
void scripted_object_toggle_airborne(struct object *object, const uint8_t *script)
{
	object->flags ^= OBJECT_IN_AIR;
	uint8_t command = *script;
	script++;
	scripted_object_do_command(object, script, command);
}

/* Script command: sets the shadow the object shows (shadow_player), then runs the next command. */
void scripted_object_set_shadow(struct object *object, const uint8_t *script)
{
	object->shadow_player = *script;
	uint8_t command = script[1];
	script += 2;
	scripted_object_do_command(object, script, command);
}

/* Script command: waits until the object falls to the given floor height. */
void scripted_object_wait_landing(struct object *object, const uint8_t *script_cursor)
{
	object->scripted_object.landing_floor = *script_cursor;
	object->scripted_object.script = script_cursor + 1;
}

/* Script command: queues a sound unless the object's parameter is negative, then runs the next command. */
void scripted_object_play_sound(struct object *object, const uint8_t *script)
{
	uint16_t sound = data_word(script);

	script += 2;
	if (!(object->parameter & 0x80))
		queue_sound(sound);
	uint8_t command = *script;
	script++;
	scripted_object_do_command(object, script, command);
}

/* Script command: sets the object's zoom from the script and turns its zoomed drawing, with its zoom
   step, on or off, then goes on with the next command. */
void scripted_object_set_zoom(struct object *object, const uint8_t *script)
{
	object->zoom_x = *script;
	script++;
	object->zoom_y = object->zoom_x;
	object->scripted_object.zoom_flags ^= 0x10;
	uint8_t command = *script;
	script++;
	scripted_object_do_command(object, script, command);
}

/* Script command: sets how much is added to the object's zoom each frame (a larger zoom draws it
   smaller), then goes on with the next command. */
void scripted_object_set_zoom_step(struct object *object, const uint8_t *script)
{
	object->scripted_object.zoom_step = *script;
	uint8_t command = script[1];
	script += 2;
	scripted_object_do_command(object, script, command);
}

/* Script command: stops the object, clearing its speeds and accelerations, then goes on with the next
   command. */
void scripted_object_stop(struct object *object, const uint8_t *script)
{
	scripted_object_stand(object);
	uint8_t command = *script;
	script++;
	scripted_object_do_command(object, script, command);
}

/* Script command: makes the script wait until the object's x reaches the place given. */
void scripted_object_wait_x(struct object *object, const uint8_t *script_cursor)
{
	object->scripted_object.wait_x = data_word(script_cursor);
	object->scripted_object.script = script_cursor + 2;
}
