# license:BSD-3-Clause
# copyright-holders:Sebastian Toyos
"""
Name:        native.py
Description: The Simpsons' state as C has it: what decompiler/native.py is told of it
Version:     0.1.0
Created:     30-12-2026
Modified:    31-12-2026
Author:      Sebastian Toyos

What each table is, decompiler/native.py says. The functions here are those where the original takes the place of a record for a
number of another kind, or a number for the place of a record: what the C says of each is what the original does with it.
"""
import runpy
from pathlib import Path

RECORDS = {
    "sprite_entry": ("sprites", 256, 0x2000),
    "depth_row": ("depth_rows", 192, 0x3000),
    "name_entry_slot": ("name_entry_records", 4, 0x3842),
    "name_initials": ("name_entry_initials", 4, 0x3852),
    "name_entry_rank": ("name_entry_ranking", 4, 0x3860),
    "palette_job": ("palette_job_slots", 64, 0x3C00),
    "coin_slot": ("coin_slots", 4, 0x4817),
    "player_input": ("player_controls", 4, 0x4840),
    "queued_sound": ("sound_queue", 30, 0x4904),
    "queued_job": ("job_queue", 30, 0x4944),
    "high_score_record": ("high_scores", 10, 0x4980),
    "player_values": ("player_variables", 4, 0x49D0),
    "player_counters": ("player_gauges", 4, 0x4A00),
    "object": ("objects", 33, 0x4A40),
    "demo_playback": ("demo_playbacks", 4, 0x5810),
}
# (records that were a link in an object, by the link's place: the link is a field now; and a value by its place, a pointer to it)
GONE = ("object_variable", "story_child_slot", "byte_variable", "word_variable", "floor_cell", "floor_map_cell", "map_offset",
        "scroll_axis", "bcd_word")

# ---- the variables ----
GROUPS = {
    "stage_run_variables": (0x1840, 0x1860, "what a stage has of its own while it runs"),
    "object_run_variables": (0x1860, 0x18E0, "what the objects of a stage count and share"),
    "scene_variables": (0x18E0, 0x1900, "a scene's"),
    "name_entry_variables": (0x3840, 0x3870, "the entry of the names"),
    "play_variables": (0x4860, 0x4900, "a play's"),
    "stage_variables": (0x4870, 0x4900, "a stage's"),
    "demo_variables": (0x5800, 0x5900, "the demo's"),
    "test_mode_variables": (0x5900, 0x59F0, "the test mode's"),
}
# (the original clears each of these as a block of its memory)
CLEARS = {
    "scene_variables": ("clear_scene_variables", "Clears the variables of a scene.", "reset_for_stage"),
    "object_run_variables": ("clear_object_run_variables", "Clears what the objects of a stage count and share.", "reset_for_stage"),
    "stage_run_variables": ("clear_stage_run_variables", "Clears what a stage has of its own while it runs.", "reset_for_stage"),
    "stage_variables": ("clear_stage_variables", "Clears a stage's variables: its map, its camera and its layers.", "reset_for_stage"),
    "play_variables": ("clear_play_variables", "Clears a play's variables, and a stage's.", "reset_for_stage", "stage_variables"),
    "name_entry_variables": ("clear_name_entry_variables", "Clears the variables of the entry of the names.", "reset_for_stage"),
    "test_mode_variables": ("clear_test_mode_variables", "Clears the test mode's variables.", "reset_for_stage"),
}
FORGETS = [
    ("clear_object_kind_fields", "object", "hit_box", "Clears what an object has of its kind's own, and its hit box; the rest of what every kind has stays.", "clear_objects"),
    ("clear_object_doings", "object", "damage", "Clears what an object does, and what it has of its kind's own: what it is, where it is and how it looks stay.",
     "clear_objects", "clear_object_kind_fields", "hit_box"),
]
SECTIONS = {
    0x2000: "the screen's sprites, and the first object of each depth: each leads to the next", 0x3C00: "the palettes' jobs",
    0x4000: "the floor's height at each cell of layer A", 0x4800: "the game's mode and its steps", 0x480E: "the cabinet, its coins and its controls",
    0x4850: "who plays", 0x4900: "the queues of the sounds and of the jobs", 0x4980: "the high scores, and what each player has",
    0x4A40: "the objects", 0x5910: "... and its cursors", 0x59F0: "the settings the EEPROM keeps",
}
SCRATCH = (0x48E8, 0x48FF)
ROWS = {
    "play_statuses": ("uint8_t", 0x49F0, 4, {"marge_play_status": "0", "homer_play_status": "1", "bart_play_status": "2",
                                             "lisa_play_status": "3"}),
    "name_entry_repeat_waits": ("uint8_t", 0x3868, 4, {}),
    "results_places": ("uint8_t", 0x48F0, 4, {"results_marge_place": "0", "results_homer_place": "1", "results_bart_place": "2",
                                              "results_lisa_place": "3"}),
    # (the EEPROM's cells from 68 on)
    "settings": ("uint8_t", 0x59F0, 22, {"coin_setting": "SETTING_COINAGE", "difficulty_option": "SETTING_DIFFICULTY",
                                         "lives_option": "SETTING_LIVES", "attract_sound_option": "SETTING_ATTRACT_SOUND",
                                         "screen_flip_option": "SETTING_SCREEN_FLIP", "coin_slots_setting": "SETTING_COIN_SLOTS",
                                         "sound_output_option": "SETTING_SOUND_OUTPUT",
                                         "first_credit_coins_option": "SETTING_FIRST_CREDIT_COINS"}),
}
COUNTS = {"bonus_1_flight_waits": 4}
KINDS = {"layer_a_offset_y": "uint16_t"}
# (two that the test mode's texts name by their place, what the runtime keeps of the EEPROM, layer B's second offset, which only
# the layers' records name, and what the bonus's pan leaves in places nothing else of the game has)
MORE = {
    "test_menu_cursor": ("uint8_t", 0x5910), "test_options_cursor": ("uint8_t", 0x5911),
    "eeprom_address": ("uint8_t", 0x5A00), "eeprom_data": ("uint8_t", 0x5A01), "eeprom_read_data": ("uint8_t", 0x5A02),
    "layer_b_offset_y2": ("uint16_t", 0x48DC),
}
READS = {"random_number": "random_byte()"}
# (what only the versions of two seats have: tools/plain_rules/variants.py)
ADDED = {"seats": ("game_seats", "the two seats, where the players choose their characters (game_rules.choose_character)", [
    ("bonus_places[0]", 0x1847, 4), ("bonus_characters[0]", 0x184B, 4), ("characters_taken", 0x4852, 1), ("playing", 0x4853, 1),
    ("chosen_characters[0]", 0x49F4, 2), ("inputs[0].now", 0x4A30, 6), ("characters[0]", 0x4A38, 2), ("of_characters[0]", 0x4A3A, 4),
    # (the place of page_wait, which is 0 while they choose)
    ("seconds_to_choose", 0x480A, 1, "STATE_DIGITS")]),
    "title_card": ("title_card_counts", "where the later program counts a stage's title card (game_rules.later_fixes)", [
        ("frames", 0x480C, 1), ("picture_wait", 0x480D, 1)]),
    "name_entry_maggies": ("maggie_jumps", "what the Maggies of the name entry jump by (game_rules.longer_ending)", [
        ("letter_chosen", 0x386C, 1), ("heard", 0x386D, 1)])}
PROJECTED = {"player_values.state": "STATE_PLAYER_STATE"}
NUMBERS_GONE = ("FLOOR_AT", "OBJECT_SPRITES")
NUMBERED = {"floor_map_cell": ("floor_map", 2048)}

PARTS = {"object": [
    ("what it is, where it is and how it looks", (0x00, 0x1C), (0x59, 0x60)),
    ("what it does: a player who comes in starts with all this, and what is of its kind, at 0", (0x57, 0x59), (0x1C, 0x28)),
    ("what it is hit by: one a story takes or hands back starts with this, and what is of its kind, at 0", (0x28, 0x57)),
]}

# the scenes that show pictures count in the type's place: no object with a type reads it there
PLAIN = {"object": ("type",)}

INITIALS = ("uint8_t", 0, 3, {"initial_1": 0, "initial_2": 1, "initial_3": 2})
ARRAYS = {"high_score_record": {"initials": INITIALS}, "name_initials": {"initials": INITIALS}, "object": {
    "story_actor.children": ("struct object", 0x43, 11, {"story_actor.child_actor_1": 0, "story_actor.child_actor_2": 1,
                                                         "story_actor.child_actor_3": 2}),
    # (in the order of their places, which is not the one of their numbers)
    "stage_7_boss.doors": ("struct object", 0x33, 4, {"stage_7_boss.door_3": 0, "stage_7_boss.door_1": 1,
                                                        "stage_7_boss.door_2": 2, "stage_7_boss.door_4": 3}),
}}

# What a player holds is an object or, with 0 in the high byte, the number of a weapon; the second sprite's object has two
# numbers of its own there. The actor a story waits for has the place of another kind of number, the enemies' behaviour
FLOOR = "struct floor_map_cell"
FIELDS = {
    # (a sprite's zooms are words of the screen's, and what the game writes there is never more than a byte)
    "sprite_entry": {"zoom_y": ("uint16_t", 8), "zoom_x": ("uint16_t", 10)},
    "player_counters": {"unused_04": ("uint16_t", 4), "unused_06": ("uint8_t", 6), "game_over_frames": ("uint8_t", 0)},
    "object": {
    # (cells of the floor's map: the one under what stands on it, and the first of its row)
    **{f"{kind}.{name}": (FLOOR, None) for kind, *names in (
        ("obstacle", "floor_row"), ("scenery", "floor_row", "floor_start"), ("floor_blocker", "floor_row", "floor_start"),
        ("platform_scenery", "floor_row", "floor_start"), ("charging_scenery", "floor_row", "floor_start"),
        ("moes_street_scenery_dropper", "floor_row", "floor_start")) for name in names},

    "player.held": ("struct object", 0x3F),
    # (of the objects that only another version has: what a released item turns into, whether a hidden one is not seen, and whether
    # a food of stage 8's boss has not come to the floor's end)
    "released_item.landed_type": ("uint8_t", 0x3E), "hidden_item.out_of_sight": ("uint8_t", 0x3D),
    "food_jump_out.over_floor": ("uint8_t", 0x44),
    # (... and, as a stage ends, what each player's health has given, in two digits, and how far the count is)
    "vital_bonus.counted": ("uint8_t", 0x2C), "stage_7_boss.ninjas_let_in": ("uint8_t", 0x41),
    "reunion_crowd.wait": ("uint8_t", 0x2A), "reunion_crowd.walk_frames": ("uint8_t", 0x2B), "reunion_crowd.resting_animation": ("uint8_t", 0x2C),
    "story_actor.vital_step": ("uint8_t", 0x2C),
    "player.weapon": ("uint8_t", 0x40),
    "second_sprite.weapon_uses": ("uint8_t", 0x3F),
    "second_sprite.balloon": ("uint8_t", 0x40),
    "story_actor.awaited": ("struct object", 0x2A),
    # (written and never read: the place of the text of a box of the results, and FFFF for the item a carrier had none for)
    "results_box.text_place": ("uint16_t", 0x40),
    # (what a player got in a bonus stage: the second's level, the places of its type and state)
    "bonus_player.result": ("uint16_t", 0x01),
    # (its count is the high byte of what start_object_from_setup leaves there, the place of its hit box)
    "flying_saxophone.throw_count": ("uint16_t", 0x48),
}}

# (over the same bytes and two things all the same: a player has one or the other)
EITHER = {"object": ("player.held", "player.weapon")}
DROPPED = {"sprite_entry": ("zoom_y_word", "zoom_x_word", "colour"), "queued_job": ("job",), "object": ("stage_boss.phase_and_wait", "stage_8_boss_bomb.phase_and_timer")}

# (the place of a cell of the floor's map is a pointer to it; a layer's scroll, the two bytes of its pixels)
EVERYWHERE = [
    (r"\*FLOOR_CELL\((floor_cell_(?:at|under)\(object\))\)", r"*\1"),
    (r"(layer_map_scroll_[xy]_of\(map\))->position", r"\1"),
    (r"(->|\.)(zoom_[xy])_word\b", r"\1\2"),
]

# (the pairs are of the C as this pass leaves it but for them; a third says how many times it is there)
HELD_NOTHING = ("player->player.held == NULL && player->player.teamed >= 0", "holds_nothing(player) && player->player.teamed >= 0")
# {record: {a field: (what it leads to, its place)}}: what is left of a link to the program's data once the byte before is another thing's: the low
# byte of its place
LOW_BYTES = {"palette_job": {"last_effect.step": ("const struct palette_effect_step", 0x03)}}
BOSS_TARGET = """
	boss->target = NULL;
	boss->stage_8_boss.random = stage_8_boss_random_from(target_player);
"""
BOSS_SEED = """/* What the boss's random numbers go on from, by the player it goes for: the original keeps them where another enemy has its target,
   and takes what is left there of it. */
static uint16_t stage_8_boss_random_from(const struct object *target_player)
{
	return target_player != NULL ? 0x4A40 + 96 * object_number(target_player) : 0;
}

"""

TEXTS = {
    # ---- the objects' lists ----
    "take_free_object": [("OBJECT(object_lists[list_number])", "&game.objects[object_lists[list_number]]")],
    # (a placement's record has its object's number, or that it is the caller's)
    **{function: [(f"struct object *{object} = placement_object_of(placement_record);\n\n\tif (placement_record->object == 0xFFFF)\n\t\t{object} = default_object;\n",
                   f"struct object *{object} = placement_record->object == CALLERS_OBJECT ? default_object : &game.objects[placement_record->object];\n\n")]
       for function, object in (("bonus_put_placement", "placed"), ("scene_put_placement", "object"))},
    "bonus_keep_backdrop": [("placement_object_of(bonus_placements[25])", "&game.objects[bonus_placements[25]->object]")],
    "show_placement": [("placement_object_of(placement_record)", "&game.objects[placement_record->object]")],
    "story_put_object": [("story_object_start_object_of(record)", "&game.objects[record->object]")],
    **{f"{name}_start": [(f"OBJECT(object_lists[{name}_child->list]) + object_list_sizes[{name}_child->list]", f"object_list_end({name}_child->list)")]
       for name in ("football_player", "woman_in_apron")},
    "pick_random_player": [("OBJECT(player_objects[slot & 3])", "&game.objects[(slot & 3) * 2]")],
    "clear_objects": [("uint16_t sprite_place = MEMORY_SPRITES;", "struct sprite_entry *sprites = &game.sprites[0];"),
                      ("object->sprites = sprite_place;", "object->sprites = sprites;"),
                      ("sprite_place += OBJECT_SPRITES;", "sprites = sprites + 8;")],

    # ---- what is cleared of a player that comes in: all from there on, and not only up to the last name ----
    "player_run": [
        ("CLEAR_FIELDS(player, damage, per_kind_58);", "CLEAR_FROM(player, damage);")],

    # ---- what a player holds: an object, or a weapon by its number ----
    "player_pick_up_item": [HELD_NOTHING],
    "player_pick_up_weapon": [
        HELD_NOTHING,
        ("player->player.held = player->hit - 0xF0;", "player->player.weapon = player->hit - 0xF0;")],
    "player_attack_in_air": [("\tstruct object *held = player->player.held;\n\tif (held == NULL)", "\tif (holds_nothing(player))"),
                             ("player_use_held(held, player);", "player_use_held(player->player.held, player);")],
    "player_use_held": [("uint8_t held_kind = player->player.held;", "uint8_t held_kind = player->player.weapon;")],
    "player_slingshot_shot": [("player->player.held = NULL;", "player->player.weapon = 0;")],
    "player_set_animation": [
        ("if (held == NULL)", "if (holds_nothing(player))"),
        ("(player->player.held - 3) * 8", "(player->player.weapon - 3) * 8")],
    "player_hurt_end": [("if (held == NULL)", "if (holds_nothing(player))")],
    "player_stand_jump": [
        ("if (player->player.held == NULL)", "if (holds_nothing(player))"),
        ("uint8_t weapon = player->player.held;", "uint8_t weapon = player->player.weapon;"),
        ("player->player.held = NULL;", "player->player.weapon = 0;")],
    "player_stand_attack": [
        ("\tstruct object *held = player->player.held;\n\tif (held != NULL)", "\tif (!holds_nothing(player))"),
        ("player_use_held(held, player);", "player_use_held(player->player.held, player);"),
        ("player->player.held = kind;", "player->player.weapon = kind;")],
    "player_stand_idle": [("if (player->player.held != 0)", "if (!holds_nothing(player))")],

    # (a throw that goes on once the thing has left: the original places it all the same, by a link that leads nowhere)
    "player_place_carried_above": [
        ("\tcarried->z = height + player->z;\n",
         "\t/* (once it is thrown nothing is carried any more) */\n\tcarried = object_or_nobody(carried);\n\tcarried->z = height + player->z;\n")],
    "player_place_carried": [
        ("\tcarried->x = x_offset + player->x;\n", "\tobject_or_nobody(carried)->x = x_offset + player->x;\n")],

    # ---- where the original has the place of a record for a number of its own: each object does it at its time. The place of the object n is 4A40 + 60 * n, and what is said
    # here is what the bits that are looked at come to ----
    # (32 * n, plus nothing under the bit 5)
    "krusty_balloon_shot_drift": [("(ADDRESS(object) + ram.frame_count) & 0x20", "(32 * object_number(object) + ram.frame_count) & 0x20")],
    "portrait_blink_now_and_then": [("(ADDRESS(object) + ram.random_number) & 0xF7", "(96 * object_number(object) + 64 + ram.random_number) & 0xF7")],
    # (the objects 11, 10, 9 and 8: 40 + 60 * n is 60, 0, 20 and 40 over the frames' last seven bits, and the other half of the time)
    "stage_2_end_players_sway": [("if (!((ADDRESS(object) + ram.frame_count) & 0x40))", "if ((32 * (scene_player + 1) + ram.frame_count) & 0x40)")],

    # ---- what a kind has over a field of every kind, where the game goes by one after it has written the other ----
    # (the enemies are counted by the byte of their class. Three kinds have there a byte of something else)
    "run_enemies": [
        ("\t\t\t\tstage_3_boss(object);\n",
         "\t\t\t\tstage_3_boss(object);\n\t\t\t\t/* (it is counted as an enemy, below, or not, by which object its partner is) */\n"
         "\t\t\t\tobject->enemy_class = 96 * object_number(object->stage_3_boss.partner) + 64;\n"),
        ("\t\t\t\tscripted_object(object);\n",
         "\t\t\t\tscripted_object(object);\n\t\t\t\t/* (it is counted as an enemy, below, by the sign of the x it waits for) */\n"
         "\t\t\t\tobject->enemy_class = object->scripted_object.wait_x >> 8;\n"),
        ("\t\t\t\tburns_robot_run(object);\n",
         "\t\t\t\tburns_robot_run(object);\n\t\t\t\t/* (it is counted as an enemy, below, by the low byte of a count of its frames) */\n"
         "\t\t\t\tobject->enemy_class = object->burns_robot.part_frames;\n"),
        # (many kinds think 16 frames before they have a target, or are hit before, and four bosses look at the last one before they have any:
        # the original takes for one what is at place 0)
        ("\t\t\tuint8_t state = object->state;\n",
         "\t\t\tuint8_t state = object->state;\n\t\t\tstruct object **target = enemy_target(object);\n"
         "\n\t\t\t/* (one with no target yet goes for nobody) */\n\t\t\tif (*target == NULL)\n\t\t\t\t*target = &game.nobody;\n"),
        ("\t\t\tif (object->enemy_class >= 0)\n",
         "\t\t\tif (*target == &game.nobody)\n\t\t\t\t*target = NULL;\n\t\t\tif (object->enemy_class >= 0)\n")],
    # (the links that nothing has set where they are followed, in the original too: tools/check_null_links.py names each)
    "enemy_choose_target_again": [
        ("\t\ttarget = game.least_attacked_player;\n",
         "\t\ttarget = game.least_attacked_player;\n"
         "\t\t/* (no player in play, and none was ever the least attacked: it goes on with nobody) */\n"
         "\t\tif (target == NULL)\n\t\t\ttarget = &game.nobody;\n")],
    "enemy_release_target": [
        ("\tstruct object *target = object->target;\n",
         "\t/* (the goons' bomb has no target, and gives one back when it goes off the screen) */\n"
         "\tstruct object *target = object_or_nobody(object->target);\n")],
    "enemy_hurt_start": [
        ("\tstruct object *hitter = object->hit_by;\n",
         "\t/* (one that a player broke free of is hurt with nobody that hit it) */\n\tstruct object *hitter = object_or_nobody(object->hit_by);\n")],
    "stage_boss_knock_away": [
        ("(object->hit_by->attributes & OBJECT_FACES_LEFT)", "(object_or_nobody(object->hit_by)->attributes & OBJECT_FACES_LEFT)"),
        ("\tif (x_place <= 312)\n\t{\n", "\tif (x_place <= 312)\n\t{\n\t\t/* (stage 3's second boss goes with the first one, which was hit) */\n")],
    "fireman_goon_put_in_missile": [
        ("(object->parent->attributes & OBJECT_PRIORITY)", "(object_or_nobody(object->parent)->attributes & OBJECT_PRIORITY)"),
        ("\tobject->attributes = ", "\t/* (no one put the goon in: it is of the stage's list) */\n\tobject->attributes = ")],
    "thrown_object_carried": [
        ("object->parent->attributes & OBJECT_PRIORITY", "object_or_nobody(object->parent)->attributes & OBJECT_PRIORITY"),
        ("\t\tram.thrown_cell_here = ", "\t\t/* (while the player bends down for it, it is nobody's yet) */\n\t\tram.thrown_cell_here = ")],
    "rising_zombie_aim": [
        ("direction_to(object, object->rising_zombie.drift_target)", "direction_to(object, object_or_nobody(object->rising_zombie.drift_target))")],
    # (a player as target goes over the boss's random number, which goes on from the player's place)
    "stage_8_boss_face_nearest_player": [
        ("/* Faces the nearest player", BOSS_SEED + "/* Faces the nearest player"),
        ("\tstruct object *target_player = enemy_target_nearest_player(boss);\n",
         "\tstruct object *target_player = enemy_target_nearest_player(boss);\n" + BOSS_TARGET)],
    "stage_8_boss_choose_way": [
        ("\t\tangle = direction_to(boss, enemy_target_nearest_player(boss));\n",
         "\t{\n\t\tstruct object *target_player = enemy_target_nearest_player(boss);\n" + BOSS_TARGET.replace("\n\t", "\n\t\t") +
         "\t\tangle = direction_to(boss, target_player);\n\t}\n")],
    # (the second boss, a child of the first, has the first's place where its count is. It only counts)
    "stage_3_boss_start": [
        ("OBJECT(object_lists[stage_3_boss_child->list]) + object_list_sizes[stage_3_boss_child->list]",
         "object_list_end(stage_3_boss_child->list)"),
        ("\t\tif (partner == NULL)\n\t\t\tpartner = ", "\t\tif (partner != NULL)\n\t\t{\n"
         "\t\t\t/* (its count goes where a child has its parent: the first is 79 to 82 frames, by which object the boss is) */\n"
         "\t\t\tpartner->parent = NULL;\n\t\t\tpartner->stage_3_boss.join_wait = 74 + (3 * object_number(object) + 2) / 8;\n\t\t}\n\t\telse\n\t\t\tpartner = ")],
    "flying_saxophone_setup": [
        ("\tstart_object_from_setup(object, flying_saxophone_object_setup);\n",
         "\tstart_object_from_setup(object, flying_saxophone_object_setup);\n"
         "\t/* the original counts its throws in the high byte of its hit box's place, which nothing goes by after this */\n"
         "\tobject->hit_box = NULL;\n\tobject->flying_saxophone.throw_count = 0x7E68;\n")],
    "flying_saxophone_fly": [
        ("\tif (--object->flying_saxophone.throw_count & 3)\n",
         "\tobject->flying_saxophone.throw_count -= 0x100;\n\tif ((object->flying_saxophone.throw_count >> 8) & 3)\n")],
    # (the slots of the palette jobs are never cleared but with a stage: start_palette_job, below. A fade goes on from the range the last one in
    # its slot was at)
    "request_palette_sets": [("\t\tpalette_job->kind = 1;\n", "\t\tstart_palette_job(palette_job, PALETTE_JOB_LOAD_SETS);\n")],
    "request_background_colour": [("\t\tpalette_job->kind = 3;\n", "\t\tstart_palette_job(palette_job, PALETTE_JOB_BACKGROUND_COLOUR);\n")],
    "request_palette_clear": [("\t\tpalette_job->clearing.ranges = request;\n\t\tpalette_job->kind = 7;\n",
                               "\t\tstart_palette_job(palette_job, PALETTE_JOB_CLEAR);\n\t\tpalette_job->clearing.ranges = request;\n")],
    "start_palette_effect": [("\tpalette_job->kind = 2;\n", "\tstart_palette_job(palette_job, PALETTE_JOB_EFFECT);\n")],
    "request_palette_fade": [("\tpalette_job->fade.frames_left = frames;\n\tpalette_job->kind = ram.palette_request_kind;\n",
                              "\tstart_palette_job(palette_job, ram.palette_request_kind);\n\tpalette_job->fade.frames_left = frames;\n")],
    "request_white_flash": [("\tfill_palettes(96, 16, 0xFFFF);\n", "\tstart_palette_job(palette_job, PALETTE_JOB_WHITE_FLASH);\n\tfill_palettes(96, 16, 0xFFFF);\n"),
                            ("\tpalette_job->kind = 6;\n", "")],
    # (the bombs' random number goes over the object that was kept, the stage's door)
    "stage_8_boss_start": [("\tram.stage_8_boss_bomb_random = ram.random_state;\n",
                            "\t/* (the original has the number over the kept door) */\n\tgame.stage_kept_object = NULL;\n"
                            "\tram.stage_8_boss_bomb_random = ram.random_state;\n")],
    # (its direction goes over the high byte of the speed its other moves keep; nothing reads the low one, which stays)
    "fat_goon_body_slam_jump": [
        ("\tobject->fat_goon.direction = object->x_speed >> 8;\n",
         "\tif (object->enemy_rush.slow_down != 0)\n\t{\n"
         "\t\t/* what its last move kept is over; the original leaves its low byte after the direction */\n"
         "\t\tobject->fat_goon_delayed.speed = object->enemy_rush.slow_down;\n\t\tobject->enemy_rush.slow_down = 0;\n\t}\n"
         "\tobject->fat_goon.direction = object->x_speed >> 8;\n")],

    "item_carrier_put_down": [("object->target = 0xFFFF;", "object->target = NULL;")],

    # ---- the bosses ----
    "stage_boss_player_off_floor": [("OBJECT(object->z) != NULL", "object->z != 0")],
    "stage_8_boss_run": [("uint8_t countdown_value = stage_8_boss_next_random(WORD_VARIABLE(ADDRESS(&boss->stage_8_boss.random)));",
                          "boss->stage_8_boss.random = stage_8_boss_next_random(boss->stage_8_boss.random);\n"
                          "\tuint8_t countdown_value = boss->stage_8_boss.random;")],
    "bear_break_out": [("\tuint16_t cell_place = floor_cell_under(object);\n\tuint8_t saved_place_high = cell_place >> 8;\n"
                        "\tuint16_t row_start = (saved_place_high << 8) | ((uint8_t)cell_place & tile_colour_at(TEXT_AT(0, 3)));\n"
                        "\tfill_bytes(row_start, 0, 256);\n",
                        "\tuint16_t cell = floor_cell_under(object) - game.floor_map;\n"
                        "\tuint16_t row_start = (cell & 0xFF00) | (cell & tile_colour_at(TEXT_AT(0, 3)));\n"
                        "\tmemset(&game.floor_map[row_start], 0, 256);\n")],
    # ---- the random numbers of stage 8's boss and of its bombs ----
    "stage_8_boss_bomb_throw": [
        ("stage_8_boss_next_random(WORD_VARIABLE(ADDRESS(&ram.stage_8_boss_bomb_random)));",
                                 "ram.stage_8_boss_bomb_random = stage_8_boss_next_random(ram.stage_8_boss_bomb_random);")],
    "stage_8_boss_bomb_fly": [("stage_8_boss_next_random(WORD_VARIABLE(ADDRESS(&ram.stage_8_boss_bomb_random)));",
                               "ram.stage_8_boss_bomb_random = stage_8_boss_next_random(ram.stage_8_boss_bomb_random);")],
    "stage_8_boss_next_random": [
        ("uint8_t stage_8_boss_next_random(uint16_t *seed)", "uint16_t stage_8_boss_next_random(uint16_t seed)"),
        ("/* Steps the random number in seed, five times it plus a fixed amount, and returns it. */",
         "/* The random number that comes after seed: five times it plus a fixed amount. */"),
        ("\t*seed = *seed * 5 + 0x3711;\n\treturn *seed;\n", "\treturn seed * 5 + 0x3711;\n")],
    # (the low byte of the place of a player's object, at random, is the distance across: 40, 00, C0 or 80)
    "stage_8_boss_run_around": [("ADDRESS(&game.objects[(ram.random_number & 3) * 2])",
                                   "64 - 64 * (ram.random_number & 3)")],
    "stage_7_boss_put_in": [
        ("set_object_in(OBJECT_VARIABLE(ADDRESS(object) + door_start_record->slot), door);",
         "object->stage_7_boss.doors[(door_start_record->slot - 0x33) / 2] = door;")],
    "stage_7_boss_order_ninja": [
        ("object_in(AFTER(OBJECT_VARIABLE(ADDRESS(&object->stage_7_boss.doors[0])), door_number))",
         "object->stage_7_boss.doors[door_number]")],
    "stage_3_boss_together": [("\tCOPY_FIELDS(OBJECT(object->stage_3_boss.partner), object, x, z_speed);\n",
                               "\tstruct object *partner = object->stage_3_boss.partner;\n" +
                               "".join(f"\tpartner->{axis}{part} = object->{axis}{part};\n" for axis in "xyz" for part in ("", "_fraction", "_speed")))],

    # ---- the sprites ----
    "write_object_sprites": [("sprite[-1].borrowed_object->sprites", "sprite[-1].borrowed_object != NULL ? sprite[-1].borrowed_object->sprites : NULL"),
                             ("/* Writes the frame's listed sprites into the object's slots",
                              "/* The end of a frame that has filled the slots of the last who lends any: there is none for the shadow, and it is not drawn.\n"
                              "   (The original has it over the object that is none, and takes it off there in the next frame of these with no shadow.) */\n"
                              "static void end_sprites_with_no_slot(struct object *object)\n{\n"
                              "\tif (ram.draw_shadow_sprite != 0)\n\t{\n"
                              "\t\tstruct sprite_entry *shadow = &game.nobodys_shadow;\n\n"
                              "\t\twrite_shadow_sprite(object, shadow);\n"
                              "\t\tgame.nobody.flags = sprite_form_of(shadow);\n\t\tgame.nobody.state = sprite_picture_of(shadow) >> 8;\n"
                              "\t\tgame.nobody.animation_flags = sprite_x_of(shadow) >> 8;\n"
                              "\t\tgame.nobody.attributes = sprite_height_of(shadow);\n\t\tgame.nobody.x = sprite_colours_of(shadow);\n"
                              "\t\tram.sprite_slot++;\n\t}\n"
                              "\telse if (ram.sprite_slot < 8 && game.nobody.flags != 0)\n\t{\n"
                              "\t\ttake_sprite_off(&game.nobodys_shadow);\n\t\tgame.nobody.flags = 0;\n\t\tram.sprite_slot++;\n\t}\n}\n\n"
                              "/* Writes the frame's listed sprites into the object's slots"),
                             ("\tobject->flags &= ~OBJECT_ZOOMED;\n",
                              "\tobject->flags &= ~OBJECT_ZOOMED;\n\tif (sprite == NULL)\n\t{\n\t\tend_sprites_with_no_slot(object);\n\t\treturn object;\n\t}\n")],
    "clear_sprites": [("""	struct sprite_entry *sprite = SPRITE_ENTRY(MEMORY_SPRITES);

	for (uint16_t sprites_left = MEMORY_SPRITES_SIZE / sizeof(*sprite); sprites_left != 0; sprites_left--)
	{
		memset(sprite, 0, sizeof(*sprite));
		sprite = sprite + 1;
	}
""", """	memset(game.sprites, 0, sizeof(game.sprites));
""")],
    # (a byte of the original's, which goes round)
    # (its low byte is the step's timer, which is 0 by here)
    # (three bytes that are the four times to wait of the attract, the scenes and the portraits: the original clears them all)
    "attract_start_game": [("ram.scene_timer &= 0xFF;", "ram.page_wait = 0;\n\tram.step_wait = 0;\n\tram.scene_timer = 0;")],
    # ... and a wait that counts on from what a button left of the instructions' time
    "bonus_2_wait": [("++ram.step_wait == 64", "++LOW_BYTE(ram.scene_timer) == 64"), ("ram.step_wait = 0;", "ram.scene_timer -= 64;"),
                     ("/* Waits 64 frames after bonus stage 2's game, then notes stage_players */",
                      "/* Waits after bonus stage 2's game until the low byte of scene_timer is 64, then notes stage_players: 64 frames, or as many\n"
                      "   as there are from what was left of the instructions' time when a button skipped them */")],
    "high_scores_wave_out": [("sprite->zoom_x = 13 * table_wave_offset;", "sprite->zoom_x = (uint8_t)(13 * table_wave_offset);")],
    "high_scores_print_entries": [("BYTE_VARIABLE(ADDRESS(&score_record->initials[0]))", "score_record->initials"),
                                  ("(ADDRESS(sprite) >> 3)", "(sprite - game.sprites) * 2")],

    # ---- the stories ----
    "story_actor_start_script": [("CLEAR_FIELDS(object, action, story_actor.child_actor_11);",
                                  "CLEAR_FROM(object, hit_box);\n\tobject->entrance_pending = 0;")],
    "story_clear_player": [("CLEAR_FIELDS(player, action, per_kind_56);", "CLEAR_FROM(player, hit_box);")],
    "story_actor_waits": [("OBJECT(object->behaviour)", "object->story_actor.awaited"),
                          ("object->behaviour = 0;", "object->story_actor.awaited = NULL;")],
    "story_actor_wait_for_object": [("object->behaviour = OBJECT_VARIABLE(data_word(script))->object;",
                                     "object->story_actor.awaited = object_named(data_word(script));")],
    "story_actor_walk_to_object_in": [
        ("/* Takes as its target the object a variable named in the script holds */\n",
         "/* The object that a variable a script names leads to (game/data_names.h) */\n"
         "static struct object *object_named(uint16_t name)\n{\n"
         "\tswitch (name)\n\t{\n"
         "\tcase NAME_STAGE_KEPT_OBJECT:\n\t\treturn game.stage_kept_object;\n"
         "\tcase NAME_STAGE_KEPT_OBJECT_2:\n\t\treturn game.stage_kept_object_2;\n"
         "\tcase NAME_POLICE_CAR_PART_1:\n\t\treturn game.police_car_part_1;\n"
         "\tcase NAME_OF_FIELD(32, FIELD_CHILD_1):\n\t\treturn game.objects[32].story_actor.children[0];\n"
         "\tcase NAME_OF_FIELD(32, FIELD_CHILD_2):\n\t\treturn game.objects[32].story_actor.children[1];\n"
         "\tdefault:\n\t\treturn NULL;\n\t}\n}\n\n"
         "/* Takes as its target the object a variable named in the script holds */\n"),
        ("object_in(OBJECT_VARIABLE(data_word(script)))", "object_named(data_word(script))")],
    "story_actor_random_player_faces": [("object_in(OBJECT_VARIABLE(data_word(script + 1)))", "object_named(data_word(script + 1))")],
    "story_actor_face_object": [("object_in(OBJECT_VARIABLE(data_word(script)))", "object_named(data_word(script))")],
    "story_actor_drop_players_held": [(f"(&game.objects[{n}])->player.held = NULL;",
                                       f"game.objects[{n}].player.held = NULL;\n\tgame.objects[{n}].player.weapon = 0;")
                                      for n in (0, 2, 4, 6)],
    "story_actor_put_in": [
        ("\t\t\t\tstruct story_child_slot *child_slot = STORY_CHILD_SLOT(ADDRESS(&actor->story_actor.children[0]));\n",
         "\t\t\t\tstruct object **slot = actor->story_actor.children;\n"),
        ("if (child_in(child_slot) == NULL)", "if (*slot == NULL)"),
        ("set_child_in(child_slot, object);", "*slot = object;"),
        ("child_slot = AFTER(child_slot, 1);", "slot++;")],
    "story_actor_finish_frame": [
        ("\t\tstruct story_child_slot *child_slot = STORY_CHILD_SLOT(ADDRESS(&object->story_actor.children[0]));\n\n", ""),
        ("\t\t\tstruct object *slot_child = child_in(child_slot);\n\n\t\t\tchild_slot = AFTER(child_slot, 1);\n",
         "\t\t\tstruct object *slot_child = object->story_actor.children[count];\n\n")],
    # (the kept object's place goes over the random number of the bombs, and the other's over the wait of stage 8's events)
    "story_actor_remove": [
        ("\t\tram.unread_kept_word = 0;\n",      # (1856, which nobody reads: STATE_LEFT_OUT)
         "\t\t/* (the original has these two in the same bytes) */\n\t\tram.stage_8_boss_bomb_random = 0;\n\t\tram.stage_8_door_order = 0;\n"),
        ("CLEAR_FIELDS(player, damage, per_kind_58);", "CLEAR_FROM(player, damage);"),
        ("\tstruct story_child_slot *child_slot = STORY_CHILD_SLOT(object->parent + 0x43);\n",
         "\t/* (one with no parent is in no list: the original looks for it among the first tiles' colours) */\n"
         "\tif (object->parent == NULL)\n\t{\n\t\tgame.story_players_left = 0;\n\t\treturn;\n\t}\n"
         "\tstruct object **slot = object->parent->story_actor.children;\n"),
        ("\t\tstruct story_child_slot *child_slot_at = child_slot;\n\n\t\tchild_slot = AFTER(child_slot_at, 1);\n"
         "\t\tif (object == child_in(child_slot_at))\n", "\t\tif (object == *slot++)\n"),
        ("\tset_child_in(AFTER(child_slot, -1), NULL);\n", "\tslot[-1] = NULL;\n")],
    "story_actor_remove_children": [
        ("\tstruct story_child_slot *child_slot = STORY_CHILD_SLOT(ADDRESS(&parent->story_actor.children[0]));\n\n", ""),
        ("\t\tstruct object *child = child_in(child_slot);\n\n\t\tchild_slot = AFTER(child_slot, 1);\n",
         "\t\tstruct object *child = parent->story_actor.children[count];\n\n")],
    "cleared_wave_start": [("child->behaviour = ADDRESS(object);", "child->story_actor.awaited = object;", 2)],

    "story_actor_set_variable": [
        ("/* Operation 18: writes a byte to a variable */\n",
         "/* Writes a byte of what a script names: a variable, or a field of an object's (game/data_names.h) */\n"
         "static void set_named(uint16_t name, uint8_t value)\n{\n"
         "\tif (name >> 8 != 0)\n\t{\n"
         "\t\tstruct object *object = &game.objects[(name >> 8) - 1];\n\n"
         "\t\tswitch (name & 0xFF)\n\t\t{\n"
         + "".join(f"\t\tcase FIELD_{field}:\n\t\t\t{what} = value;\n\t\t\tbreak;\n" for field, what in (
             ("FLAGS", "object->flags"), ("ANIMATION", "object->animation"), ("ATTRIBUTES", "object->attributes"), ("Y_LOW", "LOW_BYTE(object->y)"),
             ("Y_SPEED_LOW", "LOW_BYTE(object->y_speed)"), ("Z_HIGH", "HIGH_BYTE(object->z)"), ("Z_LOW", "LOW_BYTE(object->z)")))
         + "\t\t}\n\t\treturn;\n\t}\n"
         "\tswitch (name)\n\t{\n"
         + "".join(f"\tcase NAME_{name}:\n\t\t{what} = value;\n\t\tbreak;\n" for name, what in (
             ("PLAYERS_ALL_IDLE", "ram.players_all_idle"), ("STAGE_8_DOOR_ORDER", "ram.stage_8_door_order"), ("BOSS_BEATEN", "ram.boss_beaten"),
             ("STAGE_CUE", "ram.stage_cue"), ("STAGE_CUE_TIMER", "ram.stage_cue_timer")))
         + "\t}\n}\n\n/* Operation 18: writes a byte to a variable */\n"),
        ("*BYTE_VARIABLE(data_word(script)) = script[2];", "set_named(data_word(script), script[2]);")],

    # ---- the bonuses ----
    "bonus_2_intro_set_up": [
        ("bonus_2_move_player(168 - game.objects[0].x, WORD_VARIABLE(ADDRESS(&object->x)));",
         "bonus_2_move_player(168 - game.objects[0].x, false);"),
        ("bonus_2_move_player(40, WORD_VARIABLE(ADDRESS(&object->z)));", "bonus_2_move_player(40, true);")],
    "boss_ball_update": [("object->zoom_x = y_speed_size / 8 + PIXELS(1) / 4;", "object->zoom_x = y_speed_size / 8 + NORMAL_SIZE;")],
    "bonus_2_move_player": [
        ("/* Bonus 2: adds an amount to a field of a player's object and of its two partners. */\n",
         "/* Bonus 2: moves the first player's object and its two partners by an amount, across or up. */\n"),
        ("void bonus_2_move_player(uint16_t amount, uint16_t *player)\n", "void bonus_2_move_player(uint16_t amount, bool up)\n"),
        ("\t*player += amount;\n\tplayer[48] += amount;\n"
         "\tplayer[1056] += amount;\n",
         "\tif (up)\n\t{\n\t\tgame.objects[0].z += amount;\n\t\tgame.objects[1].z += amount;\n\t\tgame.objects[22].z += amount;\n\t}\n\telse\n\t{\n\t\tgame.objects[0].x += amount;\n\t\tgame.objects[1].x += amount;\n\t\tgame.objects[22].x += amount;\n\t}\n")],
    # ---- what each player got in a bonus stage: the level it had in the second, whose high byte is the result ----
    "bonus_1_blow_until_done": [("balloon->type = size_over_minimum / 4;", "HIGH_BYTE(balloon->bonus_player.result) = size_over_minimum / 4;")],
    "bonus_results_count_points": [("player_result = box[-14].type;", "player_result = box[-14].bonus_player.result >> 8;")],
    "bonus_results_place_next": [("uint8_t result = object->type;", "uint8_t result = object->bonus_player.result >> 8;"),
                                 ("player_result = box[-14].type;", "player_result = box[-14].bonus_player.result >> 8;")],
    "bonus_results_show_place": [("box[-14].type == 0", "box[-14].bonus_player.result >> 8 == 0"),
                                 ("box[-14].type++;", "box[-14].bonus_player.result += 0x100;")],
    "bonus_results_draw_box": [("box[-14].type == 0", "box[-14].bonus_player.result >> 8 == 0")],
    "bonus_results_start": [("object->parent = parent;", "object->results_box.text_place = text_place;"),
                            ("uint16_t parent = TEXT_AT(16, 12);", "uint16_t text_place = TEXT_AT(16, 12);"),
                            ("parent += 9;", "text_place += 9;")],
    "bonus_1_put_players": [
        ("\t\t\tset_object_in(OBJECT_VARIABLE(ADDRESS(player_object) + balloon_part * 2 + 0x33), placed_part);\n",
         "\t\t\tif (balloon_part == 0)\n\t\t\t\tplayer_object->bonus_1.flyer = placed_part;\n"
         "\t\t\telse if (balloon_part == 1)\n\t\t\t\tplayer_object->bonus_1.middle_part = placed_part;\n"
         "\t\t\telse\n\t\t\t\tplayer_object->bonus_1.blower = placed_part;\n")],

    # ---- the records of the program's data that have the place of an object ----
    # (the first 16 bytes of the four are the demo's own)
    "demo_start": [("*player_object_kind_of(player_record)", "player_object_of(player_record)->kind"),
                   ("&game.demo_playbacks[1]", "&game.demo_playbacks[0]"),
                   ("\tmemset(ram.demo_variables, 0, sizeof(ram.demo_variables));\n",
                    "\tram.demo_frames = 0;\n\tmemset(ram.demo_playbacks, 0, sizeof(ram.demo_playbacks));\n")],
    "demo_play": [("*player_object_kind_of(player_records[demo_player])", "player_object_of(player_records[demo_player])->kind"),
                  ("&game.demo_playbacks[1]", "&game.demo_playbacks[0]")],
    # (the program's record of a player has its letters by a name each)
    # (the score's low byte goes over the camera's move, which draw_tile_picture looks at in stage 3's forest)
    "player_join": [("*player_object_life_of(player)", "player_object_of(player)->vitality"),
                    ("\t\tram.new_high_score_points = last_score;\n",
                     "\t\t/* (the original has its low byte over the camera's move, where draw_tile_picture finds it) */\n"
                     "\t\tram.layer_move_y = last_score << 8;\n"
                     "\t\tram.new_high_score_points = last_score;\n"),
                    ("player->initials[0]", "player->initial_1"), ("player->initials[1]", "player->initial_2"),
                    ("player->initials[2]", "player->initial_3")],

    # ---- the cells of the floor's map ----
    "floor_cell_at": [("uint16_t floor_cell_at(", "uint8_t *floor_cell_at("),
                      ("return ADDRESS(&ram.floor_map) + (row_offset + floor_cell_column);",
                       "return &ram.floor_map[row_offset + floor_cell_column];")],
    "floor_cell_under": [("uint16_t floor_cell_under(", "uint8_t *floor_cell_under(")],
    # (the ring is followed by its links: the last one put is what the one before leads to)
    "stage_7_scene_put_chain": [
        ("\tstruct object *upper_link = NULL;\n", ""),
        ("\t\tupper_link = stage_7_scene_put_link(slot, 40);\n"
         "\t\tchain_last_link->stage_7_link.next_link = upper_link;\n"
         "\t\tchain_last_link = upper_link;\n"
         "\t\tupper_link->stage_7_link.pair = ",
         "\t\tchain_last_link->stage_7_link.next_link = stage_7_scene_put_link(slot, 40);\n"
         "\t\tchain_last_link = chain_last_link->stage_7_link.next_link;\n"
         "\t\tchain_last_link->stage_7_link.pair = "),
        ("\tupper_link->stage_7_link.next_link = ", "\tchain_last_link->stage_7_link.next_link = ")],
    "obstacle_raise_floor": [("uint16_t floor_place = ", "uint8_t *floor_place = "),
                             ("*FLOOR_CELL(floor_place)", "*floor_place"),
                             ("floor_column = floor_place;", "floor_column = floor_place - ram.floor_map;"),
                             ("floor_row = floor_place & 0xFFC0;", "floor_row = floor_map_row(floor_place);"),
                             ("uint8_t *cell = FLOOR_CELL(object->obstacle.floor_row + column);", "uint8_t *cell = &object->obstacle.floor_row[column];"),
                             ("*FLOOR_CELL(object->obstacle.floor_row + column)", "object->obstacle.floor_row[column]")],
    "obstacle_restore_floor": [("*FLOOR_CELL(object->obstacle.floor_row + column)", "object->obstacle.floor_row[column]")],
    "scenery_block_floor": [("uint16_t cell_address = ", "uint8_t *cell_address = "),
                            ("*FLOOR_CELL(cell_address)", "*cell_address"),
                            ("floor_column = cell_address;", "floor_column = cell_address - ram.floor_map;"),
                            ("floor_row = cell_address & 0xFFC0;", "floor_row = floor_map_row(cell_address);"),
                            ("*FLOOR_CELL(object->scenery.floor_row + column)", "object->scenery.floor_row[column]")],
    "floor_blocker_start": [("uint16_t cell_address = ", "uint8_t *cell_address = "), ("*FLOOR_CELL(cell_address)", "*cell_address"),
                            ("cell_address & ~0x3F;", "floor_map_row(cell_address);")],
    "floor_blocker_write_cells": [
        ("object->floor_blocker.floor_start + object->floor_blocker.part * 4;",
         "object->floor_blocker.floor_start - ram.floor_map + object->floor_blocker.part * 4;"),
        ("FLOOR_CELL(object->floor_blocker.floor_row + floor_column)", "&object->floor_blocker.floor_row[floor_column]")],
    "platform_scenery_start": [("uint16_t cell_place = ", "uint8_t *cell_place = "), ("*FLOOR_CELL(cell_place)", "*cell_place"),
                               ("cell_place & 0xFFC0;", "floor_map_row(cell_place);"),
                               ("(cell_place - 2) & 0x3F;", "(cell_place - ram.floor_map - 2) & 0x3F;"),
                               ("object->platform_scenery.floor_row | scenery_floor_column;",
                                "&object->platform_scenery.floor_row[scenery_floor_column];")],
    "platform_scenery_write_cells": [
        ("object->platform_scenery.floor_start + (object->platform_scenery.part << 2);",
         "object->platform_scenery.floor_start - ram.floor_map + (object->platform_scenery.part << 2);"),
        ("FLOOR_CELL(object->platform_scenery.floor_row + floor_column)", "&object->platform_scenery.floor_row[floor_column]")],
    "platform_scenery_clear_floor": [
        ("uint8_t floor_column = object->platform_scenery.floor_start;",
         "uint8_t floor_column = object->platform_scenery.floor_start - ram.floor_map;"),
        ("FLOOR_CELL(object->platform_scenery.floor_row + floor_column)", "&object->platform_scenery.floor_row[floor_column]")],
    "charging_scenery_start": [("uint16_t cell_place = ", "uint8_t *cell_place = "), ("*FLOOR_CELL(cell_place)", "*cell_place"),
                               ("cell_place & 0xFFC0;", "floor_map_row(cell_place);"),
                               ("(cell_place - 2) & 0x3F;", "(cell_place - ram.floor_map - 2) & 0x3F;"),
                               ("object->charging_scenery.floor_row | scenery_floor_column;",
                                "&object->charging_scenery.floor_row[scenery_floor_column];")],
    "moes_street_scenery_dropper_start": [("uint16_t floor_start = ", "uint8_t *floor_start = "), ("*FLOOR_CELL(floor_start)", "*floor_start"),
                                          ("floor_start & 0xFFC0;", "floor_map_row(floor_start);")],
    "moes_street_scenery_dropper_write_floor": [
        ("uint8_t floor_column = object->moes_street_scenery_dropper.floor_start;",
         "uint8_t floor_column = object->moes_street_scenery_dropper.floor_start - ram.floor_map;"),
        ("FLOOR_CELL(object->moes_street_scenery_dropper.floor_row + floor_column)",
         "&object->moes_street_scenery_dropper.floor_row[floor_column]")],
    # (the low byte of the boss's speed is the cell's place's)
    "stage_8_boss_phase_2": [("uint16_t cell_address = ", "const uint8_t *cell_address = "), ("*FLOOR_CELL(cell_address)", "*cell_address"),
                             ("(uint8_t)cell_address;", "(uint8_t)(cell_address - ram.floor_map);")],
    "cemetery_scroll_slow_down": [("FLOOR_MAP_CELL(FLOOR_AT(32, 17))", "&ram.floor_map[17 * LAYER_COLUMNS + 32]")],

    # ---- the layers' scrolls ----
    "layer_scroll_move": [
        ("struct scroll_axis *x_variable = layer_scroll_x_of(scroll);",
         "uint16_t *scroll_x = layer_scroll_x_of(scroll);\n\tuint8_t *x_fraction = layer_scroll_x_fraction_of(scroll);"),
        ("PIXELS(x_variable->position) + x_variable->fraction", "PIXELS(*scroll_x) + *x_fraction"),
        ("x_variable->position = ", "*scroll_x = "), ("x_variable->fraction = ", "*x_fraction = "),
        ("struct scroll_axis *y_variable = layer_scroll_y_of(scroll);",
         "uint16_t *scroll_y = layer_scroll_y_of(scroll);\n\tuint8_t *y_fraction = layer_scroll_y_fraction_of(scroll);"),
        ("PIXELS(y_variable->position) + y_variable->fraction", "PIXELS(*scroll_y) + *y_fraction"),
        ("y_variable->position = ", "*scroll_y = "), ("y_variable->fraction = ", "*y_fraction = ")],

    # ---- the queues ----
    **{name: [(f"if ({what}_number({which}) >= 30)", f"if ({which} == ram.{queue} + 30)")] for name, what, which, queue in (
        ("queue_job", "queued_job", "queue_place", "job_queue"),
        ("queue_sound_always", "queued_sound", "queue_place", "sound_queue"), ("send_queued_sound", "queued_sound", "queue_place", "sound_queue"))},
    # (a job is wiped with FF, its number and its argument: less than 0 is none)
    "empty_queues": [("\t\tELEMENT(ram.job_queue, entry) = 0xFFFF;\n",
                      "\t{\n\t\tram.job_queue[entry].kind = -1;\n\t\tram.job_queue[entry].argument = 0xFF;\n\t}\n")],
    "run_jobs": [("if (queued_job_number(job_place) >= 30)", "if (job_place == ram.job_queue + 30)"),
                 ("job_place->job = 0xFFFF;", "job_place->kind = -1;\n\t\tjob_place->argument = 0xFF;")],

    # ---- the players' ----
    # (the attract's waits are over the two bytes of the scenes' time, and a bonus that is skipped leaves some of its own)
    "end_game": [("\tuint8_t *status = BYTE_VARIABLE(ADDRESS(&ram.marge_play_status));\n", "\tuint8_t *status = ram.play_statuses;\n"),
                 ("\tram.game_mode = MODE_ATTRACT;\n",
                  "\tram.game_mode = MODE_ATTRACT;\n"
                  "\t/* (what a skipped bonus left of its time: the original has the attract's waits in those two bytes) */\n"
                  "\tram.page_wait = ram.scene_timer >> 8;\n\tram.step_wait = ram.scene_timer;\n\tram.scene_timer = 0;\n")],
    "game_finish": [
        ("\tuint16_t *score = WORD_VARIABLE(ADDRESS(&ram.marge_score));\n", ""),
        ("for (uint8_t finish_scores_left = 4; finish_scores_left != 0; finish_scores_left--)", "for (uint8_t player = 0; player < 4; player++)"),
        ("high_score_rank(*score)", "high_score_rank(ram.player_variables[player].score)"),
        ("\t\tscore = score + 4;\n", "")],
    "check_skip": [("(*BYTE_VARIABLE(player_presses[skip_player]) & 0x30)", "(ram.player_controls[skip_player].pressed & 0x30)")],
    # (its effect's look is the two bytes of the place the original has the player's variables at)
    "player_get_grabbed": [("player_start_effect(ADDRESS(player_vars) >> 8, ADDRESS(player_vars), player, 5);",
                            "player_start_effect(0x49, 0xD0 + 8 * (player_vars - ram.player_variables), player, 5);")],
    "game_start_portraits": [("PLAYER_INPUT(ADDRESS(&ram.player_controls) + 2)", "&game.player_controls[0]"),
                             ("controls->now & 0xB0", "controls->pressed & 0xB0")],
    "game_start_join_players": [("PLAYER_INPUT(ADDRESS(&ram.player_controls) + 2)", "&game.player_controls[0]"),
                                ("controls->now & 0xB0", "controls->pressed & 0xB0")],
    "story_actor_take_press": [("ELEMENT(ram.player_controls, 4 * object->kind + 2)", "ram.player_controls[object->kind].pressed")],
    # (the wait is the high byte of the timer that brought it here)
    "portraits_run": [("ram.step_wait = 64;", "HIGH_BYTE(ram.step_timer) = 64;")],
    "portraits_wait": [("if (--ram.step_wait != 0)", "ram.step_timer -= 0x100;\n\tif (ram.step_timer >> 8 != 0)"),
                       ("/* The portraits' last 64 frames after a player has pressed */",
                        "/* The portraits' last 64 frames after a player has pressed, counted in the high byte of step_timer */")],

    # ---- the scores ----
    "add_score": [("struct bcd_word *score", "uint16_t *score"),
                  ("""	uint32_t sum = bcd_add16((score_additions[addition].high << 8) | score_additions[addition].low, (score->high << 8) | score->low);

	score->high = sum >> 8;
	score->low = sum;
""", """	*score = bcd_add16((score_additions[addition].high << 8) | score_additions[addition].low, *score);
""")],
    **{f"job_add_{name}_score": [(f"BCD_WORD(ADDRESS(&ram.{name}_score))", f"&ram.player_variables[{number}].score")]
       for number, name in enumerate(("marge", "homer", "bart", "lisa"))},
    "high_score_rank": [
        ("	uint16_t *high_score = WORD_VARIABLE(ADDRESS(&ram.high_scores) + 3);\n\n", ""),
        ("if (*high_score <= score)", "if (ram.high_scores[ram.high_score_place_found].score <= score)"),
        ("		high_score = high_score + 4;\n", "")],
    "insert_high_score": [
        ("""	uint16_t *record_place = WORD_VARIABLE(ADDRESS(&ram.high_scores) + 0x48);
""", """	struct high_score_record *record = &game.high_scores[9];
"""),
        ("""		for (uint8_t high_score_words_left = 4; high_score_words_left != 0; high_score_words_left--)
		{
			*record_place = record_place[-4];
			record_place = record_place + 1;
		}
		record_place = record_place - 8;
""", """		*record = record[-1];
		record--;
"""),
        ("""	uint16_t *new_entry = WORD_VARIABLE(ADDRESS(&ram.new_high_score));
	for (uint8_t high_score_words_left = 3; high_score_words_left != 0; high_score_words_left--)
	{
		*record_place = *new_entry;
		new_entry = new_entry + 1;
		record_place = record_place + 1;
	}
""", """	record->initials[0] = ram.new_high_score_initial_1;
	record->initials[1] = ram.new_high_score_initial_2;
	record->initials[2] = ram.new_high_score_initial_3;
	record->score = ram.new_high_score_points;
	record->icon = ram.new_high_score_player;
""")],
    "name_entry_rank_players": [
        ("	const uint16_t *scores = player_score_addresses;\n", ""),
        ("*WORD_VARIABLE(scores[other->player])", "ram.player_variables[other->player].score"),
        ("*WORD_VARIABLE(scores[ranked->player])", "ram.player_variables[ranked->player].score")],
    "name_entry_edit_initials": [
        ("uint8_t *letter_at = BYTE_VARIABLE(player_record->initials) + entry->initial;",
         "uint8_t *letter_at = &name_entry_player_initials_of(player_record)->initials[entry->initial];", 2),
        ("BYTE_VARIABLE(player_record->initials)[initial]", "name_entry_player_initials_of(player_record)->initials[initial]"),
        ("uint8_t *letter_at = BYTE_VARIABLE(player_record->initials);",
         "const uint8_t *letter_at = name_entry_player_initials_of(player_record)->initials;")],

    # ---- the settings and the test mode's ----
    "eeprom_load_settings": [("""	uint8_t *setting_place = BYTE_VARIABLE(ADDRESS(&ram.coin_setting) - 1);

	for (uint8_t address = 0x68; address < 0x7E; address++)
	{
		uint16_t cell = eeprom_read(address);

		address = cell >> 8;
		*setting_place = cell;
		setting_place = setting_place + 1;
	}
""", """	for (uint8_t setting = 0; setting < 22; setting++)
		ram.settings[setting] = eeprom_read(0x68 + setting);
	/* (the three bytes the EEPROM's routines work with are in the original the settings 16 to 18, which nobody goes by) */
	ram.eeprom_data = ram.settings[17];
	ram.settings[16] = 0;
	ram.settings[17] = 0;
	ram.settings[18] = 0;
""")],
    "test_premium_start_page": [("ADDRESS(&ram.test_premium_start)", "PREMIUM_START_CHOICE")],
    "test_premium_coins_page": [("ADDRESS(&ram.test_premium_coins)", "PREMIUM_COINS_CHOICE")],
    "test_write_setting": [("ADDRESS(&ram.test_premium_coins)", "PREMIUM_COINS_CHOICE")],
    "test_read_setting": [("ADDRESS(&ram.test_premium_coins)", "PREMIUM_COINS_CHOICE")],
    "test_open_page": [
        ("\tram.test_menu_cursor_variable = data_word(menu + 1);\n",
         "\tswitch (data_word(menu + 1))\n\t{\n"
         + "".join(f"\t{case}:\n\t\tgame.test_menu_cursor_variable = &game.{cursor};\n\t\tbreak;\n" for case, cursor in (
             ("case NAME_TEST_MENU_CURSOR", "test_menu_cursor"), ("case NAME_TEST_OPTIONS_CURSOR", "test_options_cursor"),
             ("case NAME_TEST_CHECK_CURSOR", "test_check_cursor"), ("default", "test_cursor"))) + "\t}\n")],
    # (the texts with this one are of the pages of the sound's test, which are the board's own)
    "test_print": [("""			uint8_t *shown_variable = BYTE_VARIABLE(data_word(text));

			text += 2;
			tiles = test_print_hex(tiles, *shown_variable);
""", """			text += 2;
			tiles = test_print_hex(tiles, 0);
""")],
    "attract_type_profile_text": [
        ("uint8_t *profile_count_address = BYTE_VARIABLE(data_word(profile_text));",
         "uint8_t *profile_count_address = data_word(profile_text) == NAME_PROFILE_TYPED ? &ram.profile_typed : &ram.profile_alias_typed;")],

    # ---- the start ----
    "boot": [("""	for (uint8_t entry = 0; entry < 80; entry++)
		ELEMENT(ram.high_scores, entry) = default_high_scores[entry];
""", """	for (uint8_t entry = 0; entry < 10; entry++)
	{
		const uint8_t *record = &default_high_scores[8 * entry];

		memcpy(ram.high_scores[entry].initials, record, 3);
		ram.high_scores[entry].score = data_word(record + 3);
		ram.high_scores[entry].icon = record[5];
	}
""")],
    "scene_load_story_settings": [("	put_bytes(ADDRESS(&ram.bonus_2_state_and_timer), &story_scene_settings[ram.scene * 8], 8);\n",
                                   """	const uint8_t *settings = &story_scene_settings[ram.scene * 8];
	ram.back_scroll_line_y = data_word(settings);
	ram.front_scroll_line_y = data_word(settings + 2);
	ram.front_others_line_y = data_word(settings + 4);
	ram.back_others_line_y = data_word(settings + 6);
""")],
    # ---- the bonuses ----
    "bonus_1_results": [
        ("	uint8_t *result_place = BYTE_VARIABLE(ADDRESS(&ram.results_places));\n"
         "	uint8_t *flight_wait = BYTE_VARIABLE(ADDRESS(&ram.bonus_1_flight_waits));\n",
         ""),
        ("		*flight_wait = 15 * *result_place;\n		result_place = result_place + 1;\n		flight_wait = flight_wait + 1;\n",
         "		ram.bonus_1_flight_waits[player_counter] = 15 * ram.results_places[player_counter];\n")],
    "bonus_1_fly_away": [
        ("	uint8_t *wait_place = BYTE_VARIABLE(ADDRESS(&ram.bonus_1_flight_waits));\n", ""),
        ("if (*wait_place != 0)\n			(*wait_place)--;", "if (ram.bonus_1_flight_waits[player_counter] != 0)\n			ram.bonus_1_flight_waits[player_counter]--;"),
        ("		wait_place = wait_place + 1;\n", "")],
    # (what it counts from is the last player's, and the two others are past the players': nobody reads them, STATE_LEFT_OUT)
    "bonus_pan_start": [
        ("	ACROSS16(player_counters[2].gauge_delay, 0) = 0x70;\n	player_counters[1].gauge_step = 32;\n", "")],
    "teacup_goon_ride_start": [("	ram.unread_teacup_byte = 0;\n", "")],                      # (1881: the same)
}

# ---- numbers that the original keeps in decimal digits, as its processor adds them: here they are numbers ----
DIGITS = ("bonus_seconds", "bonus_frames", "continue_seconds", "continue_seconds_heard", "new_high_score_points",
          "player_values.score", "player_counters.seconds", "high_score_record.score")
# (the frames of a player's game over are counted, as they are, where the seconds of its countdown were)
OVER = {"player_counters": ("game_over_frames",)}

SCORES = " + ".join(f"game.player_variables[{number}].score" for number in range(4))
LAST = {
    "add_score": [("*score = bcd_add16((score_additions[addition].high << 8) | score_additions[addition].low, *score);",
                   "*score = (*score + 100 * two_digits(score_additions[addition].high) + two_digits(score_additions[addition].low)) % 10000;")],
    "boot": [("score = data_word(record + 3);", "score = 100 * two_digits(record[3]) + two_digits(record[4]);")],
    "player_join": [("	player_countdown_of(player)->seconds = 0;\n", "	player_countdown_of(player)->seconds = 0;\n	player_countdown_of(player)->game_over_frames = 0;\n"),
                    ("(the original has its low byte over the camera's move, where draw_tile_picture finds it)",
                     "(draw_tile_picture finds in the camera's move whether its last two digits are 0)"),
                    ("last_score << 8", "last_score % 100 << 8")],
    "cemetery_obstacle_start": [(f"(({SCORES}) & 7)", "((" + " + ".join(f"game.player_variables[{number}].score % 10" for number in range(4)) + ") & 7)")],

    # ---- the seconds ----
    **{function: [("game.bonus_seconds = 0x10;", "game.bonus_seconds = 10;")] for function in ("bonus_1_contest_set_up", "bonus_2_set_up")},
    "bonus_timer_tick": [("""	uint8_t old_frames = game.bonus_frames;

	if (old_frames == 0)
		game.bonus_frames = old_frames;
	else
	{
		uint8_t frames = bcd_add8(old_frames, 0x99);

		if (frames == 0)
			game.bonus_frames = frames;
		else
		{
			frames = bcd_add8(frames, 0x99);
			game.bonus_frames = frames;
			if (frames != 0)
				return false;
		}
	}
	uint8_t seconds = game.bonus_seconds;
	if (seconds != 0)
	{
		game.bonus_seconds = bcd_add8(seconds, 0x99);
		game.bonus_frames = 0x98;
		return false;
	}
""", """	if (game.bonus_frames > 2)
	{
		game.bonus_frames -= 2;
		return false;
	}
	game.bonus_frames = 0;
	if (game.bonus_seconds != 0)
	{
		game.bonus_seconds--;
		game.bonus_frames = 98;
		return false;
	}
""")],
    "unused_bonus_draw_timer_digits": [("game.bonus_seconds >> 4", "game.bonus_seconds / 10"), ("(game.bonus_seconds & 0xF)", "game.bonus_seconds % 10"),
                         ("(game.bonus_frames >> 4)", "game.bonus_frames / 10"), ("(game.bonus_frames & 0xF)", "game.bonus_frames % 10")],
    # (player 4's: it is what is left of its countdown, or gone of its game over)
    "bonus_pan_start": [("	player_counters->seconds = 0x80;\n",
                         "	if (game.player_variables[3].state == PLAYER_GAME_OVER)\n		player_counters->game_over_frames = 128;\n	else\n"
                         "		player_counters->seconds = 80;\n")],
    "continue_screen": [("""		uint8_t seconds = bcd_add8(0x99, game.continue_seconds);

		if (seconds == 0x99)
		{
			continue_time_over();
			return;
		}
		game.continue_seconds = seconds;
		game.continue_frames = 0;
""", """		if (game.continue_seconds == 0)
		{
			continue_time_over();
			return;
		}
		game.continue_seconds--;
		game.continue_frames = 0;
"""), ("""		uint8_t seconds = bcd_add8(0x99, game.continue_seconds);

		if (seconds == 0x99)
		{
			continue_time_over();
			return;
		}
		game.continue_frames = 0;
		game.continue_seconds = seconds;
		countdown->seconds = seconds;
""", """
		if (game.continue_seconds == 0)
		{
			continue_time_over();
			return;
		}
		game.continue_frames = 0;
		game.continue_seconds--;
		countdown->seconds = game.continue_seconds;
""")],
    "player_playing": [("->seconds = 0x20;", "->seconds = 20;"), ("game.continue_seconds = 0x20;", "game.continue_seconds = 20;")],
    "player_continue_countdown": [("""			countdown_digits->seconds = bcd_add8(0x99, countdown_digits->seconds);
			if (countdown_digits->seconds == 0x99)
			{
				countdown_digits->seconds = 0;
				countdown_digits->frames = 0;
""", """			if (countdown_digits->seconds != 0)
				countdown_digits->seconds--;
			else
			{
"""), ("countdown_digits", "countdown", 5)],
    "player_game_over": [("->seconds++;", "->game_over_frames++;"), ("->seconds < 0xC0", "->game_over_frames < 0xC0"), ("->seconds = 0;", "->game_over_frames = 0;")],

    # ---- what shows them ----
    "print_two_digits": [("uint8_t bcd_byte)", "uint8_t number)"), ("bcd_byte >> 4", "number / 10"), ("bcd_byte & 0xF", "number % 10")],
    "print_four_digits": [("""	uint8_t high_byte = value >> 8;

	print_digit_or_blank(column, row, high_byte >> 4);
	print_digit_or_blank(column + 1, row, high_byte & 0xF);
	uint8_t low_byte = value;
	uint8_t digit = low_byte >> 4;
	if (digit == 0 && high_byte == 0)
""", """	print_digit_or_blank(column, row, number / 1000);
	print_digit_or_blank(column + 1, row, number / 100 % 10);
	uint8_t digit = number / 10 % 10;
	if (number < 10)
"""), ("low_byte & 0xF", "number % 10"), ("uint16_t value)", "uint16_t number)")],
    "gauges_at_most_99": [("""	uint8_t bits = value;
	const uint8_t *bcd_powers = bcd_bit_values;
	bool past_99 = false;
	uint8_t bcd = 0;

	for (uint8_t bit_count = 0; bit_count < 8; bit_count++)
	{
		if (bits & 1)
		{
			uint8_t bit_value = *bcd_powers;

			past_99 = bcd_add8_carry(bcd, bit_value);
			bcd = bcd_add8(bcd, bit_value);
		}
		if (past_99)
			break;
		bcd_powers++;
		bits >>= 1;
	}
	if (past_99)
		return 153;
	return bcd;
""", """	return value > 99 ? 99 : value;
""")],
    "gauge_print_count": [("""	uint8_t tens_index = count & ~0xF;

	if (tens_index == 0)
		tens_index = 0xA0;
	const struct big_digit *digit = &big_digits[tens_index >> 4];
""", """	const struct big_digit *digit = &big_digits[count < 10 ? 10 : count / 10];
"""), ("&big_digits[count & 0xF]", "&big_digits[count % 10]")],
    "continue_draw_count": [("continue_digit_pictures[seconds >> 4], (seconds >> 4) == 0)", "continue_digit_pictures[seconds / 10], seconds < 10)"),
                            ("continue_digit_pictures[seconds & 0xF]", "continue_digit_pictures[seconds % 10]")],
    "high_scores_print_entries": [
        ("table_place >> 4", "table_place / 10"), ("(table_place & 0xF)", "table_place % 10"), ("table_place = bcd_add8(table_place, 1);", "table_place++;"),
        ("		uint16_t digits_shifted = score_record->score;\n", "		uint16_t digit_value = 1000;\n"),
        ("""			if (table_digit_shown || table_characters_left == 1 || (digits_shifted & 0xF000))
			{
				sprite = print_sprite_letter(sprite, (digits_shifted >> 12) + '0', 0);
""", """			uint8_t digit = score_record->score / digit_value % 10;

			if (table_digit_shown || table_characters_left == 1 || digit != 0)
			{
				sprite = print_sprite_letter(sprite, digit + '0', 0);
"""), ("			digits_shifted <<= 4;\n", "			digit_value /= 10;\n")],
    "name_entry_draw_column": [
        ("	game.entry_digit_state = bcd_add8(entry->place, 1);\n	uint8_t place_tens = game.entry_digit_state >> 4;\n",
         "	uint8_t place = entry->place + 1;\n	uint8_t place_tens = place / 10;\n"),
        ("(game.entry_digit_state & 0xF) + '0'", "place % 10 + '0'"),
        ("game.entry_score >> 12", "game.entry_score / 1000"), ("(game.entry_score >> 8) & 0xF", "game.entry_score / 100 % 10"),
        ("(game.entry_score >> 4) & 0xF", "game.entry_score / 10 % 10"), ("(game.entry_score & 0xF) + '0'", "game.entry_score % 10 + '0'")],

    # (its table holds no code: there is nowhere to go)
    "unused_enemy_run_action_jump": [("	invalid_jump(action);\n", "")],
    # (where the object that is none is goes with the layer's cells, as the original has it there)
    "clear_text_layer": [("	fill_cells(LAYER_TEXT, 50, 0, 2, LAYER_ROWS, 0x3F, 0);\n", "	fill_cells(LAYER_TEXT, 50, 0, 2, LAYER_ROWS, 0x3F, 0);\n" + "".join(
        f"	game.nobody.{axis}{part} = 0;\n" for axis in "xyz" for part in ("", "_fraction", "_speed")))],
}

FIRST = """\
/* The settings the EEPROM keeps, by their cells from 68 on: those the game reads */
enum setting
{
	SETTING_COINAGE = 1,
	SETTING_DIFFICULTY = 4,
	SETTING_LIVES = 5,
	SETTING_ATTRACT_SOUND = 6,
	SETTING_SCREEN_FLIP = 7,
	SETTING_COIN_SLOTS = 8,
	SETTING_SOUND_OUTPUT = 9,
	SETTING_FIRST_CREDIT_COINS = 10,
};

/* The two seats of the game where each player chooses a character. What a player has of its own is then by its seat (its state,
   its score, its play status, its counters, its coin slot, its initials) or by its character (its lives, its life, its object,
   its controls, its bit in players_playing): of the four there are of each, the first two are the seats' */
#define SEATS 2
#define NO_CHARACTER 0xFF
#define NO_SEAT 0xFF

#define BUTTON_START 0x80
#define FOOD_JUMP_OUT_VANISHING 7    /* ... and the puff that the later program makes then */
#define GAME_START_SHOW_CHOICES 2    /* a step of the game's start, after the others */

/* A blow after the others of an enemy, and what it does to it (game_rules.knock_far) */
#define HIT_KNOCK_FAR 0x15
#define ENEMY_KNOCKED_FORWARD_FAR 13
#define ENEMY_KNOCKED_BACK_FAR 14

/* What is given for an enemy, by its entry of score_additions, where each gives its own (game_rules.score_by_enemy) */
#define POINTS_3 3
#define POINTS_5 4
#define POINTS_10 5
#define POINTS_20 6
#define POINTS_30 7
#define POINTS_50 8
#define POINTS_100 9
#define POINTS_200 10

/* The objects that only game_rules.hidden_items puts in, by their type */
#define OBJECT_TYPE_SCENERY_DROPPER 85
#define OBJECT_TYPE_POPPED_FOOD 86
#define OBJECT_TYPE_FOOD_ROCK 87
#define OBJECT_TYPE_RELEASED_ITEM 88
#define OBJECT_TYPE_HIDDEN_ITEM 89
#define OBJECT_TYPE_BOMB 90
#define OBJECT_TYPE_STAGE_8_BOSS_FOOD 92
#define RELEASED_ITEM_FROM_SIDE 14  /* of released_item_records, the one that is thrown in from the left */
#define HIT_BIG_FOOD 0xF9
/* ... the states of a bomb: 1 and 2 lie */
#define BOMB_START 0
#define BOMB_PICK_UP 3
#define BOMB_THROW 4
#define BOMB_FLY 5
#define BOMB_REBOUND 6
/* ... and of a rock with food: 1 stands */
#define FOOD_ROCK_START 0
#define FOOD_ROCK_CARRIED 2
#define FOOD_ROCK_PICK_UP 3
#define FOOD_ROCK_THROWN 4
#define FOOD_ROCK_FLY 5
#define FOOD_ROCK_BREAK 6
/* The health counted at a stage's end (game_rules.vital_bonus): a story's operation, and the steps of it, in frames */
#define STORY_ACTOR_COUNT_VITALITY 38
#define STAGE_8_END_CROWD 5
/* The steps of a Maggie of the name entry (game_rules.longer_ending) */
#define MAGGIE_WALKS 0
#define MAGGIE_STOPS 1
#define MAGGIE_JUMPS 2
#define MAGGIE_STANDS 3
#define SOUND_MAGGIE_JUMPS 0x4800
#define VITAL_BONUS_START 1
#define VITAL_BONUS_COUNT 32
#define VITAL_BONUS_END 128
#define SOUND_VITAL_BONUS 0x3B01
#define RUNNING_ANIMAL_FALLING 0xFD  /* a thrown animal that falls into a pit (game_rules.object_details) */
#define PLAYER_CHOOSING 6         /* a seat's state, after the players' ones */
#define GAME_CHOOSING_PHASE 5     /* a phase of the game, after the others: a player who came back chooses a character */
#define SOUND_CURSOR 0x3901
#define SOUND_CHARACTER_CHOSEN 0x3F18    /* Marge's, and the others' after it */

/* A portrait of the screen where the seats choose: who has it, and what it does once it is under a hand */
#define PORTRAIT_FREE 0
#define PORTRAIT_UNDER_CURSOR 1
#define PORTRAIT_TAKEN 2
#define PORTRAIT_TURNS 0
#define PORTRAIT_BLINKS 1
#define PORTRAIT_BLINKING 2

struct seat_input
{
	uint8_t now;      /* the buttons and the joystick held this frame */
	uint8_t last;     /* ... and the frame before */
	uint8_t pressed;  /* those pressed now */
};

struct game_seats
{
	struct seat_input inputs[SEATS];
	uint8_t characters[SEATS];         /* the character of each: NO_CHARACTER, or a player's number */
	uint8_t chosen_characters[SEATS];  /* the one it had last, which its next choice starts from */
	uint8_t of_characters[4];          /* the seat that has each character: NO_SEAT, or 0 or 1 */
	uint8_t characters_taken;          /* the characters that a seat plays or has its cursor on, a bit each */
	uint8_t playing;                   /* the seats that play, a bit each */
	uint8_t bonus_places[4];           /* in the bonuses, the place from the left of each character: the seats' are the first ones */
	uint8_t bonus_characters[4];       /* ... and the character of each place */
	uint8_t seconds_to_choose;         /* what is left of the seconds to choose at the game's start */
};

struct title_card_counts
{
	uint8_t frames;                    /* how many it has been up */
	uint8_t picture_wait;              /* what is left until stage 7's second picture */
};

struct maggie_jumps
{
	uint8_t letter_chosen;             /* not 0 in the frame that a player has chosen a letter in */
	uint8_t heard;                     /* not 0 once one of them has jumped with its sound */
};

"""

# (what is taken for an object where a link leads to none: one for all, so that who is given it can be told from it)
# what the original takes for an object where a link leads to none: its place 0, where the colours of the text layer's first cells are, out
# of the screen. These are the fields that the game looks at or changes there; the rest of it stays at 0
NOBODY = [("nobodys_shadow", "sprite_entry", "the shadow of who has no slot left for it: it is not drawn, and what is set of it is the object's below too",
           ("flags", "depth", "code", "y", "x", "zoom_y", "zoom_x", "priority_and_colour")),
          ("nobody", "object", "the object that is none: the game goes by it, and even moves it, where it follows a link that nothing has set",
          ("flags", "state", "animation_flags", "attributes", "x", "x_fraction", "x_speed", "y", "y_fraction", "y_speed", "z", "z_fraction", "z_speed",
           "vitality", "shadow_player", "floor_z", "player.hold_presses", "player.blink_frames", "player.attackers", "player.sides_taken"))]

AFTER_STATE = """\
/* The number that a byte of the data says, two decimal digits */
static inline uint8_t two_digits(uint8_t digits)
{
	return 10 * (digits >> 4) + (digits & 0xF);
}

/* What comes after the last object of a list (0 enemies, 1, 2 child objects, 3 the stage's event) */
static inline struct object *object_list_end(uint8_t list)
{
	return &game.objects[object_lists[list] + object_list_sizes[list]];
}

/* The high byte of the random number, which is the one the game goes by */
static inline uint8_t random_byte(void)
{
	return game.random_state >> 8;
}

/* The first cell of the row of the floor's map that a cell is in */
static inline uint8_t *floor_map_row(const uint8_t *cell)
{
	return &game.floor_map[(cell - game.floor_map) & ~(LAYER_COLUMNS - 1)];
}

"""

# What the records of the program's data say of a player or of a layer by the places the original has it at
def access(function, kind, record, what, before=""):
    return f"{before}static inline {kind}{function}(const struct {record} *{record})\n{{\n\treturn {what};\n}}"


ACCESS = {
    "bonus_player_controls_pressed_of": access(
        "bonus_player_controls_pressed_of", "uint8_t *", "bonus_player", "&game.player_controls[bonus_player_number(bonus_player)].pressed",
        "/* Which player one is, from its bit: 1, 2, 4 or 8 */\nstatic inline int bonus_player_number(const struct bonus_player *bonus_player)\n"
        "{\n\treturn bonus_player->bit == 8 ? 3 : bonus_player->bit >> 1;\n}\n\n"),
    "bonus_player_object_of": access("bonus_player_object_of", "struct object *", "bonus_player",
                                     "&game.objects[2 * bonus_player_number(bonus_player)]"),
    # (the record has the object's number)
    "placement_object_of": "", "story_object_start_object_of": "",
    "bonus_player_presses_of": access("bonus_player_presses_of", "uint8_t *", "bonus_player",
                                      "&game.bonus_1_presses[bonus_player_number(bonus_player)]"),
    **{f"gauge_player_{name}_of": access(f"gauge_player_{name}_of", kind, "gauge_player", what) for name, kind, what in (
        ("counters", "struct player_counters *", "&game.player_gauges[gauge_player->number]"),
        ("health", "uint8_t *", "&game.player_variables[gauge_player->number].kept_life"),
        ("lives", "struct player_values *", "&game.player_variables[gauge_player->number]"),
        ("score", "uint16_t *", "&game.player_variables[gauge_player->number].score"),
        ("status", "uint8_t *", "&game.player_variables[gauge_player->number].state"))},
    **{f"layer_map_{name}_of": access(f"layer_map_{name}_of", kind, "layer_map",
                                      f"layer_map->tiles == LAYER_A_AT(0, 0) ? {to}game.layer_a_{name} : {to}game.layer_b_{name}")
       for name, kind, to in (("offset_x", "uint16_t *", "&"), ("offset_y", "uint16_t *", "&"), ("offset_y2", "uint16_t *", "&"),
                              ("scroll_x", "uint16_t ", ""), ("scroll_y", "uint16_t ", ""))},
    **{f"layer_scroll_{axis}_of": "\n\n".join(
        access(f"layer_scroll_{axis}{part}_of", kind, "layer_scroll",
               f"layer_scroll == layer_scroll_records[0] ? &game.layer_a_scroll_{axis}{part} : &game.layer_b_scroll_{axis}{part}")
        for part, kind in (("", "uint16_t *"), ("_fraction", "uint8_t *"))) for axis in "xy"},
    # (its colour is its number)
    **{f"name_entry_player_{name}_of": access(f"name_entry_player_{name}_of", kind, "name_entry_player", what) for name, kind, what in (
        ("controls_held", "uint8_t *", "game_rules.choose_character ? &game.seats.inputs[name_entry_player->colour].now\n\t\t: &game.player_controls[name_entry_player->colour].held"),
        ("controls_pressed", "uint8_t *", "game_rules.choose_character ? &game.seats.inputs[name_entry_player->colour].pressed\n\t\t: &game.player_controls[name_entry_player->colour].pressed"),
        ("initials", "struct name_initials *", "&game.name_entry_initials[name_entry_player->colour]"),
        ("repeat_wait", "uint8_t *", "&game.name_entry_repeat_waits[name_entry_player->colour]"),
        ("score", "uint16_t *", "&game.player_variables[name_entry_player->colour].score"),
        ("sprites", "struct sprite_entry *", "&game.sprites[16 * name_entry_player->colour]"))},
    # (the original counts a player's lives in the low byte of the two)
    **{f"player_{name}_of": access(f"player_{name}_of", kind, "player", what) for name, kind, what in (
        ("countdown", "struct player_counters *", "&game.player_gauges[player->number]"),
        ("credit_given", "uint8_t *", "&game.coin_slots[player->number].credit_given"),
        ("life", "uint8_t *", "&game.player_variables[player->number].kept_life"),
        ("lives", "uint8_t *", "&LOW_BYTE(game.player_variables[player->number].lives)"),
        ("play_status", "uint8_t *", "&game.play_statuses[player->number]"),
        ("pressed", "uint8_t *", "&game.player_controls[player->number].pressed"),
        ("score", "uint16_t *", "&game.player_variables[player->number].score"),
        ("state", "uint8_t *", "&game.player_variables[player->number].state"))},
    "queued_job_number": "", "queued_sound_number": "",
}

FUNCTIONS = """\
/* The step of an effect that a slot of the palette jobs still has, when another job goes over the high byte of its place: the low byte stays */
static inline void leave_palette_step(struct palette_job *job)
{
	if (job->effect.step != NULL)
		job->last_effect.step = job->effect.step;
	job->effect.step = NULL;
}

/* Starts a job of a kind in a free slot. Nobody reads what the last job left there (but for a fade, the range it goes on from), and the
   original has the new job's things over some of its bytes: what they go over is no longer there */
static inline void start_palette_job(struct palette_job *job, uint8_t kind)
{
	switch (kind)
	{
	case PALETTE_JOB_LOAD_SETS:
		leave_palette_step(job);
		job->fade.ranges = 0;
		break;
	case PALETTE_JOB_EFFECT:
		job->last_effect.step = NULL;
		job->fade.ranges = job->fade.frames_left = job->fade.ranges_left = 0;
		job->flash.frames_left = job->flash.background_sprites_text = 0;
		break;
	case PALETTE_JOB_BACKGROUND_COLOUR:
		leave_palette_step(job);
		job->sets.loads = job->sets.set = 0;
		break;
	case PALETTE_JOB_DARKEN:
	case PALETTE_JOB_BRIGHTEN:
		job->effect.step = job->last_effect.step = NULL;
		job->flash.flash_layers = job->flash.frames_left = job->flash.background_sprites_text = 0;
		job->effect.frames_waited = job->effect.delay = job->effect.extra_colours = 0;
		break;
	case PALETTE_JOB_WHITE_FLASH:
		job->effect.step = job->last_effect.step = NULL;
		job->fade.ranges = job->fade.frames_left = 0;
		break;
	case PALETTE_JOB_CLEAR:
		/* (it goes over the first byte of the two: the other stays) */
		if (job->fade.ranges != 0)
			job->flash.frames_left = (uint8_t)job->fade.ranges;
		job->fade.ranges = 0;
		break;
	}
	job->kind = kind;
}

/* A player's object, by its variables' record */
static inline struct object *player_object_of(const struct player *player)
{
	return &game.objects[2 * player->number];
}

/* A choice of the test mode's that is no setting of the EEPROM's: the two of the premium start */
#define PREMIUM_START_CHOICE 0
#define PREMIUM_COINS_CHOICE 1

/* What a link leads to, or the object that is none */
static inline struct object *object_or_nobody(struct object *object)
{
	return object != NULL ? object : &game.nobody;
}

/* The link an enemy has to the player it goes for: four bosses have it in one of their own */
static inline struct object **enemy_target(struct object *object)
{
	switch (object->type & 0x7F)
	{
	case ENEMY_TYPE_KRUSTY_BALLOON:
		return &object->krusty_balloon.target;
	case ENEMY_TYPE_WRESTLER:
		return &object->wrestler.target;
	case ENEMY_TYPE_STAGE_7_BOSS:
		return &object->stage_7_boss.target;
	case ENEMY_TYPE_BURNS_ROBOT:
		return &object->burns_robot.target_player;
	default:
		return &object->target;
	}
}

"""

LINES = [
    ("""	const uint16_t place = ADDRESS(object), first = ADDRESS(OBJECT_NUMBER(0));

	return place < first ? -1 : (place - first) / (int)sizeof *object;""", """	return object != NULL ? (int)(object - game.objects) : -1;"""),
    ("""	fill_words(ADDRESS(object), 0u, 0x30u);""", """	memset(object, 0, sizeof(*object));"""),
    ("""	return (object->player.held >> 8) != 0u;
}
""", """	return object->player.held != NULL;
}

/* Whether a player holds neither an object nor a weapon */
static inline int holds_nothing(const struct object *object)
{
	return object->player.held == NULL && object->player.weapon == 0;
}
"""),
    ("""static inline struct byte_variable *player_object_kind_of(const struct player *player)
{
	return BYTE_VARIABLE(player->object_kind);
}

static inline struct byte_variable *player_object_life_of(const struct player *player)
{
	return BYTE_VARIABLE(player->object_life);
}

""", ""),
]

# what is other where cells.py goes before
AFTER_CELLS = runpy.run_path(str(Path(__file__).with_name("native_after_cells.py")))
