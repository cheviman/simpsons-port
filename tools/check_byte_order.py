"""
Name:        check_byte_order.py
Description: plays the game with the numbers of its structures kept as a big-endian computer keeps them
Version:     0.1.0
Created:     01-01-2027
Modified:    01-01-2027
Author:      Sebastian Toyos

license:BSD-3-Clause

Nothing in the C may go by which byte of a number comes first. GCC can keep the numbers of a structure in the order that is not the
computer's (scalar_storage_order), and turns them wherever they are read or written by their name. So, in a copy in build/byte_order, every
structure of src/state.h (the game's state, its objects, its data's records) is kept big-endian, the loader of the data writes the records'
numbers so, and the copy is built. What reads a number's byte by its place, or a number through another's of other size, then gets
something else, and the plays are no longer the same.

It is not a big-endian computer: the lists of numbers that are in no structure, the sound program's structures, the runtime's own and the
pointers are in the computer's order; so are the fields in OWN_ORDER, whose address the C takes, which GCC does not allow of the others.
It needs GCC (or a compiler with scalar_storage_order) and a little-endian computer.

Usage: python tools/check_byte_order.py [what tools/check_plays.py takes: --jobs N, --random 1-2, names...]
"""
import re
import shutil
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
COPY = ROOT / "build/byte_order"
OWN_ORDER = set("""
    credit_given held kept_life last_throw_sides layer_a_offset_x layer_a_offset_y layer_a_offset_y2 layer_a_scroll_x layer_a_scroll_x_fraction
    layer_a_scroll_y layer_a_scroll_y_fraction layer_b_offset_x layer_b_offset_y layer_b_offset_y2 layer_b_scroll_x layer_b_scroll_x_fraction
    layer_b_scroll_y layer_b_scroll_y_fraction lives now picture_wait pressed profile_alias_typed profile_typed score sides_taken state
    step_countdown test_check_cursor test_cursor test_menu_cursor test_options_cursor
    """.split())
GAME = "extern struct game game;"


def changed(text, pairs):
    for old, new in pairs:
        if text.count(old) != 1:
            raise SystemExit(f"check_byte_order: {text.count(old)} times in the C, and not once: {old.strip()}")
        text = text.replace(old, new)
    return text


def turned_state(text):
    """state.h with its structures big-endian, and the structures it has before the game's own"""
    start, end = text.index("#define SIMPSONS_STATE_H\n") + len("#define SIMPSONS_STATE_H\n"), text.index(GAME)
    found = set()

    def own(match):
        names = OWN_ORDER & set(re.findall(r"\b(\w+)(?=\s*(?:\[[^\]]*\])*\s*[,;])", match.group(0)))
        if not names:
            return match.group(0)
        found.update(names)
        return f'{match.group(1)}struct __attribute__((scalar_storage_order("little-endian"))) {{ {match.group(0).strip()} }};'
    body = re.sub(r"(?m)^(\t+)(?:u?int(?:8|16|32)_t|bool) [^;()\n]*;", own, text[start:end])
    if found != OWN_ORDER:
        raise SystemExit(f"check_byte_order: no fields of state.h any more: {', '.join(sorted(OWN_ORDER - found))}")
    return (text[:start] + "#pragma scalar_storage_order big-endian\n" + body + "#pragma scalar_storage_order default\n" + text[end:],
            set(re.findall(r"(?m)^struct (\w+)\n\{", body)))


def turned_loader(text, others):
    """data_lists.c, which writes a record's numbers big-endian unless its structure is one of the others"""
    but = "".join(f' && strcmp(record->name, "{name}")' for name in others)
    place = "\t\t\tconst size_t place = at + field->at + bytes * one;\n"
    return changed(text, [
        ("static bool put_number(const reader *from, size_t at, uint8_t value, const char *word)\n{",
         "extern const game_record game_records[];\nstatic bool g_turned;\n\n"
         "static bool put_number(const reader *from, size_t at, uint8_t value, const char *word)\n{"),
        ("both = (uint16_t)number;", "both = g_turned ? __builtin_bswap16((uint16_t)number) : (uint16_t)number;"),
        (place, place + f"\t\t\tconst bool turned = from->all->records == game_records && record->fields[0].name[0]{but};\n"),
        (": !put_number(from, place, field->value, word))\n\t\t\t\treturn false;\n",
         ": (g_turned = turned, !put_number(from, place, field->value, word)))\n\t\t\t\treturn false;\n\t\t\tg_turned = false;\n")])


def main():
    if COPY.exists():
        shutil.rmtree(COPY)
    for name in ("src", "runtime", "ports"):
        shutil.copytree(ROOT / name, COPY / name)
    (COPY / "tools").mkdir()
    for name in ("CMakeLists.txt", "tools/sound_calls.c"):
        shutil.copyfile(ROOT / name, COPY / name)

    def put(name, text):
        (COPY / name).write_text(text, encoding="utf-8", newline="\n")
    state, turned = turned_state((ROOT / "src/state.h").read_text(encoding="utf-8"))
    put("src/state.h", state)
    records = re.findall(r'\{ "([\w ]+)", sizeof\(struct (\w+)\)', (ROOT / "src/table.c").read_text(encoding="utf-8"))
    others = [name for name, structure in records if structure not in turned]
    put("runtime/src/data_lists.c", turned_loader((ROOT / "runtime/src/data_lists.c").read_text(encoding="utf-8"), others))
    print(f"{len(turned)} structures big-endian; {len(records) - len(others)} of the data's {len(records)} kinds of record", flush=True)
    subprocess.run(["cmake", "-S", str(COPY), "-B", str(COPY / "make"), "-DCMAKE_BUILD_TYPE=Release", "-DSIMPSONS_BIN_DIR=" + (COPY / "bin").as_posix()],
                   check=True, stdout=subprocess.DEVNULL)
    subprocess.run(["cmake", "--build", str(COPY / "make"), "--config", "Release", "--parallel", "4", "--target", "simpsons_game_headless"],
                   check=True, stdout=subprocess.DEVNULL)
    game = next((COPY / "bin").glob("simpsons_game_headless*"))
    return subprocess.run([sys.executable, str(ROOT / "tools/check_plays.py"), "--game", str(game), *sys.argv[1:]]).returncode


if __name__ == "__main__":
    sys.exit(main())
