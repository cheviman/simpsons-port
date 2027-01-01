"""
Name:        sound_data_assets.py
Description: the sound's data as lists of values by name: its instruments, its effects' tables and its notes'; and its songs
Version:     0.3.0
Created:     06-11-2026
Modified:    01-01-2027
Author:      Sebastian Toyos

For tools/extract_assets.py, which writes them into assets/sound_data, in the format of the game's data (runtime/src/data_lists.c says it):

  instruments.txt   the synthesizer's instruments and the sampled ones, a record each with its fields by name
  tables.txt        the effects' priorities and levels, the notes' pitches and lengths
  data.txt          those two files' names
  music/            the songs, a MIDI file each (tools/sound_music.py)

They are the lists that the sound's C reads by name (src/sound/tables.c: sound_tables, and later_sound_tables for what only the later
versions have), of the kinds of record it says; nothing else of the sound program is in the assets. sound_symbols.txt says where the
program has each, and how many.
"""
import re

import data_files
import sound_music

DATA = re.compile(r"([0-9A-Fa-f]{4})\s+data\s+(\w+)\s+(\w+)\[(\d+)\]")
STRUCT = re.compile(r"struct\s+(\w+)\s+([0-9A-Fa-f]+)\b")
NAMED = re.compile(r"([0-9A-Fa-f]{4})\s+table\s+(\w+)\s+((?:fm|pcm)_patch)\b")
RANDOM_NUMBERS = 0x0200, 0x100      # where the program takes its random numbers from: 256 bytes of its own code
INSTRUMENTS = "fm_patch", "pcm_patch"
TITLES = {"instruments": "the sound's instruments: the synthesizer's (fm_patch) and the sampled ones (pcm_patch)",
          "tables": "the sound's tables: its effects', its notes' pitches and lengths"}
IN_HEX = re.compile(r"connection|detune|attack|decay_[12]$|release|mask|code")      # (several things in the bits of one)
SIZES = {"U8": 1, "S8": 1, "U16": 2, "S16": 2}


def places(path):
    """{name: (its first byte, the one after its last)} of the lists that sound_symbols.txt says"""
    lines = [line.split("#", 1)[0].strip() for line in path.read_text(encoding="utf-8").splitlines()]
    sizes = {"u8": 1, "s8": 1, "u16": 2, "s16": 2, **{match[1]: int(match[2], 16) for match in map(STRUCT.match, lines) if match}}
    found = {"random_numbers": (RANDOM_NUMBERS[0], sum(RANDOM_NUMBERS))}
    for line in lines:
        if match := DATA.match(line):
            first = int(match[1], 16)
            found[match[2]] = first, first + int(match[4]) * sizes[match[3]]
        elif match := NAMED.match(line):
            first = int(match[1], 16)
            found[match[2]] = first, first + sizes[match[3]]
    return found


def value(image, place, kind, name):
    size = SIZES[kind]
    number = int.from_bytes(image[place:place + size], "little", signed=kind[0] == "S")
    return f"0x{number:0{2 * size}X}" if IN_HEX.search(name) else str(number)


def lines_of(image, first, stop, name, fields):
    """A list's values: a record a line, or 16 numbers"""
    size, out = sum(SIZES[kind] * many for _, kind, many, _ in fields), []
    for place in range(first, stop, size):
        items = []
        for field, kind, many, _ in fields:
            for _ in range(many):
                items.append(value(image, place, kind, field or name))
                place += SIZES[kind]
        out.append(items)
    if fields[0][0]:
        return [" ".join(items) for items in out]
    numbers = [item for items in out for item in items]
    return [" ".join(numbers[at:at + 16]) for at in range(0, len(numbers), 16)]


def export(image, source, symbols, folder):
    """The sound's lists and its songs into 'folder': how many lists and how many songs. 'source': the C that reads them"""
    declared = (source / "sound" / "tables.c").read_text(encoding="utf-8")
    kinds, later = data_files.kinds_in(declared), data_files.tables_in(declared, "later_sound_tables")
    where, files = places(symbols), {"instruments": [], "tables": []}
    for name, kind in {**data_files.tables_in(declared, "sound_tables"), **later}.items():
        if name not in where:
            if name not in later:
                raise SystemExit(f"sound data: {symbols.name} does not say where {name} is")
            continue
        files["instruments" if kind in INSTRUMENTS else "tables"].append((name, kind))
    folder.mkdir(parents=True, exist_ok=True)
    for old in folder.glob("*.txt"):
        old.unlink()
    for file, lists in files.items():
        lists.sort(key=lambda one: data_files.natural(one[0]))
        lines = [f"# The Simpsons: {TITLES[file]}", ""]
        lines += [f"record {kind} " + " ".join(field for field, *_ in kinds[kind])
                  for kind in sorted({kind for _, kind in lists}) if kinds[kind][0][0]]
        for name, kind in lists:
            lines += [""] * (lines[-1] != "") + [f"[{name}] {kind}", *lines_of(image, *where[name], name, kinds[kind])]
        (folder / f"{file}.txt").write_text("\n".join(lines) + "\n", encoding="ascii")
    (folder / "data.txt").write_text("".join(f"{file}\n" for file in files), encoding="ascii")
    return sum(map(len, files.values())), sound_music.write(image, where, folder / "music")
