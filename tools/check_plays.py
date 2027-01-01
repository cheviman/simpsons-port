"""
Name:        check_plays.py
Description: plays the scripts of tests/controls and compares each with its recording: whether a change of the C changes the game
Version:     0.1.0
Created:     01-01-2027
Modified:    01-01-2027
Author:      Sebastian Toyos

Usage: python tools/check_plays.py [NAME ...] [--game FILE] [--jobs N] [--record] [--random SEEDS] [--assets WHAT]
  NAME       a play (stage3), all of a version's (simpsons2pj) or one of them (simpsons2pj/stage3); all of them by default
  --game     the headless game (build/bin/simpsons_game_headless by default)
  --jobs     plays at a time (4 by default)
  --record   writes the recordings in place of comparing: only for a change that has to change the game, once it is known to be right
  --assets   what the game takes its data from in place of assets/: the ROM set's .zip or a pack (game/assets.h)
  --random   besides, the stages with the controls at random: the seeds, "1" or "1-4". Their scripts are made in build/plays

tests/controls/ has the plays of the game for four and, in simpsons2p/ and simpsons2pj/, those of the rules of the other two versions
(game/rules.h). A recording (tests/recordings/, runtime/include/game/play_record.h) has the digests of the play's pictures, of how the game
stands and of its sound every 60 frames. It needs the game's assets, and nothing else.
"""
import argparse
import random
import re
import subprocess
import sys
import time
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
CONTROLS, RECORDINGS, MADE = ROOT / "tests" / "controls", ROOT / "tests" / "recordings", ROOT / "build" / "plays"
VERSIONS = {"": 4, "simpsons2p": 2, "simpsons2pj": 2}       # the folders of the plays, and how many seats each has
WHAT = ("pictures", "states", "sounds")
RANDOM_FRAMES = 14000


def random_script(version, stage, seed):
    """The script of a stage with the controls at random: they walk right more than left, up and down, attack and jump. What the
    stage's own puts in the game stays"""
    pick, lines, players = random.Random(f"{stage}.{seed}"), [], VERSIONS[version]
    for line in (CONTROLS / version / f"{stage}.txt").read_text(encoding="utf-8").splitlines():
        found = re.match(r"(\d+) (\w+)", line)
        if found and int(found[1]) < RANDOM_FRAMES and (found[2] in ("step", "lives") or int(found[1]) < 1700):
            lines.append((int(found[1]), line.split("#")[0].rstrip()))
    for player in range(1, players + 1):
        at, held = 1700 + 7 * player, []
        while at < RANDOM_FRAMES - 100:
            lines += [(at, f"{at} release {key}{player}") for key in held]
            held = [key for key in (pick.choices(["right", "left", ""], [6, 3, 2])[0], pick.choices(["up", "down", ""], [3, 3, 3])[0]) if key]
            lines += [(at, f"{at} hold {key}{player}") for key in held]
            long = pick.randint(8, 70)
            press = at + 2
            while press < at + long:
                what, frames = pick.choices(["attack", "jump", ""], [5, 1.5, 3])[0], pick.randint(2, 6)
                if what:
                    lines.append((press, f"{press} press {what}{player} {frames}"))
                press += frames + pick.randint(3, 16)
            at += long + 8
    lines.sort(key=lambda line: line[0])
    path = MADE / version / f"{stage}_random_{seed}.txt"
    path.parent.mkdir(parents=True, exist_ok=True)
    path.write_text("\n".join([f"# {stage} with the controls at random ({seed})", *(line for _, line in lines), f"{RANDOM_FRAMES} end"]) + "\n",
                    encoding="utf-8", newline="\n")
    return path


def rows(path):
    return [line.split() for line in path.read_text(encoding="ascii").splitlines()] if path.exists() else []


def play(game, version, script, record, but=None, assets=None):
    """(the play's name, what is wrong with it or None, its frames)"""
    name = f"{version}/{script.stem}".lstrip("/")
    kept = RECORDINGS / version / f"{script.stem}.txt"
    made = kept if record else MADE / "recordings" / version / f"{script.stem}.txt"
    made.parent.mkdir(parents=True, exist_ok=True)
    done = subprocess.run([str(game), "--script", str(script), "--record", str(made), *(["--rules", version] if version else []),
                           *(["--assets", assets] if assets else [])],
                          cwd=ROOT, capture_output=True, text=True)
    got = rows(made)
    frames = int(got[-1][0]) if got else 0
    if done.returncode:
        return name, f"stopped ({done.returncode}): {done.stderr.strip()[-200:]}", frames
    if record:
        return name, None, frames
    want = rows(kept)
    if not want:
        return name, "has no recording", frames
    wrong = []
    for column, what in enumerate(WHAT, 1):
        if what == but:
            continue
        first = next((int(a[0]) for a, b in zip(want, got) if a[column] != b[column]), None)
        if first is not None:
            wrong.append(f"its {what} are others from frames {first - 59} to {first} on")
    if len(want) != len(got):
        wrong.append(f"{len(got)} lines, not {len(want)}")
    return name, "; ".join(wrong) or None, frames


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument("names", nargs="*")
    parser.add_argument("--game", type=Path)
    parser.add_argument("--jobs", type=int, default=4)
    parser.add_argument("--record", action="store_true")
    parser.add_argument("--random", default="")
    parser.add_argument("--but", choices=WHAT, help="what is not compared: the sounds, where only how it sounds was changed")
    parser.add_argument("--assets")
    args = parser.parse_args()
    game = args.game or next((path for path in (ROOT / "build" / "bin" / f"simpsons_game_headless{end}" for end in (".exe", "")) if path.exists()), None)
    if not game:
        raise SystemExit("build/bin has no simpsons_game_headless")
    plays = [(version, path) for version in VERSIONS for path in sorted((CONTROLS / version).glob("*.txt"))]
    if args.random:
        first, _, last = args.random.partition("-")
        plays += [(version, random_script(version, f"stage{stage}", seed)) for version in VERSIONS
                  for seed in range(int(first), int(last or first) + 1) for stage in range(1, 9)]
    if args.names:
        known = {name for version, path in plays for name in (path.stem, version, f"{version}/{path.stem}")}
        if unknown := set(args.names) - known:
            raise SystemExit("no such play: " + ", ".join(sorted(unknown)))
        plays = [(version, path) for version, path in plays if {path.stem if not version else "", version or " ", f"{version}/{path.stem}"} & set(args.names)]
    start, wrong, frames = time.time(), 0, 0
    with ThreadPoolExecutor(args.jobs) as pool:
        for name, problem, many in pool.map(lambda one: play(game, *one, args.record, args.but, args.assets), plays):
            frames += many
            if problem:
                wrong += 1
                print(f"{name}: {problem}", flush=True)
    what = "recorded" if args.record else "the same"
    print(f"{len(plays) - wrong} of {len(plays)} plays {what}, {frames:,} frames, {time.time() - start:.0f} s")
    return 1 if wrong else 0


if __name__ == "__main__":
    sys.exit(main())
