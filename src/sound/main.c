/**
 *    Name:        main.c
 *    Description: the sounds the game asks for, the start of a song and of an effect, and the passes
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    01-01-2027
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (Konami, 1991): its sound, decompiled into C by
 *    tools/decompile_sound.py with the names of sound_symbols.txt.
 */
#include "sound.h"

/* The channel, from one to another, that already plays a sound: NULL if none does */
static struct channel *channel_playing(uint8_t sound, int first, int last)
{
	for (int number = first; number <= last; number++)
	{
		if (driver.channels[number].sound == sound)
			return &driver.channels[number];
	}
	return NULL;
}

/* The channel, from one to another, that a new sound may take: the last of those of the lowest priority */
static struct channel *channel_to_take(int first, int last)
{
	struct channel *channel = &driver.channels[first];

	for (int number = first + 1; number <= last; number++)
	{
		if (driver.channels[number].priority <= channel->priority)
			channel = &driver.channels[number];
	}
	return channel;
}

/* An effect on a channel from one to another: the one that already plays it, else the one of the lowest priority if the effect's is
   not below it. The channel, its first step and its attenuation set; NULL if the effect has none. */
static struct channel *start_effect(uint8_t sound, uint8_t priority, channel_handler handler, int first, int last)
{
	struct channel *channel = channel_playing(sound, first, last);

	if (channel == NULL)
	{
		channel = channel_to_take(first, last);
		if (priority < channel->priority)
			return NULL;
		channel->sound = sound;
		channel->priority = priority;
	}
	channel->handler = handler;
	channel->attenuation = 0;
	return channel;
}

/* An effect of the synthesizer's: no vibrato, keyed off, released at the fastest. */
static void start_fm_effect(uint8_t sound, uint8_t priority, channel_handler handler)
{
	struct channel *channel = start_effect(sound, priority, handler, FM_0, FM_7);

	if (channel == NULL)
		return;
	set_channel_am_sensitivity(channel, 0);
	set_channel_pm_sensitivity(channel, 0);
	key_off(channel);
	fast_release(channel);
	update_volume(channel);
}

/* An effect of the sampler's, keyed off: its channel, NULL if it has none. */
static struct channel *start_pcm_effect(uint8_t sound, uint8_t priority, channel_handler handler)
{
	struct channel *channel = start_effect(sound, priority, handler, PCM_0, PCM_3);

	if (channel == NULL)
		return NULL;
	key_off(channel);
	update_volume(channel);
	return channel;
}

/* A sound the game asks for, by its number, with its argument. 3F: the effect of effect_handlers_2 that the argument picks. 7F: the
   effect 7F, which moves: the argument says where, to the channel that plays it or to start it if it is not 0. FD: the music fades
   out. Any other below F0: start_sound, and as many sounds after it as the argument says. */
void ask_sound(uint8_t sound, uint8_t argument)
{
	if (sound == 0x3F)
	{
		if (argument < 0x3C)
			start_pcm_effect(argument, effect_priorities_2[argument], effect_handlers_2[argument]);
	}
	else if (sound == 0x7F)
	{
		struct channel *channel = channel_playing(sound, PCM_0, PCM_3);

		if (channel == NULL && argument != 0)
			channel = start_pcm_effect(sound, effect_priorities_40[0x3F], effect_handlers_40[0x3F]);
		if (channel != NULL)
			channel->position = argument;
	}
	else if (sound == 0xFD)
		start_fade(0x20);
	else if (sound < 0xF0)
	{
		for (int number = 0; number <= argument; number++)
			start_sound(sound + number);
	}
}

/* A sound 00 to EF. 00: stop_all_channels. 01-38: an effect of the synthesizer's. 39-3C: the same, of the 2 players versions, where
   their data is. 40-7E: an effect of the sampler's. 80-AF: a song. C0-EF: the song 40 below, at once when no channel plays music,
   else once the music has faded out (fade, fade_next_song). */
void start_sound(uint8_t sound)
{
	if (sound >= 0xC0)
	{
		uint8_t song = sound - 0x40;

		if (song_playing() == 0)
			start_song(song);
		else
		{
			driver.fade_next_song = song;
			start_fade(8);
		}
	}
	else if (sound >= FIRST_SONG)
		start_song(sound);
	else if (sound >= 0x40)
		start_pcm_effect(sound, effect_priorities_40[sound - 0x40], effect_handlers_40[sound - 0x40]);
	else if (sound == 0)
		stop_all_channels();
	else if (sound <= 0x38)
		start_fm_effect(sound, effect_priorities[sound - 1], effect_handlers[sound - 1]);
	else if (sound <= 0x3C && has_later_effects())
		start_fm_effect(sound, effect_priorities[sound - 1], later_effect_handlers[sound - 0x39]);
}

/* Sound 00: stops every channel but those of priority C0 or more (effects 40 to 42), then the music (stop_music). */
void stop_all_channels(void)
{
	for (int number = 0; number < CHANNELS; number++)
	{
		if (driver.channels[number].priority < 0xC0)
			stop_channel(&driver.channels[number]);
	}
	stop_music();
}

/* The music off on the 12 channels (stop_music_channel), and no fade: at a fade's end, and with sound 00. */
void stop_music(void)
{
	for (int number = 0; number < CHANNELS; number++)
		stop_music_channel(&driver.channels[number]);
	stop_fade();
}

/* A song, 80 to AF: each channel starts its track (start_music_track), and no fade. */
void start_song(uint8_t song)
{
	if (song >= FIRST_SONG + SONGS)
		return;
	const struct song *tracks = &songs[song - FIRST_SONG];
	for (int number = 0; number < CHANNELS; number++)
		start_music_track(tracks->data + tracks->tracks[number], &driver.channels[number], song);
	stop_fade();
}

/* The song that plays, 0 none: the first channel's that has a track. */
uint8_t song_playing(void)
{
	for (int number = 0; number < CHANNELS; number++)
	{
		if (driver.channels[number].song != 0)
			return driver.channels[number].song;
	}
	return 0;
}

/* The music quieter and quieter from here on, a step every so many passes. */
void start_fade(uint8_t period)
{
	driver.fade = true;
	driver.fade_period = period;
	driver.fade_timer = period;
}

/* The music at its own volume, and no song waiting for a fade's end. */
void stop_fade(void)
{
	driver.fade = false;
	driver.fade_attenuation = 0;
	driver.fade_timer = 0;
	driver.fade_next_song = 0;
}

/* A pass of the fade: every fade_period passes the music one step quieter. At 48 the song that waits starts; at 127 the music stops. */
static void run_fade(void)
{
	driver.fade_timer--;
	if (driver.fade_timer != 0)
		return;
	driver.fade_timer = driver.fade_period;
	driver.fade_attenuation++;
	if (driver.fade_attenuation == 0x7F)
		stop_music();
	else if (driver.fade_attenuation == 0x30 && driver.fade_next_song != 0)
		start_song(driver.fade_next_song);
}

/* Everything at its start: no sound, each channel with its voice. */
void sound_start(void)
{
	memset(&driver, 0, sizeof(driver));
	sampler_reset();
	for (int number = 0; number < CHANNELS; number++)
		driver.channels[number].voice = number;
	stop_all_channels();
}

/* A channel's pass: its music (music_tick), then its handler. */
void run_channel(struct channel *channel)
{
	music_tick(channel);
	channel->handler(channel);
}

/* A pass of a sampler's channel: on one in 16 (its own, by its number), while its voice is not keyed, the decay one decay_step
   quieter (up to 7F) and update_volume; then run_channel. */
void run_pcm_channel(struct channel *channel)
{
	if ((driver.pass_count & 0xF) == channel->voice && !channel->keyed)
	{
		channel->decay += channel->decay_step;
		if (channel->decay > 0x7F)
			channel->decay = 0x7F;
		update_volume(channel);
	}
	run_channel(channel);
}

/* A pass: every channel moves on, and the fade if the music fades out. */
void sound_pass(void)
{
	for (int number = FM_0; number <= FM_7; number++)
		run_channel(&driver.channels[number]);
	for (int number = PCM_0; number <= PCM_3; number++)
		run_pcm_channel(&driver.channels[number]);
	if (driver.fade)
		run_fade();
	driver.pass_count++;
}

/* Whether the three effects of stage 4's card, which start together, all play. */
static bool stage_4_card_playing(void)
{
	return channel_playing(0x2C, FM_0, FM_7) != NULL && channel_playing(0x2D, FM_0, FM_7) != NULL
		&& channel_playing(0x2E, FM_0, FM_7) != NULL;
}

/* How long it is from one pass to the next, in nanoseconds: PASS_TIME, and as much longer as the song that plays needs
   (song_slowness) and the three effects of stage 4's card do (STAGE_4_CARD_SLOWNESS). */
uint32_t sound_pass_time(void)
{
	uint8_t song = song_playing();
	uint32_t slowness = 0;

	if (song != 0)
		slowness += song_slowness[song - FIRST_SONG];
	if (stage_4_card_playing())
		slowness += STAGE_4_CARD_SLOWNESS;
	return PASS_TIME + PASS_TIME / 1000 * slowness;
}
