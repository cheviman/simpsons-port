/**
 *    Name:        music.c
 *    Description: the music: a song's tracks, their notes and commands, the pitch envelope, the gate, the fade's volume
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    01-01-2027
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (Konami, 1991): its sound, decompiled into C by
 *    tools/decompile_sound.py with the names of sound_symbols.txt.
 */
#include "sound.h"

/* Starts the channel's track: the song's number in song, the music's state cleared (tempo 1, time FFFF
   so that the first pass reads, gate_time 1), where the track is; a music sound playing on the channel
   is stopped. */
void start_music_track(const uint8_t *track, struct channel *channel, uint8_t song)
{
	channel->song = song;
	channel->music_priority = 0;
	channel->drum_kit = 0;
	channel->tempo = 1;
	channel->gate = 0;
	channel->octave = 0;
	channel->detune = 0;
	channel->music_attenuation = 0;
	channel->music_pan = 0;
	channel->fm_patch = NULL;
	channel->pcm_patch = NULL;
	channel->lfo_ramp = 0;
	channel->envelope_count_1 = 0;
	channel->envelope_step_1 = 0;
	channel->envelope_count_2 = 0;
	channel->envelope_step_2 = 0;
	channel->envelope_count_3 = 0;
	channel->envelope_step_3 = 0;
	channel->envelope_count_4 = 0;
	channel->envelope_step_4 = 0;
	channel->envelope_period = 0;
	channel->transposition = 0;
	channel->drum_routines = NULL;
	channel->envelope_timer = 0;
	channel->envelope_count = 0;
	channel->note_pitch = 0;
	channel->lfo_ramp_timer = 0;
	channel->lfo_ramp_step = 0;
	channel->jump_count = 0;
	channel->loop_count = 0;
	channel->loop_start = NULL;
	channel->loop_2_count = 0;
	channel->loop_2_start = NULL;
	channel->part_count = 0;
	channel->part_return = NULL;
	channel->time = 0xFFFF;
	channel->gate_time = 1;
	channel->track = track;
	if (channel->sound < FIRST_SONG)
		return;
	stop_channel(channel);
}

/* No more track on the channel (song 0); a music sound playing on it is stopped. */
void stop_music_channel(struct channel *channel)
{
	channel->song = 0;
	if (channel->sound < FIRST_SONG)
		return;
	stop_channel(channel);
}

/* The channel's instrument, to its voice: none before its track sets one */
static void load_instrument(struct channel *channel)
{
	if (channel->pcm_patch != NULL)
		pcm_load_patch(channel->pcm_patch, channel);
	else if (channel->fm_patch != NULL)
		load_patch(channel->fm_patch, channel);
}

/* Adds to the channel's time; whether it passed 0 */
static bool add_time(struct channel *channel, uint16_t time)
{
	channel->time += time;
	return channel->time < time;
}

/* Where a track goes on, as its next two bytes say: a position in its song */
static const uint8_t *next_track_place(struct channel *channel)
{
	uint8_t low = next_track_byte(channel);
	uint8_t high = next_track_byte(channel);

	return songs[channel->song - FIRST_SONG].data + ((high << 8) | low);
}

/* The channel's music, on one pass in 8 (by its number): the tempo added to time, and at its carry the
   track's next steps up to one that takes time: a note (its length, then music_play_note), a rest, an
   octave, or a sound E0-FF. */
void music_tick(struct channel *channel)
{
	if (channel->song == 0)
		return;
	if ((channel->voice & 7) != (driver.pass_count & 7))
		return;
	if (!add_time(channel, channel->tempo))
		return;
	for (;;)
	{
		uint8_t byte = next_track_byte(channel);

		if (byte < 0x10 && byte != 0)
		{
			channel->octave = byte * 12;
			continue;
		}
		if (byte < 0xE0)
		{
			bool due = add_note_length(byte, channel);

			if (byte & 0xF)
			{
				music_play_note(byte, channel);
				return;
			}
			if (due)
				continue;
			channel->gate_time = 1;
			if (channel->sound >= FIRST_SONG)
				key_off(channel);
			return;
		}
		switch (byte)
		{
		case TRACK_SET_DRUM_KIT:
			channel->drum_kit = next_track_byte(channel);
			if (channel->drum_kit == 0)
				break;
			if (channel->voice >= PCM_0)
				channel->drum_routines = pcm_drum_kits[channel->drum_kit - 1];
			else
				channel->drum_routines = fm_drum_kits[channel->drum_kit - 1];
			break;
		case TRACK_SET_TEMPO:
			channel->tempo = next_track_byte(channel);
			break;
		case TRACK_SET_INSTRUMENT:
			byte = next_track_byte(channel);
			if (channel->voice >= PCM_0)
			{
				channel->transposition = music_pcm_transpositions[byte] / 2;
				channel->pcm_patch = &music_pcm_instruments[byte];
			}
			else
				channel->fm_patch = &music_fm_instruments[byte];
			if (channel->sound < FIRST_SONG)
				break;
			load_instrument(channel);
			set_pan(channel, channel->music_pan);
			break;
		case TRACK_SET_ATTENUATION:
			channel->music_attenuation = next_track_byte(channel);
			if (channel->sound >= FIRST_SONG)
				set_music_attenuation(channel, channel->music_attenuation);
			break;
		case TRACK_SET_GATE:
			channel->gate = next_track_byte(channel);
			break;
		case TRACK_HELD_NOTE:
		{
			uint8_t note = next_track_byte(channel);

			add_note_length(note, channel);
			for (;;)
			{
				byte = next_track_byte(channel);
				if ((byte & 0xF0) == 0xF0)
					break;
				add_note_length(byte, channel);
				if ((byte & 0xF) == 0xF)
					break;
				add_note_length(byte << 4, channel);
			}
			music_play_note(note, channel);
			return;
		}
		case TRACK_SET_DETUNE:
			channel->detune = next_track_byte(channel);
			break;
		case TRACK_SET_PITCH_ENVELOPE:
			channel->envelope_period = next_track_byte(channel);
			channel->envelope_count_1 = next_track_byte(channel);
			channel->envelope_step_1 = next_track_byte(channel);
			channel->envelope_count_2 = next_track_byte(channel);
			channel->envelope_step_2 = next_track_byte(channel);
			channel->envelope_count_3 = next_track_byte(channel);
			channel->envelope_step_3 = next_track_byte(channel);
			channel->envelope_count_4 = next_track_byte(channel);
			channel->envelope_step_4 = next_track_byte(channel);
			break;
		case TRACK_SET_LFO:
			set_lfo_frequency(next_track_byte(channel));
			set_lfo_pm_depth(next_track_byte(channel));
			set_lfo_am_depth(next_track_byte(channel));
			set_lfo_waveform(next_track_byte(channel));
			break;
		case TRACK_SET_LFO_RAMP:
			channel->lfo_ramp = next_track_byte(channel);
			break;
		case TRACK_SET_PAN:
			channel->music_pan = next_track_byte(channel);
			if (channel->sound >= FIRST_SONG)
				set_pan(channel, channel->music_pan);
			break;
		case TRACK_JUMP:
			channel->track = next_track_place(channel);
			break;
		case TRACK_JUMP_COUNTED:
		{
			channel->jump_count++;
			byte = next_track_byte(channel);
			const uint8_t *part = next_track_place(channel);
			if (byte == channel->jump_count)
			{
				channel->jump_count = 0;
				channel->track = part;
			}
			break;
		}
		case TRACK_LOOP_START:
			channel->loop_count = next_track_byte(channel);
			channel->loop_start = channel->track;
			break;
		case TRACK_LOOP_END:
			channel->loop_count--;
			if (channel->loop_count != 0)
				channel->track = channel->loop_start;
			break;
		case TRACK_LOOP_2_START:
			channel->loop_2_count = next_track_byte(channel);
			channel->loop_2_start = channel->track;
			break;
		case TRACK_LOOP_2_END:
			channel->loop_2_count--;
			if (channel->loop_2_count != 0)
				channel->track = channel->loop_2_start;
			break;
		case TRACK_CALL_PART:
			channel->part_count = next_track_byte(channel);
			channel->part_return = channel->track;
			channel->track = next_track_place(channel);
			break;
		case TRACK_PART_RETURN:
		{
			channel->track = channel->part_return;
			const uint8_t *part = next_track_place(channel);
			channel->part_count--;
			if (channel->part_count != 0)
				channel->track = part;
			break;
		}
		case TRACK_SET_PRIORITY:
			channel->music_priority = next_track_byte(channel);
			if (channel->sound >= FIRST_SONG)
				channel->priority = channel->music_priority;
			break;
		case TRACK_END:
			channel->song = 0;
			if (channel->sound < FIRST_SONG)
				return;
			channel->sound = 0;
			channel->priority = 0;
			return;
		}
	}
}

/* The pitch of a note of the octave the channel is in. The synthesizer's notes past the last of fm_pitches have those of
   pcm_pitches: half of the songs play some.
   None has a note out of the two tables, whose pitch would be 0 */
static uint16_t pitch_of(uint8_t note, const struct channel *channel)
{
	int number = ((note + channel->octave) & 0x7F) + channel->transposition;

	if (channel->voice < PCM_0)
		number -= FM_LOWEST_NOTE;
	if (number < 0 || number > 0xFF)
		return 0;
	if (channel->voice >= PCM_0)
		return pcm_pitches[number];
	return number < FM_PITCHES ? fm_pitches[number] : pcm_pitches[number - FM_PITCHES];
}

/* Sounds the track's note, unless a sound of a higher priority has the channel: the instrument, volume
   and pan when the music did not have it, the gate, the note's pitch (pitch_of) and the detune; unless
   the note before was legato, key off and on again, with the vibrato's rise and the pitch envelope from
   their start; the channel's sound and priority the music's and music_pitch_envelope_1 its handler; with
   a drum kit, the kit's routine for the note as the handler. */
void music_play_note(uint8_t note, struct channel *channel)
{
	if (channel->music_priority < channel->priority)
		return;
	if (channel->drum_kit != 0)
	{
		channel->gate_time = 1;
		set_channel_handler(channel->drum_routines[note & 0xF], channel);
		key_off(channel);
		set_music_attenuation(channel, channel->music_attenuation);
		set_channel_pm_sensitivity(channel, 0);
		set_channel_am_sensitivity(channel, 0);
		channel->sound = channel->song;
		channel->priority = channel->music_priority;
		return;
	}
	if (channel->sound < FIRST_SONG)
	{
		load_instrument(channel);
		set_music_attenuation(channel, channel->music_attenuation);
		set_pan(channel, channel->music_pan);
	}
	bool tied = channel->gate_time == 0;
	set_note_gate(channel);
	channel->note_pitch = pitch_of(note & 0xF, channel) + channel->detune;
	set_pitch(channel->note_pitch, channel);
	if (!tied)
	{
		key_off(channel);
		channel->lfo_ramp_timer = channel->lfo_ramp;
		channel->lfo_ramp_step = 0;
		set_channel_pm_sensitivity(channel, 0);
		set_channel_am_sensitivity(channel, 0);
		key_on(channel);
		channel->envelope_timer = channel->envelope_period;
		channel->envelope_count = channel->envelope_count_1;
	}
	channel->sound = channel->song;
	channel->priority = channel->music_priority;
	set_channel_handler(music_pitch_envelope_1, channel);
}

/* A pass of a part of a note's pitch envelope, which moves the pitch by a step every envelope_period passes; whether it was
   the part's last */
static bool envelope_part_ends(struct channel *channel, int8_t step)
{
	if (channel->envelope_timer == 0)
		return false;
	channel->envelope_timer--;
	if (channel->envelope_timer != 0)
		return false;
	channel->envelope_timer = channel->envelope_period;
	channel->note_pitch += step;
	set_pitch(channel->note_pitch, channel);
	channel->envelope_count--;
	return channel->envelope_count == 0;
}

/* A music note's handler while the first part of its pitch envelope runs: music_note_tick, then every
   envelope_period passes envelope_step_1 added to note_pitch, envelope_count_1 times; then the second
   part. */
void music_pitch_envelope_1(struct channel *channel)
{
	music_note_tick(channel);
	if (!envelope_part_ends(channel, channel->envelope_step_1))
		return;
	channel->envelope_count = channel->envelope_count_2;
	set_channel_handler(music_pitch_envelope_2, channel);
}

/* The second part: envelope_step_2, envelope_count_2 times; then the third. */
void music_pitch_envelope_2(struct channel *channel)
{
	music_note_tick(channel);
	if (!envelope_part_ends(channel, channel->envelope_step_2))
		return;
	channel->envelope_count = channel->envelope_count_3;
	set_channel_handler(music_pitch_envelope_3, channel);
}

/* The third part: envelope_step_3, envelope_count_3 times; then the fourth. */
void music_pitch_envelope_3(struct channel *channel)
{
	music_note_tick(channel);
	if (!envelope_part_ends(channel, channel->envelope_step_3))
		return;
	channel->envelope_count = channel->envelope_count_4;
	set_channel_handler(music_pitch_envelope_4, channel);
}

/* The fourth part: envelope_step_4, envelope_count_4 times; then music_note_tick alone. */
void music_pitch_envelope_4(struct channel *channel)
{
	music_note_tick(channel);
	if (envelope_part_ends(channel, channel->envelope_step_4))
		set_channel_handler(music_note_tick, channel);
}

/* A music note's handler: the vibrato's rise (every lfo_ramp passes the channel's sensitivities a step
   up, to 7); on the channel's own pass in 16 the fade's volume when a fade runs, and key off once the
   time left is no more than gate_time. */
void music_note_tick(struct channel *channel)
{
	if (channel->lfo_ramp_timer != 0)
	{
		channel->lfo_ramp_timer--;
		if (channel->lfo_ramp_timer == 0)
		{
			channel->lfo_ramp_step++;
			set_channel_pm_sensitivity(channel, channel->lfo_ramp_step);
			set_channel_am_sensitivity(channel, channel->lfo_ramp_step >> 1);
			if (channel->lfo_ramp_step != 7)
				channel->lfo_ramp_timer = channel->lfo_ramp;
		}
	}
	if ((driver.pass_count & 0xF) != channel->voice)
		return;
	if (driver.fade)
		update_music_attenuation(channel);
	if (channel->time + channel->gate_time > 0xFFFF)
		key_off(channel);
}

/* Adds a step's length (note_lengths, by its high nibble: negative, so it counts time down) to time;
   hands back the carry, set when the step ends before the time counted so far. */
bool add_note_length(uint8_t step, struct channel *channel)
{
	return add_time(channel, note_lengths[step >> 4]);
}

/* The note's gate_time: gate 256ths of what is left of time, at least 1; 0 when gate is 0 (the next note
   legato). */
void set_note_gate(struct channel *channel)
{
	uint16_t left = -channel->time;

	channel->gate_time = 0;
	if (channel->gate == 0)
		return;
	for (uint8_t bit = 0x80; bit != 0; bit >>= 1)
	{
		left >>= 1;
		if (channel->gate & bit)
			channel->gate_time += left;
	}
	if (channel->gate_time == 0)
		channel->gate_time = 1;
}

/* set_music_attenuation with the channel's music_attenuation. */
void update_music_attenuation(struct channel *channel)
{
	set_music_attenuation(channel, channel->music_attenuation);
}

/* The music's attenuation on the channel: the one given plus fade_attenuation (at most 127), then
   set_attenuation. */
void set_music_attenuation(struct channel *channel, uint8_t music_attenuation)
{
	uint8_t attenuation = driver.fade_attenuation + music_attenuation;

	set_attenuation(channel, attenuation > 0x7F ? 0x7F : attenuation);
}

/* The track's next byte; track moves on. */
uint8_t next_track_byte(struct channel *channel)
{
	return *channel->track++;
}

/* A drum routine's end: channel_idle the channel's handler, the note left to ring. */
void drum_done(struct channel *channel)
{
	set_channel_handler(channel_idle, channel);
}
