# license:BSD-3-Clause
# copyright-holders:Sebastian Toyos
"""
Name:        plain_rules/loops.py
Description: what only the game can tell decompiler/loops.py
Version:     0.1.0
Created:     30-12-2026
Modified:    30-12-2026
Author:      Sebastian Toyos
"""

# the runtime's functions (runtime/include/game/support.h) that write nothing of the game's memory
CALM = ("data_word", "data_place", "bcd_add8", "bcd_add8_carry", "bcd_add16", "konami_divx",
        "tile_colour_at", "two_tile_colours_at", "palette_colour_at", "unreachable", "invalid_jump")
# its macros that find the program's data by the bank the game chose
BANKS = ("DATA_LIST", "DATA_AT", "DATA8", "DATA16", "DATA8S", "DATA16S", "TABLE8", "TABLE16")
