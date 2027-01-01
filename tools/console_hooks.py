"""
Name:        console_hooks.py
Description: the game's functions that the console version puts its own in place of (console/replaced.txt), marked in src/
Version:     0.1.0
Created:     01-01-2027
Modified:    01-01-2027
Author:      Sebastian Toyos

license:BSD-3-Clause
Usage: python tools/console_hooks.py [--check]

src/ is simpsons-decomp's, as its decompiler writes it, and knows nothing of a port. The console version (console/,
SIMPSONS_CONSOLE) has its own version of a few of its functions, which the rest of the game then calls by the game's name, and
calls the game's own as original_NAME. This writes those functions' definitions in src/ as CONSOLE_ORIGINAL(NAME)
(runtime/include/game/console_hooks.h: original_NAME in the console's build, NAME in every other), and a prototype of each in
src/game.h beside the game's, and takes the mark off the ones that are no longer in that list. It is run after each merge of
simpsons-decomp, and does nothing the second time. --check changes nothing, and says whether there is something to do.
"""
import re
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
REPLACED = ROOT / "console" / "replaced.txt"
HEADER = ROOT / "src" / "game.h"
INCLUDE = re.compile(r"^#include \"state\.h\"\r?\n", re.M)
HOOKS = "#include \"game/console_hooks.h\""


def replaced_names():
    lines = (line.split("#", 1)[0].split() for line in REPLACED.read_text(encoding="utf-8").splitlines())
    return [words[0] for words in lines if words]


def read(path):
    return path.read_bytes().decode("utf-8")


def main():
    check = "--check" in sys.argv[1:]
    names = replaced_names()
    changed, defined, problems = {}, {}, []
    texts = {path: read(path) for path in sorted((ROOT / "src").rglob("*.c"))}
    definition = re.compile(r"^(?P<before>[a-z][\w ]*[ *])(?P<name>%s)(?P<after>\([^;{}]*\)\s*\{)" % "|".join(names), re.M)
    marked = re.compile(r"^[a-z][\w ]*[ *]CONSOLE_ORIGINAL\((?P<name>\w+)\)\([^;{}]*\)\s*\{", re.M)
    marked_name = re.compile(r"^(?P<before>[a-z][\w ]*[ *])CONSOLE_ORIGINAL\((?P<name>\w+)\)", re.M)
    for path, text in texts.items():
        for found in marked.finditer(text):
            defined[found["name"]] = path
        new = marked_name.sub(lambda found: found[0] if found["name"] in names else found["before"] + found["name"], text)
        new = definition.sub(lambda found: f"{found['before']}CONSOLE_ORIGINAL({found['name']}){found['after']}", new)
        if new != text:
            defined.update((found["name"], path) for found in definition.finditer(text))
            changed[path] = new
    problems += [f"{name}: src/ has no function of this name" for name in names if name not in defined]

    header = read(HEADER)
    new = re.sub(r"^[^\n]*CONSOLE_ORIGINAL\([^\n]*\n", "", header, flags=re.M)
    for name in names:
        prototype = re.compile(r"^(?P<before>[a-z][\w ]*[ *]){name}(?P<after>\([^;]*\);\r?\n)".replace("{name}", name), re.M)
        if not prototype.search(new):
            problems.append(f"{name}: src/game.h has no prototype of it")
        new = prototype.sub(lambda found: f"{found[0]}{found['before']}CONSOLE_ORIGINAL({name}){found['after']}", new, count=1)
    if HOOKS not in new:
        place = INCLUDE.search(new)
        if place:
            new = new[:place.start()] + HOOKS + place[0][place[0].rindex('"') + 1:] + new[place.start():]
        else:
            problems.append("src/game.h does not include state.h: where does console_hooks.h go?")
    if new != header:
        changed[HEADER] = new

    for problem in problems:
        print(problem)
    if problems:
        return 1
    for path, text in changed.items():
        if not check:
            path.write_bytes(text.encode("utf-8"))
        print(f"{path.relative_to(ROOT).as_posix()}: {'to be marked' if check else 'marked'}")
    print(f"{len(names)} functions of the console's, {len(changed)} files {'to change' if check else 'changed'}")
    return 1 if check and changed else 0


if __name__ == "__main__":
    sys.exit(main())
