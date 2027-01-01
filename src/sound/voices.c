/**
 *    Name:        voices.c
 *    Description: what the channels' voices are told: instruments, volumes, pitches, keys, the vibrato and the pan
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    01-01-2027
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (Konami, 1991): its sound, decompiled into C by
 *    tools/decompile_sound.py with the names of sound_symbols.txt.
 */
#include "sound.h"

/* Stops what the channel plays: key off, the fastest release, its sound and priority 0, channel_idle its
   handler. */
void stop_channel(struct channel *channel)
{
	key_off(channel);
	fast_release(channel);
	channel->sound = 0;
	channel->priority = 0;
	set_channel_handler(channel_idle, channel);
}

/* What runs the channel from its next pass on. */
void set_channel_handler(channel_handler handler, struct channel *channel)
{
	channel->handler = handler;
}

/* A free channel's handler: nothing. */
void channel_idle(struct channel *channel)
{
	(void)channel;
}

/* An instrument for a synthesizer's channel: keyed off and released at the fastest first; its
   connection and levels are kept in the channel, then update_volume. */
void load_patch(const struct fm_patch *patch, struct channel *channel)
{
	key_off(channel);
	fast_release(channel);
	synth_instrument(channel->voice, patch);
	channel->connection = patch->connection;
	channel->m1_total_level = patch->m1_total_level;
	channel->c1_total_level = patch->c1_total_level;
	channel->m2_total_level = patch->m2_total_level;
	channel->c2_total_level = patch->c2_total_level;
	update_volume(channel);
}

/* An instrument for a sampler's channel: the voice stopped, its sample chosen, the instrument's level
   and decay_step into the channel, then update_volume. */
void pcm_load_patch(const struct pcm_patch *patch, struct channel *channel)
{
	sample_stop(channel->voice);
	sample_choose(channel->voice, &samples[patch->sample]);
	channel->level = patch->level;
	channel->decay_step = patch->decay_step;
	update_volume(channel);
}

/* How much is taken off the channel: 0 the loudest, 127 silent; then update_volume. */
void set_attenuation(struct channel *channel, uint8_t attenuation)
{
	channel->attenuation = attenuation;
	update_volume(channel);
}

/* The channel's attenuation to its voice: the synthesizer's four operators' levels, the attenuation
   added to the carriers' (carrier_masks, by the algorithm in connection), or pcm_update_volume. */
void update_volume(struct channel *channel)
{
	if (channel->voice >= PCM_0)
	{
		pcm_update_volume(channel);
		return;
	}
	uint8_t carriers = write_operator_level(0, carrier_masks[channel->connection & 7], channel, channel->m1_total_level);
	carriers = write_operator_level(1, carriers, channel, channel->m2_total_level);
	carriers = write_operator_level(2, carriers, channel, channel->c1_total_level);
	write_operator_level(3, carriers, channel, channel->c2_total_level);
}

/* One operator's total level: the attenuation added (at most 127) when the carriers' mask says it is a
   carrier; hands the mask back shifted for the next operator. */
uint8_t write_operator_level(uint8_t operator_number, uint8_t carriers, struct channel *channel, uint8_t level)
{
	if (carriers & 0x80)
	{
		level += channel->attenuation;
		if (level > 0x7F)
			level = 0x7F;
	}
	synth_level(channel->voice, operator_number, level);
	return carriers << 1;
}

/* A sampler's voice's volume: 127 less the attenuation, the instrument's level and the decay (each sum
   at most 127), and 0 below 4. */
void pcm_update_volume(struct channel *channel)
{
	uint8_t attenuation = channel->attenuation + channel->level;

	if (attenuation > 0x7F)
		attenuation = 0x7F;
	attenuation += channel->decay;
	if (attenuation > 0x7F)
		attenuation = 0x7F;
	sample_volume(channel->voice, attenuation > 0x7B ? 0 : 0x7F - attenuation);
}

/* The channel's pitch to its voice: the synthesizer's as a note (note_codes; the high byte's octaves
   wrap past 8) and its fraction, or the sampler's as it is. */
void set_pitch(uint16_t pitch, struct channel *channel)
{
	if (channel->voice >= PCM_0)
	{
		sample_pitch(channel->voice, pitch);
		return;
	}
	pitch = ((pitch & 0x1FFF) % 0x1800) * 4;
	synth_pitch(channel->voice, note_codes[pitch >> 8], pitch);
}

/* Keys the channel's voice on: the synthesizer's, or pcm_key_on. */
void key_on(struct channel *channel)
{
	if (channel->voice >= PCM_0)
	{
		pcm_key_on(channel);
		return;
	}
	synth_key_on(channel->voice);
}

/* Starts a sampler's voice from its sample's first level, unless it is keyed already; the decay goes
   back to 0, then update_volume. */
void pcm_key_on(struct channel *channel)
{
	if (channel->keyed)
		return;
	sample_start(channel->voice);
	channel->keyed = true;
	channel->decay = 0;
	update_volume(channel);
}

/* Keys the channel's voice off: the synthesizer's; a sampler's is no longer keyed, and its sample plays on to
   its end, decaying. */
void key_off(struct channel *channel)
{
	if (channel->voice >= PCM_0)
	{
		channel->keyed = false;
		return;
	}
	synth_key_off(channel->voice);
}

/* The synthesizer's voice releases at the fastest; a sampler's decay goes to 7F, silent at the next volume. */
void fast_release(struct channel *channel)
{
	if (channel->voice >= PCM_0)
	{
		channel->decay = 0x7F;
		return;
	}
	synth_fast_release(channel->voice);
}

/* How deep the synthesizer's vibrato is. */
void set_lfo_pm_depth(uint8_t depth)
{
	synth_vibrato_depth(depth);
}

/* How deep the synthesizer's tremolo is. */
void set_lfo_am_depth(uint8_t depth)
{
	synth_tremolo_depth(depth);
}

/* How much the vibrato moves a synthesizer's channel, 0 to 7, kept in lfo_sensitivity (bits 4-6);
   nothing on the sampler's. */
void set_channel_pm_sensitivity(struct channel *channel, uint8_t sensitivity)
{
	if (channel->voice >= PCM_0)
		return;
	channel->lfo_sensitivity = (channel->lfo_sensitivity & 3) | ((sensitivity & 7) << 4);
	synth_lfo_sensitivity(channel->voice, channel->lfo_sensitivity);
}

/* How much the tremolo moves a synthesizer's channel, 0 to 3, kept in lfo_sensitivity (bits 0-1);
   nothing on the sampler's. */
void set_channel_am_sensitivity(struct channel *channel, uint8_t sensitivity)
{
	if (channel->voice >= PCM_0)
		return;
	channel->lfo_sensitivity = (channel->lfo_sensitivity & 0x70) | (sensitivity & 3);
	synth_lfo_sensitivity(channel->voice, channel->lfo_sensitivity);
}

/* How fast the vibrato and the tremolo go. */
void set_lfo_frequency(uint8_t frequency)
{
	synth_lfo_frequency(frequency);
}

/* The shape of the vibrato's and the tremolo's wave. */
void set_lfo_waveform(uint8_t waveform)
{
	synth_lfo_waveform(waveform);
}

/* The channel's pan: a sampler's voice's place (1 left to 7 right), or what a synthesizer's sounds on (1, 2 or 3, kept in
   connection). */
void set_pan(struct channel *channel, uint8_t pan)
{
	if (channel->voice >= PCM_0)
	{
		sample_pan(channel->voice, pan);
		return;
	}
	channel->connection = (channel->connection & 0x3F) | (pan << 6) | (pan >> 2);
	synth_connection(channel->voice, channel->connection);
}

/* Whether the channel's sampler voice has ended; a synthesizer's channel says it has not. */
bool pcm_voice_ended(struct channel *channel)
{
	return channel->voice >= PCM_0 && !sample_playing(channel->voice);
}
