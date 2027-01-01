# license:BSD-3-Clause
# copyright-holders:Sebastian Toyos
"""
Name:        data_links.py
Description: the addresses of the program's data that its own data hold: where each is, and what it leads to
Version:     0.1.0
Created:     30-12-2026
Modified:    30-12-2026
Author:      Sebastian Toyos

For tools/data_files.py, which writes each as the name of what it leads to, so that the assets have no address.
From the tables that the C reads on: every record of a table's piece, and of each piece a link leads to, from there
to the piece's end. An address that leads to nothing the pieces have is no link (the FFFF of a table's empty entries), and
is said.
"""
from bisect import bisect_right

import data_records as rules
from data_records import OWN, Byte, Link, Self, Table, Times, Window

FIXED_PLACE, BANK_BYTES = 0x78000, 0x2000
NONE = 0xFFFF                 # (an entry that leads to nothing)
NUMBERS = {"u8": 1, "s8": 1, "u16": 2, "s16": 2}


class LinkError(Exception):
    pass


def place_of(address, of, own):
    """The program's place of one of its addresses, 6000-7FFF being the bank 'of'; None: no address of its data"""
    if address >= 0x8000:
        return FIXED_PLACE + address - 0x8000
    if address < 0x6000:
        return None
    if of == OWN:
        if own >= FIXED_PLACE:
            return None
        of = own // BANK_BYTES
    return of * BANK_BYTES + address - 0x6000


class Links:
    """image: the program's bytes; pieces: [(name, place, length)]; sizes: {a record of the C's: its bytes in the program}; not_of:
    (a place, a kind): whether what is there is nothing of that kind, for a record that the game never asks for"""

    def __init__(self, image, pieces, sizes, not_of):
        self.image, self.sizes, self.not_of = image, sizes, not_of
        self.pieces = sorted((place, length, name) for name, place, length in pieces)
        self.starts = [place for place, _, _ in self.pieces]
        self.named = {name: place for place, _, name in self.pieces}
        self.found = {}                       # {the address's place: the place it leads to}
        self.kinds = {}                       # {a record's place: the kinds the C reads there}
        self.starts_of = {}                   # {a place something leads to: what kinds it is}
        self.windows = set()                  # (those that are a bank and a place in its window)
        self.many = {}                        # {(the place, the kind) of what a link leads to: the most of them one takes}
        self.ends = []                        # (a list's start, its records, where, address, kind): it ends at an address of nothing

    def piece(self, place):
        """(first, length, name) of the piece a place is in, or None"""
        index = bisect_right(self.starts, place) - 1
        if index < 0 or place >= self.pieces[index][0] + self.pieces[index][1]:
            return None
        return self.pieces[index]

    def size(self, kind):
        if isinstance(kind, Table):
            return 2
        if kind in rules.RECORDS:
            return rules.RECORDS[kind][0]
        size = NUMBERS.get(kind) or self.sizes.get(kind)
        if not size:
            raise LinkError(f"{kind}: no such record")
        return size

    def word(self, place):
        return self.image[place] << 8 | self.image[place + 1]

    def follow(self, start, kind, whole=False):
        """Every record of 'kind' from a place on: to its piece's end, or to where something of another kind starts, or to a
        record that leads to nothing (the last of a list may be followed by other data the program has no name for). 'whole': the
        piece is all of it one table, and such a record is only an entry nobody reads"""
        work = [(start, kind)]
        while work:
            place, kind = work.pop(0)
            piece = self.piece(place)
            if piece is None or kind in self.kinds.get(place, ()):
                continue
            size, end, number, first = self.size(kind), piece[0] + piece[1], 0, place
            links = isinstance(kind, Table) or kind in rules.RECORDS
            self.kinds.setdefault(place, set()).add(kind)
            while links and place + size <= end:
                leads = list(self.addresses(place, kind))
                targets = [(at, address, place_of(address, self.image[place + of.at] if isinstance(of, Byte) else of, place),
                            to, past) for at, address, of, to, past in leads]
                lost = [(at, address, kind) for at, address, target, _, _ in targets
                        if (target is None or self.piece(target) is None) and address != NONE]
                if lost:
                    self.ends.append((first, number, *lost[0]))
                    if not (whole and first == start):
                        break
                for at, address, target, to, past in targets:
                    if target is None or address == NONE or self.piece(target) is None or self.not_of(target + past, to):
                        continue
                    if self.found.setdefault(at, target) != target:
                        raise LinkError(f"{at:06X}: leads to {self.found[at]:06X} and to {target:06X}")
                    self.starts_of.setdefault(target + past, set()).add(self.sort(to))
                    many = self.taken(place, kind, at, to, past)
                    if many is not None:
                        self.many[target + past, to] = max(many, self.many.get((target + past, to), 0))
                    work.append((target + past, to))
                for past, to in self.after(place, kind):
                    self.starts_of.setdefault(past, set()).add(self.sort(to))
                    work.append((past, to))
                place += size
                number += 1
                if place + size > end or kind in self.kinds.get(place, ()) or self.other_starts(place, size, kind):
                    break
                self.kinds.setdefault(place, set()).add(kind)

    def taken(self, record, kind, at, to, past):
        """How many of them the link at 'at' of a record takes, where the record or its kind says it"""
        for declaration, first, what in rules.RECORDS[kind][1] if kind in rules.RECORDS else ():
            if isinstance(what, Window):
                return 1
            if isinstance(what, Link) and what.many is not None and (first, what.kind, what.past) == (at - record, to, past):
                return self.image[record + what.many.at] * what.many.by if isinstance(what.many, Times) else what.many
        return None

    @staticmethod
    def after(record, kind):
        """(where it starts, its kind) of what follows a record as a part of it"""
        if kind in rules.RECORDS:
            for _, _, what in rules.RECORDS[kind][1]:
                if isinstance(what, Self):
                    yield record + what.past, what.kind

    @staticmethod
    def sort(kind):
        return "table" if isinstance(kind, Table) else kind

    def other_starts(self, place, size, kind):
        """True where what other data lead to, of another kind, starts in a record at 'place'"""
        return any(self.starts_of.get(at, set()) - {self.sort(kind)} for at in range(place, place + size))

    def addresses(self, record, kind):
        """(where it is, the address, whose bank, what it leads to, how far past) of each link of a record"""
        if isinstance(kind, Table):
            yield record, self.word(record), kind.of, kind.kind, 0
            return
        for declaration, first, what in rules.RECORDS[kind][1]:
            for at in range(first, first + 2 * rules.many(declaration), 2):
                yield from self.links_of(record, kind, at, what)

    def links_of(self, record, kind, at, what):
        if isinstance(what, Link):
            if what.when is not None and self.image[record + what.when[0]] & what.when[1] != what.when[2]:
                return
            # (a path's step says nothing of what it is: its links are the two words after its mark)
            if kind == "path_step" and (record < 4 or NONE not in (self.word(record - 2), self.word(record - 4))):
                return
            yield record + at, self.word(record + at), what.of, what.kind, what.past
        elif isinstance(what, Window):
            self.windows.add(record + at)
            yield record + at, 0x6000 + self.image[record + what.at], self.image[record + what.bank], what.kind, 0
        elif not isinstance(what, (str, Self)) or what in rules.RECORDS:       # (a part that would keep its addresses as numbers)
            raise LinkError(f"{kind}: a part this does not follow, {what}")

    def run(self, tables):
        """tables: {the name of a table that the C reads: its kind}"""
        for name, kind in tables.items():
            if name not in self.named:
                raise LinkError(f"{name}: no piece of the data has that name")
            self.starts_of.setdefault(self.named[name], set()).add(self.sort(kind))
        for name, kind in tables.items():
            self.follow(self.named[name], kind, whole=True)
        return self.found
