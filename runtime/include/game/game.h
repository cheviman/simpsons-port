/**
 *    Name:        game.h
 *    Description: the game as the ports run it: its assets, its reset, its frames, its picture, its sound, its state
 *    Version:     0.2.0
 *    Created:     06-11-2026
 *    Modified:    30-12-2026
 *    Author:      Sebastian Toyos
 *
 *    license:BSD-3-Clause
 *    A port (ports/sdl2, the game's headless) loads the assets, resets the game, sets game_frame_done and runs it
 *    (game_run, which does not come back). Each time the game waits for its next frame the runtime draws the screen and
 *    takes the sprites, and calls game_frame_done: there the port closes the frame's sound (game_end_frame), sets the
 *    controls (game_controls, game/cabinet.h) and shows the picture; then the game goes on with the frame.
 */
#ifndef GAME_GAME_H
#define GAME_GAME_H

#include "game/cabinet.h"
#include "game/screen.h"
#include "game/settings.h"
#include "simpsons/script.h"

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* The sound's stereo samples a second */
#define GAME_AUDIO_RATE 48000u

/* The rules to play by, before game_load: a list as game_rules_set's (game/rules.h), over the ones of the version the
   assets are of. With none asked for they are that version's */
void game_choose_rules(const char *list);

/* Loads the assets in 'folder', or those of the player's ROM set (game/assets.h): 'folder' its simpsons.zip, the pack made from it, or NULL
   for the one already taken; and the game's data and the sound program's: NULL, or what failed */
const char *game_load(const char *folder);

/* Other rules for the game already loaded, before a game_reset: NULL, or what is wrong, with the rules and the data as they were */
const char *game_change_rules(const char *list);

/* Whether the Japanese version's rules can be chosen: its data are in what was loaded */
bool game_has_japan(void);

/* The game at its start: its memory and its screen empty, the factory's settings and high scores (a
   port that keeps them puts its own back after it: game/settings.h), its sound silent, its controls let go but for the
   test switch, which is on if 'service'. With 'draw', every frame is drawn (game_picture). NULL, or what failed */
const char *game_reset(bool service, bool draw);

/* Runs the game from there; it never comes back: game_frame_done ends the run */
void game_run(void);

/* What the port does when a frame is done: its controls, game_end_frame, its output. The frame's number is
   game_frame_number()'s, from 1 on */
extern void (*game_frame_done)(void);

/* For a check of the drawing: a frame has been drawn, and game_screen is still as it was drawn from */
extern void (*game_frame_drawn)(void);

/* Closes the frame's sound (the engine catches up with the frame's end): its samples (game_audio) */
void game_end_frame(void);

/* Whether the frames from the next one on are drawn: a port that falls behind shows one in two, or in three, and the
   ones it does not show cost no drawing */
void game_set_draw(bool draw);

/* The last frame drawn, when it is as wide as the arcade's (game/view.h has it with WIDE: view_picture) */
const struct picture *game_picture(void);

/* What a test's script puts in the game (simpsons/script.h) */
void game_set(enum simpsons_script_what what, unsigned player, unsigned value);

/* The last frame's sound, stereo (left, right interleaved): 'count' stereo samples, at game_audio_rate() a second */
const int16_t *game_audio(size_t *count);
uint32_t game_audio_rate(void);

/* A hash of the last frame's samples: the same on every computer */
uint64_t game_sound_samples_hash(void);

#ifdef __cplusplus
}
#endif

#endif
