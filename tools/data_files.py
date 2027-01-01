# license:BSD-3-Clause
# copyright-holders:Sebastian Toyos
"""
Name:        data_files.py
Description: the game's data as files by subject: each table, record, list and text by its name, its values as values
Version:     0.1.0
Created:     01-01-2027
Modified:    01-01-2027
Author:      Sebastian Toyos

For tools/extract_assets.py, which writes them into assets/data. What is written is what the game's C reads: from each of its tables
(src/table.c says their names, what each is made of and the fields of each kind of record) to what they lead to, and nothing else of
the program. Where a value is in the original is what tools/data_records.py and symbols.txt say; the files say nothing of it. They are:

  data/data.txt    the files there are, a name a line
  data/NAME.txt    a file of a subject: what the kinds of record it has are made of, then its sections

  # ...                     a comment
  record KIND FIELD...      the fields of a kind of record, by the names the C has for them, in the order the file gives their
                            values. A field with several values, or that is a record of its own, takes them all one after another
  operation NAME NUMBER TYPE...   an operation of the file's scripts: its number there and what it takes
  [NAME] KIND               a section: a thing by its name, and what it is a list of: u8, s8, u16, s16, a kind of record, or
                            "list of KIND", names of others. Its values follow, as many as they are, in as many lines as wanted:
    12  -3  0x1F            numbers
    #RRGGBB  #RRGGBB+       a colour (5 bits a component: the low 3 of each are 0), '+' one that is marked
    callers                 an object of the game's: its number, or the one that the function is given
    NAME  NAME+N  -         what leads to others: a section's name, or from its Nth value on; or nothing
  and in a list of bytes, a text or a script, also:
    "TEXT"                  its characters ('@' a space), \\xNN any other
    cell N, word N          a number of two bytes: where a text goes on the screen, by its cell; any other
    stage_cue               a variable of the game's (tools/data_names.py)
    NAME VALUE...           an operation of the file's, and what it takes
"""
import re
from bisect import bisect_right
from collections import defaultdict

import data_names
import data_records
from data_links import Links
from data_records import Self, Table, Window

# the walked kinds of piece whose subject is their own; any other is of the part of the game that reads it
SUBJECTS = {
    "animation": "animations", "unreached animation": "animations", "animation table": "animations", "set index": "animations",
    "animation sets": "animations", "sprite list": "sprite_lists",
    "map": "maps", "map strip": "maps", "unreached map": "maps", "scene list": "maps", "scene table": "maps", "layer mode list": "maps",
    "map edge row": "maps", "tile blocks": "tile_blocks", "unused blocks": "tile_blocks", "block tile flags": "tile_blocks",
    "edge block": "tile_blocks", "palettes": "palettes", "unused palettes": "palettes", "palette sets": "palettes",
    "palette set table": "palettes", "palette effect": "palette_effects", "palette effects": "palette_effects", "text": "texts",
    "text table": "texts", "profile text": "texts", "test mode text": "texts", "test mode page": "texts", "tile picture": "screens",
    "tile picture place": "screens", "tile picture table": "screens", "spawn list": "spawns", "spawn list table": "spawns",
    "story script": "stories", "story script table": "stories", "demo": "demos", "demo inputs": "demos", "demo table": "demos",
}
TITLES = {
    "animations": "the objects' animations: the sets by kind, each set's animations, their frames and the sprites of each",
    "sprite_lists": "the sprites of each frame of the animations",
    "maps": "the background layers' maps: by scene and area, strips of 256 pixels of 8 blocks a row",
    "tile_blocks": "the blocks the maps are made of: the colour, the floor's pattern and 4 by 4 tiles",
    "palettes": "the colours each scene loads, 16 a palette",
    "palette_effects": "the colours that change: each effect's steps",
    "texts": "the texts, by the cells they go to",
    "screens": "the pictures of tiles",
    "spawns": "who comes in along each stage, and where",
    "stories": "the scripts of the scenes between the stages, and of their objects",
    "demos": "the attract mode's recorded plays",
    "object_scripts": "the scripts of the objects that move by one",
}
# the numbers written in hex: a bit, a tile, a picture or a sound is not a quantity
HEX = re.compile(r"(^|_)(code|attributes?|flags?|tiles?|cell|address|destination|sound|music|bits?|mask)(_|\d|$)")
VALUE_BYTES = {"U8": 1, "S8": 1, "U16": 2, "S16": 2}
TEXT_MARKS = {"text": (0x2F, 0x23)}
# the lists of bytes that are more than numbers, by the table that leads to them
FORMATS = {"game_texts": "text", "staff_roll_titles": "text", "staff_roll_names": "text", "bonus_time_text": "text",
           **{f"stage_{stage}_title_text": "text" for stage in range(1, 9)}, "test_mode_texts": "page", "test_mode_words": "page",
           "profile_texts": "profile", "story_scripts": "script", "scripted_object_scripts": "script", "gauge_pictures": "cells",
           "name_entry_pictures": "cells", "absent_player_blanks": "blank", "story_scene_settings": "words",
           "bonus_result_text": "result", "bonus_result_player_text": "result", "bonus_result_no_points_text": "result",
           "continue_digit_pictures": "picture", "continue_count_blank_picture": "picture"}
END_MARKS = {"let_out": 0x7F, "door_release": 0xFF}       # the records whose lists end with one of only its first byte, this one
FILL = 0xFF                        # what the program's memory has where nothing was put
BLOCK = 18                         # a block's bytes: its colour, its pattern and its tiles
MAP_ROW = 8
BANK = 0x2000                      # the program's data come in sets of so many bytes
STRIPS_BEFORE, STRIPS_AFTER, TEXT_CELLS = 1, 2, 0x800
SCREEN_ROWS = 8                    # the rows of blocks of a map that are on the screen's height
WINDOW, ALWAYS_THERE = 0x6000, 0x78000      # where the program sees the bank it has chosen, and the last four, which it always sees after it


FIELD_NAMES = {"list": "sprites"}


class DataError(SystemExit):
    def __init__(self, text):
        super().__init__(f"data: {text}")


# ---- what the C reads ----

def kinds_in(text):
    """{kind: [(field, its value, how many, the kind it is a record of or leads to)]} of the C's array of the kinds of record"""
    arrays = {name: [(field, value, int(many), of) for field, value, many, of in re.findall(
        r'\{ "([^"]*)", (?:offsetof\([^)]*\)|0), VALUE_(\w+), (\d+), (\w+) \}', body)]
        for name, body in re.findall(r"^static const game_field (\w+)_fields\[\] =\s*\{(.*?)\};", text, re.M | re.S)}
    rows = re.findall(r'^\t\{ "([^"]+)", sizeof\([^)]*\), (\w+)_fields, \d+ \},$', text, re.M)
    names = {array.upper(): name for name, array in rows}
    if not rows:
        raise DataError("the C does not say what its records are made of: it is an older one")
    return {name: [(field, value, many, names.get(of)) for field, value, many, of in arrays[array]] for name, array in rows}


def tables_in(text, array):
    """{table: the name of its kind} of one of the C's arrays of the tables it reads"""
    body = re.search(rf"^const \w+ {array}\[\] =\n\{{\n(.*?)^\}};", text, re.M | re.S)[1]
    names = {array.upper(): name for name, array in re.findall(r'^\t\{ "([^"]+)", sizeof\([^)]*\), (\w+)_fields, \d+ \},$', text, re.M)}
    return {name: names[kind] for name, kind in re.findall(r'^\t\{ "(\w+)", &\w+_data, (?:\d+, )?(\w+) \},$', body, re.M)}


class Declared:
    """src/table.c's tables and kinds of record, and which part of the game reads each table"""

    def __init__(self, source):
        table = (source / "table.c").read_text(encoding="utf-8")
        self.kinds, self.tables = kinds_in(table), tables_in(table, "game_tables")
        self.of_rules = defaultdict(set)        # {a version's number: the tables that a rule takes from it}
        for name, version in re.findall(r'^\t\{ "(\w+)", offsetof\([^)]*\), offsetof\([^)]*\), (\d) \},$', table, re.M):
            self.of_rules[int(version)].add(name)
        self.part = {}
        for path in sorted(source.rglob("*.c")):
            part = path.relative_to(source).parts[0]
            if path.name != "table.c" and part != path.name:
                for word in re.findall(r"\w+", path.read_text(encoding="utf-8")):
                    if word in self.tables:
                        self.part.setdefault(word, part)


# ---- where the original has each ----

def declared(declaration):
    """(its type, its name) of a part's declaration"""
    kind, name = re.match(r"(?:const )?(?:struct )?(\w+) \**(\w+)", declaration).groups()
    return kind, name


class Shapes:
    """Each record's fields in the program: {kind: (its bytes, {the C's name of a field: (where, what data_records.py says it is)})}"""

    def __init__(self, symbols):
        text = "\n".join(line.split("#", 1)[0] for line in symbols.read_text(encoding="utf-8").splitlines())
        fields = defaultdict(dict)
        for struct, at, name in re.findall(r"^field\s+(\w+)\s+([0-9A-Fa-f]+)\s+(\w+)\s+[us](?:8|16)", text, re.M):
            fields[struct][name] = int(at, 16), None
        self.of = {struct: (int(size, 16), fields[struct]) for struct, size in re.findall(r"^struct\s+(\w+)\s+([0-9A-Fa-f]+)\b", text, re.M)}
        for struct, lines in {**data_records.BYTES, **data_records.SHAPES}.items():
            at, found = 0, {}
            for line in lines:
                kind, name = declared(line)
                found[name] = at, None
                size = {"uint8_t": 1, "int8_t": 1, "uint16_t": 2, "int16_t": 2}.get(kind) or self.of[kind][0]
                for count in re.findall(r"\[(\d+)\]", line):
                    size *= int(count)
                at += size
            self.of[struct] = at, found
        for struct, (size, parts) in data_records.RECORDS.items():
            self.of[struct] = size, {declared(line)[1]: (at, what) for line, at, what in parts}

    def sizes(self):
        return {struct: size for struct, (size, _) in self.of.items()}


class Thing:
    """A list of one kind, from a place of the program on: what becomes a section"""

    def __init__(self, kind, size, first, end):
        self.kind, self.size, self.first, self.end = kind, size, first, end
        self.name = self.table = self.piece = None
        self.more = []                  # (the lines that it has after its own)

    @property
    def count(self):
        return (self.end - self.first) // self.size


def sort_of(kind):
    """What the C calls a kind of data_records.py"""
    if kind == "animation_set":                     # (a bank and a place where the address is: the C has what that leads to)
        return "list of list of animation_frame"
    return "list of " + sort_of(kind.kind) if isinstance(kind, Table) else kind


class Data:
    """image: the program's bytes; pieces: [(name, place, length, walked kind)]; of: the C's Declared; tables: those to write, {name:
    kind}; known: the names of pieces that are somebody's, and not only of what leads to them"""

    def __init__(self, image, pieces, of, shapes, tables, known):
        self.image, self.of, self.shapes = image, of, shapes
        self.walked = {place: kind for _, place, _, kind in pieces}
        self.known = known
        self.links = Links(image, [(name, place, length) for name, place, length, _ in pieces], shapes.sizes(), self.not_of)
        self.tables = {name: data_records.TABLES.get(name, kind) for name, kind in tables.items()}
        for name, kind in tables.items():
            if sort_of(self.tables[name]) != kind:
                raise DataError(f"the C has {name} as {kind}, tools/data_records.py as {sort_of(self.tables[name])}")
        self.links.run(self.tables)
        for at in self.links.windows:
            self.links.found[at] = self.links.found[self.links.found[at]]
        self.things = defaultdict(list)             # {sort: [Thing], by place}
        self.find_lists()
        self.find_effects()
        self.find_marked()
        self.find_rest()
        for things in self.things.values():
            things.sort(key=lambda thing: thing.first)
        self.name_all()
        self.end_blocks()
        self.find_edges()

    def not_of(self, place, kind):
        """A list of a scene has a map more, which is of no area: it leads to the middle of other data"""
        return kind == "map_strip" and "map" not in self.walked.get(place, "")

    # ---- the lists ----

    def find_lists(self):
        """The lists whose records lead to others: as many as the links were followed in, one after another"""
        places = defaultdict(set)
        for place, kinds in self.links.kinds.items():
            for kind in kinds:
                if isinstance(kind, Table) or kind in data_records.RECORDS:
                    places[sort_of(kind), self.links.size(kind), self.links.piece(place)[0]].add(place)
        for (kind, size, _), found in places.items():
            thing = None
            for place in sorted(found):
                if thing is not None and place == thing.end and (place, self.kind_there(place, kind)) not in self.links.many:
                    thing.end += size
                else:
                    thing = Thing(kind, size, place, place + size)
                    self.things[kind].append(thing)

    def find_effects(self):
        """The steps of the palettes' effects: from the stop mark that a reversed effect runs back into to the command that ends them"""
        effects, size = sorted({effect.first + effect.size * number for effect in self.things["palette_effect"]
                                for number in range(effect.count)}), 4
        self.things["palette_effect_step"] = []
        for first in effects:
            end, command = first + size, 0
            while not (command in (0x80, 0x81) or command == 0x82 and self.byte(end - size + 1) == 0xFF):
                command = self.byte(end)
                end += size
            self.things["palette_effect_step"].append(Thing("palette_effect_step", size, first, end))

    def find_marked(self):
        """The lists that a mark ends, which may be all there is of one"""
        for kind, mark in END_MARKS.items():
            size, self.things[kind] = self.links.size(kind), []
            for first in sorted(place for place, kinds in self.links.starts_of.items() if kind in kinds):
                end = first
                while self.byte(end) != mark:
                    end += size
                if not any(first < thing.end - 1 and (first - thing.first) % size == 0 for thing in self.things[kind]):
                    self.things[kind].append(Thing(kind, size, first, end + 1))

    def kind_there(self, place, sort):
        return next(kind for kind in self.links.kinds[place] if sort_of(kind) == sort)

    def find_rest(self):
        """The others: from where something leads to one, or a table is, to the end of its piece or to what starts there of another
        kind; or as many as what leads to it takes"""
        starts = sorted(self.links.starts_of)
        spans = defaultdict(list)
        for place, kinds in self.links.starts_of.items():
            for kind in kinds:
                if kind == "table" or kind in data_records.RECORDS or kind in END_MARKS:
                    continue
                size, (first, length, name) = self.links.size(kind), self.links.piece(place)
                end = first + length
                after = bisect_right(starts, place)
                while after < len(starts) and starts[after] < end:
                    if self.links.starts_of[starts[after]] - {kind}:
                        end = starts[after]
                        break
                    after += 1
                else:
                    end = self.with_rest(name, end)
                many = max((end - place) // size, self.links.many.get((place, kind), 0), 1)
                if (place, kind) in self.links.many and name not in self.tables:
                    many = self.links.many[place, kind]
                many = data_records.COUNTS.get(name) or max(many, data_records.READ_TO.get(name, 0))
                spans[kind, size].append((place, place + size * many))
        tables = {self.links.named[name] for name in self.tables}
        for (kind, size), found in spans.items():
            open_ones = []                          # (those that the next may be a part of)
            for first, end in sorted(found):
                open_ones = [thing for thing in open_ones if thing.end > first]
                thing = next((thing for thing in open_ones if (first - thing.first) % size == 0), None)
                if thing is None or first in tables and first != thing.first:     # (a table is a list of its own)
                    thing = Thing(kind, size, first, end)
                    open_ones.insert(0, thing)
                    self.things[kind].append(thing)
                thing.end = max(thing.end, end)

    def with_rest(self, name, end):
        """The end of a piece with those after it that nothing leads to, and that only are its rest (data_assets.name_pieces)"""
        while True:
            after = self.links.piece(end)
            if after is None or after[0] != end or end in self.links.starts_of or not re.fullmatch(name + r"_rest(_\d+)?", after[2]):
                return end
            end += after[1]

    def at(self, kind, place):
        """(the list of a kind that a place is in, which of its records it is), or None"""
        things = self.things[kind]
        for index in range(bisect_right(things, place, key=lambda thing: thing.first) - 1, -1, -1):
            thing = things[index]                   # (the nearest before it: a table may be inside another list)
            if place < thing.end and (place - thing.first) % thing.size == 0:
                return thing, (place - thing.first) // thing.size
            if place - thing.first > BANK:
                break
        return None

    # ---- their names ----

    def name_all(self):
        """Every list by a name: a table's own; the piece's it starts; or what leads to it, its record and its field. And the table
        that each comes from"""
        work = []
        for name, kind in self.tables.items():
            found = self.at(sort_of(kind), self.links.named[name])
            if found is None or found[1]:
                raise DataError(f"the table {name} is no list of its own")
            thing = found[0]
            if thing.name is not None:
                raise DataError(f"the tables {thing.name} and {name} are one list")
            thing.name = thing.table = name
            thing.piece = self.links.named[name]
            work.append(thing)
        used = {thing.name for thing in work}
        self.order = list(work)
        while work:
            holder = work.pop(0)
            for number in range(holder.count):
                for field, target in self.leads(holder, number):
                    if target is None or target[0].name is not None:
                        continue
                    thing = target[0]
                    piece = self.links.piece(thing.first)
                    name = piece[2] if piece[0] == thing.first and piece[2] in self.known and piece[2] not in self.tables else None
                    if name is None or name in used:
                        name = holder.name + (f"_{number}" if holder.count > 1 else "") + (f"_{FIELD_NAMES.get(field, field)}" if field else "")
                    base, count = name, 1
                    while name in used:
                        count += 1
                        name = f"{base}_{count}"
                    used.add(name)
                    thing.name, thing.table, thing.piece = name, holder.table, piece[0]
                    self.order.append(thing)
                    work.append(thing)

    def end_blocks(self):
        """A scene's blocks end with the last that is one: what fills the program's memory after it is not"""
        for thing in self.things["u8"]:
            if self.walked.get(thing.piece) == "tile blocks":
                thing.end -= thing.count % BLOCK
                while thing.count > BLOCK and set(self.image[thing.end - BLOCK:thing.end]) == {FILL}:
                    thing.end -= BLOCK

    def find_edges(self):
        """What a map shows before its first strip. As some scenes begin the camera is a few pixels before their map, and for a frame the game
        draws the last column of a strip that there is not: where the strips' list would have it, what the program has is no strip. It is
        seen, so it is here as one: the blocks of that column, and those that the scene does not have after the scene's"""
        self.edges = {}                 # {a list of strips: the cells of the one before it}
        for layer in ("a", "a_high", "b", "b_high"):
            maps, blocks = (self.at(f"list of {what}_area", self.links.named[f"{what}_scenes_{layer}"]) for what in ("map", "block"))
            if maps is None or blocks is None:      # (another version's, which has only what is other there)
                continue
            maps, blocks = maps[0], blocks[0]
            for scene in range(min(maps.count, blocks.count)):
                areas, sets = (self.target(one.first + 2 * scene, kind, one.first) for one, kind in ((maps, "map_area"), (blocks, "block_area")))
                if areas is None or sets is None:
                    continue
                for area in range(min(areas[0].count - areas[1], sets[0].count - sets[1])):
                    strips, scene_blocks = (next(self.leads(one, first + area))[1] for one, first in (areas, sets))
                    if strips and scene_blocks and strips[0] not in self.edges:
                        self.find_edge(strips[0], *scene_blocks)

    def find_edge(self, strips, blocks, first):
        place = strips.first - 2
        if place // BANK != strips.first // BANK or self.word(place) < WINDOW:
            return
        own = blocks.count // BLOCK - first // BLOCK
        edge = Thing("u16", 2, 0, 0)
        edge.name, edge.table, edge.piece = f"{strips.name}_before", strips.table, strips.piece
        for row in range(SCREEN_ROWS):
            number = self.seen_word(strips.first, self.word(place) + 2 * (MAP_ROW * row + MAP_ROW - 1)) & 0x3FF
            if number >= own:
                at = WINDOW + (blocks.first + first) % BANK + BLOCK * number
                blocks.more.append(" ".join(str(self.image[self.seen(blocks.first, at + byte)]) for byte in range(BLOCK)))
                number = own + len(blocks.more) - 1
            edge.more.append("0 " * (MAP_ROW - 1) + str(number))
        self.edges[strips] = edge
        self.order.append(edge)

    def seen(self, near, address):
        """Where in the program is what it sees at an address while it reads one of its banks"""
        if address >= WINDOW + BANK:
            return ALWAYS_THERE + address - WINDOW - BANK
        return near // BANK * BANK + address - WINDOW

    def seen_word(self, near, address):
        return self.word(self.seen(near, address))

    def leads(self, holder, number):
        """(the field, what it leads to, or None) of each link of a record"""
        record = holder.first + holder.size * number
        if holder.kind.startswith("list of "):
            yield "", self.target(record, holder.kind[len("list of "):], record)
            return
        if holder.kind not in data_records.RECORDS:
            return
        for field, value, many, of in self.of.kinds[holder.kind]:
            if value != "LINK":
                continue
            at, what = self.shapes.of[holder.kind][1][field]
            for index in range(many):
                name = f"{field}_{index}" if many > 1 else field
                yield name, self.link(record, at + 2 * index, what, of)

    def link(self, record, at, what, of):
        if isinstance(what, Self):
            return self.at(of, record + what.past)
        past = 0 if isinstance(what, Window) else what.past
        when = None if isinstance(what, Window) else what.when
        if when is not None and self.image[record + when[0]] & when[1] != when[2]:
            return None
        return self.target(record + at, of, record, past)

    def target(self, at, of, record, past=0):
        place = self.links.found.get(at)
        if place is None:
            return None
        found = self.at(of, place + past)
        if found is None:
            raise DataError(f"{self.links.piece(record)[2]}: what leads to {of} leads to none")
        return found

    # ---- their values ----

    def byte(self, place):
        return self.image[place]

    def word(self, place):
        return self.image[place] << 8 | self.image[place + 1]

    @staticmethod
    def named(target):
        if target is None:
            return "-"
        thing, number = target
        if thing.kind == "map_strip":
            number += STRIPS_BEFORE
        return thing.name + (f"+{number}" if number else "")

    @staticmethod
    def signed(value, bits):
        return value - (1 << bits) if value >> bits - 1 else value

    def number(self, value, place, name):
        """A value of one or two bytes as the files have it"""
        found, size = (self.word if value[1:] == "16" else self.byte)(place), VALUE_BYTES[value]
        if value == "U16" and name in ("colour", "colours"):
            return colour(found)
        if HEX.search(name):
            return f"0x{found:0{2 * size}X}"
        return str(self.signed(found, 8 * size) if value[0] == "S" else found)

    def values(self, kind, record, number=0):
        """[[a record's values], a field of several or a record of its own by itself]"""
        out, line = [], []
        for field, value, many, of in self.of.kinds[kind]:
            if (kind, field) in data_names.PARTS:
                whole, part = data_names.PARTS[kind, field]
                line.append(str(part(self.word(record + self.shapes.of[kind][1][whole][0]))))
                continue
            at, what = self.shapes.of[kind][1][field]
            if value == "RECORD":
                size = self.shapes.of[of][0]
                inside = [self.values(of, record + at + size * index) for index in range(many)]
                if many == 1:
                    line += [item for part in inside[0] for item in part]
                else:
                    out += [line] * bool(line) + [[item for part in one for item in part] for one in inside]
                    line = []
            elif value == "LINK":
                line += [self.named(self.link(record, at + 2 * index, what, of)) for index in range(many)]
            elif (kind, field) in data_names.FIELDS:
                line.append(data_names.object_of(self.word(record + at)))
            elif (kind, field) in data_names.QUARTERS:
                line.append(str(4 * self.byte(record + at) // data_names.OBJECT_BYTES))
            else:
                found = [self.number(value, record + at + VALUE_BYTES[value] * index, field) for index in range(many)]
                if many > 8:
                    out += [line] * bool(line) + [found[first:first + 8] for first in range(0, many, 8)]
                    line = []
                else:
                    line += found
        return out + [line] * bool(line)

    def lines(self, thing):
        """A list's values, in lines"""
        kind, walked = thing.kind, self.walked.get(thing.piece)
        if kind.startswith("list of "):
            return [self.named(self.target(place, kind[len("list of "):], place)) for place in range(thing.first, thing.end, 2)]
        if kind == "map_strip":
            return self.strips(thing)
        if kind == "camera_check":
            return self.camera_checks(thing)
        if kind == "path_step":
            return self.path_steps(thing)
        if kind == "palette_effect_step":
            return self.effect_steps(thing)
        if kind not in ("u8", "s8", "u16", "s16"):
            lines = [" ".join(line) for number in range(thing.count) for line in self.values(kind, thing.first + thing.size * number)]
            return lines + ([self.end_mark(thing)] if kind in END_MARKS else [])
        if kind == "u8" and thing.table in FORMATS:
            return getattr(self, "bytes_" + FORMATS[thing.table])(thing)
        name = "colours" if walked in ("palettes", "unused palettes") else "" if thing.count > 64 else thing.name
        many = BLOCK if walked == "tile blocks" else MAP_ROW if walked == "map strip" else 16
        if thing.name in data_names.TABLES:
            found = [data_names.object_of(self.word(place)) for place in range(thing.first, thing.end, 2)]
        else:
            found = [self.number(kind.upper(), place, name) for place in range(thing.first, thing.end, thing.size)]
        return [" ".join(found[first:first + many]) for first in range(0, len(found), many)]

    def end_mark(self, thing):
        """The record that ends a list, which is only its first byte"""
        line = self.values(thing.kind, thing.end - 1)[0]
        return " ".join([line[0]] + ["0"] * (len(line) - 1))

    def strips(self, thing):
        """A map's strips, and what the game finds where it has none, one before the first and two after the last: the camera is over less
        than a strip of it at its ends. That is the colours of the text layer's tiles, from a cell of it on"""
        def past(place):
            word = self.word(place) if place // BANK == thing.first // BANK else 0
            return f"- {word if word < TEXT_CELLS else 0}"

        before = [f"{self.edges[thing].name} 0"] if thing in self.edges else [past(thing.first - 2)]
        return before \
            + [self.named(self.target(place, "u16", place)) + " 0" for place in range(thing.first, thing.end, 2)] \
            + [past(thing.end + 2 * number) for number in range(STRIPS_AFTER)]

    def camera_checks(self, thing):
        """A rule's figure is a place or how much of the other move it takes, by the rule (src/stages/scroll.c)"""
        lines = []
        for number, record in enumerate(range(thing.first, thing.end, thing.size)):
            follows = number % 4 < 2 and self.byte(record) in (3, 4)
            place = 0 if follows else self.signed(self.word(record + 1), 16)
            lines.append(f"{self.byte(record)} {place} {self.byte(record + 1) if follows else 0}")
        return lines

    def path_steps(self, thing):
        """A path's steps; and after its end where it goes back to, the path after it and how many times"""
        lines, place = [], thing.first
        while place + 2 <= thing.end:
            if self.word(place) != 0xFFFF:
                lines.append(f"{self.signed(self.byte(place), 8)} {self.byte(place + 1)} -")
                place += 2
                continue
            lines.append("-1 255 -")
            lines += [f"0 0 {self.named(self.target(at, 'path_step', at))}" for at in (place + 2, place + 4)]
            lines.append(f"{self.signed(self.byte(place + 6), 8)} 0 -")
            place += 8
        return lines

    def effect_steps(self, thing):
        """A palette effect's steps (the C's PALETTE_EFFECT_): 0 and the colour it sets, or its commands: 1 stop, 2 run backward, 3 repeat"""
        lines = []
        for record in range(thing.first, thing.end, thing.size):
            command, again = self.byte(record), "-"
            if command & 0x80:
                if command == 0x82:
                    again = self.named(self.link(record, 2, self.shapes.of[thing.kind][1]["again"][1], thing.kind))
                lines.append(f"{command - 0x7F} 0 0 #000000 {self.byte(record + 1) if command == 0x82 else 0} {again}")
            else:
                place = self.word(record)
                lines.append(f"0 {place // 32 % data_names.PALETTES} {place // 2 % data_names.COLOURS} {colour(self.word(record + 2))} 0 -")
        return lines

    # (the lists of bytes that are more than numbers)

    def raw(self, first, end, many=16):
        return [" ".join(map(str, self.image[at:min(at + many, end)])) for at in range(first, end, many)]

    def bytes_text(self, thing):
        """Cells and the characters that go from there on; '/' another cell, '#' the end"""
        lines, place = [], thing.first
        while place + 2 < thing.end:
            stop = place + 2
            while stop < thing.end and self.byte(stop) not in (0x2F, 0x23):
                stop += 1
            stop = min(stop + 1, thing.end)
            lines.append(f"cell 0x{self.word(place):04X} {characters(self.image[place + 2:stop])}")
            place = stop
            if self.byte(stop - 1) == 0x23:
                break
        return lines + self.raw(place, thing.end)

    def bytes_page(self, thing):
        """A text of the test mode: characters, rows and columns to go on at, commands; and after its end a page has its menu: its
        length, its cursor's variable and its lines, each a cell and the page it leads to"""
        lines, place, run = [], thing.first, thing.first

        def add(text):                              # (what follows a place goes in its line)
            if lines:
                lines[-1] += " " + text
            else:
                lines.append(text)

        def flush(stop):
            if stop > run:
                add(characters(self.image[run:stop]))
        while place < thing.end:
            byte = self.byte(place)
            if 0x30 <= byte < 0xC0:
                place += 1
                continue
            flush(place)
            if byte < 0x30:
                lines.append(f"{byte} {self.byte(place + 1)}")
                place += 2
            elif byte == 0xC5:                      # (a number the original prints, of a variable)
                add("0xC5 0 0")
                place += 3
            else:
                add(f"0x{byte:02X}")
                place += 1
            run = place
            if byte in (0xC0, 0xC7):
                break
        flush(place)
        if thing.end - place >= 3 and thing.table == "test_mode_texts":
            lines.append(f"{self.byte(place)} {data_names.variable_of(self.word(place + 1))}")
            place += 3
            while place + 3 <= thing.end:
                lines.append(f"cell 0x{self.word(place):04X} {self.byte(place + 2)}")
                place += 3
        return lines + self.raw(place, thing.end)

    def bytes_profile(self, thing):
        """The variable that counts what is typed of it, and its characters; FE a cell, FF the end"""
        lines, place = [data_names.variable_of(self.word(thing.first))], thing.first + 2
        run = place
        while place < thing.end:
            byte = self.byte(place)
            if byte not in (0xFE, 0xFF):
                place += 1
                continue
            if place > run:
                lines.append(characters(self.image[run:place]))
            lines.append(f"0xFE cell 0x{self.word(place + 1):04X}" if byte == 0xFE else "0xFF")
            place += 3 if byte == 0xFE else 1
            run = place
            if byte == 0xFF:
                break
        return lines + self.raw(run, thing.end)

    def bytes_script(self, thing):
        operations, lines, place = data_names.OPERATIONS[thing.table], [], thing.first
        while place < thing.end:
            number = self.byte(place)
            if number not in operations:
                raise DataError(f"{thing.name}: {number} is no operation of a script")
            name, takes = operations[number]
            items, place = [name], place + 1
            for kind in takes.split():
                if kind == "link":
                    items.append(data_names.variable_of(self.word(place), data_names.LINKS))
                elif kind == "variable":
                    items.append(data_names.variable_of(self.word(place)))
                elif kind == "sound":
                    items.append(f"0x{self.word(place):04X}")
                else:
                    items.append(self.number(kind.upper(), place, ""))
                place += data_names.BYTES_OF[kind]
            if place > thing.end:
                raise DataError(f"{thing.name}: its last operation is longer than it")
            if None in items:
                if items != [name, None, "0"]:
                    raise DataError(f"{thing.name}: {name} gives the high byte of a height something else than 0")
                continue
            lines.append(" ".join(items))
        return lines

    def bytes_cells(self, thing):
        """Pictures of blocks of tiles, each a cell, its width and height, its colour, its tiles and 0 if the picture has another"""
        lines, place = [], thing.first
        while place + 5 < thing.end:
            width, height = self.byte(place + 2), self.byte(place + 3)
            lines.append(f"cell 0x{self.word(place):04X} {width} {height} {self.byte(place + 4)}")
            tiles = place + 5
            place = tiles + width * height
            lines += self.raw(tiles, place, max(width, 1))
            lines.append(str(self.byte(place)))
            place += 1
        return lines + self.raw(place, thing.end)

    def bytes_picture(self, thing):
        """Its width, its height, its colour and its tiles"""
        width = self.byte(thing.first)
        return self.raw(thing.first, thing.first + 3) + self.raw(thing.first + 3, thing.end, max(width, 1))

    def bytes_blank(self, thing):
        """Its width and height, its tile and its colour, and the cell of each player's"""
        cells = range(thing.first + 4, min(thing.first + 12, thing.end), 2)
        return self.raw(thing.first, thing.first + 4) + [f"cell 0x{self.word(place):04X}" for place in cells] \
            + self.raw(thing.first + 12, thing.end)

    def bytes_words(self, thing):
        return [" ".join(f"word {self.signed(self.word(at), 16)}" for at in range(place, min(place + 8, thing.end), 2))
                for place in range(thing.first, thing.end, 8)]

    def bytes_result(self, thing):
        """Characters; '$' and how many cells to move, '%' the points, 0 the end"""
        lines, run, place = [], thing.first, thing.first
        while place < thing.end and self.byte(place):
            place += 1
            if self.byte(place - 1) == 0x24:
                lines.append(f"{characters(self.image[run:place])} word {self.signed(self.word(place), 16)}")
                place += 2
                run = place
        if place > run:
            lines.append(characters(self.image[run:place]))
        return lines + self.raw(place, thing.end)

    # ---- the files ----

    def subject(self, thing):
        if thing.table == "scripted_object_scripts":
            return "object_scripts"
        return SUBJECTS.get(self.walked.get(thing.piece)) or self.of.part.get(thing.table, "game")

    def write(self, folder):
        """{file: how many sections}"""
        folder.mkdir(parents=True, exist_ok=True)
        files = defaultdict(list)
        for thing in self.order:
            files[self.subject(thing)].append(thing)
        for subject, things in files.items():
            things.sort(key=lambda thing: natural(thing.name))
            lines = [f"# The Simpsons: {TITLES.get(subject, f'the tables of the {subject}'.replace('_', ' '))}", ""]
            records, work = [], [thing.kind for thing in things]
            for kind in work:
                fields = self.of.kinds[kind]
                if fields[0][0] and kind not in records:
                    records.append(kind)
                    work += [of for _, value, _, of in fields if value == "RECORD"]
            lines += [f"record {kind} " + " ".join(field for field, *_ in self.of.kinds[kind]) for kind in sorted(records)]
            for table in sorted({thing.table for thing in things if thing.kind == "u8"} & set(data_names.OPERATIONS)):
                lines += [operation_line(number, *one) for number, one in data_names.OPERATIONS[table].items()]
            for thing in things:
                lines += [""] * (lines[-1] != "") + [f"[{thing.name}] {thing.kind}", *self.lines(thing), *thing.more]
            (folder / f"{subject}.txt").write_text("\n".join(lines) + "\n", encoding="ascii")
        (folder / "data.txt").write_text("".join(f"{subject}\n" for subject in sorted(files)), encoding="ascii")
        return {subject: len(things) for subject, things in files.items()}


def operation_line(number, name, takes):
    return " ".join(["operation", name, str(number), *(kind if kind[1:] in ("8", "16") else "u16" for kind in takes.split())])


def natural(name):
    return [(0, int(part), "") if part.isdigit() else (1, 0, part) for part in re.split(r"(\d+)", name) if part]


def colour(value):
    """A colour of 5 bits a component as #RRGGBB, '+' if it is marked"""
    return "#" + "".join(f"{(value >> shift & 0x1F) << 3:02X}" for shift in (0, 5, 10)) + ("+" if value & 0x8000 else "")


def characters(data):
    return '"' + "".join(chr(byte) if 0x20 <= byte < 0x7F and byte not in (0x22, 0x5C) else f"\\x{byte:02X}" for byte in data) + '"'
