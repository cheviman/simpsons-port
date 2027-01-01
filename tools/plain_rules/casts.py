# license:BSD-3-Clause
# copyright-holders:Sebastian Toyos
"""
Name:        plain_rules/casts.py
Description: what only the game can tell decompiler/casts.py
Version:     0.1.0
Created:     30-12-2026
Modified:    30-12-2026
Author:      Sebastian Toyos
"""
from pathlib import Path

# what the C uses besides its own: the runtime's functions and macros, and what it reads the data with until by_name.py
# (what this pass is given still has the memory by its places: the headers of then, tools/placed)
PLACED = Path(__file__).resolve().parents[1] / "placed" / "game"
HEADERS = [PLACED / "screen.h", PLACED / "memory.h", PLACED / "places.h", PLACED / "support.h",
           Path(__file__).with_name("data_by_place.h")]
# the least and the most a number can be, where the C it is read in does not say it
RANGES = {
    # how much more than the arcade's a port's screen shows at a side (support.h)
    "SCREEN_MORE_LEFT": (0, 0x1000), "SCREEN_MORE_RIGHT": (0, 0x1000),
    # one for each of the four bits of players_playing, and 1 where there is none (count_players_in_game: no one else writes it)
    "work_ram.player_count": (0, 4),
    # every write is one of these numbers (0 to 4), all of them constants
    "work_ram.map_area": (0, 4),
    # the four players, one after another (bonus_2_contest, bonus_2_set_up_players, bonus_2_intro_set_up)
    "work_ram.bonus_2_player_number": (0, 4),
    # which of a behaviour's four ranges it is, one after another from the first (enemy_find_attack_range)
    "range - first_range": (0, 3),
}
