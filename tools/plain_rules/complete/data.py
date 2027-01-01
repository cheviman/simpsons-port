# license:BSD-3-Clause
# copyright-holders:Sebastian Toyos
"""
Name:        data.py
Description: the game's data as the C's own: each record once, in the C's order, and its fields by name for who reads the files
Version:     0.1.0
Created:     01-01-2027
Modified:    01-01-2027
Author:      Sebastian Toyos

The records of the data were the bytes of the arcade's, so ram.h had each twice, one for each order of a computer's bytes, and
table.c said where a word or an address was in them. They are structures like any other here: a field is where the compiler puts it,
what nothing reads is not there, and table.c says what each record has: its fields by name, each with what it is (game/data_lists.h).
The loader takes the files' values by those names (runtime/src/data_lists.c).

An object's animations, which a table of tables of one led to, are one table. And a colour, which was its place in the memory of the palettes, is
its palette and its number there.
"""
import re

from decompiler import record_kinds
from decompiler.record_kinds import FIELD, STRUCT

HEADERS = {"ram.h": [
    ("""/* the animations of one kind of object: animation_sets */
struct animation_set
{
	const struct animation_frame ***animations;  /* its animations by number, each its frames */
};

""", ""),
    ("((const struct animation_set *)animation_sets_data)", "((const struct animation_frame ***)animation_sets_data)"),
    ("((const struct animation_set *)animation_sets_high_data)", "((const struct animation_frame ***)animation_sets_high_data)"),
    ("/* palette_effect_command: what it is asked for */\nenum\n{\n	PALETTE_EFFECT_STOP = 0,\n	PALETTE_EFFECT_REVERSE = 1,\n	PALETTE_EFFECT_REPEAT = 2,\n};",
     "/* palette_effect_step.does: what a step of an effect does */\nenum\n{\n	PALETTE_EFFECT_SET = 0,\n	PALETTE_EFFECT_STOP = 1,\n	PALETTE_EFFECT_REVERSE = 2,\n"
     "	PALETTE_EFFECT_REPEAT = 3,\n};"),
    ("one step of a palette effect's script: a colour to set or, with bit 15 of the first, a command", "one step of a palette effect's script: a colour to set, or a command"),
    ("its steps, each a place in the colours and the colour it puts there", "its steps, each a colour that it sets, or a command"),
]}
EDITS = {
    "draw_object": [("""	const struct animation_set *set = kind & 0x80 ? &animation_sets_high[kind & 0x7F] : &animation_sets[kind];
""", """	const struct animation_frame **animations = kind & 0x80 ? animation_sets_high[kind & 0x7F] : animation_sets[kind];
"""), ("""	const struct animation_frame **animations = *set->animations;
""", "")],
    # the colours
    "palette_job_load_sets": [("colour_palette(palette_load->destination)", "palette_load->palette")],
    "test_menu_open": [("colour_palette(test_mode_palettes[loaded].destination)", "test_mode_palettes[loaded].palette")],
    "palette_job_fade": [("colour_palette(range_record->address)", "range_record->palette"),
                         ("colour_in_palette(range_record->address)", "range_record->number")],
    "palette_job_clear": [("fill_palettes(colour_palette(clear_record->address), (clear_record->extra_bytes + 1) / (2 * PALETTE_COLOURS), 0);",
                           "fill_palettes(clear_record->palette, clear_record->palettes, 0);")],
    "palette_job_effect": [
        ("	int8_t step_mark = step->address >> 8;\n	if (step_mark >= 0)\n", "	if (step->does == PALETTE_EFFECT_SET)\n"),
        ("palette_effect_command(palette_job, step_mark, step)", "palette_effect_command(palette_job, step)")],
    "palette_effect_command": [
        ("struct palette_job *palette_job, uint8_t step_mark, const", "struct palette_job *palette_job, const"),
        ("	switch (step_mark & 0x7F)\n", "	switch (step->does)\n")],
    **{name: [("		uint16_t colour_number = palette_job->effect.step->address;\n		uint16_t colour = palette_job->effect.step->colour;\n\n"
               "		palette_job->effect.step = palette_job->effect.step + 1;\n"
               "		set_colour(colour_palette(colour_number), colour_in_palette(colour_number), colour);\n",
               "		const struct palette_effect_step *set = palette_job->effect.step;\n\n"
               "		palette_job->effect.step = palette_job->effect.step + 1;\n		set_colour(set->palette, set->number, set->colour);\n")]
       for name in ("palette_effect_forward", "palette_effect_backward")},
}
EDITS["palette_effect_backward"].append(
    ("	int16_t address = palette_job->effect.step->address;\n	if (address < 0)\n", "	if (palette_job->effect.step->does != PALETTE_EFFECT_SET)\n"))

PACKED = re.compile(r"#pragma pack\(push, 1\)\n(.*?)#pragma pack\(pop\)\n", re.S)
TWICE = re.compile(r"#if GAME_BIG_ENDIAN\n(.*?)#else\n.*?#endif\n", re.S)
TABLE = re.compile(r"#define (\w+) \(\(const (struct \w+|u?int(?:8|16)_t) (\*+)\)\(?\1_data\)?\)")
ROM_SIZE = re.compile(r"_Static_assert\(sizeof\(struct \w+\) == \w+, \"struct \w+ has the size of the program ROM's records\"\);\n\n?")
# what a comment says of a field that is only the original's (the ones a figure takes as it starts, and keeps, are the C's)
UNREAD = re.compile(r"nothing\s+reads|never read|(?:^|\t)pad_")
TAKEN = re.compile(r"copied\s+to|kept\s+by")

# A rule of the camera had its figure in two bytes, one of them for some of the rules: two fields
CAMERA_CHECK = """\
	uint8_t kind;   /* which rule it is, numbered per direction: stop at a place, hold that axis, next stretch, follow
	                   the other axis or none; the first also picks how its stretch starts */
	int16_t place;  /* camera x or y at which the move is cut short */
	uint8_t ratio;  /* how x follows the y move: -3 a quarter, -2 a half, 1 all of it, 0 none, 2 double, 3 four
	                   times */"""
# A colour is its palette (of 128) and its number there (of 16); and what a step of an effect does, apart from it
OWN = {
    "camera_check": CAMERA_CHECK,
    "test_palette": """\
	uint8_t palette;       /* the palette it loads into */
	uint16_t colours[16];  /* its 16 colours */""",
    "fade_range": """\
	uint8_t colours;  /* how many colours it has */
	uint8_t palette;  /* the palette of its first colour */
	uint8_t number;   /* the number of its first colour in that palette */""",
    "palette_clear": """\
	uint8_t palettes;  /* how many palettes */
	uint8_t palette;   /* the first one */""",
    "palette_load": """\
	const uint16_t *colours;  /* the colours to load, 16 a palette */
	uint8_t palette;          /* the first palette they load into */
	uint8_t palettes;         /* how many palettes of 16 colours */""",
    "palette_effect_step": """\
	uint8_t does;                             /* PALETTE_EFFECT_SET sets a colour; or a command: PALETTE_EFFECT_STOP, _REVERSE, _REPEAT */
	uint8_t palette;                          /* the palette of the colour it sets */
	uint8_t number;                           /* and its number there */
	uint16_t colour;                          /* the colour it sets */
	uint8_t repeats;                          /* how many times a repeat command goes back; 255 for ever */
	const struct palette_effect_step *again;  /* a repeat command goes back to the step after this one */""",
}


def records(ram):
    """ram.h with the records of the data as the C's own"""
    def own(one):
        comment, name, body = one[1], one[2], TWICE.sub(r"\1", one[3] + "\n")
        if name not in OWN:
            body = FIELD.sub(lambda field: "" if field[4].startswith("pad_") or UNREAD.search(field[6] or "")
                             and not TAKEN.search(field[6]) else field[0], body)
        comment = re.sub(r"\.?\s+pad_:[^*]*(?= \*/)", "", comment)
        return f"{comment}struct {name}\n{{\n{body.rstrip()}\n}};\n\n"

    def group(one):
        text = STRUCT.sub(own, one[1])
        if "#if" in text:
            raise SystemExit("complete: data: a record of two orders left: " + text[text.index("#if") - 200:text.index("#if")])
        return text
    return ROM_SIZE.sub("", PACKED.sub(group, ram))


def without_the_unnamed(texts, ram):
    """ram.h without the records that no C names"""
    while True:
        spans = [one for one in STRUCT.finditer(ram) if "GAME_" not in one[3]]
        others = "\n".join(texts)
        gone = [one for one in spans if not re.search(rf"\bstruct {one[2]}\b", others)
                and len(re.findall(rf"\bstruct {one[2]}\b", ram)) == 1]
        if not gone:
            return ram
        for one in reversed(gone):
            ram = ram[:one.start()] + ram[one.end():]


def change(program):
    ram, table = program.text["ram.h"], program.text["table.c"]
    ram = records(ram)
    ram = STRUCT.sub(lambda one: f"{one[1]}struct {one[2]}\n{{\n{OWN[one[2]]}\n}};\n\n" if one[2] in OWN else one[0], ram)
    ram = without_the_unnamed([text for name, text in program.text.items() if name != "ram.h"], ram)
    for name, text in program.text.items():
        if name.endswith(".c"):
            program.text[name] = text.replace("check->place_low", "(uint8_t)check->place")
    structs = {one[2]: one[3] for one in STRUCT.finditer(ram)}
    types = {one[1]: (one[2], len(one[3])) for one in TABLE.finditer(ram)}
    first = table.index("/* the kinds of record the game's data are made of")
    last = table.index("/* the tables the C reads, by name: the loader points each to its data */")
    rows = re.findall(r"^\t\{ \"(\w+)\", &(\w+), \w+ \},$", table[last:], re.M)
    if unknown := [name for name, _ in rows if name not in types]:
        raise SystemExit(f"complete: data: no type in ram.h for {', '.join(unknown)}")
    text = record_kinds.declare([types[name] for name, _ in rows], structs, "game_records", "game_record_count")
    tables = re.sub(r"^\t\{ \"(\w+)\", &(\w+), \w+ \},$",
                    lambda one: f'\t{{ "{one[1]}", &{one[2]}, {record_kinds.kind_of(*types[one[1]])} }},', table[last:], flags=re.M)
    program.text["table.c"] = table[:first] + text + tables
    program.text["ram.h"] = ram
