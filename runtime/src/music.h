/**
 *    Name:        music.h
 *    Description: the songs' Standard MIDI Files as the game's sound plays them (runtime/src/music.c)
 *    Version:     0.3.0
 *    Created:     06-11-2026
 *    Modified:    01-01-2027
 *    Author:      Sebastian Toyos
 *
 *    license:BSD-3-Clause
 */
#ifndef GAME_MUSIC_H
#define GAME_MUSIC_H

#include <stddef.h>
#include <stdint.h>

#define SONG_TRACKS   12        /* the synthesizer's 8 channels, the sampler's 4 */
#define MUSIC_NUMBERS 4         /* the most numbers a song has */

/* A song as the game's sound plays it: the notes and the commands of its tracks, and where in them each channel's track
   starts. Where a track goes on, by a jump or by a part of it, is a position in them too */
typedef struct
{
	uint8_t numbers[MUSIC_NUMBERS];         /* those the game asks for it by */
	uint8_t number_count;
	uint32_t size;
	uint8_t *data;
	uint16_t tracks[SONG_TRACKS];
} music_song;

typedef struct
{
	music_song *song;           /* one for each of music.txt's files, in its order */
	size_t count;
} music_songs;

/* What the songs' notes are written with, of the sound's data */
typedef struct
{
	const uint32_t *lengths;            /* how long a note of each length's code lasts, 768 a quarter */
	size_t length_count;
	const int32_t *transpositions;      /* each sampled instrument's, in bytes of the pitches' table */
	size_t transposition_count;
} music_tables;

/* The songs of the MIDI files that 'folder'/music.txt lists: NULL, or what failed. music_forget lets go of them */
const char *music_read(const char *folder, const music_tables *tables, music_songs *songs);
void music_forget(music_songs *songs);

/* A song as the original's sound program has it, for the same: where each of its tracks starts there, in the 32 KB that the program always sees
   ('fixed') or in the 16 KB of the song's bank, from 8000 on. NULL, or what failed; the song's numbers are the caller's to put */
const char *music_from_program(const uint8_t *fixed, const uint8_t *bank, const uint16_t starts[SONG_TRACKS], const music_tables *tables,
	music_song *song);

#endif
