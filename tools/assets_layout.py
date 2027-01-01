# license:BSD-3-Clause
# copyright-holders:Sebastian Toyos
"""
Name:        assets_layout.py
Description: where a ROM set has the lists of the game's data, as C: what the game makes its data from without the assets folder
Version:     0.1.0
Created:     01-01-2027
Modified:    01-01-2027
Author:      Sebastian Toyos

Usage: python tools/assets_layout.py [--set SET]
       (needs the ROM set in rom/ and, of a version, its names in build/versions/SET: tools/match_version.py)

Writes runtime/src/layout_SET.c, which runtime/src/rom_data.c (its header says what each part is) makes the lists of from the
player's ROM set: the same that tools/extract_assets.py writes as text and runtime/src/data_lists.c reads, without Python. It has
places, sizes, kinds and the numbers that our own names have (runtime/include/game/data_names.h), and no value of the ROM. What it
says is checked here against what data_files.py finds, link by link; and simpsons_assets_check (ports/headless/assets_check.c)
compares the lists it gives with the folder's, value by value.
Write it again when what the C reads changes (src/table.c, symbols.txt, tools/data_*.py).
"""
import re
import sys
from pathlib import Path

TOOLS = Path(__file__).resolve().parent
sys.path[:0] = [str(TOOLS / "core"), str(TOOLS)]
import game_profile  # noqa: E402
import data_files  # noqa: E402
import data_names  # noqa: E402
import data_records  # noqa: E402
import extract_assets  # noqa: E402
import sound_data_assets  # noqa: E402
from data_links import NONE, place_of  # noqa: E402
from data_records import OWN, Byte, Self, Table, Window  # noqa: E402

BANK_OWN, BANK_OF_BYTE = 0x40, 0x80
FIRST_SONG = 0x80                  # the songs' numbers start here
# the ways a list is in the ROM (runtime/src/rom_layout.h)
PLAIN, LINKS, SETS, OBJECTS, STRIPS, CHECKS, PATH, STEPS, MARKED, MIXED = (f"LIST_{name}" for name in (
    "PLAIN", "LINKS", "SETS", "OBJECTS", "STRIPS", "CHECKS", "PATH", "STEPS", "MARKED", "MIXED"))
COPY_MOST, WORDS_MOST = 0x7F, 0x3F
MIXED_WORDS, MIXED_NAME, MIXED_ZEROS, MIXED_SKIP = 0x80, 0xC0, 0xC1, 0xC2
WIDTH = 132


def name_numbers():
    """{a name of the game's: its number}, by runtime/include/game/data_names.h"""
    text = (game_profile.ROOT / "runtime" / "src" / "data_lists.c").read_text(encoding="utf-8")
    variables = re.findall(r'"([^"]+)"', re.search(r"VARIABLES\[DATA_NAMES\] = \{(.*?)\};", text, re.S)[1])
    fields = re.findall(r'"([^"]+)"', re.search(r"FIELDS\[DATA_FIELD_NAMES\] = \{(.*?)\};", text, re.S)[1])
    header = (game_profile.ROOT / "runtime" / "include" / "game" / "data_names.h").read_text(encoding="utf-8")
    return {name: number + 1 for number, name in enumerate(variables)}, fields, header


class Layout:
    def __init__(self, data, tables):
        self.data, self.image = data, data.image
        self.variables, self.fields, _ = name_numbers()
        self.none = set()               # (the links whose address leads to nothing)
        self.mixed = []                 # (the bytes that say what the mixed lists are made of)
        self.things = [thing for kind in sorted(data.things, key=str) for thing in data.things[kind] if thing.name is not None]
        self.things.sort(key=lambda thing: (thing.kind, thing.first))
        self.number = {id(thing): number for number, thing in enumerate(self.things)}
        self.tables = tables
        self.by_kind = {}
        for thing in self.things:
            self.by_kind.setdefault(thing.kind, []).append(thing)
        self.ways = [self.way(thing) for thing in self.things]

    # ---- the links ----

    def found(self, kind, place):
        """What the C finds: the nearest list of the kind before a place that has it"""
        if place is None:
            return None
        for thing in reversed([one for one in self.by_kind.get(kind, []) if one.first <= place]):
            if place < thing.end and (place - thing.first) % thing.size == 0:
                return self.number[id(thing)], (place - thing.first) // thing.size
            if place - thing.first > data_files.BANK:
                return None
        return None

    def check(self, at, address, bank, past, kind, target):
        """Whether the C finds what data_files.py did; what it would and is not is said"""
        place = None if address == NONE else place_of(address, bank, at)
        found = self.found(kind, None if place is None else place + past)
        wanted = None if target is None else (self.number[id(target[0])], target[1])
        if found == wanted:
            return True
        if wanted is None:
            self.none.add(at)
            return True
        return False

    def bank_of(self, thing):
        """Whose bank a table's addresses are of"""
        kind = thing.kind[len("list of "):]
        for bank in (OWN, *sorted({value for value in vars(data_records).values() if isinstance(value, int) and value < 0x40})):
            before = set(self.none)
            if all(self.check(at, self.data.word(at), bank, 0, kind, self.data.target(at, kind, at))
                   for at in range(thing.first, thing.end, 2)):
                return bank
            self.none = before
        raise SystemExit(f"{thing.name}: its addresses are of no bank")

    def record_links(self, thing):
        for number in range(thing.count):
            self.links_in(thing.kind, thing.first + thing.size * number)

    def links_in(self, kind, record):
        for field, value, many, of in self.data.of.kinds[kind]:
            if (kind, field) in data_names.PARTS:
                continue
            at, what = self.data.shapes.of[kind][1][field]
            if value == "RECORD":
                for index in range(many):
                    self.links_in(of, record + at + self.data.shapes.of[of][0] * index)
            if value != "LINK" or isinstance(what, Self):
                continue
            for index in range(many):
                place = record + at + 2 * index
                target = self.data.link(record, at + 2 * index, what, of)
                if isinstance(what, Window):
                    good = self.check(place, 0x6000 + self.image[record + what.at], self.image[record + what.bank], 0, of, target)
                else:
                    if what.when is not None and self.image[record + what.when[0]] & what.when[1] != what.when[2]:
                        continue
                    bank = self.image[record + what.of.at] if isinstance(what.of, Byte) else what.of
                    good = self.check(place, self.data.word(place), bank, what.past, of, target)
                if not good:
                    raise SystemExit(f"{kind} at {record:05X}: {field} leads elsewhere")

    # ---- the lists ----

    def way(self, thing):
        """(how a list is there, its bank or where its bytes are said, its bytes in the ROM)"""
        kind, walked = thing.kind, self.data.walked.get(thing.piece)
        size = thing.end - thing.first
        if kind == "list of list of animation_frame" and self.data.links.windows & set(range(thing.first, thing.end, 2)):
            return SETS, 0, size
        if kind.startswith("list of "):
            bank = self.bank_of(thing)
            return LINKS, BANK_OWN if bank == OWN else bank, size
        if kind == "map_strip":
            for at in range(thing.first, thing.end, 2):
                if not self.check(at, self.data.word(at), self.strip_bank(thing), 0, "u16", self.data.target(at, "u16", at)):
                    raise SystemExit(f"{thing.name}: its strips are of no bank")
            return STRIPS, 0, size
        if kind == "camera_check":
            return CHECKS, 0, size
        if kind == "path_step":
            return PATH, 0, self.path(thing) - thing.first
        if kind == "palette_effect_step":
            for record in range(thing.first, thing.end, thing.size):
                if self.image[record] == 0x82 and not self.check(record + 2, self.data.word(record + 2), OWN, 0, kind, self.data.link(
                        record, 2, self.data.shapes.of[kind][1]["again"][1], kind)):
                    raise SystemExit(f"{thing.name}: it goes on elsewhere")
            return STEPS, 0, size
        if kind in data_files.END_MARKS:
            self.record_links(thing)
            return MARKED, 0, size
        if kind not in ("u8", "s8", "u16", "s16"):
            self.record_links(thing)
            return PLAIN, 0, thing.count * thing.size
        if kind == "u8" and thing.table in data_files.FORMATS:
            return self.mixture(thing)
        if thing.name in data_names.TABLES:
            return OBJECTS, 0, size
        return PLAIN, 0, thing.count * thing.size

    def strip_bank(self, thing):
        return OWN

    def path(self, thing):
        """Where a path's steps end: what follows its mark is part of it, past the list's end too"""
        place = thing.first
        while place + 2 <= thing.end:
            if self.data.word(place) != 0xFFFF:
                place += 2
                continue
            for at in (place + 2, place + 4):
                if not self.check(at, self.data.word(at), OWN, 0, "path_step", self.data.target(at, "path_step", at)):
                    raise SystemExit(f"{thing.name}: it goes on elsewhere")
            place += 8
        return max(place, thing.end)

    def name_number(self, name):
        if name in self.variables:
            return self.variables[name]
        number, field = re.fullmatch(r"objects\[(\d+)\]\.(.+)", name).groups()
        return (int(number) + 1) << 8 | self.fields.index(field)      # (NAME_OF_FIELD)

    def mixture(self, thing):
        """A list of bytes with words and names in it: from its lines, each thing of theirs by what the ROM has there"""
        operations = {name: (number, takes.split()) for number, (name, takes) in data_names.OPERATIONS.get(thing.table, {}).items()}
        place, steps = thing.first, []          # [(what, how many)]

        def add(what, count):
            if steps and steps[-1][0] == what and what != "name":
                steps[-1][1] += count
            else:
                steps.append([what, count])

        def byte(value):
            nonlocal place
            if self.image[place] == value & 0xFF:
                add("copy", 1)
            elif value == 0:
                add("zero", 1)
            else:
                raise SystemExit(f"{thing.name}: {value} is not what is at {place:05X}")
            place += 1

        def word(text):
            nonlocal place
            if re.match(r"-?\d", text):
                if int(text, 0) & 0xFFFF != self.data.word(place):
                    raise SystemExit(f"{thing.name}: {text} is not what is at {place:05X}")
                add("words", 1)
            else:
                add("name", self.name_number(text))
            place += 2

        for line in self.data.lines(thing):
            items = re.findall(r'"[^"]*"|\S+', line)
            if items and items[0] in operations:
                number, takes = operations[items[0]]
                while self.image[place] != number:          # (an operation that is not there: the high byte of a height)
                    if operations_at(data_names.OPERATIONS[thing.table], self.image[place]) != "set_variable":
                        raise SystemExit(f"{thing.name}: what is at {place:05X} is not there")
                    add("skip", 4)
                    place += 4
                if items[0] == "set_variable":
                    while self.word_has_no_name(place + 1):
                        add("skip", 4)
                        place += 4
                byte(number)
                for kind, item in zip(takes, items[1:], strict=True):
                    if kind in ("u8", "s8"):
                        byte(int(item, 0))
                    else:
                        word(item)
                continue
            index = 0
            while index < len(items):
                item = items[index]
                if item[0] == '"':
                    for one in re.findall(r"\\x..|.", item[1:-1]):
                        byte(int(one[2:], 16) if len(one) == 4 else ord(one))
                elif item in ("cell", "word"):
                    index += 1
                    word(items[index])
                elif re.match(r"-?\d", item):
                    byte(int(item, 0))
                else:
                    word(item)
                index += 1
        # (a list of words of an odd size has the byte after it too)
        end = max(place, thing.end) if place - thing.end < 2 else thing.end
        if place != end:
            left = end - place
            if left % 4 or not all(self.word_has_no_name(at + 1) for at in range(place, end, 4)):
                raise SystemExit(f"{thing.name}: {left} bytes of it are not said")
            add("skip", left)
        if len(steps) == 1 and steps[0][0] == "copy":
            return PLAIN, 0, end - thing.first
        first = len(self.mixed)
        for what, count in steps:
            if what == "name":
                self.mixed += [MIXED_NAME, count & 0xFF, count >> 8]
                continue
            most = {"copy": COPY_MOST, "words": WORDS_MOST}.get(what, 0xFF)
            while count:
                part = min(count, most)
                self.mixed += {"copy": [part], "words": [MIXED_WORDS | part], "zero": [MIXED_ZEROS, part], "skip": [MIXED_SKIP, part]}[what]
                count -= part
        self.mixed.append(0)
        return MIXED, first, end - thing.first

    def word_has_no_name(self, place):
        return data_names.VARIABLES.get(self.data.word(place), "") is None

    # ---- the C ----

    def kinds(self):
        """The kinds of record that the lists are of, and of their parts: [(name, bytes, [fields])]"""
        names, work = [], [thing.kind for thing in self.things]
        for kind in work:
            if kind in names:
                continue
            names.append(kind)
            work += [of for _, value, _, of in self.data.of.kinds[kind] if value == "RECORD"]
        found = []
        for kind in names:
            fields = []
            plain = self.data.of.kinds[kind][0][0] == ""
            for field, value, many, of in self.data.of.kinds[kind]:
                if plain or kind in ("camera_check", "path_step", "palette_effect_step", "map_strip"):
                    break                       # (numbers, or its list's way says it all)
                if (kind, field) in data_names.PARTS:
                    whole, _ = data_names.PARTS[kind, field]
                    how = {"palette": "FROM_PALETTE", "number": "FROM_COLOUR", "palettes": "FROM_PALETTES"}[field]
                    fields.append((how, self.data.shapes.of[kind][1][whole][0]))
                    continue
                at, what = self.data.shapes.of[kind][1][field]
                if value == "RECORD":
                    fields.append(("FROM_RECORD", at))
                elif value != "LINK":
                    how = "FROM_OBJECT" if (kind, field) in data_names.FIELDS else \
                        "FROM_QUARTER" if (kind, field) in data_names.QUARTERS else "FROM_VALUE"
                    fields.append((how, at))
                elif isinstance(what, Self):
                    fields.append(("FROM_SELF", 0, 0, what.past))
                elif isinstance(what, Window):
                    fields.append(("FROM_WINDOW", what.at, BANK_OF_BYTE | what.bank))
                else:
                    bank = BANK_OWN if what.of == OWN else BANK_OF_BYTE | what.of.at if isinstance(what.of, Byte) else what.of
                    fields.append(("FROM_LINK", at, bank, what.past, *(what.when or ())))
            found.append((kind, self.size_of(kind), fields))
        return found

    def size_of(self, kind):
        return 2 if kind.startswith("list of ") else self.data.links.size(kind)

    def runs(self):
        """The lists one after another that are of one kind and there the same way: [(kind, way, bank, first, [bytes])]"""
        found = []
        for thing, (way, more, size) in zip(self.things, self.ways):
            last = found[-1] if found else None
            if last and last[:3] == [thing.kind, way, more] and way != MIXED and last[3] + sum(last[4]) == thing.first:
                last[4].append(size)
            else:
                found.append([thing.kind, way, more, thing.first, [size]])
        return found

    def edges(self):
        """The maps' edges: (the strips, the blocks, where of them the area's start), in the order data_files.py finds them"""
        found = []
        for strips, blocks, first in self.edge_order:
            found.append((self.number[id(strips)], self.number[id(blocks)], first))
        return found


def operations_at(operations, number):
    return operations[number][0] if number in operations else None


def rows(items, width=WIDTH):
    """Items of C one after another, in lines"""
    lines, line = [], "\t"
    for item in items:
        if len(line) + len(item) + 4 > width:
            lines.append(line.rstrip())
            line = "\t"
        line += item + ", "
    return "\n".join(lines + [line.rstrip()])


def songs_of(sound, where):
    """[(the header's place, its bank, its numbers)]"""
    import sound_music
    return sound_music.song_list(sound, where)


def song_spans(sound, header, bank, lengths, transpositions):
    """[(first, stop)] of every command, note and rest that a song's tracks can come to"""
    import sound_data_walk
    import sound_music
    starts = [sound_data_walk.place(bank, sound[header + 2 * track] | sound[header + 2 * track + 1] << 8)
              for track in range(sound_music.SONG_TRACKS)]
    spans = []
    for at in sound_music.Player(sound, starts, bank, lengths, transpositions).reached():
        if isinstance(at, int):
            byte = sound[at]
            spans.append((at, at + (1 + sound_music.held_length(sound[at + 1:at + 40]) if byte == 0xE5
                                    else sound_music.COMMAND_LENGTHS.get(byte, 1))))
    return spans


def write(path, layout, sound, settings):
    name = game_profile.SET
    kinds = layout.kinds()
    numbers = {kind: number for number, (kind, _, _) in enumerate(kinds)}
    runs = layout.runs()
    fields, sizes, lines = [], [], []
    for kind, size, parts in kinds:
        lines.append(f'\t{{ "{kind}", {size}, {len(fields)}, {len(parts)} }},')
        fields += parts
    text = f"""/**
 *    Name:        layout_{name}.c
 *    Description: where the ROM set {name} has the lists of the game's data: places, sizes and kinds, no value of the ROM
 *    Version:     0.1.0
 *    Created:     01-01-2027
 *    Modified:    01-01-2027
 *    Author:      Sebastian Toyos
 *
 *    license:BSD-3-Clause
 *    Written by tools/assets_layout.py, which says when to write it again; what each part is, rom_layout.h says.
 */
#include "rom_layout.h"

/* {len(kinds)} kinds: the C's name, the bytes one takes in the ROM, its first field and how many */
static const layout_kind kinds[] =
{{
""" + "\n".join(lines) + f"""
}};

/* their {len(fields)} fields, in the C's order */
static const layout_field fields[] =
{{
""" + rows("{ " + ", ".join(str(part) for part in field) + " }" for field in fields) + f"""
}};

/* {len(layout.things)} lists, in {len(runs)} runs of them one after another: their kind, how they are there, their bank (or where 'mixed'
   says them), the first one's place, and their sizes: the first of them in 'sizes' and how many */
static const layout_run runs[] =
{{
"""
    items = []
    for kind, way, more, first, run in runs:
        items.append(f"{{ {numbers[kind]}, {way}, {more}, 0x{first:05X}, {len(sizes)}, {len(run)} }}")
        sizes += run
    tables = sorted((name, layout.number[id(thing)]) for name, thing in layout.tables.items())
    edges = layout.edges()
    text += rows(items) + f"""
}};

/* the lists' sizes, in the ROM's bytes */
static const uint16_t sizes[] =
{{
{rows(str(size) for size in sizes)}
}};

/* what the lists of bytes that have words and names too are made of (rom_layout.h) */
static const uint8_t mixed[] =
{{
{rows(map(str, layout.mixed))}
}};

/* the links whose address leads to nothing */
static const uint32_t none[] =
{{
{rows([f"0x{at:05X}" for at in sorted(layout.none)] or ["0"])}
}};

/* what some maps show before their first strip: the strips' list, the blocks' and where in them the area's start */
static const layout_edge edges[] =
{{
{rows([f"{{ {strips}, {blocks}, {first} }}" for strips, blocks, first in edges] or ["{ 0, 0, 0 }"])}
}};

/* the lists that the C reads by name */
static const layout_name names[] =
{{
{rows(f'{{ "{name}", {number} }}' for name, number in tables)}
}};

/* the sound's: where each list is in the sound program, and how many bytes */
static const layout_sound_list sound_lists[] =
{{
{rows(f'{{ "{name}", "{kind}", 0x{first:04X}, {stop - first} }}' for name, kind, (first, stop) in sound["lists"])}
}};

/* its songs: where each one's tracks are said, its bank and its numbers */
static const layout_song songs[] =
{{
{rows(f"{{ 0x{header:05X}, {bank}, {len(numbers)}, {{ {', '.join(f'0x{FIRST_SONG + number:02X}' for number in numbers)} }} }}" for header, bank, numbers in sound["songs"])}
}};

/* what of the two programs these are in, and the edges' maps and blocks: what is kept of the player's ROM set */
static const layout_span program_spans[] =
{{
{rows(f"{{ 0x{first:05X}, {stop - first} }}" for first, stop in sound["program_spans"])}
}};

static const layout_span sound_spans[] =
{{
{rows(f"{{ 0x{first:05X}, {stop - first} }}" for first, stop in sound["sound_spans"])}
}};

#define COUNT(array) (sizeof(array) / sizeof((array)[0]))

const rom_layout layout_{name} =
{{
	kinds, COUNT(kinds), fields, runs, COUNT(runs), sizes, {len(layout.things)}, mixed, none, {len(layout.none)}, edges, {len(edges)}, names, COUNT(names),
	sound_lists, COUNT(sound_lists), songs, COUNT(songs), 0x{sound["samples"][0]:04X}, {sound["samples"][1]}, 0x{settings:05X},
	program_spans, COUNT(program_spans), sound_spans, COUNT(sound_spans)
}};
"""
    path.write_text(text, encoding="ascii", newline="\n")


def merged(places):
    """Places read, one by one or as (first, stop), as the least spans"""
    found = []
    for first, stop in sorted((max(first, 0), stop) for first, stop in places):
        if found and first <= found[-1][1]:
            found[-1][1] = max(found[-1][1], stop)
        else:
            found.append([first, stop])
    return found


def main():
    rom = game_profile.rom
    declared = data_files.Declared(game_profile.MERGED)
    found_set = rom.load_set(game_profile.ROM)
    image = rom.build_program(found_set)
    walk, pieces, known = extract_assets.read_program(image)
    there = {name for name, _, _, _ in pieces}
    wanted = set(declared.tables)
    if game_profile.VERSION:            # (those that a rule takes from it, or from one before it)
        version = list(rom.SETS).index(game_profile.SET)
        wanted = set().union(*(names for number, names in declared.of_rules.items() if number <= version))
    elif missing := wanted - there - set().union(*declared.of_rules.values()):
        raise SystemExit(f"data: the program has no {', '.join(sorted(missing))}")
    shapes = data_files.Shapes(game_profile.SYMBOLS)
    # (the edges in the order they are found, and what of the program they read)
    order, seen = [], []

    class Data(data_files.Data):
        def find_edge(self, strips, blocks, first):
            before = len(self.edges)
            super().find_edge(strips, blocks, first)
            if len(self.edges) > before:
                order.append((strips, blocks, first))
                place = strips.first - 2
                seen.append((place, place + 2))
                own = blocks.count // data_files.BLOCK - first // data_files.BLOCK
                for row in range(data_files.SCREEN_ROWS):
                    at = self.seen(strips.first, self.word(place) + 2 * (data_files.MAP_ROW * row + data_files.MAP_ROW - 1))
                    seen.append((at, at + 2))
                    number = self.word(at) & 0x3FF
                    if number >= own:
                        for byte in range(data_files.BLOCK):
                            one = self.seen(blocks.first, data_files.WINDOW + (blocks.first + first) % data_files.BANK + data_files.BLOCK * number + byte)
                            seen.append((one, one + 1))

    data = Data(image, pieces, declared, shapes, {name: kind for name, kind in declared.tables.items() if name in wanted & there}, known)
    edge_lists = {id(thing) for thing in data.edges.values()}
    for kind in data.things:
        data.things[kind] = [thing for thing in data.things[kind] if id(thing) not in edge_lists]
    tables = {name: data.at(data_files.sort_of(kind), data.links.named[name])[0] for name, kind in data.tables.items()}
    layout = Layout.__new__(Layout)
    layout.edge_order = order
    layout.__init__(data, tables)

    sound = rom.build_sound(found_set)
    source = (game_profile.MERGED / "sound" / "tables.c").read_text(encoding="utf-8")
    where = sound_data_assets.places(game_profile.SOUND_SYMBOLS)
    names = {**data_files.tables_in(source, "sound_tables"), **data_files.tables_in(source, "later_sound_tables")}
    lists = [(name, names[name], where[name]) for name in sorted(names) if name in where]
    songs = songs_of(sound, where)
    import sound_assets
    import sound_music
    samples = sound_assets.sample_table()
    coinages = int(re.search(r"^([0-9A-Fa-f]+)\s+table\s+coinages\b", game_profile.SYMBOLS.read_text(encoding="utf-8"), re.M)[1], 16)
    program_spans = [(thing.first, thing.first + size) for thing, (_, _, size) in zip(layout.things, layout.ways)] + seen + [(coinages, coinages + 16)]
    for thing, (way, _, _) in zip(layout.things, layout.ways):
        if way == STRIPS:                       # (the cells before its first strip and after its last)
            program_spans += [(thing.first - 2, thing.first), (thing.end, thing.end + 4)]
        if way == SETS:                         # (each set's table is found by a word of its bank)
            program_spans += [(at, at + 2) for place in range(thing.first, thing.end, 2) 
                              for at in [place_of(data_files.WINDOW + image[place + 1], image[place], place)]]
    lengths, transpositions, _ = sound_music.tables(sound, where)
    sound_spans = [span for _, _, span in lists] + [(samples[0], samples[0] + 8 * samples[1])]
    for header, bank, _ in songs:
        sound_spans.append((header, header + 2 * 12))
        sound_spans += song_spans(sound, header, bank, lengths, transpositions)
    out = game_profile.ROOT / "runtime" / "src" / f"layout_{game_profile.SET}.c"
    write(out, layout, {"lists": lists, "songs": songs, "samples": samples, "program_spans": merged(program_spans),
                        "sound_spans": merged(sound_spans)}, coinages)
    print(f"{out.name}: {len(layout.things)} lists of {len(layout.kinds())} kinds, {len(layout.mixed)} bytes of mixed ones, "
          f"{len(layout.none)} links to nothing, {len(order)} edges, {len(songs)} songs, {out.stat().st_size // 1024} KB")
    return 0


if __name__ == "__main__":
    sys.exit(main())
