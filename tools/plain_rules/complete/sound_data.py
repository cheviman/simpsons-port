# license:BSD-3-Clause
# copyright-holders:Sebastian Toyos
"""
Name:        sound_data.py
Description: the sound's data as the game's: lists of values by name, of the kinds of record that the sound's C says
Version:     0.1.0
Created:     01-01-2027
Modified:    01-01-2027
Author:      Sebastian Toyos

tools/core/decompiler/complete.py says how it is written. The tables that the sound reads were said by how many bytes each value of them
took in the sound program; now each says what it is of, by the kinds of record that the loader reads the files with (game/data_lists.h).
"""
import re

from decompiler import record_kinds

PROGRAM = "sound"
ROW = re.compile(r'^\t\{ "(\w+)", &(\w+), (\d+), sizeof\(([^)]+)\), "\d+" \},$', re.M)
TABLES = "const sound_table sound_tables[] =\n"


def change(program):
    text = program.text["tables.c"]
    structs = {one[2]: one[3] for one in record_kinds.STRUCT.finditer(program.text["sound.h"])}
    kinds = record_kinds.declare([(one[4], 1) for one in ROW.finditer(text)], structs, "sound_records", "sound_record_count")
    text = ROW.sub(lambda one: f'\t{{ "{one[1]}", &{one[2]}, {one[3]}, {record_kinds.kind_of(one[4], 1)} }},', text)
    at = text.index(TABLES)
    if text[:at].endswith("*/\n"):          # (its comment goes with it)
        at = text.rindex("/*", 0, at)
    program.text["tables.c"] = text[:at] + kinds + text[at:]
