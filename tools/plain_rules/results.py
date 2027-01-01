# license:BSD-3-Clause
# copyright-holders:Sebastian Toyos
"""
Name:        plain_rules/results.py
Description: what only the game can tell decompiler/results.py
Version:     0.1.0
Created:     30-12-2026
Modified:    30-12-2026
Author:      Sebastian Toyos
"""
import runpy
from pathlib import Path

LOOPS = runpy.run_path(str(Path(__file__).with_name("loops.py")))
CALM, BANKS = LOOPS["CALM"], LOOPS["BANKS"]

# of the runtime's, those whose answer is only of what they are given: they read nothing of the memory
PURE = ("data_place", "bcd_add8", "bcd_add8_carry", "bcd_add16", "konami_divx")

# (a function, what it leaves by a pointer): (the same, as who calls it finds it; where that holds: None, always, or (a flag it
# leaves too, True or False): where that is, or is not, 0; what to ask first where a caller reads it without looking at the
# flag; why)
SAID = {
    ("find_free_palette_job", "p_no_free_job"): (
        "ram.palette_jobs_left == 0u", None, None,
        "it counts the jobs left to look at there, and gives up when it comes to 0"),
    ("player_check_screen_edges", "p_no_crash"): (
        "*p_blocked_ahead == 0u || player->vitality != 0u", None, None,
        "where it stops the player it says a crash by its vitality alone, which it does not change"),
    ("stage_boss_check_hit", "p_beaten"): (
        "object->vitality == 0u", ("p_not_hit", False), None,
        "it puts a 0 there when it is beaten; else it has more than the limit, which is 0 or more"),
    ("stage_boss_check_hit", "p_striker"): (
        "OBJECT(object->hit_by)", ("p_not_hit", False), None,
        "stage_boss_note_beater gives that same object"),
    ("stage_8_boss_take_hit", "p_beaten"): (
        "boss->vitality == 0u", ("p_not_hit", False), None,
        "as in stage_boss_check_hit"),
    ("find_nearest_player", "p_nearest"): (
        "OBJECT(ram.nearest_player_found)", ("p_player_found", True), "ram.stage_player_count != 0u",
        "it is what it keeps there; with no player in the stage it looks for none and leaves the caller's as it was"),
    ("enemy_find_attack_range", "p_distance_high"): (
        "(*p_range)->chance", ("p_in_range", True), None,
        "the chance of the range it found; the distance it is in the other ways is read by no one"),
    ("stage_boss_find_near_player", "p_playing_bits"): (
        "ram.players_playing >> 4", ("p_player_near", False), None,
        "it has looked at the four players' bits, one at a time"),
    ("palette_effect_command", "p_step"): (
        "palette_job->effect.step", ("p_effect_ended", False), None,
        "the commands that go on leave there the step they give, and what it is given was read from there"),
    ("test_menu_update", "p_menu_line"): (
        "(uint8_t)konami_divx((int8_t)BYTE_VARIABLE(ram.test_menu_cursor_variable)->value, 3u)", ("p_line_chosen", True), None,
        "the number of the line the cursor is at, which has 3 bytes"),
}

# a function that gives an object or none: (the object its search ended at when there was none, which some caller goes on with
# without asking; why)
NOWHERE = {
    "vector_spawn_child": (
        "AFTER(OBJECT(object_lists[record->list]), object_list_sizes[record->list])",
        "take_free_object leaves the place after the list's last object"),
}

# a function that says no: what it says is the contrary
CONTRARY = {
    "stage_boss_check_hit": "hit",
    "stage_8_boss_take_hit": "hit",
}

# of a function's results, none of them a yes or no: the one it returns
RETURNED = {
    "test_print": "p_text",
}

FUNCTIONS = {
    # both callers print 99 for more than 99
    "gauges_at_most_99": [
        ("*p_bcd = bcd;", "if (past_99) bcd = 0x99u; *p_bcd = bcd;", "what its callers put there past 99")],
    "gauges_draw": [
        ("credits_bcd = credits_bcd_2; if (past_99) credits_bcd = 0x99u;", "credits_bcd = credits_bcd_2;", "gauges_at_most_99 says 99 itself")],
    "gauge_draw_player": [
        ("lives_bcd = lives_bcd_2; if (past_99) lives_bcd = 0x99u;", "lives_bcd = lives_bcd_2;", "gauges_at_most_99 says 99 itself")],
}
