# license:BSD-3-Clause
# copyright-holders:Sebastian Toyos
"""
Name:        sound.py
Description: the sound as a game's own: no self test, no talk with a board, no time of a processor, no chip's name
Version:     0.1.0
Created:     01-01-2027
Modified:    01-01-2027
Author:      Sebastian Toyos

tools/core/decompiler/complete.py says how it is written. sound/main.c and sound/voices.c are those two files whole. What goes:
the sounds F0 to FF but the fade (FD), which asked for the results of the self test or started the program again; what nothing used
(a group of four effects and the noise they made, a command held, a second kind of fade, 256 bytes of the program read as numbers);
and the copies of what the chips were told that nothing read. What comes: song_slowness, each song's own tempo.
"""
from pathlib import Path

PROGRAM = "sound"
FOLDER = Path(__file__).resolve().parent / "sound"
GONE_FILES = ["main.c", "chips.c", "self_test.c", "unused_effects.c"]
GONE = ["music_channel_song"]


def field(declared, indent="\t"):
    """A line of the header with what its comment goes on with"""
    return rf"{indent}{declared};[^\n]*(?:\n{indent} {{20,}}[^\n]*)*"


EDITS = {
    "start_music_track": [("the song's command in song", "the song's number in song")],
    "load_instrument": [("to its chip: none", "to its voice: none")],
    "music_tick": [
        ("""\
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
""", ""),
        ("			noise_off(channel);\n", ""),
    ],
    "pitch_of": [("The synthesizer's notes past the last of fm_pitches have those of\n   pcm_pitches, which follow them in the original: half of the songs play some.\n",
                  "The synthesizer's notes past the last of fm_pitches have those of\n   pcm_pitches: half of the songs play some.\n")],
    "music_play_note": [("		set_music_attenuation(channel, channel->music_attenuation);\n		noise_off(channel);\n",
                         "		set_music_attenuation(channel, channel->music_attenuation);\n"),
                        ("		set_pan(channel, channel->music_pan);\n		noise_off(channel);\n", "		set_pan(channel, channel->music_pan);\n")],
    "music_note_tick": [("	if (driver.fade != 0)\n", "	if (driver.fade)\n")],
    "next_track_byte": [("""\
	uint8_t byte = track_byte(channel->track);

	channel->track++;
	return byte;
""", "	return *channel->track++;\n")],
}

HEADERS = {
    "sound.h": [
        ("the sound program's variables, tables, structures and functions", "the sound's variables, tables, structures and functions"),
        ("#include <string.h>\n\n/* registers the whole program keeps (sound_symbols.txt's register lines; defined in tables.c) */\n\n", "#include <string.h>\n"),
        ("#define FM_LOWEST_NOTE 13 ", "#define PASS_TIME      2002489u /* from one pass to the next, in nanoseconds: 499.4 a second */\n#define FM_LOWEST_NOTE 13 "),
        ("/* an instrument of the FM chip: how", "/* an instrument of the synthesizer: how"),
        ("how fast it plays, what is heard, and how the original packs it */", "how fast it plays and what is heard */"),
        ("/* one of the 12 channels, 8 on the FM chip and 4 sampled:", "/* one of the 12 channels, 8 of the synthesizer and 4 sampled:"),
        ("FM channel, the chip's own pitch value on a sampled one */", "FM channel, the voice's own pitch value on a sampled one */"),
        ("/* where command 0x7F puts its effect's sound, in the low 3 bits: 0 stops", "/* where the effect 0x7F is heard, in the low 3 bits: 0 stops"),
        ("its command 80 to AF; 0 no track */", "its number 80 to AF; 0 no track */"),
        ("""\
	uint8_t chip_channel;                  /* which voice it drives: 0 to 7 of the FM chip, 8 to 11 the four sampled
	                                          ones; set at the reset */
""", """\
	uint8_t voice;                         /* which voice it drives: 0 to 7 the synthesizer's, 8 to 11 the four sampled
	                                          ones */
"""),
        ("an effect's number (for command 0x3F's effects, the\n	                                          command's argument)",
         "an effect's number (for sound 0x3F's effects, the\n	                                          argument)"),
        ("	uint8_t level;                         /* how much a sampled voice's", """\
	bool keyed;                            /* whether the sampled voice's note is held: once it is not, it fades by
	                                          decay_step */
	uint8_t level;                         /* how much a sampled voice's"""),
        ("/* the 12 channels, by FM_0 to PCM_3: the FM chip's 8 and the 4 sampled ones */", "/* the 12 channels, by FM_0 to PCM_3: the synthesizer's 8 and the 4 sampled ones */"),
        ("""\
	uint8_t fade;                       /* 1 the music fades out; any other but 0 counts fade_hold down and does
	                                       nothing else; 0 none */
""", "	bool fade;                          /* whether the music fades out */\n"),
        ("	                                       command 0xFD */\n", "	                                       sound 0xFD */\n"),
        ("the priority of each sampled effect of command 0x3F,", "the priority of each sampled effect of sound 0x3F,"),
        ("""\
/* half the priority of each FM effect 0x3C to 0x3F, by its number less 0x3C (it is doubled as it is read); nothing
   sends them */
extern const void *unused_effect_priorities_data;
#define unused_effect_priorities ((const uint8_t *)unused_effect_priorities_data)

""", ""),
        ("for random numbers, over and over (they are the\n   original program's code) */", "for random numbers, over and over */"),
        ("""\
/* 256 bytes of the original program's code, which next_pointer_byte gives one after another; nothing calls it */
extern const void *program_bytes_data;
#define program_bytes ((const uint8_t *)program_bytes_data)

""", ""),
        ("/* the FM chip's note number for each semitone", "/* the synthesizer's note number for each semitone"),
        ("each sampled effect that command 0x3F\n                                                        starts, by the command's argument, 0 to 59 */",
         "each sampled effect that sound 0x3F\n                                                        starts, by the argument, 0 to 59 */"),
        ("""\
extern const channel_handler unused_effect_handlers[4];  /* the first step of the FM effects 0x3C to 0x3F, by the
                                                            number less 0x3C, on the last FM channel; no command the
                                                            game sends reaches them */

""", ""),
        ("/* what a byte of a track from E0 on asks for */\n", """\
/* how much slower than the passes' own pace each song plays, in thousandths of a pass, by its number less FIRST_SONG */
extern const uint8_t song_slowness[SONGS];
#define STAGE_4_CARD_SLOWNESS 207u /* ... and the effects 2C, 2D and 2E, when the three play */

/* what a byte of a track from E0 on asks for */
"""),
    ],
    "tables.c": [
        ("the tables the sound program reads by name, which the board sets, and the registers it keeps", "the tables of the sound: its effects', its drums', the songs' tempos, and the data it reads by name from the assets"),
        ("""\
/* registers the whole program keeps */
uint16_t program_rom_sum;
uint16_t sample_rom_1_sum;
uint16_t sample_rom_2_sum;
uint8_t self_test_failures;

""", ""),
        ("""\
const channel_handler unused_effect_handlers[4] =
{
	unused_effect_3c, unused_effect_3d, unused_effect_3e, unused_effect_3f,
};

""", ""),
        ("const void *effect_priorities_data;\n", """\
/* (measured, each song from its start until all its tracks had come round: docs/native_sound.md) */
const uint8_t song_slowness[SONGS] =
{
	23, 31, 33, 0, 32, 25, 45, 31, 31, 38, 51, 29, 24, 33, 28, 27,
	38, 62, 33, 42, 53, 15, 15, 29, 11, 36, 27, 35, 37, 51, 48, 0,
	8, 46, 25, 42, 21, 43, 41, 19, 29, 37, 36, 34, 25, 13, 0, 30,
};

const void *effect_priorities_data;
"""),
        ("/* the other revision's own, by their names in its assets */", "/* the later version's own, by their names in its assets */"),
    ],
}

LINES = {
    "sound.h": [
        *(field(f"extern uint16_t {name}", "") for name in ("program_rom_sum", "sample_rom_1_sum", "sample_rom_2_sum")),
        field("extern uint8_t self_test_failures", ""),
        *(field(declared) for declared in (
            "bool kadpcm", "uint8_t noise_frequency",
            "uint8_t key_mask", "uint8_t key_bit", "uint8_t kadpcm_mask", "uint8_t kadpcm_bit", "uint16_t held_command", "bool command_held",
            "uint8_t pcm_keys", "uint8_t pcm_modes", "uint8_t pcm_pans_1", "uint8_t pcm_pans_2", "uint8_t pcm_keyed", "uint8_t byte_pointer",
            "uint8_t fade_hold", "uint8_t command_f8_count")),
        # (the channel's copies: the instrument has them too)
        *(rf"\tuint8_t {name}_release; +/\* {name.upper()}'s release byte of the instrument;[^\n]*\n[^\n]*" for name in ("m1", "c1", "m2", "c2")),
        r"extern const void \*unused_effect_3[c-f]_patch_data;\n#define [^\n]*",
        r"#define TRACK_RESET_\w+ [^\n]*",
        r"void sound_reset\(void\);\nvoid check_samples\(void\);\nvoid check_rom\(void\);\n",
    ],
    "tables.c": [
        r"const void \*unused_effect_\w+_data;", r'\t\{ "unused_effect_\w+", [^\n]*',
        r"const void \*program_bytes_data;", r'\t\{ "program_bytes", [^\n]*',
    ],
}

EVERYWHERE = [
    (r"(how fast it dies on key off \(bits 0-3\));\n\t +load_patch keeps a copy in the channel \*/", r"\1 */"),
    (r"\bchip_channel\b", "voice"),
    (r"\bCommand (3F |)([0-9A-F]{2})\b", r"Sound \1\2"),
    (r"\b(c)ommand(s?) (0x|)([0-9A-F]{2})\b", r"sound\2 \3\4"),
    (r"the sound program of the 2 players versions has more", "the 2 players versions have more"),
    (r"by the\n   position the command hands \(", "by the\n   position it is given ("),
    (r"an empty slot, which the original's sound test leaves out", "an empty slot"),
    (r"The Simpsons \(arcade, Konami 1991\): the sound program decompiled into C by\n \*    tools/decompile_sound\.py, with the names of",
     "The Simpsons (Konami, 1991): its sound, decompiled into C by\n *    tools/decompile_sound.py with the names of"),
]
