/**
 *    Name:        generic_joystick.h
 *    Description: the USB joysticks SDL has no game controller mapping for (DragonRise's "Generic USB Joystick", the
 *                 boards of home made arcade sticks), made game controllers with a common layout
 *    Version:     0.1.0
 *    Created:     30-12-2026
 *    Modified:    30-12-2026
 *    Author:      Sebastian Toyos, from andresadmim's report and layout (tmnt-port's pull request 38)
 *
 *    license:BSD-3-Clause
 *    tmnt-port's ports/sdl/generic_joystick.h, over SDL 2: when this port moves to SDL 3 that one takes its place. The
 *    game reads its players' controls as SDL's game controllers, and a joystick without a mapping is none: the game
 *    never saw it. Here it is given one (SDL_GameControllerAddMapping) and told as a game controller plugged in, which
 *    SDL 2 does not do itself for a joystick already there: the menus, the pause, CONTROLS and the game take it as any
 *    other, with nothing of theirs changed.
 *    - The layout: buttons 0 to 3 are A, B, X, Y; 4 and 5 the shoulders; 6 and 7 the triggers; 8 Back; 9 Start; 10
 *      and 11 the sticks' clicks; hat 0 the pad; axes 0 and 1 the left stick. A guess, as these boards do not say
 *      what each button is: CONTROLS binds them otherwise, and a line in gamecontrollerdb.txt goes over it (the
 *      joystick has a mapping then, and is not looked at here).
 *    - At its first button pressed, not as it is plugged in: some keyboards, mice and other devices show a joystick
 *      nobody plays with, which would take player 1 from the game controller plugged in after it.
 *    - Not a wheel or a throttle, whose axes rest away from their middle, nor a device with fewer than two buttons or
 *      without a hat or two axes.
 *    Nothing on the Switch and on the handhelds of SIMPSONS_HANDHELD_KEYS: their controls are the device's own (and
 *    the Anbernic's SDL, 2.0.12, is linked by the names in its sdl2_stub.c alone).
 */
#ifndef GENERIC_JOYSTICK_H
#define GENERIC_JOYSTICK_H

#include <SDL.h>

#if !defined(__SWITCH__) && !defined(SIMPSONS_HANDHELD_KEYS)
#include <stdbool.h>
#include <stdio.h>

#define GENERIC_JOYSTICKS     8     /* watched at once */
#define GENERIC_MAPPING_SIZE  512

static struct
{
	SDL_Joystick *joystick;    /* open while it is plugged in: SDL tells the buttons of the open ones alone */
	bool mapped;               /* a game controller already */
} generic_joysticks[GENERIC_JOYSTICKS];

/* A joystick without a mapping plugged in ('index' its place in SDL's list): watched, if it may be a player's */
static void generic_joystick_added(int index)
{
	const SDL_JoystickType type = SDL_JoystickGetDeviceType(index);

	if (SDL_IsGameController(index) || type == SDL_JOYSTICK_TYPE_WHEEL || type == SDL_JOYSTICK_TYPE_THROTTLE)
		return;
	for (int slot = 0; slot < GENERIC_JOYSTICKS; slot++)
		if (!generic_joysticks[slot].joystick)
		{
			SDL_Joystick *joystick = SDL_JoystickOpen(index);

			if (joystick && (SDL_JoystickNumButtons(joystick) < 2
				|| (SDL_JoystickNumHats(joystick) < 1 && SDL_JoystickNumAxes(joystick) < 2)))
			{
				SDL_JoystickClose(joystick);
				return;
			}
			generic_joysticks[slot].joystick = joystick;
			generic_joysticks[slot].mapped = false;
			return;
		}
}

/* The joystick's mapping, SDL's line for it: the layout above, of the buttons, hat and axes it has */
static void generic_joystick_map(SDL_Joystick *joystick)
{
	static const char *const buttons[] = { "a", "b", "x", "y", "leftshoulder", "rightshoulder", "lefttrigger",
		"righttrigger", "back", "start", "leftstick", "rightstick" };
	char mapping[GENERIC_MAPPING_SIZE], guid[33], name[64];
	const char *own_name = SDL_JoystickName(joystick);
	size_t length;

	SDL_strlcpy(name, own_name && own_name[0] ? own_name : "Generic joystick", sizeof(name));
	for (char *at = name; *at; at++)
		if (*at == ',')
			*at = ' ';    /* (the line's own separator) */
	SDL_JoystickGetGUIDString(SDL_JoystickGetGUID(joystick), guid, sizeof(guid));
	SDL_snprintf(mapping, sizeof(mapping), "%s,%s,", guid, name);
	for (int button = 0; button < (int)SDL_arraysize(buttons) && button < SDL_JoystickNumButtons(joystick); button++)
	{
		length = SDL_strlen(mapping);
		SDL_snprintf(mapping + length, sizeof(mapping) - length, "%s:b%d,", buttons[button], button);
	}
	if (SDL_JoystickNumHats(joystick) > 0)
		SDL_strlcat(mapping, "dpup:h0.1,dpright:h0.2,dpdown:h0.4,dpleft:h0.8,", sizeof(mapping));
	if (SDL_JoystickNumAxes(joystick) > 1)
		SDL_strlcat(mapping, "leftx:a0,lefty:a1,", sizeof(mapping));
	if (SDL_GameControllerAddMapping(mapping) < 0)
		fprintf(stderr, "Generic joystick: SDL takes no mapping: %s\n", SDL_GetError());
	else    /* (the line a player corrects in gamecontrollerdb.txt) */
		fprintf(stderr, "Generic joystick: %splatform:%s,\n", mapping, SDL_GetPlatform());
}

/* The joystick told as a game controller plugged in, as SDL tells one that has its mapping from the start */
static void generic_joystick_tell(SDL_JoystickID which)
{
	for (int index = 0; index < SDL_NumJoysticks(); index++)
		if (SDL_JoystickGetDeviceInstanceID(index) == which && SDL_IsGameController(index))
		{
			SDL_Event event;

			SDL_zero(event);
			event.type = SDL_CONTROLLERDEVICEADDED;
			event.cdevice.which = index;
			SDL_PushEvent(&event);
			return;
		}
}

/* Every event of the window's, before the game looks at it */
static void generic_joystick_event(const SDL_Event *event)
{
	if (event->type == SDL_JOYDEVICEADDED)
		generic_joystick_added(event->jdevice.which);
	else if (event->type == SDL_JOYDEVICEREMOVED || event->type == SDL_JOYBUTTONDOWN)
	{
		const bool removed = event->type == SDL_JOYDEVICEREMOVED;
		const SDL_JoystickID which = removed ? event->jdevice.which : event->jbutton.which;

		for (int slot = 0; slot < GENERIC_JOYSTICKS; slot++)
		{
			SDL_Joystick *joystick = generic_joysticks[slot].joystick;

			if (!joystick || SDL_JoystickInstanceID(joystick) != which)
				continue;
			if (removed)
			{
				SDL_JoystickClose(joystick);
				generic_joysticks[slot].joystick = NULL;
			}
			else if (!generic_joysticks[slot].mapped)
			{
				char *known = SDL_GameControllerMappingForGUID(SDL_JoystickGetGUID(joystick));

				generic_joysticks[slot].mapped = true;
				if (!known)    /* (one of its kind may have brought the mapping) */
					generic_joystick_map(joystick);
				SDL_free(known);
				generic_joystick_tell(which);
			}
		}
	}
}
#else
#define generic_joystick_event(event) ((void)0)
#endif

#endif
