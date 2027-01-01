# license:BSD-3-Clause
# copyright-holders:Sebastian Toyos
"""
Name:        plain_rules/fields.py
Description: what only the game can tell decompiler/fields.py
Version:     0.1.0
Created:     30-12-2026
Modified:    30-12-2026
Author:      Sebastian Toyos
"""
# {"structure.field": the names of its two bytes}, where the fields they are copied to are not names of their own there
NAMES = {
    # (portrait_start gives them to the object after the portrait's, its shadow, whose own the record has already)
    "portrait_record.shadow_kind": ("shadow_kind", "shadow_animation"),
}
# {function: (two fields that hold the same there, the name of what they are worked out in)}: the program steps an object's two
# zooms by one addition, 0101 for one each, and compares both at once with 4040. Where each object starts sets the two to the
# same number, every other write to them is the same step to both, and none takes them past a byte:
_ZOOM = ("zoom_x", "zoom_y", "zoom")
ALIKE = {
    "fat_goon_descent_fall": _ZOOM,          # (10 where it starts to fall, up to 40)
    "dream_ball_fling_grow": _ZOOM,        # (60 in dream_ball_fling_start, down to 10)
    "boulder_bounce": _ZOOM,                 # (40 where the boulder starts, down to 20)
    "boulder_fall_away": _ZOOM,          # (the same boulder, up to 80 by twos)
    "running_animal_knocked_away": _ZOOM,    # (40 in running_animal_knocked, down to 20)
    "running_animal_knocked_back": _ZOOM,    # (then back up to 40)
    "food_eaten_grow": _ZOOM,              # (40 where each food starts, 32 frames down)
    "bluebird_launch_fly": _ZOOM,            # (10 in bluebird_wait_launch, 3 a frame for 16 frames)
    "knight_grow": _ZOOM,                  # (80 where it jumps, down to 40)
    "bouncing_prop_shrink_away": _ZOOM,      # (40 in bouncing_prop_leave_start, 3 a frame for 63 frames: FD)
    "bouncing_prop_fall_in": _ZOOM,          # (FF where it starts to fall, down by eights to 40)
    "donut_fly_up_and_grow": _ZOOM,        # (60 where the donut starts, down to 10)
    "flying_saxophone_leap_in": _ZOOM,       # (80 in flying_saxophone_setup, 33 frames down: its z speed, 200, less 10 a frame)
    "flying_saxophone_descend": _ZOOM,       # (then down by twos to 40)
    "dreamland_boss_shrink": _ZOOM,            # (10 where it starts, up to 40)
    "enemy_defeated_shrink": _ZOOM,          # (40 in the steps before it, 23 frames up)
}
