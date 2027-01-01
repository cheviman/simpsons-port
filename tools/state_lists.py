"""
    Name:        state_lists.py
    Description: what the save states need of the game's C by name, written in C: the pointers struct game keeps
                 and the sound program's handlers
    Version:     0.1.0
    Created:     01-01-2027
    Modified:    01-01-2027
    Author:      Sebastian Toyos

    license:BSD-3-Clause
    A save state says a pointer by what it leads to (runtime/src/game_state.c), so it has to know where every one is.
    This reads src/state.h and src/sound and writes runtime/src/state_lists.h:

        GAME_POINTERS(EACH)     the pointers of struct game that are not in one of its records
        CHANNEL_POINTERS(EACH)  the pointers of a sound channel to the sound's data
        SOUND_HANDLERS(EACH)    the routines a channel can have as its handler: every one of sound.h's that src/sound
                                names without calling it

    and checks what game_state.c takes for granted of the records: that those of struct game with pointers are the
    ones it visits, and that in every view of struct object the pointers are one tail of pointers alone.

    py tools/state_lists.py [--check]    writes the header; with --check only says whether it is up to date
"""
import re
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
HEADER = ROOT / "runtime/src/state_lists.h"
# the records inside struct game that have pointers, all visited by game_state.c
VISITED = {"object", "sprite_entry", "palette_job", "depth_row", "demo_playback"}


def source(path):
    text = path.read_text(encoding="utf-8").replace("\r\n", "\n")
    return re.sub(r"/\*.*?\*/", "", text, flags=re.S)


def body(text, name):
    start = text.find("\nstruct %s\n{" % name)
    return None if start < 0 else text[start:text.index("\n};", start)]


def game_pointers(state, screen):
    """The names of struct game's own pointers, and what is wrong with its records"""
    problems, names = [], []
    for line in body(state, "game").split("\n"):
        line = line.strip()
        if "*" in line:
            found = re.fullmatch(r"(?:const )?(?:struct \w+|\w+) \*(\w+);", line)
            if found:
                names.append(found.group(1))
            else:
                problems.append("a pointer of struct game of no form known: " + line)
        elif (found := re.fullmatch(r"struct (\w+) \w+(?:\[[^]]*\])*;", line)) is not None:
            record = body(state, found.group(1)) or body(screen, found.group(1))
            if record is None:
                problems.append("struct %s is not found" % found.group(1))
            elif ("*" in record) != (found.group(1) in VISITED):
                problems.append("struct %s: its pointers are not as game_state.c has them" % found.group(1))
    return names, problems


def channel_pointers():
    """The names of a sound channel's pointers to data, and what is wrong with the driver"""
    header = source(ROOT / "src/sound/sound.h")
    names = re.findall(r"^\s*const (?:struct )?\w+ \*(\w+);", body(header, "channel"), re.M)
    problems = [] if body(header, "channel").count("*") == len(names) else ["a pointer of struct channel of no form known"]
    if "*" in body(header, "driver"):
        problems.append("struct driver has pointers that are not its channels'")
    return names, problems


def object_views(state):
    """In each view of struct object's union the pointers come last, after every number"""
    problems = []
    union = body(state, "object")
    union = union[union.index("\tunion\n"):]
    for view in re.findall(r"\n\t\tstruct\n\t\t\{\n(.*?)\n\t\t\}", union, re.S):
        pointers = False
        for line in filter(None, (line.strip() for line in view.split("\n"))):
            if "*" in line:
                pointers = True
            elif pointers:
                problems.append("a view of struct object has a number after its pointers: " + line)
    return problems


def sound_handlers():
    """The handlers' names, in sound.h's order"""
    header = source(ROOT / "src/sound/sound.h")
    declared = re.findall(r"^void (\w+)\(struct channel \*channel\);", header, re.M)
    text = "\n".join(source(path) for path in sorted((ROOT / "src/sound").glob("*.c")))
    named = set(re.findall(r"\b(\w+)\b(?!\s*\()", text))
    problems = []
    for handler in set(re.findall(r"set_channel_handler\((\w+),", text)):
        if handler not in declared:
            problems.append("the handler %s is not in sound.h" % handler)
    return [name for name in declared if name in named], problems


def main():
    state = source(ROOT / "src/state.h")
    pointers, problems = game_pointers(state, source(ROOT / "runtime/include/game/screen.h"))
    handlers, more = sound_handlers()
    channel, others = channel_pointers()
    problems += more + others + object_views(state)
    if problems:
        raise SystemExit("\n".join(problems))

    def macro(name, entries):
        return "#define %s(EACH) \\\n" % name + " \\\n".join("\tEACH(%s)" % entry for entry in entries) + "\n"

    text = """/**
 *    Name:        state_lists.h
 *    Description: the pointers struct game keeps and the sound program's handlers, by name, for the save states
 *                 (written by tools/state_lists.py)
 *    Version:     0.1.0
 *    Created:     01-01-2027
 *    Modified:    01-01-2027
 *    Author:      Sebastian Toyos
 *
 *    license:BSD-3-Clause
 */
#ifndef GAME_STATE_LISTS_H
#define GAME_STATE_LISTS_H

/* the pointers of struct game that are in none of its records */
%s
/* the pointers of a sound channel to the sound's data */
%s
/* the routines a sound channel can have as its handler */
%s
#endif
""" % (macro("GAME_POINTERS", pointers), macro("CHANNEL_POINTERS", channel), macro("SOUND_HANDLERS", handlers))
    if "--check" in sys.argv[1:]:
        if not HEADER.exists() or HEADER.read_text(encoding="utf-8").replace("\r\n", "\n") != text:
            raise SystemExit("runtime/src/state_lists.h is not up to date: py tools/state_lists.py")
        print("state_lists.h is up to date: %d pointers, %d handlers" % (len(pointers), len(handlers)))
        return
    HEADER.write_text(text, encoding="utf-8", newline="\n")
    print("%s: %d pointers, %d handlers" % (HEADER.name, len(pointers), len(handlers)))


if __name__ == "__main__":
    main()
