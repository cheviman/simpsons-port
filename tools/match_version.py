"""
Name:        match_version.py
Description: runs the shared core's versions.py (tools/core) for this game: symbols.txt and sound_symbols.txt carried to
             another version of the game (simpsons2p, simpsons2pj)
Version:     0.1.0
Created:     25-11-2026
Modified:    25-11-2026
Author:      Sebastian Toyos

The script is the core's (arcade-decomp, which tools/core holds); tools/game_profile.py tells it about this game.
Its usage is the core's.
"""
import runpy
import sys
from pathlib import Path

TOOLS = Path(__file__).resolve().parent
sys.path[:0] = [str(TOOLS / "core"), str(TOOLS)]
runpy.run_module("versions", run_name="__main__")
