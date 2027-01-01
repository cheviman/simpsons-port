/**
 *    Name:        sound.h
 *    Description: the sound's variables, tables, structures and functions
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    01-01-2027
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (Konami, 1991): its sound, decompiled into C by
 *    tools/decompile_sound.py with the names of sound_symbols.txt.
 */
#ifndef SIMPSONS_SOUND_H
#define SIMPSONS_SOUND_H

#include "sound/support.h"
#include "sound/layer.h"

#include <string.h>

/* the channels: the synthesizer's 8 and the sampler's 4 */
enum
{
	FM_0,
	FM_1,
	FM_2,
	FM_3,
	FM_4,
	FM_5,
	FM_6,
	FM_7,
	PCM_0,
	PCM_1,
	PCM_2,
	PCM_3,
	CHANNELS
};

#define FIRST_SONG     0x80u /* the songs' numbers start here */
#define SONGS          48u /* ... and are this many */
#define PASS_TIME      2002489u /* from one pass to the next, in nanoseconds: 499.4 a second */
#define FM_LOWEST_NOTE 13 /* the note fm_pitches begins at */
#define FM_PITCHES     71 /* ... and how many it has */

/* an instrument of the synthesizer: how its four operators join, then six bytes for each of them; load_patch puts it on
   a channel */
struct fm_patch
{
	uint8_t connection;          /* how the operators join (bits 0-2), how much M1 feeds itself (bits 3-5), and in
	                                bits 6-7 the sides it sounds on, which set_pan rewrites */
	uint8_t m1_detune_multiple;  /* M1's pitch: bits 0-3 the multiple of the note's frequency, bits 4-6 a small
	                                detune up or down */
	uint8_t m1_total_level;      /* how much is taken off M1, 0 to 127, 3/4 dB each; the channel keeps it and adds
	                                its own attenuation to it when M1 is heard */
	uint8_t m1_attack;           /* how M1 rises: the rate in bits 0-4, and in bits 6-7 how much faster its envelope
	                                runs on high notes */
	uint8_t m1_decay_1;          /* bits 0-4: how fast M1 falls from the top to its sustain level */
	uint8_t m1_decay_2;          /* how fast M1 goes on falling from the sustain level (bits 0-4), and in bits 6-7 a
	                                pitch shift of 0, 6, 7.8 or 9.5 semitones */
	uint8_t m1_release;          /* M1's sustain level (bits 4-7) and how fast it dies on key off (bits 0-3) */
	uint8_t c1_detune_multiple;  /* C1's pitch: bits 0-3 the multiple of the note's frequency, bits 4-6 a small
	                                detune up or down */
	uint8_t c1_total_level;      /* how much is taken off C1, 0 to 127, 3/4 dB each; the channel keeps it and adds
	                                its own attenuation to it when C1 is heard */
	uint8_t c1_attack;           /* how C1 rises: the rate in bits 0-4, and in bits 6-7 how much faster its envelope
	                                runs on high notes */
	uint8_t c1_decay_1;          /* bits 0-4: how fast C1 falls from the top to its sustain level */
	uint8_t c1_decay_2;          /* how fast C1 goes on falling from the sustain level (bits 0-4), and in bits 6-7 a
	                                pitch shift of 0, 6, 7.8 or 9.5 semitones */
	uint8_t c1_release;          /* C1's sustain level (bits 4-7) and how fast it dies on key off (bits 0-3) */
	uint8_t m2_detune_multiple;  /* M2's pitch: bits 0-3 the multiple of the note's frequency, bits 4-6 a small
	                                detune up or down */
	uint8_t m2_total_level;      /* how much is taken off M2, 0 to 127, 3/4 dB each; the channel keeps it and adds
	                                its own attenuation to it when M2 is heard */
	uint8_t m2_attack;           /* how M2 rises: the rate in bits 0-4, and in bits 6-7 how much faster its envelope
	                                runs on high notes */
	uint8_t m2_decay_1;          /* bits 0-4: how fast M2 falls from the top to its sustain level */
	uint8_t m2_decay_2;          /* how fast M2 goes on falling from the sustain level (bits 0-4), and in bits 6-7 a
	                                pitch shift of 0, 6, 7.8 or 9.5 semitones */
	uint8_t m2_release;          /* M2's sustain level (bits 4-7) and how fast it dies on key off (bits 0-3) */
	uint8_t c2_detune_multiple;  /* C2's pitch: bits 0-3 the multiple of the note's frequency, bits 4-6 a small
	                                detune up or down */
	uint8_t c2_total_level;      /* how much is taken off C2, 0 to 127, 3/4 dB each; the channel keeps it and adds
	                                its own attenuation to it, as C2 is always heard */
	uint8_t c2_attack;           /* how C2 rises: the rate in bits 0-4, and in bits 6-7 how much faster its envelope
	                                runs on high notes */
	uint8_t c2_decay_1;          /* bits 0-4: how fast C2 falls from the top to its sustain level */
	uint8_t c2_decay_2;          /* how fast C2 goes on falling from the sustain level (bits 0-4), and in bits 6-7 a
	                                pitch shift of 0, 6, 7.8 or 9.5 semitones */
	uint8_t c2_release;          /* C2's sustain level (bits 4-7) and how fast it dies on key off (bits 0-3) */
};

/* an instrument of the sampled channels: which sample, how much quieter, and how fast it dies once keyed off */
struct pcm_patch
{
	uint8_t sample;      /* which of the samples it plays, a number of the samples' table */
	uint8_t level;       /* how much is taken off the channel's volume for this instrument, 0 to 127 */
	uint8_t decay_step;  /* added to the channel's decay at each of its turns, one pass in 16, once keyed off, until
	                        127, silent; 0 lets the sample play out */
};

/* one of the 163 samples: how fast it plays and what is heard */
struct sample
{
	uint16_t pitch;        /* the pitch the voice starts at: 3579545 / (0x1000 - pitch) values a second; a note or an
	                          effect may set another */
	const int8_t *levels;  /* its values one after another, signed; NULL where there is no sample of that number */
	uint32_t count;        /* how many values it has */
};

/* one of the 7 places across the stereo picture for effect 0x7F: the pan and the attenuation the channel takes there */
struct effect_level
{
	uint8_t pan;          /* where the voice sounds, 1 the left to 7 the right */
	uint8_t attenuation;  /* how much is taken off the voice: 0 the loudest, 127 silent */
};

/* a song: a track for each channel, and the bytes all of them are in */
struct song
{
	const uint8_t *data;        /* the tracks' bytes, notes and commands; a command that goes on somewhere else says
	                               where as a position here */
	uint16_t tracks[CHANNELS];  /* where each channel's track starts in the data */
};

/* what moves a channel's sound on, once a pass: each says which is the next */
struct channel;
typedef void (*channel_handler)(struct channel *channel);

/* one of the 12 channels, 8 of the synthesizer and 4 sampled: its music's track, the sound it plays, the routine that
   runs it and its counters */
struct channel
{
	/* an effect's or a drum's own, while it plays: each uses the ones it needs, and says how in its functions */
	uint8_t count;                         /* the first counter of the running effect or drum: passes before it goes
	                                          on or times a step still plays */
	uint8_t timer;                         /* the second counter of the running effect or drum, mostly the passes
	                                          left of the step that plays */
	uint16_t passes;                       /* passes left of a long part of the running effect or drum, up to 6144;
	                                          its low bits are what makes some of them trill */
	uint8_t rounds;                        /* how many more times an effect plays its whole run of steps; some
	                                          effects clear it and never read it */
	uint16_t pitch;                        /* the pitch the running effect or drum moves: 64ths of a semitone on an
	                                          FM channel, the voice's own pitch value on a sampled one */
	uint8_t pitch_fraction;                /* what the pitch has over its last unit, in 256ths, while FM effects 13
	                                          and 14 rise */
	int16_t pitch_step;                    /* added to the pitch of drum 4 of FM kit 2 each pass; a random size, its
	                                          sign turns the wandering */
	uint8_t random_index;                  /* which of random_numbers drum 4 of FM kit 2 takes next, one on each
	                                          time; 0 as it starts */
	uint8_t effect_attenuation;            /* how much the running effect takes off by now: the FM ones more at each
	                                          round, the sampled ones as they fade in or out */
	uint8_t pan;                           /* where sampled effect 54 sounds, from 6 down to 2, one step to the left
	                                          each time */
	uint8_t position;                      /* where the effect 0x7F is heard, in the low 3 bits: 0 stops
	                                          it, 1 to 7 from the right to the left */
	const uint16_t *next_pitch;            /* the next pitch of FM effect 08's list */
	const uint16_t *notes;                 /* what comes next in the notes of sampled effects 40 to 42: a pitch, its
	                                          passes or the rest's */

	/* the music's: the track, and what its commands have set */
	uint8_t song;                          /* the music the channel's track is of, its number 80 to AF; 0 no track */
	uint8_t music_priority;                /* the priority the track gives the music: its note takes the channel only
	                                          when this is not below what plays there */
	uint8_t drum_kit;                      /* 0 the track's notes are notes; else the drum kit it chose, and each
	                                          note runs one of the kit's routines */
	uint8_t tempo;                         /* added to the channel's time at each of its music turns, one pass in 8;
	                                          when time runs over, the next steps of the track are read */
	uint8_t gate;                          /* the last part of each note, in 256ths, that it is keyed off for; 0
	                                          legato: no key off, and the next note is not keyed again */
	uint8_t octave;                        /* what the track's octave adds to a note's number, in semitones: 12 for
	                                          each, set by the bytes 1 to 15 */
	uint8_t detune;                        /* added to the pitch of each note the track plays */
	uint8_t music_attenuation;             /* how much is taken off the channel for the music, 0 the loudest; the
	                                          fade between songs is added to it */
	uint8_t music_pan;                     /* the pan the track set, given back to the channel when a note takes it */
	const struct fm_patch *fm_patch;       /* the instrument the track chose on an FM channel, which load_patch takes
	                                          when a note takes the channel; NULL before the first */
	const struct pcm_patch *pcm_patch;     /* the instrument the track chose on a sampled channel, which
	                                          pcm_load_patch takes when a note takes the channel; NULL before the
	                                          first */
	uint8_t lfo_ramp;                      /* passes between the steps by which a note's vibrato and tremolo grow
	                                          after it starts; 0 none */
	uint8_t envelope_count_1;              /* how many times the first segment of a note's pitch envelope adds its
	                                          step */
	int8_t envelope_step_1;                /* what the first segment adds to the note's pitch each time, below 0 to
	                                          go down */
	uint8_t envelope_count_2;              /* how many times the second segment of the pitch envelope adds its step */
	int8_t envelope_step_2;                /* what the second segment adds to the note's pitch each time, below 0 to
	                                          go down */
	uint8_t envelope_count_3;              /* how many times the third segment of the pitch envelope adds its step */
	int8_t envelope_step_3;                /* what the third segment adds to the note's pitch each time, below 0 to
	                                          go down */
	uint8_t envelope_count_4;              /* how many times the fourth segment of the pitch envelope adds its step */
	int8_t envelope_step_4;                /* what the fourth segment adds to the note's pitch each time, below 0 to
	                                          go down */
	uint8_t envelope_period;               /* passes between two steps of the pitch envelope; 0 the pitch is left as
	                                          the note set it */
	int16_t transposition;                 /* what the instrument adds to a note's number on a sampled channel, in
	                                          semitones; 0 on an FM one */
	const channel_handler *drum_routines;  /* the list of the 16 routines of the drum kit the track chose; a note's
	                                          low 4 bits pick one */

	/* where the track is */
	uint8_t envelope_timer;                /* passes left before the pitch envelope's next step; 0 none */
	uint8_t envelope_count;                /* steps left of the segment of the pitch envelope that runs */
	uint16_t note_pitch;                   /* the pitch of the note that plays, which the envelope moves */
	uint8_t lfo_ramp_timer;                /* passes left before a note's vibrato and tremolo grow by one step; 0
	                                          they grow no more */
	uint8_t lfo_ramp_step;                 /* the step the vibrato of the note has reached, 0 to 7; the tremolo takes
	                                          half of it */
	uint8_t jump_count;                    /* times the track's counted jump has been read, until the count it names,
	                                          when it is taken */
	uint8_t loop_count;                    /* times the track's loop has still to be played */
	const uint8_t *loop_start;             /* where in the track the loop goes back to */
	uint8_t loop_2_count;                  /* times the second kind of loop, which may hold the first, has still to
	                                          be played */
	const uint8_t *loop_2_start;           /* where in the track the second loop goes back to */
	uint8_t part_count;                    /* times the part the track calls has still to be played */
	const uint8_t *part_return;            /* where the track goes on after the part it calls */
	uint16_t time;                         /* counts up by the tempo; a step's length takes it back, and the next
	                                          step is read as it runs over */
	uint16_t gate_time;                    /* the note is keyed off when time has no more than this left before it
	                                          runs over; 0 the note is legato */
	const uint8_t *track;                  /* the next byte of the track to read */

	/* what plays */
	uint8_t voice;                         /* which voice it drives: 0 to 7 the synthesizer's, 8 to 11 the four sampled
	                                          ones */
	uint8_t sound;                         /* what it plays: an effect's number (for sound 0x3F's effects, the
	                                          argument) or the music's song, 0x80 to 0xAF; 0 none */
	uint8_t priority;                      /* the priority of what it plays, 0 when free; a new sound takes the
	                                          channel only if its own is not below it */
	channel_handler handler;               /* the routine that runs it at each pass, a step of an effect, drum or
	                                          note; channel_idle when there is nothing to do */
	uint8_t attenuation;                   /* how much is taken off what it plays, 0 the loudest, 127 silent */

	/* the synthesizer's: what its voice was given */
	uint8_t connection;                    /* an FM channel's copy of its instrument's connection byte; set_pan
	                                          changes its two side bits */
	uint8_t m1_total_level;                /* M1's total level as the FM channel's instrument has it; update_volume
	                                          adds the channel's attenuation when M1 is heard */
	uint8_t c1_total_level;                /* C1's total level as the FM channel's instrument has it; update_volume
	                                          adds the channel's attenuation when C1 is heard */
	uint8_t m2_total_level;                /* M2's total level as the FM channel's instrument has it; update_volume
	                                          adds the channel's attenuation when M2 is heard */
	uint8_t c2_total_level;                /* C2's total level as the FM channel's instrument has it; update_volume
	                                          adds the channel's attenuation to it */
	uint8_t lfo_sensitivity;               /* how much an FM channel takes of the vibrato (bits 4-6) and of the
	                                          tremolo (bits 0-1) */

	/* the sampler's */
	bool keyed;                            /* whether the sampled voice's note is held: once it is not, it fades by
	                                          decay_step */
	uint8_t level;                         /* how much a sampled voice's instrument takes off its volume, 0 to 127 */
	uint8_t decay_step;                    /* what the instrument adds to decay at each of a sampled channel's turns,
	                                          one pass in 16, once keyed off */
	uint8_t decay;                         /* how much a sampled voice has faded since it was keyed off, up to 127,
	                                          silent; 0 again at key on */
};

/* what the sound program keeps between one pass and the next: the channels, the sampled voices' switches and the
   fade between songs */
struct driver
{
	struct channel channels[CHANNELS];  /* the 12 channels, by FM_0 to PCM_3: the synthesizer's 8 and the 4 sampled ones */
	bool fade;                          /* whether the music fades out */
	uint8_t fade_attenuation;           /* how much the fade takes off the music by now: at 48 the next song starts,
	                                       at 127 the music stops */
	uint8_t fade_period;                /* passes between two steps of the fade: 8 before another song, 32 for
	                                       sound 0xFD */
	uint8_t fade_timer;                 /* passes left before the fade's next step */
	uint8_t fade_next_song;             /* the song that starts when the fade gets to 48, 0x80 to 0xAF; 0 none */
	uint8_t pass_count;                 /* counts the passes, round and round: its low 3 or 4 bits say which channel
	                                       has its turn */
};

extern struct driver driver;  /* what the sound program knows of itself, for all its functions */

/* the data, which the game loads from its assets by these names (runtime/src/sound_program.c) */

/* the priority of each FM effect, by its number less 1: it takes a channel only if what plays there is not above it */
extern const void *effect_priorities_data;
#define effect_priorities ((const uint8_t *)effect_priorities_data)

/* the priority of each sampled effect of sound 0x3F, by its argument; 0 takes only a channel that plays nothing */
extern const void *effect_priorities_2_data;
#define effect_priorities_2 ((const uint8_t *)effect_priorities_2_data)

/* the priority of each sampled effect 0x40 to 0x7F, by its number less 0x40; 0 takes only a channel that plays
   nothing */
extern const void *effect_priorities_40_data;
#define effect_priorities_40 ((const uint8_t *)effect_priorities_40_data)

/* the 7 places of effect 0x7F, by the number the game gives less 1: from the right to the left, the loudest in the
   middle */
extern const void *effect_levels_data;
#define effect_levels ((const struct effect_level *)effect_levels_data)

/* the pitches of FM effect 08's notes, in 64ths of a semitone; an entry from 0xFF00 up ends them */
extern const void *fm_effect_08_pitches_data;
#define fm_effect_08_pitches ((const uint16_t *)fm_effect_08_pitches_data)

/* sampled effect 40's notes, three numbers each: the pitch, the passes it is held and the passes of rest after it; a
   pitch 0 ends them */
extern const void *pcm_effect_40_notes_data;
#define pcm_effect_40_notes ((const uint16_t *)pcm_effect_40_notes_data)

/* sampled effect 41's notes, as effect 40's */
extern const void *pcm_effect_41_notes_data;
#define pcm_effect_41_notes ((const uint16_t *)pcm_effect_41_notes_data)

/* sampled effect 42's notes, as effect 40's */
extern const void *pcm_effect_42_notes_data;
#define pcm_effect_42_notes ((const uint16_t *)pcm_effect_42_notes_data)

/* 256 bytes with no order to them, which drum 4 of FM kit 2 takes for random numbers, over and over */
extern const void *random_numbers_data;
#define random_numbers ((const uint8_t *)random_numbers_data)

/* by each of the 8 ways the FM operators join, which are heard and take the channel's attenuation: bit 7 M1, bit 6
   M2, bit 5 C1, bit 4 C2 */
extern const void *carrier_masks_data;
#define carrier_masks ((const uint8_t *)carrier_masks_data)

/* the synthesizer's note number for each semitone of its 8 octaves, 12 each; set_pitch reads it by the semitone of a
   pitch, which counts in 64ths */
extern const void *note_codes_data;
#define note_codes ((const uint8_t *)note_codes_data)

/* the pitch of each note of an FM channel, in 64ths of a semitone, from FM_LOWEST_NOTE on; what is past its last one
   is in pcm_pitches */
extern const void *fm_pitches_data;
#define fm_pitches ((const uint16_t *)fm_pitches_data)

/* the pitch of each note of a sampled channel, as the voice takes it: 3579545 / (0x1000 - pitch) values a second;
   the first 13 are not such pitches but the FM notes' that follow fm_pitches, in 64ths of a semitone */
extern const void *pcm_pitches_data;
#define pcm_pitches ((const uint16_t *)pcm_pitches_data)

/* how long a step of music lasts, by the high 4 bits of its byte: a negative count that add_note_length adds to the
   time the tempo counts up */
extern const void *note_lengths_data;
#define note_lengths ((const uint16_t *)note_lengths_data)

/* the 54 instruments the songs' FM tracks choose from, by the number the track gives */
extern const void *music_fm_instruments_data;
#define music_fm_instruments ((const struct fm_patch *)music_fm_instruments_data)

/* the 28 instruments the songs' sampled tracks choose from, by the number the track gives */
extern const void *music_pcm_instruments_data;
#define music_pcm_instruments ((const struct pcm_patch *)music_pcm_instruments_data)

/* what each instrument shifts the notes of a sampled channel, by the instrument's number, two for each semitone */
extern const void *music_pcm_transpositions_data;
#define music_pcm_transpositions ((const int16_t *)music_pcm_transpositions_data)

/* the 163 samples, by the number an instrument gives */
extern const void *samples_data;
#define samples ((const struct sample *)samples_data)

/* the 48 songs, 80 to AF, by the number less FIRST_SONG */
extern const void *songs_data;
#define songs ((const struct song *)songs_data)

/* the instruments of the synthesizer's effects and drums */
extern const void *fm_effect_01_patch_data;
#define fm_effect_01_patch ((const struct fm_patch *)fm_effect_01_patch_data)
extern const void *fm_effect_03_patch_data;
#define fm_effect_03_patch ((const struct fm_patch *)fm_effect_03_patch_data)
extern const void *fm_effect_05_patch_data;
#define fm_effect_05_patch ((const struct fm_patch *)fm_effect_05_patch_data)
extern const void *fm_effect_07_patch_data;
#define fm_effect_07_patch ((const struct fm_patch *)fm_effect_07_patch_data)
extern const void *fm_effect_08_patch_data;
#define fm_effect_08_patch ((const struct fm_patch *)fm_effect_08_patch_data)
extern const void *fm_effect_0c_patch_data;
#define fm_effect_0c_patch ((const struct fm_patch *)fm_effect_0c_patch_data)
extern const void *fm_effect_0e_patch_data;
#define fm_effect_0e_patch ((const struct fm_patch *)fm_effect_0e_patch_data)
extern const void *fm_effect_0f_patch_data;
#define fm_effect_0f_patch ((const struct fm_patch *)fm_effect_0f_patch_data)
extern const void *fm_effect_10_patch_data;
#define fm_effect_10_patch ((const struct fm_patch *)fm_effect_10_patch_data)
extern const void *fm_effect_11_patch_data;
#define fm_effect_11_patch ((const struct fm_patch *)fm_effect_11_patch_data)
extern const void *fm_effect_12_patch_data;
#define fm_effect_12_patch ((const struct fm_patch *)fm_effect_12_patch_data)
extern const void *fm_effect_13_patch_data;
#define fm_effect_13_patch ((const struct fm_patch *)fm_effect_13_patch_data)
extern const void *fm_effect_14_patch_data;
#define fm_effect_14_patch ((const struct fm_patch *)fm_effect_14_patch_data)
extern const void *fm_effect_15_patch_data;
#define fm_effect_15_patch ((const struct fm_patch *)fm_effect_15_patch_data)
extern const void *fm_effect_15_patch_2_data;
#define fm_effect_15_patch_2 ((const struct fm_patch *)fm_effect_15_patch_2_data)
extern const void *fm_effect_16_patch_data;
#define fm_effect_16_patch ((const struct fm_patch *)fm_effect_16_patch_data)
extern const void *fm_effect_18_patch_data;
#define fm_effect_18_patch ((const struct fm_patch *)fm_effect_18_patch_data)
extern const void *fm_effect_19_patch_data;
#define fm_effect_19_patch ((const struct fm_patch *)fm_effect_19_patch_data)
extern const void *fm_effect_1a_patch_data;
#define fm_effect_1a_patch ((const struct fm_patch *)fm_effect_1a_patch_data)
extern const void *fm_effect_1b_patch_data;
#define fm_effect_1b_patch ((const struct fm_patch *)fm_effect_1b_patch_data)
extern const void *fm_effect_1c_patch_data;
#define fm_effect_1c_patch ((const struct fm_patch *)fm_effect_1c_patch_data)
extern const void *fm_effect_1d_patch_data;
#define fm_effect_1d_patch ((const struct fm_patch *)fm_effect_1d_patch_data)
extern const void *fm_effect_1e_patch_data;
#define fm_effect_1e_patch ((const struct fm_patch *)fm_effect_1e_patch_data)
extern const void *fm_effect_1f_patch_data;
#define fm_effect_1f_patch ((const struct fm_patch *)fm_effect_1f_patch_data)
extern const void *fm_effect_20_patch_data;
#define fm_effect_20_patch ((const struct fm_patch *)fm_effect_20_patch_data)
extern const void *fm_effect_21_patch_data;
#define fm_effect_21_patch ((const struct fm_patch *)fm_effect_21_patch_data)
extern const void *fm_effect_22_patch_data;
#define fm_effect_22_patch ((const struct fm_patch *)fm_effect_22_patch_data)
extern const void *fm_effect_23_patch_data;
#define fm_effect_23_patch ((const struct fm_patch *)fm_effect_23_patch_data)
extern const void *fm_effect_24_patch_data;
#define fm_effect_24_patch ((const struct fm_patch *)fm_effect_24_patch_data)
extern const void *fm_effect_25_patch_data;
#define fm_effect_25_patch ((const struct fm_patch *)fm_effect_25_patch_data)
extern const void *fm_effect_26_patch_data;
#define fm_effect_26_patch ((const struct fm_patch *)fm_effect_26_patch_data)
extern const void *fm_effect_27_patch_data;
#define fm_effect_27_patch ((const struct fm_patch *)fm_effect_27_patch_data)
extern const void *fm_effect_28_patch_data;
#define fm_effect_28_patch ((const struct fm_patch *)fm_effect_28_patch_data)
extern const void *fm_effect_29_patch_data;
#define fm_effect_29_patch ((const struct fm_patch *)fm_effect_29_patch_data)
extern const void *fm_effect_2a_patch_data;
#define fm_effect_2a_patch ((const struct fm_patch *)fm_effect_2a_patch_data)
extern const void *fm_effect_2c_patch_data;
#define fm_effect_2c_patch ((const struct fm_patch *)fm_effect_2c_patch_data)
extern const void *fm_effect_2d_patch_data;
#define fm_effect_2d_patch ((const struct fm_patch *)fm_effect_2d_patch_data)
extern const void *fm_effect_2e_patch_data;
#define fm_effect_2e_patch ((const struct fm_patch *)fm_effect_2e_patch_data)
extern const void *fm_effect_2f_patch_data;
#define fm_effect_2f_patch ((const struct fm_patch *)fm_effect_2f_patch_data)
extern const void *fm_effect_30_patch_data;
#define fm_effect_30_patch ((const struct fm_patch *)fm_effect_30_patch_data)
extern const void *fm_effect_33_patch_data;
#define fm_effect_33_patch ((const struct fm_patch *)fm_effect_33_patch_data)
extern const void *fm_effect_34_patch_data;
#define fm_effect_34_patch ((const struct fm_patch *)fm_effect_34_patch_data)
extern const void *fm_effect_35_patch_data;
#define fm_effect_35_patch ((const struct fm_patch *)fm_effect_35_patch_data)
extern const void *fm_effect_36_patch_data;
#define fm_effect_36_patch ((const struct fm_patch *)fm_effect_36_patch_data)
extern const void *fm_effect_37_patch_data;
#define fm_effect_37_patch ((const struct fm_patch *)fm_effect_37_patch_data)
extern const void *fm_effect_38_patch_data;
#define fm_effect_38_patch ((const struct fm_patch *)fm_effect_38_patch_data)
extern const void *fm_drum_1_1_patch_data;
#define fm_drum_1_1_patch ((const struct fm_patch *)fm_drum_1_1_patch_data)
extern const void *fm_drum_1_2_patch_data;
#define fm_drum_1_2_patch ((const struct fm_patch *)fm_drum_1_2_patch_data)
extern const void *fm_drum_1_3_patch_data;
#define fm_drum_1_3_patch ((const struct fm_patch *)fm_drum_1_3_patch_data)
extern const void *fm_drum_1_4_patch_data;
#define fm_drum_1_4_patch ((const struct fm_patch *)fm_drum_1_4_patch_data)
extern const void *fm_drum_1_5_patch_data;
#define fm_drum_1_5_patch ((const struct fm_patch *)fm_drum_1_5_patch_data)
extern const void *fm_drum_1_6_patch_data;
#define fm_drum_1_6_patch ((const struct fm_patch *)fm_drum_1_6_patch_data)
extern const void *fm_drum_1_7_patch_data;
#define fm_drum_1_7_patch ((const struct fm_patch *)fm_drum_1_7_patch_data)
extern const void *fm_drum_1_8_patch_data;
#define fm_drum_1_8_patch ((const struct fm_patch *)fm_drum_1_8_patch_data)
extern const void *fm_drum_2_1_patch_data;
#define fm_drum_2_1_patch ((const struct fm_patch *)fm_drum_2_1_patch_data)
extern const void *fm_drum_2_2_patch_data;
#define fm_drum_2_2_patch ((const struct fm_patch *)fm_drum_2_2_patch_data)
extern const void *fm_drum_2_3_patch_data;
#define fm_drum_2_3_patch ((const struct fm_patch *)fm_drum_2_3_patch_data)
extern const void *fm_drum_2_4_patch_data;
#define fm_drum_2_4_patch ((const struct fm_patch *)fm_drum_2_4_patch_data)
extern const void *fm_drum_2_5_patch_data;
#define fm_drum_2_5_patch ((const struct fm_patch *)fm_drum_2_5_patch_data)

/* the instruments of the sampler's effects and drums */
extern const void *pcm_effect_3f_00_patch_data;
#define pcm_effect_3f_00_patch ((const struct pcm_patch *)pcm_effect_3f_00_patch_data)
extern const void *pcm_effect_3f_01_patch_data;
#define pcm_effect_3f_01_patch ((const struct pcm_patch *)pcm_effect_3f_01_patch_data)
extern const void *pcm_effect_3f_02_patch_data;
#define pcm_effect_3f_02_patch ((const struct pcm_patch *)pcm_effect_3f_02_patch_data)
extern const void *pcm_effect_3f_03_patch_data;
#define pcm_effect_3f_03_patch ((const struct pcm_patch *)pcm_effect_3f_03_patch_data)
extern const void *pcm_effect_3f_04_patch_data;
#define pcm_effect_3f_04_patch ((const struct pcm_patch *)pcm_effect_3f_04_patch_data)
extern const void *pcm_effect_3f_05_patch_data;
#define pcm_effect_3f_05_patch ((const struct pcm_patch *)pcm_effect_3f_05_patch_data)
extern const void *pcm_effect_3f_06_patch_data;
#define pcm_effect_3f_06_patch ((const struct pcm_patch *)pcm_effect_3f_06_patch_data)
extern const void *pcm_effect_3f_07_patch_data;
#define pcm_effect_3f_07_patch ((const struct pcm_patch *)pcm_effect_3f_07_patch_data)
extern const void *pcm_effect_3f_08_patch_data;
#define pcm_effect_3f_08_patch ((const struct pcm_patch *)pcm_effect_3f_08_patch_data)
extern const void *pcm_effect_3f_09_patch_data;
#define pcm_effect_3f_09_patch ((const struct pcm_patch *)pcm_effect_3f_09_patch_data)
extern const void *pcm_effect_3f_0a_patch_data;
#define pcm_effect_3f_0a_patch ((const struct pcm_patch *)pcm_effect_3f_0a_patch_data)
extern const void *pcm_effect_3f_0b_patch_data;
#define pcm_effect_3f_0b_patch ((const struct pcm_patch *)pcm_effect_3f_0b_patch_data)
extern const void *pcm_effect_3f_0c_patch_data;
#define pcm_effect_3f_0c_patch ((const struct pcm_patch *)pcm_effect_3f_0c_patch_data)
extern const void *pcm_effect_3f_0d_patch_data;
#define pcm_effect_3f_0d_patch ((const struct pcm_patch *)pcm_effect_3f_0d_patch_data)
extern const void *pcm_effect_3f_0e_patch_data;
#define pcm_effect_3f_0e_patch ((const struct pcm_patch *)pcm_effect_3f_0e_patch_data)
extern const void *pcm_effect_3f_0f_patch_data;
#define pcm_effect_3f_0f_patch ((const struct pcm_patch *)pcm_effect_3f_0f_patch_data)
extern const void *pcm_effect_3f_10_patch_data;
#define pcm_effect_3f_10_patch ((const struct pcm_patch *)pcm_effect_3f_10_patch_data)
extern const void *pcm_effect_3f_11_patch_data;
#define pcm_effect_3f_11_patch ((const struct pcm_patch *)pcm_effect_3f_11_patch_data)
extern const void *pcm_effect_3f_12_patch_data;
#define pcm_effect_3f_12_patch ((const struct pcm_patch *)pcm_effect_3f_12_patch_data)
extern const void *pcm_effect_3f_13_patch_data;
#define pcm_effect_3f_13_patch ((const struct pcm_patch *)pcm_effect_3f_13_patch_data)
extern const void *pcm_effect_3f_14_patch_data;
#define pcm_effect_3f_14_patch ((const struct pcm_patch *)pcm_effect_3f_14_patch_data)
extern const void *pcm_effect_3f_15_patch_data;
#define pcm_effect_3f_15_patch ((const struct pcm_patch *)pcm_effect_3f_15_patch_data)
extern const void *pcm_effect_3f_16_patch_data;
#define pcm_effect_3f_16_patch ((const struct pcm_patch *)pcm_effect_3f_16_patch_data)
extern const void *pcm_effect_3f_17_patch_data;
#define pcm_effect_3f_17_patch ((const struct pcm_patch *)pcm_effect_3f_17_patch_data)
extern const void *pcm_effect_3f_18_patch_data;
#define pcm_effect_3f_18_patch ((const struct pcm_patch *)pcm_effect_3f_18_patch_data)
extern const void *pcm_effect_3f_19_patch_data;
#define pcm_effect_3f_19_patch ((const struct pcm_patch *)pcm_effect_3f_19_patch_data)
extern const void *pcm_effect_3f_1a_patch_data;
#define pcm_effect_3f_1a_patch ((const struct pcm_patch *)pcm_effect_3f_1a_patch_data)
extern const void *pcm_effect_3f_1b_patch_data;
#define pcm_effect_3f_1b_patch ((const struct pcm_patch *)pcm_effect_3f_1b_patch_data)
extern const void *pcm_effect_3f_1c_patch_data;
#define pcm_effect_3f_1c_patch ((const struct pcm_patch *)pcm_effect_3f_1c_patch_data)
extern const void *pcm_effect_3f_1d_patch_data;
#define pcm_effect_3f_1d_patch ((const struct pcm_patch *)pcm_effect_3f_1d_patch_data)
extern const void *pcm_effect_3f_1e_patch_data;
#define pcm_effect_3f_1e_patch ((const struct pcm_patch *)pcm_effect_3f_1e_patch_data)
extern const void *pcm_effect_3f_1f_patch_data;
#define pcm_effect_3f_1f_patch ((const struct pcm_patch *)pcm_effect_3f_1f_patch_data)
extern const void *pcm_effect_3f_20_patch_data;
#define pcm_effect_3f_20_patch ((const struct pcm_patch *)pcm_effect_3f_20_patch_data)
extern const void *pcm_effect_3f_21_patch_data;
#define pcm_effect_3f_21_patch ((const struct pcm_patch *)pcm_effect_3f_21_patch_data)
extern const void *pcm_effect_3f_22_patch_data;
#define pcm_effect_3f_22_patch ((const struct pcm_patch *)pcm_effect_3f_22_patch_data)
extern const void *pcm_effect_3f_23_patch_data;
#define pcm_effect_3f_23_patch ((const struct pcm_patch *)pcm_effect_3f_23_patch_data)
extern const void *pcm_effect_3f_24_patch_data;
#define pcm_effect_3f_24_patch ((const struct pcm_patch *)pcm_effect_3f_24_patch_data)
extern const void *pcm_effect_3f_25_patch_data;
#define pcm_effect_3f_25_patch ((const struct pcm_patch *)pcm_effect_3f_25_patch_data)
extern const void *pcm_effect_3f_26_patch_data;
#define pcm_effect_3f_26_patch ((const struct pcm_patch *)pcm_effect_3f_26_patch_data)
extern const void *pcm_effect_3f_27_patch_data;
#define pcm_effect_3f_27_patch ((const struct pcm_patch *)pcm_effect_3f_27_patch_data)
extern const void *pcm_effect_3f_28_patch_data;
#define pcm_effect_3f_28_patch ((const struct pcm_patch *)pcm_effect_3f_28_patch_data)
extern const void *pcm_effect_3f_29_patch_data;
#define pcm_effect_3f_29_patch ((const struct pcm_patch *)pcm_effect_3f_29_patch_data)
extern const void *pcm_effect_3f_2a_patch_data;
#define pcm_effect_3f_2a_patch ((const struct pcm_patch *)pcm_effect_3f_2a_patch_data)
extern const void *pcm_effect_3f_2b_patch_data;
#define pcm_effect_3f_2b_patch ((const struct pcm_patch *)pcm_effect_3f_2b_patch_data)
extern const void *pcm_effect_3f_2c_patch_data;
#define pcm_effect_3f_2c_patch ((const struct pcm_patch *)pcm_effect_3f_2c_patch_data)
extern const void *pcm_effect_3f_2d_patch_data;
#define pcm_effect_3f_2d_patch ((const struct pcm_patch *)pcm_effect_3f_2d_patch_data)
extern const void *pcm_effect_3f_2e_patch_data;
#define pcm_effect_3f_2e_patch ((const struct pcm_patch *)pcm_effect_3f_2e_patch_data)
extern const void *pcm_effect_3f_30_patch_data;
#define pcm_effect_3f_30_patch ((const struct pcm_patch *)pcm_effect_3f_30_patch_data)
extern const void *pcm_effect_3f_31_patch_data;
#define pcm_effect_3f_31_patch ((const struct pcm_patch *)pcm_effect_3f_31_patch_data)
extern const void *pcm_effect_3f_32_patch_data;
#define pcm_effect_3f_32_patch ((const struct pcm_patch *)pcm_effect_3f_32_patch_data)
extern const void *pcm_effect_3f_33_patch_data;
#define pcm_effect_3f_33_patch ((const struct pcm_patch *)pcm_effect_3f_33_patch_data)
extern const void *pcm_effect_3f_34_patch_data;
#define pcm_effect_3f_34_patch ((const struct pcm_patch *)pcm_effect_3f_34_patch_data)
extern const void *pcm_effect_3f_35_patch_data;
#define pcm_effect_3f_35_patch ((const struct pcm_patch *)pcm_effect_3f_35_patch_data)
extern const void *pcm_effect_3f_36_patch_data;
#define pcm_effect_3f_36_patch ((const struct pcm_patch *)pcm_effect_3f_36_patch_data)
extern const void *pcm_effect_3f_37_patch_data;
#define pcm_effect_3f_37_patch ((const struct pcm_patch *)pcm_effect_3f_37_patch_data)
extern const void *pcm_effect_3f_38_patch_data;
#define pcm_effect_3f_38_patch ((const struct pcm_patch *)pcm_effect_3f_38_patch_data)
extern const void *pcm_effect_3f_39_patch_data;
#define pcm_effect_3f_39_patch ((const struct pcm_patch *)pcm_effect_3f_39_patch_data)
extern const void *pcm_effect_3f_3a_patch_data;
#define pcm_effect_3f_3a_patch ((const struct pcm_patch *)pcm_effect_3f_3a_patch_data)
extern const void *pcm_effect_3f_3b_patch_data;
#define pcm_effect_3f_3b_patch ((const struct pcm_patch *)pcm_effect_3f_3b_patch_data)
extern const void *pcm_effect_42_patch_data;
#define pcm_effect_42_patch ((const struct pcm_patch *)pcm_effect_42_patch_data)
extern const void *pcm_effect_41_patch_data;
#define pcm_effect_41_patch ((const struct pcm_patch *)pcm_effect_41_patch_data)
extern const void *pcm_effect_40_patch_data;
#define pcm_effect_40_patch ((const struct pcm_patch *)pcm_effect_40_patch_data)
extern const void *pcm_effect_43_patch_data;
#define pcm_effect_43_patch ((const struct pcm_patch *)pcm_effect_43_patch_data)
extern const void *pcm_effect_44_patch_data;
#define pcm_effect_44_patch ((const struct pcm_patch *)pcm_effect_44_patch_data)
extern const void *pcm_effect_45_patch_data;
#define pcm_effect_45_patch ((const struct pcm_patch *)pcm_effect_45_patch_data)
extern const void *pcm_effect_46_patch_data;
#define pcm_effect_46_patch ((const struct pcm_patch *)pcm_effect_46_patch_data)
extern const void *pcm_effect_47_patch_data;
#define pcm_effect_47_patch ((const struct pcm_patch *)pcm_effect_47_patch_data)
extern const void *pcm_effect_48_patch_data;
#define pcm_effect_48_patch ((const struct pcm_patch *)pcm_effect_48_patch_data)
extern const void *pcm_effect_49_patch_data;
#define pcm_effect_49_patch ((const struct pcm_patch *)pcm_effect_49_patch_data)
extern const void *pcm_effect_4a_patch_data;
#define pcm_effect_4a_patch ((const struct pcm_patch *)pcm_effect_4a_patch_data)
extern const void *pcm_effect_4b_patch_data;
#define pcm_effect_4b_patch ((const struct pcm_patch *)pcm_effect_4b_patch_data)
extern const void *pcm_effect_4c_patch_data;
#define pcm_effect_4c_patch ((const struct pcm_patch *)pcm_effect_4c_patch_data)
extern const void *pcm_effect_4d_patch_data;
#define pcm_effect_4d_patch ((const struct pcm_patch *)pcm_effect_4d_patch_data)
extern const void *pcm_effect_4e_patch_data;
#define pcm_effect_4e_patch ((const struct pcm_patch *)pcm_effect_4e_patch_data)
extern const void *pcm_effect_4f_patch_data;
#define pcm_effect_4f_patch ((const struct pcm_patch *)pcm_effect_4f_patch_data)
extern const void *pcm_effect_50_patch_data;
#define pcm_effect_50_patch ((const struct pcm_patch *)pcm_effect_50_patch_data)
extern const void *pcm_effect_51_patch_data;
#define pcm_effect_51_patch ((const struct pcm_patch *)pcm_effect_51_patch_data)
extern const void *pcm_effect_52_patch_data;
#define pcm_effect_52_patch ((const struct pcm_patch *)pcm_effect_52_patch_data)
extern const void *pcm_effect_53_patch_data;
#define pcm_effect_53_patch ((const struct pcm_patch *)pcm_effect_53_patch_data)
extern const void *pcm_effect_54_patch_data;
#define pcm_effect_54_patch ((const struct pcm_patch *)pcm_effect_54_patch_data)
extern const void *pcm_effect_55_patch_data;
#define pcm_effect_55_patch ((const struct pcm_patch *)pcm_effect_55_patch_data)
extern const void *pcm_effect_56_patch_data;
#define pcm_effect_56_patch ((const struct pcm_patch *)pcm_effect_56_patch_data)
extern const void *pcm_effect_57_patch_data;
#define pcm_effect_57_patch ((const struct pcm_patch *)pcm_effect_57_patch_data)
extern const void *pcm_effect_57_patch_2_data;
#define pcm_effect_57_patch_2 ((const struct pcm_patch *)pcm_effect_57_patch_2_data)
extern const void *pcm_effect_58_patch_data;
#define pcm_effect_58_patch ((const struct pcm_patch *)pcm_effect_58_patch_data)
extern const void *pcm_effect_59_patch_data;
#define pcm_effect_59_patch ((const struct pcm_patch *)pcm_effect_59_patch_data)
extern const void *pcm_effect_5a_patch_data;
#define pcm_effect_5a_patch ((const struct pcm_patch *)pcm_effect_5a_patch_data)
extern const void *pcm_effect_5b_patch_data;
#define pcm_effect_5b_patch ((const struct pcm_patch *)pcm_effect_5b_patch_data)
extern const void *pcm_effect_5c_patch_data;
#define pcm_effect_5c_patch ((const struct pcm_patch *)pcm_effect_5c_patch_data)
extern const void *pcm_effect_5d_patch_data;
#define pcm_effect_5d_patch ((const struct pcm_patch *)pcm_effect_5d_patch_data)
extern const void *pcm_effect_5e_patch_data;
#define pcm_effect_5e_patch ((const struct pcm_patch *)pcm_effect_5e_patch_data)
extern const void *pcm_effect_5f_patch_data;
#define pcm_effect_5f_patch ((const struct pcm_patch *)pcm_effect_5f_patch_data)
extern const void *pcm_effect_60_patch_data;
#define pcm_effect_60_patch ((const struct pcm_patch *)pcm_effect_60_patch_data)
extern const void *pcm_effect_61_patch_data;
#define pcm_effect_61_patch ((const struct pcm_patch *)pcm_effect_61_patch_data)
extern const void *pcm_effect_62_patch_data;
#define pcm_effect_62_patch ((const struct pcm_patch *)pcm_effect_62_patch_data)
extern const void *pcm_effect_63_patch_data;
#define pcm_effect_63_patch ((const struct pcm_patch *)pcm_effect_63_patch_data)
extern const void *pcm_effect_64_patch_data;
#define pcm_effect_64_patch ((const struct pcm_patch *)pcm_effect_64_patch_data)
extern const void *pcm_effect_65_patch_data;
#define pcm_effect_65_patch ((const struct pcm_patch *)pcm_effect_65_patch_data)
extern const void *pcm_effect_66_patch_data;
#define pcm_effect_66_patch ((const struct pcm_patch *)pcm_effect_66_patch_data)
extern const void *pcm_effect_67_patch_data;
#define pcm_effect_67_patch ((const struct pcm_patch *)pcm_effect_67_patch_data)
extern const void *pcm_effect_68_patch_data;
#define pcm_effect_68_patch ((const struct pcm_patch *)pcm_effect_68_patch_data)
extern const void *pcm_effect_69_patch_data;
#define pcm_effect_69_patch ((const struct pcm_patch *)pcm_effect_69_patch_data)
extern const void *pcm_effect_6a_patch_data;
#define pcm_effect_6a_patch ((const struct pcm_patch *)pcm_effect_6a_patch_data)
extern const void *pcm_effect_6b_patch_data;
#define pcm_effect_6b_patch ((const struct pcm_patch *)pcm_effect_6b_patch_data)
extern const void *pcm_effect_6c_patch_data;
#define pcm_effect_6c_patch ((const struct pcm_patch *)pcm_effect_6c_patch_data)
extern const void *pcm_effect_6d_patch_data;
#define pcm_effect_6d_patch ((const struct pcm_patch *)pcm_effect_6d_patch_data)
extern const void *pcm_effect_6e_patch_data;
#define pcm_effect_6e_patch ((const struct pcm_patch *)pcm_effect_6e_patch_data)
extern const void *pcm_effect_6f_patch_data;
#define pcm_effect_6f_patch ((const struct pcm_patch *)pcm_effect_6f_patch_data)
extern const void *pcm_effect_70_patch_data;
#define pcm_effect_70_patch ((const struct pcm_patch *)pcm_effect_70_patch_data)
extern const void *pcm_effect_71_patch_data;
#define pcm_effect_71_patch ((const struct pcm_patch *)pcm_effect_71_patch_data)
extern const void *pcm_effect_72_patch_data;
#define pcm_effect_72_patch ((const struct pcm_patch *)pcm_effect_72_patch_data)
extern const void *pcm_effect_73_patch_data;
#define pcm_effect_73_patch ((const struct pcm_patch *)pcm_effect_73_patch_data)
extern const void *pcm_effect_74_patch_data;
#define pcm_effect_74_patch ((const struct pcm_patch *)pcm_effect_74_patch_data)
extern const void *pcm_effect_75_patch_data;
#define pcm_effect_75_patch ((const struct pcm_patch *)pcm_effect_75_patch_data)
extern const void *pcm_effect_76_patch_data;
#define pcm_effect_76_patch ((const struct pcm_patch *)pcm_effect_76_patch_data)
extern const void *pcm_effect_77_patch_data;
#define pcm_effect_77_patch ((const struct pcm_patch *)pcm_effect_77_patch_data)
extern const void *pcm_effect_79_patch_data;
#define pcm_effect_79_patch ((const struct pcm_patch *)pcm_effect_79_patch_data)
extern const void *pcm_effect_7a_patch_data;
#define pcm_effect_7a_patch ((const struct pcm_patch *)pcm_effect_7a_patch_data)
extern const void *pcm_effect_7b_patch_data;
#define pcm_effect_7b_patch ((const struct pcm_patch *)pcm_effect_7b_patch_data)
extern const void *pcm_effect_7c_patch_data;
#define pcm_effect_7c_patch ((const struct pcm_patch *)pcm_effect_7c_patch_data)
extern const void *pcm_effect_7d_patch_data;
#define pcm_effect_7d_patch ((const struct pcm_patch *)pcm_effect_7d_patch_data)
extern const void *pcm_effect_7e_patch_data;
#define pcm_effect_7e_patch ((const struct pcm_patch *)pcm_effect_7e_patch_data)
extern const void *pcm_effect_7f_patch_data;
#define pcm_effect_7f_patch ((const struct pcm_patch *)pcm_effect_7f_patch_data)
extern const void *pcm_drum_1_1_patch_data;
#define pcm_drum_1_1_patch ((const struct pcm_patch *)pcm_drum_1_1_patch_data)
extern const void *pcm_drum_1_2_patch_data;
#define pcm_drum_1_2_patch ((const struct pcm_patch *)pcm_drum_1_2_patch_data)
extern const void *pcm_drum_1_3_patch_data;
#define pcm_drum_1_3_patch ((const struct pcm_patch *)pcm_drum_1_3_patch_data)
extern const void *pcm_drum_1_4_patch_data;
#define pcm_drum_1_4_patch ((const struct pcm_patch *)pcm_drum_1_4_patch_data)
extern const void *pcm_drum_1_5_patch_data;
#define pcm_drum_1_5_patch ((const struct pcm_patch *)pcm_drum_1_5_patch_data)
extern const void *pcm_drum_1_6_patch_data;
#define pcm_drum_1_6_patch ((const struct pcm_patch *)pcm_drum_1_6_patch_data)
extern const void *pcm_drum_1_7_patch_data;
#define pcm_drum_1_7_patch ((const struct pcm_patch *)pcm_drum_1_7_patch_data)
extern const void *pcm_drum_1_8_patch_data;
#define pcm_drum_1_8_patch ((const struct pcm_patch *)pcm_drum_1_8_patch_data)
extern const void *pcm_drum_1_9_patch_data;
#define pcm_drum_1_9_patch ((const struct pcm_patch *)pcm_drum_1_9_patch_data)
extern const void *pcm_drum_1_a_patch_data;
#define pcm_drum_1_a_patch ((const struct pcm_patch *)pcm_drum_1_a_patch_data)
extern const void *pcm_drum_1_b_patch_data;
#define pcm_drum_1_b_patch ((const struct pcm_patch *)pcm_drum_1_b_patch_data)
extern const void *pcm_drum_1_b_patch_2_data;
#define pcm_drum_1_b_patch_2 ((const struct pcm_patch *)pcm_drum_1_b_patch_2_data)
extern const void *pcm_drum_1_b_patch_3_data;
#define pcm_drum_1_b_patch_3 ((const struct pcm_patch *)pcm_drum_1_b_patch_3_data)
extern const void *pcm_drum_1_c_patch_data;
#define pcm_drum_1_c_patch ((const struct pcm_patch *)pcm_drum_1_c_patch_data)
extern const void *pcm_drum_1_c_patch_2_data;
#define pcm_drum_1_c_patch_2 ((const struct pcm_patch *)pcm_drum_1_c_patch_2_data)
extern const void *pcm_drum_1_c_patch_3_data;
#define pcm_drum_1_c_patch_3 ((const struct pcm_patch *)pcm_drum_1_c_patch_3_data)
extern const void *pcm_drum_1_f_patch_data;
#define pcm_drum_1_f_patch ((const struct pcm_patch *)pcm_drum_1_f_patch_data)
extern const void *pcm_drum_2_1_patch_data;
#define pcm_drum_2_1_patch ((const struct pcm_patch *)pcm_drum_2_1_patch_data)
extern const void *pcm_drum_2_2_patch_data;
#define pcm_drum_2_2_patch ((const struct pcm_patch *)pcm_drum_2_2_patch_data)
extern const void *pcm_drum_2_3_patch_data;
#define pcm_drum_2_3_patch ((const struct pcm_patch *)pcm_drum_2_3_patch_data)
extern const void *pcm_drum_2_4_patch_data;
#define pcm_drum_2_4_patch ((const struct pcm_patch *)pcm_drum_2_4_patch_data)
extern const void *pcm_drum_2_5_patch_data;
#define pcm_drum_2_5_patch ((const struct pcm_patch *)pcm_drum_2_5_patch_data)
extern const void *pcm_drum_2_6_patch_data;
#define pcm_drum_2_6_patch ((const struct pcm_patch *)pcm_drum_2_6_patch_data)
extern const void *pcm_drum_2_7_patch_data;
#define pcm_drum_2_7_patch ((const struct pcm_patch *)pcm_drum_2_7_patch_data)
extern const void *pcm_drum_2_8_patch_data;
#define pcm_drum_2_8_patch ((const struct pcm_patch *)pcm_drum_2_8_patch_data)
extern const void *pcm_drum_2_9_patch_data;
#define pcm_drum_2_9_patch ((const struct pcm_patch *)pcm_drum_2_9_patch_data)
extern const void *pcm_drum_2_a_patch_data;
#define pcm_drum_2_a_patch ((const struct pcm_patch *)pcm_drum_2_a_patch_data)
extern const void *pcm_drum_2_b_patch_data;
#define pcm_drum_2_b_patch ((const struct pcm_patch *)pcm_drum_2_b_patch_data)
extern const void *pcm_drum_2_c_patch_data;
#define pcm_drum_2_c_patch ((const struct pcm_patch *)pcm_drum_2_c_patch_data)
extern const void *pcm_drum_2_d_patch_data;
#define pcm_drum_2_d_patch ((const struct pcm_patch *)pcm_drum_2_d_patch_data)
extern const void *pcm_drum_2_e_patch_data;
#define pcm_drum_2_e_patch ((const struct pcm_patch *)pcm_drum_2_e_patch_data)
extern const void *pcm_drum_2_f_patch_data;
#define pcm_drum_2_f_patch ((const struct pcm_patch *)pcm_drum_2_f_patch_data)
extern const void *pcm_drum_3_1_patch_data;
#define pcm_drum_3_1_patch ((const struct pcm_patch *)pcm_drum_3_1_patch_data)
extern const void *pcm_drum_3_2_patch_data;
#define pcm_drum_3_2_patch ((const struct pcm_patch *)pcm_drum_3_2_patch_data)
extern const void *pcm_drum_3_3_patch_data;
#define pcm_drum_3_3_patch ((const struct pcm_patch *)pcm_drum_3_3_patch_data)
extern const void *pcm_drum_3_4_patch_data;
#define pcm_drum_3_4_patch ((const struct pcm_patch *)pcm_drum_3_4_patch_data)
extern const void *pcm_drum_3_5_patch_data;
#define pcm_drum_3_5_patch ((const struct pcm_patch *)pcm_drum_3_5_patch_data)
extern const void *pcm_drum_3_6_patch_data;
#define pcm_drum_3_6_patch ((const struct pcm_patch *)pcm_drum_3_6_patch_data)
extern const void *pcm_drum_3_7_patch_data;
#define pcm_drum_3_7_patch ((const struct pcm_patch *)pcm_drum_3_7_patch_data)
extern const void *pcm_drum_3_8_patch_data;
#define pcm_drum_3_8_patch ((const struct pcm_patch *)pcm_drum_3_8_patch_data)
extern const void *pcm_drum_3_9_patch_data;
#define pcm_drum_3_9_patch ((const struct pcm_patch *)pcm_drum_3_9_patch_data)
extern const void *pcm_drum_3_a_patch_data;
#define pcm_drum_3_a_patch ((const struct pcm_patch *)pcm_drum_3_a_patch_data)
extern const void *pcm_drum_3_b_patch_data;
#define pcm_drum_3_b_patch ((const struct pcm_patch *)pcm_drum_3_b_patch_data)
extern const void *pcm_drum_3_c_patch_data;
#define pcm_drum_3_c_patch ((const struct pcm_patch *)pcm_drum_3_c_patch_data)
extern const void *pcm_drum_3_d_patch_data;
#define pcm_drum_3_d_patch ((const struct pcm_patch *)pcm_drum_3_d_patch_data)
extern const void *pcm_drum_3_e_patch_data;
#define pcm_drum_3_e_patch ((const struct pcm_patch *)pcm_drum_3_e_patch_data)
extern const void *pcm_drum_3_f_patch_data;
#define pcm_drum_3_f_patch ((const struct pcm_patch *)pcm_drum_3_f_patch_data)
extern const void *pcm_drum_4_1_patch_data;
#define pcm_drum_4_1_patch ((const struct pcm_patch *)pcm_drum_4_1_patch_data)
extern const void *pcm_drum_4_2_patch_data;
#define pcm_drum_4_2_patch ((const struct pcm_patch *)pcm_drum_4_2_patch_data)
extern const void *pcm_drum_4_3_patch_data;
#define pcm_drum_4_3_patch ((const struct pcm_patch *)pcm_drum_4_3_patch_data)
extern const void *pcm_drum_4_4_patch_data;
#define pcm_drum_4_4_patch ((const struct pcm_patch *)pcm_drum_4_4_patch_data)
extern const void *pcm_drum_4_5_patch_data;
#define pcm_drum_4_5_patch ((const struct pcm_patch *)pcm_drum_4_5_patch_data)
extern const void *pcm_drum_4_6_patch_data;
#define pcm_drum_4_6_patch ((const struct pcm_patch *)pcm_drum_4_6_patch_data)
extern const void *pcm_drum_4_7_patch_data;
#define pcm_drum_4_7_patch ((const struct pcm_patch *)pcm_drum_4_7_patch_data)
extern const void *pcm_drum_4_8_patch_data;
#define pcm_drum_4_8_patch ((const struct pcm_patch *)pcm_drum_4_8_patch_data)
extern const void *pcm_drum_4_9_patch_data;
#define pcm_drum_4_9_patch ((const struct pcm_patch *)pcm_drum_4_9_patch_data)
extern const void *pcm_drum_4_a_patch_data;
#define pcm_drum_4_a_patch ((const struct pcm_patch *)pcm_drum_4_a_patch_data)
extern const void *pcm_drum_4_b_patch_data;
#define pcm_drum_4_b_patch ((const struct pcm_patch *)pcm_drum_4_b_patch_data)
extern const void *pcm_drum_4_c_patch_data;
#define pcm_drum_4_c_patch ((const struct pcm_patch *)pcm_drum_4_c_patch_data)
extern const void *pcm_drum_4_d_patch_data;
#define pcm_drum_4_d_patch ((const struct pcm_patch *)pcm_drum_4_d_patch_data)
extern const void *pcm_drum_4_e_patch_data;
#define pcm_drum_4_e_patch ((const struct pcm_patch *)pcm_drum_4_e_patch_data)
extern const void *pcm_drum_4_f_patch_data;
#define pcm_drum_4_f_patch ((const struct pcm_patch *)pcm_drum_4_f_patch_data)
extern const void *pcm_drum_5_1_patch_data;
#define pcm_drum_5_1_patch ((const struct pcm_patch *)pcm_drum_5_1_patch_data)
extern const void *pcm_drum_5_2_patch_data;
#define pcm_drum_5_2_patch ((const struct pcm_patch *)pcm_drum_5_2_patch_data)
extern const void *pcm_drum_5_3_patch_data;
#define pcm_drum_5_3_patch ((const struct pcm_patch *)pcm_drum_5_3_patch_data)
extern const void *pcm_drum_5_4_patch_data;
#define pcm_drum_5_4_patch ((const struct pcm_patch *)pcm_drum_5_4_patch_data)
extern const void *pcm_drum_5_5_patch_data;
#define pcm_drum_5_5_patch ((const struct pcm_patch *)pcm_drum_5_5_patch_data)
extern const void *pcm_drum_5_6_patch_data;
#define pcm_drum_5_6_patch ((const struct pcm_patch *)pcm_drum_5_6_patch_data)
extern const void *pcm_drum_5_7_patch_data;
#define pcm_drum_5_7_patch ((const struct pcm_patch *)pcm_drum_5_7_patch_data)
extern const void *pcm_drum_5_8_patch_data;
#define pcm_drum_5_8_patch ((const struct pcm_patch *)pcm_drum_5_8_patch_data)
extern const void *pcm_drum_5_9_patch_data;
#define pcm_drum_5_9_patch ((const struct pcm_patch *)pcm_drum_5_9_patch_data)
extern const void *pcm_drum_5_a_patch_data;
#define pcm_drum_5_a_patch ((const struct pcm_patch *)pcm_drum_5_a_patch_data)
extern const void *pcm_drum_5_b_patch_data;
#define pcm_drum_5_b_patch ((const struct pcm_patch *)pcm_drum_5_b_patch_data)
extern const void *pcm_drum_5_c_patch_data;
#define pcm_drum_5_c_patch ((const struct pcm_patch *)pcm_drum_5_c_patch_data)
extern const void *pcm_drum_5_d_patch_data;
#define pcm_drum_5_d_patch ((const struct pcm_patch *)pcm_drum_5_d_patch_data)
extern const void *pcm_drum_5_e_patch_data;
#define pcm_drum_5_e_patch ((const struct pcm_patch *)pcm_drum_5_e_patch_data)
extern const void *pcm_drum_5_f_patch_data;
#define pcm_drum_5_f_patch ((const struct pcm_patch *)pcm_drum_5_f_patch_data)
extern const void *pcm_drum_6_1_patch_data;
#define pcm_drum_6_1_patch ((const struct pcm_patch *)pcm_drum_6_1_patch_data)
extern const void *pcm_drum_6_2_patch_data;
#define pcm_drum_6_2_patch ((const struct pcm_patch *)pcm_drum_6_2_patch_data)
extern const void *pcm_drum_6_3_patch_data;
#define pcm_drum_6_3_patch ((const struct pcm_patch *)pcm_drum_6_3_patch_data)
extern const void *pcm_drum_6_4_patch_data;
#define pcm_drum_6_4_patch ((const struct pcm_patch *)pcm_drum_6_4_patch_data)
extern const void *pcm_drum_6_5_patch_data;
#define pcm_drum_6_5_patch ((const struct pcm_patch *)pcm_drum_6_5_patch_data)
extern const void *pcm_drum_6_6_patch_data;
#define pcm_drum_6_6_patch ((const struct pcm_patch *)pcm_drum_6_6_patch_data)
extern const void *pcm_drum_6_7_patch_data;
#define pcm_drum_6_7_patch ((const struct pcm_patch *)pcm_drum_6_7_patch_data)
extern const void *pcm_drum_6_8_patch_data;
#define pcm_drum_6_8_patch ((const struct pcm_patch *)pcm_drum_6_8_patch_data)
extern const void *pcm_drum_6_9_patch_data;
#define pcm_drum_6_9_patch ((const struct pcm_patch *)pcm_drum_6_9_patch_data)
extern const void *pcm_drum_6_a_patch_data;
#define pcm_drum_6_a_patch ((const struct pcm_patch *)pcm_drum_6_a_patch_data)
extern const void *pcm_drum_6_b_patch_data;
#define pcm_drum_6_b_patch ((const struct pcm_patch *)pcm_drum_6_b_patch_data)
extern const void *pcm_drum_6_c_patch_data;
#define pcm_drum_6_c_patch ((const struct pcm_patch *)pcm_drum_6_c_patch_data)
extern const void *pcm_drum_6_d_patch_data;
#define pcm_drum_6_d_patch ((const struct pcm_patch *)pcm_drum_6_d_patch_data)
extern const void *pcm_drum_6_e_patch_data;
#define pcm_drum_6_e_patch ((const struct pcm_patch *)pcm_drum_6_e_patch_data)
extern const void *pcm_drum_6_f_patch_data;
#define pcm_drum_6_f_patch ((const struct pcm_patch *)pcm_drum_6_f_patch_data)
extern const void *pcm_drum_7_1_patch_data;
#define pcm_drum_7_1_patch ((const struct pcm_patch *)pcm_drum_7_1_patch_data)
extern const void *pcm_drum_7_2_patch_data;
#define pcm_drum_7_2_patch ((const struct pcm_patch *)pcm_drum_7_2_patch_data)
extern const void *pcm_drum_7_3_patch_data;
#define pcm_drum_7_3_patch ((const struct pcm_patch *)pcm_drum_7_3_patch_data)
extern const void *pcm_drum_7_4_patch_data;
#define pcm_drum_7_4_patch ((const struct pcm_patch *)pcm_drum_7_4_patch_data)
extern const void *pcm_drum_7_5_patch_data;
#define pcm_drum_7_5_patch ((const struct pcm_patch *)pcm_drum_7_5_patch_data)
extern const void *pcm_drum_7_6_patch_data;
#define pcm_drum_7_6_patch ((const struct pcm_patch *)pcm_drum_7_6_patch_data)
extern const void *pcm_drum_7_7_patch_data;
#define pcm_drum_7_7_patch ((const struct pcm_patch *)pcm_drum_7_7_patch_data)
extern const void *pcm_drum_7_8_patch_data;
#define pcm_drum_7_8_patch ((const struct pcm_patch *)pcm_drum_7_8_patch_data)
extern const void *pcm_drum_7_9_patch_data;
#define pcm_drum_7_9_patch ((const struct pcm_patch *)pcm_drum_7_9_patch_data)
extern const void *pcm_drum_7_a_patch_data;
#define pcm_drum_7_a_patch ((const struct pcm_patch *)pcm_drum_7_a_patch_data)
extern const void *pcm_drum_7_b_patch_data;
#define pcm_drum_7_b_patch ((const struct pcm_patch *)pcm_drum_7_b_patch_data)
extern const void *pcm_drum_7_c_patch_data;
#define pcm_drum_7_c_patch ((const struct pcm_patch *)pcm_drum_7_c_patch_data)
extern const void *pcm_drum_7_d_patch_data;
#define pcm_drum_7_d_patch ((const struct pcm_patch *)pcm_drum_7_d_patch_data)
extern const void *pcm_drum_7_e_patch_data;
#define pcm_drum_7_e_patch ((const struct pcm_patch *)pcm_drum_7_e_patch_data)
extern const void *pcm_drum_7_f_patch_data;
#define pcm_drum_7_f_patch ((const struct pcm_patch *)pcm_drum_7_f_patch_data)
extern const void *pcm_drum_8_1_patch_data;
#define pcm_drum_8_1_patch ((const struct pcm_patch *)pcm_drum_8_1_patch_data)
extern const void *pcm_drum_8_2_patch_data;
#define pcm_drum_8_2_patch ((const struct pcm_patch *)pcm_drum_8_2_patch_data)
extern const void *pcm_drum_8_3_patch_data;
#define pcm_drum_8_3_patch ((const struct pcm_patch *)pcm_drum_8_3_patch_data)
extern const void *pcm_drum_8_4_patch_data;
#define pcm_drum_8_4_patch ((const struct pcm_patch *)pcm_drum_8_4_patch_data)
extern const void *pcm_drum_8_5_patch_data;
#define pcm_drum_8_5_patch ((const struct pcm_patch *)pcm_drum_8_5_patch_data)
extern const void *pcm_drum_8_6_patch_data;
#define pcm_drum_8_6_patch ((const struct pcm_patch *)pcm_drum_8_6_patch_data)
extern const void *pcm_drum_8_7_patch_data;
#define pcm_drum_8_7_patch ((const struct pcm_patch *)pcm_drum_8_7_patch_data)
extern const void *pcm_drum_8_8_patch_data;
#define pcm_drum_8_8_patch ((const struct pcm_patch *)pcm_drum_8_8_patch_data)
extern const void *pcm_drum_8_9_patch_data;
#define pcm_drum_8_9_patch ((const struct pcm_patch *)pcm_drum_8_9_patch_data)
extern const void *pcm_drum_8_a_patch_data;
#define pcm_drum_8_a_patch ((const struct pcm_patch *)pcm_drum_8_a_patch_data)
extern const void *pcm_drum_8_b_patch_data;
#define pcm_drum_8_b_patch ((const struct pcm_patch *)pcm_drum_8_b_patch_data)
extern const void *pcm_drum_8_c_patch_data;
#define pcm_drum_8_c_patch ((const struct pcm_patch *)pcm_drum_8_c_patch_data)
extern const void *pcm_drum_8_d_patch_data;
#define pcm_drum_8_d_patch ((const struct pcm_patch *)pcm_drum_8_d_patch_data)
extern const void *pcm_drum_8_e_patch_data;
#define pcm_drum_8_e_patch ((const struct pcm_patch *)pcm_drum_8_e_patch_data)
extern const void *pcm_drum_8_f_patch_data;
#define pcm_drum_8_f_patch ((const struct pcm_patch *)pcm_drum_8_f_patch_data)
extern const void *pcm_drum_9_1_patch_data;
#define pcm_drum_9_1_patch ((const struct pcm_patch *)pcm_drum_9_1_patch_data)
extern const void *pcm_drum_9_2_patch_data;
#define pcm_drum_9_2_patch ((const struct pcm_patch *)pcm_drum_9_2_patch_data)
extern const void *pcm_drum_9_3_patch_data;
#define pcm_drum_9_3_patch ((const struct pcm_patch *)pcm_drum_9_3_patch_data)
extern const void *pcm_drum_9_4_patch_data;
#define pcm_drum_9_4_patch ((const struct pcm_patch *)pcm_drum_9_4_patch_data)
extern const void *pcm_drum_9_5_patch_data;
#define pcm_drum_9_5_patch ((const struct pcm_patch *)pcm_drum_9_5_patch_data)
extern const void *pcm_drum_9_6_patch_data;
#define pcm_drum_9_6_patch ((const struct pcm_patch *)pcm_drum_9_6_patch_data)
extern const void *pcm_drum_9_7_patch_data;
#define pcm_drum_9_7_patch ((const struct pcm_patch *)pcm_drum_9_7_patch_data)
extern const void *pcm_drum_9_8_patch_data;
#define pcm_drum_9_8_patch ((const struct pcm_patch *)pcm_drum_9_8_patch_data)
extern const void *pcm_drum_9_9_patch_data;
#define pcm_drum_9_9_patch ((const struct pcm_patch *)pcm_drum_9_9_patch_data)
extern const void *pcm_drum_9_a_patch_data;
#define pcm_drum_9_a_patch ((const struct pcm_patch *)pcm_drum_9_a_patch_data)
extern const void *pcm_drum_9_b_patch_data;
#define pcm_drum_9_b_patch ((const struct pcm_patch *)pcm_drum_9_b_patch_data)
extern const void *pcm_drum_9_c_patch_data;
#define pcm_drum_9_c_patch ((const struct pcm_patch *)pcm_drum_9_c_patch_data)
extern const void *pcm_drum_9_d_patch_data;
#define pcm_drum_9_d_patch ((const struct pcm_patch *)pcm_drum_9_d_patch_data)
extern const void *pcm_drum_a_1_patch_data;
#define pcm_drum_a_1_patch ((const struct pcm_patch *)pcm_drum_a_1_patch_data)
extern const void *pcm_drum_a_2_patch_data;
#define pcm_drum_a_2_patch ((const struct pcm_patch *)pcm_drum_a_2_patch_data)
extern const void *pcm_drum_a_3_patch_data;
#define pcm_drum_a_3_patch ((const struct pcm_patch *)pcm_drum_a_3_patch_data)
extern const void *pcm_drum_a_4_patch_data;
#define pcm_drum_a_4_patch ((const struct pcm_patch *)pcm_drum_a_4_patch_data)
extern const void *pcm_drum_a_5_patch_data;
#define pcm_drum_a_5_patch ((const struct pcm_patch *)pcm_drum_a_5_patch_data)
extern const void *pcm_drum_a_6_patch_data;
#define pcm_drum_a_6_patch ((const struct pcm_patch *)pcm_drum_a_6_patch_data)
extern const void *pcm_drum_a_7_patch_data;
#define pcm_drum_a_7_patch ((const struct pcm_patch *)pcm_drum_a_7_patch_data)
extern const void *pcm_drum_a_8_patch_data;
#define pcm_drum_a_8_patch ((const struct pcm_patch *)pcm_drum_a_8_patch_data)
extern const void *pcm_drum_a_9_patch_data;
#define pcm_drum_a_9_patch ((const struct pcm_patch *)pcm_drum_a_9_patch_data)
extern const void *pcm_drum_a_a_patch_data;
#define pcm_drum_a_a_patch ((const struct pcm_patch *)pcm_drum_a_a_patch_data)
extern const void *pcm_drum_a_b_patch_data;
#define pcm_drum_a_b_patch ((const struct pcm_patch *)pcm_drum_a_b_patch_data)
extern const void *pcm_drum_a_c_patch_data;
#define pcm_drum_a_c_patch ((const struct pcm_patch *)pcm_drum_a_c_patch_data)
extern const void *pcm_drum_a_d_patch_data;
#define pcm_drum_a_d_patch ((const struct pcm_patch *)pcm_drum_a_d_patch_data)
extern const void *pcm_drum_a_e_patch_data;
#define pcm_drum_a_e_patch ((const struct pcm_patch *)pcm_drum_a_e_patch_data)
extern const void *pcm_drum_a_f_patch_data;
#define pcm_drum_a_f_patch ((const struct pcm_patch *)pcm_drum_a_f_patch_data)
extern const void *pcm_drum_b_1_patch_data;
#define pcm_drum_b_1_patch ((const struct pcm_patch *)pcm_drum_b_1_patch_data)
extern const void *pcm_drum_b_2_patch_data;
#define pcm_drum_b_2_patch ((const struct pcm_patch *)pcm_drum_b_2_patch_data)
extern const void *pcm_drum_b_3_patch_data;
#define pcm_drum_b_3_patch ((const struct pcm_patch *)pcm_drum_b_3_patch_data)
extern const void *pcm_drum_b_4_patch_data;
#define pcm_drum_b_4_patch ((const struct pcm_patch *)pcm_drum_b_4_patch_data)
extern const void *pcm_drum_b_5_patch_data;
#define pcm_drum_b_5_patch ((const struct pcm_patch *)pcm_drum_b_5_patch_data)
extern const void *pcm_drum_b_6_patch_data;
#define pcm_drum_b_6_patch ((const struct pcm_patch *)pcm_drum_b_6_patch_data)
extern const void *pcm_drum_b_7_patch_data;
#define pcm_drum_b_7_patch ((const struct pcm_patch *)pcm_drum_b_7_patch_data)
extern const void *pcm_drum_b_8_patch_data;
#define pcm_drum_b_8_patch ((const struct pcm_patch *)pcm_drum_b_8_patch_data)
extern const void *pcm_drum_b_9_patch_data;
#define pcm_drum_b_9_patch ((const struct pcm_patch *)pcm_drum_b_9_patch_data)
extern const void *pcm_drum_b_a_patch_data;
#define pcm_drum_b_a_patch ((const struct pcm_patch *)pcm_drum_b_a_patch_data)
extern const void *pcm_drum_b_b_patch_data;
#define pcm_drum_b_b_patch ((const struct pcm_patch *)pcm_drum_b_b_patch_data)
extern const void *pcm_drum_b_c_patch_data;
#define pcm_drum_b_c_patch ((const struct pcm_patch *)pcm_drum_b_c_patch_data)
extern const void *pcm_drum_b_d_patch_data;
#define pcm_drum_b_d_patch ((const struct pcm_patch *)pcm_drum_b_d_patch_data)
extern const void *pcm_drum_b_e_patch_data;
#define pcm_drum_b_e_patch ((const struct pcm_patch *)pcm_drum_b_e_patch_data)
extern const void *pcm_drum_b_f_patch_data;
#define pcm_drum_b_f_patch ((const struct pcm_patch *)pcm_drum_b_f_patch_data)

/* the data that only the other revision of the program has: NULL where its assets are not loaded */
extern const void *fm_effect_39_patch_data;
#define fm_effect_39_patch ((const struct fm_patch *)fm_effect_39_patch_data)
extern const void *fm_effect_3b_patch_data;
#define fm_effect_3b_patch ((const struct fm_patch *)fm_effect_3b_patch_data)
extern const void *fm_effect_3c_patch_data;
#define fm_effect_3c_patch ((const struct fm_patch *)fm_effect_3c_patch_data)

/* the functions a number stands for */

extern const channel_handler later_effect_handlers[4];  /* the first step of the FM effects 0x39 to 0x3C, by the number less 0x39 */

extern const channel_handler effect_handlers[56];  /* the first step of each FM effect, 01 to 38, by its number less
                                                      1: start_sound leaves it as the handler of the channel it takes */

extern const channel_handler effect_handlers_2[60];  /* the first step of each sampled effect that sound 0x3F
                                                        starts, by the argument, 0 to 59 */

extern const channel_handler effect_handlers_40[64];  /* the first step of each sampled effect 0x40 to 0x7F, by its
                                                         number less 0x40 */

extern const channel_handler fm_drum_kits[2][16];  /* the first step of each drum of the two FM kits, by the kit less
                                                      1 and the low 4 bits of the note; 0 is no drum */

extern const channel_handler pcm_drum_kits[11][16];  /* the first step of each drum of the 11 sampled kits, by the
                                                        kit less 1 and the low 4 bits of the note; 0 is no drum */

/* how much slower than the passes' own pace each song plays, in thousandths of a pass, by its number less FIRST_SONG */
extern const uint8_t song_slowness[SONGS];
#define STAGE_4_CARD_SLOWNESS 207u /* ... and the effects 2C, 2D and 2E, when the three play */

/* what a byte of a track from E0 on asks for */
#define TRACK_SET_DRUM_KIT 0xE0u
#define TRACK_SET_TEMPO 0xE1u
#define TRACK_SET_INSTRUMENT 0xE2u
#define TRACK_SET_ATTENUATION 0xE3u
#define TRACK_SET_GATE 0xE4u
#define TRACK_HELD_NOTE 0xE5u
#define TRACK_SET_DETUNE 0xE6u
#define TRACK_SET_PITCH_ENVELOPE 0xE7u
#define TRACK_SET_LFO 0xEDu
#define TRACK_SET_LFO_RAMP 0xEEu
#define TRACK_SET_PAN 0xEFu
#define TRACK_JUMP 0xF0u
#define TRACK_JUMP_COUNTED 0xF1u
#define TRACK_LOOP_START 0xF2u
#define TRACK_LOOP_END 0xF3u
#define TRACK_LOOP_2_START 0xF4u
#define TRACK_LOOP_2_END 0xF5u
#define TRACK_CALL_PART 0xF6u
#define TRACK_PART_RETURN 0xF7u
#define TRACK_SET_PRIORITY 0xFEu
#define TRACK_END 0xFFu

/* drums.c: the drum routines: a music note's low nibble on a channel with a drum kit runs one */
void fm_drum_1_1(struct channel *channel);
void fm_drum_1_1_slide(struct channel *channel);
void fm_drum_1_2(struct channel *channel);
void fm_drum_1_2_hold(struct channel *channel);
void fm_drum_1_3(struct channel *channel);
void fm_drum_1_3_hold(struct channel *channel);
void fm_drum_1_4(struct channel *channel);
void fm_drum_1_4_hold(struct channel *channel);
void fm_drum_1_5(struct channel *channel);
void fm_drum_1_5_slide(struct channel *channel);
void fm_drum_1_6(struct channel *channel);
void fm_drum_1_6_slide(struct channel *channel);
void fm_drum_1_7(struct channel *channel);
void fm_drum_1_7_slide(struct channel *channel);
void fm_drum_1_8(struct channel *channel);
void fm_drum_1_8_slide(struct channel *channel);
void fm_drum_1_9(struct channel *channel);
void fm_drum_2_1(struct channel *channel);
void fm_drum_2_1_setup(struct channel *channel);
void fm_drum_2_1_retrigger(struct channel *channel);
void fm_drum_2_1_slide(struct channel *channel);
void fm_drum_2_2(struct channel *channel);
void fm_drum_2_2_setup(struct channel *channel);
void fm_drum_2_2_retrigger(struct channel *channel);
void fm_drum_2_2_slide(struct channel *channel);
void fm_drum_2_3(struct channel *channel);
void fm_drum_2_3_retrigger(struct channel *channel);
void fm_drum_2_3_slide(struct channel *channel);
void fm_drum_2_4(struct channel *channel);
void fm_drum_2_4_retrigger(struct channel *channel);
void fm_drum_2_4_slide(struct channel *channel);
void fm_drum_2_4_random_step(struct channel *channel);
void fm_drum_2_4_random_step_down(struct channel *channel);
void fm_drum_2_4_reverse(struct channel *channel);
void fm_drum_2_4_random_turn(struct channel *channel);
uint8_t fm_drum_2_4_next_random(struct channel *channel);
void fm_drum_2_5(struct channel *channel);
void fm_drum_2_5_retrigger(struct channel *channel);
void fm_drum_2_5_slide(struct channel *channel);
void fm_drum_2_6(struct channel *channel);
void pcm_drum_1_1(struct channel *channel);
void pcm_drum_1_2(struct channel *channel);
void pcm_drum_1_3(struct channel *channel);
void pcm_drum_1_4(struct channel *channel);
void pcm_drum_1_5(struct channel *channel);
void pcm_drum_1_6(struct channel *channel);
void pcm_drum_1_7(struct channel *channel);
void pcm_drum_1_8(struct channel *channel);
void pcm_drum_1_9(struct channel *channel);
void pcm_drum_1_a(struct channel *channel);
void pcm_drum_1_b(struct channel *channel);
void pcm_drum_1_b_note(struct channel *channel);
void pcm_drum_1_b_note_2(struct channel *channel);
void pcm_drum_1_c(struct channel *channel);
void pcm_drum_1_c_note(struct channel *channel);
void pcm_drum_1_c_note_2(struct channel *channel);
void pcm_drum_1_c_note_3(struct channel *channel);
void pcm_drum_1_d(struct channel *channel);
void pcm_drum_1_f(struct channel *channel);
void pcm_drum_2_1(struct channel *channel);
void pcm_drum_2_2(struct channel *channel);
void pcm_drum_2_3(struct channel *channel);
void pcm_drum_2_4(struct channel *channel);
void pcm_drum_2_5(struct channel *channel);
void pcm_drum_2_6(struct channel *channel);
void pcm_drum_2_7(struct channel *channel);
void pcm_drum_2_8(struct channel *channel);
void pcm_drum_2_9(struct channel *channel);
void pcm_drum_2_a(struct channel *channel);
void pcm_drum_2_b(struct channel *channel);
void pcm_drum_2_c(struct channel *channel);
void pcm_drum_2_d(struct channel *channel);
void pcm_drum_2_e(struct channel *channel);
void pcm_drum_2_f(struct channel *channel);
void pcm_drum_3_1(struct channel *channel);
void pcm_drum_3_2(struct channel *channel);
void pcm_drum_3_3(struct channel *channel);
void pcm_drum_3_4(struct channel *channel);
void pcm_drum_3_5(struct channel *channel);
void pcm_drum_3_6(struct channel *channel);
void pcm_drum_3_7(struct channel *channel);
void pcm_drum_3_8(struct channel *channel);
void pcm_drum_3_9(struct channel *channel);
void pcm_drum_3_a(struct channel *channel);
void pcm_drum_3_b(struct channel *channel);
void pcm_drum_3_c(struct channel *channel);
void pcm_drum_3_d(struct channel *channel);
void pcm_drum_3_e(struct channel *channel);
void pcm_drum_3_f(struct channel *channel);
void pcm_drum_4_1(struct channel *channel);
void pcm_drum_4_2(struct channel *channel);
void pcm_drum_4_3(struct channel *channel);
void pcm_drum_4_4(struct channel *channel);
void pcm_drum_4_5(struct channel *channel);
void pcm_drum_4_6(struct channel *channel);
void pcm_drum_4_7(struct channel *channel);
void pcm_drum_4_8(struct channel *channel);
void pcm_drum_4_9(struct channel *channel);
void pcm_drum_4_a(struct channel *channel);
void pcm_drum_4_b(struct channel *channel);
void pcm_drum_4_c(struct channel *channel);
void pcm_drum_4_d(struct channel *channel);
void pcm_drum_4_e(struct channel *channel);
void pcm_drum_4_f(struct channel *channel);
void pcm_drum_5_1(struct channel *channel);
void pcm_drum_5_2(struct channel *channel);
void pcm_drum_5_3(struct channel *channel);
void pcm_drum_5_4(struct channel *channel);
void pcm_drum_5_5(struct channel *channel);
void pcm_drum_5_6(struct channel *channel);
void pcm_drum_5_7(struct channel *channel);
void pcm_drum_5_8(struct channel *channel);
void pcm_drum_5_9(struct channel *channel);
void pcm_drum_5_a(struct channel *channel);
void pcm_drum_5_b(struct channel *channel);
void pcm_drum_5_c(struct channel *channel);
void pcm_drum_5_d(struct channel *channel);
void pcm_drum_5_e(struct channel *channel);
void pcm_drum_5_f(struct channel *channel);
void pcm_drum_6_1(struct channel *channel);
void pcm_drum_6_2(struct channel *channel);
void pcm_drum_6_3(struct channel *channel);
void pcm_drum_6_4(struct channel *channel);
void pcm_drum_6_5(struct channel *channel);
void pcm_drum_6_6(struct channel *channel);
void pcm_drum_6_7(struct channel *channel);
void pcm_drum_6_8(struct channel *channel);
void pcm_drum_6_9(struct channel *channel);
void pcm_drum_6_a(struct channel *channel);
void pcm_drum_6_b(struct channel *channel);
void pcm_drum_6_c(struct channel *channel);
void pcm_drum_6_d(struct channel *channel);
void pcm_drum_6_e(struct channel *channel);
void pcm_drum_6_f(struct channel *channel);
void pcm_drum_7_1(struct channel *channel);
void pcm_drum_7_2(struct channel *channel);
void pcm_drum_7_3(struct channel *channel);
void pcm_drum_7_4(struct channel *channel);
void pcm_drum_7_5(struct channel *channel);
void pcm_drum_7_6(struct channel *channel);
void pcm_drum_7_7(struct channel *channel);
void pcm_drum_7_8(struct channel *channel);
void pcm_drum_7_9(struct channel *channel);
void pcm_drum_7_a(struct channel *channel);
void pcm_drum_7_b(struct channel *channel);
void pcm_drum_7_c(struct channel *channel);
void pcm_drum_7_d(struct channel *channel);
void pcm_drum_7_e(struct channel *channel);
void pcm_drum_7_f(struct channel *channel);
void pcm_drum_8_1(struct channel *channel);
void pcm_drum_8_2(struct channel *channel);
void pcm_drum_8_3(struct channel *channel);
void pcm_drum_8_4(struct channel *channel);
void pcm_drum_8_5(struct channel *channel);
void pcm_drum_8_6(struct channel *channel);
void pcm_drum_8_7(struct channel *channel);
void pcm_drum_8_8(struct channel *channel);
void pcm_drum_8_9(struct channel *channel);
void pcm_drum_8_a(struct channel *channel);
void pcm_drum_8_b(struct channel *channel);
void pcm_drum_8_c(struct channel *channel);
void pcm_drum_8_d(struct channel *channel);
void pcm_drum_8_e(struct channel *channel);
void pcm_drum_8_f(struct channel *channel);
void pcm_drum_9_1(struct channel *channel);
void pcm_drum_9_2(struct channel *channel);
void pcm_drum_9_3(struct channel *channel);
void pcm_drum_9_4(struct channel *channel);
void pcm_drum_9_5(struct channel *channel);
void pcm_drum_9_6(struct channel *channel);
void pcm_drum_9_7(struct channel *channel);
void pcm_drum_9_8(struct channel *channel);
void pcm_drum_9_9(struct channel *channel);
void pcm_drum_9_a(struct channel *channel);
void pcm_drum_9_b(struct channel *channel);
void pcm_drum_9_c(struct channel *channel);
void pcm_drum_9_d(struct channel *channel);
void pcm_drum_9_e(struct channel *channel);
void pcm_drum_a_1(struct channel *channel);
void pcm_drum_a_2(struct channel *channel);
void pcm_drum_a_3(struct channel *channel);
void pcm_drum_a_4(struct channel *channel);
void pcm_drum_a_5(struct channel *channel);
void pcm_drum_a_6(struct channel *channel);
void pcm_drum_a_7(struct channel *channel);
void pcm_drum_a_8(struct channel *channel);
void pcm_drum_a_9(struct channel *channel);
void pcm_drum_a_a(struct channel *channel);
void pcm_drum_a_b(struct channel *channel);
void pcm_drum_a_c(struct channel *channel);
void pcm_drum_a_d(struct channel *channel);
void pcm_drum_a_e(struct channel *channel);
void pcm_drum_a_f(struct channel *channel);
void pcm_drum_b_1(struct channel *channel);
void pcm_drum_b_2(struct channel *channel);
void pcm_drum_b_3(struct channel *channel);
void pcm_drum_b_4(struct channel *channel);
void pcm_drum_b_5(struct channel *channel);
void pcm_drum_b_6(struct channel *channel);
void pcm_drum_b_7(struct channel *channel);
void pcm_drum_b_8(struct channel *channel);
void pcm_drum_b_9(struct channel *channel);
void pcm_drum_b_a(struct channel *channel);
void pcm_drum_b_b(struct channel *channel);
void pcm_drum_b_c(struct channel *channel);
void pcm_drum_b_d(struct channel *channel);
void pcm_drum_b_e(struct channel *channel);
void pcm_drum_b_f(struct channel *channel);

/* fm_effects.c: the synthesizer's effects (sounds 01-38), each a chain of handlers its channel runs one pass at a time */
void fm_effect_02(struct channel *channel);
void fm_effect_02_delay(struct channel *channel);
void fm_effect_01(struct channel *channel);
void fm_effect_01_retrigger(struct channel *channel);
void fm_effect_01_pitch(struct channel *channel);
bool fm_effect_01_move_pitch(int16_t step, struct channel *channel);
void fm_effect_04(struct channel *channel);
void fm_effect_04_delay(struct channel *channel);
void fm_effect_03(struct channel *channel);
void fm_effect_03_pitch(struct channel *channel);
void fm_effect_03_move_pitch(int16_t step, struct channel *channel);
void fm_effect_06(struct channel *channel);
void fm_effect_06_delay(struct channel *channel);
void fm_effect_05(struct channel *channel);
void fm_effect_05_note(struct channel *channel);
void fm_effect_05_retrigger(struct channel *channel);
void fm_effect_05_slide(struct channel *channel);
void fm_effect_07(struct channel *channel);
void fm_effect_07_slide(struct channel *channel);
void fm_effect_09(struct channel *channel);
void fm_effect_09_delay(struct channel *channel);
void fm_effect_08(struct channel *channel);
void fm_effect_08_retrigger(struct channel *channel);
void fm_effect_08_hold(struct channel *channel);
void fm_effect_0d(struct channel *channel);
void fm_effect_0d_delay(struct channel *channel);
void fm_effect_0c(struct channel *channel);
void fm_effect_0c_retrigger(struct channel *channel);
void fm_effect_0c_retrigger_2(struct channel *channel);
void fm_effect_0c_hold(struct channel *channel);
void fm_effect_0c_move_pitch(int16_t step, struct channel *channel);
void fm_effect_0e(struct channel *channel);
void fm_effect_0e_pitch(struct channel *channel);
void fm_effect_0e_pitch_2(struct channel *channel);
void fm_effect_0e_round(struct channel *channel);
void fm_effect_0e_pitch_3(struct channel *channel);
bool fm_effect_0e_move_pitch(int16_t step, struct channel *channel);
void fm_effect_0f(struct channel *channel);
void fm_effect_0f_slide(struct channel *channel);
void fm_effect_10(struct channel *channel);
void fm_effect_10_slide(struct channel *channel);
void fm_effect_11(struct channel *channel);
void fm_effect_11_pitch(struct channel *channel);
void fm_effect_11_move_pitch(int16_t step, struct channel *channel);
void fm_effect_12(struct channel *channel);
void fm_effect_12_delay(struct channel *channel);
void fm_effect_12_slide(struct channel *channel);
void fm_effect_13(struct channel *channel);
void fm_effect_13_slide(struct channel *channel);
void fm_effect_13_hold(struct channel *channel);
void fm_effect_13_fall(struct channel *channel);
void fm_effect_14(struct channel *channel);
void fm_effect_14_slide(struct channel *channel);
void fm_effect_14_hold(struct channel *channel);
void fm_effect_15(struct channel *channel);
void fm_effect_15_note(struct channel *channel);
void fm_effect_15_slide(struct channel *channel);
void fm_effect_17(struct channel *channel);
void fm_effect_17_delay(struct channel *channel);
void fm_effect_16(struct channel *channel);
void fm_effect_16_pitch(struct channel *channel);
void fm_effect_16_move_pitch(int16_t step, struct channel *channel);
void fm_effect_18(struct channel *channel);
void fm_effect_18_slide(struct channel *channel);
void fm_effect_19(struct channel *channel);
void fm_effect_19_retrigger(struct channel *channel);
void fm_effect_19_slide(struct channel *channel);
void fm_effect_1a(struct channel *channel);
void fm_effect_1a_retrigger(struct channel *channel);
void fm_effect_1a_slide(struct channel *channel);
void fm_effect_1b(struct channel *channel);
void fm_effect_1b_pitch(struct channel *channel);
void fm_effect_1b_pitch_2(struct channel *channel);
bool fm_effect_1b_move_pitch(int16_t step, struct channel *channel);
void fm_effect_1c(struct channel *channel);
void fm_effect_1c_pitch(struct channel *channel);
void fm_effect_1c_pitch_2(struct channel *channel);
void fm_effect_1c_round(struct channel *channel);
void fm_effect_1c_pitch_3(struct channel *channel);
bool fm_effect_1c_move_pitch(int16_t step, struct channel *channel);
void fm_effect_1d(struct channel *channel);
void fm_effect_1d_pitch(struct channel *channel);
void fm_effect_1d_pitch_2(struct channel *channel);
void fm_effect_1d_pitch_3(struct channel *channel);
bool fm_effect_1d_move_pitch(int16_t step, struct channel *channel);
void fm_effect_1e(struct channel *channel);
void fm_effect_1e_slide(struct channel *channel);
void fm_effect_1f(struct channel *channel);
void fm_effect_1f_retrigger(struct channel *channel);
void fm_effect_1f_end(struct channel *channel);
void fm_effect_20(struct channel *channel);
void fm_effect_20_pitch(struct channel *channel);
void fm_effect_20_pitch_2(struct channel *channel);
bool fm_effect_20_move_pitch(int16_t step, struct channel *channel);
void fm_effect_21(struct channel *channel);
void fm_effect_21_end(struct channel *channel);
void fm_effect_22(struct channel *channel);
void fm_effect_22_slide(struct channel *channel);
void fm_effect_23(struct channel *channel);
void fm_effect_23_retrigger(struct channel *channel);
void fm_effect_23_slide(struct channel *channel);
void fm_effect_24(struct channel *channel);
void fm_effect_24_retrigger(struct channel *channel);
void fm_effect_24_hold(struct channel *channel);
void fm_effect_25(struct channel *channel);
void fm_effect_25_note(struct channel *channel);
void fm_effect_25_retrigger(struct channel *channel);
void fm_effect_25_hold(struct channel *channel);
void fm_effect_26(struct channel *channel);
void fm_effect_26_transpose(struct channel *channel);
void fm_effect_26_slide(struct channel *channel);
void fm_effect_26_pitch(struct channel *channel);
bool fm_effect_26_move_pitch(struct channel *channel);
void fm_effect_27(struct channel *channel);
void fm_effect_27_retrigger(struct channel *channel);
void fm_effect_27_hold(struct channel *channel);
void fm_effect_28(struct channel *channel);
void fm_effect_28_slide(struct channel *channel);
void fm_effect_29(struct channel *channel);
void fm_effect_29_pitch(struct channel *channel);
void fm_effect_29_setup(struct channel *channel);
void fm_effect_29_slide(struct channel *channel);
bool fm_effect_29_move_pitch(int16_t step, struct channel *channel);
void fm_effect_2b(struct channel *channel);
void fm_effect_2b_delay(struct channel *channel);
void fm_effect_2a(struct channel *channel);
void fm_effect_2a_retrigger(struct channel *channel);
void fm_effect_2a_retrigger_2(struct channel *channel);
void fm_effect_2a_hold(struct channel *channel);
void fm_effect_2a_move_pitch(int16_t step, struct channel *channel);
void fm_effect_2c(struct channel *channel);
void fm_effect_2c_retrigger(struct channel *channel);
void fm_effect_2c_step_up(struct channel *channel);
void fm_effect_2c_step_down(struct channel *channel);
void fm_effect_2c_transpose(int16_t step, struct channel *channel);
void fm_effect_2c_play(struct channel *channel);
void fm_effect_2c_set_pitch(uint16_t pitch, struct channel *channel);
void fm_effect_2d(struct channel *channel);
void fm_effect_2d_note(struct channel *channel);
void fm_effect_2d_retrigger(struct channel *channel);
void fm_effect_2d_step_up(struct channel *channel);
void fm_effect_2d_step_down(struct channel *channel);
void fm_effect_2d_transpose(int16_t step, struct channel *channel);
void fm_effect_2d_play(struct channel *channel);
void fm_effect_2d_set_pitch(uint16_t pitch, struct channel *channel);
void fm_effect_2e(struct channel *channel);
void fm_effect_2e_note(struct channel *channel);
void fm_effect_2e_retrigger(struct channel *channel);
void fm_effect_2e_step_up(struct channel *channel);
void fm_effect_2e_step_down(struct channel *channel);
void fm_effect_2e_transpose(int16_t step, struct channel *channel);
void fm_effect_2e_play(struct channel *channel);
void fm_effect_2e_set_pitch(uint16_t pitch, struct channel *channel);
void fm_effect_2f(struct channel *channel);
void fm_effect_2f_retrigger(struct channel *channel);
void fm_effect_2f_slide(struct channel *channel);
void fm_effect_32(struct channel *channel);
void fm_effect_32_delay(struct channel *channel);
void fm_effect_31(struct channel *channel);
void fm_effect_31_delay(struct channel *channel);
void fm_effect_30(struct channel *channel);
void fm_effect_30_retrigger(struct channel *channel);
void fm_effect_30_retrigger_2(struct channel *channel);
void fm_effect_33(struct channel *channel);
void fm_effect_33_retrigger(struct channel *channel);
void fm_effect_33_retrigger_2(struct channel *channel);
void fm_effect_34(struct channel *channel);
void fm_effect_34_setup(struct channel *channel);
void fm_effect_34_retrigger(struct channel *channel);
void fm_effect_34_slide(struct channel *channel);
void fm_effect_35(struct channel *channel);
void fm_effect_35_note(struct channel *channel);
void fm_effect_35_setup(struct channel *channel);
void fm_effect_35_retrigger(struct channel *channel);
void fm_effect_35_slide(struct channel *channel);
void fm_effect_36(struct channel *channel);
void fm_effect_36_retrigger(struct channel *channel);
void fm_effect_36_slide(struct channel *channel);
void fm_effect_37(struct channel *channel);
void fm_effect_37_retrigger(struct channel *channel);
void fm_effect_37_slide(struct channel *channel);
void fm_effect_38(struct channel *channel);
void fm_effect_38_retrigger(struct channel *channel);
void fm_effect_38_slide(struct channel *channel);

/* music.c: the music: a song's tracks, their notes and commands, the pitch envelope, the gate, the fade's volume */
void start_music_track(const uint8_t *track, struct channel *channel, uint8_t song);
void stop_music_channel(struct channel *channel);
void music_tick(struct channel *channel);
void music_play_note(uint8_t note, struct channel *channel);
void music_pitch_envelope_1(struct channel *channel);
void music_pitch_envelope_2(struct channel *channel);
void music_pitch_envelope_3(struct channel *channel);
void music_pitch_envelope_4(struct channel *channel);
void music_note_tick(struct channel *channel);
bool add_note_length(uint8_t step, struct channel *channel);
void set_note_gate(struct channel *channel);
void update_music_attenuation(struct channel *channel);
void set_music_attenuation(struct channel *channel, uint8_t music_attenuation);
uint8_t next_track_byte(struct channel *channel);
void drum_done(struct channel *channel);

/* pcm_effects.c: the sampler's effects (sounds 40-7F, and 3F by its argument) */
void pcm_effect_3f_00(struct channel *channel);
void pcm_effect_3f_00_wait_sample(struct channel *channel);
void pcm_effect_3f_01(struct channel *channel);
void pcm_effect_3f_01_wait_sample(struct channel *channel);
void pcm_effect_3f_02(struct channel *channel);
void pcm_effect_3f_02_wait_sample(struct channel *channel);
void pcm_effect_3f_03(struct channel *channel);
void pcm_effect_3f_03_wait_sample(struct channel *channel);
void pcm_effect_3f_04(struct channel *channel);
void pcm_effect_3f_04_wait_sample(struct channel *channel);
void pcm_effect_3f_05(struct channel *channel);
void pcm_effect_3f_05_wait_sample(struct channel *channel);
void pcm_effect_3f_06(struct channel *channel);
void pcm_effect_3f_06_wait_sample(struct channel *channel);
void pcm_effect_3f_07(struct channel *channel);
void pcm_effect_3f_07_wait_sample(struct channel *channel);
void pcm_effect_3f_08(struct channel *channel);
void pcm_effect_3f_08_wait_sample(struct channel *channel);
void pcm_effect_3f_09(struct channel *channel);
void pcm_effect_3f_09_wait_sample(struct channel *channel);
void pcm_effect_3f_0a(struct channel *channel);
void pcm_effect_3f_0a_wait_sample(struct channel *channel);
void pcm_effect_3f_0b(struct channel *channel);
void pcm_effect_3f_0b_wait_sample(struct channel *channel);
void pcm_effect_3f_0c(struct channel *channel);
void pcm_effect_3f_0c_wait_sample(struct channel *channel);
void pcm_effect_3f_0d(struct channel *channel);
void pcm_effect_3f_0d_wait_sample(struct channel *channel);
void pcm_effect_3f_0e(struct channel *channel);
void pcm_effect_3f_0e_wait_sample(struct channel *channel);
void pcm_effect_3f_0f(struct channel *channel);
void pcm_effect_3f_0f_wait_sample(struct channel *channel);
void pcm_effect_3f_10(struct channel *channel);
void pcm_effect_3f_10_wait_sample(struct channel *channel);
void pcm_effect_3f_11(struct channel *channel);
void pcm_effect_3f_11_wait_sample(struct channel *channel);
void pcm_effect_3f_12(struct channel *channel);
void pcm_effect_3f_12_wait_sample(struct channel *channel);
void pcm_effect_3f_13(struct channel *channel);
void pcm_effect_3f_13_wait_sample(struct channel *channel);
void pcm_effect_3f_14(struct channel *channel);
void pcm_effect_3f_14_wait_sample(struct channel *channel);
void pcm_effect_3f_15(struct channel *channel);
void pcm_effect_3f_15_wait_sample(struct channel *channel);
void pcm_effect_3f_16(struct channel *channel);
void pcm_effect_3f_16_wait_sample(struct channel *channel);
void pcm_effect_3f_17(struct channel *channel);
void pcm_effect_3f_17_wait_sample(struct channel *channel);
void pcm_effect_3f_18(struct channel *channel);
void pcm_effect_3f_18_wait_sample(struct channel *channel);
void pcm_effect_3f_19(struct channel *channel);
void pcm_effect_3f_19_wait_sample(struct channel *channel);
void pcm_effect_3f_1a(struct channel *channel);
void pcm_effect_3f_1a_wait_sample(struct channel *channel);
void pcm_effect_3f_1b(struct channel *channel);
void pcm_effect_3f_1b_wait_sample(struct channel *channel);
void pcm_effect_3f_1c(struct channel *channel);
void pcm_effect_3f_1c_wait_sample(struct channel *channel);
void pcm_effect_3f_1d(struct channel *channel);
void pcm_effect_3f_1d_wait_sample(struct channel *channel);
void pcm_effect_3f_1e(struct channel *channel);
void pcm_effect_3f_1e_wait_sample(struct channel *channel);
void pcm_effect_3f_1f(struct channel *channel);
void pcm_effect_3f_1f_wait_sample(struct channel *channel);
void pcm_effect_3f_20(struct channel *channel);
void pcm_effect_3f_20_wait_sample(struct channel *channel);
void pcm_effect_3f_21(struct channel *channel);
void pcm_effect_3f_21_wait_sample(struct channel *channel);
void pcm_effect_3f_22(struct channel *channel);
void pcm_effect_3f_22_wait_sample(struct channel *channel);
void pcm_effect_3f_23(struct channel *channel);
void pcm_effect_3f_23_wait_sample(struct channel *channel);
void pcm_effect_3f_24(struct channel *channel);
void pcm_effect_3f_24_wait_sample(struct channel *channel);
void pcm_effect_3f_25(struct channel *channel);
void pcm_effect_3f_25_wait_sample(struct channel *channel);
void pcm_effect_3f_26(struct channel *channel);
void pcm_effect_3f_26_wait_sample(struct channel *channel);
void pcm_effect_3f_27(struct channel *channel);
void pcm_effect_3f_27_wait_sample(struct channel *channel);
void pcm_effect_3f_28(struct channel *channel);
void pcm_effect_3f_28_wait_sample(struct channel *channel);
void pcm_effect_3f_29(struct channel *channel);
void pcm_effect_3f_29_wait_sample(struct channel *channel);
void pcm_effect_3f_2a(struct channel *channel);
void pcm_effect_3f_2a_wait_sample(struct channel *channel);
void pcm_effect_3f_2b(struct channel *channel);
void pcm_effect_3f_2b_wait_sample(struct channel *channel);
void pcm_effect_3f_2c(struct channel *channel);
void pcm_effect_3f_2c_wait_sample(struct channel *channel);
void pcm_effect_3f_2d(struct channel *channel);
void pcm_effect_3f_2d_wait_sample(struct channel *channel);
void pcm_effect_3f_2e(struct channel *channel);
void pcm_effect_3f_2e_wait_sample(struct channel *channel);
void pcm_effect_3f_2f(struct channel *channel);
void pcm_effect_3f_30(struct channel *channel);
void pcm_effect_3f_30_wait_sample(struct channel *channel);
void pcm_effect_3f_31(struct channel *channel);
void pcm_effect_3f_31_wait_sample(struct channel *channel);
void pcm_effect_3f_32(struct channel *channel);
void pcm_effect_3f_32_wait_sample(struct channel *channel);
void pcm_effect_3f_33(struct channel *channel);
void pcm_effect_3f_33_wait_sample(struct channel *channel);
void pcm_effect_3f_34(struct channel *channel);
void pcm_effect_3f_34_wait_sample(struct channel *channel);
void pcm_effect_3f_35(struct channel *channel);
void pcm_effect_3f_35_wait_sample(struct channel *channel);
void pcm_effect_3f_36(struct channel *channel);
void pcm_effect_3f_36_wait_sample(struct channel *channel);
void pcm_effect_3f_37(struct channel *channel);
void pcm_effect_3f_37_wait_sample(struct channel *channel);
void pcm_effect_3f_38(struct channel *channel);
void pcm_effect_3f_38_wait_sample(struct channel *channel);
void set_attenuation_stop_at_7f(struct channel *channel, uint8_t attenuation);
void pcm_effect_3f_39(struct channel *channel);
void pcm_effect_3f_39_wait_sample(struct channel *channel);
void pcm_effect_3f_3a(struct channel *channel);
void pcm_effect_3f_3a_wait_sample(struct channel *channel);
void pcm_effect_3f_3b(struct channel *channel);
void pcm_effect_3f_3b_wait_sample(struct channel *channel);
void pcm_effect_42(struct channel *channel);
void pcm_effect_41(struct channel *channel);
void pcm_effect_40(struct channel *channel);
void pcm_jingle_start(const uint16_t *notes, struct channel *channel);
void pcm_jingle_next_note(struct channel *channel);
void pcm_jingle_rest(struct channel *channel);
bool pcm_jingle_count(struct channel *channel);
void pcm_effect_43(struct channel *channel);
void pcm_effect_43_wait_sample(struct channel *channel);
void pcm_effect_44(struct channel *channel);
void pcm_effect_44_wait_sample(struct channel *channel);
void pcm_effect_45(struct channel *channel);
void pcm_effect_45_wait_sample(struct channel *channel);
void pcm_effect_46(struct channel *channel);
void pcm_effect_46_retrigger(struct channel *channel);
void pcm_effect_47(struct channel *channel);
void pcm_effect_47_wait_sample(struct channel *channel);
void pcm_effect_48(struct channel *channel);
void pcm_effect_48_wait_sample(struct channel *channel);
void pcm_effect_49(struct channel *channel);
void pcm_effect_49_wait_sample(struct channel *channel);
void pcm_effect_4a(struct channel *channel);
void pcm_effect_4a_wait_sample(struct channel *channel);
void pcm_effect_4b(struct channel *channel);
void pcm_effect_4b_wait_sample(struct channel *channel);
void pcm_effect_4c(struct channel *channel);
void pcm_effect_4c_wait_sample(struct channel *channel);
void pcm_effect_4d(struct channel *channel);
void pcm_effect_4d_wait_sample(struct channel *channel);
void pcm_effect_4e(struct channel *channel);
void pcm_effect_4e_wait_sample(struct channel *channel);
void pcm_effect_4f(struct channel *channel);
void pcm_effect_4f_wait_sample(struct channel *channel);
void pcm_effect_50(struct channel *channel);
void pcm_effect_50_fade(struct channel *channel);
void pcm_effect_50_wait_sample(struct channel *channel);
void pcm_effect_51(struct channel *channel);
void pcm_effect_51_wait_sample(struct channel *channel);
void pcm_effect_52(struct channel *channel);
void pcm_effect_52_delay(struct channel *channel);
void pcm_effect_52_hold(struct channel *channel);
void pcm_effect_53(struct channel *channel);
void pcm_effect_53_wait_sample(struct channel *channel);
void pcm_effect_54(struct channel *channel);
void pcm_effect_54_move_pan(struct channel *channel);
void pcm_effect_54_wait_sample(struct channel *channel);
void pcm_effect_55(struct channel *channel);
void pcm_effect_55_wait_sample(struct channel *channel);
void pcm_effect_56(struct channel *channel);
void pcm_effect_56_retrigger(struct channel *channel);
void pcm_effect_56_retrigger_2(struct channel *channel);
void pcm_effect_56_wait_sample(struct channel *channel);
void pcm_effect_57(struct channel *channel);
void pcm_effect_57_retrigger(struct channel *channel);
void pcm_effect_57_note(struct channel *channel);
void pcm_effect_57_wait_sample(struct channel *channel);
bool pcm_effect_57_update(struct channel *channel);
void pcm_effect_58(struct channel *channel);
void pcm_effect_58_retrigger(struct channel *channel);
void pcm_effect_59(struct channel *channel);
void pcm_effect_59_wait_sample(struct channel *channel);
void pcm_effect_5a(struct channel *channel);
void pcm_effect_5a_wait_sample(struct channel *channel);
void pcm_effect_5b(struct channel *channel);
void pcm_effect_5b_wait_sample(struct channel *channel);
void pcm_effect_5c(struct channel *channel);
void pcm_effect_5c_delay(struct channel *channel);
void pcm_effect_5c_hold(struct channel *channel);
void pcm_effect_5d(struct channel *channel);
void pcm_effect_5d_delay(struct channel *channel);
void pcm_effect_5d_hold(struct channel *channel);
void pcm_effect_5e(struct channel *channel);
void pcm_effect_5e_wait_sample(struct channel *channel);
void pcm_effect_5f(struct channel *channel);
void pcm_effect_5f_wait_sample(struct channel *channel);
void pcm_effect_60(struct channel *channel);
void pcm_effect_60_wait_sample(struct channel *channel);
void pcm_effect_61(struct channel *channel);
void pcm_effect_61_wait_sample(struct channel *channel);
void pcm_effect_62(struct channel *channel);
void pcm_effect_62_wait_sample(struct channel *channel);
void pcm_effect_63(struct channel *channel);
void pcm_effect_63_wait_sample(struct channel *channel);
void pcm_effect_64(struct channel *channel);
void pcm_effect_64_wait_sample(struct channel *channel);
void pcm_effect_65(struct channel *channel);
void pcm_effect_65_wait_sample(struct channel *channel);
void pcm_effect_66(struct channel *channel);
void pcm_effect_66_wait_sample(struct channel *channel);
void pcm_effect_67(struct channel *channel);
void pcm_effect_67_wait_sample(struct channel *channel);
void pcm_effect_68(struct channel *channel);
void pcm_effect_68_wait_sample(struct channel *channel);
void pcm_effect_69(struct channel *channel);
void pcm_effect_69_wait_sample(struct channel *channel);
void pcm_effect_6a(struct channel *channel);
void pcm_effect_6a_wait_sample(struct channel *channel);
void pcm_effect_6b(struct channel *channel);
void pcm_effect_6b_wait_sample(struct channel *channel);
void pcm_effect_6c(struct channel *channel);
void pcm_effect_6c_wait_sample(struct channel *channel);
void pcm_effect_6d(struct channel *channel);
void pcm_effect_6d_wait_sample(struct channel *channel);
void pcm_effect_6e(struct channel *channel);
void pcm_effect_6e_wait_sample(struct channel *channel);
void pcm_effect_6f(struct channel *channel);
void pcm_effect_6f_wait_sample(struct channel *channel);
void pcm_effect_70(struct channel *channel);
void pcm_effect_70_wait_sample(struct channel *channel);
void pcm_effect_71(struct channel *channel);
void pcm_effect_71_wait_sample(struct channel *channel);
void pcm_effect_72(struct channel *channel);
void pcm_effect_72_wait_sample(struct channel *channel);
void pcm_effect_73(struct channel *channel);
void pcm_effect_73_wait_sample(struct channel *channel);
void pcm_effect_74(struct channel *channel);
void pcm_effect_74_wait_sample(struct channel *channel);
void pcm_effect_75(struct channel *channel);
void pcm_effect_75_wait_sample(struct channel *channel);
void pcm_effect_76(struct channel *channel);
void pcm_effect_76_wait_sample(struct channel *channel);
void pcm_effect_77(struct channel *channel);
void pcm_effect_77_delay(struct channel *channel);
void pcm_effect_77_hold(struct channel *channel);
void pcm_effect_78(struct channel *channel);
void pcm_effect_79(struct channel *channel);
void pcm_effect_79_wait_sample(struct channel *channel);
void pcm_effect_7a(struct channel *channel);
void pcm_effect_7a_fade_in(struct channel *channel);
void pcm_effect_7a_delay(struct channel *channel);
void pcm_effect_7a_fade_out(struct channel *channel);
void pcm_effect_7a_replay(struct channel *channel);
void pcm_effect_7b(struct channel *channel);
void pcm_effect_7b_wait_sample(struct channel *channel);
void pcm_effect_7c(struct channel *channel);
void pcm_effect_7c_fade_in(struct channel *channel);
void pcm_effect_7c_delay(struct channel *channel);
void pcm_effect_7c_fade_out(struct channel *channel);
void pcm_effect_7c_replay(struct channel *channel);
void pcm_effect_7d(struct channel *channel);
void pcm_effect_7d_wait_sample(struct channel *channel);
void pcm_effect_7e(struct channel *channel);
void pcm_effect_7e_delay(struct channel *channel);
void pcm_effect_7e_fade_out(struct channel *channel);
void pcm_effect_7e_replay(struct channel *channel);
void pcm_effect_7f(struct channel *channel);
void pcm_effect_7f_retrigger(struct channel *channel);
void pcm_effect_7f_set_attenuation(struct channel *channel);

/* later_effects.c: the four effects that the 2 players versions have more (sounds 39-3C) */
bool has_later_effects(void);
void fm_effect_39(struct channel *channel);
void fm_effect_39_sound(struct channel *channel);
void fm_effect_39_retrigger(struct channel *channel);
void fm_effect_39_slide(struct channel *channel);
void fm_effect_3a(struct channel *channel);
void fm_effect_3a_delay(struct channel *channel);
void fm_effect_3b(struct channel *channel);
void fm_effect_3b_retrigger(struct channel *channel);
void fm_effect_3b_slide(struct channel *channel);
void fm_effect_3c(struct channel *channel);
void fm_effect_3c_retrigger(struct channel *channel);
void fm_effect_3c_slide(struct channel *channel);

/* main.c: the sounds the game asks for, the start of a song and of an effect, and the passes */
void ask_sound(uint8_t sound, uint8_t argument);
void start_sound(uint8_t sound);
void stop_all_channels(void);
void stop_music(void);
void start_song(uint8_t song);
uint8_t song_playing(void);
void start_fade(uint8_t period);
void stop_fade(void);
void sound_start(void);
void run_channel(struct channel *channel);
void run_pcm_channel(struct channel *channel);
void sound_pass(void);
uint32_t sound_pass_time(void);

/* voices.c: what the channels' voices are told: instruments, volumes, pitches, keys, the vibrato and the pan */
void stop_channel(struct channel *channel);
void set_channel_handler(channel_handler handler, struct channel *channel);
void channel_idle(struct channel *channel);
void load_patch(const struct fm_patch *patch, struct channel *channel);
void pcm_load_patch(const struct pcm_patch *patch, struct channel *channel);
void set_attenuation(struct channel *channel, uint8_t attenuation);
void update_volume(struct channel *channel);
uint8_t write_operator_level(uint8_t operator_number, uint8_t carriers, struct channel *channel, uint8_t level);
void pcm_update_volume(struct channel *channel);
void set_pitch(uint16_t pitch, struct channel *channel);
void key_on(struct channel *channel);
void pcm_key_on(struct channel *channel);
void key_off(struct channel *channel);
void fast_release(struct channel *channel);
void set_lfo_pm_depth(uint8_t depth);
void set_lfo_am_depth(uint8_t depth);
void set_channel_pm_sensitivity(struct channel *channel, uint8_t sensitivity);
void set_channel_am_sensitivity(struct channel *channel, uint8_t sensitivity);
void set_lfo_frequency(uint8_t frequency);
void set_lfo_waveform(uint8_t waveform);
void set_pan(struct channel *channel, uint8_t pan);
bool pcm_voice_ended(struct channel *channel);

#endif
