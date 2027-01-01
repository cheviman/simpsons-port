# license:BSD-3-Clause
# copyright-holders:Sebastian Toyos
"""
Name:        treemap.py
Description: the map of the decompilation (docs/treemap.png, on top of the README): a cell for each function of the two programs, its
             area the function's bytes in the program ROM, by the folders and the files of the C, its colour how its C is
Version:     1.1.0
Created:     31-12-2026
Modified:    01-01-2027
Author:      Sebastian Toyos

Usage: python tools/treemap.py [rom folder or .zip] [--src DIR] [--out FILE] [--list] [--commit TEXT]
  --src     the game's C (src/ by default); the sound's is always src/sound/
  --list    also prints every function that is not plain green, with why
  --commit  what the picture's corner says (the last commit and its date by default)

It needs Pillow (the other tools need nothing but Python), and the ROM set: the bytes are those of the static analysis' instructions
(tools/disassemble.py's), each of the function whose start is the last one before it.

What a colour says is asked of the tools, never written here: the C's functions are read from src/; what each still has of the
machine is what tools/noise_report.py finds in it (LEFT). A function of symbols.txt that the C has not by its name has to be in
docs/left_out.md, which says what does its work, or why nothing has to (the sections of OUT): otherwise this stops.
"""
import re
import subprocess
import sys
from collections import defaultdict
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
sys.path[:0] = [str(ROOT / "tools/core"), str(ROOT / "tools")]
import game_profile  # noqa: E402

SIZE, SCALE = (2400, 1350), 2
# the sections of docs/left_out.md of what was decompiled and is no part of the game
OUT = ("## With nothing left to do", "## Decompiled, and taken out", "## Of the sound program, out of the game")
CLEAN, JOINED, LEFTOVER, BOARD = range(4)
COLOURS = {CLEAN: "#3fb950", JOINED: "#2f8f41", LEFTOVER: "#d29922", BOARD: "#4c6a92"}
SAID = {CLEAN: "Clean C", JOINED: "Clean C, in another function of it (jumps between banks, second copies)",
        LEFTOVER: "C that still goes by something of the machine (README)", BOARD: "Decompiled, and out of the game: what only the arcade's board needed"}
BACK, PANEL, EDGE, TITLE, TEXT = "#0d1117", "#161b22", "#30363d", "#f0f6fc", "#8b949e"
# the kinds of the meter that are something of the machine in a function: how it reaches memory and data, and what the CPU did
LEFT = ("goto", "control_variables", "sub_functions", "rom_functions", "rom_table_reads", "context_registers", "cpu_helpers", "invalid_jump",
        "mem_access", "ram_structures", "ram_variables", "ram_addresses", "code_addresses", "table_addresses", "page_links", "place_steps",
        "ram_blocks", "board_places", "pointer_conversions", "tile_functions", "sound_bus", "sound_structures", "sound_ram_addresses",
        "sound_table_addresses", "sound_page_links", "sound_pointer_conversions", "sound_places")


# ---- the functions ----

def files_of(symbols):
    """[(place, file)] of the 'file' lines, in the order of the places"""
    return sorted((int(place, 16), name) for place, name in re.findall(r"^([0-9A-F]+)\s+file\s+(\S+)", symbols, re.M))


def sizes(places, starts):
    """{the start of a function: its bytes}, by the instructions {place: length}: each is of the last start before it"""
    found, ordered, at = defaultdict(int), sorted(starts), -1
    for place in sorted(places):
        while at + 1 < len(ordered) and ordered[at + 1] <= place:
            at += 1
        if at >= 0:
            found[ordered[at]] += places[place]
    return found


def game_functions(source):
    """[(name, file, bytes)] of the 053248's program"""
    import simpsons_rom
    from disassemble import load_symbols
    from konami_cpu.analysis import Analysis
    path = ROOT / "symbols.txt"
    symbols = load_symbols(path)
    analysis = Analysis(simpsons_rom.build_program(simpsons_rom.load_set(source)), symbols)
    analysis.run()
    names = {place: symbol.name for place, symbol in symbols.items() if symbol.kind == "func"}
    return named(names, sizes({place: one.length for place, one in analysis.instructions.items()}, names), files_of(path.read_text(encoding="utf-8")))


def sound_functions(source):
    """... and of the Z80's"""
    import simpsons_rom
    from z80 import analysis
    path = ROOT / "sound_symbols.txt"
    program = analysis.load_program(simpsons_rom.build_sound(simpsons_rom.load_set(source)), path)
    names = dict(program.names)
    return named(names, sizes({place: one.length for place, one in program.analysis.instructions.items()}, names), files_of(path.read_text(encoding="utf-8")))


def named(names, bytes_of, files):
    found = []
    for place, name in sorted(names.items()):
        file = [path for start, path in files if start <= place]
        if bytes_of[place]:
            found.append((name, file[-1] if file else "", bytes_of[place]))
    return found


def in_c(source):
    """({function: its file} of src/, {function: the kinds of LEFT it has}), a static function that the original has not, a part of
    another's, counted in who calls it"""
    import plain_noise_report as noise_report
    sources = [path for path in sorted(source.rglob("*.c")) if source == ROOT / "src" or path.relative_to(source).parts[0] != "sound"]
    sound = [] if source == ROOT / "src" else sorted((ROOT / "src/sound").glob("*.c"))
    hits = []
    noise_report.count(sources + sound, hits)
    hits += noise_report.memory_model(source, sources, None) + (noise_report.sound_model(ROOT / "src") if noise_report.SOUND_MODEL else [])
    where, bodies, lines = {}, {}, {}
    for path in sources + sound:
        for name, _, first, body in noise_report.functions_of(noise_report.stripped(noise_report.read(path)).split("\n")):
            relative = path.relative_to(ROOT / "src" if path in sound else source).with_suffix("").as_posix()
            where[name], bodies[name] = relative, "\n".join(line for _, line in body)
            for at in range(first, (body[-1][0] if body else first) + 1):
                lines[path, at] = name
    left = defaultdict(set)
    for hit in hits:
        if hit[0] in LEFT and (hit[1], hit[2]) in lines:
            left[lines[hit[1], hit[2]]].add(hit[0])
    return where, bodies, left


def handed_up(where, bodies, left, known):
    """What the C's own parts have left (functions that the original has not) is of those that call them"""
    callers = defaultdict(set)
    for name, body in bodies.items():
        for called in set(re.findall(r"\b([a-z]\w+)\(", body)) & set(where):
            callers[called].add(name)
    changed = True
    while changed:
        changed = False
        for name in [one for one in left if one not in known]:
            for caller in callers[name]:
                if not left[name] <= left[caller]:
                    left[caller] |= left[name]
                    changed = True


def judged(functions, where, left, sound):
    """[(folder, file, function, bytes, colour, why)]"""
    told = (ROOT / "docs/left_out.md").read_text(encoding="utf-8")
    out = {name for part in re.split(r"(?m)^(?=## )", told) if part.startswith(OUT) for name in re.findall(r"`(\w+)`", part)}
    found, missing = [], []
    for name, file, size in functions:
        path = where.get(name)
        folder, _, last = ("sound (Z80)/" + (path or file).removeprefix("sound/") if sound else path or file).rpartition("/")
        if path is None and name in out:
            found.append(("the arcade board's", last, name, size, BOARD, "the board's"))
        elif path is None:
            if f"`{name}`" not in told:
                missing.append(name)
            found.append((folder, last, name, size, JOINED, "docs/left_out.md"))
        elif left.get(name):
            found.append((folder, last, name, size, LEFTOVER, ", ".join(sorted(left[name]))))
        else:
            found.append((folder, last, name, size, CLEAN, ""))
    if missing:
        raise SystemExit(f"treemap: {len(missing)} functions of the program are in no file of src/, and docs/left_out.md does not say why: {', '.join(missing[:20])}")
    return found


# ---- the picture ----

def squares(sized, x, y, width, height):
    """[(what, x, y, width, height)] of [(size, what)], the largest first, as square as they go (Bruls, Huizing and van Wijk's squarified
    treemap)"""
    sized = sorted(((size, what) for size, what in sized if size > 0), key=lambda one: -one[0])
    total, placed = sum(size for size, _ in sized), []
    if not total or width <= 0 or height <= 0:
        return placed
    sized = [(size * width * height / total, what) for size, what in sized]
    while sized:
        side = min(width, height)
        if side <= 0:
            break
        row, area, worst = [], 0.0, float("inf")
        for size, what in sized:
            now = area + size
            largest, smallest = row[0][0] if row else size, size
            ratio = max(side * side * largest / (now * now), now * now / (side * side * smallest))
            if row and ratio > worst:
                break
            row, area, worst = row + [(size, what)], now, ratio
        sized = sized[len(row):]
        deep, at = area / side, 0.0
        for size, what in row:
            along = size / deep
            placed.append((what, x, y + at, deep, along) if width >= height else (what, x + at, y, along, deep))
            at += along
        if width >= height:
            x, width = x + deep, width - deep
        else:
            y, height = y + deep, height - deep
    return placed


def draw(cells, sound, out, commit):
    from PIL import Image, ImageDraw, ImageFont
    s = SCALE
    image = Image.new("RGB", (SIZE[0] * s, SIZE[1] * s), BACK)
    pen = ImageDraw.Draw(image)

    def font(size, bold=False):
        for name in (("segoeuib.ttf", "DejaVuSans-Bold.ttf") if bold else ("segoeui.ttf", "DejaVuSans.ttf")):
            try:
                return ImageFont.truetype(name, size * s)
            except OSError:
                pass
        return ImageFont.load_default(size * s)

    def text(x, y, said, size, colour, bold=False, right=False, room=None):
        face = font_of(size, bold)
        while room is not None and said and pen.textlength(said, face) > room * s:
            said = said[:-1]
        pen.text(((x * s) - (pen.textlength(said, face) if right else 0), y * s), said, font=face, fill=colour)
        return pen.textlength(said, face) / s
    faces = {}

    def font_of(size, bold):
        return faces.setdefault((size, bold), font(size, bold))

    def box(x, y, width, height, fill, edge):
        pen.rectangle([round(x * s), round(y * s), round((x + width) * s) - 1, round((y + height) * s) - 1], fill=fill, outline=edge, width=max(1, s // 2))
    text(24, 18, f"The Simpsons (Konami, 1991): {done_of(cells)} decompiled to C", 42, TITLE, bold=True)
    text(24, 80, "A game of its own: its C reads no ROM and runs on no arcade board nor processor, real or emulated. Not byte matching.",
         22, TEXT)
    folders = defaultdict(lambda: defaultdict(list))
    for folder, file, name, size, colour, _ in cells:
        folders[folder][file].append((size, (name, colour)))
    weigh = lambda files: sum(size for functions in files.values() for size, _ in functions)
    for folder, x, y, width, height in squares([(weigh(files), folder) for folder, files in folders.items()], 20, 128, SIZE[0] - 40, 1147):
        box(x + 1, y + 1, width - 4, height - 4, PANEL, EDGE)
        text(x + 8, y + 4, folder, 15, TITLE, bold=True, room=width - 16)
        files = folders[folder]
        for file, fx, fy, fwidth, fheight in squares([(sum(size for size, _ in functions), file) for file, functions in files.items()],
                                                     x + 4, y + 27, width - 10, height - 33):
            named_ = fwidth > 46 and fheight > 34
            if named_:
                text(fx + 4, fy, f"{file}.c", 11, "#adbac7", room=fwidth - 8)
            top = 16 if named_ else 0
            for (name, colour), cx, cy, cwidth, cheight in squares(files[file], fx + 1, fy + top, fwidth - 3, fheight - top - 2):
                box(cx, cy, cwidth, cheight, COLOURS[colour], BACK)
                if cwidth > 44 and cheight > 14:
                    text(cx + 3, cy + 1, name, 9, "#0b2a13" if colour in (CLEAN, JOINED) else "#0d1117", room=cwidth - 6)
    total, x = sum(cell[3] for cell in cells), 24
    for colour, said in SAID.items():
        mine = [cell[3] for cell in cells if cell[4] == colour]
        if not mine:
            continue
        box(x, 1286, 18, 18, COLOURS[colour], COLOURS[colour])
        x += 26
        x += text(x, 1282, said, 17, TITLE)
        x += text(x, 1282, f" · {len(mine)} functions, {100 * sum(mine) / total:.1f}%", 17, TEXT) + 34
    text(24, 1316, f"One cell per function of the original, its area the function's bytes in the program ROM: {len(cells) - sound} functions of the game "
                   f"(053248) and {sound} of the sound program (Z80), grouped by the C's folders and files.", 15, "#6e7681")
    text(SIZE[0] - 24, 1316, commit, 15, "#6e7681", right=True)
    image.resize(SIZE, Image.LANCZOS).save(out, optimize=True)


def done_of(cells):
    """How much of the two programs is C with nothing of the machine left in it, by the functions' bytes: 100% only if it is all of it"""
    total, left = sum(cell[3] for cell in cells), sum(cell[3] for cell in cells if cell[4] == LEFTOVER)
    return "100%" if not left else f"{int(1000 * (total - left) / total) / 10:.1f}%"


def main():
    arguments = sys.argv[1:]
    options = {"--out": str(ROOT / "docs/treemap.png"), "--commit": None, "--src": str(ROOT / "src")}
    for option in options:
        if option in arguments:
            at = arguments.index(option)
            options[option] = arguments[at + 1]
            del arguments[at:at + 2]
    listed = "--list" in arguments
    arguments = [one for one in arguments if one != "--list"]
    source = Path(arguments[0]) if arguments else ROOT / "rom"
    where, bodies, left = in_c(Path(options["--src"]).resolve())
    of_game, of_sound = game_functions(source), sound_functions(source)
    handed_up(where, bodies, left, {name for name, _, _ in of_game + of_sound})
    cells = judged(of_game, where, left, False) + judged(of_sound, where, left, True)
    total = sum(cell[3] for cell in cells)
    for colour, said in SAID.items():
        mine = [cell for cell in cells if cell[4] == colour]
        print(f"{len(mine):5} functions, {sum(cell[3] for cell in mine):7} bytes, {100 * sum(cell[3] for cell in mine) / total:5.1f}%  {said}")
        if listed and colour in (LEFTOVER,):
            for cell in sorted(mine):
                print(f"        {cell[0]}/{cell[1]}.c: {cell[2]}: {cell[5]}")
    print(f"{done_of(cells)} of the bytes")
    commit = options["--commit"] or subprocess.run(["git", "-C", str(ROOT), "log", "-1", "--format=commit %h, %ad", "--date=short"], capture_output=True, text=True).stdout.strip()
    draw(cells, len(of_sound), options["--out"], commit)
    print(options["--out"])


if __name__ == "__main__":
    main()
