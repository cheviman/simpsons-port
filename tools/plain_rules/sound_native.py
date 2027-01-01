# license:BSD-3-Clause
# copyright-holders:Sebastian Toyos
"""
Name:        sound_native.py
Description: The Simpsons' sound program as C has it: what tools/core/z80/native.py is told of it
Version:     0.2.0
Created:     31-12-2026
Modified:    31-12-2026
Author:      Sebastian Toyos

What each table is, z80/native.py says. What the variables and the fields are, sound_symbols.txt says with the code it was
read from.
"""
import re

STATE = "driver"
INCLUDES = ("<string.h>",)
NUMBERS = {
    "FIRST_SONG": ("0x80u", "the songs' numbers start here"),
    "SONGS": ("48u", "... and are this many"),
    "FM_LOWEST_NOTE": ("13", "the note fm_pitches begins at"),
    "FM_PITCHES": ("71", "... and how many it has"),
}
NUMBERED = "what a byte of a track from E0 on asks for"
TYPES = {"byte_pointer": "uint8_t", "command_held": "bool"}
HANDLER = ("channel_handler", "what moves a channel's sound on, once a pass: each says which is the next")
POINTERS = {
    "handler": "channel_handler",
    "drum_routines": "const channel_handler *",
    "fm_patch": "const struct fm_patch *",
    "pcm_patch": "const struct pcm_patch *",
    "next_pitch": "const uint16_t *",
    "notes": "const uint16_t *",
    "loop_start": "const uint8_t *",
    "loop_2_start": "const uint8_t *",
    "part_return": "const uint8_t *",
    "track": "const uint8_t *",
}

CHANNEL = "channel"
CHANNELS = "the channels: the synthesizer's 8 and the sampler's 4"
FIELDS = [
    ("an effect's or a drum's own, while it plays: each uses the ones it needs, and says how in its functions", """
        count timer passes rounds pitch pitch_fraction pitch_step random_index effect_attenuation noise_frequency pan position
        next_pitch notes"""),
    ("the music's: the track, and what its commands have set", """
        song music_priority drum_kit tempo gate octave detune music_attenuation music_pan fm_patch pcm_patch lfo_ramp
        envelope_count_1 envelope_step_1 envelope_count_2 envelope_step_2 envelope_count_3 envelope_step_3 envelope_count_4
        envelope_step_4 envelope_period transposition drum_routines"""),
    ("where the track is", """
        envelope_timer envelope_count note_pitch lfo_ramp_timer lfo_ramp_step jump_count loop_count loop_start loop_2_count
        loop_2_start part_count part_return time gate_time track"""),
    ("what plays", """
        chip_channel sound priority handler attenuation"""),
    ("the synthesizer's: what its voice was given", """
        connection m1_total_level c1_total_level m2_total_level c2_total_level m1_release c1_release m2_release c2_release
        lfo_sensitivity"""),
    ("the sampler's", """
        level decay_step decay key_mask key_bit kadpcm_mask kadpcm_bit"""),
]

TEXTS = {
    # (whether the timer ran out: nobody asks it of the second step)
    "fm_effect_01_retrigger": [("timer_ran_out = fm_effect_01_move_pitch(0xFF30u", "fm_effect_01_move_pitch(0xFF30u")],
    "fm_effect_01_pitch": [("timer_ran_out = fm_effect_01_move_pitch(0xD0u", "fm_effect_01_move_pitch(0xD0u")],
    # (the self test as it was, which the game does not build, tries the board's own RAM)
    "sound_reset": [("address = held_command_ADDRESS;", "address = Z80_RAM;", 2)],
    # (a byte nothing reads)
    "start_music_track": [("\tCHANNEL(channel)->spare = 0u;\n", ""),
                          ("\tCHANNEL(channel)->patch = 0u;\n",
                           "\tCHANNEL(channel)->fm_patch = NULL;\n\tCHANNEL(channel)->pcm_patch = NULL;\n")],
    # (what it calls does nothing)
    "set_channel_handler": [("\tchannel_idle();\n", "")],
    # a pitch with its 256ths, 24 bits the original adds in two halves
    "fm_effect_13_slide": [(re.compile(r"\tfraction_word = .*?\tpitch = [^\n]*\n", re.S), """\
	CHANNEL(channel)->fm_effect_13.pitch += (CHANNEL(channel)->fm_effect_13.pitch_fraction + 0x1E0u) >> 8;
	CHANNEL(channel)->fm_effect_13.pitch_fraction += 0x1E0u;
	pitch = CHANNEL(channel)->fm_effect_13.pitch;
""")],
    "fm_effect_14_slide": [(re.compile(r"\tpitch = [^\n]*\n\tpitch \+= 0xC0u;\n.*?\tpitch = [^\n]*\n", re.S), """\
	CHANNEL(channel)->fm_effect_14.pitch += (CHANNEL(channel)->fm_effect_14.pitch_fraction + 0xC0u) >> 8;
	CHANNEL(channel)->fm_effect_14.pitch_fraction += 0xC0u;
	pitch = CHANNEL(channel)->fm_effect_14.pitch;
""")],
    "fm_effect_21_end": [("""\
	AT8(CHANNEL(channel)->fm_effect_21.passes, 1) = passes_high;
	AS8(CHANNEL(channel)->fm_effect_21.passes) = passes_low;
""", "\tCHANNEL(channel)->fm_effect_21.passes = ((uint32_t)passes_high << 8) | passes_low;\n")],
    # a word one function sets for the next to read as something else
    "fm_effect_15_note": [("->fm_effect_15.passes = 0x300u;", "->pitch = 0x300u;")],
    "fm_effect_1f": [("->fm_effect_1f.passes_low", "->timer")],
    "fm_effect_1f_retrigger": [("->fm_effect_1f.passes_low", "->timer", 2)],
    **{f"{effect}_delay": [(f"CHANNEL(channel)->{effect}.passes = 0x100u;",
                            f"CHANNEL(channel)->{effect}.effect_attenuation = 0u;\n\tCHANNEL(channel)->timer = 1u;")]
       for effect in ("pcm_effect_7a", "pcm_effect_7c", "pcm_effect_7e")},
}

RECORDS = {
    "fm_patch": {
        "connection": "uint8_t", "m1_detune_multiple": "uint8_t", "m1_total_level": "uint8_t", "m1_attack": "uint8_t",
        "m1_decay_1": "uint8_t", "m1_decay_2": "uint8_t", "m1_release": "uint8_t", "c1_detune_multiple": "uint8_t",
        "c1_total_level": "uint8_t", "c1_attack": "uint8_t", "c1_decay_1": "uint8_t", "c1_decay_2": "uint8_t",
        "c1_release": "uint8_t", "m2_detune_multiple": "uint8_t", "m2_total_level": "uint8_t", "m2_attack": "uint8_t",
        "m2_decay_1": "uint8_t", "m2_decay_2": "uint8_t", "m2_release": "uint8_t", "c2_detune_multiple": "uint8_t",
        "c2_total_level": "uint8_t", "c2_attack": "uint8_t", "c2_decay_1": "uint8_t", "c2_decay_2": "uint8_t",
        "c2_release": "uint8_t",
    },
    "pcm_patch": {
        "sample": "uint8_t", "level": "uint8_t", "decay_step": "uint8_t",
    },
    "sample": {
        "pitch": "uint16_t", "kadpcm": "bool", "levels": "const int8_t *", "count": "uint32_t",
    },
    "effect_level": {
        "pan": "uint8_t", "attenuation": "uint8_t",
    },
    "song": {
        "data": "const uint8_t *", "tracks": "uint16_t [CHANNELS]",
    },
}

DATA = {
    "effect_priorities": "uint8_t", "effect_priorities_2": "uint8_t", "effect_priorities_40": "uint8_t",
    "unused_effect_priorities": "uint8_t", "effect_levels": "struct effect_level", "fm_effect_08_pitches": "uint16_t",
    "pcm_effect_40_notes": "uint16_t", "pcm_effect_41_notes": "uint16_t", "pcm_effect_42_notes": "uint16_t",
    "random_numbers": "uint8_t", "program_bytes": "uint8_t", "carrier_masks": "uint8_t", "note_codes": "uint8_t",
    "fm_pitches": "uint16_t", "pcm_pitches": "uint16_t", "note_lengths": "uint16_t", "music_fm_instruments": "struct fm_patch",
    "music_pcm_instruments": "struct pcm_patch", "music_pcm_transpositions": "int16_t",
}
MADE = {
    "samples": "struct sample", "songs": "struct song",
}
OF_RECORD = {
    "fm_patch": "the instruments of the synthesizer's effects and drums",
    "pcm_patch": "the instruments of the sampler's effects and drums",
}
LOADS = {"fm_patch": "load_patch", "pcm_patch": "pcm_load_patch"}

ROUTINES = {
    "effect_handlers": (0x1016, None, 56),
    "effect_handlers_2": (0x2E01, None, 60),
    "effect_handlers_40": (0x35F0, None, 64),
    "unused_effect_handlers": (0x2774, None, 4),
    "fm_drum_kits": (0x496C, 2, 16),
    "pcm_drum_kits": (0x4E6E, 11, 16),
}

FIELD = r"CHANNEL\(\w+\)->(?:\w+\.)?\w+"
EVERYWHERE = [
    # a number that happens to be the place of something
    (r"\bfm_effect_0e_patch_ADDRESS \+ 0x14u", "0x1400u"),
    (r"\bfm_effect_12_patch_ADDRESS \+ 0x9u", "0x1600u"),
    (r"\bSOUND_BANK_FE00\b", "0xFE00u"),
    # a step down
    (r"(_(?:move_pitch|transpose)\()0x(F[0-9A-F]{3})u", lambda found: f"{found[1]}-0x{0x10000 - int(found[2], 16):X}"),
    (r"\((CHANNEL\(channel\)->fm_effect_11\.passes)_low >> 1\) & 1u", r"\1 & 2u"),
    (r"\.passes_low & 1u", ".passes & 1u"),
    (r" - 1u - 1u;", " - 2u;"),
    # a word counted down by halves, and a count that is over when its two halves are 0
    (rf"\t(\w+)_left = ({FIELD}) - 1u;\n\t(\w+)_high = \(uint8_t\)\(\1_left >> 8\);\n\t(\w+)_low = \(uint8_t\)\1_left;\n"
     r"\t\2 = \(\(uint32_t\)\3_high << 8\) \| \4_low;\n(\t[^\n]*)\((?:\3_high \| \4_low|\4_low \| \3_high)\)", r"\t\2--;\n\5\2"),
    (rf"\t(\w+) = ({FIELD}) - 1u;\n\t\2 = \1;\n\tif \(\(uint8_t\)\(\1 \| \(\1 >> 8\)\)", r"\t\2--;\n\tif (\2"),
    # a count's last turn
    (rf"(\t+)(\w+) = ({FIELD});\n\1\3 = \2 - 1u;\n\1if \(\2 (!=|==) 1u\)", r"\1\3--;\n\1if (\3 \4 0u)"),
    # which voices are which
    (r"(CHANNEL\(channel\)->chip_channel) (>=|<) 8u", r"\1 \2 PCM_0"),
    (r"(CHANNEL\(channel\)->chip_channel) (!=|==) 7u", r"\1 \2 FM_7"),
    # a bit, by itself
    (rf"\(\(({FIELD}) >> (\d)\) & 1u\)", lambda found: f"({found[1]} & 0x{1 << int(found[2]):X}u)"),
    # a trill's half that is played as it is
    (r"\tif \(([^\n]*) == 0u\)\n\t\{\n(\t\tset_pitch\(pitch, channel\);)\n\t\treturn;\n\t\}\n\t(pitch \+= \w+;)\n\tset_pitch",
     r"\tif (\1 != 0u)\n\t\t\3\n\tset_pitch"),
    # the sounds from 80 on are the songs
    (r"((?:CHANNEL\(\w+\)|\w+)->sound) >> 7 == 0u?\b", r"\1 < FIRST_SONG"),
    (r"((?:CHANNEL\(\w+\)|\w+)->sound) >> 7 != 0u?\b", r"\1 >= FIRST_SONG"),
    # the last statement of a function needs no return
    (r"\n\t\{\n(\t\t[^\n]*;\n)\t\treturn;\n\t\}\n\}", r"\n\1}"),
    # what is added to a field, by way of a variable
    (rf"\t(\w+) = ({FIELD}) ([-+]) (\w+|{FIELD});\n(\t+)\2 = \1;", r"\t\2 \3= \4;\n\5\1 = \2;"),
    # ... which nothing reads from there on
    (rf"\t(\w+) = {FIELD};\n(?![\s\S]*(?<!->)(?<!\.)\b\1\b)", ""),
    # a count of a byte whose last turn is kept
    (rf"\t(\w+)_left = ({FIELD}) - 1u;\n(\t+)(\w+) = \1_left == 0u;\n\t+\2 = \1_left;", r"\t\2--;\n\3\4 = \2 == 0u;"),
]

# where the original keeps a field that a function writes by another name: what the comparison needs
PLACES = {
    ("fm_effect_15_note", "pitch"): 0x00,
    ("fm_effect_1f", "timer"): 0x00,
    ("fm_effect_1f_retrigger", "timer"): 0x00,
    ("sound_command", "position"): 0x00,
}

NOTHING = ("music_tick", "stop_all_channels", "sound_main", "check_rom", "sound_reset")
IDLE = "channel_idle"
GONE = ("start_music_channel",)
TAKES = {
    "stop_music": ("uint16_t *p_last_channel, uint8_t *p_cleared", "void"),
    "channel_idle": ("void", "struct channel *channel"),
    "set_channel_handler": ("uint16_t handler, uint16_t channel", "channel_handler handler, uint16_t channel"),
    "load_patch": ("uint16_t patch, uint16_t channel", "const struct fm_patch *patch, uint16_t channel"),
    "pcm_load_patch": ("uint16_t patch, uint16_t channel", "const struct pcm_patch *patch, uint16_t channel"),
    "start_music_track": ("uint16_t track, uint16_t channel, uint8_t song", "const uint8_t *track, uint16_t channel, uint8_t song"),
    "pcm_jingle_start": ("uint16_t notes, uint16_t channel", "const uint16_t *notes, uint16_t channel"),
    # (a step of the pitch's, up or down)
    **{name: ("uint16_t step, uint16_t channel", "int16_t step, uint16_t channel") for name in (
        *(f"fm_effect_{each}_move_pitch" for each in ("01", "03", "0c", "0e", "11", "16", "1b", "1c", "1d", "20", "29", "2a")),
        *(f"fm_effect_{each}_transpose" for each in ("2c", "2d", "2e")))},
}

# (written again whole: a voice looked for among a chip's, or something done to each of them, is written out in the original
# for every one; and what comes after a command or a fade, for every way there)
BODIES = {
    "sound_command": (0xC74CF0DD, """
	uint16_t request = driver.held_command;
	uint8_t argument = 0, command = 0, priority = 0;
	struct channel *channel = NULL;

	if (request == 0)
		request = sound_request();
	argument = (uint8_t)(request >> 8);
	command = (uint8_t)request;
	switch (command)
	{
	case 0xF0:
		sound_answer(((uint32_t)argument << 8) | 0x30);
		break;
	case 0xF1:
		sound_answer(((uint32_t)argument << 8) | self_test_failures);
		break;
	case 0xF2:
		sound_answer(((uint32_t)argument << 8) | (program_rom_sum & 0xFF));
		break;
	case 0xF3:
		sound_answer(((uint32_t)argument << 8) | (program_rom_sum >> 8));
		break;
	case 0xF4:
		sound_answer(((uint32_t)argument << 8) | (sample_rom_1_sum & 0xFF));
		break;
	case 0xF5:
		sound_answer(((uint32_t)argument << 8) | (sample_rom_1_sum >> 8));
		break;
	case 0xF6:
		sound_answer(((uint32_t)argument << 8) | (sample_rom_2_sum & 0xFF));
		break;
	case 0xF7:
		sound_answer(((uint32_t)argument << 8) | (sample_rom_2_sum >> 8));
		break;
	case 0xFE:
		check_samples();
		return;
	case 0xFF:
		sound_reset();
		return;
	}
	if ((self_test_failures & 1) != 0)
	{
		self_test_failed();
		return;
	}
	if (command >= 0xF0)
	{
		if (command == 0xF8)
			driver.command_f8_count++;
		if (command == 0xFD)
		{
			driver.fade = 1;
			driver.fade_period = 0x20;
			driver.fade_timer = 0x20;
		}
		return;
	}
	if (command == 0x3F)
	{
		if (argument >= 0x3C)
			return;
		channel = channel_playing(argument, PCM_0, PCM_3);
		if (channel == NULL)
			channel = channel_to_take(PCM_0, PCM_3);
		priority = effect_priorities_2[argument];
		if (priority < channel->priority)
			return;
		channel->sound = argument;
		channel->priority = priority;
		channel->handler = effect_handlers_2[argument];
		key_off(channel);
		set_attenuation(channel, 0);
		return;
	}
	if (command != 0x7F)
	{
		for (int number = 0; number <= argument; number++)
			start_sound((uint8_t)(command + number));
		return;
	}
	channel = channel_playing(command, PCM_0, PCM_3);
	if (channel != NULL)
	{
		channel->position = sound_request_argument();
		return;
	}
	if (sound_request_argument() == 0)
		return;
	channel = channel_to_take(PCM_0, PCM_3);
	priority = effect_priorities_40[command - 0x40];
	if (priority < channel->priority)
		return;
	channel->sound = command;
	channel->priority = priority;
	channel->handler = effect_handlers_40[command - 0x40];
	key_off(channel);
	set_attenuation(channel, 0);
	channel->position = sound_request_argument();
"""),
    "start_sound": (0x3B443A36, """
	uint8_t priority = 0;
	struct channel *channel = NULL;

	if (sound >= 0xC0)
	{
		for (int number = 0; number < CHANNELS; number++)
		{
			if (music_channel_song(&driver.channels[number]))
			{
				driver.fade_next_song = sound - 0x40;
				driver.fade = 1;
				driver.fade_period = 8;
				driver.fade_timer = 8;
				return;
			}
		}
		start_song(sound - 0x40);
		return;
	}
	if (sound >= 0x80)
	{
		start_song(sound);
		return;
	}
	if (sound >= 0x40)
	{
		channel = channel_playing(sound, PCM_0, PCM_3);
		if (channel == NULL)
		{
			channel = channel_to_take(PCM_0, PCM_3);
			priority = effect_priorities_40[sound - 0x40];
			if (priority < channel->priority)
				return;
			channel->sound = sound;
			channel->priority = priority;
		}
		channel->handler = effect_handlers_40[sound - 0x40];
		key_off(channel);
		set_attenuation(channel, 0);
		return;
	}
	if (sound >= 0x3C)
	{
		channel = &driver.channels[FM_7];
		priority = (uint8_t)(unused_effect_priorities[sound - 0x3C] << 1);
		if (priority < channel->priority)
			return;
		channel->sound = sound;
		channel->priority = priority;
		channel->handler = unused_effect_handlers[sound - 0x3C];
		channel->attenuation = 0;
		set_channel_am_sensitivity(channel, 0);
		set_channel_pm_sensitivity(channel, 0);
		key_off(channel);
		fast_release(channel);
		set_attenuation(channel, 0);
		return;
	}
	if (sound == 0)
	{
		stop_all_channels();
		return;
	}
	if (sound >= 0x39)
		return;
	channel = channel_playing(sound, FM_0, FM_7);
	if (channel == NULL)
	{
		channel = channel_to_take(FM_0, FM_7);
		priority = effect_priorities[sound - 1];
		if (priority < channel->priority)
			return;
		channel->sound = sound;
		channel->priority = priority;
	}
	channel->handler = effect_handlers[sound - 1];
	channel->attenuation = 0;
	set_channel_am_sensitivity(channel, 0);
	set_channel_pm_sensitivity(channel, 0);
	key_off(channel);
	fast_release(channel);
	noise_off(channel);
	set_attenuation(channel, 0);
"""),
    "stop_all_channels": (0x5D25C652, """
	for (int number = 0; number < CHANNELS; number++)
		stop_channel_unless_kept(&driver.channels[number]);
	stop_music();
"""),
    "stop_music": (0xE84647F6, """
	for (int number = 0; number < CHANNELS; number++)
		stop_music_channel(&driver.channels[number]);
	driver.fade = 0;
	driver.fade_attenuation = 0;
	driver.fade_timer = 0;
	driver.fade_next_song = 0;
	driver.fade_hold = 0;
"""),
    "start_song": (0x6DA328F2, """
	const struct song *tracks = NULL;

	if (song >= FIRST_SONG + SONGS)
		return;
	tracks = &songs[song - FIRST_SONG];
	for (int number = 0; number < CHANNELS; number++)
		start_music_track(tracks->data + tracks->tracks[number], &driver.channels[number], song);
	driver.fade = 0;
	driver.fade_attenuation = 0;
	driver.fade_timer = 0;
	driver.fade_next_song = 0;
	driver.fade_hold = 0;
"""),
    "sound_main": (0xC1B4E5B0, """
	memset(&driver, 0, sizeof(driver));
	sampler_reset();
	for (int number = 0; number < CHANNELS; number++)
		driver.channels[number].chip_channel = (uint8_t)number;
	for (int number = 0; number <= PCM_3 - PCM_0; number++)
	{
		struct channel *channel = &driver.channels[PCM_0 + number];

		channel->key_bit = (uint8_t)(1 << number);
		channel->key_mask = (uint8_t)~channel->key_bit;
		channel->kadpcm_bit = (uint8_t)(0x10 << number);
		channel->kadpcm_mask = (uint8_t)~channel->kadpcm_bit;
	}
	if ((self_test_failures & 1) != 0)
	{
		self_test_failed();
		return;
	}
	stop_all_channels();
"""),
    "sound_main_loop": (0x659901EF, """
	for (int number = FM_0; number <= FM_7; number++)
		run_channel(&driver.channels[number]);
	for (int number = PCM_0; number <= PCM_3; number++)
		run_pcm_channel(&driver.channels[number]);
	if (driver.fade == 1)
	{
		driver.fade_timer--;
		if (driver.fade_timer == 0)
		{
			driver.fade_timer = driver.fade_period;
			driver.fade_attenuation++;
			if (driver.fade_attenuation == 0x7F)
				stop_music();
			else if (driver.fade_attenuation == 0x30 && driver.fade_next_song != 0)
				start_song(driver.fade_next_song);
		}
	}
	else if (driver.fade != 0)
	{
		driver.fade_hold--;
		if (driver.fade_hold == 0)
			driver.fade = 0;
	}
	take_request();
	if (driver.command_held)
	{
		driver.command_held = false;
		sound_command();
	}
	driver.pass_count++;
"""),
    "run_channel": (0xB28861BE, """
	music_tick(channel);
	channel->handler(channel);
"""),
    "channel_idle": (0x00000000, """
	(void)channel;
"""),
    "load_patch": (0x3EBFD398, """
	key_off(channel);
	fast_release(channel);
	synth_instrument(channel->chip_channel, patch);
	channel->connection = patch->connection;
	channel->m1_total_level = patch->m1_total_level;
	channel->m1_release = patch->m1_release;
	channel->c1_total_level = patch->c1_total_level;
	channel->c1_release = patch->c1_release;
	channel->m2_total_level = patch->m2_total_level;
	channel->m2_release = patch->m2_release;
	channel->c2_total_level = patch->c2_total_level;
	channel->c2_release = patch->c2_release;
	update_volume(channel);
"""),
    "pcm_load_patch": (0xCFB21F66, """
	const struct sample *sample = &samples[patch->sample];

	driver.pcm_keys &= channel->key_mask;
	sample_stop(channel->chip_channel);
	sample_choose(channel->chip_channel, sample);
	driver.pcm_modes &= channel->kadpcm_mask;
	if (sample->kadpcm)
		driver.pcm_modes |= channel->kadpcm_bit;
	channel->level = patch->level;
	channel->decay_step = patch->decay_step;
	update_volume(channel);
"""),
    "next_pointer_byte": (0x36CD3F64, """
	uint8_t value = program_bytes[driver.byte_pointer];

	driver.byte_pointer++;
	return value;
"""),
    "fm_effect_08_retrigger": (0x798F6334, """
	uint16_t pitch = 0;

	channel->timer--;
	if (channel->timer != 0)
		return;
	key_off(channel);
	channel->timer = 0x18;
	pitch = *channel->next_pitch;
	channel->next_pitch++;
	if (pitch >= 0xFF00)
	{
		channel->timer = 0;
		set_channel_handler(fm_effect_08_hold, channel);
		return;
	}
	set_pitch(pitch, channel);
	key_on(channel);
"""),
    "pcm_jingle_next_note": (0x34FA1308, """
	uint16_t pitch = 0;

	if (pcm_jingle_count(channel) == 0)
		return;
	pitch = channel->notes[0];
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
"""),
    "pcm_jingle_rest": (0x8E9DF68C, """
	if (pcm_jingle_count(channel) == 0)
		return;
	channel->passes = channel->notes[0];
	channel->notes++;
	key_off(channel);
	set_channel_handler(pcm_jingle_next_note, channel);
"""),
    "pcm_effect_7f_set_attenuation": (0x29B60562, """
	uint8_t position = channel->position & 7;

	if (position == 0)
	{
		stop_channel(channel);
		return;
	}
	set_pan(channel, effect_levels[position - 1].pan);
	set_attenuation(channel, effect_levels[position - 1].attenuation);
"""),
    "music_tick": (0x5889BC00, """
	uint8_t byte = 0, note = 0;
	const uint8_t *part = NULL;

	if (channel->song == 0)
		return;
	if ((channel->chip_channel & 7) != (driver.pass_count & 7))
		return;
	if (!add_time(channel, channel->tempo))
		return;
	for (;;)
	{
		byte = next_track_byte(channel);
		if (byte < 0x10 && byte != 0)
		{
			channel->octave = (uint8_t)(byte * 12);
			continue;
		}
		if (byte < 0xE0)
		{
			bool due = add_note_length(byte, channel) != 0;

			if ((byte & 0xF) != 0)
			{
				music_play_note(byte, channel);
				return;
			}
			if (due)
				continue;
			channel->gate_time = 1;
			if (channel->sound >> 7 != 0)
				key_off(channel);
			return;
		}
		switch (byte)
		{
		case TRACK_SET_DRUM_KIT:
			channel->drum_kit = next_track_byte(channel);
			if (channel->drum_kit == 0)
				break;
			if (channel->chip_channel >= PCM_0)
				channel->drum_routines = pcm_drum_kits[channel->drum_kit - 1];
			else
				channel->drum_routines = fm_drum_kits[channel->drum_kit - 1];
			break;
		case TRACK_SET_TEMPO:
			channel->tempo = next_track_byte(channel);
			break;
		case TRACK_SET_INSTRUMENT:
			byte = next_track_byte(channel);
			if (channel->chip_channel >= PCM_0)
			{
				channel->transposition = music_pcm_transpositions[byte] / 2;
				channel->pcm_patch = &music_pcm_instruments[byte];
			}
			else
				channel->fm_patch = &music_fm_instruments[byte];
			if (channel->sound >> 7 == 0)
				break;
			load_instrument(channel);
			set_pan(channel, channel->music_pan);
			noise_off(channel);
			break;
		case TRACK_SET_ATTENUATION:
			channel->music_attenuation = next_track_byte(channel);
			if (channel->sound >> 7 != 0)
				set_music_attenuation(channel, channel->music_attenuation);
			break;
		case TRACK_SET_GATE:
			channel->gate = next_track_byte(channel);
			break;
		case TRACK_HELD_NOTE:
			note = next_track_byte(channel);
			add_note_length(note, channel);
			for (;;)
			{
				byte = next_track_byte(channel);
				if ((byte & 0xF0) == 0xF0)
					break;
				add_note_length(byte, channel);
				if ((byte & 0xF) == 0xF)
					break;
				add_note_length((uint8_t)(byte << 4), channel);
			}
			music_play_note(note, channel);
			return;
		case TRACK_SET_DETUNE:
			channel->detune = next_track_byte(channel);
			break;
		case TRACK_SET_PITCH_ENVELOPE:
			channel->envelope_period = next_track_byte(channel);
			channel->envelope_count_1 = next_track_byte(channel);
			channel->envelope_step_1 = (int8_t)next_track_byte(channel);
			channel->envelope_count_2 = next_track_byte(channel);
			channel->envelope_step_2 = (int8_t)next_track_byte(channel);
			channel->envelope_count_3 = next_track_byte(channel);
			channel->envelope_step_3 = (int8_t)next_track_byte(channel);
			channel->envelope_count_4 = next_track_byte(channel);
			channel->envelope_step_4 = (int8_t)next_track_byte(channel);
			break;
		case TRACK_RESET_E8:
		case TRACK_RESET_E9:
		case TRACK_RESET_EA:
		case TRACK_RESET_EB:
		case TRACK_RESET_EC:
		case TRACK_RESET_F8:
		case 0xF9:
		case 0xFA:
		case 0xFB:
		case 0xFC:
		case TRACK_RESET_FD:
			sound_reset();
			return;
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
			if (channel->sound >> 7 != 0)
				set_pan(channel, channel->music_pan);
			break;
		case TRACK_JUMP:
			channel->track = next_track_place(channel);
			break;
		case TRACK_JUMP_COUNTED:
			channel->jump_count++;
			byte = next_track_byte(channel);
			part = next_track_place(channel);
			if (byte == channel->jump_count)
			{
				channel->jump_count = 0;
				channel->track = part;
			}
			break;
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
			channel->track = channel->part_return;
			part = next_track_place(channel);
			channel->part_count--;
			if (channel->part_count != 0)
				channel->track = part;
			break;
		case TRACK_SET_PRIORITY:
			channel->music_priority = next_track_byte(channel);
			if (channel->sound >> 7 != 0)
				channel->priority = channel->music_priority;
			break;
		case TRACK_END:
			channel->song = 0;
			if (channel->sound >> 7 == 0)
				return;
			channel->sound = 0;
			channel->priority = 0;
			return;
		}
	}
"""),
    "music_play_note": (0xF9578450, """
	bool tied = false;

	if (channel->music_priority < channel->priority)
		return;
	if (channel->drum_kit != 0)
	{
		channel->gate_time = 1;
		set_channel_handler(channel->drum_routines[note & 0xF], channel);
		key_off(channel);
		set_music_attenuation(channel, channel->music_attenuation);
		noise_off(channel);
		set_channel_pm_sensitivity(channel, 0);
		set_channel_am_sensitivity(channel, 0);
		channel->sound = channel->song;
		channel->priority = channel->music_priority;
		return;
	}
	if (channel->sound >> 7 == 0)
	{
		load_instrument(channel);
		set_music_attenuation(channel, channel->music_attenuation);
		set_pan(channel, channel->music_pan);
		noise_off(channel);
	}
	tied = channel->gate_time == 0;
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
"""),
    "add_note_length": (0x47D56FED, """
	return add_time(channel, note_lengths[step >> 4]);
"""),
    "next_track_byte": (0x1D0376AC, """
	uint8_t byte = track_byte(channel->track);

	channel->track++;
	return byte;
"""),
    "music_pitch_envelope_1": (0xBAB0E336, """
	music_note_tick(channel);
	if (!envelope_part_ends(channel, channel->envelope_step_1))
		return;
	channel->envelope_count = channel->envelope_count_2;
	set_channel_handler(music_pitch_envelope_2, channel);
"""),
    "music_pitch_envelope_2": (0xB44B260D, """
	music_note_tick(channel);
	if (!envelope_part_ends(channel, channel->envelope_step_2))
		return;
	channel->envelope_count = channel->envelope_count_3;
	set_channel_handler(music_pitch_envelope_3, channel);
"""),
    "music_pitch_envelope_3": (0x3857AB27, """
	music_note_tick(channel);
	if (!envelope_part_ends(channel, channel->envelope_step_3))
		return;
	channel->envelope_count = channel->envelope_count_4;
	set_channel_handler(music_pitch_envelope_4, channel);
"""),
    "music_pitch_envelope_4": (0xCC2D4493, """
	music_note_tick(channel);
	if (envelope_part_ends(channel, channel->envelope_step_4))
		set_channel_handler(music_note_tick, channel);
"""),
    "fm_drum_2_4_next_random": (0x51715D77, """
	uint8_t random = random_numbers[channel->random_index];

	channel->random_index++;
	return random;
"""),
    "update_volume": (0xABA25550, """
	uint8_t carriers = 0;

	if (channel->chip_channel >= PCM_0)
	{
		pcm_update_volume(channel);
		return;
	}
	carriers = carrier_masks[channel->connection & 7];
	carriers = write_operator_level(0, carriers, channel, channel->m1_total_level);
	carriers = write_operator_level(1, carriers, channel, channel->m2_total_level);
	carriers = write_operator_level(2, carriers, channel, channel->c1_total_level);
	write_operator_level(3, carriers, channel, channel->c2_total_level);
"""),
    "write_operator_level": (0x71358C4B, """
	if (carriers & 0x80)
	{
		level += channel->attenuation;
		if (level > 0x7F)
			level = 0x7F;
	}
	synth_level(channel->chip_channel, operator_number, level);
	return carriers << 1;
"""),
    "pcm_update_volume": (0x6B917F08, """
	uint8_t attenuation = channel->attenuation + channel->level;

	if (attenuation > 0x7F)
		attenuation = 0x7F;
	attenuation += channel->decay;
	if (attenuation > 0x7F)
		attenuation = 0x7F;
	sample_volume(channel->chip_channel, attenuation > 0x7B ? 0 : 0x7F - attenuation);
"""),
    "set_pitch": (0x7B2DCCAC, """
	if (channel->chip_channel >= PCM_0)
	{
		pcm_set_pitch(pitch, channel);
		return;
	}
	pitch = (pitch & 0x1FFF) % 0x1800 * 4;
	synth_pitch(channel->chip_channel, note_codes[pitch >> 8], pitch & 0xFF);
"""),
    "set_channel_pm_sensitivity": (0xD05A2327, """
	if (channel->chip_channel >= PCM_0)
		return;
	channel->lfo_sensitivity = (channel->lfo_sensitivity & 3) | ((sensitivity & 7) << 4);
	synth_lfo_sensitivity(channel->chip_channel, channel->lfo_sensitivity);
"""),
    "set_channel_am_sensitivity": (0x17D021E3, """
	if (channel->chip_channel >= PCM_0)
		return;
	channel->lfo_sensitivity = (channel->lfo_sensitivity & 0x70) | (sensitivity & 3);
	synth_lfo_sensitivity(channel->chip_channel, channel->lfo_sensitivity);
"""),
    "set_pan": (0xBE474F5B, """
	switch (channel->chip_channel)
	{
	case PCM_0:
		driver.pcm_pans_1 = (driver.pcm_pans_1 & 0x38) | pan;
		break;
	case PCM_1:
		driver.pcm_pans_1 = (driver.pcm_pans_1 & 7) | (pan << 3);
		break;
	case PCM_2:
		driver.pcm_pans_2 = (driver.pcm_pans_2 & 0x38) | pan;
		break;
	case PCM_3:
		driver.pcm_pans_2 = (driver.pcm_pans_2 & 7) | (pan << 3);
		break;
	default:
		channel->connection = (channel->connection & 0x3F) | (pan << 6) | (pan >> 2);
		synth_connection(channel->chip_channel, channel->connection);
		return;
	}
	sample_pan(channel->chip_channel, pan);
"""),
    "pcm_voice_ended": (0x6334C2D7, """
	return channel->chip_channel >= PCM_0 && (samples_playing() & channel->key_bit) == 0;
"""),
    "fm_effect_13_hold": (0xDDEEE1D8, """
	uint16_t pitch = 0;

	channel->passes--;
	if (channel->passes == 0)
	{
		channel->passes = 0xC0;
		key_off(channel);
		set_channel_handler(fm_effect_13_fall, channel);
		return;
	}
	pitch = channel->pitch;
	if (channel->passes & 1)
		pitch += 0x200;
	set_pitch(pitch, channel);
"""),
    "music_channel_song": (0xBE467760, """
	return CHANNEL(channel)->song != 0;
"""),
    "run_pcm_channel": (0xC47A27FE, """
	if ((driver.pass_count & 0xF) == channel->chip_channel && !(driver.pcm_keyed & channel->key_bit))
	{
		channel->decay += channel->decay_step;
		if (channel->decay > 0x7F)
			channel->decay = 0x7F;
		update_volume(channel);
	}
	run_channel(channel);
"""),
    "music_note_tick": (0x860F29B3, """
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
	if ((driver.pass_count & 0xF) != channel->chip_channel)
		return;
	if (driver.fade != 0)
		update_music_attenuation(channel);
	if (channel->time + channel->gate_time > 0xFFFF)
		key_off(channel);
"""),
    "set_note_gate": (0x64AD7AC7, """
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
"""),
    "set_music_attenuation": (0x5956C546, """
	uint8_t attenuation = driver.fade_attenuation + music_attenuation;

	set_attenuation(channel, attenuation > 0x7F ? 0x7F : attenuation);
"""),
    "sound_reset": (0xB6F68B25, """
	sound_answer(0);
	self_test_failures = 0;
	if (!ram_holds(0x55) || !ram_holds(0xAA))
		self_test_failures |= 1;
	check_rom();
"""),
    "check_samples": (0x3E26973E, """
	uint16_t sum = 0;

	z80_write8(PCM_FC28, 0);
	z80_write8(PCM_FC2F, 1);
	for (uint8_t bank = 0; bank < 0x10; bank++)
		sum += sample_bank_sum(bank);
	sample_rom_1_sum = sum;
	if (sum != 0x93AB)
		self_test_failures |= 4;
	z80_write8(PCM_FC28, 0);
	z80_write8(PCM_FC2F, 1);
	sum = 0;
	for (uint8_t bank = 0x10; bank < 0x14; bank++)
		sum += sample_bank_sum(bank);
	sample_rom_2_sum = sum;
	if (sum != 0xA5A5)
		self_test_failures |= 8;
	z80_write8(PCM_FC2F, 0);
	z80_write16(PCM_FC08, 0xFFF);
	z80_write16(PCM_FC10, 0xFFF);
	z80_write16(PCM_FC18, 0xFFF);
	z80_write16(PCM_FC20, 0xFFF);
	z80_write16(PCM_FC0A, 0);
	z80_write16(PCM_FC0C, 0);
	z80_write16(PCM_FC0E, 0);
	z80_write16(PCM_FC12, 0);
	z80_write16(PCM_FC14, 0);
	z80_write16(PCM_FC16, 0);
	z80_write16(PCM_FC1A, 0);
	z80_write16(PCM_FC1C, 0);
	z80_write16(PCM_FC1E, 0);
	z80_write16(PCM_FC22, 0);
	z80_write16(PCM_FC24, 0);
	z80_write16(PCM_FC26, 0);
	z80_write8(PCM_FC28, 0xF);
	z80_write8(PCM_FC2F, 6);
	sound_answer(sound_request());
	if (self_test_failures & 1)
		self_test_failed();
"""),
    "check_rom": (0x9BA262BD, """
	uint16_t sum = bytes_sum(0, 0x8000);

	for (uint8_t bank = 2; bank < 8; bank++)
	{
		select_song_bank(bank);
		sum += bytes_sum(0x8000, 0xC000);
	}
	program_rom_sum = sum;
	if (sum != 0x72E)
		self_test_failures |= 2;
	sound_main();
"""),
}

ADDED = {
    "music_tick": """\
/* The channel's instrument, to its chip: none before its track sets one */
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

	return songs[channel->song - FIRST_SONG].data + (((uint32_t)high << 8) | low);
}

""",
    "music_play_note": """\
/* The pitch of a note of the octave the channel is in. The synthesizer's notes past the last of fm_pitches have those of
   pcm_pitches, which follow them in the original: half of the songs play some.
   None has a note out of the two tables, whose pitch would be 0 */
static uint16_t pitch_of(uint8_t note, const struct channel *channel)
{
	int number = ((note + channel->octave) & 0x7F) + channel->transposition;

	if (channel->chip_channel < PCM_0)
		number -= FM_LOWEST_NOTE;
	if (number < 0 || number > 0xFF)
		return 0;
	if (channel->chip_channel >= PCM_0)
		return pcm_pitches[number];
	return number < FM_PITCHES ? fm_pitches[number] : pcm_pitches[number - FM_PITCHES];
}

""",
    "music_pitch_envelope_1": """\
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

""",
    "sound_command": """\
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

""",
    "sound_reset": """\
/* Whether every byte of the sound program's RAM hands back a value written in it */
static bool ram_holds(uint8_t value)
{
	for (uint16_t byte = 0; byte < 0x800; byte++)
	{
		z80_write8(Z80_RAM + byte, value);
		if (z80_read8(Z80_RAM + byte) != value)
			return false;
	}
	return true;
}

""",
    "check_samples": """\
/* The bytes of 64 KB of the sample ROMs added up, which the K053260 hands over one after another */
static uint16_t sample_bank_sum(uint8_t bank)
{
	uint16_t sum = 0;

	z80_write16(PCM_FC0A, 0);
	z80_write16(PCM_FC0C, 0);
	z80_write8(PCM_FC0E, bank);
	for (uint32_t byte = 0; byte < 0x10000; byte++)
		sum += z80_read8(PCM_FC2E);
	return sum;
}

""",
    "check_rom": """\
/* The bytes the Z80 sees from a place up to another added up */
static uint16_t bytes_sum(uint16_t from, uint16_t to)
{
	uint16_t sum = 0;

	for (uint16_t place = from; place < to; place++)
		sum += z80_read8(place);
	return sum;
}

""",
}
FILES = {
    "main": "what the game asks for, the start of a song and of an effect, and the passes",
    "chips": "the channels' handlers and what is told to the synthesizer and the sampler: instruments, volumes, pitches, keys, the "
             "low frequency oscillator and the pan",
    "fm_effects": "the synthesizer's effects (commands 01-38), each a chain of handlers its channel runs one pass at a time",
    "pcm_effects": "the sampler's effects (commands 40-7F, and 3F by its argument)",
}
SAYS = {
    "sound_command": "What the game asks for: a command and its argument (unless held_command holds one, which nothing sets). F0 answers "
        "0x30, F1 to F7 hand back self_test_failures and the bytes of the three sums, FE adds the samples up again, FF resets; while the "
        "self test of the memory has failed nothing else runs (self_test_failed); F8 counts in command_f8_count, FD fades the music out. "
        "3F starts the effect of effect_handlers_2 the argument picks on a sampler's channel, 7F hands the argument to the channel playing "
        "effect 7F, or starts the effect with it when none plays it and it is not 0; any other command goes to start_sound, and so do as "
        "many commands after it as the argument says.",
    "start_sound": "A command 00 to EF. 00: stop_all_channels. 01-38: an effect of the synthesizer's, on the channel already playing it, "
        "else on the one of the lowest priority if the effect's (effect_priorities) is not below it: its sound and priority, its "
        "handler from effect_handlers, the loudest volume, no vibrato, keyed off, released at the fastest, no noise. 3C-3F: the "
        "unused group on FM_7 (no such command is sent). 40-7E: an effect of the sampler's, the same way on its channels "
        "(effect_priorities_40, effect_handlers_40). 80-AF: start_song. C0-EF: the song 40 below, at once when no channel plays "
        "music, else once the music has faded out (fade, fade_next_song).",
    "stop_all_channels": "Command 00: stops every channel but those of priority C0 or more (stop_channel_unless_kept), then the music "
        "(stop_music).",
    "stop_music": "The music off on the 12 channels (stop_music_channel) and the fade cleared: at the fade's end, and after command 00.",
    "stop_channel_unless_kept": "stop_channel, unless the channel's priority is C0 or more (effects 40 to 42).",
    "start_song": "A song, commands 80-AF: each channel starts its track (start_music_track), and the fade is cleared.",
    "sound_main": "Everything at its start: the state cleared, each channel with its number and the sampler's with the bits of their "
        "voices; then, unless the self test of the memory failed, every channel stops: the passes follow (sound_main_loop).",
    "self_test_failed": "The self test of the memory failed: nothing but the game's commands from here on, which end here again.",
    "sound_main_loop": "A pass, about 500 a second: runs the synthesizer's 8 channels (run_channel) and the sampler's 4 (run_pcm_channel); "
        "the fade between songs (every fade_period passes fade_attenuation one more: at 48 fade_next_song starts, at 127 the music stops; "
        "a fade other than 1 only counts fade_hold down); then the game's command, if one waits, sound_command again if command_held says "
        "so (nothing sets it), and pass_count.",
    "run_pcm_channel": "A pass of a sampler's channel: on one in 16 (its own, by its number), while its voice is not keyed, the decay one "
        "decay_step quieter (up to 7F) and update_volume; then run_channel.",
    "run_channel": "A channel's pass: its music (music_tick), then its handler.",
    "start_music_track": "Starts the channel's track: the song's command in song, the music's state cleared (tempo 1, time FFFF so that "
        "the first pass reads, gate_time 1), where the track is; a music sound playing on the channel is stopped.",
    "stop_music_channel": "No more track on the channel (song 0); a music sound playing on it is stopped.",
    "music_channel_song": "Whether the channel plays a track: its song.",
    "music_tick": "The channel's music, on one pass in 8 (by its number): the tempo added to time, and at its carry the track's next "
        "steps up to one that takes time: a note (its length, then music_play_note), a rest, an octave, or a command E0-FF.",
    "music_play_note": "Sounds the track's note, unless a sound of a higher priority has the channel: the instrument, volume and pan when "
        "the music did not have it, the gate, the note's pitch (pitch_of) and the detune; unless the note before was legato, key off and "
        "on again, with the vibrato's rise and the pitch envelope from their start; the channel's sound and priority the music's and "
        "music_pitch_envelope_1 its handler; with a drum kit, the kit's routine for the note as the handler.",
    "music_pitch_envelope_1": "A music note's handler while the first part of its pitch envelope runs: music_note_tick, then every "
        "envelope_period passes envelope_step_1 added to note_pitch, envelope_count_1 times; then the second part.",
    "music_pitch_envelope_2": "The second part: envelope_step_2, envelope_count_2 times; then the third.",
    "music_pitch_envelope_3": "The third part: envelope_step_3, envelope_count_3 times; then the fourth.",
    "music_pitch_envelope_4": "The fourth part: envelope_step_4, envelope_count_4 times; then music_note_tick alone.",
    "music_note_tick": "A music note's handler: the vibrato's rise (every lfo_ramp passes the channel's sensitivities a step up, to 7); on "
        "the channel's own pass in 16 the fade's volume when a fade runs, and key off once the time left is no more than gate_time.",
    "update_music_attenuation": "set_music_attenuation with the channel's music_attenuation.",
    "set_music_attenuation": "The music's attenuation on the channel: the one given plus fade_attenuation (at most 127), then "
        "set_attenuation.",
    "drum_done": "A drum routine's end: channel_idle the channel's handler, the note left to ring.",
    "stop_channel": "Stops what the channel plays: key off, the fastest release, its sound and priority 0, channel_idle its handler.",
    "set_channel_handler": "What runs the channel from its next pass on.",
    "channel_idle": "A free channel's handler: nothing.",
    "load_patch": "An instrument for a synthesizer's channel: keyed off and released at the fastest first; its connection, levels and "
        "release rates are kept in the channel, then update_volume.",
    "pcm_load_patch": "An instrument for a sampler's channel: the voice stopped, its sample chosen, the instrument's level and decay_step "
        "into the channel, then update_volume.",
    "set_attenuation": "How much is taken off the channel: 0 the loudest, 127 silent; then update_volume.",
    "update_volume": "The channel's attenuation to its voice: the synthesizer's four operators' levels, the attenuation added to the "
        "carriers' (carrier_masks, by the algorithm in connection), or pcm_update_volume.",
    "pcm_update_volume": "A sampler's voice's volume: 127 less the attenuation, the instrument's level and the decay (each sum at most "
        "127), and 0 below 4.",
    "set_pitch": "The channel's pitch to its voice: the synthesizer's as a note (note_codes; the high byte's octaves wrap past 8) and its "
        "fraction, or pcm_set_pitch.",
    "pcm_set_pitch": "A sampler's voice's pitch.",
    "key_on": "Keys the channel's voice on: the synthesizer's, or pcm_key_on.",
    "pcm_key_on": "Starts a sampler's voice from its sample's first level, unless pcm_keyed says it is on; the decay goes back to 0, then "
        "update_volume.",
    "key_off": "Keys the channel's voice off: the synthesizer's, or pcm_key_off.",
    "pcm_key_off": "A sampler's voice is no longer keyed (pcm_keyed): its sample plays on to its end, decaying.",
    "fast_release": "The synthesizer's voice releases at the fastest, or pcm_fast_release.",
    "pcm_fast_release": "A sampler's voice's decay at 7F: silent at the next volume.",
    "restore_release": "Unused: puts a synthesizer's channel's release rates back as its instrument had them (after fast_release).",
    "set_lfo_pm_depth": "How deep the synthesizer's vibrato is.",
    "set_lfo_am_depth": "How deep the synthesizer's tremolo is.",
    "set_channel_pm_sensitivity": "How much the vibrato moves a synthesizer's channel, 0 to 7, kept in lfo_sensitivity (bits 4-6); nothing "
        "on the sampler's.",
    "set_channel_am_sensitivity": "How much the tremolo moves a synthesizer's channel, 0 to 3, kept in lfo_sensitivity (bits 0-1); nothing "
        "on the sampler's.",
    "set_lfo_frequency": "How fast the vibrato and the tremolo go.",
    "set_lfo_waveform": "The shape of the vibrato's and the tremolo's wave.",
    "set_pan": "The channel's pan: a synthesizer's voice's outputs (1 left, 2 right, 3 both, kept in connection), or a sampler's voice's "
        "place (1 left to 7 right), kept in pcm_pans_1 or pcm_pans_2.",
    "noise_off": "On FM_7, the synthesizer's noise off.",
    "noise_on": "Unused: on FM_7, the synthesizer's noise on at the frequency given.",
    "pcm_voice_ended": "Whether the channel's sampler voice has ended; a synthesizer's channel says it has not.",
    "next_pointer_byte": "Unused: the next of program_bytes, over and over.",
    "pcm_effect_3f_2f": "Command 3F 2F: stop_channel at once. Its priority is 0 (effect_priorities_2), so it only takes a free channel: an "
        "empty slot, which the original's sound test leaves out.",
    "pcm_effect_78": "Command 78: stop_channel at once. Its priority is 0 (effect_priorities_40), so it only takes a free channel: an "
        "empty slot, which the original's sound test leaves out.",
    "set_attenuation_stop_at_7f": "Unused: set_attenuation with the attenuation it is given, then stop_channel once the channel's "
        "effect_attenuation is 127: the end of a fade out, which pcm_effect_7a_fade_out, pcm_effect_7c_fade_out and pcm_effect_7e_fade_out "
        "do on their own.",
    "pcm_effect_7a_fade_in": "Fades in: every pass the attenuation one less (set_attenuation), down to 0 (96 passes), the sample played "
        "again whenever it ends (pcm_effect_7a_replay); then 2560 passes and pcm_effect_7a_delay.",
    "pcm_effect_7c_fade_in": "Fades in: every 4 passes the attenuation one less (set_attenuation), down to 0 (253 passes), the sample "
        "played again whenever it ends (pcm_effect_7c_replay); then 4352 passes and pcm_effect_7c_delay.",
    "pcm_effect_7e": "Command 7E: sample 89 (pcm_effect_7e_patch, level 80) at its own pitch, pan 4 (centred), keyed on, for 1536 passes; "
        "then pcm_effect_7e_delay.",
    "pcm_effect_7f_set_attenuation": "Where the sound is (position's low 3 bits; a command 7F while the effect plays changes it): 0 stops "
        "the channel, 1-7 set the pan and the attenuation of effect_levels (from the right, pan 7, to the left, pan 1, loudest at 4 in the "
        "centre).",
    "fm_effect_08_retrigger": "Every 24 passes, key off and the next pitch of fm_effect_08_pitches keyed on; at the list's end (FF00 and "
        "on) the last note's release for 256 passes (fm_effect_08_hold).",
    "fm_effect_0f": "Loads fm_effect_0f_patch (the same as fm_effect_0e_patch) and keys on pitch C00, for 8 rounds of 64 passes "
        "(fm_effect_0f_slide).",
    "fm_effect_15_note": "After the 768 passes, key off and a second note: fm_effect_15_patch_2 at pitch 0x300, for 176 passes of "
        "fm_effect_15_slide.",
    "fm_effect_1e": "Loads fm_effect_1e_patch (the same as fm_effect_18_patch) and keys on pitch 0x1500, for 128 passes of "
        "fm_effect_1e_slide: effect 18's sound falling instead of rising.",
    "fm_effect_38": "Loads fm_effect_38_patch (the same as fm_effect_19_patch): a falling note four times (fm_effect_38_retrigger), at the "
        "attenuation start_sound leaves (0) and then at attenuations 16, 24 and 32; effect 19's figure from pitch 0x1000, fading slower.",
    "fm_drum_2_4_next_random": "The next random number: random_numbers' at random_index, which moves on by one (the same 256 over and "
        "over).",
}

# ---- the passes of the game's (tools/core/z80/plain.py) ----

# (how much quieter: 7F is silent and what is past it is brought back to it; their top bit is no sign)
KEEP = {("channel", "attenuation"), ("channel", "effect_attenuation"), ("channel", "decay"), ("effect_level", "attenuation"),
        *((owner, f"{one}_total_level") for owner in ("channel", "fm_patch") for one in ("m1", "c1", "m2", "c2"))}
HEADERS = ("runtime/include/sound/layer.h", "runtime/include/sound/support.h")
