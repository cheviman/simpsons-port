"""
Name:        data_assets.py
Description: the 053248 program's data in pieces, each by a name
Version:     0.2.0
Created:     06-11-2026
Modified:    01-01-2027
Author:      Sebastian Toyos

For tools/extract_assets.py. Every byte of the program that is not code is in a piece: what tools/data_walk.py walks (animations,
sprite lists, maps, tile blocks, palettes, texts, scripts...), the tables of code addresses the static analysis reads, the vectors, the
fill, and what nothing explains yet. A piece is one walked span, or a run of bytes of one class, named by the symbols.txt name it starts
at, else by what names it in the program (name_pieces): the function whose instructions name its place, the named piece that points at
it (an entry of a table by its index), the named piece it follows (its rest, its fill), the function whose code it is. The tables
that the game's C reads have these names; what the assets have is what those tables lead to (tools/data_files.py).
"""
import re
from collections import defaultdict

import game_profile

STRUCT_LINE = re.compile(r"struct\s+(\w+)\s+([0-9A-Fa-f]+)\b")
FIELD_LINE = re.compile(r"field\s+(\w+)\s+([0-9A-Fa-f]+)\s+\w+\s+([us](?:8|16))(?:\[([0-9A-Fa-f]*)\])?(?:\s+(\w+))?")
TABLE_LINE = re.compile(r"([0-9A-Fa-f]{6})\s+table\s+(\w+)\[(\d+)\]\s+(\w+)(?:\s+(\w+))?")
TYPE_SIZES = {"u8": 1, "s8": 1, "u16": 2, "s16": 2}


# ---- the addresses a piece has, which name others ----

def target_of(word, place):
    """The place a CPU address in a piece at 'place' names: its bank's in the window, the fixed program's above"""
    if word >= 0x8000:
        return 0x78000 + word - 0x8000
    if word >= 0x6000 and place < 0x78000:
        return place // 0x2000 * 0x2000 + word - 0x6000
    return None


def in_bank(word, bank):
    """The place a CPU address names with 'bank' in the window (the fixed program's above 8000)"""
    if word >= 0x8000:
        return 0x78000 + word - 0x8000
    if 0x6000 <= word < 0x8000:
        return bank * 0x2000 + word - 0x6000
    return None


# the kinds whose pieces are tables of CPU addresses, each in the piece's bank (or the fixed program)
POINTER_KINDS = {"animation table", "set index", "palette effects", "text table", "spawn list table",
                 "story script table", "map", "palette set table", "demo table", "tile picture table", "scene table"}
# the records with addresses, {kind: (a record's bytes, where each is, the bank of each: None, the piece's; a number; or ("byte", the byte of
# the record that says it))}
RECORD_KINDS = {
    "scene list": (4, (0,), ("byte", 2)),
    "palette sets": (5, (0,), 0x2D),
    "object setup": (6, (2,), None),
    "tile picture place": (5, (3,), ("byte", 0)),
    "demo": (12, (4, 6, 8, 10), 0x2C),
}
if "demo" in getattr(game_profile, "DATA_RECORDS", {}):        # (the versions of two seats)
    RECORD_KINDS["demo"] = (8, (4, 6), 0x2C)
# the walked kinds whose records are one of symbols.txt's structures, and those the walk gives what it reads without knowing its
# shape: one of symbols.txt's tables there is of its type
KIND_STRUCTS = {"spawn list": "spawn", "hit box": "hit_box", "object start": "story_object_start"}
GENERIC_KINDS = {"named table", "loaded table", "indexed table", "value", "record", "constant table"}
PATH_END = 0xFFFF


class Layouts:
    """symbols.txt's structures and tables: where each structure has a word that points at another, and {table place: (element type,
    count, points)}"""

    def __init__(self, symbols_path):
        lines = [line.split("#", 1)[0].strip() for line in symbols_path.read_text(encoding="utf-8").splitlines()]
        self.sizes, self.points = dict(TYPE_SIZES), defaultdict(list)
        ends = {}
        for line in lines:
            if match := STRUCT_LINE.match(line):
                self.sizes[match.group(1)] = int(match.group(2), 16)
        fields = defaultdict(list)
        for line in lines:
            if match := FIELD_LINE.match(line):
                struct, offset, kind, count, points = match.groups()
                fields[struct].append((int(offset, 16), kind, int(count, 16) if count else 1, points))
        for struct, found in fields.items():
            at = 0
            for offset, kind, count, points in sorted(found, key=lambda one: (one[0], one[1], one[2], one[3] or "")):
                if offset < at:             # (a field at a place another one covers: it names its first bytes)
                    continue
                self.points[struct] += [offset + 2 * index for index in range(count) if points and kind == "u16"]
                at = offset + TYPE_SIZES[kind] * count
            ends[struct] = at
        for struct, end in ends.items():
            if end > self.sizes.get(struct, 0):         # (an array that goes on past the record's end: not one of these)
                self.sizes.pop(struct, None)
        self.tables = {}
        for line in lines:
            if (match := TABLE_LINE.match(line)) and match.group(4) in self.sizes:
                place, _, count, kind, points = match.groups()
                self.tables[int(place, 16)] = (kind, int(count), points)


def addresses_in(data, place, kind, layouts):
    """The places that the addresses of a piece name, in their order"""
    def word(at):
        return data[at] << 8 | data[at + 1]

    def of_struct(struct):
        size = layouts.sizes[struct]
        return [target_of(word(first + at), place) for first in range(0, len(data) // size * size, size) for at in layouts.points[struct]]

    found = []
    if place in layouts.tables and kind in GENERIC_KINDS and len(data) == layouts.sizes[layouts.tables[place][0]] * layouts.tables[place][1]:
        of, _, points = layouts.tables[place]
        found = [target_of(word(at), place) for at in range(0, len(data), 2)] if of == "u16" and points else \
            [] if of in TYPE_SIZES else of_struct(of)
    elif KIND_STRUCTS.get(kind) in layouts.sizes:
        found = of_struct(KIND_STRUCTS[kind])
    elif kind == "object path":
        at = 0
        while at + 2 <= len(data) and word(at) != PATH_END:
            at += 2
        found = [target_of(word(at + 2), place), target_of(word(at + 4), place)] if at + 7 <= len(data) else []
    elif kind in POINTER_KINDS:
        found = [target_of(word(at), place) for at in range(0, len(data) - 1, 2)]
    elif kind in RECORD_KINDS:
        size, places, bank = RECORD_KINDS[kind]
        for first in range(0, len(data) // size * size, size):
            of = data[first + bank[1]] & 0x3F if isinstance(bank, tuple) else bank
            found += [target_of(word(first + at), place) if of is None else in_bank(word(first + at), of) for at in places]
    elif kind in ("animation", "unreached animation"):
        found = [target_of(word(at + 2), place) for at in range(0, len(data) // 4 * 4, 4)]
    return [target for target in found if target is not None]


# ---- the pieces ----

def pieces(image, code, walked, described, fill, names):
    """[(name, place, length, kind)] of every byte of the program that is not code"""
    found = []
    place = 0
    while place < len(image):
        if place in code:
            place += 1
            continue
        if place in walked:
            first, stop, kind = walked[place]
            stop = min(stop, len(image))
            # (a walked span that code or a name in its middle splits: its parts)
            end = place
            while end < stop and end not in code and (end == place or end not in names):
                end += 1
        else:
            kind = "described" if place in described else "fill" if place in fill else "unknown"
            end = place
            while end < len(image) and end not in code and end not in walked \
                    and ("described" if end in described else "fill" if end in fill else "unknown") == kind \
                    and (end == place or end not in names):
                end += 1
        name = names.get(place) or f"{kind.replace(' ', '_')}_{place:06X}"
        found.append((name, place, end - place, kind))
        place = end
    return found


# the word a piece's name ends with, after what names it (the function that reads it, the piece that points at it), by
# its kind; any other kind by its own words
ROLES = {"sprite list": "sprites", "unreached animation": "animation", "animation table": "animations",
         "map strip": "strip", "unreached map": "map", "loaded table": "table", "indexed table": "table",
         "constant table": "table", "hit box": "box", "described": "data", "unknown": "data"}
# the kinds of piece that are tables of addresses or records, whose pointers name what they point at by entry
ENTRY_KINDS = {"animation table", "set index", "animation sets", "scene list", "scene table", "text table",
               "tile picture table", "spawn list table", "story script table", "palette set table", "demo table",
               "path starts", "loaded table", "indexed table", "constant table", "described", "palette sets",
               "layer mode list", "map"}


def role(kind):
    return ROLES.get(kind, re.sub(r"[^a-z0-9]+", "_", kind.lower()).strip("_"))


def name_pieces(found, provisional, references, readers, taken, function_at):
    """Names for the pieces symbols.txt and the walks do not name ('provisional': their indexes), by what names them in
    the program, as TMNT's data_assets does: the function whose instructions name the piece's place ('readers'), else
    the named piece that points at it ('references': (holder index, n-th pointer of the holder, target place)), an
    entry of a table by its index, taken again until nothing more gets a name; then a piece right after a named one,
    which nothing else names, as that one's rest (fill: its fill); the code an engine reads as data by its function;
    none by its place where anything names it. Returns {index: name}"""
    used = set(taken) | {found[index][0] for index in range(len(found)) if index not in provisional}
    names = {}

    def unique(name):
        name = re.sub(r"[^A-Za-z0-9_]+", "_", name).strip("_")
        candidate, count = name, 1
        while candidate in used:
            count += 1
            candidate = f"{name}_{count}"
        used.add(candidate)
        return candidate

    def current(index):
        return names.get(index) if index in provisional else found[index][0]

    by_place = {found[index][1]: index for index in range(len(found))}
    for index in sorted(provisional):
        _, place, _, kind = found[index]
        if readers.get(place):
            names[index] = unique(f"{sorted(readers[place])[0]}_{role(kind)}")
    pointed = defaultdict(list)    # target index -> [(holder index, n)]
    for holder, number, target in references:
        if target in by_place and by_place[target] != holder:
            pointed[by_place[target]].append((holder, number))
    changed = True
    while changed:
        changed = False
        for index in sorted(provisional):
            if index in names:
                continue
            for holder, number in sorted(pointed.get(index, ())):
                holder_name = current(holder)
                if holder_name is None:
                    continue
                holder_kind = found[holder][3]
                suffix = str(number) if holder_kind in ENTRY_KINDS else role(found[index][3])
                names[index] = unique(f"{holder_name}_{suffix}")
                changed = True
                break
    rest_of = {}    # index -> the named piece a run of rests follows
    for index in sorted(provisional):
        if index in names or index == 0:
            continue
        before = rest_of.get(index - 1) or current(index - 1)
        if before is not None and found[index - 1][1] + found[index - 1][2] == found[index][1]:
            rest_of[index] = before
            names[index] = unique(f"{before}_{'fill' if found[index][3] == 'fill' else 'rest'}")
    for index in sorted(provisional):
        if index not in names:
            _, place, _, kind = found[index]
            owner = function_at(place) if function_at is not None else None
            names[index] = unique(f"{owner}_{role(kind)}" if owner else f"{role(kind)}_{place:06X}")
    return names


def named(image, code, walk_spans, described, fill, names, layouts, readers, taken, function_at):
    """[(name, place, length, walked kind)] of every piece of the program's data"""
    walked = {place: (first, stop, kind) for first, (stop, kind) in walk_spans.items() for place in range(first, stop)}
    found = pieces(image, code, walked, described, fill, names)
    provisional = {index for index, (_, place, _, _) in enumerate(found) if place not in names}
    references = [(index, number, target) for index, (_, place, length, kind) in enumerate(found)
                  for number, target in enumerate(addresses_in(image[place:place + length], place, kind, layouts))]
    given = name_pieces(found, provisional, references, readers, taken, function_at)
    return [(given.get(index, name), place, length, kind) for index, (name, place, length, kind) in enumerate(found)]
