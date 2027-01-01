/**
 *    Name:        pcm_effects.c
 *    Description: the sampler's effects (sounds 40-7F, and 3F by its argument)
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    01-01-2027
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (Konami, 1991): its sound, decompiled into C by
 *    tools/decompile_sound.py with the names of sound_symbols.txt.
 */
#include "sound.h"

/* Sound 3F 00: sample 16 (pcm_effect_3f_00_patch, level 0) at its own pitch, pan 4 (centred), keyed
   on; then pcm_effect_3f_00_wait_sample. */
void pcm_effect_3f_00(struct channel *channel)
{
	pcm_load_patch(pcm_effect_3f_00_patch, channel);
	set_pan(channel, 4);
	key_on(channel);
	set_channel_handler(pcm_effect_3f_00_wait_sample, channel);
}

/* When sample 16 has ended (pcm_voice_ended), stop_channel. */
void pcm_effect_3f_00_wait_sample(struct channel *channel)
{
	if (!pcm_voice_ended(channel))
		return;
	stop_channel(channel);
}

/* Sound 3F 01: sample 17 (pcm_effect_3f_01_patch, level 0) at its own pitch, pan 4 (centred), keyed
   on; then pcm_effect_3f_01_wait_sample. */
void pcm_effect_3f_01(struct channel *channel)
{
	pcm_load_patch(pcm_effect_3f_01_patch, channel);
	set_pan(channel, 4);
	key_on(channel);
	set_channel_handler(pcm_effect_3f_01_wait_sample, channel);
}

/* When sample 17 has ended (pcm_voice_ended), stop_channel. */
void pcm_effect_3f_01_wait_sample(struct channel *channel)
{
	if (!pcm_voice_ended(channel))
		return;
	stop_channel(channel);
}

/* Sound 3F 02: sample 18 (pcm_effect_3f_02_patch, level 0) at its own pitch, pan 4 (centred), keyed
   on; then pcm_effect_3f_02_wait_sample. */
void pcm_effect_3f_02(struct channel *channel)
{
	pcm_load_patch(pcm_effect_3f_02_patch, channel);
	set_pan(channel, 4);
	key_on(channel);
	set_channel_handler(pcm_effect_3f_02_wait_sample, channel);
}

/* When sample 18 has ended (pcm_voice_ended), stop_channel. */
void pcm_effect_3f_02_wait_sample(struct channel *channel)
{
	if (!pcm_voice_ended(channel))
		return;
	stop_channel(channel);
}

/* Sound 3F 03: sample 19 (pcm_effect_3f_03_patch, level 0) at its own pitch, pan 4 (centred), keyed
   on; then pcm_effect_3f_03_wait_sample. */
void pcm_effect_3f_03(struct channel *channel)
{
	pcm_load_patch(pcm_effect_3f_03_patch, channel);
	set_pan(channel, 4);
	key_on(channel);
	set_channel_handler(pcm_effect_3f_03_wait_sample, channel);
}

/* When sample 19 has ended (pcm_voice_ended), stop_channel. */
void pcm_effect_3f_03_wait_sample(struct channel *channel)
{
	if (!pcm_voice_ended(channel))
		return;
	stop_channel(channel);
}

/* Sound 3F 04: sample 20 (pcm_effect_3f_04_patch, level 0) at its own pitch, pan 4 (centred), keyed
   on; then pcm_effect_3f_04_wait_sample. */
void pcm_effect_3f_04(struct channel *channel)
{
	pcm_load_patch(pcm_effect_3f_04_patch, channel);
	set_pan(channel, 4);
	key_on(channel);
	set_channel_handler(pcm_effect_3f_04_wait_sample, channel);
}

/* When sample 20 has ended (pcm_voice_ended), stop_channel. */
void pcm_effect_3f_04_wait_sample(struct channel *channel)
{
	if (!pcm_voice_ended(channel))
		return;
	stop_channel(channel);
}

/* Sound 3F 05: sample 21 (pcm_effect_3f_05_patch, level 0) at its own pitch, pan 4 (centred), keyed
   on; then pcm_effect_3f_05_wait_sample. */
void pcm_effect_3f_05(struct channel *channel)
{
	pcm_load_patch(pcm_effect_3f_05_patch, channel);
	set_pan(channel, 4);
	key_on(channel);
	set_channel_handler(pcm_effect_3f_05_wait_sample, channel);
}

/* When sample 21 has ended (pcm_voice_ended), stop_channel. */
void pcm_effect_3f_05_wait_sample(struct channel *channel)
{
	if (!pcm_voice_ended(channel))
		return;
	stop_channel(channel);
}

/* Sound 3F 06: sample 22 (pcm_effect_3f_06_patch, level 0) at its own pitch, pan 4 (centred), keyed
   on; then pcm_effect_3f_06_wait_sample. */
void pcm_effect_3f_06(struct channel *channel)
{
	pcm_load_patch(pcm_effect_3f_06_patch, channel);
	set_pan(channel, 4);
	key_on(channel);
	set_channel_handler(pcm_effect_3f_06_wait_sample, channel);
}

/* When sample 22 has ended (pcm_voice_ended), stop_channel. */
void pcm_effect_3f_06_wait_sample(struct channel *channel)
{
	if (!pcm_voice_ended(channel))
		return;
	stop_channel(channel);
}

/* Sound 3F 07: sample 23 (pcm_effect_3f_07_patch, level 0) at its own pitch, pan 4 (centred), keyed
   on; then pcm_effect_3f_07_wait_sample. */
void pcm_effect_3f_07(struct channel *channel)
{
	pcm_load_patch(pcm_effect_3f_07_patch, channel);
	set_pan(channel, 4);
	key_on(channel);
	set_channel_handler(pcm_effect_3f_07_wait_sample, channel);
}

/* When sample 23 has ended (pcm_voice_ended), stop_channel. */
void pcm_effect_3f_07_wait_sample(struct channel *channel)
{
	if (!pcm_voice_ended(channel))
		return;
	stop_channel(channel);
}

/* Sound 3F 08: sample 24 (pcm_effect_3f_08_patch, level 0) at its own pitch, pan 4 (centred), keyed
   on; then pcm_effect_3f_08_wait_sample. */
void pcm_effect_3f_08(struct channel *channel)
{
	pcm_load_patch(pcm_effect_3f_08_patch, channel);
	set_pan(channel, 4);
	key_on(channel);
	set_channel_handler(pcm_effect_3f_08_wait_sample, channel);
}

/* When sample 24 has ended (pcm_voice_ended), stop_channel. */
void pcm_effect_3f_08_wait_sample(struct channel *channel)
{
	if (!pcm_voice_ended(channel))
		return;
	stop_channel(channel);
}

/* Sound 3F 09: sample 25 (pcm_effect_3f_09_patch, level 0) at its own pitch, pan 4 (centred), keyed
   on; then pcm_effect_3f_09_wait_sample. */
void pcm_effect_3f_09(struct channel *channel)
{
	pcm_load_patch(pcm_effect_3f_09_patch, channel);
	set_pan(channel, 4);
	key_on(channel);
	set_channel_handler(pcm_effect_3f_09_wait_sample, channel);
}

/* When sample 25 has ended (pcm_voice_ended), stop_channel. */
void pcm_effect_3f_09_wait_sample(struct channel *channel)
{
	if (!pcm_voice_ended(channel))
		return;
	stop_channel(channel);
}

/* Sound 3F 0A: sample 26 (pcm_effect_3f_0a_patch, level 0) at its own pitch, pan 4 (centred), keyed
   on; then pcm_effect_3f_0a_wait_sample. */
void pcm_effect_3f_0a(struct channel *channel)
{
	pcm_load_patch(pcm_effect_3f_0a_patch, channel);
	set_pan(channel, 4);
	key_on(channel);
	set_channel_handler(pcm_effect_3f_0a_wait_sample, channel);
}

/* When sample 26 has ended (pcm_voice_ended), stop_channel. */
void pcm_effect_3f_0a_wait_sample(struct channel *channel)
{
	if (!pcm_voice_ended(channel))
		return;
	stop_channel(channel);
}

/* Sound 3F 0B: sample 27 (pcm_effect_3f_0b_patch, level 0) at its own pitch, pan 4 (centred), keyed
   on; then pcm_effect_3f_0b_wait_sample. */
void pcm_effect_3f_0b(struct channel *channel)
{
	pcm_load_patch(pcm_effect_3f_0b_patch, channel);
	set_pan(channel, 4);
	key_on(channel);
	set_channel_handler(pcm_effect_3f_0b_wait_sample, channel);
}

/* When sample 27 has ended (pcm_voice_ended), stop_channel. */
void pcm_effect_3f_0b_wait_sample(struct channel *channel)
{
	if (!pcm_voice_ended(channel))
		return;
	stop_channel(channel);
}

/* Sound 3F 0C: sample 28 (pcm_effect_3f_0c_patch, level 0) at its own pitch, pan 4 (centred), keyed
   on; then pcm_effect_3f_0c_wait_sample. */
void pcm_effect_3f_0c(struct channel *channel)
{
	pcm_load_patch(pcm_effect_3f_0c_patch, channel);
	set_pan(channel, 4);
	key_on(channel);
	set_channel_handler(pcm_effect_3f_0c_wait_sample, channel);
}

/* When sample 28 has ended (pcm_voice_ended), stop_channel. */
void pcm_effect_3f_0c_wait_sample(struct channel *channel)
{
	if (!pcm_voice_ended(channel))
		return;
	stop_channel(channel);
}

/* Sound 3F 0D: sample 29 (pcm_effect_3f_0d_patch, level 0) at its own pitch, pan 4 (centred), keyed
   on; then pcm_effect_3f_0d_wait_sample. */
void pcm_effect_3f_0d(struct channel *channel)
{
	pcm_load_patch(pcm_effect_3f_0d_patch, channel);
	set_pan(channel, 4);
	key_on(channel);
	set_channel_handler(pcm_effect_3f_0d_wait_sample, channel);
}

/* When sample 29 has ended (pcm_voice_ended), stop_channel. */
void pcm_effect_3f_0d_wait_sample(struct channel *channel)
{
	if (!pcm_voice_ended(channel))
		return;
	stop_channel(channel);
}

/* Sound 3F 0E: sample 30 (pcm_effect_3f_0e_patch, level 0) at its own pitch, pan 4 (centred), keyed
   on; then pcm_effect_3f_0e_wait_sample. */
void pcm_effect_3f_0e(struct channel *channel)
{
	pcm_load_patch(pcm_effect_3f_0e_patch, channel);
	set_pan(channel, 4);
	key_on(channel);
	set_channel_handler(pcm_effect_3f_0e_wait_sample, channel);
}

/* When sample 30 has ended (pcm_voice_ended), stop_channel. */
void pcm_effect_3f_0e_wait_sample(struct channel *channel)
{
	if (!pcm_voice_ended(channel))
		return;
	stop_channel(channel);
}

/* Sound 3F 0F: sample 31 (pcm_effect_3f_0f_patch, level 0) at its own pitch, pan 4 (centred), keyed
   on; then pcm_effect_3f_0f_wait_sample. */
void pcm_effect_3f_0f(struct channel *channel)
{
	pcm_load_patch(pcm_effect_3f_0f_patch, channel);
	set_pan(channel, 4);
	key_on(channel);
	set_channel_handler(pcm_effect_3f_0f_wait_sample, channel);
}

/* When sample 31 has ended (pcm_voice_ended), stop_channel. */
void pcm_effect_3f_0f_wait_sample(struct channel *channel)
{
	if (!pcm_voice_ended(channel))
		return;
	stop_channel(channel);
}

/* Sound 3F 10: sample 32 (pcm_effect_3f_10_patch, level 0) at its own pitch, pan 4 (centred), keyed
   on; then pcm_effect_3f_10_wait_sample. */
void pcm_effect_3f_10(struct channel *channel)
{
	pcm_load_patch(pcm_effect_3f_10_patch, channel);
	set_pan(channel, 4);
	key_on(channel);
	set_channel_handler(pcm_effect_3f_10_wait_sample, channel);
}

/* When sample 32 has ended (pcm_voice_ended), stop_channel. */
void pcm_effect_3f_10_wait_sample(struct channel *channel)
{
	if (!pcm_voice_ended(channel))
		return;
	stop_channel(channel);
}

/* Sound 3F 11: sample 33 (pcm_effect_3f_11_patch, level 0) at its own pitch, pan 4 (centred), keyed
   on; then pcm_effect_3f_11_wait_sample. */
void pcm_effect_3f_11(struct channel *channel)
{
	pcm_load_patch(pcm_effect_3f_11_patch, channel);
	set_pan(channel, 4);
	key_on(channel);
	set_channel_handler(pcm_effect_3f_11_wait_sample, channel);
}

/* When sample 33 has ended (pcm_voice_ended), stop_channel. */
void pcm_effect_3f_11_wait_sample(struct channel *channel)
{
	if (!pcm_voice_ended(channel))
		return;
	stop_channel(channel);
}

/* Sound 3F 12: sample 34 (pcm_effect_3f_12_patch, level 0) at its own pitch, pan 4 (centred), keyed
   on; then pcm_effect_3f_12_wait_sample. */
void pcm_effect_3f_12(struct channel *channel)
{
	pcm_load_patch(pcm_effect_3f_12_patch, channel);
	set_pan(channel, 4);
	key_on(channel);
	set_channel_handler(pcm_effect_3f_12_wait_sample, channel);
}

/* When sample 34 has ended (pcm_voice_ended), stop_channel. */
void pcm_effect_3f_12_wait_sample(struct channel *channel)
{
	if (!pcm_voice_ended(channel))
		return;
	stop_channel(channel);
}

/* Sound 3F 13: sample 35 (pcm_effect_3f_13_patch, level 0) at its own pitch, pan 4 (centred), keyed
   on; then pcm_effect_3f_13_wait_sample. */
void pcm_effect_3f_13(struct channel *channel)
{
	pcm_load_patch(pcm_effect_3f_13_patch, channel);
	set_pan(channel, 4);
	key_on(channel);
	set_channel_handler(pcm_effect_3f_13_wait_sample, channel);
}

/* When sample 35 has ended (pcm_voice_ended), stop_channel. */
void pcm_effect_3f_13_wait_sample(struct channel *channel)
{
	if (!pcm_voice_ended(channel))
		return;
	stop_channel(channel);
}

/* Sound 3F 14: sample 36 (pcm_effect_3f_14_patch, level 0) at its own pitch, pan 4 (centred), keyed
   on; then pcm_effect_3f_14_wait_sample. */
void pcm_effect_3f_14(struct channel *channel)
{
	pcm_load_patch(pcm_effect_3f_14_patch, channel);
	set_pan(channel, 4);
	key_on(channel);
	set_channel_handler(pcm_effect_3f_14_wait_sample, channel);
}

/* When sample 36 has ended (pcm_voice_ended), stop_channel. */
void pcm_effect_3f_14_wait_sample(struct channel *channel)
{
	if (!pcm_voice_ended(channel))
		return;
	stop_channel(channel);
}

/* Sound 3F 15: sample 37 (pcm_effect_3f_15_patch, level 0) at its own pitch, pan 4 (centred), keyed
   on; then pcm_effect_3f_15_wait_sample. */
void pcm_effect_3f_15(struct channel *channel)
{
	pcm_load_patch(pcm_effect_3f_15_patch, channel);
	set_pan(channel, 4);
	key_on(channel);
	set_channel_handler(pcm_effect_3f_15_wait_sample, channel);
}

/* When sample 37 has ended (pcm_voice_ended), stop_channel. */
void pcm_effect_3f_15_wait_sample(struct channel *channel)
{
	if (!pcm_voice_ended(channel))
		return;
	stop_channel(channel);
}

/* Sound 3F 16: sample 38 (pcm_effect_3f_16_patch, level 0) at its own pitch, pan 4 (centred), keyed
   on; then pcm_effect_3f_16_wait_sample. */
void pcm_effect_3f_16(struct channel *channel)
{
	pcm_load_patch(pcm_effect_3f_16_patch, channel);
	set_pan(channel, 4);
	key_on(channel);
	set_channel_handler(pcm_effect_3f_16_wait_sample, channel);
}

/* When sample 38 has ended (pcm_voice_ended), stop_channel. */
void pcm_effect_3f_16_wait_sample(struct channel *channel)
{
	if (!pcm_voice_ended(channel))
		return;
	stop_channel(channel);
}

/* Sound 3F 17: sample 39 (pcm_effect_3f_17_patch, level 0) at its own pitch, pan 4 (centred), keyed
   on; then pcm_effect_3f_17_wait_sample. */
void pcm_effect_3f_17(struct channel *channel)
{
	pcm_load_patch(pcm_effect_3f_17_patch, channel);
	set_pan(channel, 4);
	key_on(channel);
	set_channel_handler(pcm_effect_3f_17_wait_sample, channel);
}

/* When sample 39 has ended (pcm_voice_ended), stop_channel. */
void pcm_effect_3f_17_wait_sample(struct channel *channel)
{
	if (!pcm_voice_ended(channel))
		return;
	stop_channel(channel);
}

/* Sound 3F 18: sample 0 (pcm_effect_3f_18_patch, level 0) at its own pitch, pan 4 (centred), keyed on;
   then pcm_effect_3f_18_wait_sample. */
void pcm_effect_3f_18(struct channel *channel)
{
	pcm_load_patch(pcm_effect_3f_18_patch, channel);
	set_pan(channel, 4);
	key_on(channel);
	set_channel_handler(pcm_effect_3f_18_wait_sample, channel);
}

/* When sample 0 has ended (pcm_voice_ended), stop_channel. */
void pcm_effect_3f_18_wait_sample(struct channel *channel)
{
	if (!pcm_voice_ended(channel))
		return;
	stop_channel(channel);
}

/* Sound 3F 19: sample 1 (pcm_effect_3f_19_patch, level 0) at its own pitch, pan 4 (centred), keyed on;
   then pcm_effect_3f_19_wait_sample. */
void pcm_effect_3f_19(struct channel *channel)
{
	pcm_load_patch(pcm_effect_3f_19_patch, channel);
	set_pan(channel, 4);
	key_on(channel);
	set_channel_handler(pcm_effect_3f_19_wait_sample, channel);
}

/* When sample 1 has ended (pcm_voice_ended), stop_channel. */
void pcm_effect_3f_19_wait_sample(struct channel *channel)
{
	if (!pcm_voice_ended(channel))
		return;
	stop_channel(channel);
}

/* Sound 3F 1A: sample 2 (pcm_effect_3f_1a_patch, level 0) at its own pitch, pan 4 (centred), keyed on;
   then pcm_effect_3f_1a_wait_sample. */
void pcm_effect_3f_1a(struct channel *channel)
{
	pcm_load_patch(pcm_effect_3f_1a_patch, channel);
	set_pan(channel, 4);
	key_on(channel);
	set_channel_handler(pcm_effect_3f_1a_wait_sample, channel);
}

/* When sample 2 has ended (pcm_voice_ended), stop_channel. */
void pcm_effect_3f_1a_wait_sample(struct channel *channel)
{
	if (!pcm_voice_ended(channel))
		return;
	stop_channel(channel);
}

/* Sound 3F 1B: sample 3 (pcm_effect_3f_1b_patch, level 0) at its own pitch, pan 4 (centred), keyed on;
   then pcm_effect_3f_1b_wait_sample. */
void pcm_effect_3f_1b(struct channel *channel)
{
	pcm_load_patch(pcm_effect_3f_1b_patch, channel);
	set_pan(channel, 4);
	key_on(channel);
	set_channel_handler(pcm_effect_3f_1b_wait_sample, channel);
}

/* When sample 3 has ended (pcm_voice_ended), stop_channel. */
void pcm_effect_3f_1b_wait_sample(struct channel *channel)
{
	if (!pcm_voice_ended(channel))
		return;
	stop_channel(channel);
}

/* Sound 3F 1C: sample 40 (pcm_effect_3f_1c_patch, level 0) at its own pitch, pan 4 (centred), keyed
   on; then pcm_effect_3f_1c_wait_sample. */
void pcm_effect_3f_1c(struct channel *channel)
{
	pcm_load_patch(pcm_effect_3f_1c_patch, channel);
	set_pan(channel, 4);
	key_on(channel);
	set_channel_handler(pcm_effect_3f_1c_wait_sample, channel);
}

/* When sample 40 has ended (pcm_voice_ended), stop_channel. */
void pcm_effect_3f_1c_wait_sample(struct channel *channel)
{
	if (!pcm_voice_ended(channel))
		return;
	stop_channel(channel);
}

/* Sound 3F 1D: sample 41 (pcm_effect_3f_1d_patch, level 0) at its own pitch, pan 4 (centred), keyed
   on; then pcm_effect_3f_1d_wait_sample. */
void pcm_effect_3f_1d(struct channel *channel)
{
	pcm_load_patch(pcm_effect_3f_1d_patch, channel);
	set_pan(channel, 4);
	key_on(channel);
	set_channel_handler(pcm_effect_3f_1d_wait_sample, channel);
}

/* When sample 41 has ended (pcm_voice_ended), stop_channel. */
void pcm_effect_3f_1d_wait_sample(struct channel *channel)
{
	if (!pcm_voice_ended(channel))
		return;
	stop_channel(channel);
}

/* Sound 3F 1E: sample 42 (pcm_effect_3f_1e_patch, level 0) at its own pitch, pan 4 (centred), keyed
   on; then pcm_effect_3f_1e_wait_sample. */
void pcm_effect_3f_1e(struct channel *channel)
{
	pcm_load_patch(pcm_effect_3f_1e_patch, channel);
	set_pan(channel, 4);
	key_on(channel);
	set_channel_handler(pcm_effect_3f_1e_wait_sample, channel);
}

/* When sample 42 has ended (pcm_voice_ended), stop_channel. */
void pcm_effect_3f_1e_wait_sample(struct channel *channel)
{
	if (!pcm_voice_ended(channel))
		return;
	stop_channel(channel);
}

/* Sound 3F 1F: sample 43 (pcm_effect_3f_1f_patch, level 0) at its own pitch, pan 4 (centred), keyed
   on; then pcm_effect_3f_1f_wait_sample. */
void pcm_effect_3f_1f(struct channel *channel)
{
	pcm_load_patch(pcm_effect_3f_1f_patch, channel);
	set_pan(channel, 4);
	key_on(channel);
	set_channel_handler(pcm_effect_3f_1f_wait_sample, channel);
}

/* When sample 43 has ended (pcm_voice_ended), stop_channel. */
void pcm_effect_3f_1f_wait_sample(struct channel *channel)
{
	if (!pcm_voice_ended(channel))
		return;
	stop_channel(channel);
}

/* Sound 3F 20: sample 4 (pcm_effect_3f_20_patch, level 80) at its own pitch, pan 2 (to the left),
   keyed on; then pcm_effect_3f_20_wait_sample. */
void pcm_effect_3f_20(struct channel *channel)
{
	pcm_load_patch(pcm_effect_3f_20_patch, channel);
	set_pan(channel, 2);
	key_on(channel);
	set_channel_handler(pcm_effect_3f_20_wait_sample, channel);
}

/* When sample 4 has ended (pcm_voice_ended), stop_channel. */
void pcm_effect_3f_20_wait_sample(struct channel *channel)
{
	if (!pcm_voice_ended(channel))
		return;
	stop_channel(channel);
}

/* Sound 3F 21: sample 5 (pcm_effect_3f_21_patch, level 56) at its own pitch, pan 3 (a little to the
   left), keyed on; then pcm_effect_3f_21_wait_sample. */
void pcm_effect_3f_21(struct channel *channel)
{
	pcm_load_patch(pcm_effect_3f_21_patch, channel);
	set_pan(channel, 3);
	key_on(channel);
	set_channel_handler(pcm_effect_3f_21_wait_sample, channel);
}

/* When sample 5 has ended (pcm_voice_ended), stop_channel. */
void pcm_effect_3f_21_wait_sample(struct channel *channel)
{
	if (!pcm_voice_ended(channel))
		return;
	stop_channel(channel);
}

/* Sound 3F 22: sample 6 (pcm_effect_3f_22_patch, level 80) at its own pitch, pan 5 (a little to the
   right), keyed on; then pcm_effect_3f_22_wait_sample. */
void pcm_effect_3f_22(struct channel *channel)
{
	pcm_load_patch(pcm_effect_3f_22_patch, channel);
	set_pan(channel, 5);
	key_on(channel);
	set_channel_handler(pcm_effect_3f_22_wait_sample, channel);
}

/* When sample 6 has ended (pcm_voice_ended), stop_channel. */
void pcm_effect_3f_22_wait_sample(struct channel *channel)
{
	if (!pcm_voice_ended(channel))
		return;
	stop_channel(channel);
}

/* Sound 3F 23: sample 7 (pcm_effect_3f_23_patch, level 88) at its own pitch, pan 6 (to the right),
   keyed on; then pcm_effect_3f_23_wait_sample. */
void pcm_effect_3f_23(struct channel *channel)
{
	pcm_load_patch(pcm_effect_3f_23_patch, channel);
	set_pan(channel, 6);
	key_on(channel);
	set_channel_handler(pcm_effect_3f_23_wait_sample, channel);
}

/* When sample 7 has ended (pcm_voice_ended), stop_channel. */
void pcm_effect_3f_23_wait_sample(struct channel *channel)
{
	if (!pcm_voice_ended(channel))
		return;
	stop_channel(channel);
}

/* Sound 3F 24: sample 8 (pcm_effect_3f_24_patch, level 0) at its own pitch, pan 2 (to the left), keyed
   on; then pcm_effect_3f_24_wait_sample. */
void pcm_effect_3f_24(struct channel *channel)
{
	pcm_load_patch(pcm_effect_3f_24_patch, channel);
	set_pan(channel, 2);
	key_on(channel);
	set_channel_handler(pcm_effect_3f_24_wait_sample, channel);
}

/* When sample 8 has ended (pcm_voice_ended), stop_channel. */
void pcm_effect_3f_24_wait_sample(struct channel *channel)
{
	if (!pcm_voice_ended(channel))
		return;
	stop_channel(channel);
}

/* Sound 3F 25: sample 9 (pcm_effect_3f_25_patch, level 48) at its own pitch, pan 3 (a little to the
   left), keyed on; then pcm_effect_3f_25_wait_sample. */
void pcm_effect_3f_25(struct channel *channel)
{
	pcm_load_patch(pcm_effect_3f_25_patch, channel);
	set_pan(channel, 3);
	key_on(channel);
	set_channel_handler(pcm_effect_3f_25_wait_sample, channel);
}

/* When sample 9 has ended (pcm_voice_ended), stop_channel. */
void pcm_effect_3f_25_wait_sample(struct channel *channel)
{
	if (!pcm_voice_ended(channel))
		return;
	stop_channel(channel);
}

/* Sound 3F 26: sample 10 (pcm_effect_3f_26_patch, level 16) at its own pitch, pan 5 (a little to the
   right), keyed on; then pcm_effect_3f_26_wait_sample. */
void pcm_effect_3f_26(struct channel *channel)
{
	pcm_load_patch(pcm_effect_3f_26_patch, channel);
	set_pan(channel, 5);
	key_on(channel);
	set_channel_handler(pcm_effect_3f_26_wait_sample, channel);
}

/* When sample 10 has ended (pcm_voice_ended), stop_channel. */
void pcm_effect_3f_26_wait_sample(struct channel *channel)
{
	if (!pcm_voice_ended(channel))
		return;
	stop_channel(channel);
}

/* Sound 3F 27: sample 11 (pcm_effect_3f_27_patch, level 16) at its own pitch, pan 6 (to the right),
   keyed on; then pcm_effect_3f_27_wait_sample. */
void pcm_effect_3f_27(struct channel *channel)
{
	pcm_load_patch(pcm_effect_3f_27_patch, channel);
	set_pan(channel, 6);
	key_on(channel);
	set_channel_handler(pcm_effect_3f_27_wait_sample, channel);
}

/* When sample 11 has ended (pcm_voice_ended), stop_channel. */
void pcm_effect_3f_27_wait_sample(struct channel *channel)
{
	if (!pcm_voice_ended(channel))
		return;
	stop_channel(channel);
}

/* Sound 3F 28: sample 12 (pcm_effect_3f_28_patch, level 0) at its own pitch, pan 4 (centred), keyed
   on; then pcm_effect_3f_28_wait_sample. */
void pcm_effect_3f_28(struct channel *channel)
{
	pcm_load_patch(pcm_effect_3f_28_patch, channel);
	set_pan(channel, 4);
	key_on(channel);
	set_channel_handler(pcm_effect_3f_28_wait_sample, channel);
}

/* When sample 12 has ended (pcm_voice_ended), stop_channel. */
void pcm_effect_3f_28_wait_sample(struct channel *channel)
{
	if (!pcm_voice_ended(channel))
		return;
	stop_channel(channel);
}

/* Sound 3F 29: sample 13 (pcm_effect_3f_29_patch, level 32) at its own pitch, pan 4 (centred), keyed
   on; then pcm_effect_3f_29_wait_sample. */
void pcm_effect_3f_29(struct channel *channel)
{
	pcm_load_patch(pcm_effect_3f_29_patch, channel);
	set_pan(channel, 4);
	key_on(channel);
	set_channel_handler(pcm_effect_3f_29_wait_sample, channel);
}

/* When sample 13 has ended (pcm_voice_ended), stop_channel. */
void pcm_effect_3f_29_wait_sample(struct channel *channel)
{
	if (!pcm_voice_ended(channel))
		return;
	stop_channel(channel);
}

/* Sound 3F 2A: sample 14 (pcm_effect_3f_2a_patch, level 32) at its own pitch, pan 4 (centred), keyed
   on; then pcm_effect_3f_2a_wait_sample. */
void pcm_effect_3f_2a(struct channel *channel)
{
	pcm_load_patch(pcm_effect_3f_2a_patch, channel);
	set_pan(channel, 4);
	key_on(channel);
	set_channel_handler(pcm_effect_3f_2a_wait_sample, channel);
}

/* When sample 14 has ended (pcm_voice_ended), stop_channel. */
void pcm_effect_3f_2a_wait_sample(struct channel *channel)
{
	if (!pcm_voice_ended(channel))
		return;
	stop_channel(channel);
}

/* Sound 3F 2B: sample 15 (pcm_effect_3f_2b_patch, level 32) at its own pitch, pan 4 (centred), keyed
   on; then pcm_effect_3f_2b_wait_sample. */
void pcm_effect_3f_2b(struct channel *channel)
{
	pcm_load_patch(pcm_effect_3f_2b_patch, channel);
	set_pan(channel, 4);
	key_on(channel);
	set_channel_handler(pcm_effect_3f_2b_wait_sample, channel);
}

/* When sample 15 has ended (pcm_voice_ended), stop_channel. */
void pcm_effect_3f_2b_wait_sample(struct channel *channel)
{
	if (!pcm_voice_ended(channel))
		return;
	stop_channel(channel);
}

/* Sound 3F 2C: sample 100 (pcm_effect_3f_2c_patch, level 0) at pitch EA0, pan 4 (centred), keyed on;
   then pcm_effect_3f_2c_wait_sample. */
void pcm_effect_3f_2c(struct channel *channel)
{
	pcm_load_patch(pcm_effect_3f_2c_patch, channel);
	set_pitch(0xEA0, channel);
	set_pan(channel, 4);
	key_on(channel);
	set_channel_handler(pcm_effect_3f_2c_wait_sample, channel);
}

/* When sample 100 has ended (pcm_voice_ended), stop_channel. */
void pcm_effect_3f_2c_wait_sample(struct channel *channel)
{
	if (!pcm_voice_ended(channel))
		return;
	stop_channel(channel);
}

/* Sound 3F 2D: sample 101 (pcm_effect_3f_2d_patch, level 0) at pitch E40, pan 4 (centred), keyed on;
   then pcm_effect_3f_2d_wait_sample. */
void pcm_effect_3f_2d(struct channel *channel)
{
	pcm_load_patch(pcm_effect_3f_2d_patch, channel);
	set_pitch(0xE40, channel);
	set_pan(channel, 4);
	key_on(channel);
	set_channel_handler(pcm_effect_3f_2d_wait_sample, channel);
}

/* When sample 101 has ended (pcm_voice_ended), stop_channel. */
void pcm_effect_3f_2d_wait_sample(struct channel *channel)
{
	if (!pcm_voice_ended(channel))
		return;
	stop_channel(channel);
}

/* Sound 3F 2E: sample 101 (pcm_effect_3f_2e_patch, level 0) at pitch EE0, pan 4 (centred), keyed on;
   then pcm_effect_3f_2e_wait_sample. */
void pcm_effect_3f_2e(struct channel *channel)
{
	pcm_load_patch(pcm_effect_3f_2e_patch, channel);
	set_pitch(0xEE0, channel);
	set_pan(channel, 4);
	key_on(channel);
	set_channel_handler(pcm_effect_3f_2e_wait_sample, channel);
}

/* When sample 101 has ended (pcm_voice_ended), stop_channel. */
void pcm_effect_3f_2e_wait_sample(struct channel *channel)
{
	if (!pcm_voice_ended(channel))
		return;
	stop_channel(channel);
}

/* Sound 3F 2F: stop_channel at once. Its priority is 0 (effect_priorities_2), so it only takes a free
   channel: an empty slot. */
void pcm_effect_3f_2f(struct channel *channel)
{
	stop_channel(channel);
}

/* Sound 3F 30: sample 45 (pcm_effect_3f_30_patch, level 0) at pitch EE0, pan 4 (centred), keyed on;
   then pcm_effect_3f_30_wait_sample. */
void pcm_effect_3f_30(struct channel *channel)
{
	pcm_load_patch(pcm_effect_3f_30_patch, channel);
	set_pitch(0xEE0, channel);
	set_pan(channel, 4);
	key_on(channel);
	set_channel_handler(pcm_effect_3f_30_wait_sample, channel);
}

/* When sample 45 has ended (pcm_voice_ended), stop_channel. */
void pcm_effect_3f_30_wait_sample(struct channel *channel)
{
	if (!pcm_voice_ended(channel))
		return;
	stop_channel(channel);
}

/* Sound 3F 31: sample 46 (pcm_effect_3f_31_patch, level 0) at pitch EE0, pan 4 (centred), keyed on;
   then pcm_effect_3f_31_wait_sample. */
void pcm_effect_3f_31(struct channel *channel)
{
	pcm_load_patch(pcm_effect_3f_31_patch, channel);
	set_pitch(0xEE0, channel);
	set_pan(channel, 4);
	key_on(channel);
	set_channel_handler(pcm_effect_3f_31_wait_sample, channel);
}

/* When sample 46 has ended (pcm_voice_ended), stop_channel. */
void pcm_effect_3f_31_wait_sample(struct channel *channel)
{
	if (!pcm_voice_ended(channel))
		return;
	stop_channel(channel);
}

/* Sound 3F 32: sample 47 (pcm_effect_3f_32_patch, level 0) at pitch EE0, pan 4 (centred), keyed on;
   then pcm_effect_3f_32_wait_sample. */
void pcm_effect_3f_32(struct channel *channel)
{
	pcm_load_patch(pcm_effect_3f_32_patch, channel);
	set_pitch(0xEE0, channel);
	set_pan(channel, 4);
	key_on(channel);
	set_channel_handler(pcm_effect_3f_32_wait_sample, channel);
}

/* When sample 47 has ended (pcm_voice_ended), stop_channel. */
void pcm_effect_3f_32_wait_sample(struct channel *channel)
{
	if (!pcm_voice_ended(channel))
		return;
	stop_channel(channel);
}

/* Sound 3F 33: sample 48 (pcm_effect_3f_33_patch, level 0) at pitch EE0, pan 4 (centred), keyed on;
   then pcm_effect_3f_33_wait_sample. */
void pcm_effect_3f_33(struct channel *channel)
{
	pcm_load_patch(pcm_effect_3f_33_patch, channel);
	set_pitch(0xEE0, channel);
	set_pan(channel, 4);
	key_on(channel);
	set_channel_handler(pcm_effect_3f_33_wait_sample, channel);
}

/* When sample 48 has ended (pcm_voice_ended), stop_channel. */
void pcm_effect_3f_33_wait_sample(struct channel *channel)
{
	if (!pcm_voice_ended(channel))
		return;
	stop_channel(channel);
}

/* Sound 3F 34: sample 50 (pcm_effect_3f_34_patch, level 0) at pitch EF0, pan 4 (centred), keyed on;
   then pcm_effect_3f_34_wait_sample. */
void pcm_effect_3f_34(struct channel *channel)
{
	pcm_load_patch(pcm_effect_3f_34_patch, channel);
	set_pitch(0xEF0, channel);
	set_pan(channel, 4);
	key_on(channel);
	set_channel_handler(pcm_effect_3f_34_wait_sample, channel);
}

/* When sample 50 has ended (pcm_voice_ended), stop_channel. */
void pcm_effect_3f_34_wait_sample(struct channel *channel)
{
	if (!pcm_voice_ended(channel))
		return;
	stop_channel(channel);
}

/* Sound 3F 35: sample 51 (pcm_effect_3f_35_patch, level 0) at pitch EF0, pan 4 (centred), keyed on;
   then pcm_effect_3f_35_wait_sample. */
void pcm_effect_3f_35(struct channel *channel)
{
	pcm_load_patch(pcm_effect_3f_35_patch, channel);
	set_pitch(0xEF0, channel);
	set_pan(channel, 4);
	key_on(channel);
	set_channel_handler(pcm_effect_3f_35_wait_sample, channel);
}

/* When sample 51 has ended (pcm_voice_ended), stop_channel. */
void pcm_effect_3f_35_wait_sample(struct channel *channel)
{
	if (!pcm_voice_ended(channel))
		return;
	stop_channel(channel);
}

/* Sound 3F 36: sample 52 (pcm_effect_3f_36_patch, level 0) at pitch EF0, pan 4 (centred), keyed on;
   then pcm_effect_3f_36_wait_sample. */
void pcm_effect_3f_36(struct channel *channel)
{
	pcm_load_patch(pcm_effect_3f_36_patch, channel);
	set_pitch(0xEF0, channel);
	set_pan(channel, 4);
	key_on(channel);
	set_channel_handler(pcm_effect_3f_36_wait_sample, channel);
}

/* When sample 52 has ended (pcm_voice_ended), stop_channel. */
void pcm_effect_3f_36_wait_sample(struct channel *channel)
{
	if (!pcm_voice_ended(channel))
		return;
	stop_channel(channel);
}

/* Sound 3F 37: sample 49 (pcm_effect_3f_37_patch, level 64) at pitch 0xEF0, pan 4 (centred), keyed on;
   then pcm_effect_3f_37_wait_sample. */
void pcm_effect_3f_37(struct channel *channel)
{
	pcm_load_patch(pcm_effect_3f_37_patch, channel);
	set_pitch(0xEF0, channel);
	set_pan(channel, 4);
	key_on(channel);
	set_channel_handler(pcm_effect_3f_37_wait_sample, channel);
}

/* When sample 49 has ended (pcm_voice_ended), stop_channel. */
void pcm_effect_3f_37_wait_sample(struct channel *channel)
{
	if (!pcm_voice_ended(channel))
		return;
	stop_channel(channel);
}

/* Sound 3F 38: sample 98 (pcm_effect_3f_38_patch, level 0) at its own pitch, pan 4 (centred), keyed
   on; then pcm_effect_3f_38_wait_sample. */
void pcm_effect_3f_38(struct channel *channel)
{
	pcm_load_patch(pcm_effect_3f_38_patch, channel);
	set_pan(channel, 4);
	key_on(channel);
	set_channel_handler(pcm_effect_3f_38_wait_sample, channel);
}

/* When sample 98 has ended (pcm_voice_ended), stop_channel. */
void pcm_effect_3f_38_wait_sample(struct channel *channel)
{
	if (!pcm_voice_ended(channel))
		return;
	stop_channel(channel);
}

/* Unused: set_attenuation with the attenuation it is given, then stop_channel once the channel's
   effect_attenuation is 127: the end of a fade out, which pcm_effect_7a_fade_out, pcm_effect_7c_fade_out
   and pcm_effect_7e_fade_out do on their own. */
void set_attenuation_stop_at_7f(struct channel *channel, uint8_t attenuation)
{
	set_attenuation(channel, attenuation);
	if (channel->effect_attenuation != 0x7F)
		return;
	stop_channel(channel);
}

/* Sound 3F 39: sample 97 (pcm_effect_3f_39_patch, level 0) at its own pitch, pan 4 (centred), keyed
   on; then pcm_effect_3f_39_wait_sample. */
void pcm_effect_3f_39(struct channel *channel)
{
	pcm_load_patch(pcm_effect_3f_39_patch, channel);
	set_pan(channel, 4);
	key_on(channel);
	set_channel_handler(pcm_effect_3f_39_wait_sample, channel);
}

/* When sample 97 has ended (pcm_voice_ended), stop_channel. */
void pcm_effect_3f_39_wait_sample(struct channel *channel)
{
	if (!pcm_voice_ended(channel))
		return;
	stop_channel(channel);
}

/* Sound 3F 3A: sample 78 (pcm_effect_3f_3a_patch, level 16) at its own pitch, pan 4 (centred), keyed
   on; then pcm_effect_3f_3a_wait_sample. */
void pcm_effect_3f_3a(struct channel *channel)
{
	set_pan(channel, 4);
	pcm_load_patch(pcm_effect_3f_3a_patch, channel);
	key_on(channel);
	set_channel_handler(pcm_effect_3f_3a_wait_sample, channel);
}

/* When sample 78 has ended (pcm_voice_ended), stop_channel. */
void pcm_effect_3f_3a_wait_sample(struct channel *channel)
{
	if (!pcm_voice_ended(channel))
		return;
	stop_channel(channel);
}

/* Sound 3F 3B: sample 95 (pcm_effect_3f_3b_patch, level 16) at its own pitch, pan 4 (centred), keyed
   on; then pcm_effect_3f_3b_wait_sample. */
void pcm_effect_3f_3b(struct channel *channel)
{
	set_pan(channel, 4);
	pcm_load_patch(pcm_effect_3f_3b_patch, channel);
	key_on(channel);
	set_channel_handler(pcm_effect_3f_3b_wait_sample, channel);
}

/* When sample 95 has ended (pcm_voice_ended), stop_channel. */
void pcm_effect_3f_3b_wait_sample(struct channel *channel)
{
	if (!pcm_voice_ended(channel))
		return;
	stop_channel(channel);
}

/* Sound 42: sample 114 (pcm_effect_42_patch, level 16, decay step 6), pan 4 (centred), then
   pcm_jingle_start with pcm_effect_42_notes: the third part of the jingle of effects 40, 41 and 42,
   whose notes fade in their rests. */
void pcm_effect_42(struct channel *channel)
{
	pcm_load_patch(pcm_effect_42_patch, channel);
	set_pan(channel, 4);
	pcm_jingle_start(pcm_effect_42_notes, channel);
}

/* Sound 41: sample 105 (pcm_effect_41_patch, level 16), pan 4 (centred), then pcm_jingle_start with
   pcm_effect_41_notes: the second part of the jingle of effects 40, 41 and 42. */
void pcm_effect_41(struct channel *channel)
{
	pcm_load_patch(pcm_effect_41_patch, channel);
	set_pan(channel, 4);
	pcm_jingle_start(pcm_effect_41_notes, channel);
}

/* Sound 40: sample 115 (pcm_effect_40_patch, level 48), pan 4 (centred), then pcm_jingle_start with
   pcm_effect_40_notes: the first part of a jingle of five notes in the same rhythm on three voices
   (sound 40 with argument 2 starts 40, 41 and 42; their priority 0xC0 outlasts sound 00). */
void pcm_effect_40(struct channel *channel)
{
	pcm_load_patch(pcm_effect_40_patch, channel);
	set_pan(channel, 4);
	pcm_jingle_start(pcm_effect_40_notes, channel);
}

/* The list of notes of effect 40, 41 or 42 into notes, 1 pass to wait, then pcm_jingle_next_note. */
void pcm_jingle_start(const uint16_t *notes, struct channel *channel)
{
	channel->notes = notes;
	channel->passes = 1;
	set_channel_handler(pcm_jingle_next_note, channel);
}

/* When the passes have run out (pcm_jingle_count), the list's next note: its pitch (0 ends the effect:
   stop_channel) and its length into passes, keyed on (the sample from its start); then pcm_jingle_rest. */
void pcm_jingle_next_note(struct channel *channel)
{
	if (!pcm_jingle_count(channel))
		return;
	uint16_t pitch = channel->notes[0];
	if (pitch == 0)
	{
		stop_channel(channel);
		return;
	}
	set_pitch(pitch, channel);
	channel->passes = channel->notes[1];
	channel->notes += 2;
	key_on(channel);
	set_channel_handler(pcm_jingle_rest, channel);
}

/* When the note's passes have run out, the rest's length from the list into passes and key off (the
   voice decays by its patch's decay step every 16 passes); then pcm_jingle_next_note. */
void pcm_jingle_rest(struct channel *channel)
{
	if (!pcm_jingle_count(channel))
		return;
	channel->passes = channel->notes[0];
	channel->notes++;
	key_off(channel);
	set_channel_handler(pcm_jingle_next_note, channel);
}

/* One pass less of the note or the rest (passes); true when none is left. */
bool pcm_jingle_count(struct channel *channel)
{
	channel->passes--;
	return channel->passes == 0;
}

/* Sound 43: sample 145 (pcm_effect_43_patch, level 64) at its own pitch, pan 4 (centred), keyed on;
   then pcm_effect_43_wait_sample. */
void pcm_effect_43(struct channel *channel)
{
	pcm_load_patch(pcm_effect_43_patch, channel);
	set_pan(channel, 4);
	key_on(channel);
	set_channel_handler(pcm_effect_43_wait_sample, channel);
}

/* When sample 145 has ended (pcm_voice_ended), stop_channel. */
void pcm_effect_43_wait_sample(struct channel *channel)
{
	if (!pcm_voice_ended(channel))
		return;
	stop_channel(channel);
}

/* Sound 44: sample 53 (pcm_effect_44_patch, level 0) at its own pitch, pan 4 (centred), keyed on; then
   pcm_effect_44_wait_sample. */
void pcm_effect_44(struct channel *channel)
{
	pcm_load_patch(pcm_effect_44_patch, channel);
	set_pan(channel, 4);
	key_on(channel);
	set_channel_handler(pcm_effect_44_wait_sample, channel);
}

/* When sample 53 has ended (pcm_voice_ended), stop_channel. */
void pcm_effect_44_wait_sample(struct channel *channel)
{
	if (!pcm_voice_ended(channel))
		return;
	stop_channel(channel);
}

/* Sound 45: sample 54 (pcm_effect_45_patch, level 0) at its own pitch, pan 4 (centred), keyed on; then
   pcm_effect_45_wait_sample. */
void pcm_effect_45(struct channel *channel)
{
	pcm_load_patch(pcm_effect_45_patch, channel);
	set_pan(channel, 4);
	key_on(channel);
	set_channel_handler(pcm_effect_45_wait_sample, channel);
}

/* When sample 54 has ended (pcm_voice_ended), stop_channel. */
void pcm_effect_45_wait_sample(struct channel *channel)
{
	if (!pcm_voice_ended(channel))
		return;
	stop_channel(channel);
}

/* Sound 46: sample 59 (pcm_effect_46_patch, level 56) at its own pitch, pan 4 (centred), keyed on, to
   play 4 times (count); then pcm_effect_46_retrigger. */
void pcm_effect_46(struct channel *channel)
{
	pcm_load_patch(pcm_effect_46_patch, channel);
	set_pan(channel, 4);
	key_on(channel);
	channel->count = 4;
	set_channel_handler(pcm_effect_46_retrigger, channel);
}

/* Each time the sample ends (pcm_voice_ended), one play less: after the last, stop_channel; before, key
   off and on (the sample again from its start). */
void pcm_effect_46_retrigger(struct channel *channel)
{
	if (!pcm_voice_ended(channel))
		return;
	channel->count--;
	if (channel->count == 0)
	{
		stop_channel(channel);
		return;
	}
	key_off(channel);
	key_on(channel);
}

/* Sound 47: sample 81 (pcm_effect_47_patch, level 16) at its own pitch, pan 4 (centred), keyed on;
   then pcm_effect_47_wait_sample. */
void pcm_effect_47(struct channel *channel)
{
	pcm_load_patch(pcm_effect_47_patch, channel);
	set_pan(channel, 4);
	key_on(channel);
	set_channel_handler(pcm_effect_47_wait_sample, channel);
}

/* When sample 81 has ended (pcm_voice_ended), stop_channel. */
void pcm_effect_47_wait_sample(struct channel *channel)
{
	if (!pcm_voice_ended(channel))
		return;
	stop_channel(channel);
}

/* Sound 48: sample 70 (pcm_effect_48_patch, level 16) at its own pitch, pan 4 (centred), keyed on;
   then pcm_effect_48_wait_sample. */
void pcm_effect_48(struct channel *channel)
{
	pcm_load_patch(pcm_effect_48_patch, channel);
	set_pan(channel, 4);
	key_on(channel);
	set_channel_handler(pcm_effect_48_wait_sample, channel);
}

/* When sample 70 has ended (pcm_voice_ended), stop_channel. */
void pcm_effect_48_wait_sample(struct channel *channel)
{
	if (!pcm_voice_ended(channel))
		return;
	stop_channel(channel);
}

/* Sound 49: sample 91 (pcm_effect_49_patch, level 0) at its own pitch, pan 4 (centred), keyed on; then
   pcm_effect_49_wait_sample. */
void pcm_effect_49(struct channel *channel)
{
	pcm_load_patch(pcm_effect_49_patch, channel);
	set_pan(channel, 4);
	key_on(channel);
	set_channel_handler(pcm_effect_49_wait_sample, channel);
}

/* When sample 91 has ended (pcm_voice_ended), stop_channel. */
void pcm_effect_49_wait_sample(struct channel *channel)
{
	if (!pcm_voice_ended(channel))
		return;
	stop_channel(channel);
}

/* Sound 4A: sample 54 (pcm_effect_4a_patch, level 64) at its own pitch, pan 4 (centred), keyed on;
   then pcm_effect_4a_wait_sample. */
void pcm_effect_4a(struct channel *channel)
{
	pcm_load_patch(pcm_effect_4a_patch, channel);
	set_pan(channel, 4);
	key_on(channel);
	set_channel_handler(pcm_effect_4a_wait_sample, channel);
}

/* When sample 54 has ended (pcm_voice_ended), stop_channel. */
void pcm_effect_4a_wait_sample(struct channel *channel)
{
	if (!pcm_voice_ended(channel))
		return;
	stop_channel(channel);
}

/* Sound 4B: sample 44 (pcm_effect_4b_patch, level 0) at its own pitch, pan 4 (centred), keyed on; then
   pcm_effect_4b_wait_sample. */
void pcm_effect_4b(struct channel *channel)
{
	pcm_load_patch(pcm_effect_4b_patch, channel);
	set_pan(channel, 4);
	key_on(channel);
	set_channel_handler(pcm_effect_4b_wait_sample, channel);
}

/* When sample 44 has ended (pcm_voice_ended), stop_channel. */
void pcm_effect_4b_wait_sample(struct channel *channel)
{
	if (!pcm_voice_ended(channel))
		return;
	stop_channel(channel);
}

/* Sound 4C: sample 72 (pcm_effect_4c_patch, level 0) at its own pitch, pan 4 (centred), keyed on; then
   pcm_effect_4c_wait_sample. */
void pcm_effect_4c(struct channel *channel)
{
	pcm_load_patch(pcm_effect_4c_patch, channel);
	set_pan(channel, 4);
	key_on(channel);
	set_channel_handler(pcm_effect_4c_wait_sample, channel);
}

/* When sample 72 has ended (pcm_voice_ended), stop_channel. */
void pcm_effect_4c_wait_sample(struct channel *channel)
{
	if (!pcm_voice_ended(channel))
		return;
	stop_channel(channel);
}

/* Sound 4D: sample 73 (pcm_effect_4d_patch, level 32) at its own pitch, pan 4 (centred), keyed on;
   then pcm_effect_4d_wait_sample. */
void pcm_effect_4d(struct channel *channel)
{
	pcm_load_patch(pcm_effect_4d_patch, channel);
	set_pan(channel, 4);
	key_on(channel);
	set_channel_handler(pcm_effect_4d_wait_sample, channel);
}

/* When sample 73 has ended (pcm_voice_ended), stop_channel. */
void pcm_effect_4d_wait_sample(struct channel *channel)
{
	if (!pcm_voice_ended(channel))
		return;
	stop_channel(channel);
}

/* Sound 4E: sample 90 (pcm_effect_4e_patch, level 32) at its own pitch, pan 4 (centred), keyed on;
   then pcm_effect_4e_wait_sample. */
void pcm_effect_4e(struct channel *channel)
{
	pcm_load_patch(pcm_effect_4e_patch, channel);
	set_pan(channel, 4);
	key_on(channel);
	set_channel_handler(pcm_effect_4e_wait_sample, channel);
}

/* When sample 90 has ended (pcm_voice_ended), stop_channel. */
void pcm_effect_4e_wait_sample(struct channel *channel)
{
	if (!pcm_voice_ended(channel))
		return;
	stop_channel(channel);
}

/* Sound 4F: sample 69 (pcm_effect_4f_patch, level 0) at its own pitch, pan 4 (centred), keyed on; then
   pcm_effect_4f_wait_sample. */
void pcm_effect_4f(struct channel *channel)
{
	pcm_load_patch(pcm_effect_4f_patch, channel);
	set_pan(channel, 4);
	key_on(channel);
	set_channel_handler(pcm_effect_4f_wait_sample, channel);
}

/* When sample 69 has ended (pcm_voice_ended), stop_channel. */
void pcm_effect_4f_wait_sample(struct channel *channel)
{
	if (!pcm_voice_ended(channel))
		return;
	stop_channel(channel);
}

/* Sound 50: sample 147 (pcm_effect_50_patch, level 0) at pitch F00, pan 4 (centred), keyed on silent
   (attenuation 7F, set_attenuation), timer 1; then pcm_effect_50_fade. */
void pcm_effect_50(struct channel *channel)
{
	pcm_load_patch(pcm_effect_50_patch, channel);
	set_pitch(0xF00, channel);
	set_pan(channel, 4);
	channel->effect_attenuation = 0x7F;
	set_attenuation(channel, 0x7F);
	key_on(channel);
	channel->timer = 1;
	set_channel_handler(pcm_effect_50_fade, channel);
}

/* Fades the sample in: every pass the attenuation one less (set_attenuation), down to 0 (127 passes);
   then pcm_effect_50_wait_sample. */
void pcm_effect_50_fade(struct channel *channel)
{
	channel->timer--;
	if (channel->timer != 0)
		return;
	channel->timer = 1;
	channel->effect_attenuation--;
	set_attenuation(channel, channel->effect_attenuation);
	if (channel->effect_attenuation != 0)
		return;
	set_channel_handler(pcm_effect_50_wait_sample, channel);
}

/* When sample 147 has ended (pcm_voice_ended), stop_channel. */
void pcm_effect_50_wait_sample(struct channel *channel)
{
	if (!pcm_voice_ended(channel))
		return;
	stop_channel(channel);
}

/* Sound 51: sample 146 (pcm_effect_51_patch, level 0) at pitch F00, pan 4 (centred), keyed on; then
   pcm_effect_51_wait_sample. */
void pcm_effect_51(struct channel *channel)
{
	pcm_load_patch(pcm_effect_51_patch, channel);
	set_pitch(0xF00, channel);
	set_pan(channel, 4);
	key_on(channel);
	set_channel_handler(pcm_effect_51_wait_sample, channel);
}

/* When sample 146 has ended (pcm_voice_ended), stop_channel. */
void pcm_effect_51_wait_sample(struct channel *channel)
{
	if (!pcm_voice_ended(channel))
		return;
	stop_channel(channel);
}

/* Sound 52: sample 94 (pcm_effect_52_patch, level 32, decay step 8) at pitch 0xF00, pan 4 (centred),
   keyed on for 112 passes (count); then pcm_effect_52_delay. */
void pcm_effect_52(struct channel *channel)
{
	pcm_load_patch(pcm_effect_52_patch, channel);
	set_pitch(0xF00, channel);
	set_pan(channel, 4);
	key_on(channel);
	channel->count = 0x70;
	set_channel_handler(pcm_effect_52_delay, channel);
}

/* When the count runs out, key off (the sample fades, 8 more attenuation every 16 passes) and a count of
   256 passes; then pcm_effect_52_hold. */
void pcm_effect_52_delay(struct channel *channel)
{
	channel->count--;
	if (channel->count != 0)
		return;
	key_off(channel);
	channel->count = 0;
	set_channel_handler(pcm_effect_52_hold, channel);
}

/* After 256 passes, stop_channel, whether the sample has ended or not. */
void pcm_effect_52_hold(struct channel *channel)
{
	channel->count--;
	if (channel->count != 0)
		return;
	stop_channel(channel);
}

/* Sound 53: sample 92 (pcm_effect_53_patch, level 0) at its own pitch, pan 4 (centred), keyed on; then
   pcm_effect_53_wait_sample. */
void pcm_effect_53(struct channel *channel)
{
	pcm_load_patch(pcm_effect_53_patch, channel);
	set_pan(channel, 4);
	key_on(channel);
	set_channel_handler(pcm_effect_53_wait_sample, channel);
}

/* When sample 92 has ended (pcm_voice_ended), stop_channel. */
void pcm_effect_53_wait_sample(struct channel *channel)
{
	if (!pcm_voice_ended(channel))
		return;
	stop_channel(channel);
}

/* Sound 54: sample 55 (pcm_effect_54_patch, level 0) at its own pitch, pan 6 (to the right), keyed on,
   timer 144; then pcm_effect_54_move_pan. */
void pcm_effect_54(struct channel *channel)
{
	pcm_load_patch(pcm_effect_54_patch, channel);
	channel->pan = 6;
	set_pan(channel, 6);
	key_on(channel);
	channel->timer = 0x90;
	set_channel_handler(pcm_effect_54_move_pan, channel);
}

/* Every 144 passes the pan one step to the left, from 6 down to 2 (the sound crosses from right to left
   in 576 passes); then pcm_effect_54_wait_sample. */
void pcm_effect_54_move_pan(struct channel *channel)
{
	channel->timer--;
	if (channel->timer != 0)
		return;
	channel->timer = 0x90;
	channel->pan--;
	set_pan(channel, channel->pan);
	if (channel->pan != 2)
		return;
	set_channel_handler(pcm_effect_54_wait_sample, channel);
}

/* When sample 55 has ended (pcm_voice_ended), stop_channel. */
void pcm_effect_54_wait_sample(struct channel *channel)
{
	if (!pcm_voice_ended(channel))
		return;
	stop_channel(channel);
}

/* Sound 55: sample 68 (pcm_effect_55_patch, level 0) at pitch E40, pan 4 (centred), keyed on; then
   pcm_effect_55_wait_sample. */
void pcm_effect_55(struct channel *channel)
{
	pcm_load_patch(pcm_effect_55_patch, channel);
	set_pitch(0xE40, channel);
	set_pan(channel, 4);
	key_on(channel);
	set_channel_handler(pcm_effect_55_wait_sample, channel);
}

/* When sample 68 has ended (pcm_voice_ended), stop_channel. */
void pcm_effect_55_wait_sample(struct channel *channel)
{
	if (!pcm_voice_ended(channel))
		return;
	stop_channel(channel);
}

/* Sound 56: sample 79 (pcm_effect_56_patch, level 0) at pitch E00, attenuation 0 (set_attenuation),
   pan 6 (to the right), keyed on; then pcm_effect_56_retrigger. */
void pcm_effect_56(struct channel *channel)
{
	pcm_load_patch(pcm_effect_56_patch, channel);
	set_pitch(0xE00, channel);
	set_attenuation(channel, 0);
	set_pan(channel, 6);
	key_on(channel);
	set_channel_handler(pcm_effect_56_retrigger, channel);
}

/* When the sample ends (pcm_voice_ended), key off and on again at attenuation 96, pan 3 (a little to the
   left): an echo; then pcm_effect_56_retrigger_2. */
void pcm_effect_56_retrigger(struct channel *channel)
{
	if (!pcm_voice_ended(channel))
		return;
	key_off(channel);
	set_attenuation(channel, 0x60);
	set_pan(channel, 3);
	key_on(channel);
	set_channel_handler(pcm_effect_56_retrigger_2, channel);
}

/* When it ends, a third time at attenuation 112, pan 2 (to the left); then pcm_effect_56_wait_sample. */
void pcm_effect_56_retrigger_2(struct channel *channel)
{
	if (!pcm_voice_ended(channel))
		return;
	key_off(channel);
	set_attenuation(channel, 0x70);
	set_pan(channel, 2);
	key_on(channel);
	set_channel_handler(pcm_effect_56_wait_sample, channel);
}

/* When sample 79 has ended (pcm_voice_ended), stop_channel. */
void pcm_effect_56_wait_sample(struct channel *channel)
{
	if (!pcm_voice_ended(channel))
		return;
	stop_channel(channel);
}

/* Sound 57: sample 74 (pcm_effect_57_patch, level 0, decay step 9) at pitch F00, pan 4 (centred),
   keyed on for 512 passes; then pcm_effect_57_retrigger. */
void pcm_effect_57(struct channel *channel)
{
	pcm_load_patch(pcm_effect_57_patch, channel);
	set_pitch(0xF00, channel);
	set_pan(channel, 4);
	key_on(channel);
	channel->passes = 0x200;
	set_channel_handler(pcm_effect_57_retrigger, channel);
}

/* When the passes run out (pcm_effect_57_update), sample 74 again from its start at pitch EC0 (lower),
   keyed off at once so that it fades (9 more attenuation every 16 passes), for 640 passes; then
   pcm_effect_57_note. */
void pcm_effect_57_retrigger(struct channel *channel)
{
	if (!pcm_effect_57_update(channel))
		return;
	key_off(channel);
	set_pitch(0xEC0, channel);
	key_on(channel);
	key_off(channel);
	channel->passes = 0x280;
	set_channel_handler(pcm_effect_57_note, channel);
}

/* When the passes run out, sample 17 (pcm_effect_57_patch_2, level 16) at pitch 0xF60, pan 4 (centred),
   keyed on; then pcm_effect_57_wait_sample. */
void pcm_effect_57_note(struct channel *channel)
{
	if (!pcm_effect_57_update(channel))
		return;
	pcm_load_patch(pcm_effect_57_patch_2, channel);
	set_pitch(0xF60, channel);
	set_pan(channel, 4);
	key_on(channel);
	set_channel_handler(pcm_effect_57_wait_sample, channel);
}

/* When sample 17 has ended (pcm_voice_ended), stop_channel. */
void pcm_effect_57_wait_sample(struct channel *channel)
{
	if (!pcm_voice_ended(channel))
		return;
	stop_channel(channel);
}

/* One pass less (passes); true when none is left. */
bool pcm_effect_57_update(struct channel *channel)
{
	channel->passes--;
	return channel->passes == 0;
}

/* Sound 58: sample 77 (pcm_effect_58_patch, level 0) at pitch FA0, pan 4 (centred), keyed on, to play
   5 times (count); then pcm_effect_58_retrigger. */
void pcm_effect_58(struct channel *channel)
{
	pcm_load_patch(pcm_effect_58_patch, channel);
	set_pitch(0xFA0, channel);
	set_pan(channel, 4);
	key_on(channel);
	channel->count = 5;
	set_channel_handler(pcm_effect_58_retrigger, channel);
}

/* Each time the sample ends (pcm_voice_ended), one play less: after the last, stop_channel; before, key
   off and on (the sample again from its start). */
void pcm_effect_58_retrigger(struct channel *channel)
{
	if (!pcm_voice_ended(channel))
		return;
	channel->count--;
	if (channel->count == 0)
	{
		stop_channel(channel);
		return;
	}
	key_off(channel);
	key_on(channel);
}

/* Sound 59: sample 144 (pcm_effect_59_patch, level 0) at its own pitch, pan 4 (centred), keyed on;
   then pcm_effect_59_wait_sample. */
void pcm_effect_59(struct channel *channel)
{
	pcm_load_patch(pcm_effect_59_patch, channel);
	set_pan(channel, 4);
	key_on(channel);
	set_channel_handler(pcm_effect_59_wait_sample, channel);
}

/* When sample 144 has ended (pcm_voice_ended), stop_channel. */
void pcm_effect_59_wait_sample(struct channel *channel)
{
	if (!pcm_voice_ended(channel))
		return;
	stop_channel(channel);
}

/* Sound 5A: sample 74 (pcm_effect_5a_patch, level 0) at its own pitch, pan 4 (centred), keyed on; then
   pcm_effect_5a_wait_sample. */
void pcm_effect_5a(struct channel *channel)
{
	pcm_load_patch(pcm_effect_5a_patch, channel);
	set_pan(channel, 4);
	key_on(channel);
	set_channel_handler(pcm_effect_5a_wait_sample, channel);
}

/* When sample 74 has ended (pcm_voice_ended), stop_channel. */
void pcm_effect_5a_wait_sample(struct channel *channel)
{
	if (!pcm_voice_ended(channel))
		return;
	stop_channel(channel);
}

/* Sound 5B: sample 74 (pcm_effect_5b_patch, level 0, decay step 8) at its own pitch, pan 4 (centred),
   keyed on and off at once, so that it fades from its start (8 more attenuation every 16 passes); then
   pcm_effect_5b_wait_sample. */
void pcm_effect_5b(struct channel *channel)
{
	pcm_load_patch(pcm_effect_5b_patch, channel);
	set_pan(channel, 4);
	key_on(channel);
	key_off(channel);
	set_channel_handler(pcm_effect_5b_wait_sample, channel);
}

/* When sample 74 has ended (pcm_voice_ended), stop_channel. */
void pcm_effect_5b_wait_sample(struct channel *channel)
{
	if (!pcm_voice_ended(channel))
		return;
	stop_channel(channel);
}

/* Sound 5C: sample 94 (pcm_effect_5c_patch, level 0, decay step 16) at pitch 0xF40, pan 4 (centred),
   keyed on for 64 passes (count); then pcm_effect_5c_delay. */
void pcm_effect_5c(struct channel *channel)
{
	pcm_load_patch(pcm_effect_5c_patch, channel);
	set_pitch(0xF40, channel);
	set_pan(channel, 4);
	key_on(channel);
	channel->count = 0x40;
	set_channel_handler(pcm_effect_5c_delay, channel);
}

/* When the count runs out, key off (the sample fades, 16 more attenuation every 16 passes) and a count
   of 256 passes; then pcm_effect_5c_hold. */
void pcm_effect_5c_delay(struct channel *channel)
{
	channel->count--;
	if (channel->count != 0)
		return;
	key_off(channel);
	channel->count = 0;
	set_channel_handler(pcm_effect_5c_hold, channel);
}

/* After 256 passes, stop_channel, whether the sample has ended or not. */
void pcm_effect_5c_hold(struct channel *channel)
{
	channel->count--;
	if (channel->count != 0)
		return;
	stop_channel(channel);
}

/* Sound 5D: sample 94 (pcm_effect_5d_patch, level 0, decay step 8) at its own pitch, pan 4 (centred),
   keyed on for 128 passes (count); then pcm_effect_5d_delay. */
void pcm_effect_5d(struct channel *channel)
{
	pcm_load_patch(pcm_effect_5d_patch, channel);
	set_pan(channel, 4);
	key_on(channel);
	channel->count = 0x80;
	set_channel_handler(pcm_effect_5d_delay, channel);
}

/* When the count runs out, key off (the sample fades, 8 more attenuation every 16 passes) and a count of
   256 passes; then pcm_effect_5d_hold. */
void pcm_effect_5d_delay(struct channel *channel)
{
	channel->count--;
	if (channel->count != 0)
		return;
	key_off(channel);
	channel->count = 0;
	set_channel_handler(pcm_effect_5d_hold, channel);
}

/* After 256 passes, stop_channel, whether the sample has ended or not. */
void pcm_effect_5d_hold(struct channel *channel)
{
	channel->count--;
	if (channel->count != 0)
		return;
	stop_channel(channel);
}

/* Sound 5E: sample 77 (pcm_effect_5e_patch, level 0) at its own pitch, pan 4 (centred), keyed on; then
   pcm_effect_5e_wait_sample. */
void pcm_effect_5e(struct channel *channel)
{
	pcm_load_patch(pcm_effect_5e_patch, channel);
	set_pan(channel, 4);
	key_on(channel);
	set_channel_handler(pcm_effect_5e_wait_sample, channel);
}

/* When sample 77 has ended (pcm_voice_ended), stop_channel. */
void pcm_effect_5e_wait_sample(struct channel *channel)
{
	if (!pcm_voice_ended(channel))
		return;
	stop_channel(channel);
}

/* Sound 5F: sample 58 (pcm_effect_5f_patch, level 0) at its own pitch, pan 4 (centred), keyed on; then
   pcm_effect_5f_wait_sample. */
void pcm_effect_5f(struct channel *channel)
{
	pcm_load_patch(pcm_effect_5f_patch, channel);
	set_pan(channel, 4);
	key_on(channel);
	set_channel_handler(pcm_effect_5f_wait_sample, channel);
}

/* When sample 58 has ended (pcm_voice_ended), stop_channel. */
void pcm_effect_5f_wait_sample(struct channel *channel)
{
	if (!pcm_voice_ended(channel))
		return;
	stop_channel(channel);
}

/* Sound 60: sample 57 (pcm_effect_60_patch, level 0) at its own pitch, pan 4 (centred), keyed on; then
   pcm_effect_60_wait_sample. */
void pcm_effect_60(struct channel *channel)
{
	pcm_load_patch(pcm_effect_60_patch, channel);
	set_pan(channel, 4);
	key_on(channel);
	set_channel_handler(pcm_effect_60_wait_sample, channel);
}

/* When sample 57 has ended (pcm_voice_ended), stop_channel. */
void pcm_effect_60_wait_sample(struct channel *channel)
{
	if (!pcm_voice_ended(channel))
		return;
	stop_channel(channel);
}

/* Sound 61: sample 60 (pcm_effect_61_patch, level 16) at its own pitch, pan 4 (centred), keyed on;
   then pcm_effect_61_wait_sample. */
void pcm_effect_61(struct channel *channel)
{
	pcm_load_patch(pcm_effect_61_patch, channel);
	set_pan(channel, 4);
	key_on(channel);
	set_channel_handler(pcm_effect_61_wait_sample, channel);
}

/* When sample 60 has ended (pcm_voice_ended), stop_channel. */
void pcm_effect_61_wait_sample(struct channel *channel)
{
	if (!pcm_voice_ended(channel))
		return;
	stop_channel(channel);
}

/* Sound 62: sample 76 (pcm_effect_62_patch, level 0) at its own pitch, pan 4 (centred), keyed on; then
   pcm_effect_62_wait_sample. */
void pcm_effect_62(struct channel *channel)
{
	pcm_load_patch(pcm_effect_62_patch, channel);
	set_pan(channel, 4);
	key_on(channel);
	set_channel_handler(pcm_effect_62_wait_sample, channel);
}

/* When sample 76 has ended (pcm_voice_ended), stop_channel. */
void pcm_effect_62_wait_sample(struct channel *channel)
{
	if (!pcm_voice_ended(channel))
		return;
	stop_channel(channel);
}

/* Sound 63: sample 56 (pcm_effect_63_patch, level 48) at its own pitch, pan 4 (centred), keyed on;
   then pcm_effect_63_wait_sample. */
void pcm_effect_63(struct channel *channel)
{
	pcm_load_patch(pcm_effect_63_patch, channel);
	set_pan(channel, 4);
	key_on(channel);
	set_channel_handler(pcm_effect_63_wait_sample, channel);
}

/* When sample 56 has ended (pcm_voice_ended), stop_channel. */
void pcm_effect_63_wait_sample(struct channel *channel)
{
	if (!pcm_voice_ended(channel))
		return;
	stop_channel(channel);
}

/* Sound 64: sample 64 (pcm_effect_64_patch, level 16) at its own pitch, pan 4 (centred), keyed on;
   then pcm_effect_64_wait_sample. */
void pcm_effect_64(struct channel *channel)
{
	pcm_load_patch(pcm_effect_64_patch, channel);
	set_pan(channel, 4);
	key_on(channel);
	set_channel_handler(pcm_effect_64_wait_sample, channel);
}

/* When sample 64 has ended (pcm_voice_ended), stop_channel. */
void pcm_effect_64_wait_sample(struct channel *channel)
{
	if (!pcm_voice_ended(channel))
		return;
	stop_channel(channel);
}

/* Sound 65: sample 122 (pcm_effect_65_patch, level 48) at its own pitch, pan 4 (centred), keyed on;
   then pcm_effect_65_wait_sample. */
void pcm_effect_65(struct channel *channel)
{
	pcm_load_patch(pcm_effect_65_patch, channel);
	set_pan(channel, 4);
	key_on(channel);
	set_channel_handler(pcm_effect_65_wait_sample, channel);
}

/* When sample 122 has ended (pcm_voice_ended), stop_channel. */
void pcm_effect_65_wait_sample(struct channel *channel)
{
	if (!pcm_voice_ended(channel))
		return;
	stop_channel(channel);
}

/* Sound 66: sample 102 (pcm_effect_66_patch, level 16) at its own pitch, pan 4 (centred), keyed on;
   then pcm_effect_66_wait_sample. */
void pcm_effect_66(struct channel *channel)
{
	pcm_load_patch(pcm_effect_66_patch, channel);
	set_pan(channel, 4);
	key_on(channel);
	set_channel_handler(pcm_effect_66_wait_sample, channel);
}

/* When sample 102 has ended (pcm_voice_ended), stop_channel. */
void pcm_effect_66_wait_sample(struct channel *channel)
{
	if (!pcm_voice_ended(channel))
		return;
	stop_channel(channel);
}

/* Sound 67: sample 61 (pcm_effect_67_patch, level 16) at its own pitch, pan 4 (centred), keyed on;
   then pcm_effect_67_wait_sample. */
void pcm_effect_67(struct channel *channel)
{
	pcm_load_patch(pcm_effect_67_patch, channel);
	set_pan(channel, 4);
	key_on(channel);
	set_channel_handler(pcm_effect_67_wait_sample, channel);
}

/* When sample 61 has ended (pcm_voice_ended), stop_channel. */
void pcm_effect_67_wait_sample(struct channel *channel)
{
	if (!pcm_voice_ended(channel))
		return;
	stop_channel(channel);
}

/* Sound 68: sample 62 (pcm_effect_68_patch, level 16) at its own pitch, pan 4 (centred), keyed on;
   then pcm_effect_68_wait_sample. */
void pcm_effect_68(struct channel *channel)
{
	pcm_load_patch(pcm_effect_68_patch, channel);
	set_pan(channel, 4);
	key_on(channel);
	set_channel_handler(pcm_effect_68_wait_sample, channel);
}

/* When sample 62 has ended (pcm_voice_ended), stop_channel. */
void pcm_effect_68_wait_sample(struct channel *channel)
{
	if (!pcm_voice_ended(channel))
		return;
	stop_channel(channel);
}

/* Sound 69: sample 63 (pcm_effect_69_patch, level 32) at its own pitch, pan 4 (centred), keyed on;
   then pcm_effect_69_wait_sample. */
void pcm_effect_69(struct channel *channel)
{
	pcm_load_patch(pcm_effect_69_patch, channel);
	set_pan(channel, 4);
	key_on(channel);
	set_channel_handler(pcm_effect_69_wait_sample, channel);
}

/* When sample 63 has ended (pcm_voice_ended), stop_channel. */
void pcm_effect_69_wait_sample(struct channel *channel)
{
	if (!pcm_voice_ended(channel))
		return;
	stop_channel(channel);
}

/* Sound 6A: sample 83 (pcm_effect_6a_patch, level 16) at its own pitch, pan 4 (centred), keyed on;
   then pcm_effect_6a_wait_sample. */
void pcm_effect_6a(struct channel *channel)
{
	pcm_load_patch(pcm_effect_6a_patch, channel);
	set_pan(channel, 4);
	key_on(channel);
	set_channel_handler(pcm_effect_6a_wait_sample, channel);
}

/* When sample 83 has ended (pcm_voice_ended), stop_channel. */
void pcm_effect_6a_wait_sample(struct channel *channel)
{
	if (!pcm_voice_ended(channel))
		return;
	stop_channel(channel);
}

/* Sound 6B: sample 66 (pcm_effect_6b_patch, level 48) at its own pitch, pan 4 (centred), keyed on;
   then pcm_effect_6b_wait_sample. */
void pcm_effect_6b(struct channel *channel)
{
	pcm_load_patch(pcm_effect_6b_patch, channel);
	set_pan(channel, 4);
	key_on(channel);
	set_channel_handler(pcm_effect_6b_wait_sample, channel);
}

/* When sample 66 has ended (pcm_voice_ended), stop_channel. */
void pcm_effect_6b_wait_sample(struct channel *channel)
{
	if (!pcm_voice_ended(channel))
		return;
	stop_channel(channel);
}

/* Sound 6C: sample 67 (pcm_effect_6c_patch, level 64) at its own pitch, pan 4 (centred), keyed on;
   then pcm_effect_6c_wait_sample. */
void pcm_effect_6c(struct channel *channel)
{
	pcm_load_patch(pcm_effect_6c_patch, channel);
	set_pan(channel, 4);
	key_on(channel);
	set_channel_handler(pcm_effect_6c_wait_sample, channel);
}

/* When sample 67 has ended (pcm_voice_ended), stop_channel. */
void pcm_effect_6c_wait_sample(struct channel *channel)
{
	if (!pcm_voice_ended(channel))
		return;
	stop_channel(channel);
}

/* Sound 6D: sample 75 (pcm_effect_6d_patch, level 0) at its own pitch, pan 4 (centred), keyed on; then
   pcm_effect_6d_wait_sample. */
void pcm_effect_6d(struct channel *channel)
{
	pcm_load_patch(pcm_effect_6d_patch, channel);
	set_pan(channel, 4);
	key_on(channel);
	set_channel_handler(pcm_effect_6d_wait_sample, channel);
}

/* When sample 75 has ended (pcm_voice_ended), stop_channel. */
void pcm_effect_6d_wait_sample(struct channel *channel)
{
	if (!pcm_voice_ended(channel))
		return;
	stop_channel(channel);
}

/* Sound 6E: sample 94 (pcm_effect_6e_patch, level 0) at its own pitch, pan 4 (centred), keyed on; then
   pcm_effect_6e_wait_sample. */
void pcm_effect_6e(struct channel *channel)
{
	pcm_load_patch(pcm_effect_6e_patch, channel);
	set_pan(channel, 4);
	key_on(channel);
	set_channel_handler(pcm_effect_6e_wait_sample, channel);
}

/* When sample 94 has ended (pcm_voice_ended), stop_channel. */
void pcm_effect_6e_wait_sample(struct channel *channel)
{
	if (!pcm_voice_ended(channel))
		return;
	stop_channel(channel);
}

/* Sound 6F: sample 65 (pcm_effect_6f_patch, level 0) at its own pitch, pan 4 (centred), keyed on; then
   pcm_effect_6f_wait_sample. */
void pcm_effect_6f(struct channel *channel)
{
	pcm_load_patch(pcm_effect_6f_patch, channel);
	set_pan(channel, 4);
	key_on(channel);
	set_channel_handler(pcm_effect_6f_wait_sample, channel);
}

/* When sample 65 has ended (pcm_voice_ended), stop_channel. */
void pcm_effect_6f_wait_sample(struct channel *channel)
{
	if (!pcm_voice_ended(channel))
		return;
	stop_channel(channel);
}

/* Sound 70: sample 84 (pcm_effect_70_patch, level 0) at its own pitch, pan 4 (centred), keyed on; then
   pcm_effect_70_wait_sample. */
void pcm_effect_70(struct channel *channel)
{
	pcm_load_patch(pcm_effect_70_patch, channel);
	set_pan(channel, 4);
	key_on(channel);
	set_channel_handler(pcm_effect_70_wait_sample, channel);
}

/* When sample 84 has ended (pcm_voice_ended), stop_channel. */
void pcm_effect_70_wait_sample(struct channel *channel)
{
	if (!pcm_voice_ended(channel))
		return;
	stop_channel(channel);
}

/* Sound 71: sample 93 (pcm_effect_71_patch, level 0) at its own pitch, pan 4 (centred), keyed on; then
   pcm_effect_71_wait_sample. */
void pcm_effect_71(struct channel *channel)
{
	pcm_load_patch(pcm_effect_71_patch, channel);
	set_pan(channel, 4);
	key_on(channel);
	set_channel_handler(pcm_effect_71_wait_sample, channel);
}

/* When sample 93 has ended (pcm_voice_ended), stop_channel. */
void pcm_effect_71_wait_sample(struct channel *channel)
{
	if (!pcm_voice_ended(channel))
		return;
	stop_channel(channel);
}

/* Sound 72: sample 80 (pcm_effect_72_patch, level 32) at its own pitch, pan 4 (centred), keyed on;
   then pcm_effect_72_wait_sample. */
void pcm_effect_72(struct channel *channel)
{
	set_pan(channel, 4);
	pcm_load_patch(pcm_effect_72_patch, channel);
	key_on(channel);
	set_channel_handler(pcm_effect_72_wait_sample, channel);
}

/* When sample 80 has ended (pcm_voice_ended), stop_channel. */
void pcm_effect_72_wait_sample(struct channel *channel)
{
	if (!pcm_voice_ended(channel))
		return;
	stop_channel(channel);
}

/* Sound 73: sample 85 (pcm_effect_73_patch, level 48) at its own pitch, pan 4 (centred), keyed on;
   then pcm_effect_73_wait_sample. */
void pcm_effect_73(struct channel *channel)
{
	set_pan(channel, 4);
	pcm_load_patch(pcm_effect_73_patch, channel);
	key_on(channel);
	set_channel_handler(pcm_effect_73_wait_sample, channel);
}

/* When sample 85 has ended (pcm_voice_ended), stop_channel. */
void pcm_effect_73_wait_sample(struct channel *channel)
{
	if (!pcm_voice_ended(channel))
		return;
	stop_channel(channel);
}

/* Sound 74: sample 86 (pcm_effect_74_patch, level 48) at its own pitch, pan 4 (centred), keyed on;
   then pcm_effect_74_wait_sample. */
void pcm_effect_74(struct channel *channel)
{
	set_pan(channel, 4);
	pcm_load_patch(pcm_effect_74_patch, channel);
	key_on(channel);
	set_channel_handler(pcm_effect_74_wait_sample, channel);
}

/* When sample 86 has ended (pcm_voice_ended), stop_channel. */
void pcm_effect_74_wait_sample(struct channel *channel)
{
	if (!pcm_voice_ended(channel))
		return;
	stop_channel(channel);
}

/* Sound 75: sample 87 (pcm_effect_75_patch, level 16) at its own pitch, pan 4 (centred), keyed on;
   then pcm_effect_75_wait_sample. */
void pcm_effect_75(struct channel *channel)
{
	set_pan(channel, 4);
	pcm_load_patch(pcm_effect_75_patch, channel);
	key_on(channel);
	set_channel_handler(pcm_effect_75_wait_sample, channel);
}

/* When sample 87 has ended (pcm_voice_ended), stop_channel. */
void pcm_effect_75_wait_sample(struct channel *channel)
{
	if (!pcm_voice_ended(channel))
		return;
	stop_channel(channel);
}

/* Sound 76: sample 96 (pcm_effect_76_patch, level 32) at its own pitch, pan 4 (centred), keyed on;
   then pcm_effect_76_wait_sample. */
void pcm_effect_76(struct channel *channel)
{
	set_pan(channel, 4);
	pcm_load_patch(pcm_effect_76_patch, channel);
	key_on(channel);
	set_channel_handler(pcm_effect_76_wait_sample, channel);
}

/* When sample 96 has ended (pcm_voice_ended), stop_channel. */
void pcm_effect_76_wait_sample(struct channel *channel)
{
	if (!pcm_voice_ended(channel))
		return;
	stop_channel(channel);
}

/* Sound 77: sample 94 (pcm_effect_77_patch, level 0, decay step 4) at its own pitch, pan 4 (centred),
   keyed on for 128 passes (count); then pcm_effect_77_delay. */
void pcm_effect_77(struct channel *channel)
{
	pcm_load_patch(pcm_effect_77_patch, channel);
	set_pan(channel, 4);
	key_on(channel);
	channel->count = 0x80;
	set_channel_handler(pcm_effect_77_delay, channel);
}

/* When the count runs out, key off (the sample fades, 4 more attenuation every 16 passes) and a count of
   256 passes; then pcm_effect_77_hold. */
void pcm_effect_77_delay(struct channel *channel)
{
	channel->count--;
	if (channel->count != 0)
		return;
	key_off(channel);
	channel->count = 0;
	set_channel_handler(pcm_effect_77_hold, channel);
}

/* After 256 passes, stop_channel, whether the sample has ended or not. */
void pcm_effect_77_hold(struct channel *channel)
{
	channel->count--;
	if (channel->count != 0)
		return;
	stop_channel(channel);
}

/* Sound 78: stop_channel at once. Its priority is 0 (effect_priorities_40), so it only takes a free
   channel: an empty slot. */
void pcm_effect_78(struct channel *channel)
{
	stop_channel(channel);
}

/* Sound 79: sample 68 (pcm_effect_79_patch, level 0) at its own pitch, pan 4 (centred), keyed on; then
   pcm_effect_79_wait_sample. */
void pcm_effect_79(struct channel *channel)
{
	pcm_load_patch(pcm_effect_79_patch, channel);
	set_pan(channel, 4);
	key_on(channel);
	set_channel_handler(pcm_effect_79_wait_sample, channel);
}

/* When sample 68 has ended (pcm_voice_ended), stop_channel. */
void pcm_effect_79_wait_sample(struct channel *channel)
{
	if (!pcm_voice_ended(channel))
		return;
	stop_channel(channel);
}

/* Sound 7A: sample 88 (pcm_effect_7a_patch, level 32) at its own pitch, pan 4 (centred), keyed on at
   attenuation 96 (set_attenuation), timer 1; then pcm_effect_7a_fade_in. */
void pcm_effect_7a(struct channel *channel)
{
	pcm_load_patch(pcm_effect_7a_patch, channel);
	set_pan(channel, 4);
	channel->effect_attenuation = 0x60;
	set_attenuation(channel, 0x60);
	key_on(channel);
	channel->timer = 1;
	set_channel_handler(pcm_effect_7a_fade_in, channel);
}

/* Fades in: every pass the attenuation one less (set_attenuation), down to 0 (96 passes), the sample
   played again whenever it ends (pcm_effect_7a_replay); then 2560 passes and pcm_effect_7a_delay. */
void pcm_effect_7a_fade_in(struct channel *channel)
{
	pcm_effect_7a_replay(channel);
	channel->timer--;
	if (channel->timer != 0)
		return;
	channel->timer = 1;
	channel->effect_attenuation--;
	set_attenuation(channel, channel->effect_attenuation);
	if (channel->effect_attenuation != 0)
		return;
	channel->passes = 0xA00;
	set_channel_handler(pcm_effect_7a_delay, channel);
}

/* Holds the sound until passes runs out, played again whenever it ends; then attenuation 0, timer 1 and
   pcm_effect_7a_fade_out. */
void pcm_effect_7a_delay(struct channel *channel)
{
	pcm_effect_7a_replay(channel);
	channel->passes--;
	if (channel->passes != 0)
		return;
	channel->effect_attenuation = 0;
	channel->timer = 1;
	set_channel_handler(pcm_effect_7a_fade_out, channel);
}

/* Fades out: every 8 passes the attenuation one more (set_attenuation), the sample played again whenever
   it ends; at 7F, stop_channel. */
void pcm_effect_7a_fade_out(struct channel *channel)
{
	pcm_effect_7a_replay(channel);
	channel->timer--;
	if (channel->timer != 0)
		return;
	channel->timer = 8;
	channel->effect_attenuation++;
	set_attenuation(channel, channel->effect_attenuation);
	if (channel->effect_attenuation != 0x7F)
		return;
	stop_channel(channel);
}

/* When the sample has ended (pcm_voice_ended), key off and on: the sample again from its start. */
void pcm_effect_7a_replay(struct channel *channel)
{
	if (!pcm_voice_ended(channel))
		return;
	key_off(channel);
	key_on(channel);
}

/* Sound 7B: sample 71 (pcm_effect_7b_patch, level 0) at its own pitch, pan 4 (centred), keyed on; then
   pcm_effect_7b_wait_sample. */
void pcm_effect_7b(struct channel *channel)
{
	pcm_load_patch(pcm_effect_7b_patch, channel);
	set_pan(channel, 4);
	key_on(channel);
	set_channel_handler(pcm_effect_7b_wait_sample, channel);
}

/* When sample 71 has ended (pcm_voice_ended), stop_channel. */
void pcm_effect_7b_wait_sample(struct channel *channel)
{
	if (!pcm_voice_ended(channel))
		return;
	stop_channel(channel);
}

/* Sound 7C: sample 82 (pcm_effect_7c_patch, level 64) at its own pitch, pan 4 (centred), keyed on at
   attenuation 64 (set_attenuation), timer 1; then pcm_effect_7c_fade_in. */
void pcm_effect_7c(struct channel *channel)
{
	pcm_load_patch(pcm_effect_7c_patch, channel);
	set_pan(channel, 4);
	channel->effect_attenuation = 0x40;
	set_attenuation(channel, 0x40);
	key_on(channel);
	channel->timer = 1;
	set_channel_handler(pcm_effect_7c_fade_in, channel);
}

/* Fades in: every 4 passes the attenuation one less (set_attenuation), down to 0 (253 passes), the
   sample played again whenever it ends (pcm_effect_7c_replay); then 4352 passes and pcm_effect_7c_delay. */
void pcm_effect_7c_fade_in(struct channel *channel)
{
	pcm_effect_7c_replay(channel);
	channel->timer--;
	if (channel->timer != 0)
		return;
	channel->timer = 4;
	channel->effect_attenuation--;
	set_attenuation(channel, channel->effect_attenuation);
	if (channel->effect_attenuation != 0)
		return;
	channel->passes = 0x1100;
	set_channel_handler(pcm_effect_7c_delay, channel);
}

/* Holds the sound until passes runs out, played again whenever it ends; then attenuation 0, timer 1 and
   pcm_effect_7c_fade_out. */
void pcm_effect_7c_delay(struct channel *channel)
{
	pcm_effect_7c_replay(channel);
	channel->passes--;
	if (channel->passes != 0)
		return;
	channel->effect_attenuation = 0;
	channel->timer = 1;
	set_channel_handler(pcm_effect_7c_fade_out, channel);
}

/* Fades out: every 8 passes the attenuation one more (set_attenuation), the sample played again whenever
   it ends; at 7F, stop_channel. */
void pcm_effect_7c_fade_out(struct channel *channel)
{
	pcm_effect_7c_replay(channel);
	channel->timer--;
	if (channel->timer != 0)
		return;
	channel->timer = 8;
	channel->effect_attenuation++;
	set_attenuation(channel, channel->effect_attenuation);
	if (channel->effect_attenuation != 0x7F)
		return;
	stop_channel(channel);
}

/* When the sample has ended (pcm_voice_ended), key off and on: the sample again from its start. */
void pcm_effect_7c_replay(struct channel *channel)
{
	if (!pcm_voice_ended(channel))
		return;
	key_off(channel);
	key_on(channel);
}

/* Sound 7D: sample 99 (pcm_effect_7d_patch, level 0) at its own pitch, pan 4 (centred), keyed on; then
   pcm_effect_7d_wait_sample. */
void pcm_effect_7d(struct channel *channel)
{
	pcm_load_patch(pcm_effect_7d_patch, channel);
	set_pan(channel, 4);
	key_on(channel);
	set_channel_handler(pcm_effect_7d_wait_sample, channel);
}

/* When sample 99 has ended (pcm_voice_ended), stop_channel. */
void pcm_effect_7d_wait_sample(struct channel *channel)
{
	if (!pcm_voice_ended(channel))
		return;
	stop_channel(channel);
}

/* Sound 7E: sample 89 (pcm_effect_7e_patch, level 80) at its own pitch, pan 4 (centred), keyed on, for
   1536 passes; then pcm_effect_7e_delay. */
void pcm_effect_7e(struct channel *channel)
{
	pcm_load_patch(pcm_effect_7e_patch, channel);
	set_pan(channel, 4);
	key_on(channel);
	channel->passes = 0x600;
	set_channel_handler(pcm_effect_7e_delay, channel);
}

/* Holds the sound until passes runs out, the sample played again whenever it ends
   (pcm_effect_7e_replay); then attenuation 0, timer 1 and pcm_effect_7e_fade_out. */
void pcm_effect_7e_delay(struct channel *channel)
{
	pcm_effect_7e_replay(channel);
	channel->passes--;
	if (channel->passes != 0)
		return;
	channel->effect_attenuation = 0;
	channel->timer = 1;
	set_channel_handler(pcm_effect_7e_fade_out, channel);
}

/* Fades out: every 8 passes the attenuation one more (set_attenuation), the sample played again whenever
   it ends; at 7F, stop_channel. */
void pcm_effect_7e_fade_out(struct channel *channel)
{
	pcm_effect_7e_replay(channel);
	channel->timer--;
	if (channel->timer != 0)
		return;
	channel->timer = 8;
	channel->effect_attenuation++;
	set_attenuation(channel, channel->effect_attenuation);
	if (channel->effect_attenuation != 0x7F)
		return;
	stop_channel(channel);
}

/* When the sample has ended (pcm_voice_ended), key off and on: the sample again from its start. */
void pcm_effect_7e_replay(struct channel *channel)
{
	if (!pcm_voice_ended(channel))
		return;
	key_off(channel);
	key_on(channel);
}

/* Sound 7F: sample 89 (pcm_effect_7f_patch, level 48) at its own pitch, its pan and attenuation by the
   position it is given (pcm_effect_7f_set_attenuation), keyed on; then pcm_effect_7f_retrigger. */
void pcm_effect_7f(struct channel *channel)
{
	pcm_load_patch(pcm_effect_7f_patch, channel);
	pcm_effect_7f_set_attenuation(channel);
	key_on(channel);
	set_channel_handler(pcm_effect_7f_retrigger, channel);
}

/* Every pass: when the sample has ended (pcm_voice_ended), key off and on (the sample again: it plays
   until position 0); then pcm_effect_7f_set_attenuation. */
void pcm_effect_7f_retrigger(struct channel *channel)
{
	if (!pcm_voice_ended(channel))
	{
		pcm_effect_7f_set_attenuation(channel);
		return;
	}
	key_off(channel);
	key_on(channel);
	pcm_effect_7f_set_attenuation(channel);
}

/* Where the sound is (position's low 3 bits; a sound 7F while the effect plays changes it): 0 stops
   the channel, 1-7 set the pan and the attenuation of effect_levels (from the right, pan 7, to the left,
   pan 1, loudest at 4 in the centre). */
void pcm_effect_7f_set_attenuation(struct channel *channel)
{
	uint8_t position = channel->position & 7;

	if (position == 0)
	{
		stop_channel(channel);
		return;
	}
	set_pan(channel, effect_levels[position - 1].pan);
	set_attenuation(channel, effect_levels[position - 1].attenuation);
}
