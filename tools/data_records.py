# license:BSD-3-Clause
# copyright-holders:Sebastian Toyos
"""
Name:        data_records.py
Description: the records of the game's data that lead to other data, and the tables that hold them: how each is in the program
             (for the extractor, which names what they lead to) and in the C (for the generator, which declares them)
Version:     0.1.0
Created:     30-12-2026
Modified:    31-12-2026
Author:      Sebastian Toyos

RECORDS: a record by its name, the bytes it takes in the program and its parts in the C, each

  (its declaration, where it is in the program's record, what it is)

(NAME[n]: so many, one after another), where what it is is u8, s8, u16, s16, a record of bytes and words by its name (a structure
of symbols.txt), or a link:

  Link(kind, of, past, when, many)   the address of data of that kind: 'of' says which bank an address of 6000-7FFF is of (OWN: the
                               record's; a number; Byte(n): the record's byte n says it), 'past' so many bytes on from there
                               (or back), 'when' (byte, mask, value): only of the records whose byte says so, 'many': how many of
                               them the game takes, a number or Times(n, by), the record's byte n times 'by'; with none, as many as
                               its piece of the program has
  Window(kind, bank, at)       the same for two bytes that are a bank and a place from the start of its window
  Self(kind, past)             no part of the program's: what follows the record, so many bytes on from its start

A kind is one of those names, or Table(kind, of): a table of addresses of data of that kind. TABLES: the program's tables of
such records and addresses, by name. A bank is only what the extractor needs to read the program: neither the assets nor the C
have any.
"""
import re
from typing import NamedTuple

import game_profile

OWN = "own"
BONUS, ENDING, SCENES, STAGES, FAT_GOONS, OBSTACLES, ITEMS, ROBOTS = 0x10, 0x11, 0x12, 0x13, 0x15, 0x16, 0x17, 0x19
DREAMLAND_BOSS, SPAWNS, STAGE_8_BOSSES, STAGE_BOSSES, STORIES, GAUGES = 0x1A, 0x1B, 0x1D, 0x1E, 0x1F, 0x20
DEMOS, PALETTES, PALETTE_EFFECTS, TEST_MODE = 0x2C, 0x2D, 0x2E, 0x2F


class Byte(NamedTuple):
    at: int


class Times(NamedTuple):
    at: int
    by: int


class Table(NamedTuple):
    kind: object
    of: object = OWN


class Link(NamedTuple):
    kind: object
    of: object = OWN
    past: int = 0
    when: tuple = None
    many: object = None


class Window(NamedTuple):
    kind: object
    bank: int
    at: int


class Self(NamedTuple):
    kind: object
    past: int


def many(declaration):
    """How many of them a part's declaration has"""
    count = re.search(r"\[(\d+)\]$", declaration)
    return int(count[1]) if count else 1


RECORDS = {
    # the stages' camera
    "stage_slot": (3, [("const struct camera_entry *entries", 0, Link("camera_entry"))]),
    "camera_entry": (4, [("uint16_t x", 0, "u16"),
                         ("const struct camera_check *checks", 2, Link("camera_check", many=4)),
                         ("const struct camera_scroll *scroll", 2, Link("camera_scroll", past=12, many=1))]),
    # the layers' maps and blocks
    # (the rest of a layer's says which one it is, a cell of its tiles and where its scroll and its offsets are: the C has that from its number)
    "layer_map": (18, [("const struct map_area **maps", 6, Link(Table("map_area"))), ("const struct map_area **maps_high", 16, Link(Table("map_area")))]),
    "map_area": (4, [("const struct map_strip *strips", 0, Link("map_strip", Byte(2)))]),
    "map_strip": (2, [("const uint16_t *cells", 0, Link("u16")), ("uint16_t text_cell", 0, "u16")]),
    "block_area": (4, [("const uint8_t *blocks", 0, Link("u8", Byte(2)))]),
    "tile_picture_place": (5, [("uint16_t tiles", 1, "u16"), ("const struct tile_picture *picture", 3, Link("tile_picture", Byte(0))),
                               ("const uint8_t *cells", 3, Link("u8", Byte(0), 3))]),
    # the palettes
    "palette_load": (5, [("const uint16_t *colours", 0, Link("u16", PALETTES, many=Times(4, 16))), ("uint16_t destination", 2, "u16"),
                         ("uint8_t palettes", 4, "u8")]),
    "palette_effect": (4, [("uint8_t extra_colours", 2, "u8"), ("uint8_t delay", 3, "u8"),
                           ("const struct palette_effect_step *steps", 0, Self("palette_effect_step", 4))]),
    "palette_effect_step": (4, [("uint16_t address", 0, "u16"), ("uint8_t repeats", 1, "u8"), ("uint16_t colour", 2, "u16"),
                                ("const struct palette_effect_step *again", 2, Link("palette_effect_step", when=(0, 0xFF, 0x82)))]),
    # the sprites' animations
    "animation_set": (2, [("const struct animation_frame ***animations", 0,
                           Window(Table(Table("animation_frame")), 0, 1))]),
    "animation_frame": (4, [("uint8_t sprites", 0, "u8"), ("uint8_t time", 1, "u8"),
                            ("const struct listed_sprite *list", 2, Link("listed_sprite", when=(0, 0x80, 0))),
                            ("const struct animation_frame *next", 2, Link("animation_frame", when=(0, 0x80, 0x80)))]),
    # the objects
    "object_setup": (6, [("uint8_t kind", 0, "u8"), ("uint8_t animation", 1, "u8"), ("const struct hit_box *box", 2, Link("hit_box")),
                         ("uint8_t life", 4, "u8"), ("uint8_t points", 5, "u8")]),
    "behaviour_choice": (4, [("uint8_t state", 0, "u8"), ("uint8_t flags", 1, "u8"),
                             ("const struct enemy_behaviour *behaviour", 2, Link("enemy_behaviour"))]),
    "let_out": (9, [("uint8_t players", 0, "u8"), ("struct child_object child", 1, "child_object")]),
    "krustyland_door": (4, [("uint8_t wait", 0, "u8"), ("uint8_t unused_x", 1, "u8"),
                            ("const struct door_release *releases", 2, Link("door_release")),
                            ("const struct child_object **released_object", 2, Link(Table("child_object"), past=-2))]),
    "bystander": (4, [("uint8_t kind", 0, "u8"), ("uint8_t place", 1, "u8"),
                      ("const struct bystander_animation_set *animations", 2, Link("bystander_animation_set"))]),
    "random_pose_figure": (4, [("uint8_t kind", 0, "u8"), ("uint8_t attributes", 1, "u8"), ("const uint8_t *poses", 2, Link("u8"))]),
    "pattern_start": (4, [("const uint8_t *pattern", 0, Link("u8")), ("uint8_t kind", 2, "u8"), ("uint8_t animation", 3, "u8")]),
    "path_start": (4, [("const struct path_step *path", 0, Link("path_step")), ("uint8_t wait", 2, "u8"), ("uint8_t lash_time", 3, "u8")]),
    "path_step": (2, [("int8_t direction", 0, "s8"), ("uint8_t speed", 1, "u8"), ("const struct path_step *path", 0, Link("path_step"))]),
    # the demos
    "demo": (12, [("uint8_t players", 0, "u8"), ("uint16_t frames", 1, "u16"), ("uint8_t step", 3, "u8"),
                  ("const struct demo_input *inputs[4]", 4, Link("demo_input", DEMOS))]),
    # the test mode
    "test_palette": (34, [("uint16_t destination", 0, "u16"), ("uint16_t colours[16]", 2, "u16")]),
}

# (records of bytes only, as the program has them)
BYTES = {
    "attack_range": ["uint8_t most_dy", "uint8_t least_dx", "uint8_t most_dx", "uint8_t chance", "uint8_t actions[4]",
                     "uint8_t action_chances[4]"],
    "enemy_behaviour": ["uint8_t moves[5][8]", "struct attack_range ranges[4]"],
    "tile_picture": ["uint8_t width", "uint8_t height", "uint8_t colour"],
}
# (those that symbols.txt has by other parts than the C's: for the extractor)
SHAPES = {
    "hit_box": ["uint8_t damage", "uint8_t attack", "uint8_t box_width", "uint8_t box_depth", "uint8_t box_height", "int8_t box_dx",
                "int8_t box_dy", "uint8_t box_dz"],
    "placement": ["uint16_t object", "uint8_t kind", "uint8_t animation", "uint16_t x", "int16_t z"],
    "portrait_record": ["uint16_t unused_number", "uint8_t kind", "uint8_t animation", "uint16_t x", "int16_t z", "uint8_t shadow_kind",
                        "uint8_t shadow_animation", "uint16_t shadow_x", "uint8_t palette_set", "uint16_t palette_effect",
                        "uint16_t sound", "uint8_t player_bit"],
}

# the enemies' (each kind's own, by the name of the function that gives it where it is of one)
BEHAVIOURS = [*(f"{name}_behaviour" for name in (
    "donut", "fat_goon", "goon", "gorilla", "grabbing_zombie", "knight", "lumberjack", "ninja", "ninja_fighter", "ninja_thrower",
    "one_eared_rabbit", "robot", "zombie")), *(f"{name}_enemy_behaviour" for name in (
        "bomb_goon_set_up", "clown_on_ball_start", "fat_goon_grabber_setup", "fat_goon_jumper_setup", "fat_goon_puncher_setup",
        "fireman_goon_setup", "goon_close_grabber_set_up", "goon_keeps_away_set_up", "goon_striker_set_up",
        "hat_goon_brawler_set_up", "hat_goon_set_up", "mallet_goon_setup", "shovel_goon_set_up", "umbrella_goon_set_up"))]

# The tables that the game reads further than symbols.txt says: how many entries it can ask each for. By the players in the game, whom it
# counts from 1; by a player's state, its weapon or its move; by the scene; by the rank. What is past the table's own is what the original has there
READ_TO = {
    **dict.fromkeys(("stage_3_boss_follow_up_chances_by_players", "football_player_beaten_vitality", "bear_beaten_vitality",
                     "stage_8_boss_beaten_healths_by_players", "stage_8_boss_bombs_by_players", "stage_8_boss_dash_speeds_by_players",
                     "stage_8_boss_invulnerable_times_by_players", "stage_8_boss_jump_speeds_by_players",
                     "stage_8_boss_retreat_speeds_by_players", "stage_8_boss_run_skip_attack_chances_by_players",
                     "stage_8_boss_run_speeds_by_players", "stage_8_boss_stop_throwing_chances_by_players",
                     "stage_8_boss_walk_speeds_by_players"), 5),
    "stage_3_boss_slow_attack_chances_by_players": 4, "bear_attack_delays_by_players": 4, "stage_8_boss_jump_bomb_player_limits": 7,
    "team_move_animation_offsets": 16, "carry_offsets_still": 16, "player_state_classes": 128, "player_walk_velocities": 16,
    "bonus_2_level_object_offsets": 14, "bonus_2_level_object_x_moves": 32, "moes_street_scenery_floor_edge_flags": 33,
    "block_tile_flags": 152 * 16 + 4, "rank_step_times": 12, "football_player_speed_ranges_by_rank": 16,
}

# ... and those that symbols.txt counts up to what follows, which is not theirs: how many they have
COUNTS = {"dreamland_boss_sines": 64, "team_move_box_widths": 4, "flying_saxophone_shot_speeds": 4, "cemetery_umbrella_goon_xs": 5}

TABLES = {
    **{name: "enemy_behaviour" for name in BEHAVIOURS},
    "bear_part_offsets": "cage_part_offset",
    "stage_slots": "stage_slot",
    "layers": "layer_map",
    "bystanders": "bystander",
    "random_pose_figures": "random_pose_figure",
    "shaking_scenery_kinds": "pattern_start",
    "krustyland_doors": "krustyland_door",
    "zombie_behaviours": "behaviour_choice",
    "dreamland_boss_lash_paths": "path_start",
    "dreamland_boss_first_swing_path": "path_step",
    "dreamland_boss_beaten_path": "path_step",
    "animation_sets": "animation_set",
    "animation_sets_high": "animation_set",
    "demos": Table("demo"),
    "palette_effects": Table("palette_effect", PALETTE_EFFECTS),
    "story_scripts": Table("u8"),
    "scripted_object_scripts": Table("u8"),
    "burns_robot_beaten_healths": Table("u8"),
    "burns_robot_quick_attack_chances": Table("u8"),
    "enemy_wave_spawn_lists": Table("timed_spawn"),
    "name_entry_player_records": Table("name_entry_player"),
    "test_mode_texts": Table("u8"),
    "robot_advance_shock_sparks_by_frame": Table("child_object"),
    "robot_near_shock_sparks_by_frame": Table("child_object"),
    "robot_far_shock_sparks_by_frame": Table("child_object"),
    # (those banks.py has as pointers already)
    "bonus_1_player_records": Table("bonus_player"),
    "bonus_placements": Table("placement"),
    "name_entry_pictures": Table("u8"),
    "staff_roll_titles": Table("u8"),
    "staff_roll_names": Table("u8"),
    "absent_player_blanks": Table("u8"),
    "game_texts": Table("u8"),
    "layer_scroll_records": Table("layer_scroll"),
    "police_car_door_lists": Table("let_out"),
    "item_setups": Table("object_setup"),
    "food_move_choices": Table("food_move"),
    "girl_with_food_partners": Table("child_object"),
    "girl_with_food_food_drops": Table("child_object"),
    "item_carrier_setups": Table("object_setup"),
    "item_carrier_items": Table("child_object"),
    "flying_saxophone_volley_shots": Table("child_object"),
    "flying_saxophone_single_shots": Table("child_object"),
    "dreamland_boss_vitality_level_rows": Table("u8"),
    "dreamland_boss_released_objects": Table("child_object"),
    "door_spawn_lists": Table("let_out"),
    "door_glass_enemy_lists": Table("let_out"),
    "door_shop_enemy_lists": Table("let_out"),
    "door_street_enemy_lists": Table("let_out"),
    "burns_robot_hit_boxes": Table("hit_box"),
    "burns_robot_walk_speeds": Table("u8"),
    "profile_moves": Table("profile_move"),
    "profile_texts": Table("u8"),
    "gauge_player_records": Table("gauge_player"),
    "gauge_pictures": Table("u8"),
    "continue_digit_pictures": Table("u8"),
    "test_mode_words": Table("u8"),
    "portrait_records": Table("portrait_record"),
    "hurt_effect_rows": Table("u16"),
    "player_records": Table("player"),
    "stage_music_lists": Table("u16"),
    "resumed_stage_music_lists": Table("u16"),
    "palette_sets": Table("palette_load", PALETTES),
    "palette_sets_high": Table("palette_load", PALETTES),
    "layer_maps": Table("layer_map"),
    "block_scenes_a": Table("block_area"),
    "block_scenes_b": Table("block_area"),
    "block_scenes_a_high": Table("block_area"),
    "block_scenes_b_high": Table("block_area"),
    "layer_modes": Table("layer_mode"),
    "layer_modes_high": Table("layer_mode"),
    "tile_pictures": Table("tile_picture_place"),
    "spawn_list_places": Table(Table("spawn"), SPAWNS),
}

# a version's own shapes of some records (versions/SET/profile.py), {record: (its bytes, {a part's declaration: the version's})}
for record, (size, parts) in getattr(game_profile, "DATA_RECORDS", {}).items():
    RECORDS[record] = size, [(parts.get(declaration, declaration), *rest) for declaration, *rest in RECORDS[record][1]]
