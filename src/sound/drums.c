/**
 *    Name:        drums.c
 *    Description: the drum routines: a music note's low nibble on a channel with a drum kit runs one
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    01-01-2027
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (Konami, 1991): its sound, decompiled into C by
 *    tools/decompile_sound.py with the names of sound_symbols.txt.
 */
#include "sound.h"

/* FM kit 1's drum 1: its patch at pitch D00, keyed on; fm_drum_1_1_slide then takes the pitch down for
   80 passes. */
void fm_drum_1_1(struct channel *channel)
{
	load_patch(fm_drum_1_1_patch, channel);
	channel->pitch = 0xD00;
	set_pitch(0xD00, channel);
	key_on(channel);
	channel->count = 0x50;
	set_channel_handler(fm_drum_1_1_slide, channel);
}

/* The pitch 0x20 lower each pass (half a semitone), 79 times; at the 80th pass, drum_done. */
void fm_drum_1_1_slide(struct channel *channel)
{
	channel->count--;
	if (channel->count == 0)
	{
		drum_done(channel);
		return;
	}
	channel->pitch -= 0x20;
	set_pitch(channel->pitch, channel);
}

/* FM kit 1's drum 2: its patch at pitch C70, keyed on; fm_drum_1_2_hold then counts 255 passes. */
void fm_drum_1_2(struct channel *channel)
{
	load_patch(fm_drum_1_2_patch, channel);
	set_pitch(0xC70, channel);
	key_on(channel);
	channel->count = 0xFF;
	set_channel_handler(fm_drum_1_2_hold, channel);
}

/* Counts the passes down, then drum_done; the note rings on all the while. */
void fm_drum_1_2_hold(struct channel *channel)
{
	channel->count--;
	if (channel->count != 0)
		return;
	drum_done(channel);
}

/* FM kit 1's drum 3: its patch at pitch E00, keyed on; fm_drum_1_3_hold then counts 128 passes. */
void fm_drum_1_3(struct channel *channel)
{
	load_patch(fm_drum_1_3_patch, channel);
	set_pitch(0xE00, channel);
	key_on(channel);
	channel->count = 0x80;
	set_channel_handler(fm_drum_1_3_hold, channel);
}

/* Counts the passes down, then drum_done; the note rings on all the while. */
void fm_drum_1_3_hold(struct channel *channel)
{
	channel->count--;
	if (channel->count != 0)
		return;
	drum_done(channel);
}

/* FM kit 1's drum 4: drum 3 with another patch (the same connection, other operators) at pitch E00,
   keyed on; fm_drum_1_4_hold then counts 128 passes. */
void fm_drum_1_4(struct channel *channel)
{
	load_patch(fm_drum_1_4_patch, channel);
	set_pitch(0xE00, channel);
	key_on(channel);
	channel->count = 0x80;
	set_channel_handler(fm_drum_1_4_hold, channel);
}

/* Counts the passes down, then drum_done; the note rings on all the while. */
void fm_drum_1_4_hold(struct channel *channel)
{
	channel->count--;
	if (channel->count != 0)
		return;
	drum_done(channel);
}

/* FM kit 1's drum 5: its patch at pitch E00, keyed on; fm_drum_1_5_slide then takes the pitch down for
   768 passes. */
void fm_drum_1_5(struct channel *channel)
{
	load_patch(fm_drum_1_5_patch, channel);
	channel->pitch = 0xE00;
	set_pitch(0xE00, channel);
	key_on(channel);
	channel->passes = 0x300;
	set_channel_handler(fm_drum_1_5_slide, channel);
}

/* The pitch 0C lower each pass (3/16 of a semitone), for 768 passes, then drum_done; it runs off the
   bottom of set_pitch's range twice, and the wrap takes it back up each time. */
void fm_drum_1_5_slide(struct channel *channel)
{
	channel->pitch -= 0xC;
	set_pitch(channel->pitch, channel);
	channel->passes--;
	if (channel->passes != 0)
		return;
	drum_done(channel);
}

/* FM kit 1's drum 6: drum 5 a major third lower (pitch D00), its patch drum 5's on both outputs; then
   fm_drum_1_6_slide. */
void fm_drum_1_6(struct channel *channel)
{
	load_patch(fm_drum_1_6_patch, channel);
	channel->pitch = 0xD00;
	set_pitch(0xD00, channel);
	key_on(channel);
	channel->passes = 0x300;
	set_channel_handler(fm_drum_1_6_slide, channel);
}

/* The pitch 0C lower each pass, for 768 passes, then drum_done; it runs off the bottom of set_pitch's
   range twice, and the wrap takes it back up each time. */
void fm_drum_1_6_slide(struct channel *channel)
{
	channel->pitch -= 0xC;
	set_pitch(channel->pitch, channel);
	channel->passes--;
	if (channel->passes != 0)
		return;
	drum_done(channel);
}

/* FM kit 1's drum 7: drum 5 two major thirds lower (pitch C00), its patch drum 5's on both outputs with
   less feedback; then fm_drum_1_7_slide. */
void fm_drum_1_7(struct channel *channel)
{
	load_patch(fm_drum_1_7_patch, channel);
	channel->pitch = 0xC00;
	set_pitch(0xC00, channel);
	key_on(channel);
	channel->passes = 0x300;
	set_channel_handler(fm_drum_1_7_slide, channel);
}

/* The pitch 0C lower each pass, for 768 passes, then drum_done; it runs off the bottom of set_pitch's
   range twice, and the wrap takes it back up each time. */
void fm_drum_1_7_slide(struct channel *channel)
{
	channel->pitch -= 0xC;
	set_pitch(channel->pitch, channel);
	channel->passes--;
	if (channel->passes != 0)
		return;
	drum_done(channel);
}

/* FM kit 1's drum 8: its patch at pitch 0x900, keyed on; fm_drum_1_8_slide then takes the pitch down for
   768 passes. */
void fm_drum_1_8(struct channel *channel)
{
	load_patch(fm_drum_1_8_patch, channel);
	channel->pitch = 0x900;
	set_pitch(0x900, channel);
	key_on(channel);
	channel->passes = 0x300;
	set_channel_handler(fm_drum_1_8_slide, channel);
}

/* The pitch 2 lower each pass (1/32 of a semitone), for 768 passes (two octaves, down to pitch 0x300),
   then drum_done. */
void fm_drum_1_8_slide(struct channel *channel)
{
	channel->pitch -= 2;
	set_pitch(channel->pitch, channel);
	channel->passes--;
	if (channel->passes != 0)
		return;
	drum_done(channel);
}

/* FM kit 1's drums 9 to F: nothing played (drum_done at once): the note is a rest. */
void fm_drum_1_9(struct channel *channel)
{
	drum_done(channel);
}

/* FM kit 2's drum 1: its patch (the right output only), then rising sweeps until the track's next note
   (fm_drum_2_1_setup). */
void fm_drum_2_1(struct channel *channel)
{
	load_patch(fm_drum_2_1_patch, channel);
	fm_drum_2_1_setup(channel);
}

/* Ten sweeps to go (count), then fm_drum_2_1_retrigger. */
void fm_drum_2_1_setup(struct channel *channel)
{
	channel->count = 0xA;
	fm_drum_2_1_retrigger(channel);
}

/* A sweep: the pitch from C00, keyed on, 192 passes (timer) of fm_drum_2_1_slide. */
void fm_drum_2_1_retrigger(struct channel *channel)
{
	channel->timer = 0xC0;
	channel->pitch = 0xC00;
	set_pitch(0xC00, channel);
	key_on(channel);
	set_channel_handler(fm_drum_2_1_slide, channel);
}

/* The pitch 2 higher each pass (six semitones in a sweep); at the sweep's end the next one
   (fm_drum_2_1_retrigger), and after the tenth, key off and ten more (fm_drum_2_1_setup). */
void fm_drum_2_1_slide(struct channel *channel)
{
	channel->pitch += 2;
	set_pitch(channel->pitch, channel);
	channel->timer--;
	if (channel->timer != 0)
		return;
	channel->count--;
	if (channel->count != 0)
	{
		fm_drum_2_1_retrigger(channel);
		return;
	}
	key_off(channel);
	fm_drum_2_1_setup(channel);
}

/* FM kit 2's drum 2: drum 1 on the left output (its patch is drum 1's but for that), rising sweeps until
   the track's next note (fm_drum_2_2_setup). */
void fm_drum_2_2(struct channel *channel)
{
	load_patch(fm_drum_2_2_patch, channel);
	fm_drum_2_2_setup(channel);
}

/* Ten sweeps to go (count), then fm_drum_2_2_retrigger. */
void fm_drum_2_2_setup(struct channel *channel)
{
	channel->count = 0xA;
	fm_drum_2_2_retrigger(channel);
}

/* A sweep: the pitch from C00, keyed on, 192 passes (timer) of fm_drum_2_2_slide. */
void fm_drum_2_2_retrigger(struct channel *channel)
{
	channel->timer = 0xC0;
	channel->pitch = 0xC00;
	set_pitch(0xC00, channel);
	key_on(channel);
	set_channel_handler(fm_drum_2_2_slide, channel);
}

/* The pitch 2 higher each pass (six semitones in a sweep); at the sweep's end the next one
   (fm_drum_2_2_retrigger), and after the tenth, key off and ten more (fm_drum_2_2_setup). */
void fm_drum_2_2_slide(struct channel *channel)
{
	channel->pitch += 2;
	set_pitch(channel->pitch, channel);
	channel->timer--;
	if (channel->timer != 0)
		return;
	channel->count--;
	if (channel->count != 0)
	{
		fm_drum_2_2_retrigger(channel);
		return;
	}
	key_off(channel);
	fm_drum_2_2_setup(channel);
}

/* FM kit 2's drum 3: its patch, then rising sweeps until the track's next note (fm_drum_2_3_retrigger). */
void fm_drum_2_3(struct channel *channel)
{
	load_patch(fm_drum_2_3_patch, channel);
	fm_drum_2_3_retrigger(channel);
}

/* A sweep: the pitch from 0x600, keyed on, 128 passes (timer) of fm_drum_2_3_slide. */
void fm_drum_2_3_retrigger(struct channel *channel)
{
	channel->pitch = 0x600;
	set_pitch(0x600, channel);
	key_on(channel);
	channel->timer = 0x80;
	set_channel_handler(fm_drum_2_3_slide, channel);
}

/* The pitch 2 higher each pass (four semitones in a sweep), then the next sweep (fm_drum_2_3_retrigger). */
void fm_drum_2_3_slide(struct channel *channel)
{
	channel->pitch += 2;
	set_pitch(channel->pitch, channel);
	channel->timer--;
	if (channel->timer != 0)
		return;
	fm_drum_2_3_retrigger(channel);
}

/* FM kit 2's drum 4: a note that wanders up and down at random until the track's next note: the random
   numbers from their start, its patch at pitch 0x1700, then fm_drum_2_4_retrigger. */
void fm_drum_2_4(struct channel *channel)
{
	channel->random_index = 0;
	load_patch(fm_drum_2_4_patch, channel);
	channel->pitch = 0x1700;
	set_pitch(0x1700, channel);
	fm_drum_2_4_retrigger(channel);
}

/* Keys the note on for 6144 passes, a first random turn (fm_drum_2_4_random_turn), then
   fm_drum_2_4_slide. */
void fm_drum_2_4_retrigger(struct channel *channel)
{
	key_on(channel);
	channel->passes = 0x1800;
	fm_drum_2_4_random_turn(channel);
	set_channel_handler(fm_drum_2_4_slide, channel);
}

/* The pitch_step added to the pitch each pass; below 0x800 a new random step up
   (fm_drum_2_4_random_step), from 0x1700 up a new one down (fm_drum_2_4_random_step_down), and a random
   turn when the timer runs out; after the 6144 passes, key off and fm_drum_2_4_retrigger again. */
void fm_drum_2_4_slide(struct channel *channel)
{
	channel->pitch += channel->pitch_step;
	set_pitch(channel->pitch, channel);
	if ((channel->pitch >> 8) < 8)
		fm_drum_2_4_random_step(channel);
	if ((channel->pitch >> 8) >= 0x17)
		fm_drum_2_4_random_step_down(channel);
	channel->timer--;
	if (channel->timer == 0)
		fm_drum_2_4_random_turn(channel);
	channel->passes--;
	if (channel->passes != 0)
		return;
	key_off(channel);
	fm_drum_2_4_retrigger(channel);
}

/* A new timer and a new pitch_step up, 0 to 1F, from the next two random numbers
   (fm_drum_2_4_next_random). */
void fm_drum_2_4_random_step(struct channel *channel)
{
	channel->timer = fm_drum_2_4_next_random(channel);
	channel->pitch_step = fm_drum_2_4_next_random(channel) & 0x1F;
}

/* A new timer and pitch_step (fm_drum_2_4_random_step), turned down (fm_drum_2_4_reverse). */
void fm_drum_2_4_random_step_down(struct channel *channel)
{
	fm_drum_2_4_random_step(channel);
	fm_drum_2_4_reverse(channel);
}

/* The pitch_step negated: the wandering turns the other way. */
void fm_drum_2_4_reverse(struct channel *channel)
{
	channel->pitch_step = -channel->pitch_step;
}

/* A new timer and pitch_step (fm_drum_2_4_random_step), turned down when the next random number is odd
   (fm_drum_2_4_reverse). */
void fm_drum_2_4_random_turn(struct channel *channel)
{
	fm_drum_2_4_random_step(channel);
	if (!(fm_drum_2_4_next_random(channel) & 1))
		return;
	fm_drum_2_4_reverse(channel);
}

/* The next random number: random_numbers' at random_index, which moves on by one (the same 256 over and
   over). */
uint8_t fm_drum_2_4_next_random(struct channel *channel)
{
	uint8_t random = random_numbers[channel->random_index];

	channel->random_index++;
	return random;
}

/* FM kit 2's drum 5: its patch, then a note that climbs a semitone at a time, over and over until the
   track's next note (fm_drum_2_5_retrigger). */
void fm_drum_2_5(struct channel *channel)
{
	load_patch(fm_drum_2_5_patch, channel);
	fm_drum_2_5_retrigger(channel);
}

/* The pitch from 0x1500, keyed on: twelve steps (count) of 64 passes (timer) in fm_drum_2_5_slide. */
void fm_drum_2_5_retrigger(struct channel *channel)
{
	channel->pitch = 0x1500;
	set_pitch(0x1500, channel);
	key_on(channel);
	channel->count = 0xC;
	channel->timer = 0x40;
	set_channel_handler(fm_drum_2_5_slide, channel);
}

/* Every 64 passes the pitch 0x40 higher (a semitone), 11 times; at the twelfth, fm_drum_2_5_retrigger
   again. */
void fm_drum_2_5_slide(struct channel *channel)
{
	channel->timer--;
	if (channel->timer != 0)
		return;
	channel->timer = 0x40;
	channel->count--;
	if (channel->count == 0)
	{
		fm_drum_2_5_retrigger(channel);
		return;
	}
	channel->pitch += 0x40;
	set_pitch(channel->pitch, channel);
}

/* FM kit 2's drums 6 to F: nothing played (drum_done at once): the note is a rest. */
void fm_drum_2_6(struct channel *channel)
{
	drum_done(channel);
}

/* PCM kit 1's drum 1: sample 125 at its own pitch, panned 4, keyed on and left ringing (drum_done). */
void pcm_drum_1_1(struct channel *channel)
{
	pcm_load_patch(pcm_drum_1_1_patch, channel);
	set_pan(channel, 4);
	key_on(channel);
	drum_done(channel);
}

/* PCM kit 1's drum 2: sample 127 at its own pitch, panned 3, keyed on and left ringing (drum_done). */
void pcm_drum_1_2(struct channel *channel)
{
	pcm_load_patch(pcm_drum_1_2_patch, channel);
	set_pan(channel, 3);
	key_on(channel);
	drum_done(channel);
}

/* PCM kit 1's drum 3: sample 133 at pitch F40, panned 7, keyed on and left ringing (drum_done). */
void pcm_drum_1_3(struct channel *channel)
{
	pcm_load_patch(pcm_drum_1_3_patch, channel);
	set_pitch(0xF40, channel);
	set_pan(channel, 7);
	key_on(channel);
	drum_done(channel);
}

/* PCM kit 1's drum 4: sample 133 at pitch F20, panned 4, keyed on and left ringing (drum_done). */
void pcm_drum_1_4(struct channel *channel)
{
	pcm_load_patch(pcm_drum_1_4_patch, channel);
	set_pitch(0xF20, channel);
	set_pan(channel, 4);
	key_on(channel);
	drum_done(channel);
}

/* PCM kit 1's drum 5: sample 133 at pitch F00, panned 1, keyed on and left ringing (drum_done). */
void pcm_drum_1_5(struct channel *channel)
{
	pcm_load_patch(pcm_drum_1_5_patch, channel);
	set_pitch(0xF00, channel);
	set_pan(channel, 1);
	key_on(channel);
	drum_done(channel);
}

/* PCM kit 1's drum 6: sample 133 at pitch EE0, panned 7, keyed on and left ringing (drum_done). */
void pcm_drum_1_6(struct channel *channel)
{
	pcm_load_patch(pcm_drum_1_6_patch, channel);
	set_pitch(0xEE0, channel);
	set_pan(channel, 7);
	key_on(channel);
	drum_done(channel);
}

/* PCM kit 1's drum 7: sample 132 at its own pitch, panned 6, keyed on and left ringing (drum_done). */
void pcm_drum_1_7(struct channel *channel)
{
	pcm_load_patch(pcm_drum_1_7_patch, channel);
	set_pan(channel, 6);
	key_on(channel);
	drum_done(channel);
}

/* PCM kit 1's drum 8: sample 135 at its own pitch, panned 5, keyed on and left ringing (drum_done). */
void pcm_drum_1_8(struct channel *channel)
{
	pcm_load_patch(pcm_drum_1_8_patch, channel);
	set_pan(channel, 5);
	key_on(channel);
	drum_done(channel);
}

/* PCM kit 1's drum 9: sample 139 at its own pitch, panned 1, keyed on and left ringing (drum_done). */
void pcm_drum_1_9(struct channel *channel)
{
	pcm_load_patch(pcm_drum_1_9_patch, channel);
	set_pan(channel, 1);
	key_on(channel);
	drum_done(channel);
}

/* PCM kit 1's drum A: sample 141 at its own pitch, panned 6, keyed on and left ringing (drum_done). */
void pcm_drum_1_a(struct channel *channel)
{
	pcm_load_patch(pcm_drum_1_a_patch, channel);
	set_pan(channel, 6);
	key_on(channel);
	drum_done(channel);
}

/* PCM kit 1's drum B: sample 160, panned 6, keyed on; then pcm_drum_1_b_note for sample 161 and then
   162, neither of them heard. */
void pcm_drum_1_b(struct channel *channel)
{
	pcm_load_patch(pcm_drum_1_b_patch, channel);
	set_pan(channel, 6);
	key_on(channel);
	set_channel_handler(pcm_drum_1_b_note, channel);
}

/* When the voice has ended (pcm_voice_ended): sample 161, whose key_on does nothing (pcm_keyed still
   holds the voice), then pcm_drum_1_b_note_2. */
void pcm_drum_1_b_note(struct channel *channel)
{
	if (!pcm_voice_ended(channel))
		return;
	pcm_load_patch(pcm_drum_1_b_patch_2, channel);
	key_on(channel);
	set_channel_handler(pcm_drum_1_b_note_2, channel);
}

/* When the voice has ended: sample 162, whose key_on does nothing either, then drum_done. */
void pcm_drum_1_b_note_2(struct channel *channel)
{
	if (!pcm_voice_ended(channel))
		return;
	pcm_load_patch(pcm_drum_1_b_patch_3, channel);
	key_on(channel);
	drum_done(channel);
}

/* PCM kit 1's drum C: drum B 16 passes later (count) and panned 2, in pcm_drum_1_c_note. */
void pcm_drum_1_c(struct channel *channel)
{
	channel->count = 0x10;
	set_channel_handler(pcm_drum_1_c_note, channel);
}

/* After the 16 passes, sample 160, panned 2, keyed on; then pcm_drum_1_c_note_2 for sample 161 and then
   162, neither of them heard. */
void pcm_drum_1_c_note(struct channel *channel)
{
	channel->count--;
	if (channel->count != 0)
		return;
	pcm_load_patch(pcm_drum_1_c_patch, channel);
	set_pan(channel, 2);
	key_on(channel);
	set_channel_handler(pcm_drum_1_c_note_2, channel);
}

/* When the voice has ended (pcm_voice_ended): sample 161, whose key_on does nothing (pcm_keyed still
   holds the voice), then pcm_drum_1_c_note_3. */
void pcm_drum_1_c_note_2(struct channel *channel)
{
	if (!pcm_voice_ended(channel))
		return;
	pcm_load_patch(pcm_drum_1_c_patch_2, channel);
	key_on(channel);
	set_channel_handler(pcm_drum_1_c_note_3, channel);
}

/* When the voice has ended: sample 162, whose key_on does nothing either, then drum_done. */
void pcm_drum_1_c_note_3(struct channel *channel)
{
	if (!pcm_voice_ended(channel))
		return;
	pcm_load_patch(pcm_drum_1_c_patch_3, channel);
	key_on(channel);
	drum_done(channel);
}

/* PCM kit 1's drums D and E: nothing played (drum_done at once). */
void pcm_drum_1_d(struct channel *channel)
{
	drum_done(channel);
}

/* PCM kit 1's drum F: sample 98 at its own pitch, panned 4, keyed on and left ringing (drum_done). */
void pcm_drum_1_f(struct channel *channel)
{
	pcm_load_patch(pcm_drum_1_f_patch, channel);
	set_pan(channel, 4);
	key_on(channel);
	drum_done(channel);
}

/* PCM kit 2's drum 1: sample 126 at its own pitch, panned 4, keyed on and left ringing (drum_done). */
void pcm_drum_2_1(struct channel *channel)
{
	pcm_load_patch(pcm_drum_2_1_patch, channel);
	set_pan(channel, 4);
	key_on(channel);
	drum_done(channel);
}

/* PCM kit 2's drum 2: sample 128 at its own pitch, panned 4, keyed on and left ringing (drum_done). */
void pcm_drum_2_2(struct channel *channel)
{
	pcm_load_patch(pcm_drum_2_2_patch, channel);
	set_pan(channel, 4);
	key_on(channel);
	drum_done(channel);
}

/* PCM kit 2's drum 3: sample 134 at pitch F40, panned 7, keyed on and left ringing (drum_done). */
void pcm_drum_2_3(struct channel *channel)
{
	pcm_load_patch(pcm_drum_2_3_patch, channel);
	set_pitch(0xF40, channel);
	set_pan(channel, 7);
	key_on(channel);
	drum_done(channel);
}

/* PCM kit 2's drum 4: sample 134 at pitch F20, panned 4, keyed on and left ringing (drum_done). */
void pcm_drum_2_4(struct channel *channel)
{
	pcm_load_patch(pcm_drum_2_4_patch, channel);
	set_pitch(0xF20, channel);
	set_pan(channel, 4);
	key_on(channel);
	drum_done(channel);
}

/* PCM kit 2's drum 5: sample 134 at pitch F00, panned 1, keyed on and left ringing (drum_done). */
void pcm_drum_2_5(struct channel *channel)
{
	pcm_load_patch(pcm_drum_2_5_patch, channel);
	set_pitch(0xF00, channel);
	set_pan(channel, 1);
	key_on(channel);
	drum_done(channel);
}

/* PCM kit 2's drum 6: sample 134 at pitch EE0, panned 7, keyed on and left ringing (drum_done). */
void pcm_drum_2_6(struct channel *channel)
{
	pcm_load_patch(pcm_drum_2_6_patch, channel);
	set_pitch(0xEE0, channel);
	set_pan(channel, 7);
	key_on(channel);
	drum_done(channel);
}

/* PCM kit 2's drum 7: sample 132 at its own pitch, panned 6, keyed on and left ringing (drum_done). */
void pcm_drum_2_7(struct channel *channel)
{
	pcm_load_patch(pcm_drum_2_7_patch, channel);
	set_pan(channel, 6);
	key_on(channel);
	drum_done(channel);
}

/* PCM kit 2's drum 8: sample 135 at its own pitch, panned 4, keyed on and left ringing (drum_done). */
void pcm_drum_2_8(struct channel *channel)
{
	pcm_load_patch(pcm_drum_2_8_patch, channel);
	set_pan(channel, 4);
	key_on(channel);
	drum_done(channel);
}

/* PCM kit 2's drum 9: sample 139 at its own pitch, panned 7, keyed on and left ringing (drum_done). */
void pcm_drum_2_9(struct channel *channel)
{
	pcm_load_patch(pcm_drum_2_9_patch, channel);
	set_pan(channel, 7);
	key_on(channel);
	drum_done(channel);
}

/* PCM kit 2's drum A: sample 131 at its own pitch, panned 1, keyed on and left ringing (drum_done). */
void pcm_drum_2_a(struct channel *channel)
{
	pcm_load_patch(pcm_drum_2_a_patch, channel);
	set_pan(channel, 1);
	key_on(channel);
	drum_done(channel);
}

/* PCM kit 2's drum B: sample 136 at its own pitch, panned 6, keyed on and left ringing (drum_done). */
void pcm_drum_2_b(struct channel *channel)
{
	pcm_load_patch(pcm_drum_2_b_patch, channel);
	set_pan(channel, 6);
	key_on(channel);
	drum_done(channel);
}

/* PCM kit 2's drum C: sample 142 at its own pitch, panned 2, keyed on and left ringing (drum_done). */
void pcm_drum_2_c(struct channel *channel)
{
	pcm_load_patch(pcm_drum_2_c_patch, channel);
	set_pan(channel, 2);
	key_on(channel);
	drum_done(channel);
}

/* PCM kit 2's drum D: sample 143 at its own pitch, panned 3, keyed on and left ringing (drum_done). */
void pcm_drum_2_d(struct channel *channel)
{
	pcm_load_patch(pcm_drum_2_d_patch, channel);
	set_pan(channel, 3);
	key_on(channel);
	drum_done(channel);
}

/* PCM kit 2's drum E: sample 146 at its own pitch, panned 4, keyed on and left ringing (drum_done). */
void pcm_drum_2_e(struct channel *channel)
{
	pcm_load_patch(pcm_drum_2_e_patch, channel);
	set_pan(channel, 4);
	key_on(channel);
	drum_done(channel);
}

/* PCM kit 2's drum F: sample 147 at its own pitch, panned 3, keyed on and left ringing (drum_done). */
void pcm_drum_2_f(struct channel *channel)
{
	pcm_load_patch(pcm_drum_2_f_patch, channel);
	set_pan(channel, 3);
	key_on(channel);
	drum_done(channel);
}

/* PCM kit 3's drum 1: sample 125 at its own pitch, panned 4, keyed on and left ringing (drum_done). */
void pcm_drum_3_1(struct channel *channel)
{
	pcm_load_patch(pcm_drum_3_1_patch, channel);
	set_pan(channel, 4);
	key_on(channel);
	drum_done(channel);
}

/* PCM kit 3's drum 2: sample 129 at its own pitch, panned 4, keyed on and left ringing (drum_done). */
void pcm_drum_3_2(struct channel *channel)
{
	pcm_load_patch(pcm_drum_3_2_patch, channel);
	set_pan(channel, 4);
	key_on(channel);
	drum_done(channel);
}

/* PCM kit 3's drum 3: sample 133 at pitch F40, panned 4, keyed on and left ringing (drum_done). */
void pcm_drum_3_3(struct channel *channel)
{
	pcm_load_patch(pcm_drum_3_3_patch, channel);
	set_pitch(0xF40, channel);
	set_pan(channel, 4);
	key_on(channel);
	drum_done(channel);
}

/* PCM kit 3's drum 4: sample 133 at pitch F20, panned 3, keyed on and left ringing (drum_done). */
void pcm_drum_3_4(struct channel *channel)
{
	pcm_load_patch(pcm_drum_3_4_patch, channel);
	set_pitch(0xF20, channel);
	set_pan(channel, 3);
	key_on(channel);
	drum_done(channel);
}

/* PCM kit 3's drum 5: sample 133 at pitch F00, panned 6, keyed on and left ringing (drum_done). */
void pcm_drum_3_5(struct channel *channel)
{
	pcm_load_patch(pcm_drum_3_5_patch, channel);
	set_pitch(0xF00, channel);
	set_pan(channel, 6);
	key_on(channel);
	drum_done(channel);
}

/* PCM kit 3's drum 6: sample 133 at pitch EE0, panned 5, keyed on and left ringing (drum_done). */
void pcm_drum_3_6(struct channel *channel)
{
	pcm_load_patch(pcm_drum_3_6_patch, channel);
	set_pitch(0xEE0, channel);
	set_pan(channel, 5);
	key_on(channel);
	drum_done(channel);
}

/* PCM kit 3's drum 7: sample 131 at its own pitch, panned 7, keyed on and left ringing (drum_done). */
void pcm_drum_3_7(struct channel *channel)
{
	pcm_load_patch(pcm_drum_3_7_patch, channel);
	set_pan(channel, 7);
	key_on(channel);
	drum_done(channel);
}

/* PCM kit 3's drum 8: sample 135 at its own pitch, panned 5, keyed on and left ringing (drum_done). */
void pcm_drum_3_8(struct channel *channel)
{
	pcm_load_patch(pcm_drum_3_8_patch, channel);
	set_pan(channel, 5);
	key_on(channel);
	drum_done(channel);
}

/* PCM kit 3's drum 9: sample 139 at its own pitch, panned 1, keyed on and left ringing (drum_done). */
void pcm_drum_3_9(struct channel *channel)
{
	pcm_load_patch(pcm_drum_3_9_patch, channel);
	set_pan(channel, 1);
	key_on(channel);
	drum_done(channel);
}

/* PCM kit 3's drum A: sample 128 at its own pitch, panned 5, keyed on and left ringing (drum_done). */
void pcm_drum_3_a(struct channel *channel)
{
	pcm_load_patch(pcm_drum_3_a_patch, channel);
	set_pan(channel, 5);
	key_on(channel);
	drum_done(channel);
}

/* PCM kit 3's drum B: sample 136 at its own pitch, panned 3, keyed on and left ringing (drum_done). */
void pcm_drum_3_b(struct channel *channel)
{
	pcm_load_patch(pcm_drum_3_b_patch, channel);
	set_pan(channel, 3);
	key_on(channel);
	drum_done(channel);
}

/* PCM kit 3's drum C: sample 142 at its own pitch, panned 2, keyed on and left ringing (drum_done). */
void pcm_drum_3_c(struct channel *channel)
{
	pcm_load_patch(pcm_drum_3_c_patch, channel);
	set_pan(channel, 2);
	key_on(channel);
	drum_done(channel);
}

/* PCM kit 3's drum D: sample 143 at its own pitch, panned 6, keyed on and left ringing (drum_done). */
void pcm_drum_3_d(struct channel *channel)
{
	pcm_load_patch(pcm_drum_3_d_patch, channel);
	set_pan(channel, 6);
	key_on(channel);
	drum_done(channel);
}

/* PCM kit 3's drum E: sample 61 at its own pitch, panned 3, keyed on and left ringing (drum_done). */
void pcm_drum_3_e(struct channel *channel)
{
	pcm_load_patch(pcm_drum_3_e_patch, channel);
	set_pan(channel, 3);
	key_on(channel);
	drum_done(channel);
}

/* PCM kit 3's drum F: sample 63 at its own pitch, panned 5, keyed on and left ringing (drum_done). */
void pcm_drum_3_f(struct channel *channel)
{
	pcm_load_patch(pcm_drum_3_f_patch, channel);
	set_pan(channel, 5);
	key_on(channel);
	drum_done(channel);
}

/* PCM kit 4's drum 1: sample 125 at its own pitch, panned 4, keyed on and left ringing (drum_done). */
void pcm_drum_4_1(struct channel *channel)
{
	pcm_load_patch(pcm_drum_4_1_patch, channel);
	set_pan(channel, 4);
	key_on(channel);
	drum_done(channel);
}

/* PCM kit 4's drum 2: sample 129 at its own pitch, panned 4, keyed on and left ringing (drum_done). */
void pcm_drum_4_2(struct channel *channel)
{
	pcm_load_patch(pcm_drum_4_2_patch, channel);
	set_pan(channel, 4);
	key_on(channel);
	drum_done(channel);
}

/* PCM kit 4's drum 3: sample 68 at its own pitch, panned 6, keyed on and left ringing (drum_done). */
void pcm_drum_4_3(struct channel *channel)
{
	pcm_load_patch(pcm_drum_4_3_patch, channel);
	set_pan(channel, 6);
	key_on(channel);
	drum_done(channel);
}

/* PCM kit 4's drum 4: sample 133 at pitch F20, panned 2, keyed on and left ringing (drum_done). */
void pcm_drum_4_4(struct channel *channel)
{
	pcm_load_patch(pcm_drum_4_4_patch, channel);
	set_pitch(0xF20, channel);
	set_pan(channel, 2);
	key_on(channel);
	drum_done(channel);
}

/* PCM kit 4's drum 5: sample 133 at pitch F00, panned 6, keyed on and left ringing (drum_done). */
void pcm_drum_4_5(struct channel *channel)
{
	pcm_load_patch(pcm_drum_4_5_patch, channel);
	set_pitch(0xF00, channel);
	set_pan(channel, 6);
	key_on(channel);
	drum_done(channel);
}

/* PCM kit 4's drum 6: sample 133 at pitch EE0, panned 3, keyed on and left ringing (drum_done). */
void pcm_drum_4_6(struct channel *channel)
{
	pcm_load_patch(pcm_drum_4_6_patch, channel);
	set_pitch(0xEE0, channel);
	set_pan(channel, 3);
	key_on(channel);
	drum_done(channel);
}

/* PCM kit 4's drum 7: sample 131 at its own pitch, panned 7, keyed on and left ringing (drum_done). */
void pcm_drum_4_7(struct channel *channel)
{
	pcm_load_patch(pcm_drum_4_7_patch, channel);
	set_pan(channel, 7);
	key_on(channel);
	drum_done(channel);
}

/* PCM kit 4's drum 8: sample 135 at its own pitch, panned 5, keyed on and left ringing (drum_done). */
void pcm_drum_4_8(struct channel *channel)
{
	pcm_load_patch(pcm_drum_4_8_patch, channel);
	set_pan(channel, 5);
	key_on(channel);
	drum_done(channel);
}

/* PCM kit 4's drum 9: sample 139 at its own pitch, panned 1, keyed on and left ringing (drum_done). */
void pcm_drum_4_9(struct channel *channel)
{
	pcm_load_patch(pcm_drum_4_9_patch, channel);
	set_pan(channel, 1);
	key_on(channel);
	drum_done(channel);
}

/* PCM kit 4's drum A: sample 140 at its own pitch, panned 5, keyed on and left ringing (drum_done). */
void pcm_drum_4_a(struct channel *channel)
{
	pcm_load_patch(pcm_drum_4_a_patch, channel);
	set_pan(channel, 5);
	key_on(channel);
	drum_done(channel);
}

/* PCM kit 4's drum B: sample 137 at its own pitch, panned 3, keyed on and left ringing (drum_done). */
void pcm_drum_4_b(struct channel *channel)
{
	pcm_load_patch(pcm_drum_4_b_patch, channel);
	set_pan(channel, 3);
	key_on(channel);
	drum_done(channel);
}

/* PCM kit 4's drum C: sample 142 at its own pitch, panned 2, keyed on and left ringing (drum_done). */
void pcm_drum_4_c(struct channel *channel)
{
	pcm_load_patch(pcm_drum_4_c_patch, channel);
	set_pan(channel, 2);
	key_on(channel);
	drum_done(channel);
}

/* PCM kit 4's drum D: sample 143 at its own pitch, panned 6, keyed on and left ringing (drum_done). */
void pcm_drum_4_d(struct channel *channel)
{
	pcm_load_patch(pcm_drum_4_d_patch, channel);
	set_pan(channel, 6);
	key_on(channel);
	drum_done(channel);
}

/* PCM kit 4's drum E: sample 147 at its own pitch, panned 4, keyed on and left ringing (drum_done). */
void pcm_drum_4_e(struct channel *channel)
{
	pcm_load_patch(pcm_drum_4_e_patch, channel);
	set_pan(channel, 4);
	key_on(channel);
	drum_done(channel);
}

/* PCM kit 4's drum F: sample 72 at its own pitch, panned 4, keyed on and left ringing (drum_done). */
void pcm_drum_4_f(struct channel *channel)
{
	pcm_load_patch(pcm_drum_4_f_patch, channel);
	set_pan(channel, 4);
	key_on(channel);
	drum_done(channel);
}

/* PCM kit 5's drum 1: sample 125 at its own pitch, panned 4, keyed on and left ringing (drum_done). */
void pcm_drum_5_1(struct channel *channel)
{
	pcm_load_patch(pcm_drum_5_1_patch, channel);
	set_pan(channel, 4);
	key_on(channel);
	drum_done(channel);
}

/* PCM kit 5's drum 2: sample 127 at its own pitch, panned 4, keyed on and left ringing (drum_done). */
void pcm_drum_5_2(struct channel *channel)
{
	pcm_load_patch(pcm_drum_5_2_patch, channel);
	set_pan(channel, 4);
	key_on(channel);
	drum_done(channel);
}

/* PCM kit 5's drum 3: sample 133 at pitch F40, panned 7, keyed on and left ringing (drum_done). */
void pcm_drum_5_3(struct channel *channel)
{
	pcm_load_patch(pcm_drum_5_3_patch, channel);
	set_pitch(0xF40, channel);
	set_pan(channel, 7);
	key_on(channel);
	drum_done(channel);
}

/* PCM kit 5's drum 4: sample 133 at pitch F20, panned 4, keyed on and left ringing (drum_done). */
void pcm_drum_5_4(struct channel *channel)
{
	pcm_load_patch(pcm_drum_5_4_patch, channel);
	set_pitch(0xF20, channel);
	set_pan(channel, 4);
	key_on(channel);
	drum_done(channel);
}

/* PCM kit 5's drum 5: sample 133 at pitch F00, panned 1, keyed on and left ringing (drum_done). */
void pcm_drum_5_5(struct channel *channel)
{
	pcm_load_patch(pcm_drum_5_5_patch, channel);
	set_pitch(0xF00, channel);
	set_pan(channel, 1);
	key_on(channel);
	drum_done(channel);
}

/* PCM kit 5's drum 6: sample 133 at pitch EE0, panned 7, keyed on and left ringing (drum_done). */
void pcm_drum_5_6(struct channel *channel)
{
	pcm_load_patch(pcm_drum_5_6_patch, channel);
	set_pitch(0xEE0, channel);
	set_pan(channel, 7);
	key_on(channel);
	drum_done(channel);
}

/* PCM kit 5's drum 7: sample 131 at its own pitch, panned 1, keyed on and left ringing (drum_done). */
void pcm_drum_5_7(struct channel *channel)
{
	pcm_load_patch(pcm_drum_5_7_patch, channel);
	set_pan(channel, 1);
	key_on(channel);
	drum_done(channel);
}

/* PCM kit 5's drum 8: sample 135 at its own pitch, panned 5, keyed on and left ringing (drum_done). */
void pcm_drum_5_8(struct channel *channel)
{
	pcm_load_patch(pcm_drum_5_8_patch, channel);
	set_pan(channel, 5);
	key_on(channel);
	drum_done(channel);
}

/* PCM kit 5's drum 9: sample 139 at its own pitch, panned 7, keyed on and left ringing (drum_done). */
void pcm_drum_5_9(struct channel *channel)
{
	pcm_load_patch(pcm_drum_5_9_patch, channel);
	set_pan(channel, 7);
	key_on(channel);
	drum_done(channel);
}

/* PCM kit 5's drum A: sample 128 at its own pitch, panned 3, keyed on and left ringing (drum_done). */
void pcm_drum_5_a(struct channel *channel)
{
	pcm_load_patch(pcm_drum_5_a_patch, channel);
	set_pan(channel, 3);
	key_on(channel);
	drum_done(channel);
}

/* PCM kit 5's drum B: sample 136 at its own pitch, panned 6, keyed on and left ringing (drum_done). */
void pcm_drum_5_b(struct channel *channel)
{
	pcm_load_patch(pcm_drum_5_b_patch, channel);
	set_pan(channel, 6);
	key_on(channel);
	drum_done(channel);
}

/* PCM kit 5's drum C: sample 142 at its own pitch, panned 2, keyed on and left ringing (drum_done). */
void pcm_drum_5_c(struct channel *channel)
{
	pcm_load_patch(pcm_drum_5_c_patch, channel);
	set_pan(channel, 2);
	key_on(channel);
	drum_done(channel);
}

/* PCM kit 5's drum D: sample 143 at its own pitch, panned 3, keyed on and left ringing (drum_done). */
void pcm_drum_5_d(struct channel *channel)
{
	pcm_load_patch(pcm_drum_5_d_patch, channel);
	set_pan(channel, 3);
	key_on(channel);
	drum_done(channel);
}

/* PCM kit 5's drum E: sample 146 at its own pitch, panned 5, keyed on and left ringing (drum_done). */
void pcm_drum_5_e(struct channel *channel)
{
	pcm_load_patch(pcm_drum_5_e_patch, channel);
	set_pan(channel, 5);
	key_on(channel);
	drum_done(channel);
}

/* PCM kit 5's drum F: sample 147 at its own pitch, panned 3, keyed on and left ringing (drum_done). */
void pcm_drum_5_f(struct channel *channel)
{
	pcm_load_patch(pcm_drum_5_f_patch, channel);
	set_pan(channel, 3);
	key_on(channel);
	drum_done(channel);
}

/* PCM kit 6's drum 1: sample 126 at its own pitch, panned 4, keyed on and left ringing (drum_done). */
void pcm_drum_6_1(struct channel *channel)
{
	pcm_load_patch(pcm_drum_6_1_patch, channel);
	set_pan(channel, 4);
	key_on(channel);
	drum_done(channel);
}

/* PCM kit 6's drum 2: sample 127 at its own pitch, panned 4, keyed on and left ringing (drum_done). */
void pcm_drum_6_2(struct channel *channel)
{
	pcm_load_patch(pcm_drum_6_2_patch, channel);
	set_pan(channel, 4);
	key_on(channel);
	drum_done(channel);
}

/* PCM kit 6's drum 3: sample 133 at pitch F40, panned 7, keyed on and left ringing (drum_done). */
void pcm_drum_6_3(struct channel *channel)
{
	pcm_load_patch(pcm_drum_6_3_patch, channel);
	set_pitch(0xF40, channel);
	set_pan(channel, 7);
	key_on(channel);
	drum_done(channel);
}

/* PCM kit 6's drum 4: sample 133 at pitch F20, panned 4, keyed on and left ringing (drum_done). */
void pcm_drum_6_4(struct channel *channel)
{
	pcm_load_patch(pcm_drum_6_4_patch, channel);
	set_pitch(0xF20, channel);
	set_pan(channel, 4);
	key_on(channel);
	drum_done(channel);
}

/* PCM kit 6's drum 5: sample 133 at pitch F00, panned 1, keyed on and left ringing (drum_done). */
void pcm_drum_6_5(struct channel *channel)
{
	pcm_load_patch(pcm_drum_6_5_patch, channel);
	set_pitch(0xF00, channel);
	set_pan(channel, 1);
	key_on(channel);
	drum_done(channel);
}

/* PCM kit 6's drum 6: sample 133 at pitch EE0, panned 7, keyed on and left ringing (drum_done). */
void pcm_drum_6_6(struct channel *channel)
{
	pcm_load_patch(pcm_drum_6_6_patch, channel);
	set_pitch(0xEE0, channel);
	set_pan(channel, 7);
	key_on(channel);
	drum_done(channel);
}

/* PCM kit 6's drum 7: sample 132 at its own pitch, panned 6, keyed on and left ringing (drum_done). */
void pcm_drum_6_7(struct channel *channel)
{
	pcm_load_patch(pcm_drum_6_7_patch, channel);
	set_pan(channel, 6);
	key_on(channel);
	drum_done(channel);
}

/* PCM kit 6's drum 8: sample 135 at its own pitch, panned 5, keyed on and left ringing (drum_done). */
void pcm_drum_6_8(struct channel *channel)
{
	pcm_load_patch(pcm_drum_6_8_patch, channel);
	set_pan(channel, 5);
	key_on(channel);
	drum_done(channel);
}

/* PCM kit 6's drum 9: sample 139 at its own pitch, panned 1, keyed on and left ringing (drum_done). */
void pcm_drum_6_9(struct channel *channel)
{
	pcm_load_patch(pcm_drum_6_9_patch, channel);
	set_pan(channel, 1);
	key_on(channel);
	drum_done(channel);
}

/* PCM kit 6's drum A: sample 130 at its own pitch, panned 4, keyed on and left ringing (drum_done). */
void pcm_drum_6_a(struct channel *channel)
{
	pcm_load_patch(pcm_drum_6_a_patch, channel);
	set_pan(channel, 4);
	key_on(channel);
	drum_done(channel);
}

/* PCM kit 6's drum B: sample 142 at its own pitch, panned 2, keyed on and left ringing (drum_done). */
void pcm_drum_6_b(struct channel *channel)
{
	pcm_load_patch(pcm_drum_6_b_patch, channel);
	set_pan(channel, 2);
	key_on(channel);
	drum_done(channel);
}

/* PCM kit 6's drum C: sample 143 at its own pitch, panned 3, keyed on and left ringing (drum_done). */
void pcm_drum_6_c(struct channel *channel)
{
	pcm_load_patch(pcm_drum_6_c_patch, channel);
	set_pan(channel, 3);
	key_on(channel);
	drum_done(channel);
}

/* PCM kit 6's drum D: sample 146 at its own pitch, panned 5, keyed on and left ringing (drum_done). */
void pcm_drum_6_d(struct channel *channel)
{
	pcm_load_patch(pcm_drum_6_d_patch, channel);
	set_pan(channel, 5);
	key_on(channel);
	drum_done(channel);
}

/* PCM kit 6's drum E: sample 53 at its own pitch, panned 5, keyed on and left ringing (drum_done). */
void pcm_drum_6_e(struct channel *channel)
{
	pcm_load_patch(pcm_drum_6_e_patch, channel);
	set_pan(channel, 5);
	key_on(channel);
	drum_done(channel);
}

/* PCM kit 6's drum F: sample 54 at its own pitch, panned 3, keyed on and left ringing (drum_done). */
void pcm_drum_6_f(struct channel *channel)
{
	pcm_load_patch(pcm_drum_6_f_patch, channel);
	set_pan(channel, 3);
	key_on(channel);
	drum_done(channel);
}

/* PCM kit 7's drum 1: sample 126 at its own pitch, panned 4, keyed on and left ringing (drum_done). */
void pcm_drum_7_1(struct channel *channel)
{
	pcm_load_patch(pcm_drum_7_1_patch, channel);
	set_pan(channel, 4);
	key_on(channel);
	drum_done(channel);
}

/* PCM kit 7's drum 2: sample 127 at its own pitch, panned 4, keyed on and left ringing (drum_done). */
void pcm_drum_7_2(struct channel *channel)
{
	pcm_load_patch(pcm_drum_7_2_patch, channel);
	set_pan(channel, 4);
	key_on(channel);
	drum_done(channel);
}

/* PCM kit 7's drum 3: sample 68 at its own pitch, panned 6, keyed on and left ringing (drum_done). */
void pcm_drum_7_3(struct channel *channel)
{
	pcm_load_patch(pcm_drum_7_3_patch, channel);
	set_pan(channel, 6);
	key_on(channel);
	drum_done(channel);
}

/* PCM kit 7's drum 4: sample 133 at pitch F20, panned 2, keyed on and left ringing (drum_done). */
void pcm_drum_7_4(struct channel *channel)
{
	pcm_load_patch(pcm_drum_7_4_patch, channel);
	set_pitch(0xF20, channel);
	set_pan(channel, 2);
	key_on(channel);
	drum_done(channel);
}

/* PCM kit 7's drum 5: sample 133 at pitch F00, panned 6, keyed on and left ringing (drum_done). */
void pcm_drum_7_5(struct channel *channel)
{
	pcm_load_patch(pcm_drum_7_5_patch, channel);
	set_pitch(0xF00, channel);
	set_pan(channel, 6);
	key_on(channel);
	drum_done(channel);
}

/* PCM kit 7's drum 6: sample 133 at pitch EE0, panned 3, keyed on and left ringing (drum_done). */
void pcm_drum_7_6(struct channel *channel)
{
	pcm_load_patch(pcm_drum_7_6_patch, channel);
	set_pitch(0xEE0, channel);
	set_pan(channel, 3);
	key_on(channel);
	drum_done(channel);
}

/* PCM kit 7's drum 7: sample 131 at its own pitch, panned 7, keyed on and left ringing (drum_done). */
void pcm_drum_7_7(struct channel *channel)
{
	pcm_load_patch(pcm_drum_7_7_patch, channel);
	set_pan(channel, 7);
	key_on(channel);
	drum_done(channel);
}

/* PCM kit 7's drum 8: sample 135 at its own pitch, panned 5, keyed on and left ringing (drum_done). */
void pcm_drum_7_8(struct channel *channel)
{
	pcm_load_patch(pcm_drum_7_8_patch, channel);
	set_pan(channel, 5);
	key_on(channel);
	drum_done(channel);
}

/* PCM kit 7's drum 9: sample 139 at its own pitch, panned 1, keyed on and left ringing (drum_done). */
void pcm_drum_7_9(struct channel *channel)
{
	pcm_load_patch(pcm_drum_7_9_patch, channel);
	set_pan(channel, 1);
	key_on(channel);
	drum_done(channel);
}

/* PCM kit 7's drum A: sample 140 at its own pitch, panned 5, keyed on and left ringing (drum_done). */
void pcm_drum_7_a(struct channel *channel)
{
	pcm_load_patch(pcm_drum_7_a_patch, channel);
	set_pan(channel, 5);
	key_on(channel);
	drum_done(channel);
}

/* PCM kit 7's drum B: sample 137 at its own pitch, panned 3, keyed on and left ringing (drum_done). */
void pcm_drum_7_b(struct channel *channel)
{
	pcm_load_patch(pcm_drum_7_b_patch, channel);
	set_pan(channel, 3);
	key_on(channel);
	drum_done(channel);
}

/* PCM kit 7's drum C: sample 142 at its own pitch, panned 2, keyed on and left ringing (drum_done). */
void pcm_drum_7_c(struct channel *channel)
{
	pcm_load_patch(pcm_drum_7_c_patch, channel);
	set_pan(channel, 2);
	key_on(channel);
	drum_done(channel);
}

/* PCM kit 7's drum D: sample 143 at its own pitch, panned 6, keyed on and left ringing (drum_done). */
void pcm_drum_7_d(struct channel *channel)
{
	pcm_load_patch(pcm_drum_7_d_patch, channel);
	set_pan(channel, 6);
	key_on(channel);
	drum_done(channel);
}

/* PCM kit 7's drum E: sample 147 at its own pitch, panned 4, keyed on and left ringing (drum_done). */
void pcm_drum_7_e(struct channel *channel)
{
	pcm_load_patch(pcm_drum_7_e_patch, channel);
	set_pan(channel, 4);
	key_on(channel);
	drum_done(channel);
}

/* PCM kit 7's drum F: sample 72 at its own pitch, panned 4, keyed on and left ringing (drum_done). */
void pcm_drum_7_f(struct channel *channel)
{
	pcm_load_patch(pcm_drum_7_f_patch, channel);
	set_pan(channel, 4);
	key_on(channel);
	drum_done(channel);
}

/* PCM kit 8's drum 1: sample 126 at its own pitch, panned 4, keyed on and left ringing (drum_done). */
void pcm_drum_8_1(struct channel *channel)
{
	pcm_load_patch(pcm_drum_8_1_patch, channel);
	set_pan(channel, 4);
	key_on(channel);
	drum_done(channel);
}

/* PCM kit 8's drum 2: sample 130 at its own pitch, panned 4, keyed on and left ringing (drum_done). */
void pcm_drum_8_2(struct channel *channel)
{
	pcm_load_patch(pcm_drum_8_2_patch, channel);
	set_pan(channel, 4);
	key_on(channel);
	drum_done(channel);
}

/* PCM kit 8's drum 3: sample 134 at pitch F40, panned 7, keyed on and left ringing (drum_done). */
void pcm_drum_8_3(struct channel *channel)
{
	pcm_load_patch(pcm_drum_8_3_patch, channel);
	set_pitch(0xF40, channel);
	set_pan(channel, 7);
	key_on(channel);
	drum_done(channel);
}

/* PCM kit 8's drum 4: sample 133 at pitch F20, panned 4, keyed on and left ringing (drum_done). */
void pcm_drum_8_4(struct channel *channel)
{
	pcm_load_patch(pcm_drum_8_4_patch, channel);
	set_pitch(0xF20, channel);
	set_pan(channel, 4);
	key_on(channel);
	drum_done(channel);
}

/* PCM kit 8's drum 5: sample 133 at pitch F00, panned 1, keyed on and left ringing (drum_done). */
void pcm_drum_8_5(struct channel *channel)
{
	pcm_load_patch(pcm_drum_8_5_patch, channel);
	set_pitch(0xF00, channel);
	set_pan(channel, 1);
	key_on(channel);
	drum_done(channel);
}

/* PCM kit 8's drum 6: sample 133 at pitch EE0, panned 7, keyed on and left ringing (drum_done). */
void pcm_drum_8_6(struct channel *channel)
{
	pcm_load_patch(pcm_drum_8_6_patch, channel);
	set_pitch(0xEE0, channel);
	set_pan(channel, 7);
	key_on(channel);
	drum_done(channel);
}

/* PCM kit 8's drum 7: sample 132 at its own pitch, panned 6, keyed on and left ringing (drum_done). */
void pcm_drum_8_7(struct channel *channel)
{
	pcm_load_patch(pcm_drum_8_7_patch, channel);
	set_pan(channel, 6);
	key_on(channel);
	drum_done(channel);
}

/* PCM kit 8's drum 8: sample 135 at its own pitch, panned 4, keyed on and left ringing (drum_done). */
void pcm_drum_8_8(struct channel *channel)
{
	pcm_load_patch(pcm_drum_8_8_patch, channel);
	set_pan(channel, 4);
	key_on(channel);
	drum_done(channel);
}

/* PCM kit 8's drum 9: sample 139 at its own pitch, panned 7, keyed on and left ringing (drum_done). */
void pcm_drum_8_9(struct channel *channel)
{
	pcm_load_patch(pcm_drum_8_9_patch, channel);
	set_pan(channel, 7);
	key_on(channel);
	drum_done(channel);
}

/* PCM kit 8's drum A: sample 131 at its own pitch, panned 1, keyed on and left ringing (drum_done). */
void pcm_drum_8_a(struct channel *channel)
{
	pcm_load_patch(pcm_drum_8_a_patch, channel);
	set_pan(channel, 1);
	key_on(channel);
	drum_done(channel);
}

/* PCM kit 8's drum B: sample 136 at its own pitch, panned 6, keyed on and left ringing (drum_done). */
void pcm_drum_8_b(struct channel *channel)
{
	pcm_load_patch(pcm_drum_8_b_patch, channel);
	set_pan(channel, 6);
	key_on(channel);
	drum_done(channel);
}

/* PCM kit 8's drum C: sample 142 at its own pitch, panned 2, keyed on and left ringing (drum_done). */
void pcm_drum_8_c(struct channel *channel)
{
	pcm_load_patch(pcm_drum_8_c_patch, channel);
	set_pan(channel, 2);
	key_on(channel);
	drum_done(channel);
}

/* PCM kit 8's drum D: sample 143 at its own pitch, panned 3, keyed on and left ringing (drum_done). */
void pcm_drum_8_d(struct channel *channel)
{
	pcm_load_patch(pcm_drum_8_d_patch, channel);
	set_pan(channel, 3);
	key_on(channel);
	drum_done(channel);
}

/* PCM kit 8's drum E: sample 146 at its own pitch, panned 4, keyed on and left ringing (drum_done). */
void pcm_drum_8_e(struct channel *channel)
{
	pcm_load_patch(pcm_drum_8_e_patch, channel);
	set_pan(channel, 4);
	key_on(channel);
	drum_done(channel);
}

/* PCM kit 8's drum F: sample 147 at its own pitch, panned 3, keyed on and left ringing (drum_done). */
void pcm_drum_8_f(struct channel *channel)
{
	pcm_load_patch(pcm_drum_8_f_patch, channel);
	set_pan(channel, 3);
	key_on(channel);
	drum_done(channel);
}

/* PCM kit 9's drum 1: sample 148 at its own pitch, panned 3, keyed on and left ringing (drum_done). */
void pcm_drum_9_1(struct channel *channel)
{
	pcm_load_patch(pcm_drum_9_1_patch, channel);
	set_pan(channel, 3);
	key_on(channel);
	drum_done(channel);
}

/* PCM kit 9's drum 2: sample 149 at its own pitch, panned 4, keyed on and left ringing (drum_done). */
void pcm_drum_9_2(struct channel *channel)
{
	pcm_load_patch(pcm_drum_9_2_patch, channel);
	set_pan(channel, 4);
	key_on(channel);
	drum_done(channel);
}

/* PCM kit 9's drum 3: sample 150 at its own pitch, panned 2, keyed on and left ringing (drum_done). */
void pcm_drum_9_3(struct channel *channel)
{
	pcm_load_patch(pcm_drum_9_3_patch, channel);
	set_pan(channel, 2);
	key_on(channel);
	drum_done(channel);
}

/* PCM kit 9's drum 4: sample 151 at its own pitch, panned 5, keyed on and left ringing (drum_done). */
void pcm_drum_9_4(struct channel *channel)
{
	pcm_load_patch(pcm_drum_9_4_patch, channel);
	set_pan(channel, 5);
	key_on(channel);
	drum_done(channel);
}

/* PCM kit 9's drum 5: sample 152 at its own pitch, panned 6, keyed on and left ringing (drum_done). */
void pcm_drum_9_5(struct channel *channel)
{
	pcm_load_patch(pcm_drum_9_5_patch, channel);
	set_pan(channel, 6);
	key_on(channel);
	drum_done(channel);
}

/* PCM kit 9's drum 6: sample 153 at its own pitch, panned 5, keyed on and left ringing (drum_done). */
void pcm_drum_9_6(struct channel *channel)
{
	pcm_load_patch(pcm_drum_9_6_patch, channel);
	set_pan(channel, 5);
	key_on(channel);
	drum_done(channel);
}

/* PCM kit 9's drum 7: sample 154 at its own pitch, panned 3, keyed on and left ringing (drum_done). */
void pcm_drum_9_7(struct channel *channel)
{
	pcm_load_patch(pcm_drum_9_7_patch, channel);
	set_pan(channel, 3);
	key_on(channel);
	drum_done(channel);
}

/* PCM kit 9's drum 8: sample 155 at its own pitch, panned 5, keyed on and left ringing (drum_done). */
void pcm_drum_9_8(struct channel *channel)
{
	pcm_load_patch(pcm_drum_9_8_patch, channel);
	set_pan(channel, 5);
	key_on(channel);
	drum_done(channel);
}

/* PCM kit 9's drum 9: sample 156 at its own pitch, panned 2, keyed on and left ringing (drum_done). */
void pcm_drum_9_9(struct channel *channel)
{
	pcm_load_patch(pcm_drum_9_9_patch, channel);
	set_pan(channel, 2);
	key_on(channel);
	drum_done(channel);
}

/* PCM kit 9's drum A: sample 157 at its own pitch, panned 6, keyed on and left ringing (drum_done). */
void pcm_drum_9_a(struct channel *channel)
{
	pcm_load_patch(pcm_drum_9_a_patch, channel);
	set_pan(channel, 6);
	key_on(channel);
	drum_done(channel);
}

/* PCM kit 9's drum B: sample 158 at its own pitch, panned 2, keyed on and left ringing (drum_done). */
void pcm_drum_9_b(struct channel *channel)
{
	pcm_load_patch(pcm_drum_9_b_patch, channel);
	set_pan(channel, 2);
	key_on(channel);
	drum_done(channel);
}

/* PCM kit 9's drum C: sample 159 at its own pitch, panned 7, keyed on and left ringing (drum_done). */
void pcm_drum_9_c(struct channel *channel)
{
	pcm_load_patch(pcm_drum_9_c_patch, channel);
	set_pan(channel, 7);
	key_on(channel);
	drum_done(channel);
}

/* PCM kit 9's drum D: sample 95 at its own pitch, panned 4, keyed on and left ringing (drum_done). */
void pcm_drum_9_d(struct channel *channel)
{
	pcm_load_patch(pcm_drum_9_d_patch, channel);
	set_pan(channel, 4);
	key_on(channel);
	drum_done(channel);
}

/* PCM kit 9's drums E and F: nothing played (drum_done at once). */
void pcm_drum_9_e(struct channel *channel)
{
	drum_done(channel);
}

/* PCM kit A's drum 1: sample 125 at its own pitch, panned 4, keyed on and left ringing (drum_done). */
void pcm_drum_a_1(struct channel *channel)
{
	pcm_load_patch(pcm_drum_a_1_patch, channel);
	set_pan(channel, 4);
	key_on(channel);
	drum_done(channel);
}

/* PCM kit A's drum 2: sample 128 at its own pitch, panned 4, keyed on and left ringing (drum_done). */
void pcm_drum_a_2(struct channel *channel)
{
	pcm_load_patch(pcm_drum_a_2_patch, channel);
	set_pan(channel, 4);
	key_on(channel);
	drum_done(channel);
}

/* PCM kit A's drum 3: sample 134 at pitch F40, panned 7, keyed on and left ringing (drum_done). */
void pcm_drum_a_3(struct channel *channel)
{
	pcm_load_patch(pcm_drum_a_3_patch, channel);
	set_pitch(0xF40, channel);
	set_pan(channel, 7);
	key_on(channel);
	drum_done(channel);
}

/* PCM kit A's drum 4: sample 134 at pitch F20, panned 4, keyed on and left ringing (drum_done). */
void pcm_drum_a_4(struct channel *channel)
{
	pcm_load_patch(pcm_drum_a_4_patch, channel);
	set_pitch(0xF20, channel);
	set_pan(channel, 4);
	key_on(channel);
	drum_done(channel);
}

/* PCM kit A's drum 5: sample 134 at pitch F00, panned 1, keyed on and left ringing (drum_done). */
void pcm_drum_a_5(struct channel *channel)
{
	pcm_load_patch(pcm_drum_a_5_patch, channel);
	set_pitch(0xF00, channel);
	set_pan(channel, 1);
	key_on(channel);
	drum_done(channel);
}

/* PCM kit A's drum 6: sample 134 at pitch EE0, panned 7, keyed on and left ringing (drum_done). */
void pcm_drum_a_6(struct channel *channel)
{
	pcm_load_patch(pcm_drum_a_6_patch, channel);
	set_pitch(0xEE0, channel);
	set_pan(channel, 7);
	key_on(channel);
	drum_done(channel);
}

/* PCM kit A's drum 7: sample 132 at its own pitch, panned 6, keyed on and left ringing (drum_done). */
void pcm_drum_a_7(struct channel *channel)
{
	pcm_load_patch(pcm_drum_a_7_patch, channel);
	set_pan(channel, 6);
	key_on(channel);
	drum_done(channel);
}

/* PCM kit A's drum 8: sample 135 at its own pitch, panned 4, keyed on and left ringing (drum_done). */
void pcm_drum_a_8(struct channel *channel)
{
	pcm_load_patch(pcm_drum_a_8_patch, channel);
	set_pan(channel, 4);
	key_on(channel);
	drum_done(channel);
}

/* PCM kit A's drum 9: sample 139 at its own pitch, panned 7, keyed on and left ringing (drum_done). */
void pcm_drum_a_9(struct channel *channel)
{
	pcm_load_patch(pcm_drum_a_9_patch, channel);
	set_pan(channel, 7);
	key_on(channel);
	drum_done(channel);
}

/* PCM kit A's drum A: sample 131 at its own pitch, panned 1, keyed on and left ringing (drum_done). */
void pcm_drum_a_a(struct channel *channel)
{
	pcm_load_patch(pcm_drum_a_a_patch, channel);
	set_pan(channel, 1);
	key_on(channel);
	drum_done(channel);
}

/* PCM kit A's drum B: sample 136 at its own pitch, panned 6, keyed on and left ringing (drum_done). */
void pcm_drum_a_b(struct channel *channel)
{
	pcm_load_patch(pcm_drum_a_b_patch, channel);
	set_pan(channel, 6);
	key_on(channel);
	drum_done(channel);
}

/* PCM kit A's drum C: sample 142 at its own pitch, panned 2, keyed on and left ringing (drum_done). */
void pcm_drum_a_c(struct channel *channel)
{
	pcm_load_patch(pcm_drum_a_c_patch, channel);
	set_pan(channel, 2);
	key_on(channel);
	drum_done(channel);
}

/* PCM kit A's drum D: sample 143 at its own pitch, panned 3, keyed on and left ringing (drum_done). */
void pcm_drum_a_d(struct channel *channel)
{
	pcm_load_patch(pcm_drum_a_d_patch, channel);
	set_pan(channel, 3);
	key_on(channel);
	drum_done(channel);
}

/* PCM kit A's drum E: sample 146 at its own pitch, panned 4, keyed on and left ringing (drum_done). */
void pcm_drum_a_e(struct channel *channel)
{
	pcm_load_patch(pcm_drum_a_e_patch, channel);
	set_pan(channel, 4);
	key_on(channel);
	drum_done(channel);
}

/* PCM kit A's drum F: sample 147 at its own pitch, panned 3, keyed on and left ringing (drum_done). */
void pcm_drum_a_f(struct channel *channel)
{
	pcm_load_patch(pcm_drum_a_f_patch, channel);
	set_pan(channel, 3);
	key_on(channel);
	drum_done(channel);
}

/* PCM kit B's drum 1: sample 125 at its own pitch, panned 4, keyed on and left ringing (drum_done). */
void pcm_drum_b_1(struct channel *channel)
{
	pcm_load_patch(pcm_drum_b_1_patch, channel);
	set_pan(channel, 4);
	key_on(channel);
	drum_done(channel);
}

/* PCM kit B's drum 2: sample 130 at its own pitch, panned 4, keyed on and left ringing (drum_done). */
void pcm_drum_b_2(struct channel *channel)
{
	pcm_load_patch(pcm_drum_b_2_patch, channel);
	set_pan(channel, 4);
	key_on(channel);
	drum_done(channel);
}

/* PCM kit B's drum 3: sample 134 at pitch F40, panned 7, keyed on and left ringing (drum_done). */
void pcm_drum_b_3(struct channel *channel)
{
	pcm_load_patch(pcm_drum_b_3_patch, channel);
	set_pitch(0xF40, channel);
	set_pan(channel, 7);
	key_on(channel);
	drum_done(channel);
}

/* PCM kit B's drum 4: sample 133 at pitch F20, panned 4, keyed on and left ringing (drum_done). */
void pcm_drum_b_4(struct channel *channel)
{
	pcm_load_patch(pcm_drum_b_4_patch, channel);
	set_pitch(0xF20, channel);
	set_pan(channel, 4);
	key_on(channel);
	drum_done(channel);
}

/* PCM kit B's drum 5: sample 133 at pitch F00, panned 1, keyed on and left ringing (drum_done). */
void pcm_drum_b_5(struct channel *channel)
{
	pcm_load_patch(pcm_drum_b_5_patch, channel);
	set_pitch(0xF00, channel);
	set_pan(channel, 1);
	key_on(channel);
	drum_done(channel);
}

/* PCM kit B's drum 6: sample 133 at pitch EE0, panned 7, keyed on and left ringing (drum_done). */
void pcm_drum_b_6(struct channel *channel)
{
	pcm_load_patch(pcm_drum_b_6_patch, channel);
	set_pitch(0xEE0, channel);
	set_pan(channel, 7);
	key_on(channel);
	drum_done(channel);
}

/* PCM kit B's drum 7: sample 132 at its own pitch, panned 6, keyed on and left ringing (drum_done). */
void pcm_drum_b_7(struct channel *channel)
{
	pcm_load_patch(pcm_drum_b_7_patch, channel);
	set_pan(channel, 6);
	key_on(channel);
	drum_done(channel);
}

/* PCM kit B's drum 8: sample 135 at its own pitch, panned 4, keyed on and left ringing (drum_done). */
void pcm_drum_b_8(struct channel *channel)
{
	pcm_load_patch(pcm_drum_b_8_patch, channel);
	set_pan(channel, 4);
	key_on(channel);
	drum_done(channel);
}

/* PCM kit B's drum 9: sample 139 at its own pitch, panned 7, keyed on and left ringing (drum_done). */
void pcm_drum_b_9(struct channel *channel)
{
	pcm_load_patch(pcm_drum_b_9_patch, channel);
	set_pan(channel, 7);
	key_on(channel);
	drum_done(channel);
}

/* PCM kit B's drum A: sample 131 at its own pitch, panned 1, keyed on and left ringing (drum_done). */
void pcm_drum_b_a(struct channel *channel)
{
	pcm_load_patch(pcm_drum_b_a_patch, channel);
	set_pan(channel, 1);
	key_on(channel);
	drum_done(channel);
}

/* PCM kit B's drum B: sample 136 at its own pitch, panned 6, keyed on and left ringing (drum_done). */
void pcm_drum_b_b(struct channel *channel)
{
	pcm_load_patch(pcm_drum_b_b_patch, channel);
	set_pan(channel, 6);
	key_on(channel);
	drum_done(channel);
}

/* PCM kit B's drum C: sample 142 at its own pitch, panned 2, keyed on and left ringing (drum_done). */
void pcm_drum_b_c(struct channel *channel)
{
	pcm_load_patch(pcm_drum_b_c_patch, channel);
	set_pan(channel, 2);
	key_on(channel);
	drum_done(channel);
}

/* PCM kit B's drum D: sample 143 at its own pitch, panned 3, keyed on and left ringing (drum_done). */
void pcm_drum_b_d(struct channel *channel)
{
	pcm_load_patch(pcm_drum_b_d_patch, channel);
	set_pan(channel, 3);
	key_on(channel);
	drum_done(channel);
}

/* PCM kit B's drum E: sample 146 at its own pitch, panned 4, keyed on and left ringing (drum_done). */
void pcm_drum_b_e(struct channel *channel)
{
	pcm_load_patch(pcm_drum_b_e_patch, channel);
	set_pan(channel, 4);
	key_on(channel);
	drum_done(channel);
}

/* PCM kit B's drum F: sample 147 at its own pitch, panned 3, keyed on and left ringing (drum_done). */
void pcm_drum_b_f(struct channel *channel)
{
	pcm_load_patch(pcm_drum_b_f_patch, channel);
	set_pan(channel, 3);
	key_on(channel);
	drum_done(channel);
}
