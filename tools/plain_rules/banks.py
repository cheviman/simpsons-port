# license:BSD-3-Clause
# copyright-holders:Sebastian Toyos
"""
Name:        plain_rules/banks.py
Description: what only the game can tell decompiler/banks.py
Version:     0.1.0
Created:     30-12-2026
Modified:    30-12-2026
Author:      Sebastian Toyos

The 053248 sees its program as 64 banks of 8 KB, one at a time at 6000-7FFF, and the last four always at 8000-FFFF. The
functions that run in the window read the data of their own bank; the 33 that are always there and read data of the window are
the ones the rules below are about, with what each reads (07xxxx: its place in the program).
"""
PLACES = 0x100000              # (the decompiler's keys of the program's data start here: konami_cpu/emit.py)
FIXED, WINDOW = 0x78000, 0x2000


def bank_of(key):
    """The number of the bank a place of the program is in; None: it is always there"""
    place = key - PLACES if key >= PLACES else key
    return None if place >= FIXED else place // WINDOW


BANK = "ram.window_bank"

# Each called after what most of it is for: the functions it holds and the data beside them (symbols.txt, the assets). The
# ones that hold only sprites' animations, maps and blocks have no name: their numbers are in the tables that lead to them.
DATA = {
    0x10: ("BONUS_DATA", "the two bonus stages, the wrestler"),
    0x11: ("ENDING_DATA", "the ending, the name entry and the high scores, stage 7's boss"),
    0x12: ("SCENES_DATA", "the scenes that end the stages, the game's texts"),
    0x13: ("STAGES_DATA", "the stages' camera and title cards, the first story, Krusty's balloon"),
    0x14: ("GOONS_DATA", "the goons"),
    0x15: ("FAT_GOONS_DATA", "the fat goons, the stages' props"),
    0x16: ("OBSTACLES_DATA", "the obstacles and the scenery that moves"),
    0x17: ("ITEMS_DATA", "the items, the people around"),
    0x18: ("ZOMBIES_DATA", "the zombies and the others of stages 3 and 4"),
    0x19: ("ROBOTS_DATA", "the robots and the ninjas"),
    0x1A: ("DREAMLAND_BOSS_DATA", "Dreamland's boss"),
    0x1B: ("SPAWNS_DATA", "the lists of what each stage puts in, the doors"),
    0x1C: ("PLAYERS_DATA", "the players"),
    0x1D: ("STAGE_8_BOSSES_DATA", "stage 8's bosses, the steps of a zoomed sprite"),
    0x1E: ("STAGE_BOSSES_DATA", "the other stages' bosses"),
    0x1F: ("STORIES_DATA", "the stories, the players' second sprites"),
    0x20: ("GAUGES_DATA", "the players' gauges, the opening"),
    0x2C: ("DEMO_DATA", "the demos' controls"),
    0x2D: ("PALETTES_DATA", "the palettes"),
    0x2E: ("PALETTE_EFFECTS_DATA", "the palettes' effects"),
    0x2F: ("TEST_MODE_DATA", "the test mode"),
}

ALWAYS = {
    "demo_start": (("demos[",), "the three demos' records are at 07E6A7-07E6CA"),
    "find_layer_column": (("map->maps", "area_lists["), "the layers' maps by scene and area are at 07ECF9-07EF54"),
    "find_layer_row": (("map->maps", "area_lists["), "the layers' maps by scene and area are at 07ECF9-07EF54"),
}

ENEMY = "ENEMY_DATA(object)"
RUNS = ("run_enemies chooses the bank of the enemy's type (enemy_banks) before it runs it, and its behaviour and its boxes are "
        "that bank's or always there; so is the bank of every action its behaviours name (action_banks), but the goons' "
        "own, whose behaviour is always there. The enemies' types of list 1 that get here (unused_goon_update) are never put in")
OF = {
    ("enemy_pick_action", "object->behaviour"): (ENEMY, RUNS),
    ("enemy_pick_move", "object->behaviour"): (ENEMY, RUNS),
    ("enemy_back_to_thinking_after_animation", "object->hit_box"): (ENEMY, RUNS),
    ("enemy_hurt_recover", "object->hit_box"): (ENEMY, RUNS),
    ("enemy_hurt_get_up", "object->hit_box"): (ENEMY, RUNS),
}

BESIDE = {
    ("start_object_from_setup", "object->hit_box"):
        ("setup", "the box a setup names is in its own bank, or always there: all the setups of the assets"),
}

# (its two branches choose from the two tables of the kinds' animations)
HELD = {"draw_object": "animation_data"}

# 079D10 / 079D90 "LDX $602A" and 07932D "LDX $6021": the word at the start of the bank says where the table is
WORDS = {"zoom_steps_address": "zoom_steps", "game_texts_address": "game_texts"}

ROWS = {
    "struct hurt_effect_row": ("uint16_t", "normal", "a row's six palette effects, by the shade the boss is at"),
}

NUMBERS = (
    "/* the data of an enemy's kind: its behaviour, its hit boxes */",
    "#define ENEMY_DATA(enemy) enemy_banks[(int8_t)(enemy)->type]",
)
