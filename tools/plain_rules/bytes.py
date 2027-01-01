# license:BSD-3-Clause
# copyright-holders:Sebastian Toyos
"""
Name:        plain_rules/bytes.py
Description: what only the game can tell decompiler/bytes.py
Version:     0.1.0
Created:     30-12-2026
Modified:    30-12-2026
Author:      Sebastian Toyos
"""
from pathlib import Path

# (what this pass is given still has the memory by its places: the headers of then, tools/placed)
PLACED = Path(__file__).resolve().parents[1] / "placed/game"
HEADERS = [PLACED / "screen.h", PLACED / "memory.h", PLACED / "places.h", PLACED / "support.h"]
