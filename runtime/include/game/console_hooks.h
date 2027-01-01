/**
 *    Name:        console_hooks.h
 *    Description: the game's functions that the console version puts its own in place of
 *    Version:     0.1.0
 *    Created:     01-01-2027
 *    Modified:    01-01-2027
 *    Author:      Sebastian Toyos
 *
 *    license:BSD-3-Clause
 *    console/replaced.txt lists them, and tools/console_hooks.py writes their definitions in src/ as CONSOLE_ORIGINAL(name):
 *    in the console's build (SIMPSONS_CONSOLE) that is original_name, for the console's own to call, and in every other one it is the
 *    game's name.
 */
#ifndef GAME_CONSOLE_HOOKS_H
#define GAME_CONSOLE_HOOKS_H

#ifdef SIMPSONS_CONSOLE
#define CONSOLE_ORIGINAL(name) original_##name
#else
#define CONSOLE_ORIGINAL(name) name
#endif

#endif
