"""
Name:        check_sounds.py
Description: plays every song and every effect by itself and compares what the sound tells its voices with the recording: the same calls, in
             the same order, each sound as long as it was
Version:     0.1.0
Created:     01-01-2027
Modified:    01-01-2027
Author:      Sebastian Toyos

Usage: python tools/check_sounds.py [NAME ...] [--program FILE] [--within PERCENT] [--record] [--with FILE] [--table]
  NAME       a sound (81:00, its number and its argument; later:81:00, the later version's) or a scene (song_fades_out); all by default
  --program  build/bin/simpsons_sound_calls by default (tools/sound_calls.c: ninja simpsons_sound_calls)
  --within   how much longer or shorter a sound may be, in hundredths of what it was (1 by default)
  --record   writes the recording in place of comparing: only for a change that has to change the sound, once it is known to be right
  --with     compares with another recording than tests/recordings/sounds.txt: one made by another build
  --table    each song's length in both, as docs/native_sound.md has them

A recording has a line for each sound (tools/sound_calls.c says what is in it): how many calls it made and how long it took, and a digest
every 1,024 calls, so that the first stretch that is another is known. The order is that of all the voices together: a change that moves the
time by a hair can move a call of one voice past one of another, or a sample's end to the pass next to it, and the check says so. Whether
it is only that is seen in the calls themselves, one a line, of each build: "simpsons_sound_calls --list NAME". The plays' recordings
(check_plays.py) say whether the game asks for the same sounds. It needs the game's assets, and nothing else.
"""
import argparse
import subprocess
import sys
import time
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
RECORDING = ROOT / "tests" / "recordings" / "sounds.txt"
FIRST_SONG, LAST_SONG = 0x80, 0xAF
SHORT = 50.0        # milliseconds: under this a difference is of a pass or two, whatever part of the sound it is


def read(text):
    """{name: (its end, passes, milliseconds, calls, [(milliseconds, digest of the calls until then)])}"""
    found = {}
    for line in text.splitlines():
        if line and not line.startswith("#"):
            name, end, passes, long, calls, *marks = line.split()
            found[name] = (end, int(passes), float(long), int(calls), [(float(when), digest) for when, digest in (mark.split(":") for mark in marks)])
    return found


def difference(was, now, within):
    """What is wrong with a sound: None if nothing is"""
    end, _, long, calls, marks = was
    for number, (one, other) in enumerate(zip(marks, now[4])):
        if one[1] != other[1]:
            first = 1024 * number
            return f"its calls are others from {first} to {min(first + 1024, calls)} on, some {one[0] / 1000:.1f} s into it"
    if calls != now[3] or end != now[0]:
        return f"{now[3]} calls and {now[0]}, not {calls} and {end}"
    if abs(now[2] - long) > max(SHORT, long * within / 100):
        return f"{now[2] / 1000:.2f} s long, not {long / 1000:.2f}"
    return None


def furthest(was, now):
    """How far the two are from each other at most, in milliseconds"""
    return max((abs(one[0] - other[0]) for one, other in zip(was[4], now[4])), default=0.0)


def table(was, now):
    print("| Song | Before | Now | | At most apart |\n|---|---|---|---|---|")
    for number in range(FIRST_SONG, LAST_SONG + 1):
        name = f"{number:02X}:00"
        one, other = was[name], now[name]
        if one[3] == 0:
            print(f"| `{number:02X}` | silent | silent | | |")
            continue
        print(f"| `{number:02X}` | {one[2] / 1000:.2f} s | {other[2] / 1000:.2f} s | {100 * (other[2] / one[2] - 1):+.2f}% | {furthest(one, other):.0f} ms |")


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument("names", nargs="*")
    parser.add_argument("--program", type=Path)
    parser.add_argument("--within", type=float, default=1.0)
    parser.add_argument("--record", action="store_true")
    parser.add_argument("--with", dest="other", type=Path, default=RECORDING)
    parser.add_argument("--table", action="store_true")
    args = parser.parse_args()
    program = args.program or next((path for path in (ROOT / "build" / "bin" / f"simpsons_sound_calls{end}" for end in (".exe", ""))
                                    if path.exists()), None)
    if not program:
        raise SystemExit("build/bin has no simpsons_sound_calls: ninja simpsons_sound_calls")
    start = time.time()
    done = subprocess.run([str(program), *args.names], cwd=ROOT, capture_output=True, text=True)
    if done.returncode:
        raise SystemExit(done.stderr.strip() or f"it stopped ({done.returncode})")
    now = read(done.stdout)
    if args.record:
        RECORDING.write_text("# what the sound tells its voices in every song and every effect (tools/check_sounds.py)\n" + done.stdout,
                             encoding="ascii", newline="\n")
        print(f"{len(now)} sounds recorded, {time.time() - start:.0f} s")
        return 0
    was = read(args.other.read_text(encoding="ascii"))
    if unknown := [name for name in args.names if name not in was]:
        raise SystemExit("no such sound: " + ", ".join(unknown))
    names = args.names or list(was)
    wrong = 0
    for name in names:
        if name not in now:
            problem = "is not there (without the later version's assets it cannot be)" if name.startswith("later:") else "is not there"
        else:
            problem = difference(was[name], now[name], args.within)
        if problem:
            wrong += 1
            print(f"{name}: {problem}")
    if args.table:
        table(was, now)
    apart = max((furthest(was[name], now[name]), name) for name in names if name in now)
    print(f"{len(names) - wrong} of {len(names)} sounds the same, {sum(was[name][3] for name in names):,} calls; at most {apart[0]:.0f} ms apart "
          f"({apart[1]}); {time.time() - start:.0f} s")
    return 1 if wrong else 0


if __name__ == "__main__":
    sys.exit(main())
