/**
 *    Name:        play_record.h
 *    Description: a play's recording: digests of what it shows, what it sounds and how it stands, to tell whether a change of the C
 *                 changes the game
 *    Version:     0.1.0
 *    Created:     01-01-2027
 *    Modified:    01-01-2027
 *    Author:      Sebastian Toyos
 *
 *    license:BSD-3-Clause
 *    A recording is a line every PLAY_RECORD_FRAMES frames, "FRAME PICTURES STATES SOUNDS", each a digest of all the frames until
 *    then: the first line that is another is where the play went another way. tests/recordings/ has those of the plays of
 *    tests/controls/, and tools/check_plays.py makes them again and compares.
 */
#ifndef GAME_PLAY_RECORD_H
#define GAME_PLAY_RECORD_H

#include <stdint.h>
#include <stdio.h>

#define PLAY_RECORD_FRAMES 60u

/* One more frame is done: 'picture' and 'sound', the hashes of its picture and of its samples */
void play_record_frame(FILE *file, uint64_t frame, uint64_t picture, uint64_t sound);

/* How the game stands now, in a number: the same in every computer that plays the same (the LAN's check, the save states') */
uint64_t play_state_hash(void);

#endif
