/**
 *    Name:        native_sound.h
 *    Description: the game's sound: its songs and its effects, and the voices that play them
 *    Version:     0.2.0
 *    Created:     29-12-2026
 *    Modified:    01-01-2027
 *    Author:      Sebastian Toyos
 *
 *    license:BSD-3-Clause
 *    The songs and the effects are src/sound, their data from the assets; what they tell their voices goes to a synthesizer
 *    and a sampler (sound/layer.h). docs/native_sound.md says how it is made. It works on integers alone, and makes its output
 *    at the rate it is asked for.
 *    It moves when its samples are taken (native_sound_render).
 */
#ifndef GAME_NATIVE_SOUND_H
#define GAME_NATIVE_SOUND_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* The sound's data, those of 'folder'/sound_data (instruments, tables and songs), and the samples of the assets that the game has loaded
   (game/assets.h). 'later', if it is not NULL, is the folder of a later version: what only it has is there too, and if it is 'chosen'
   all of it is in the place of the other's. NULL, or what is wrong */
const char *native_sound_load(const char *folder, const char *later, bool later_chosen);

/* The sound at its start, silent, its output at 'rate' stereo samples a second (8000 to 96000) */
void native_sound_reset(uint32_t rate);
uint32_t native_sound_rate(void);

/* Plays a sound by its number (src/sound/main.c: ask_sound): 00 everything stops, 01-3C the synthesizer's effects, 3F the
   sampled effect its argument picks, 40-7E the sampled effects, 7F one that goes on where its argument says, 80-AF the songs,
   C0-EF the same after the one that plays has faded, FD the music fades out. With the others an argument asks for as many
   sounds more, the ones after it */
void native_sound_play(uint8_t sound, uint8_t argument);

/* Whether a song plays (one that has faded out or come to its end does not) */
bool native_sound_song_playing(void);

/* The synthesizer's voices each at the side its instrument asks for, as the game's sound program sets them and the cabinet, which
   has one output of the synthesizer wired to both speakers, does not play them: a port's option, off at the start and kept by a reset */
void native_sound_set_wide(bool wide);

/* The next 'count' stereo samples (left, right) */
void native_sound_render(int16_t *output, size_t count);

#ifdef __cplusplus
}
#endif

#endif
