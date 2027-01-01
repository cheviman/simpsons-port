# license:BSD-3-Clause
# copyright-holders:Sebastian Toyos
"""
Name:        plain_rules/literals.py
Description: what only the game can tell decompiler/literals.py
Version:     0.1.0
Created:     30-12-2026
Modified:    30-12-2026
Author:      Sebastian Toyos
"""
import runpy
from pathlib import Path

# (the ranges of the game's numbers, and what the C uses besides its own: casts.py's, whose types these are)
_casts = runpy.run_path(str(Path(__file__).with_name("casts.py")))
RANGES = _casts["RANGES"]
HEADERS = [*_casts["HEADERS"], _casts["PLACED"].parent / "konami" / "ops.h"]
