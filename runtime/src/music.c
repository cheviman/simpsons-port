/**
 *    Name:        music.c
 *    Description: the songs' Standard MIDI Files as the game's sound plays them (music.h)
 *    Version:     0.3.0
 *    Created:     06-11-2026
 *    Modified:    01-01-2027
 *    Author:      Sebastian Toyos
 *
 *    license:BSD-3-Clause
 *    The format is tools/sound_music.py's, whose docstring says it whole:
 *      - music.txt lists the files, a song each: the file's name without .mid, and the song's numbers ('#': a comment);
 *      - a file is a Standard MIDI File; the tracks with an 'L' event (FF 7F LEN 7D 'L' NAME) are the song's 12 channels,
 *        the synthesizer's 8 and then the sampler's 4; the file's other events (names, programs, pans, pitch bends,
 *        tempos) are for players;
 *      - a channel's events at a tick are where it is ('L': the name of that point of the song, which its start has and
 *        every point that a command goes on at) and its commands ('C': the command's bytes, where it goes on last, by its
 *        name) and then a step: a note (Note On; its Note Off where the gate ends it), a rest ('R'), a held note ('H': its
 *        lengths, and its Note On), or 'Z', where the file stops showing it; a step lasts to the channel's next one;
 *      - the file has the song as it is played, a part of it each time it comes: a part is the same every time, and is once
 *        in the song that the game plays. A note's byte is its length's code (note_lengths) and the pitch its key gives
 *        from the octave (and the instrument's transposition).
 */
#include "music.h"

#include <stdarg.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define TICKS_A_QUARTER 24      /* the files' division: a driver's tick is a file's tick at it */
#define UNIT            32      /* the accumulator's units a tick */
#define FM_CHANNELS     8
#define TAG             0x7D    /* the non-commercial manufacturer id of the songs' meta events */
#define DRUM_BASE       34      /* a drum routine N's key */
#define HELD            0xE5    /* the command before a note or a rest that lasts more than one's length */
#define SYNTHESIZER_KITS 2      /* the drum kits the program has for each chip's voices */
#define SAMPLED_KITS    11
#define SYNTHESIZER_PATCHES 54u /* music_fm_instruments */
#define NAME_SIZE       128
#define WHERE_SIZE      256
#define NO_TICK         (-1)

static char g_problem[512];

static int fail(const char *format, ...)
{
	va_list arguments;

	va_start(arguments, format);
	vsnprintf(g_problem, sizeof(g_problem), format, arguments);
	va_end(arguments);
	return 0;
}

static void *grow(void *list, size_t *capacity, size_t needed, size_t unit)
{
	if (needed <= *capacity)
		return list;
	*capacity = needed * 2 + 16;
	return realloc(list, *capacity * unit);
}

/* Python's //: the quotient rounded down */
static int64_t floor_div(int64_t value, int64_t by)
{
	const int64_t quotient = value / by;

	return (value % by != 0 && (value < 0) != (by < 0)) ? quotient - 1 : quotient;
}

/* ---- the driver ---- */

/* a command's bytes (an octave's and a step's 1): 0 for the ones that jump to 0000 (E8-EC, F8-FD) and E5 */
static uint32_t command_length(uint8_t command)
{
	if (command < 0xE0)
		return 1;
	switch (command)
	{
	case 0xE0: case 0xE1: case 0xE2: case 0xE3: case 0xE4: case 0xE6: case 0xEE: case 0xEF: case 0xF2: case 0xF4:
	case 0xFE:
		return 2;
	case 0xE7:
		return 10;
	case 0xED:
		return 5;
	case 0xF0:
		return 3;
	case 0xF1: case 0xF6:
		return 4;
	case 0xF3: case 0xF5: case 0xF7: case 0xFF:
		return 1;
	default:
		return 0;
	}
}

/* where in a command it says what it goes on at (always its last two bytes: a position in the song), 0 when it does not */
static uint32_t position_at(uint8_t command)
{
	switch (command)
	{
	case 0xF0: return 1;
	case 0xF1: case 0xF6: return 2;
	default: return 0;
	}
}

/* A point of a song while it is put together: a part of it, and how far in the part */
typedef struct
{
	size_t part;
	uint32_t at;
} point;

/* A channel as it reads its track */
typedef struct
{
	int number, pcm;
	point place;
	uint8_t octave, mode, gate, instrument, tempo, jump_count, loop_count, loop_2_count, repeat_count;
	int32_t transposition;      /* a sampled instrument's, in bytes of the pitches' table */
	point loop_start, loop_2_start, repeat_return, repeat_part;
} channel;

/* What a track has done before a command, that the command may need */
enum { SAMPLED = 1, LOOP_BEGUN = 2, LOOP_2_BEGUN = 4, PART_BEGUN = 8, STATES = 16 };

static uint32_t begun_by(uint8_t code)
{
	return code == 0xF2 ? LOOP_BEGUN : code == 0xF4 ? LOOP_2_BEGUN : code == 0xF6 ? PART_BEGUN : 0u;
}

/* What is wrong with a command where a track comes to it, by its first argument and the track's state: NULL if nothing is */
static const char *wrong_with(uint8_t code, uint8_t argument, uint32_t state, const music_tables *tables)
{
	switch (code)
	{
	case 0xE0:
		return argument > (state & SAMPLED ? SAMPLED_KITS : SYNTHESIZER_KITS) ? "that voice has no such drum kit" : NULL;
	case 0xE2:
		return argument >= (state & SAMPLED ? tables->transposition_count : SYNTHESIZER_PATCHES)
			? "that voice has no such instrument" : NULL;
	case 0xF3:
		return state & LOOP_BEGUN ? NULL : "the end of a loop that did not begin";
	case 0xF5:
		return state & LOOP_2_BEGUN ? NULL : "the end of a loop that did not begin";
	case 0xF7:
		return state & PART_BEGUN ? NULL : "the end of a part nothing went to";
	default:
		return NULL;
	}
}

static point further(point from, uint32_t bytes)
{
	return (point){ from.part, from.at + bytes };
}

/* The command 'data' at the channel's place ('target' the part it goes on at): what it does to the channel, and the place
   the channel goes on at; false when its track ends */
static bool execute(channel *ch, const uint8_t *data, uint32_t size, size_t target, const music_tables *tables)
{
	const point at = ch->place;
	const uint8_t command = data[0], argument = size > 1 ? data[1] : 0;

	ch->place = further(at, size);
	switch (command)
	{
	case 0xE0:
		ch->mode = argument;
		break;
	case 0xE2:
		ch->instrument = argument;
		if (ch->pcm)
			ch->transposition = argument < tables->transposition_count ? tables->transpositions[argument] : 0;
		break;
	case 0xE4:
		ch->gate = argument;
		break;
	case 0xF0:
		ch->place = (point){ target, 0 };
		break;
	case 0xF1:
		ch->jump_count++;
		if (ch->jump_count == argument)
		{
			ch->jump_count = 0;
			ch->place = (point){ target, 0 };
		}
		break;
	case 0xF2:
		ch->loop_count = argument;
		ch->loop_start = ch->place;
		break;
	case 0xF3:
		if (--ch->loop_count != 0)
			ch->place = ch->loop_start;
		break;
	case 0xF4:
		ch->loop_2_count = argument;
		ch->loop_2_start = ch->place;
		break;
	case 0xF5:
		if (--ch->loop_2_count != 0)
			ch->place = ch->loop_2_start;
		break;
	case 0xF6:
		ch->repeat_count = argument;
		ch->repeat_return = ch->place;
		ch->repeat_part = (point){ target, 0 };
		ch->place = ch->repeat_part;
		break;
	case 0xF7:
		ch->place = --ch->repeat_count == 0 ? ch->repeat_return : ch->repeat_part;
		break;
	case 0xFF:
		return false;
	default:
		if (command < 0x10)
			ch->octave = command;
		break;
	}
	return true;
}

/* The key of the note whose pitch nibble is 'nibble': a drum's DRUM_BASE + N, else 11 + the note's place in the pitches'
   table (half its bytes, which a byte counts, with a sampled instrument's transposition); -1 when none has it */
static int key_of(const channel *ch, int nibble)
{
	int64_t offset, key;

	if (ch->mode)
		return nibble > 0 && nibble <= 15 ? DRUM_BASE + nibble : -1;
	offset = ((2 * nibble + ((24 * ch->octave) & 0xFF)) & 0xFF) + (ch->pcm ? ch->transposition : 0);
	key = 11 + floor_div(offset, 2);
	return key >= 0 && key <= 127 ? (int)key : -1;
}

/* the pitch nibble that gives 'key' (the first); -1 when none does */
static int nibble_of(const channel *ch, int key)
{
	for (int nibble = 0; nibble < 16; nibble++)
		if (key_of(ch, nibble) == key)
			return nibble;
	return -1;
}

/* The units of a note's 'length' its gate takes off its end, bit by bit (1 at least; 0 for gate 0) */
static uint32_t gate_units(uint32_t length, uint8_t gate)
{
	uint32_t found = 0, part = length & 0xFFFF;

	if (!gate)
		return 0;
	for (int bit = 7; bit >= 0; bit--)
	{
		part >>= 1;
		if (gate >> bit & 1)
			found += part;
	}
	found &= 0xFFFF;
	return found ? found : 1;
}

/* The ticks after a note of 'units' starts where the driver keys it off */
static int64_t released(const channel *ch, int64_t units)
{
	int64_t ticks;

	if (ch->mode || !ch->gate)
		return floor_div(units, UNIT);
	ticks = floor_div(units - (int64_t)gate_units((uint32_t)units, ch->gate) + UNIT / 2, UNIT);
	return ticks > 1 ? ticks : 1;
}

/* the length's code of a note or a rest of 'units' (the first); -1 if none has it */
static int code_of(int64_t units, const music_tables *tables)
{
	for (size_t code = 0; code < tables->length_count; code++)
		if (tables->lengths[code] == units)
			return (int)code;
	return -1;
}

/* The bytes of a held note after E5, from 'data': b1, then up to the first byte with a nibble F */
static uint32_t held_length(const uint8_t *data, uint32_t size)
{
	uint32_t at = 1;

	while (at < size && data[at] >> 4 != 0x0F && (data[at] & 0x0F) != 0x0F)
		at++;
	return at + 1 < size ? at + 1 : size;
}

/* The units of a held note's bytes (after E5); -1 when a code is none of note_lengths' */
static int64_t held_units(const uint8_t *data, uint32_t size, const music_tables *tables)
{
	int codes[64];
	int count = 0;
	int64_t total = 0;

	codes[count++] = data[0] >> 4;
	for (uint32_t at = 1; at < size && count + 2 <= 64; at++)
	{
		if (data[at] >> 4 == 0x0F)
			break;
		codes[count++] = data[at] >> 4;
		if ((data[at] & 0x0F) == 0x0F)
			break;
		codes[count++] = data[at] & 0x0F;
	}
	for (int index = 0; index < count; index++)
	{
		if ((size_t)codes[index] >= tables->length_count)
			return -1;
		total += tables->lengths[codes[index]];
	}
	return total;
}

/* ---- the files ---- */

enum { EVENT_ON, EVENT_OFF, EVENT_META };

typedef struct
{
	int64_t tick;
	size_t order;               /* its place in the track */
	uint8_t kind, type, key;    /* type: a meta event's */
	const uint8_t *data;
	uint32_t size;
} event;

typedef struct
{
	event *list;
	size_t count, capacity;
} events;

static int add_event(events *track, int64_t tick, uint8_t kind, uint8_t type, uint8_t key, const uint8_t *data,
	uint32_t size)
{
	event *added;

	track->list = grow(track->list, &track->capacity, track->count + 1, sizeof(event));
	if (!track->list)
		return fail("no memory for a MIDI file's events");
	added = &track->list[track->count];
	added->order = track->count++;
	added->tick = tick;
	added->kind = kind;
	added->type = type;
	added->key = key;
	added->data = data;
	added->size = size;
	return 1;
}

/* a variable-length quantity (4 bytes at most) */
static int read_number(const uint8_t *body, size_t size, size_t *place, uint32_t *value, const char *where,
	size_t track)
{
	*value = 0;
	for (int bytes = 0; bytes < 4; bytes++)
	{
		if (*place >= size)
			return fail("%s: track %zu ends inside an event", where, track);
		*value = *value << 7 | (body[*place] & 0x7Fu);
		if (!(body[(*place)++] & 0x80))
			return 1;
	}
	return fail("%s: track %zu: a variable-length quantity of more than 4 bytes", where, track);
}

/* A Standard MIDI File's tracks: Note Ons, Note Offs and meta events (the rest left out) */
static int parse(const uint8_t *data, size_t size, const char *where, uint32_t *division, events **tracks,
	size_t *track_count)
{
	size_t at, capacity = 0;

	*tracks = NULL;
	*track_count = 0;
	if (size < 14 || memcmp(data, "MThd", 4))
		return fail("%s is no Standard MIDI File", where);
	*division = (uint32_t)data[12] << 8 | data[13];
	if ((*division & 0x8000) || !*division)
		return fail("%s: its time is no ticks a quarter note", where);
	at = 8 + ((size_t)data[4] << 24 | (size_t)data[5] << 16 | (size_t)data[6] << 8 | data[7]);
	while (at + 8 <= size)
	{
		const uint8_t *chunk = data + at;
		size_t length = (size_t)chunk[4] << 24 | (size_t)chunk[5] << 16 | (size_t)chunk[6] << 8 | chunk[7];
		const uint8_t *body = chunk + 8;
		size_t place = 0;
		int64_t tick = 0;
		int status = -1;
		events *track;

		if (length > size - at - 8)
			length = size - at - 8;
		at += 8 + length;
		if (memcmp(chunk, "MTrk", 4))
			continue;
		*tracks = grow(*tracks, &capacity, *track_count + 1, sizeof(events));
		if (!*tracks)
			return fail("no memory for a MIDI file's tracks");
		track = &(*tracks)[(*track_count)++];
		memset(track, 0, sizeof(*track));
		while (place < length)
		{
			uint32_t delta, count;
			uint8_t byte;

			if (!read_number(body, length, &place, &delta, where, *track_count))
				return 0;
			tick += delta;
			if (place >= length)
				return fail("%s: track %zu ends inside an event", where, *track_count);
			byte = body[place];
			if (byte == 0xFF)
			{
				uint8_t type;

				if (place + 1 >= length)
					return fail("%s: track %zu ends inside an event", where, *track_count);
				type = body[place + 1];
				place += 2;
				if (!read_number(body, length, &place, &count, where, *track_count))
					return 0;
				if (type == 0x2F)
					break;
				if (count > length - place)
					count = (uint32_t)(length - place);
				if (!add_event(track, tick, EVENT_META, type, 0, body + place, count))
					return 0;
				place += count;
				continue;
			}
			if (byte == 0xF0 || byte == 0xF7)
			{
				place++;
				if (!read_number(body, length, &place, &count, where, *track_count))
					return 0;
				place += count;
				continue;
			}
			if (byte & 0x80)
			{
				if (byte > 0xF0)
					return fail("%s: track %zu, tick %lld: a status byte %02X", where, *track_count, (long long)tick,
						byte);
				status = byte;
				place++;
			}
			else if (status < 0)
				return fail("%s: track %zu, tick %lld: data with no status before it", where, *track_count,
					(long long)tick);
			count = (status & 0xE0) == 0xC0 ? 1 : 2;
			if (place + count > length)
				return fail("%s: track %zu ends inside an event", where, *track_count);
			if ((status & 0xF0) == 0x90 && body[place + 1])
			{
				if (!add_event(track, tick, EVENT_ON, 0, body[place], NULL, 0))
					return 0;
			}
			else if ((status & 0xF0) == 0x80 || (status & 0xF0) == 0x90)
			{
				if (!add_event(track, tick, EVENT_OFF, 0, body[place], NULL, 0))
					return 0;
			}
			place += count;
		}
	}
	return 1;
}

/* ---- a song's channels ---- */

enum { STEP_NONE, STEP_NOTE, STEP_REST, STEP_HELD, STEP_CUT };

typedef struct
{
	int64_t tick;
	size_t first, count;        /* its commands in the track's */
	int step, key;              /* key -1: none (yet) */
	const uint8_t *held;
	uint32_t held_size;
	int64_t released;           /* its Note Off's tick, NO_TICK */
} step_read;

/* A command, or the name of the point the channel is at */
typedef struct
{
	const uint8_t *data;
	uint32_t size;
	bool is_name;
} command;

typedef struct
{
	char where[WHERE_SIZE];
	command *commands;
	size_t command_count, command_capacity;
	step_read *reads;
	size_t read_count, read_capacity;
} driver_track;

typedef struct
{
	driver_track *tracks;
	size_t track_count, track_capacity;
} song;

static void free_song(song *each)
{
	for (size_t index = 0; index < each->track_count; index++)
	{
		free(each->tracks[index].commands);
		free(each->tracks[index].reads);
	}
	free(each->tracks);
	memset(each, 0, sizeof(*each));
}

/* the events of a track by tick, the Note Offs first, then in the track's order */
static int by_tick(const void *first, const void *second)
{
	const event *a = first, *b = second;
	const int a_off = a->kind == EVENT_OFF, b_off = b->kind == EVENT_OFF;

	if (a->tick != b->tick)
		return a->tick < b->tick ? -1 : 1;
	if (a_off != b_off)
		return a_off ? -1 : 1;
	return a->order < b->order ? -1 : a->order > b->order;
}

static void text_of(const uint8_t *data, uint32_t size, char *text, size_t capacity)
{
	const size_t length = size < capacity - 1 ? size : capacity - 1;

	memcpy(text, data, length);
	text[length] = 0;
}

/* A track's events into a song's channel, when it has an 'L' */
static int read_track(song *into, events *track, const char *file, size_t index)
{
	driver_track found;
	size_t open = 0;            /* the read whose note is on, 1 on (0: none) */
	int open_key = -1, ended = 0;

	memset(&found, 0, sizeof(found));
	snprintf(found.where, sizeof(found.where), "%s, track %zu", file, index + 1);
	qsort(track->list, track->count, sizeof(event), by_tick);
	for (size_t ordered = 0; ordered < track->count; ordered++)
	{
		const event *each = &track->list[ordered];
		const uint8_t *data = NULL;
		uint32_t size = 0;
		char tag = 0;
		step_read *read;

		if (each->kind == EVENT_OFF)
		{
			if (open && open_key == each->key)
			{
				found.reads[open - 1].released = each->tick;
				open = 0;
			}
			continue;
		}
		if (each->kind == EVENT_META)
		{
			if (each->type != 0x7F || each->size < 2 || each->data[0] != TAG)
				continue;
			tag = (char)each->data[1];
			data = each->data + 2;
			size = each->size - 2;
			if (tag != 'L' && tag != 'C' && tag != 'R' && tag != 'H' && tag != 'Z')
				continue;
		}
		if (!found.command_count && tag != 'L')
		{
			if (each->kind == EVENT_ON)     /* (a track of notes only, which is no channel's) */
				break;
			fail("%s, tick %lld: the channel's events come before the name of its start ('L')", found.where,
				(long long)each->tick);
			goto failed;
		}
		if (ended)
		{
			fail("%s, tick %lld: an event after the channel's end", found.where, (long long)each->tick);
			goto failed;
		}
		if (!found.read_count || found.reads[found.read_count - 1].tick != each->tick)
		{
			if (found.read_count && found.reads[found.read_count - 1].step == STEP_NONE)
			{
				fail("%s, tick %lld: commands with no step after them", found.where,
					(long long)found.reads[found.read_count - 1].tick);
				goto failed;
			}
			found.reads = grow(found.reads, &found.read_capacity, found.read_count + 1, sizeof(step_read));
			if (!found.reads)
			{
				fail("no memory for the music");
				goto failed;
			}
			read = &found.reads[found.read_count++];
			memset(read, 0, sizeof(*read));
			read->tick = each->tick;
			read->first = found.command_count;
			read->key = -1;
			read->released = NO_TICK;
		}
		read = &found.reads[found.read_count - 1];
		if (each->kind == EVENT_ON)
		{
			if (read->step != STEP_NONE && !(read->step == STEP_HELD && read->key < 0))
			{
				fail("%s, tick %lld: a second step at a tick", found.where, (long long)each->tick);
				goto failed;
			}
			if (open)
			{
				fail("%s, tick %lld: a note starts before the one at tick %lld ends", found.where,
					(long long)each->tick, (long long)found.reads[open - 1].tick);
				goto failed;
			}
			if (read->step == STEP_NONE)
				read->step = STEP_NOTE;
			read->key = each->key;
			open = found.read_count;
			open_key = each->key;
			continue;
		}
		if (read->step != STEP_NONE)
		{
			fail("%s, tick %lld: an event after the tick's step", found.where, (long long)each->tick);
			goto failed;
		}
		if (tag == 'C' || tag == 'L')
		{
			if (!size || (tag == 'L' && size >= NAME_SIZE))
			{
				fail("%s, tick %lld: a command with no bytes, or a name with none or too many", found.where, (long long)each->tick);
				goto failed;
			}
			found.commands = grow(found.commands, &found.command_capacity, found.command_count + 1, sizeof(command));
			if (!found.commands)
			{
				fail("no memory for the music");
				goto failed;
			}
			found.commands[found.command_count].data = data;
			found.commands[found.command_count].size = size;
			found.commands[found.command_count++].is_name = tag == 'L';
			read->count++;
			ended = tag == 'C' && data[0] == 0xFF;
		}
		else if (tag == 'R')
			read->step = STEP_REST;
		else if (tag == 'H')
		{
			read->step = STEP_HELD;
			read->held = data;
			read->held_size = size;
		}
		else
		{
			read->step = STEP_CUT;
			ended = 1;
		}
	}
	if (!found.command_count)
	{
		free(found.commands);
		free(found.reads);
		return 1;
	}
	if (found.read_count && found.reads[found.read_count - 1].step == STEP_NONE && !ended)
	{
		fail("%s, tick %lld: commands with no step after them", found.where,
			(long long)found.reads[found.read_count - 1].tick);
		goto failed;
	}
	into->tracks = grow(into->tracks, &into->track_capacity, into->track_count + 1, sizeof(driver_track));
	if (!into->tracks)
	{
		fail("no memory for the music");
		goto failed;
	}
	into->tracks[into->track_count++] = found;
	return 1;
failed:
	free(found.commands);
	free(found.reads);
	return 0;
}

/* ---- a song's parts ---- */

#define NO_PART SIZE_MAX

/* What is in the song from a named point up to the next, or up to what does not go on */
typedef struct
{
	char name[NAME_SIZE];
	uint8_t *data;
	uint32_t size;
	size_t capacity;
	size_t next;                /* the part that comes right after it, NO_PART */
	bool follows, ends;         /* it comes right after another; its last command goes on somewhere else, or ends */
	uint32_t position;          /* where it is in the song, once it has them all */
} part;

/* A command that goes on at a part: where the command says so */
typedef struct
{
	point from;
	size_t to;
} going_on;

typedef struct
{
	const music_tables *tables;
	part *parts;
	size_t count, capacity;
	going_on *links;
	size_t link_count, link_capacity;
} song_parts;

static void free_parts(song_parts *parts)
{
	for (size_t index = 0; index < parts->count; index++)
		free(parts->parts[index].data);
	free(parts->parts);
	free(parts->links);
}

/* The part of a name, a new one if there is none yet: NO_PART, no memory */
static size_t part_named(song_parts *parts, const char *name)
{
	for (size_t index = 0; index < parts->count; index++)
		if (!strcmp(parts->parts[index].name, name))
			return index;
	parts->parts = grow(parts->parts, &parts->capacity, parts->count + 1, sizeof(part));
	if (!parts->parts)
	{
		parts->count = 0;
		fail("no memory for the music");
		return NO_PART;
	}
	memset(&parts->parts[parts->count], 0, sizeof(part));
	snprintf(parts->parts[parts->count].name, NAME_SIZE, "%s", name);
	parts->parts[parts->count].next = NO_PART;
	return parts->count++;
}

/* The channel is where a part starts: it came there from a command that goes on at it, or from the part right before it */
static int enter(song_parts *parts, channel *ch, size_t to, bool first, const char *where)
{
	part *from, *into = &parts->parts[to];

	if (!first && !(ch->place.part == to && ch->place.at == 0))
	{
		from = &parts->parts[ch->place.part];
		if (ch->place.at != from->size || (from->next != to && (from->next != NO_PART || into->follows)))
			return fail("%s: %s does not come after %s", where, into->name, from->name);
		from->next = to;
		into->follows = true;
	}
	ch->place = (point){ to, 0 };
	return 1;
}

/* Bytes at a place: new ones, or the same that were there */
static int put(song_parts *parts, point at, const uint8_t *data, uint32_t size, bool ends, const char *where)
{
	part *into = &parts->parts[at.part];

	for (uint32_t offset = 0; offset < size; offset++)
	{
		const uint32_t place = at.at + offset;

		if (place < into->size)
		{
			if (into->data[place] != data[offset])
				return fail("%s: %s is not the same as when it was played before", where, into->name);
			continue;
		}
		if (into->next != NO_PART || into->ends)
			return fail("%s: %s goes on past its end", where, into->name);
		into->data = grow(into->data, &into->capacity, (size_t)place + 1u, 1);
		if (!into->data)
			return fail("no memory for the music");
		into->data[into->size++] = data[offset];
	}
	if (ends && at.at + size == into->size)
		into->ends = true;
	return 1;
}

/* A command at 'from' says that it goes on at a part */
static int goes_on(song_parts *parts, point from, size_t to, const char *where)
{
	for (size_t index = 0; index < parts->link_count; index++)
		if (parts->links[index].from.part == from.part && parts->links[index].from.at == from.at)
			return parts->links[index].to == to ? 1 : fail("%s: %s is not the same as when it was played before", where,
				parts->parts[from.part].name);
	parts->links = grow(parts->links, &parts->link_capacity, parts->link_count + 1, sizeof(going_on));
	if (!parts->links)
		return fail("no memory for the music");
	parts->links[parts->link_count++] = (going_on){ from, to };
	return 1;
}

/* The parts one after another, each where the one before it goes on to it, as the song's bytes */
static int join_parts(song_parts *parts, music_song *song, const size_t starts[SONG_TRACKS], const char *file)
{
	size_t placed = 0, size = 0;

	for (size_t first = 0; first < parts->count; first++)
		if (!parts->parts[first].follows)
			for (size_t each = first; each != NO_PART; each = parts->parts[each].next, placed++)
			{
				if (parts->parts[each].next == NO_PART && !parts->parts[each].ends)
					return fail("%s: %s has no end", file, parts->parts[each].name);
				parts->parts[each].position = (uint32_t)size;
				size += parts->parts[each].size;
			}
	if (placed != parts->count)
		return fail("%s: parts of it come after themselves", file);
	if (size > 0xFFFFu)
		return fail("%s: a song longer than its positions can say", file);
	if (!(song->data = malloc(size + 1u)))
		return fail("no memory for the music");
	song->size = (uint32_t)size;
	song->data[size] = 0xFF;            /* (a track that came to the song's end would end) */
	for (size_t index = 0; index < parts->count; index++)
		if (parts->parts[index].size)
			memcpy(song->data + parts->parts[index].position, parts->parts[index].data, parts->parts[index].size);
	for (size_t index = 0; index < parts->link_count; index++)
	{
		const going_on *link = &parts->links[index];
		const uint32_t at = parts->parts[link->from.part].position + link->from.at, to = parts->parts[link->to].position;

		song->data[at] = (uint8_t)to;
		song->data[at + 1] = (uint8_t)(to >> 8);
	}
	for (size_t index = 0; index < SONG_TRACKS; index++)
		song->tracks[index] = (uint16_t)parts->parts[starts[index]].position;
	return 1;
}

/* A step's bytes at the channel's place: a note's or a rest's byte, or a held note's */
static int put_step(song_parts *into, channel *ch, const step_read *read, int64_t following, const char *here)
{
	const music_tables *tables = into->tables;
	const int64_t units = (following - read->tick) * UNIT;
	uint8_t data[64];
	uint32_t size;

	if (read->step == STEP_HELD)
	{
		int64_t held;
		int nibble;

		if (!read->held_size || held_length(read->held, read->held_size) != read->held_size
			|| read->held_size + 1 > sizeof(data))
			return fail("%s: the held note's bytes ('H') do not end at their first nibble F", here);
		held = held_units(read->held, read->held_size, tables);
		if (held < 0)
			return fail("%s: the held note's bytes ('H') have a length's code note_lengths has not", here);
		if (held != units)
			return fail("%s: the held note lasts %lld units; its lengths ('H') add up to %lld", here,
				(long long)units, (long long)held);
		if (read->key < 0)
			return fail("%s: the held note ('H') has no Note On", here);
		nibble = nibble_of(ch, read->key);
		if (nibble < 0)
			return fail("%s: no pitch gives the key %d from the channel's octave", here, read->key);
		data[0] = 0xE5;
		data[1] = (uint8_t)((read->held[0] & 0xF0) | nibble);
		memcpy(data + 2, read->held + 1, read->held_size - 1);
		size = read->held_size + 1;
	}
	else
	{
		const int code = code_of(units, tables);
		int nibble = 0;

		if (code < 0)
			return fail("%s: no note or rest lasts %lld units (note_lengths)", here, (long long)units);
		if (read->step == STEP_NOTE)
		{
			nibble = nibble_of(ch, read->key);
			if (nibble <= 0)
				return fail("%s: no pitch gives the key %d from the channel's octave", here, read->key);
		}
		data[0] = (uint8_t)(code << 4 | nibble);
		size = 1;
	}
	if (read->step != STEP_REST)
	{
		const int64_t expected = read->tick + released(ch, units);

		if (read->released == NO_TICK)
			return fail("%s: the note has no Note Off", here);
		if (read->released != expected)
			return fail("%s: the note ends at tick %lld; the driver keys it off at %lld", here,
				(long long)read->released, (long long)expected);
	}
	if (!put(into, ch->place, data, size, false, here))
		return 0;
	ch->place.at += size;
	return 1;
}

/* A command at the channel's place: false, what is wrong with it; 'ended': it is the track's last */
static int put_command(song_parts *into, channel *ch, const command *item, uint32_t *state, int *ended, const char *here)
{
	const uint8_t code = item->data[0];
	const uint32_t says = position_at(code);
	const char *wrong;
	uint8_t bytes[16] = { 0 };
	uint32_t length = item->size;
	size_t target = NO_PART;

	if ((code >= 0x10 && code < 0xE0) || code == HELD || !code || !command_length(code))
		return fail("%s: %02X is no command ('C')", here, code);
	if (says)
	{
		char name[NAME_SIZE];

		if (item->size <= says || item->size - says >= NAME_SIZE)
			return fail("%s: the command %02X has no name of where it goes on", here, code);
		text_of(item->data + says, item->size - says, name, sizeof(name));
		if ((target = part_named(into, name)) == NO_PART || !goes_on(into, further(ch->place, says), target, here))
			return 0;
		memcpy(bytes, item->data, says);
		length = says + 2;
	}
	else if (length <= sizeof(bytes))
		memcpy(bytes, item->data, length);
	if (length != command_length(code))
		return fail("%s: the command %02X has %u bytes, not its %u", here, code, (unsigned)length, (unsigned)command_length(code));
	if ((wrong = wrong_with(code, bytes[1], *state, into->tables)) != NULL)
		return fail("%s: %02X: %s", here, code, wrong);
	*state |= begun_by(code);
	if (code == 0xE1)
		ch->tempo = bytes[1];
	if (!put(into, ch->place, bytes, length, code == 0xF0 || code == 0xF7 || code == 0xFF, here))
		return 0;
	*ended = !execute(ch, bytes, length, target, into->tables);
	return 1;
}

/* A channel that its own tempo, 0, stops here for good: where nothing of the song comes after, its part ends */
static int stop_at(song_parts *parts, point at)
{
	static const uint8_t END = 0xFF;
	const part *from = &parts->parts[at.part];

	return at.at < from->size || from->next != NO_PART || from->ends ? 1 : put(parts, at, &END, 1, true, "");
}

/* A channel's reads, one after the other, into the song's parts; 'start' takes the one it starts at */
static int put_track(song_parts *into, const driver_track *track, int number, size_t *start)
{
	uint32_t state = number >= FM_CHANNELS ? SAMPLED : 0u;
	channel ch;

	memset(&ch, 0, sizeof(ch));
	ch.number = number;
	ch.pcm = number >= FM_CHANNELS;
	ch.tempo = 1;
	*start = NO_PART;
	for (size_t index = 0; index < track->read_count; index++)
	{
		const step_read *read = &track->reads[index];
		char here[WHERE_SIZE + 32];
		int ended = 0;

		snprintf(here, sizeof(here), "%s, tick %lld", track->where, (long long)read->tick);
		for (size_t each = 0; each < read->count && !ended; each++)
		{
			const command *item = &track->commands[read->first + each];

			if (item->is_name)
			{
				char name[NAME_SIZE];
				size_t to;

				text_of(item->data, item->size, name, sizeof(name));
				if ((to = part_named(into, name)) == NO_PART || !enter(into, &ch, to, *start == NO_PART, here))
					return 0;
				if (*start == NO_PART)
					*start = to;
			}
			else if (!put_command(into, &ch, item, &state, &ended, here))
				return 0;
		}
		if (read->step == STEP_CUT && !ch.tempo && !stop_at(into, ch.place))
			return 0;
		if (ended || read->step == STEP_NONE || read->step == STEP_CUT)
			continue;
		if (index + 1 >= track->read_count)
			return fail("%s: no step after it says how long it is", here);
		if (!put_step(into, &ch, read, track->reads[index + 1].tick, here))
			return 0;
	}
	return 1;
}

/* A file's song */
static int rebuild(music_song *into, const music_tables *tables, const uint8_t *data, size_t size, const char *file)
{
	song_parts parts = { .tables = tables };
	uint32_t division;
	events *tracks = NULL;
	size_t track_count = 0, starts[SONG_TRACKS];
	song found;
	int ok = 0;

	memset(&found, 0, sizeof(found));
	if (!parse(data, size, file, &division, &tracks, &track_count))
		goto done;
	for (size_t index = 0; index < track_count; index++)
		if (!read_track(&found, &tracks[index], file, index))
			goto done;
	if (found.track_count != SONG_TRACKS)
	{
		fail("%s: %zu tracks with the name of a start ('L'); a song has %d", file, found.track_count, SONG_TRACKS);
		goto done;
	}
	/* the song's own ticks */
	for (size_t index = 0; index < found.track_count; index++)
	{
		driver_track *track = &found.tracks[index];

		for (size_t read = 0; read < track->read_count; read++)
		{
			int64_t *ticks[2] = { &track->reads[read].tick, &track->reads[read].released };

			for (int slot = 0; slot < 2; slot++)
			{
				if (*ticks[slot] == NO_TICK)
					continue;
				if (*ticks[slot] * TICKS_A_QUARTER % division)
				{
					fail("%s: the tick %lld is no whole tick of the song's", track->where, (long long)*ticks[slot]);
					goto done;
				}
				*ticks[slot] = *ticks[slot] * TICKS_A_QUARTER / division;
			}
		}
	}
	for (size_t index = 0; index < SONG_TRACKS; index++)
		if (!put_track(&parts, &found.tracks[index], (int)index, &starts[index]))
			goto done;
	ok = join_parts(&parts, into, starts, file);
done:
	free_parts(&parts);
	free_song(&found);
	for (size_t index = 0; index < track_count; index++)
		free(tracks[index].list);
	free(tracks);
	return ok;
}

/* ---- the songs ---- */

static uint8_t *read_whole(const char *path, size_t *size)
{
	FILE *file = fopen(path, "rb");
	uint8_t *data;
	long length;

	if (!file)
		return NULL;
	fseek(file, 0, SEEK_END);
	length = ftell(file);
	fseek(file, 0, SEEK_SET);
	data = malloc(length > 0 ? (size_t)length + 1 : 1u);
	if (data && length > 0 && fread(data, 1, (size_t)length, file) != (size_t)length)
	{
		free(data);
		data = NULL;
	}
	fclose(file);
	if (data)
		data[length > 0 ? length : 0] = 0;
	*size = length > 0 ? (size_t)length : 0;
	return data;
}

void music_forget(music_songs *songs)
{
	for (size_t index = 0; index < songs->count; index++)
		free(songs->song[index].data);
	free(songs->song);
	memset(songs, 0, sizeof(*songs));
}

/* What a command's bytes are to the program, when each is read; 0 where nothing reads it */
enum { READ_AS_IS = 1, READ_AS_LOW, READ_AS_HIGH };

/* Notes what the command's bytes are, from 'at' to 'next', with the position it goes on at from 'position' on (0: none):
   whether none of them is something else to another command */
static int same_reading(uint8_t *read_as, uint32_t at, uint32_t next, uint32_t position)
{
	for (uint32_t byte = at; byte < next; byte++)
	{
		const uint8_t what = !position || byte < at + position ? READ_AS_IS : byte == at + position ? READ_AS_LOW : READ_AS_HIGH;

		if (read_as[byte] && read_as[byte] != what)
			return 0;
		read_as[byte] = what;
	}
	return 1;
}

/* Whether a held note's bytes, 'size' of them, have their end */
static int held_ends(const uint8_t *data, uint32_t size)
{
	return size > 1 && (data[size - 1] >> 4 == 0x0F || (data[size - 1] & 0x0F) == 0x0F);
}

/* Every command that the song's tracks can come to, by both ways where there are two and with what was done before it: the
   sound program takes the song as it is */
static int check_song(const music_song *song, const music_tables *tables, const char *file)
{
	const uint8_t *data = song->data;
	const uint32_t size = song->size;
	uint16_t *seen = calloc(size + 1u, sizeof(uint16_t));       /* by command: a bit for each state it was come to in */
	uint8_t *read_as = calloc(size + 1u, 1);
	uint32_t *waiting = malloc((size * STATES + SONG_TRACKS) * sizeof(uint32_t));   /* a position, and the state above it */
	size_t count = SONG_TRACKS;
	int ok = seen && read_as && waiting ? 1 : fail("no memory for the music");

	for (size_t index = 0; ok && index < SONG_TRACKS; index++)
		waiting[index] = song->tracks[index] | (index < FM_CHANNELS ? 0u : (uint32_t)SAMPLED << 16);
	while (ok && count)
	{
		uint32_t at = waiting[--count] & 0xFFFFu, state = waiting[count] >> 16;

		while (ok && at < size && !(seen[at] >> state & 1u))
		{
			const uint8_t code = data[at];
			const uint32_t position = position_at(code);
			const uint32_t length = code == HELD ? 1 + held_length(data + at + 1, size - at - 1) : command_length(code);
			const uint32_t next = at + length;
			const char *wrong;

			if (next > size || (code == HELD && !held_ends(data + at + 1, length - 1)))
				wrong = "the song ends before it does";
			else if (!same_reading(read_as, at, next, position))
				wrong = "its bytes are another command's";
			else
				wrong = wrong_with(code, length > 1 ? data[at + 1] : 0, state, tables);
			if (wrong)
			{
				ok = fail("%s: %02X at %X of the song: %s", file, code, (unsigned)at, wrong);
				break;
			}
			seen[at] |= (uint16_t)(1u << state);
			state |= begun_by(code);
			if (position)
				waiting[count++] = data[at + position] | (uint32_t)data[at + position + 1] << 8 | state << 16;
			at = code == 0xF0 || code == 0xF7 || code == 0xFF || next == at ? size : next;
		}
	}
	free(seen);
	free(read_as);
	free(waiting);
	return ok;
}

#define FIXED_BYTES 0x8000u
#define SEEN_BYTES  0xC000u     /* what the sound program sees of its ROM: that, and a bank */

const char *music_from_program(const uint8_t *fixed, const uint8_t *bank, const uint16_t starts[SONG_TRACKS], const music_tables *tables,
	music_song *song)
{
	uint8_t *view = malloc(SEEN_BYTES), *seen = calloc(SEEN_BYTES, 1);     /* 'seen': 1 a command starts there, 2 it says where it goes on */
	uint32_t *waiting = malloc((SEEN_BYTES + SONG_TRACKS) * sizeof(uint32_t));
	uint32_t first = SEEN_BYTES, stop = 0;
	size_t count = SONG_TRACKS;
	int ok = view && seen && waiting ? 1 : fail("no memory for the music");

	g_problem[0] = ok ? 0 : g_problem[0];
	for (size_t track = 0; ok && track < SONG_TRACKS; track++)
		waiting[track] = starts[track];
	if (ok)
	{
		memcpy(view, fixed, FIXED_BYTES);
		memcpy(view + FIXED_BYTES, bank, SEEN_BYTES - FIXED_BYTES);
	}
	while (ok && count)
		for (uint32_t at = waiting[--count]; ok && at < SEEN_BYTES && !seen[at];)
		{
			const uint8_t code = view[at];
			const uint32_t position = position_at(code);
			const uint32_t length = code == HELD ? 1 + held_length(view + at + 1, SEEN_BYTES - at - 1) : command_length(code);

			if (!length || at + length > SEEN_BYTES)
			{
				ok = fail("the song has no command %02X", code);
				break;
			}
			seen[at] = position ? 2 : 1;
			first = at < first ? at : first;
			stop = at + length > stop ? at + length : stop;
			if (position)
				waiting[count++] = view[at + position] | (uint32_t)view[at + position + 1] << 8;
			at = code == 0xF0 || code == 0xF7 || code == 0xFF ? SEEN_BYTES : at + length;
		}
	if (ok && !(song->data = malloc(stop - first + 1u)))
		ok = fail("no memory for the music");
	if (ok)
	{
		song->size = stop - first;
		memcpy(song->data, view + first, song->size);
		song->data[song->size] = 0xFF;      /* (a track that came to the song's end would end) */
		for (uint32_t at = first; at < stop; at++)
			if (seen[at] == 2)
			{
				uint8_t *position = song->data + at - first + position_at(view[at]);
				const uint32_t to = (position[0] | (uint32_t)position[1] << 8) - first;

				position[0] = (uint8_t)to;
				position[1] = (uint8_t)(to >> 8);
			}
		for (size_t track = 0; track < SONG_TRACKS; track++)
			song->tracks[track] = (uint16_t)(starts[track] - first);
		ok = check_song(song, tables, "a song");
	}
	free(view);
	free(seen);
	free(waiting);
	return ok ? NULL : g_problem;
}

/* A line of music.txt: a file's name and its songs' numbers, in hex ('#': a comment); false when it is wrong. No name: a line
   with nothing */
static int read_line(char *line, char name[NAME_SIZE], music_song *song)
{
	char *word;

	name[0] = 0;
	line[strcspn(line, "#\r")] = 0;
	while (*(line += strspn(line, " \t")))
	{
		const size_t length = strcspn(line, " \t");
		char *next = line + length, *end;

		word = line;
		line = *next ? next + 1 : next;
		*next = 0;
		if (!name[0])
		{
			if (length >= NAME_SIZE - 4)
				return fail("music.txt: a name too long");
			memcpy(name, word, length + 1);
			continue;
		}
		if (song->number_count == MUSIC_NUMBERS)
			return fail("music.txt: %s has more than %d numbers", name, MUSIC_NUMBERS);
		song->numbers[song->number_count++] = (uint8_t)strtoul(word, &end, 16);
		if (*end || length > 2)
			return fail("music.txt: %s, %s is no song's number", name, word);
	}
	return 1;
}

const char *music_read(const char *folder, const music_tables *tables, music_songs *songs)
{
	char path[1024], *listing, *at;
	size_t size, capacity = 0;
	int ok = 1;

	g_problem[0] = 0;
	memset(songs, 0, sizeof(*songs));
	snprintf(path, sizeof(path), "%s/music.txt", folder);
	if (!(listing = (char *)read_whole(path, &size)))
		return "there is no music.txt";
	at = listing;
	while (*at && ok)
	{
		char *line = at, *end = strchr(at, '\n'), file[NAME_SIZE];
		music_song song;
		uint8_t *data;

		at = end ? end + 1 : at + strlen(at);
		if (end)
			*end = 0;
		memset(&song, 0, sizeof(song));
		if (!(ok = read_line(line, file, &song)) || !file[0])
			continue;
		strcat(file, ".mid");
		snprintf(path, sizeof(path), "%s/%s", folder, file);
		if (!(data = read_whole(path, &size)))
		{
			ok = fail("music.txt names %s, which is not there", file);
			break;
		}
		songs->song = grow(songs->song, &capacity, songs->count + 1, sizeof(song));
		if (!songs->song)
		{
			songs->count = 0;
			ok = fail("no memory for the music");
		}
		else
		{
			ok = rebuild(&song, tables, data, size, file);
			songs->song[songs->count++] = song;
			ok = ok && check_song(&song, tables, file);
		}
		free(data);
	}
	free(listing);
	if (!ok)
		music_forget(songs);
	return ok ? NULL : g_problem;
}
