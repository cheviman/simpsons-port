# license:BSD-3-Clause
# copyright-holders:Sebastian Toyos
"""
Name:        plain_rules/carry_bits.py
Description: the parameters and results that only had what was left in the carry, for decompiler/carry_bits.py
Version:     0.1.0
Created:     31-12-2026
Modified:    31-12-2026
Author:      Sebastian Toyos
"""
DOUBLED = "the top bit of the number a jump by a table was made with, and the numbers of its cases do not have it"
PARAMS = {
    "stage_7_boss_blink_out: action_high_bit": DOUBLED,
    "wrestler_blink_out: action_high_bit": DOUBLED,
    "krusty_balloon_throw_right: side_high_bit": DOUBLED,
    "krusty_balloon_throw_left: side_high_bit": DOUBLED,
    "krusty_balloon_throw_spread: side_high_bit": DOUBLED,
}
RESULTS = {
    "stage_7_boss_set_animation": "the top bit of the animation's number, doubled for its table: the numbers it is called with are 0 to 13",
    "stage_7_boss_go_idle": "what stage_7_boss_set_animation left",
}
# {a case's name: its number}
NUMBERS = {"STAGE_7_BOSS_BEATEN_WAIT": 0, "STAGE_7_BOSS_BLINK_OUT": 1, "WRESTLER_BEATEN_WAIT": 0, "WRESTLER_BLINK_OUT": 1,
           "KRUSTY_BALLOON_THROW_RIGHT": 0, "KRUSTY_BALLOON_THROW_SPREAD": 1, "KRUSTY_BALLOON_THROW_LEFT": 2}
