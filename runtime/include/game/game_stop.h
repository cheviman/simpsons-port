/**
 *    Name:        game_stop.h
 *    Description: what stops the game where it cannot go on: what happened, a number that says where, and the frame
 *    Version:     0.1.0
 *    Created:     30-12-2026
 *    Modified:    30-12-2026
 *    Author:      Sebastian Toyos
 *
 *    license:BSD-3-Clause
 */
#ifndef GAME_GAME_STOP_H
#define GAME_GAME_STOP_H

#include <stdint.h>

/* Functions that stop the game: the C compiler knows they do not come back */
#if defined(_MSC_VER)
#define GAME_NORETURN __declspec(noreturn)
#else
#define GAME_NORETURN _Noreturn
#endif

#ifdef __cplusplus
extern "C" {
#endif

/* (runtime/src/game_program.c) */
GAME_NORETURN void game_stop(const char *what, uint32_t value);

#ifdef __cplusplus
}
#endif

#endif
