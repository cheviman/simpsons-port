/**
 *    Name:        game_sound.h
 *    Description: the game's sound: the sounds the game asks for, and the samples of each frame (runtime/src/game_sound.c)
 *    Version:     0.3.0
 *    Created:     29-12-2026
 *    Modified:    01-01-2027
 *    Author:      Sebastian Toyos
 *
 *    license:BSD-3-Clause
 */
#ifndef GAME_SOUND_H
#define GAME_SOUND_H

#include <stddef.h>
#include <stdint.h>

/* The sound at 'rate' stereo samples a second, silent, from the first frame on */
void game_sound_reset(uint32_t rate);

/* A sound by its number, in the high byte, and its argument, in the low one (game/native_sound.h: native_sound_play) */
void play_sound(uint32_t sound);

/* The sound from where it was up to the end of a frame: its samples (left, right interleaved), good until the next call */
const int16_t *game_sound_until(uint64_t frame, size_t *count);

#endif
