/**
 *    Name:        later_effects.c
 *    Description: the four effects that the 2 players versions have more (sounds 39-3C)
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    01-01-2027
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (Konami, 1991): its sound, decompiled into C by
 *    tools/decompile_sound.py with the names of sound_symbols.txt.
 */
#include "sound.h"

/* Whether the assets have what these sounds are made of: the 2 players versions' do. */
bool has_later_effects(void)
{
	return fm_effect_39_patch != NULL;
}

/* The cursor's sound, which fm_effect_3a repeats: attenuation 0x18, then fm_effect_39_sound. */
void fm_effect_39(struct channel *channel)
{
	channel->effect_attenuation = 0x18;
	fm_effect_39_sound(channel);
}

/* Loads fm_effect_39_patch: a rising note four times (fm_effect_39_retrigger), each 0x18 quieter than the last. */
void fm_effect_39_sound(struct channel *channel)
{
	load_patch(fm_effect_39_patch, channel);
	channel->count = 4;
	fm_effect_39_retrigger(channel);
}

/* Sets pitch 0x700 and keys on, for 128 passes of fm_effect_39_slide. */
void fm_effect_39_retrigger(struct channel *channel)
{
	channel->pitch = 0x700;
	set_pitch(0x700, channel);
	key_on(channel);
	channel->timer = 0x80;
	set_channel_handler(fm_effect_39_slide, channel);
}

/* The pitch 18/64 of a semitone higher each pass, played 16 semitones higher in turn every 16 passes; after the 128 passes 0x18
   quieter (set_attenuation) and the next time (fm_effect_39_retrigger), and stop_channel after the fourth. */
void fm_effect_39_slide(struct channel *channel)
{
	channel->pitch += 0x12;
	uint16_t pitch = channel->pitch;
	if (channel->timer & 0x10)
		pitch += 0x400;
	set_pitch(pitch, channel);
	channel->timer--;
	if (channel->timer != 0)
		return;
	channel->effect_attenuation += 0x18;
	set_attenuation(channel, channel->effect_attenuation);
	channel->count--;
	if (channel->count != 0)
	{
		fm_effect_39_retrigger(channel);
		return;
	}
	stop_channel(channel);
}

/* Effect 39's sound at attenuation 0x20, after 112 passes. */
void fm_effect_3a(struct channel *channel)
{
	channel->effect_attenuation = 0x20;
	set_attenuation(channel, 0x20);
	channel->count = 0x70;
	set_channel_handler(fm_effect_3a_delay, channel);
}

/* Counts down the 112 passes, then effect 39's sound (fm_effect_39_sound). */
void fm_effect_3a_delay(struct channel *channel)
{
	channel->count--;
	if (channel->count == 0)
		fm_effect_39_sound(channel);
}

/* The VITAL BONUS' sound, with fm_effect_3c: loads fm_effect_3b_patch at full volume, for a figure of four rising steps
   (fm_effect_3b_retrigger), each time 0x10 quieter, until the attenuation reaches 0x80. */
void fm_effect_3b(struct channel *channel)
{
	load_patch(fm_effect_3b_patch, channel);
	channel->effect_attenuation = 0;
	fm_effect_3b_retrigger(channel);
}

/* Sets pitch 0xE00 and keys on, for 4 steps of 32 passes (fm_effect_3b_slide). */
void fm_effect_3b_retrigger(struct channel *channel)
{
	channel->pitch = 0xE00;
	set_pitch(0xE00, channel);
	key_on(channel);
	channel->count = 4;
	channel->timer = 0x20;
	set_channel_handler(fm_effect_3b_slide, channel);
}

/* One more step of fm_effect_3b's figure or fm_effect_3c's: every 32 passes the pitch 6 semitones higher, not keyed again;
   after the fourth step 0x10 quieter (set_attenuation), and stop_channel once the attenuation reaches 0x80. Whether the figure
   starts again. */
static bool rising_steps(struct channel *channel)
{
	channel->timer--;
	if (channel->timer != 0)
		return false;
	channel->timer = 0x20;
	channel->pitch += 0x180;
	set_pitch(channel->pitch, channel);
	channel->count--;
	if (channel->count != 0)
		return false;
	channel->effect_attenuation += 0x10;
	if (channel->effect_attenuation >= 0x80)
	{
		stop_channel(channel);
		return false;
	}
	set_attenuation(channel, channel->effect_attenuation);
	return true;
}

/* The figure's steps (rising_steps), again and again (fm_effect_3b_retrigger). */
void fm_effect_3b_slide(struct channel *channel)
{
	if (rising_steps(channel))
		fm_effect_3b_retrigger(channel);
}

/* Loads fm_effect_3c_patch at full volume: effect 3B's figure 3 semitones higher (fm_effect_3c_retrigger). */
void fm_effect_3c(struct channel *channel)
{
	load_patch(fm_effect_3c_patch, channel);
	channel->effect_attenuation = 0;
	fm_effect_3c_retrigger(channel);
}

/* Sets pitch 0xEC0 and keys on, for 4 steps of 32 passes (fm_effect_3c_slide). */
void fm_effect_3c_retrigger(struct channel *channel)
{
	channel->pitch = 0xEC0;
	set_pitch(0xEC0, channel);
	key_on(channel);
	channel->count = 4;
	channel->timer = 0x20;
	set_channel_handler(fm_effect_3c_slide, channel);
}

/* The figure's steps (rising_steps), again and again (fm_effect_3c_retrigger). */
void fm_effect_3c_slide(struct channel *channel)
{
	if (rising_steps(channel))
		fm_effect_3c_retrigger(channel);
}
