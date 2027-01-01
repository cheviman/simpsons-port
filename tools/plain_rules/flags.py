# license:BSD-3-Clause
# copyright-holders:Sebastian Toyos
"""
Name:        plain_rules/flags.py
Description: what only the game can tell decompiler/flags.py
Version:     0.1.0
Created:     30-12-2026
Modified:    30-12-2026
Author:      Sebastian Toyos
"""
import runpy
from pathlib import Path

# the runtime's headers and the ranges of the game's numbers, as casts.py has them
_CASTS = runpy.run_path(str(Path(__file__).with_name("casts.py")))
HEADERS, RANGES = _CASTS["HEADERS"], _CASTS["RANGES"]

# the runtime's functions that answer 0 or 1 (support.h: the carry of a sum of two decimal numbers, "a + b > 0x99u")
ANSWERS = {"bcd_add8_carry"}

# the runtime's functions that write nothing of the game's memory, as loops.py has them
CALM = runpy.run_path(str(Path(__file__).with_name("loops.py")))["CALM"]

# bytes of the state that are set and cleared as a flag is, and are a number
NUMBERS = {
    "work_ram.coins_inserted",                 # how many (coin_inserted adds one for each)
    "work_ram.enemies_entered",                # one more for each that comes in (object_lists.c)
    "work_ram.players_going_on",               # one more for each (end_game)
    "work_ram.girl_with_food_drop_count",
    "work_ram.test_coinage_line",              # which line of the two
    "work_ram.camera_entry_advance",           # the C only clears it: what it is given has another name
    "object.bouncing_prop.carrier_kind",       # a kind of object
    "object.stage_end_jumper.legs_flown",
}
# and those that are one by their name and by all that is asked of them, though they are given other numbers than 0 and 1
FLAGS = {
    "work_ram.camera_x_held",                  # 1, or one less than 0 (stage_events.c)
    "work_ram.layer_a_edges_on", "work_ram.layer_b_edges_on", "work_ram.layer_columns_on", "work_ram.layer_rows_on",
    "work_ram.stage_scrolls_on",               # these five from the bytes of the stage's scroll record
    "work_ram.players_all_idle", "work_ram.players_stop_request", "work_ram.police_car_stop_signal",
    "work_ram.attract_sound",                  # the option's byte
    "work_ram.frame_marked",                   # a bit of the frame's head, 0x10
    "work_ram.hold_both_scrolls", "work_ram.screen_flip_option",       # (a stage's record and the options put them there)
    "work_ram.balloons_growing",               # every balloon's too_small together
    "object.entrance_pending", "object.hit_from_behind", "object.robot.flashing", "object.player.attack_started",
    "object.player.blow_landed",               # which hit it was, and only asked whether there was one
    "object.running_animal.fast", "object.running_animal.quiet", "object.cemetery_obstacle.holds_food",
    "object.sideshow_bob.drop_asked", "object.enemy_hurt.vanishes", "object.boss_door.open",
    "object.platform_scenery.held_up", "object.dreamland_boss.bounced_across", "object.dreamland_boss.bounced_in_depth",
}
# a flag that says what is not: what its opposite is called, and the functions that answer it
TURNED = {}
