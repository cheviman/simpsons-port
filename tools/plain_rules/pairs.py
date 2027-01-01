# license:BSD-3-Clause
# copyright-holders:Sebastian Toyos
"""
Name:        plain_rules/pairs.py
Description: what only the game can tell decompiler/pairs.py
Version:     0.1.0
Created:     30-12-2026
Modified:    30-12-2026
Author:      Sebastian Toyos
"""

PHASE = ("phase", "wait")               # (what a stage boss does, and the frames it does it)

# {(function, variable): (what its high byte is, what its low one is)}
PAIRS = {
    ("stage_boss_set_state", "state_wait"): PHASE,
    ("football_player_run", "state_wait"): PHASE,
    ("bear_face_player", "state_wait"): PHASE,
    ("bear_walk", "state_wait"): PHASE,
    ("bear_check_hit", "state_wait"): PHASE,
    ("stage_8_boss_bomb_set_state", "state_wait"): ("phase", "timer"),
    ("request_palette_sets", "request"): ("loads", "set"),
    ("request_palette_sets", "loads_and_set"): ("asked_loads", "asked_set"),
    ("request_palette_fade", "request"): ("ranges", "frames"),
    ("request_white_flash", "request"): ("flash_layers", "frames"),
    ("request_white_flash", "flash_request"): ("asked_layers", "asked_frames"),
    ("player_start_throw_throwable", "held_look"): ("held_kind", "held_animation"),
    ("player_start_throw_throwable", "masked_look"): ("plain_kind", "plain_animation"),
    ("player_set_animation", "kind"): ("held_kind", "held_animation"),
    ("player_set_animation", "held_look"): ("plain_kind", "plain_animation"),
    ("player_start_effect", "kind"): ("effect_kind", "effect_animation"),
    ("bonus_results_place_next", "sign_kind"): ("sign_kind", "sign_animation"),
    ("bonus_results_place_after_wait", "text"): ("sign_kind", "sign_animation"),
    ("goon_delayed_start", "heading"): ("direction", "speed"),
    ("attract_clear_profile", "palettes"): ("loads", "set"),
    ("player_start_move", "move_hit"): ("damage", "hit"),
    ("player_set_move_with_hit", "move_hit"): ("damage", "hit"),
}

# {function: what the word goes on as}
JOINED = {
    "player_set_move_with_hit": "the damage and the hit, for its jump version",
}

# {"structure.field": (its high byte's field, its low one's)}
FIELDS = {
    "object.stage_boss.phase_and_wait": ("phase", "wait"),
    "object.stage_8_boss_bomb.phase_and_timer": ("phase", "state_timer"),
    "work_ram.palette_request_word": ("palette_request_bits", "palette_request_argument",
                                      ("request_palette_sets", "request_palette_fade", "request_white_flash")),
    "object.target_dy": ("player.controls", "player.controls_pressed", ("player_run",)),
    "work_ram.new_high_score": ("new_high_score_initial_1", "new_high_score_initial_2", ("player_join", "name_entry_save")),
    "work_ram.placed_sign": ("placed_kind", "placed_animation", ("bonus_results_place_next",)),
    "queued_job.job": ("kind", "argument", ("queue_job",)),
    "object.running_animal.look": ("look_kind", "look_animation"),
    "object.goon_delayed.heading": ("direction", "speed"),
    "object.player.move_hit": ("move_damage", "move_attack"),
    "work_ram.orbit_angle_and_radius": ("orbit_angle", "orbit_radius"),
    "work_ram.chain_direction_and_distance": ("chain_direction", "chain_distance"),
    "work_ram.shade_arguments": ("shade_vitality_step", "shade_effect_row"),
}
