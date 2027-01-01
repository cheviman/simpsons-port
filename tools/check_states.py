"""
Name:        check_states.py
Description: save states of the plays of tests/controls: each put back in another run goes on as the play that wrote it
Version:     0.1.0
Created:     01-01-2027
Modified:    01-01-2027
Author:      Sebastian Toyos

Usage: python tools/check_states.py [NAME ...] [--game FILE] [--jobs N] [--places N] [--after N]
  NAME       a play (stage3), all of a version's (simpsons2pj) or one of them (simpsons2pj/stage3); all of them by default
  --places   the states of each play, at even distances along it (4 by default)
  --after    the frames that are compared after each (400 by default): the picture, how the game stands and the sound of each

A state is written in the run of the whole play and read by another process, where the assets are at other addresses.
"""
import argparse
import re
import subprocess
import sys
import time
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
from check_plays import CONTROLS, MADE, ROOT, VERSIONS


def run(game, version, script, *options):
    done = subprocess.run([str(game), "--script", str(script), *(["--rules", version] if version else []), *map(str, options)],
                          cwd=ROOT, capture_output=True, text=True)
    return None if done.returncode == 0 else f"stopped ({done.returncode}): {done.stderr.strip()[-200:]}"


def check(game, version, script, places, after):
    """(the play's name, what is wrong, how many states)"""
    name = f"{version}/{script.stem}".lstrip("/")
    frames = max(int(found) for found in re.findall(r"^(\d+) ", script.read_text(encoding="utf-8"), re.M))
    folder = MADE / "states" / version
    folder.mkdir(parents=True, exist_ok=True)
    at = [frames * place // (places + 1) for place in range(1, places + 1)]
    saves = [folder / f"{script.stem}_{frame}.state" for frame in at]
    whole = folder / f"{script.stem}.txt"
    wrong = run(game, version, script, "--hashes", whole, *(word for pair in zip(at, saves) for word in ("--save-state", *pair)))
    if wrong:
        return name, [wrong], len(at)
    lines = whole.read_text(encoding="ascii").splitlines()
    problems = []
    for frame, save in zip(at, saves):
        last, again = min(frame + after, frames), save.with_suffix(".txt")
        wrong = run(game, version, script, "--hashes", again, "--load-state", save, "--frames", last)
        want = lines[frame:last]
        got = [line for line in again.read_text(encoding="ascii").splitlines() if int(line.split()[0]) > frame]
        if not wrong and want != got:
            first = next((a for a, b in zip(want, got) if a != b), f"{len(got)} frames, not {len(want)}")
            wrong = f"goes another way: {first}"
        if wrong:
            problems.append(f"the state of frame {frame} {wrong}")
        else:
            again.unlink()
            save.unlink()
    whole.unlink()
    return name, problems, len(at)


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument("names", nargs="*")
    parser.add_argument("--game", type=Path)
    parser.add_argument("--jobs", type=int, default=4)
    parser.add_argument("--places", type=int, default=4)
    parser.add_argument("--after", type=int, default=400)
    args = parser.parse_args()
    game = args.game or next((path for path in (ROOT / "build" / "bin" / f"simpsons_game_headless{end}" for end in (".exe", "")) if path.exists()), None)
    if not game:
        raise SystemExit("build/bin has no simpsons_game_headless")
    plays = [(version, path) for version in VERSIONS for path in sorted((CONTROLS / version).glob("*.txt"))]
    if args.names:
        plays = [(version, path) for version, path in plays if {path.stem if not version else "", version or " ", f"{version}/{path.stem}"} & set(args.names)]
    start, wrong, states = time.time(), 0, 0
    with ThreadPoolExecutor(args.jobs) as pool:
        for name, problems, many in pool.map(lambda one: check(game, *one, args.places, args.after), plays):
            states += many
            wrong += len(problems)
            for problem in problems:
                print(f"{name}: {problem}", flush=True)
    print(f"{states - wrong} of {states} states go on the same, of {len(plays)} plays, {time.time() - start:.0f} s")
    return 1 if wrong or not states else 0


if __name__ == "__main__":
    sys.exit(main())
