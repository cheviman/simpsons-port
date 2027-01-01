/**
 *    Name:        fm_effects.c
 *    Description: the synthesizer's effects (sounds 01-38), each a chain of handlers its channel runs one pass at a time
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    01-01-2027
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (Konami, 1991): its sound, decompiled into C by
 *    tools/decompile_sound.py with the names of sound_symbols.txt.
 */
#include "sound.h"

/* Effect 01's sound after 48 passes. */
void fm_effect_02(struct channel *channel)
{
	channel->count = 0x30;
	set_channel_handler(fm_effect_02_delay, channel);
}

/* Counts down the 48 passes, then starts effect 01 (fm_effect_01). */
void fm_effect_02_delay(struct channel *channel)
{
	channel->count--;
	if (channel->count != 0)
		return;
	fm_effect_01(channel);
}

/* Loads fm_effect_01_patch and keys on pitch 0x600, for 42 rounds of 32 passes that climb
   (fm_effect_01_retrigger) and then 42 that fall (fm_effect_01_pitch). */
void fm_effect_01(struct channel *channel)
{
	load_patch(fm_effect_01_patch, channel);
	channel->pitch = 0x600;
	set_pitch(0x600, channel);
	key_on(channel);
	channel->count = 0x2A;
	channel->timer = 0x20;
	set_channel_handler(fm_effect_01_retrigger, channel);
}

/* The climbing half: the pitch an eighth of a semitone higher each pass; after each 32 passes it drops 3
   1/4 semitones, so that each round starts 3/4 of a semitone above the last. After 42 rounds the note is
   keyed off and on again for the falling half (fm_effect_01_pitch). */
void fm_effect_01_retrigger(struct channel *channel)
{
	if (!fm_effect_01_move_pitch(8, channel))
		return;
	fm_effect_01_move_pitch(-0xD0, channel);
	channel->timer = 0x20;
	channel->count--;
	if (channel->count != 0)
		return;
	key_off(channel);
	key_on(channel);
	channel->count = 0x2A;
	channel->timer = 0x20;
	set_channel_handler(fm_effect_01_pitch, channel);
}

/* The falling half, the mirror of the climbing one: an eighth of a semitone lower each pass and 3 1/4
   semitones up after each 32, for 42 rounds; then stop_channel. */
void fm_effect_01_pitch(struct channel *channel)
{
	if (!fm_effect_01_move_pitch(-8, channel))
		return;
	fm_effect_01_move_pitch(0xD0, channel);
	channel->timer = 0x20;
	channel->count--;
	if (channel->count != 0)
		return;
	stop_channel(channel);
}

/* Adds the step to the pitch and sets it; counts the timer down and tells whether it ran out. */
bool fm_effect_01_move_pitch(int16_t step, struct channel *channel)
{
	channel->pitch += step;
	set_pitch(channel->pitch, channel);
	channel->timer--;
	return channel->timer == 0;
}

/* Effect 03's sound after 16 passes. */
void fm_effect_04(struct channel *channel)
{
	channel->count = 0x10;
	set_channel_handler(fm_effect_04_delay, channel);
}

/* Counts down the 16 passes, then starts effect 03 (fm_effect_03). */
void fm_effect_04_delay(struct channel *channel)
{
	channel->count--;
	if (channel->count != 0)
		return;
	fm_effect_03(channel);
}

/* Loads fm_effect_03_patch and keys on pitch F00, for 16 rounds of 32 passes (fm_effect_03_pitch). */
void fm_effect_03(struct channel *channel)
{
	load_patch(fm_effect_03_patch, channel);
	channel->pitch = 0xF00;
	set_pitch(0xF00, channel);
	key_on(channel);
	channel->count = 0x10;
	channel->timer = 0x20;
	channel->rounds = 0;
	set_channel_handler(fm_effect_03_pitch, channel);
}

/* Each pass the pitch an eighth of a semitone lower; after each 32 passes it jumps 2 3/4 semitones up,
   so that each round starts 1 1/4 semitones below the last; after 16 rounds stop_channel. */
void fm_effect_03_pitch(struct channel *channel)
{
	fm_effect_03_move_pitch(-8, channel);
	channel->timer--;
	if (channel->timer != 0)
		return;
	channel->timer = 0x20;
	fm_effect_03_move_pitch(0xB0, channel);
	channel->count--;
	if (channel->count != 0)
		return;
	stop_channel(channel);
}

/* Adds the step to the pitch and sets it. */
void fm_effect_03_move_pitch(int16_t step, struct channel *channel)
{
	channel->pitch += step;
	set_pitch(channel->pitch, channel);
}

/* Effect 05's notes after 112 passes, from attenuation 32 (then 56, 80 and 104). */
void fm_effect_06(struct channel *channel)
{
	channel->effect_attenuation = 0x20;
	set_attenuation(channel, 0x20);
	channel->count = 0x70;
	set_channel_handler(fm_effect_06_delay, channel);
}

/* Counts down the 112 passes, then effect 05's notes (fm_effect_05_note). */
void fm_effect_06_delay(struct channel *channel)
{
	channel->count--;
	if (channel->count != 0)
		return;
	fm_effect_05_note(channel);
}

/* Four notes, at the attenuation start_sound leaves (0) and then at attenuations 48, 72 and 96
   (fm_effect_05_note, the attenuation set at 24). */
void fm_effect_05(struct channel *channel)
{
	channel->effect_attenuation = 0x18;
	fm_effect_05_note(channel);
}

/* Loads fm_effect_05_patch, then the note four times (fm_effect_05_retrigger). */
void fm_effect_05_note(struct channel *channel)
{
	load_patch(fm_effect_05_patch, channel);
	channel->count = 4;
	fm_effect_05_retrigger(channel);
}

/* Sets pitch 0x800 and keys on, for 128 passes of fm_effect_05_slide. */
void fm_effect_05_retrigger(struct channel *channel)
{
	channel->pitch = 0x800;
	set_pitch(0x800, channel);
	key_on(channel);
	channel->timer = 0x80;
	set_channel_handler(fm_effect_05_slide, channel);
}

/* The pitch a quarter semitone higher each pass, played 28 semitones higher in turn every 32 passes;
   after the 128 passes 24 quieter (set_attenuation) and the next time (fm_effect_05_retrigger), and
   stop_channel after the fourth. */
void fm_effect_05_slide(struct channel *channel)
{
	channel->pitch += 0x10;
	uint16_t pitch = channel->pitch;
	if (channel->timer & 0x20)
		pitch += 0x700;
	set_pitch(pitch, channel);
	channel->timer--;
	if (channel->timer != 0)
		return;
	channel->effect_attenuation += 0x18;
	set_attenuation(channel, channel->effect_attenuation);
	channel->count--;
	if (channel->count != 0)
	{
		fm_effect_05_retrigger(channel);
		return;
	}
	stop_channel(channel);
}

/* Loads fm_effect_07_patch and keys on pitch 0x1800, for 1024 passes of fm_effect_07_slide. */
void fm_effect_07(struct channel *channel)
{
	load_patch(fm_effect_07_patch, channel);
	channel->pitch = 0x1800;
	set_pitch(0x1800, channel);
	key_on(channel);
	channel->passes = 0x400;
	set_channel_handler(fm_effect_07_slide, channel);
}

/* The pitch a 64th of a semitone lower each pass (16 semitones in the 1024 passes); then stop_channel. */
void fm_effect_07_slide(struct channel *channel)
{
	channel->pitch -= 1;
	set_pitch(channel->pitch, channel);
	channel->passes--;
	if (channel->passes != 0)
		return;
	stop_channel(channel);
}

/* Effect 08's notes after 12 passes. */
void fm_effect_09(struct channel *channel)
{
	channel->timer = 0xC;
	set_channel_handler(fm_effect_09_delay, channel);
}

/* Counts down the 12 passes (in the timer effect 08 then uses), then starts effect 08 (fm_effect_08). */
void fm_effect_09_delay(struct channel *channel)
{
	channel->timer--;
	if (channel->timer != 0)
		return;
	fm_effect_08(channel);
}

/* Loads fm_effect_08_patch and plays the 7 notes of fm_effect_08_pitches from the next pass
   (fm_effect_08_retrigger). */
void fm_effect_08(struct channel *channel)
{
	load_patch(fm_effect_08_patch, channel);
	channel->next_pitch = fm_effect_08_pitches;
	channel->timer = 1;
	set_channel_handler(fm_effect_08_retrigger, channel);
}

/* Every 24 passes, key off and the next pitch of fm_effect_08_pitches keyed on; at the list's end (FF00
   and on) the last note's release for 256 passes (fm_effect_08_hold). */
void fm_effect_08_retrigger(struct channel *channel)
{
	channel->timer--;
	if (channel->timer != 0)
		return;
	key_off(channel);
	channel->timer = 0x18;
	uint16_t pitch = *channel->next_pitch;
	channel->next_pitch++;
	if (pitch >= 0xFF00)
	{
		channel->timer = 0;
		set_channel_handler(fm_effect_08_hold, channel);
		return;
	}
	set_pitch(pitch, channel);
	key_on(channel);
}

/* Counts down the 256 passes, then stop_channel. */
void fm_effect_08_hold(struct channel *channel)
{
	channel->timer--;
	if (channel->timer != 0)
		return;
	stop_channel(channel);
}

/* Effect 0C's notes after 16 passes. */
void fm_effect_0d(struct channel *channel)
{
	channel->count = 0x10;
	set_channel_handler(fm_effect_0d_delay, channel);
}

/* Counts down the 16 passes, then starts effect 0C (fm_effect_0c). */
void fm_effect_0d_delay(struct channel *channel)
{
	channel->count--;
	if (channel->count != 0)
		return;
	fm_effect_0c(channel);
}

/* Loads fm_effect_0c_patch and keys on pitch 0x1300: six notes of 24 passes, 8 semitones down and 2 up
   in turn (fm_effect_0c_retrigger), the last one held. */
void fm_effect_0c(struct channel *channel)
{
	load_patch(fm_effect_0c_patch, channel);
	channel->pitch = 0x1300;
	set_pitch(0x1300, channel);
	key_on(channel);
	channel->count = 3;
	channel->timer = 0x18;
	set_channel_handler(fm_effect_0c_retrigger, channel);
}

/* After the 24 passes, the note 8 semitones lower (fm_effect_0c_move_pitch); then
   fm_effect_0c_retrigger_2. */
void fm_effect_0c_retrigger(struct channel *channel)
{
	channel->timer--;
	if (channel->timer != 0)
		return;
	fm_effect_0c_move_pitch(-0x200, channel);
	set_channel_handler(fm_effect_0c_retrigger_2, channel);
}

/* After the 24 passes, the note 2 semitones higher and fm_effect_0c_retrigger again; the third time the
   note instead goes on 256 passes more (fm_effect_0c_hold). */
void fm_effect_0c_retrigger_2(struct channel *channel)
{
	channel->timer--;
	if (channel->timer != 0)
		return;
	channel->count--;
	if (channel->count == 0)
	{
		channel->timer = 0;
		set_channel_handler(fm_effect_0c_hold, channel);
		return;
	}
	fm_effect_0c_move_pitch(0x80, channel);
	set_channel_handler(fm_effect_0c_retrigger, channel);
}

/* Counts down the 256 passes, then stop_channel. */
void fm_effect_0c_hold(struct channel *channel)
{
	channel->timer--;
	if (channel->timer != 0)
		return;
	stop_channel(channel);
}

/* Keys off, moves the pitch by the step, sets it and keys on again, for 24 passes. */
void fm_effect_0c_move_pitch(int16_t step, struct channel *channel)
{
	key_off(channel);
	channel->pitch += step;
	set_pitch(channel->pitch, channel);
	channel->timer = 0x18;
	key_on(channel);
}

/* Loads fm_effect_0e_patch and keys on pitch 0x1400: a dive of 4 octaves, a climb, then 8 rising sweeps
   of 2 octaves (fm_effect_0e_pitch). */
void fm_effect_0e(struct channel *channel)
{
	load_patch(fm_effect_0e_patch, channel);
	channel->pitch = 0x1400;
	set_pitch(0x1400, channel);
	key_on(channel);
	channel->count = 8;
	channel->timer = 0x30;
	set_channel_handler(fm_effect_0e_pitch, channel);
}

/* The dive: a semitone lower each pass for 48 passes; then 96 passes of fm_effect_0e_pitch_2. */
void fm_effect_0e_pitch(struct channel *channel)
{
	if (!fm_effect_0e_move_pitch(-0x40, channel))
		return;
	channel->timer = 0x60;
	set_channel_handler(fm_effect_0e_pitch_2, channel);
}

/* The climb: 3/8 of a semitone higher each pass for the 96 passes, the first 33 played 28 semitones
   higher; then the first sweep (fm_effect_0e_round). */
void fm_effect_0e_pitch_2(struct channel *channel)
{
	if (!fm_effect_0e_move_pitch(0x18, channel))
		return;
	fm_effect_0e_round(channel);
}

/* Starts a sweep: the pitch 24 semitones lower, for 64 passes of fm_effect_0e_pitch_3. */
void fm_effect_0e_round(struct channel *channel)
{
	channel->pitch -= 0x600;
	set_pitch(channel->pitch, channel);
	channel->timer = 0x40;
	set_channel_handler(fm_effect_0e_pitch_3, channel);
}

/* The sweep: 3/8 of a semitone higher each pass for the 64 passes (back where it started), the first
   pass 28 semitones higher; after 8 sweeps (fm_effect_0e_round) stop_channel. */
void fm_effect_0e_pitch_3(struct channel *channel)
{
	if (!fm_effect_0e_move_pitch(0x18, channel))
		return;
	channel->count--;
	if (channel->count != 0)
	{
		fm_effect_0e_round(channel);
		return;
	}
	stop_channel(channel);
}

/* Adds the step to the pitch and sets it, 28 semitones higher while the timer is 64 or more; counts the
   timer down and tells whether it ran out. */
bool fm_effect_0e_move_pitch(int16_t step, struct channel *channel)
{
	channel->pitch += step;
	uint16_t pitch = channel->pitch;
	if (channel->timer & 0x40)
		pitch += 0x700;
	set_pitch(pitch, channel);
	channel->timer--;
	return channel->timer == 0;
}

/* Loads fm_effect_0f_patch (the same as fm_effect_0e_patch) and keys on pitch C00, for 8 rounds of 64
   passes (fm_effect_0f_slide). */
void fm_effect_0f(struct channel *channel)
{
	load_patch(fm_effect_0f_patch, channel);
	channel->pitch = 0xC00;
	set_pitch(0xC00, channel);
	key_on(channel);
	channel->count = 8;
	channel->timer = 0x40;
	set_channel_handler(fm_effect_0f_slide, channel);
}

/* The pitch 3/8 of a semitone higher each pass, played 16 semitones higher in turn every 16 passes;
   after each 64 passes it drops 16 semitones, so that each round starts 7 5/8 semitones above the last;
   after 8 rounds stop_channel. */
void fm_effect_0f_slide(struct channel *channel)
{
	channel->timer--;
	if (channel->timer == 0)
	{
		channel->timer = 0x40;
		channel->count--;
		if (channel->count == 0)
		{
			stop_channel(channel);
			return;
		}
		channel->pitch -= 0x400;
		set_pitch(channel->pitch, channel);
		return;
	}
	channel->pitch += 0x18;
	uint16_t pitch = channel->pitch;
	if (channel->timer & 0x10)
		pitch += 0x400;
	set_pitch(pitch, channel);
}

/* Loads fm_effect_10_patch and keys on pitch 0x1000, for 8 rounds of 64 passes (fm_effect_10_slide). */
void fm_effect_10(struct channel *channel)
{
	load_patch(fm_effect_10_patch, channel);
	channel->pitch = 0x1000;
	set_pitch(0x1000, channel);
	key_on(channel);
	channel->count = 8;
	channel->timer = 0x40;
	set_channel_handler(fm_effect_10_slide, channel);
}

/* The pitch a semitone higher each pass, played 4 semitones higher in turn every 8 passes; after each 64
   passes it drops 16 semitones; after 8 rounds stop_channel. It climbs past the top of the 8 octaves,
   where set_pitch starts again from the bottom. */
void fm_effect_10_slide(struct channel *channel)
{
	channel->timer--;
	if (channel->timer == 0)
	{
		channel->timer = 0x40;
		channel->count--;
		if (channel->count == 0)
		{
			stop_channel(channel);
			return;
		}
		channel->pitch -= 0x400;
		set_pitch(channel->pitch, channel);
		return;
	}
	channel->pitch += 0x40;
	uint16_t pitch = channel->pitch;
	if (channel->timer & 8)
		pitch += 0x100;
	set_pitch(pitch, channel);
}

/* Loads fm_effect_11_patch and keys on pitch 0x1700, for 512 passes of fm_effect_11_pitch. */
void fm_effect_11(struct channel *channel)
{
	load_patch(fm_effect_11_patch, channel);
	channel->pitch = 0x1700;
	set_pitch(0x1700, channel);
	key_on(channel);
	channel->passes = 0x200;
	set_channel_handler(fm_effect_11_pitch, channel);
}

/* A trill sliding down: the pitch an eighth of a semitone lower each pass (64 semitones in the 512
   passes, fm_effect_11_move_pitch); then stop_channel. */
void fm_effect_11_pitch(struct channel *channel)
{
	fm_effect_11_move_pitch(-8, channel);
	channel->passes--;
	if (channel->passes != 0)
		return;
	stop_channel(channel);
}

/* Adds the step to the pitch and sets it, 4 semitones higher in turn every 2 passes (by the passes
   left). */
void fm_effect_11_move_pitch(int16_t step, struct channel *channel)
{
	channel->pitch += step;
	uint16_t pitch = channel->pitch;
	if (channel->passes & 2)
		pitch += 0x100;
	set_pitch(pitch, channel);
}

/* Loads fm_effect_12_patch and keys on pitch 0x400, held 768 passes (fm_effect_12_delay). */
void fm_effect_12(struct channel *channel)
{
	load_patch(fm_effect_12_patch, channel);
	channel->pitch = 0x400;
	set_pitch(0x400, channel);
	key_on(channel);
	channel->passes = 0x300;
	set_channel_handler(fm_effect_12_delay, channel);
}

/* Counts down the 768 passes, then 416 passes of fm_effect_12_slide. */
void fm_effect_12_delay(struct channel *channel)
{
	channel->passes--;
	if (channel->passes != 0)
		return;
	channel->passes = 0x1A0;
	set_channel_handler(fm_effect_12_slide, channel);
}

/* The pitch a 32nd of a semitone lower each pass (13 semitones in the 416 passes), played 3 semitones
   lower every other pass; then stop_channel. */
void fm_effect_12_slide(struct channel *channel)
{
	channel->pitch -= 2;
	uint16_t pitch = channel->pitch;
	if (channel->passes & 1)
		pitch -= 0xC0;
	set_pitch(pitch, channel);
	channel->passes--;
	if (channel->passes != 0)
		return;
	stop_channel(channel);
}

/* Loads fm_effect_13_patch and keys on pitch 0x700, for 256 passes of fm_effect_13_slide. */
void fm_effect_13(struct channel *channel)
{
	load_patch(fm_effect_13_patch, channel);
	channel->pitch_fraction = 0;
	channel->pitch = 0x700;
	set_pitch(0x700, channel);
	key_on(channel);
	channel->passes = 0x100;
	set_channel_handler(fm_effect_13_slide, channel);
}

/* A rising trill: the pitch with its fraction up 1E0 each pass (7 1/2 semitones in the 256 passes),
   played 8 semitones higher every other pass; then 320 passes of fm_effect_13_hold. */
void fm_effect_13_slide(struct channel *channel)
{
	channel->pitch += (channel->pitch_fraction + 0x1E0) >> 8;
	channel->pitch_fraction += 0x1E0;
	uint16_t pitch = channel->pitch;
	if (channel->passes & 1)
		pitch += 0x200;
	set_pitch(pitch, channel);
	channel->passes--;
	if (channel->passes != 0)
		return;
	channel->passes = 0x140;
	set_channel_handler(fm_effect_13_hold, channel);
}

/* The trill held for the 320 passes; then key off, and 192 passes of fm_effect_13_fall while the note
   dies away. */
void fm_effect_13_hold(struct channel *channel)
{
	channel->passes--;
	if (channel->passes == 0)
	{
		channel->passes = 0xC0;
		key_off(channel);
		set_channel_handler(fm_effect_13_fall, channel);
		return;
	}
	uint16_t pitch = channel->pitch;
	if (channel->passes & 1)
		pitch += 0x200;
	set_pitch(pitch, channel);
}

/* The trill falls: the pitch 6 lower each pass (18 semitones in the 192 passes), 8 semitones higher
   every other pass; then stop_channel. */
void fm_effect_13_fall(struct channel *channel)
{
	channel->pitch -= 6;
	uint16_t pitch = channel->pitch;
	if (channel->passes & 1)
		pitch += 0x200;
	set_pitch(pitch, channel);
	channel->passes--;
	if (channel->passes != 0)
		return;
	stop_channel(channel);
}

/* Loads fm_effect_14_patch and keys on pitch 0x200, for 512 passes of fm_effect_14_slide. */
void fm_effect_14(struct channel *channel)
{
	load_patch(fm_effect_14_patch, channel);
	channel->pitch_fraction = 0;
	channel->pitch = 0x200;
	set_pitch(0x200, channel);
	key_on(channel);
	channel->passes = 0x200;
	set_channel_handler(fm_effect_14_slide, channel);
}

/* A rising trill: the pitch with its fraction up C0 each pass (6 semitones in the 512 passes), played 2
   semitones higher every other pass; then key off and 2560 passes of fm_effect_14_hold. */
void fm_effect_14_slide(struct channel *channel)
{
	channel->pitch += (channel->pitch_fraction + 0xC0) >> 8;
	channel->pitch_fraction += 0xC0;
	uint16_t pitch = channel->pitch;
	if (channel->passes & 1)
		pitch += 0x80;
	set_pitch(pitch, channel);
	channel->passes--;
	if (channel->passes != 0)
		return;
	key_off(channel);
	channel->passes = 0xA00;
	set_channel_handler(fm_effect_14_hold, channel);
}

/* The trill goes on without moving while the note dies away, for the 2560 passes; then stop_channel. */
void fm_effect_14_hold(struct channel *channel)
{
	uint16_t pitch = channel->pitch;

	if (channel->passes & 1)
		pitch += 0x80;
	set_pitch(pitch, channel);
	channel->passes--;
	if (channel->passes != 0)
		return;
	stop_channel(channel);
}

/* Loads fm_effect_15_patch and keys on pitch 0x400 for 768 passes (fm_effect_15_note). */
void fm_effect_15(struct channel *channel)
{
	load_patch(fm_effect_15_patch, channel);
	set_pitch(0x400, channel);
	key_on(channel);
	channel->passes = 0x300;
	set_channel_handler(fm_effect_15_note, channel);
}

/* After the 768 passes, key off and a second note: fm_effect_15_patch_2 at pitch 0x300, for 176 passes
   of fm_effect_15_slide. */
void fm_effect_15_note(struct channel *channel)
{
	channel->passes--;
	if (channel->passes != 0)
		return;
	key_off(channel);
	load_patch(fm_effect_15_patch_2, channel);
	channel->pitch = 0x300;
	set_pitch(0x300, channel);
	key_on(channel);
	channel->timer = 0xB0;
	set_channel_handler(fm_effect_15_slide, channel);
}

/* The pitch a 16th of a semitone lower each pass, played 10 semitones higher every other pass; after the
   176 passes stop_channel. */
void fm_effect_15_slide(struct channel *channel)
{
	channel->pitch -= 4;
	uint16_t pitch = channel->pitch;
	if (channel->timer & 1)
		pitch += 0x280;
	set_pitch(pitch, channel);
	channel->timer--;
	if (channel->timer == 0)
		stop_channel(channel);
}

/* Effect 16's sound after 44 passes, at attenuation 0A. */
void fm_effect_17(struct channel *channel)
{
	set_attenuation(channel, 0xA);
	channel->count = 0x2C;
	set_channel_handler(fm_effect_17_delay, channel);
}

/* Counts down the 44 passes, then starts effect 16 (fm_effect_16). */
void fm_effect_17_delay(struct channel *channel)
{
	channel->count--;
	if (channel->count != 0)
		return;
	fm_effect_16(channel);
}

/* Loads fm_effect_16_patch and keys on pitch 0x600, for 11 rounds of 48 passes (fm_effect_16_pitch). */
void fm_effect_16(struct channel *channel)
{
	load_patch(fm_effect_16_patch, channel);
	channel->pitch = 0x600;
	set_pitch(0x600, channel);
	key_on(channel);
	channel->count = 0xB;
	channel->timer = 0x30;
	channel->rounds = 0;
	set_channel_handler(fm_effect_16_pitch, channel);
}

/* The pitch a quarter semitone higher each pass; after each 48 passes (an octave) it drops 8 semitones,
   so that each round starts 4 semitones above the last; after 11 rounds stop_channel. */
void fm_effect_16_pitch(struct channel *channel)
{
	fm_effect_16_move_pitch(0x10, channel);
	channel->timer--;
	if (channel->timer != 0)
		return;
	channel->timer = 0x30;
	fm_effect_16_move_pitch(-0x200, channel);
	channel->count--;
	if (channel->count != 0)
		return;
	stop_channel(channel);
}

/* Adds the step to the pitch and sets it. */
void fm_effect_16_move_pitch(int16_t step, struct channel *channel)
{
	channel->pitch += step;
	set_pitch(channel->pitch, channel);
}

/* Loads fm_effect_18_patch and keys on pitch 0x800, for 112 passes of fm_effect_18_slide. */
void fm_effect_18(struct channel *channel)
{
	load_patch(fm_effect_18_patch, channel);
	channel->pitch = 0x800;
	set_pitch(0x800, channel);
	key_on(channel);
	channel->count = 0x70;
	set_channel_handler(fm_effect_18_slide, channel);
}

/* The pitch half a semitone higher each pass, played an octave higher in turn every 16 passes; after the
   112 passes stop_channel. */
void fm_effect_18_slide(struct channel *channel)
{
	channel->count--;
	if (channel->count == 0)
	{
		stop_channel(channel);
		return;
	}
	channel->pitch += 0x20;
	uint16_t pitch = channel->pitch;
	if (channel->count & 0x10)
		pitch += 0x300;
	set_pitch(pitch, channel);
}

/* Loads fm_effect_19_patch: a falling note four times (fm_effect_19_retrigger), at the attenuation
   start_sound leaves (0) and then at attenuations 22, 33 and 44. */
void fm_effect_19(struct channel *channel)
{
	load_patch(fm_effect_19_patch, channel);
	channel->count = 4;
	channel->effect_attenuation = 0xB;
	fm_effect_19_retrigger(channel);
}

/* Sets pitch 0x1300 and keys on, for 64 passes of fm_effect_19_slide. */
void fm_effect_19_retrigger(struct channel *channel)
{
	channel->pitch = 0x1300;
	set_pitch(0x1300, channel);
	key_on(channel);
	channel->timer = 0x40;
	set_channel_handler(fm_effect_19_slide, channel);
}

/* The pitch a quarter semitone lower each pass, played an octave higher in turn every 16 passes; after
   the 64 passes 11 quieter (set_attenuation) and the next time (fm_effect_19_retrigger), and
   stop_channel after the fourth. */
void fm_effect_19_slide(struct channel *channel)
{
	channel->pitch -= 0x10;
	uint16_t pitch = channel->pitch;
	if (channel->timer & 0x10)
		pitch += 0x300;
	set_pitch(pitch, channel);
	channel->timer--;
	if (channel->timer != 0)
		return;
	channel->effect_attenuation += 0xB;
	set_attenuation(channel, channel->effect_attenuation);
	channel->count--;
	if (channel->count != 0)
	{
		fm_effect_19_retrigger(channel);
		return;
	}
	stop_channel(channel);
}

/* Loads fm_effect_1a_patch: a falling note three times (fm_effect_1a_retrigger). */
void fm_effect_1a(struct channel *channel)
{
	load_patch(fm_effect_1a_patch, channel);
	channel->count = 3;
	fm_effect_1a_retrigger(channel);
}

/* Sets pitch 0x1400 and keys on, for 256 passes of fm_effect_1a_slide. */
void fm_effect_1a_retrigger(struct channel *channel)
{
	channel->pitch = 0x1400;
	set_pitch(0x1400, channel);
	key_on(channel);
	channel->timer = 0;
	set_channel_handler(fm_effect_1a_slide, channel);
}

/* The pitch an eighth of a semitone lower each pass (32 semitones in the 256 passes), played an octave
   higher in turn every 32 passes; then the next time (fm_effect_1a_retrigger), and stop_channel after
   the third. */
void fm_effect_1a_slide(struct channel *channel)
{
	channel->pitch -= 8;
	uint16_t pitch = channel->pitch;
	if (channel->timer & 0x20)
		pitch += 0x300;
	set_pitch(pitch, channel);
	channel->timer--;
	if (channel->timer != 0)
		return;
	channel->count--;
	if (channel->count != 0)
	{
		fm_effect_1a_retrigger(channel);
		return;
	}
	stop_channel(channel);
}

/* Loads fm_effect_1b_patch and keys on pitch 0x1400, for 64 passes of fm_effect_1b_pitch. */
void fm_effect_1b(struct channel *channel)
{
	load_patch(fm_effect_1b_patch, channel);
	channel->pitch = 0x1400;
	set_pitch(0x1400, channel);
	key_on(channel);
	channel->timer = 0x40;
	set_channel_handler(fm_effect_1b_pitch, channel);
}

/* A fast fall: the pitch 7/8 of a semitone lower each pass (56 semitones in the 64 passes); then 224
   passes of fm_effect_1b_pitch_2. */
void fm_effect_1b_pitch(struct channel *channel)
{
	if (!fm_effect_1b_move_pitch(-0x38, channel))
		return;
	channel->timer = 0xE0;
	set_channel_handler(fm_effect_1b_pitch_2, channel);
}

/* A slow climb back to where it started: a quarter semitone higher each pass for the 224 passes; then
   stop_channel. */
void fm_effect_1b_pitch_2(struct channel *channel)
{
	if (!fm_effect_1b_move_pitch(0x10, channel))
		return;
	stop_channel(channel);
}

/* Adds the step to the pitch and sets it, an octave higher in turn every 32 passes (while bit 5 of the
   timer is clear); counts the timer down and tells whether it ran out. */
bool fm_effect_1b_move_pitch(int16_t step, struct channel *channel)
{
	channel->pitch += step;
	uint16_t pitch = channel->pitch;
	if (!(channel->timer & 0x20))
		pitch += 0x300;
	set_pitch(pitch, channel);
	channel->timer--;
	return channel->timer == 0;
}

/* Loads fm_effect_1c_patch and keys on pitch 0x1500: a fall, a climb and 4 short rises
   (fm_effect_1c_pitch). */
void fm_effect_1c(struct channel *channel)
{
	load_patch(fm_effect_1c_patch, channel);
	channel->pitch = 0x1500;
	set_pitch(0x1500, channel);
	key_on(channel);
	channel->count = 4;
	channel->timer = 0x30;
	set_channel_handler(fm_effect_1c_pitch, channel);
}

/* The fall: 1 1/4 semitones lower each pass for 48 passes; then 64 passes of fm_effect_1c_pitch_2. */
void fm_effect_1c_pitch(struct channel *channel)
{
	if (!fm_effect_1c_move_pitch(-0x50, channel))
		return;
	channel->timer = 0x40;
	set_channel_handler(fm_effect_1c_pitch_2, channel);
}

/* The climb: half a semitone higher each pass for the 64 passes; then the first short rise
   (fm_effect_1c_round). */
void fm_effect_1c_pitch_2(struct channel *channel)
{
	if (!fm_effect_1c_move_pitch(0x20, channel))
		return;
	fm_effect_1c_round(channel);
}

/* Starts a short rise: the pitch 8 semitones lower, for 64 passes of fm_effect_1c_pitch_3. */
void fm_effect_1c_round(struct channel *channel)
{
	channel->pitch -= 0x200;
	set_pitch(channel->pitch, channel);
	channel->timer = 0x40;
	set_channel_handler(fm_effect_1c_pitch_3, channel);
}

/* An eighth of a semitone higher each pass for the 64 passes (back where it started); after 4 rises
   (fm_effect_1c_round) stop_channel. */
void fm_effect_1c_pitch_3(struct channel *channel)
{
	if (!fm_effect_1c_move_pitch(8, channel))
		return;
	channel->count--;
	if (channel->count != 0)
	{
		fm_effect_1c_round(channel);
		return;
	}
	stop_channel(channel);
}

/* Adds the step to the pitch and sets it, 28 semitones higher in turn every 16 passes (while bit 4 of
   the timer is set); counts the timer down and tells whether it ran out. */
bool fm_effect_1c_move_pitch(int16_t step, struct channel *channel)
{
	channel->pitch += step;
	uint16_t pitch = channel->pitch;
	if (channel->timer & 0x10)
		pitch += 0x700;
	set_pitch(pitch, channel);
	channel->timer--;
	return channel->timer == 0;
}

/* Loads fm_effect_1d_patch and keys on pitch 0x1500: a fall, then 10 short falls from pitch 0xC00
   (fm_effect_1d_pitch). */
void fm_effect_1d(struct channel *channel)
{
	load_patch(fm_effect_1d_patch, channel);
	channel->pitch = 0x1500;
	set_pitch(0x1500, channel);
	key_on(channel);
	channel->timer = 0x30;
	set_channel_handler(fm_effect_1d_pitch, channel);
}

/* The fall: 1 1/4 semitones lower each pass for 48 passes; then the first of 10 short falls
   (fm_effect_1d_pitch_2). */
void fm_effect_1d_pitch(struct channel *channel)
{
	if (!fm_effect_1d_move_pitch(-0x50, channel))
		return;
	channel->count = 0xA;
	fm_effect_1d_pitch_2(channel);
}

/* Starts a short fall: pitch C00, for 32 passes of fm_effect_1d_pitch_3. */
void fm_effect_1d_pitch_2(struct channel *channel)
{
	channel->pitch = 0xC00;
	set_pitch(0xC00, channel);
	channel->timer = 0x20;
	set_channel_handler(fm_effect_1d_pitch_3, channel);
}

/* A quarter semitone lower each pass for the 32 passes; after 10 falls (fm_effect_1d_pitch_2)
   stop_channel. */
void fm_effect_1d_pitch_3(struct channel *channel)
{
	if (!fm_effect_1d_move_pitch(-0x10, channel))
		return;
	channel->count--;
	if (channel->count != 0)
	{
		fm_effect_1d_pitch_2(channel);
		return;
	}
	stop_channel(channel);
}

/* Adds the step to the pitch and sets it, 4 semitones higher while bit 5 of the timer is set; counts the
   timer down and tells whether it ran out. */
bool fm_effect_1d_move_pitch(int16_t step, struct channel *channel)
{
	channel->pitch += step;
	uint16_t pitch = channel->pitch;
	if (channel->timer & 0x20)
		pitch += 0x100;
	set_pitch(pitch, channel);
	channel->timer--;
	return channel->timer == 0;
}

/* Loads fm_effect_1e_patch (the same as fm_effect_18_patch) and keys on pitch 0x1500, for 128 passes of
   fm_effect_1e_slide: effect 18's sound falling instead of rising. */
void fm_effect_1e(struct channel *channel)
{
	load_patch(fm_effect_1e_patch, channel);
	channel->pitch = 0x1500;
	set_pitch(0x1500, channel);
	key_on(channel);
	channel->count = 0x80;
	set_channel_handler(fm_effect_1e_slide, channel);
}

/* The pitch 5/8 of a semitone lower each pass, played an octave higher in turn every 16 passes; after
   the 128 passes stop_channel. */
void fm_effect_1e_slide(struct channel *channel)
{
	channel->count--;
	if (channel->count == 0)
	{
		stop_channel(channel);
		return;
	}
	channel->pitch -= 0x28;
	uint16_t pitch = channel->pitch;
	if (channel->count & 0x10)
		pitch += 0x300;
	set_pitch(pitch, channel);
}

/* Loads fm_effect_1f_patch and keys on pitch D00 for 64 passes (fm_effect_1f_retrigger). */
void fm_effect_1f(struct channel *channel)
{
	load_patch(fm_effect_1f_patch, channel);
	set_pitch(0xD00, channel);
	key_on(channel);
	channel->timer = 0x40;
	set_channel_handler(fm_effect_1f_retrigger, channel);
}

/* After the 64 passes, key off and pitch 0x1000 keyed on, for 512 passes of fm_effect_1f_end. */
void fm_effect_1f_retrigger(struct channel *channel)
{
	channel->timer--;
	if (channel->timer != 0)
		return;
	key_off(channel);
	set_pitch(0x1000, channel);
	key_on(channel);
	channel->passes = 0x200;
	set_channel_handler(fm_effect_1f_end, channel);
}

/* Counts down the 512 passes, then stop_channel. */
void fm_effect_1f_end(struct channel *channel)
{
	channel->passes--;
	if (channel->passes != 0)
		return;
	stop_channel(channel);
}

/* Loads fm_effect_20_patch and keys on pitch 0x1700, for 48 passes of fm_effect_20_pitch. */
void fm_effect_20(struct channel *channel)
{
	load_patch(fm_effect_20_patch, channel);
	channel->pitch = 0x1700;
	set_pitch(0x1700, channel);
	key_on(channel);
	channel->count = 0x30;
	set_channel_handler(fm_effect_20_pitch, channel);
}

/* The fall: 1 1/2 semitones lower each pass for the 48 passes; then 64 passes of fm_effect_20_pitch_2. */
void fm_effect_20_pitch(struct channel *channel)
{
	if (!fm_effect_20_move_pitch(-0x60, channel))
		return;
	channel->count = 0x40;
	set_channel_handler(fm_effect_20_pitch_2, channel);
}

/* The climb: a semitone higher each pass for the 64 passes; then stop_channel. */
void fm_effect_20_pitch_2(struct channel *channel)
{
	if (!fm_effect_20_move_pitch(0x40, channel))
		return;
	stop_channel(channel);
}

/* Adds the step to the pitch and sets it, 8 semitones higher in turn every 8 passes; counts the count
   down and tells whether it ran out. */
bool fm_effect_20_move_pitch(int16_t step, struct channel *channel)
{
	channel->pitch += step;
	uint16_t pitch = channel->pitch;
	if (channel->count & 8)
		pitch += 0x200;
	set_pitch(pitch, channel);
	channel->count--;
	return channel->count == 0;
}

/* Loads fm_effect_21_patch and keys on pitch 0x600 for 384 passes (fm_effect_21_end). */
void fm_effect_21(struct channel *channel)
{
	load_patch(fm_effect_21_patch, channel);
	set_pitch(0x600, channel);
	key_on(channel);
	channel->passes = 0x180;
	set_channel_handler(fm_effect_21_end, channel);
}

/* Counts down the 384 passes, then stop_channel. */
void fm_effect_21_end(struct channel *channel)
{
	channel->passes--;
	if (channel->passes != 0)
		return;
	stop_channel(channel);
}

/* Loads fm_effect_22_patch and keys on pitch 0x1500: 10 falls of 24 passes (fm_effect_22_slide). */
void fm_effect_22(struct channel *channel)
{
	load_patch(fm_effect_22_patch, channel);
	channel->pitch = 0x1500;
	set_pitch(0x1500, channel);
	key_on(channel);
	channel->timer = 0x18;
	channel->count = 0xA;
	set_channel_handler(fm_effect_22_slide, channel);
}

/* The pitch 4 3/4 semitones lower each pass; every 24 passes back to pitch 0x1500, 10 times; then
   stop_channel. */
void fm_effect_22_slide(struct channel *channel)
{
	channel->timer--;
	if (channel->timer != 0)
	{
		channel->pitch -= 0x130;
		set_pitch(channel->pitch, channel);
		return;
	}
	channel->timer = 0x18;
	channel->count--;
	if (channel->count == 0)
	{
		stop_channel(channel);
		return;
	}
	channel->pitch = 0x1500;
	set_pitch(0x1500, channel);
}

/* Loads fm_effect_23_patch: a falling trill three times (fm_effect_23_retrigger). */
void fm_effect_23(struct channel *channel)
{
	load_patch(fm_effect_23_patch, channel);
	channel->count = 3;
	fm_effect_23_retrigger(channel);
}

/* Sets pitch 0x1400 and keys on, for 128 passes of fm_effect_23_slide. */
void fm_effect_23_retrigger(struct channel *channel)
{
	channel->pitch = 0x1400;
	set_pitch(0x1400, channel);
	key_on(channel);
	channel->timer = 0x80;
	set_channel_handler(fm_effect_23_slide, channel);
}

/* The pitch 5/16 of a semitone lower each pass (40 semitones in the 128 passes), played 4 semitones
   higher in turn every 2 passes; then the next time (fm_effect_23_retrigger), and stop_channel after the
   third. */
void fm_effect_23_slide(struct channel *channel)
{
	channel->pitch -= 0x14;
	uint16_t pitch = channel->pitch;
	if (channel->timer & 2)
		pitch += 0x100;
	set_pitch(pitch, channel);
	channel->timer--;
	if (channel->timer != 0)
		return;
	channel->count--;
	if (channel->count != 0)
	{
		fm_effect_23_retrigger(channel);
		return;
	}
	stop_channel(channel);
}

/* Loads fm_effect_24_patch and keys on pitch B00: 8 notes of 32 passes, each 5 semitones higher
   (fm_effect_24_retrigger). */
void fm_effect_24(struct channel *channel)
{
	load_patch(fm_effect_24_patch, channel);
	channel->pitch = 0xB00;
	set_pitch(0xB00, channel);
	key_on(channel);
	channel->timer = 0x20;
	channel->count = 8;
	set_channel_handler(fm_effect_24_retrigger, channel);
}

/* Every 32 passes, key off and the next note 5 semitones higher, keyed on; after the eighth, its release
   for 256 passes (fm_effect_24_hold). */
void fm_effect_24_retrigger(struct channel *channel)
{
	channel->timer--;
	if (channel->timer != 0)
		return;
	key_off(channel);
	channel->count--;
	if (channel->count == 0)
	{
		channel->timer = 0;
		set_channel_handler(fm_effect_24_hold, channel);
		return;
	}
	channel->timer = 0x20;
	channel->pitch += 0x140;
	set_pitch(channel->pitch, channel);
	key_on(channel);
}

/* Counts down the 256 passes, then stop_channel. */
void fm_effect_24_hold(struct channel *channel)
{
	channel->timer--;
	if (channel->timer != 0)
		return;
	stop_channel(channel);
}

/* Effect 24's notes 8 passes later and an eighth of a semitone higher (its own copy of the chain, and of
   the patch). */
void fm_effect_25(struct channel *channel)
{
	channel->timer = 8;
	set_channel_handler(fm_effect_25_note, channel);
}

/* After the 8 passes, loads fm_effect_25_patch and keys on pitch B08: 8 notes of 32 passes, each 5
   semitones higher (fm_effect_25_retrigger). */
void fm_effect_25_note(struct channel *channel)
{
	channel->timer--;
	if (channel->timer != 0)
		return;
	load_patch(fm_effect_25_patch, channel);
	channel->pitch = 0xB08;
	set_pitch(0xB08, channel);
	key_on(channel);
	channel->timer = 0x20;
	channel->count = 8;
	set_channel_handler(fm_effect_25_retrigger, channel);
}

/* Every 32 passes, key off and the next note 5 semitones higher, keyed on; after the eighth, its release
   for 256 passes (fm_effect_25_hold). */
void fm_effect_25_retrigger(struct channel *channel)
{
	channel->timer--;
	if (channel->timer != 0)
		return;
	key_off(channel);
	channel->count--;
	if (channel->count == 0)
	{
		channel->timer = 0;
		set_channel_handler(fm_effect_25_hold, channel);
		return;
	}
	channel->timer = 0x20;
	channel->pitch += 0x140;
	set_pitch(channel->pitch, channel);
	key_on(channel);
}

/* Counts down the 256 passes, then stop_channel. */
void fm_effect_25_hold(struct channel *channel)
{
	channel->timer--;
	if (channel->timer != 0)
		return;
	stop_channel(channel);
}

/* Loads fm_effect_26_patch and keys on pitch 0x1200: 3 rounds of two rises (fm_effect_26_transpose). */
void fm_effect_26(struct channel *channel)
{
	load_patch(fm_effect_26_patch, channel);
	channel->pitch = 0x1200;
	set_pitch(0x1200, channel);
	key_on(channel);
	channel->count = 3;
	fm_effect_26_transpose(channel);
}

/* Starts a round: the pitch 44 semitones lower, for 48 passes of fm_effect_26_slide. */
void fm_effect_26_transpose(struct channel *channel)
{
	channel->timer = 0x30;
	channel->pitch -= 0xB00;
	set_channel_handler(fm_effect_26_slide, channel);
}

/* A rise of 7/16 of a semitone a pass (fm_effect_26_move_pitch) for the 48 passes; then 4 semitones up
   and the second rise (fm_effect_26_pitch). */
void fm_effect_26_slide(struct channel *channel)
{
	if (!fm_effect_26_move_pitch(channel))
		return;
	channel->timer = 0x30;
	channel->pitch += 0x100;
	set_channel_handler(fm_effect_26_pitch, channel);
}

/* The second rise, 48 passes more; after 3 rounds, each 2 semitones above the last, stop_channel. */
void fm_effect_26_pitch(struct channel *channel)
{
	if (!fm_effect_26_move_pitch(channel))
		return;
	channel->count--;
	if (channel->count != 0)
	{
		fm_effect_26_transpose(channel);
		return;
	}
	stop_channel(channel);
}

/* The pitch 7/16 of a semitone higher, set; counts the timer down and tells whether it ran out. */
bool fm_effect_26_move_pitch(struct channel *channel)
{
	channel->pitch += 0x1C;
	set_pitch(channel->pitch, channel);
	channel->timer--;
	return channel->timer == 0;
}

/* Loads fm_effect_27_patch and keys on pitch 17D8: 6 notes of 48 passes, each a semitone lower
   (fm_effect_27_retrigger). */
void fm_effect_27(struct channel *channel)
{
	load_patch(fm_effect_27_patch, channel);
	channel->count = 6;
	channel->timer = 0x30;
	channel->pitch = 0x17D8;
	set_pitch(0x17D8, channel);
	key_on(channel);
	set_channel_handler(fm_effect_27_retrigger, channel);
}

/* Every 48 passes, key off and the next note a semitone lower, keyed on; after the sixth, its release
   for 128 passes (fm_effect_27_hold). */
void fm_effect_27_retrigger(struct channel *channel)
{
	channel->timer--;
	if (channel->timer != 0)
		return;
	channel->timer = 0x30;
	key_off(channel);
	channel->count--;
	if (channel->count == 0)
	{
		channel->count = 0x80;
		set_channel_handler(fm_effect_27_hold, channel);
		return;
	}
	channel->pitch -= 0x40;
	set_pitch(channel->pitch, channel);
	key_on(channel);
}

/* Counts down the 128 passes, then stop_channel. */
void fm_effect_27_hold(struct channel *channel)
{
	channel->count--;
	if (channel->count != 0)
		return;
	stop_channel(channel);
}

/* Loads fm_effect_28_patch and keys on pitch 0x600, for 16 rounds of 32 passes (fm_effect_28_slide). */
void fm_effect_28(struct channel *channel)
{
	load_patch(fm_effect_28_patch, channel);
	channel->pitch = 0x600;
	set_pitch(0x600, channel);
	key_on(channel);
	channel->count = 0x10;
	channel->timer = 0x20;
	set_channel_handler(fm_effect_28_slide, channel);
}

/* The pitch half a semitone higher each pass, played 8 semitones higher in turn every 16 passes; after
   each 32 passes it drops 15 5/8 semitones, so that each round starts 3/8 of a semitone above the last;
   after 16 rounds stop_channel. */
void fm_effect_28_slide(struct channel *channel)
{
	channel->pitch += 0x20;
	uint16_t pitch = channel->pitch;
	if (channel->timer & 0x10)
		pitch += 0x200;
	set_pitch(pitch, channel);
	channel->timer--;
	if (channel->timer != 0)
		return;
	channel->timer = 0x20;
	channel->pitch -= 0x3E8;
	channel->count--;
	if (channel->count != 0)
		return;
	stop_channel(channel);
}

/* Loads fm_effect_29_patch and keys on pitch 0x1400: a fall, then 3 rises (fm_effect_29_pitch). */
void fm_effect_29(struct channel *channel)
{
	load_patch(fm_effect_29_patch, channel);
	channel->pitch = 0x1400;
	set_pitch(0x1400, channel);
	key_on(channel);
	channel->timer = 0x30;
	set_channel_handler(fm_effect_29_pitch, channel);
}

/* The fall: 1 1/8 semitones lower each pass for 48 passes; then the 3 rises (fm_effect_29_setup). */
void fm_effect_29_pitch(struct channel *channel)
{
	if (!fm_effect_29_move_pitch(-0x48, channel))
		return;
	channel->count = 3;
	fm_effect_29_setup(channel);
}

/* Starts a rise of 64 passes (fm_effect_29_slide). */
void fm_effect_29_setup(struct channel *channel)
{
	channel->timer = 0x40;
	set_channel_handler(fm_effect_29_slide, channel);
}

/* Half a semitone higher each pass for the 64 passes; then 24 semitones lower and the next rise
   (fm_effect_29_setup), each 8 semitones above the last; after the third stop_channel. */
void fm_effect_29_slide(struct channel *channel)
{
	if (!fm_effect_29_move_pitch(0x20, channel))
		return;
	channel->pitch -= 0x600;
	channel->count--;
	if (channel->count != 0)
	{
		fm_effect_29_setup(channel);
		return;
	}
	stop_channel(channel);
}

/* Adds the step to the pitch and sets it; counts the timer down and tells whether it ran out. */
bool fm_effect_29_move_pitch(int16_t step, struct channel *channel)
{
	channel->pitch += step;
	set_pitch(channel->pitch, channel);
	channel->timer--;
	return channel->timer == 0;
}

/* Effect 2A's notes after 48 passes. */
void fm_effect_2b(struct channel *channel)
{
	channel->count = 0x30;
	set_channel_handler(fm_effect_2b_delay, channel);
}

/* Counts down the 48 passes, then starts effect 2A (fm_effect_2a). */
void fm_effect_2b_delay(struct channel *channel)
{
	channel->count--;
	if (channel->count != 0)
		return;
	fm_effect_2a(channel);
}

/* Loads fm_effect_2a_patch and keys on pitch 0x1000: six notes of 24 passes, 6 semitones up and 2 down
   in turn (fm_effect_2a_retrigger), the last one held; effect 0C's figure, climbing. */
void fm_effect_2a(struct channel *channel)
{
	load_patch(fm_effect_2a_patch, channel);
	channel->pitch = 0x1000;
	set_pitch(0x1000, channel);
	key_on(channel);
	channel->count = 3;
	channel->timer = 0x18;
	set_channel_handler(fm_effect_2a_retrigger, channel);
}

/* After the 24 passes, the note 6 semitones higher (fm_effect_2a_move_pitch); then
   fm_effect_2a_retrigger_2. */
void fm_effect_2a_retrigger(struct channel *channel)
{
	channel->timer--;
	if (channel->timer != 0)
		return;
	fm_effect_2a_move_pitch(0x180, channel);
	set_channel_handler(fm_effect_2a_retrigger_2, channel);
}

/* After the 24 passes, the note 2 semitones lower and fm_effect_2a_retrigger again; the third time the
   note instead goes on 256 passes more (fm_effect_2a_hold). */
void fm_effect_2a_retrigger_2(struct channel *channel)
{
	channel->timer--;
	if (channel->timer != 0)
		return;
	channel->count--;
	if (channel->count == 0)
	{
		channel->timer = 0;
		set_channel_handler(fm_effect_2a_hold, channel);
		return;
	}
	fm_effect_2a_move_pitch(-0x80, channel);
	set_channel_handler(fm_effect_2a_retrigger, channel);
}

/* Counts down the 256 passes, then stop_channel. */
void fm_effect_2a_hold(struct channel *channel)
{
	channel->timer--;
	if (channel->timer != 0)
		return;
	stop_channel(channel);
}

/* Keys off, moves the pitch by the step, sets it and keys on again, for 24 passes. */
void fm_effect_2a_move_pitch(int16_t step, struct channel *channel)
{
	key_off(channel);
	channel->pitch += step;
	set_pitch(channel->pitch, channel);
	channel->timer = 0x18;
	key_on(channel);
}

/* Loads fm_effect_2c_patch: 5 rounds of a five-note figure (fm_effect_2c_retrigger). */
void fm_effect_2c(struct channel *channel)
{
	load_patch(fm_effect_2c_patch, channel);
	channel->rounds = 5;
	fm_effect_2c_retrigger(channel);
}

/* Starts a round: pitch C00 keyed on, 48 passes a note (fm_effect_2c_step_up). */
void fm_effect_2c_retrigger(struct channel *channel)
{
	channel->pitch = 0xC00;
	set_pitch(0xC00, channel);
	key_on(channel);
	channel->count = 4;
	channel->timer = 0x30;
	set_channel_handler(fm_effect_2c_step_up, channel);
}

/* Plays the note (fm_effect_2c_play); every 48 passes the next, 3 semitones higher
   (fm_effect_2c_transpose), three times; then the round's last note (fm_effect_2c_step_down). */
void fm_effect_2c_step_up(struct channel *channel)
{
	channel->timer--;
	if (channel->timer != 0)
	{
		fm_effect_2c_play(channel);
		return;
	}
	channel->timer = 0x30;
	channel->count--;
	if (channel->count != 0)
	{
		fm_effect_2c_transpose(0xC0, channel);
		return;
	}
	channel->count = 2;
	channel->timer = 1;
	set_channel_handler(fm_effect_2c_step_down, channel);
}

/* The round's last note, 4 semitones lower, for 48 passes; then the next round (fm_effect_2c_retrigger),
   and stop_channel after the fifth. */
void fm_effect_2c_step_down(struct channel *channel)
{
	channel->timer--;
	if (channel->timer != 0)
	{
		fm_effect_2c_play(channel);
		return;
	}
	channel->timer = 0x30;
	channel->count--;
	if (channel->count != 0)
	{
		fm_effect_2c_transpose(-0x100, channel);
		return;
	}
	channel->rounds--;
	if (channel->rounds != 0)
	{
		fm_effect_2c_retrigger(channel);
		return;
	}
	stop_channel(channel);
}

/* Moves the pitch by the step and sets it (fm_effect_2c_set_pitch). */
void fm_effect_2c_transpose(int16_t step, struct channel *channel)
{
	channel->pitch += step;
	fm_effect_2c_set_pitch(channel->pitch, channel);
}

/* Sets the pitch (fm_effect_2c_set_pitch). */
void fm_effect_2c_play(struct channel *channel)
{
	fm_effect_2c_set_pitch(channel->pitch, channel);
}

/* Sets the pitch it is given, 28 semitones higher while bit 5 of the timer is set: a high blip over the
   first 17 passes of each note. */
void fm_effect_2c_set_pitch(uint16_t pitch, struct channel *channel)
{
	if (channel->timer & 0x20)
		pitch += 0x700;
	set_pitch(pitch, channel);
}

/* Effect 2C's figure 32 passes later, a 16th of a semitone higher, quieter and on the left output only
   (fm_effect_2d_patch): its own copy of the chain. */
void fm_effect_2d(struct channel *channel)
{
	channel->count = 0x20;
	set_channel_handler(fm_effect_2d_note, channel);
}

/* After the 32 passes, loads fm_effect_2d_patch: 5 rounds of the figure (fm_effect_2d_retrigger). */
void fm_effect_2d_note(struct channel *channel)
{
	channel->count--;
	if (channel->count != 0)
		return;
	load_patch(fm_effect_2d_patch, channel);
	channel->rounds = 5;
	fm_effect_2d_retrigger(channel);
}

/* Starts a round: pitch C04 keyed on, 48 passes a note (fm_effect_2d_step_up). */
void fm_effect_2d_retrigger(struct channel *channel)
{
	channel->pitch = 0xC04;
	set_pitch(0xC04, channel);
	key_on(channel);
	channel->count = 4;
	channel->timer = 0x30;
	set_channel_handler(fm_effect_2d_step_up, channel);
}

/* Plays the note (fm_effect_2d_play); every 48 passes the next, 3 semitones higher
   (fm_effect_2d_transpose), three times; then the round's last note (fm_effect_2d_step_down). */
void fm_effect_2d_step_up(struct channel *channel)
{
	channel->timer--;
	if (channel->timer != 0)
	{
		fm_effect_2d_play(channel);
		return;
	}
	channel->timer = 0x30;
	channel->count--;
	if (channel->count != 0)
	{
		fm_effect_2d_transpose(0xC0, channel);
		return;
	}
	channel->count = 2;
	channel->timer = 1;
	set_channel_handler(fm_effect_2d_step_down, channel);
}

/* The round's last note, 4 semitones lower, for 48 passes; then the next round (fm_effect_2d_retrigger),
   and stop_channel after the fifth. */
void fm_effect_2d_step_down(struct channel *channel)
{
	channel->timer--;
	if (channel->timer != 0)
	{
		fm_effect_2d_play(channel);
		return;
	}
	channel->timer = 0x30;
	channel->count--;
	if (channel->count != 0)
	{
		fm_effect_2d_transpose(-0x100, channel);
		return;
	}
	channel->rounds--;
	if (channel->rounds != 0)
	{
		fm_effect_2d_retrigger(channel);
		return;
	}
	stop_channel(channel);
}

/* Moves the pitch by the step and sets it (fm_effect_2d_set_pitch). */
void fm_effect_2d_transpose(int16_t step, struct channel *channel)
{
	channel->pitch += step;
	fm_effect_2d_set_pitch(channel->pitch, channel);
}

/* Sets the pitch (fm_effect_2d_set_pitch). */
void fm_effect_2d_play(struct channel *channel)
{
	fm_effect_2d_set_pitch(channel->pitch, channel);
}

/* Sets the pitch it is given, 28 semitones higher while bit 5 of the timer is set: a high blip over the
   first 17 passes of each note. */
void fm_effect_2d_set_pitch(uint16_t pitch, struct channel *channel)
{
	if (channel->timer & 0x20)
		pitch += 0x700;
	set_pitch(pitch, channel);
}

/* Effect 2C's figure 64 passes later, an eighth of a semitone higher, quieter and on the right output
   only (fm_effect_2e_patch): its own copy of the chain. */
void fm_effect_2e(struct channel *channel)
{
	channel->count = 0x40;
	set_channel_handler(fm_effect_2e_note, channel);
}

/* After the 64 passes, loads fm_effect_2e_patch: 5 rounds of the figure (fm_effect_2e_retrigger). */
void fm_effect_2e_note(struct channel *channel)
{
	channel->count--;
	if (channel->count != 0)
		return;
	load_patch(fm_effect_2e_patch, channel);
	channel->rounds = 5;
	fm_effect_2e_retrigger(channel);
}

/* Starts a round: pitch C08 keyed on, 48 passes a note (fm_effect_2e_step_up). */
void fm_effect_2e_retrigger(struct channel *channel)
{
	channel->pitch = 0xC08;
	set_pitch(0xC08, channel);
	key_on(channel);
	channel->count = 4;
	channel->timer = 0x30;
	set_channel_handler(fm_effect_2e_step_up, channel);
}

/* Plays the note (fm_effect_2e_play); every 48 passes the next, 3 semitones higher
   (fm_effect_2e_transpose), three times; then the round's last note (fm_effect_2e_step_down). */
void fm_effect_2e_step_up(struct channel *channel)
{
	channel->timer--;
	if (channel->timer != 0)
	{
		fm_effect_2e_play(channel);
		return;
	}
	channel->timer = 0x30;
	channel->count--;
	if (channel->count != 0)
	{
		fm_effect_2e_transpose(0xC0, channel);
		return;
	}
	channel->count = 2;
	channel->timer = 1;
	set_channel_handler(fm_effect_2e_step_down, channel);
}

/* The round's last note, 4 semitones lower, for 48 passes; then the next round (fm_effect_2e_retrigger),
   and stop_channel after the fifth. */
void fm_effect_2e_step_down(struct channel *channel)
{
	channel->timer--;
	if (channel->timer != 0)
	{
		fm_effect_2e_play(channel);
		return;
	}
	channel->timer = 0x30;
	channel->count--;
	if (channel->count != 0)
	{
		fm_effect_2e_transpose(-0x100, channel);
		return;
	}
	channel->rounds--;
	if (channel->rounds != 0)
	{
		fm_effect_2e_retrigger(channel);
		return;
	}
	stop_channel(channel);
}

/* Moves the pitch by the step and sets it (fm_effect_2e_set_pitch). */
void fm_effect_2e_transpose(int16_t step, struct channel *channel)
{
	channel->pitch += step;
	fm_effect_2e_set_pitch(channel->pitch, channel);
}

/* Sets the pitch (fm_effect_2e_set_pitch). */
void fm_effect_2e_play(struct channel *channel)
{
	fm_effect_2e_set_pitch(channel->pitch, channel);
}

/* Sets the pitch it is given, 28 semitones higher while bit 5 of the timer is set: a high blip over the
   first 17 passes of each note. */
void fm_effect_2e_set_pitch(uint16_t pitch, struct channel *channel)
{
	if (channel->timer & 0x20)
		pitch += 0x700;
	set_pitch(pitch, channel);
}

/* Loads fm_effect_2f_patch: a falling note four times (fm_effect_2f_retrigger), at the attenuation
   start_sound leaves (0) and then at attenuations 22, 33 and 44; effect 19's figure from pitch 0x1400,
   falling slower. */
void fm_effect_2f(struct channel *channel)
{
	load_patch(fm_effect_2f_patch, channel);
	channel->count = 4;
	channel->effect_attenuation = 0xB;
	fm_effect_2f_retrigger(channel);
}

/* Sets pitch 0x1400 and keys on, for 64 passes of fm_effect_2f_slide. */
void fm_effect_2f_retrigger(struct channel *channel)
{
	channel->pitch = 0x1400;
	set_pitch(0x1400, channel);
	key_on(channel);
	channel->timer = 0x40;
	set_channel_handler(fm_effect_2f_slide, channel);
}

/* The pitch 3/16 of a semitone lower each pass (an octave in the 64 passes), played an octave higher in
   turn every 16 passes; then 11 quieter (set_attenuation) and the next time (fm_effect_2f_retrigger),
   and stop_channel after the fourth. */
void fm_effect_2f_slide(struct channel *channel)
{
	channel->pitch -= 0xC;
	uint16_t pitch = channel->pitch;
	if (channel->timer & 0x10)
		pitch += 0x300;
	set_pitch(pitch, channel);
	channel->timer--;
	if (channel->timer != 0)
		return;
	channel->effect_attenuation += 0xB;
	set_attenuation(channel, channel->effect_attenuation);
	channel->count--;
	if (channel->count != 0)
	{
		fm_effect_2f_retrigger(channel);
		return;
	}
	stop_channel(channel);
}

/* Effect 30's notes after 112 passes: 32 passes, then effect 31's 80. */
void fm_effect_32(struct channel *channel)
{
	channel->count = 0x20;
	set_channel_handler(fm_effect_32_delay, channel);
}

/* Counts down the 32 passes, then starts effect 31 (fm_effect_31). */
void fm_effect_32_delay(struct channel *channel)
{
	channel->count--;
	if (channel->count != 0)
		return;
	fm_effect_31(channel);
}

/* Effect 30's notes after 80 passes. */
void fm_effect_31(struct channel *channel)
{
	channel->count = 0x50;
	set_channel_handler(fm_effect_31_delay, channel);
}

/* Counts down the 80 passes, then starts effect 30 (fm_effect_30). */
void fm_effect_31_delay(struct channel *channel)
{
	channel->count--;
	if (channel->count != 0)
		return;
	fm_effect_30(channel);
}

/* Loads fm_effect_30_patch: 4 rounds of 8 notes, each a whole tone lower (fm_effect_30_retrigger). */
void fm_effect_30(struct channel *channel)
{
	load_patch(fm_effect_30_patch, channel);
	channel->rounds = 4;
	fm_effect_30_retrigger(channel);
}

/* Starts a round: pitch 0x1200 keyed on, 8 notes of 48 passes (fm_effect_30_retrigger_2). */
void fm_effect_30_retrigger(struct channel *channel)
{
	channel->pitch = 0x1200;
	set_pitch(0x1200, channel);
	key_on(channel);
	channel->count = 8;
	channel->timer = 0x30;
	set_channel_handler(fm_effect_30_retrigger_2, channel);
}

/* Every 48 passes, key off and the next note 2 semitones lower, keyed on; after the eighth the next
   round (fm_effect_30_retrigger), and stop_channel after the fourth. */
void fm_effect_30_retrigger_2(struct channel *channel)
{
	channel->timer--;
	if (channel->timer != 0)
		return;
	channel->timer = 0x30;
	channel->count--;
	if (channel->count == 0)
	{
		channel->rounds--;
		if (channel->rounds != 0)
		{
			fm_effect_30_retrigger(channel);
			return;
		}
		stop_channel(channel);
		return;
	}
	key_off(channel);
	channel->pitch -= 0x80;
	set_pitch(channel->pitch, channel);
	key_on(channel);
}

/* Effect 30's notes an eighth of a semitone higher (its own copy of the chain, and of the patch). */
void fm_effect_33(struct channel *channel)
{
	load_patch(fm_effect_33_patch, channel);
	channel->rounds = 4;
	fm_effect_33_retrigger(channel);
}

/* Starts a round: pitch 0x1208 keyed on, 8 notes of 48 passes (fm_effect_33_retrigger_2). */
void fm_effect_33_retrigger(struct channel *channel)
{
	channel->pitch = 0x1208;
	set_pitch(0x1208, channel);
	key_on(channel);
	channel->count = 8;
	channel->timer = 0x30;
	set_channel_handler(fm_effect_33_retrigger_2, channel);
}

/* Every 48 passes, key off and the next note 2 semitones lower, keyed on; after the eighth the next
   round (fm_effect_33_retrigger), and stop_channel after the fourth. */
void fm_effect_33_retrigger_2(struct channel *channel)
{
	channel->timer--;
	if (channel->timer != 0)
		return;
	channel->timer = 0x30;
	channel->count--;
	if (channel->count == 0)
	{
		channel->rounds--;
		if (channel->rounds != 0)
		{
			fm_effect_33_retrigger(channel);
			return;
		}
		stop_channel(channel);
		return;
	}
	key_off(channel);
	channel->pitch -= 0x80;
	set_pitch(channel->pitch, channel);
	key_on(channel);
}

/* Loads fm_effect_34_patch (the right output only): 2 rounds of 8 slow rises (fm_effect_34_setup). */
void fm_effect_34(struct channel *channel)
{
	load_patch(fm_effect_34_patch, channel);
	channel->rounds = 2;
	fm_effect_34_setup(channel);
}

/* Starts a round of 8 rises (fm_effect_34_retrigger). */
void fm_effect_34_setup(struct channel *channel)
{
	channel->count = 8;
	fm_effect_34_retrigger(channel);
}

/* Sets pitch C00 and keys on, for 192 passes of fm_effect_34_slide. */
void fm_effect_34_retrigger(struct channel *channel)
{
	channel->timer = 0xC0;
	channel->pitch = 0xC00;
	set_pitch(0xC00, channel);
	key_on(channel);
	set_channel_handler(fm_effect_34_slide, channel);
}

/* The pitch a 32nd of a semitone higher each pass (6 semitones in the 192 passes); then the next rise
   (fm_effect_34_retrigger); after the eighth, key off and the next round (fm_effect_34_setup), and
   stop_channel after the second. */
void fm_effect_34_slide(struct channel *channel)
{
	channel->pitch += 2;
	set_pitch(channel->pitch, channel);
	channel->timer--;
	if (channel->timer != 0)
		return;
	channel->count--;
	if (channel->count != 0)
	{
		fm_effect_34_retrigger(channel);
		return;
	}
	key_off(channel);
	channel->rounds--;
	if (channel->rounds != 0)
	{
		fm_effect_34_setup(channel);
		return;
	}
	stop_channel(channel);
}

/* Effect 34's rises 32 passes later, on the left output only (fm_effect_35_patch): its own copy of the
   chain. */
void fm_effect_35(struct channel *channel)
{
	channel->count = 0x20;
	set_channel_handler(fm_effect_35_note, channel);
}

/* After the 32 passes, loads fm_effect_35_patch: 2 rounds of 8 slow rises (fm_effect_35_setup). */
void fm_effect_35_note(struct channel *channel)
{
	channel->count--;
	if (channel->count != 0)
		return;
	load_patch(fm_effect_35_patch, channel);
	channel->rounds = 2;
	fm_effect_35_setup(channel);
}

/* Starts a round of 8 rises (fm_effect_35_retrigger). */
void fm_effect_35_setup(struct channel *channel)
{
	channel->count = 8;
	fm_effect_35_retrigger(channel);
}

/* Sets pitch C00 and keys on, for 192 passes of fm_effect_35_slide. */
void fm_effect_35_retrigger(struct channel *channel)
{
	channel->timer = 0xC0;
	channel->pitch = 0xC00;
	set_pitch(0xC00, channel);
	key_on(channel);
	set_channel_handler(fm_effect_35_slide, channel);
}

/* The pitch a 32nd of a semitone higher each pass (6 semitones in the 192 passes); then the next rise
   (fm_effect_35_retrigger); after the eighth, key off and the next round (fm_effect_35_setup), and
   stop_channel after the second. */
void fm_effect_35_slide(struct channel *channel)
{
	channel->pitch += 2;
	set_pitch(channel->pitch, channel);
	channel->timer--;
	if (channel->timer != 0)
		return;
	channel->count--;
	if (channel->count != 0)
	{
		fm_effect_35_retrigger(channel);
		return;
	}
	key_off(channel);
	channel->rounds--;
	if (channel->rounds != 0)
	{
		fm_effect_35_setup(channel);
		return;
	}
	stop_channel(channel);
}

/* Loads fm_effect_36_patch: 24 slow rises from pitch 0x600 (fm_effect_36_retrigger). */
void fm_effect_36(struct channel *channel)
{
	load_patch(fm_effect_36_patch, channel);
	channel->rounds = 0x18;
	fm_effect_36_retrigger(channel);
}

/* Sets pitch 0x600 and keys on, for 128 passes of fm_effect_36_slide. */
void fm_effect_36_retrigger(struct channel *channel)
{
	channel->pitch = 0x600;
	set_pitch(0x600, channel);
	key_on(channel);
	channel->timer = 0x80;
	set_channel_handler(fm_effect_36_slide, channel);
}

/* The pitch a 32nd of a semitone higher each pass (4 semitones in the 128 passes); then the next rise
   (fm_effect_36_retrigger), and stop_channel after the 24th. */
void fm_effect_36_slide(struct channel *channel)
{
	channel->pitch += 2;
	set_pitch(channel->pitch, channel);
	channel->timer--;
	if (channel->timer != 0)
		return;
	channel->rounds--;
	if (channel->rounds != 0)
	{
		fm_effect_36_retrigger(channel);
		return;
	}
	stop_channel(channel);
}

/* Loads fm_effect_37_patch: 5 rounds of a rising chromatic scale (fm_effect_37_retrigger). */
void fm_effect_37(struct channel *channel)
{
	load_patch(fm_effect_37_patch, channel);
	channel->rounds = 5;
	fm_effect_37_retrigger(channel);
}

/* Starts a round: pitch 0x1500 keyed on, 12 notes of 64 passes (fm_effect_37_slide). */
void fm_effect_37_retrigger(struct channel *channel)
{
	channel->pitch = 0x1500;
	set_pitch(0x1500, channel);
	key_on(channel);
	channel->count = 0xC;
	channel->timer = 0x40;
	set_channel_handler(fm_effect_37_slide, channel);
}

/* Every 64 passes the pitch a semitone higher, not keyed again; after the twelfth note the next round
   (fm_effect_37_retrigger), and stop_channel after the fifth. */
void fm_effect_37_slide(struct channel *channel)
{
	channel->timer--;
	if (channel->timer != 0)
		return;
	channel->timer = 0x40;
	channel->count--;
	if (channel->count != 0)
	{
		channel->pitch += 0x40;
		set_pitch(channel->pitch, channel);
		return;
	}
	channel->rounds--;
	if (channel->rounds != 0)
	{
		fm_effect_37_retrigger(channel);
		return;
	}
	stop_channel(channel);
}

/* Loads fm_effect_38_patch (the same as fm_effect_19_patch): a falling note four times
   (fm_effect_38_retrigger), at the attenuation start_sound leaves (0) and then at attenuations 16, 24
   and 32; effect 19's figure from pitch 0x1000, fading slower. */
void fm_effect_38(struct channel *channel)
{
	load_patch(fm_effect_38_patch, channel);
	channel->count = 4;
	channel->effect_attenuation = 8;
	fm_effect_38_retrigger(channel);
}

/* Sets pitch 0x1000 and keys on, for 64 passes of fm_effect_38_slide. */
void fm_effect_38_retrigger(struct channel *channel)
{
	channel->pitch = 0x1000;
	set_pitch(0x1000, channel);
	key_on(channel);
	channel->timer = 0x40;
	set_channel_handler(fm_effect_38_slide, channel);
}

/* The pitch a quarter semitone lower each pass, played an octave higher in turn every 16 passes; after
   the 64 passes 8 quieter (set_attenuation) and the next time (fm_effect_38_retrigger), and stop_channel
   after the fourth. */
void fm_effect_38_slide(struct channel *channel)
{
	channel->pitch -= 0x10;
	uint16_t pitch = channel->pitch;
	if (channel->timer & 0x10)
		pitch += 0x300;
	set_pitch(pitch, channel);
	channel->timer--;
	if (channel->timer != 0)
		return;
	channel->effect_attenuation += 8;
	set_attenuation(channel, channel->effect_attenuation);
	channel->count--;
	if (channel->count != 0)
	{
		fm_effect_38_retrigger(channel);
		return;
	}
	stop_channel(channel);
}
