# license:BSD-3-Clause
# copyright-holders:Sebastian Toyos
"""
Name:        data_names.py
Description: the objects and the variables of the game's that its data name, and what the scripts' operations take
Version:     0.2.0
Created:     31-12-2026
Modified:    01-01-2027
Author:      Sebastian Toyos

For tools/data_files.py, which writes the game's data. The program's data say an object or a variable by its place in the original's
memory in some records (which object a placement is of), in the stories' scripts, in the pages of the test mode and in the profiles'
texts. The assets say it so:

  an object    its number, 0 to 32, or "callers" where the program has FFFF: the one its function is given
  a variable   its name, as the game's C has it (src/ram.h: struct game): stage_cue, objects[2].animation. The program sets a byte of some
               fields of two, whose other one is 0: they are given whole, and what sets the high byte of a height to 0 is not there

What the game takes by a name it has by a number of its own (runtime/include/game/data_names.h), which the loader gives it
(runtime/src/data_lists.c).
"""
import game_profile

FIRST_OBJECT, OBJECT_BYTES, OBJECTS, CALLERS = 0x4A40, 0x60, 33, "callers"
NO_OBJECT = 0xFFFF

# the fields of a record that are an object's place, and the tables of such words
FIELDS = {("placement", "object"), ("story_object_start", "object")}
TABLES = {"object_lists"}
# ... and the ones that are an object's number, a quarter of its bytes each
QUARTERS = {("team_move", "first_object"), ("team_move", "second_object")}
# the fields that are a part of one of the original's: a colour, which is there 32 times its palette and 2 times its number, and how many palettes
PALETTES, COLOURS = 128, 16
PARTS = {
    ("palette_load", "palette"): ("destination", lambda place: place // 32 % PALETTES),
    ("test_palette", "palette"): ("destination", lambda place: place // 32 % PALETTES),
    ("fade_range", "palette"): ("address", lambda place: place // 32 % PALETTES),
    ("fade_range", "number"): ("address", lambda place: place // 2 % COLOURS),
    ("palette_clear", "palette"): ("address", lambda place: place // 32 % PALETTES),
    ("palette_clear", "palettes"): ("extra_bytes", lambda extra: (extra + 1) // 32),
}

# what leads to an object, by its place
LINKS = {0x1852: "stage_kept_object", 0x1854: "stage_kept_object_2", 0x18E1: "police_car_part_1",
         0x5683: "objects[32].children[0]", 0x5685: "objects[32].children[1]"}
HIGH_BYTE_OF_Z = None
# the fields the scripts set, in the first player's object and its second one, and in the others'
OBJECT_FIELDS = {0x00: "flags", 0x05: "animation", 0x09: "attributes", 0x12: "y", 0x15: "y_speed", 0x16: HIGH_BYTE_OF_Z, 0x17: "z"}
VARIABLES = {
    0x184E: "players_all_idle", 0x1854: "stage_8_door_order", 0x487D: "boss_beaten", 0x4881: "stage_cue", 0x4882: "stage_cue_timer",
    0x4883: "profile_typed", 0x4884: "profile_alias_typed",
    0x5910: "test_menu_cursor", 0x5911: "test_options_cursor", 0x5912: "test_check_cursor", 0x5913: "test_cursor",
    0x5915: "test_music_number", 0x5916: "test_sound_number",
    **{FIRST_OBJECT + OBJECT_BYTES * number + at: field and f"objects[{number}].{field}" for number in range(8) for at, field in OBJECT_FIELDS.items()},
}


def object_of(word):
    """What the assets have for a word of the program's data that is the place of an object"""
    if word == NO_OBJECT:
        return CALLERS
    number, inside = divmod(word - FIRST_OBJECT, OBJECT_BYTES)
    if inside or not 0 <= number < OBJECTS:
        raise SystemExit(f"data: {word:04X} is the place of no object")
    return str(number)


def variable_of(word, names=None):
    """The same for the place of a variable; None, for the byte of one that has to be 0"""
    names = VARIABLES if names is None else names
    if word not in names:
        raise SystemExit(f"data: the data name what is at {word:04X}, which data_names.py has no name for")
    return names[word]


# ---- the operations of the scripts ----

# what each takes, by the order of their numbers: a byte (u8, s8), a word (u16, s16), "sound", a sound's number, "link", a variable
# that leads to an object, or "variable", one that a script sets
CHILD = "s16 s16 u8 u8 u8 s8"
# (a story's: src/ram.h, STORY_ACTOR_...)
STORY = {
    "set_kind": "u8 u8", "set_animation": "u8", "set_place": "s16 s16 s16", "set_speeds": "s16 s16 s16", "set_accelerations": "s16 s16 s16",
    "walk_to": "link s8 u8", "put_in": CHILD, "wait": "u8", "set_accelerations_xy": "s16 s16", "line_up_players": "s16 s16 s16 s8 u8",
    "set_hit_box": "u8 u8 u8", "play_sound": "sound", "halt": "", "set_attributes": "u8", "toggle_airborne": "", "walk_to_partner": "s8 u8",
    "wait_for_object": "link", "wait_for_players": "", "random_player_faces": "u8 link", "set_players_animation": "u8 u8",
    "face_object": "link", "wait_for_height": "u8", "put_in_child": CHILD, "wait_for_camera": "s16", "set_variable": "variable u8",
    "drop_players_held": "", "walk_to_without_turning": "link s8 u8", "wait_for_x": "s16", "place_players": "s16 s16 u8",
    "start_absent_players": "", "play_kind_sound": "sound", "wait_for_floor": "u8", "play_sound_if_player": "sound u8",
    "player_speaks": "sound sound sound sound", "toggle_repeat_sound": "", "toggle_flag": "", "wait_or_presses": "u8 u8", "stop": "",
    # (one more that a version has)
    **getattr(game_profile, "DATA_STORY_OPERATIONS", {})}
STORY_END = 0xFF
# (a scripted object's: src/ram.h, SCRIPTED_OBJECT_...)
SCRIPTED_OBJECT = {
    "set_attributes": "u8", "wait": "u8", "end": "", "set_kind": "u8 u8", "set_animation": "u8", "set_place": "s16 s16 s16",
    "set_speeds": "s16 s16 s16", "set_accelerations": "s16 s16 s16", "toggle_airborne": "", "set_shadow": "u8", "wait_landing": "s8",
    "play_sound": "sound", "set_zoom": "u8", "set_zoom_step": "s8", "stop": "", "wait_x": "s16"}
OPERATIONS = {"story_scripts": {number: one for number, one in enumerate(STORY.items())} | {STORY_END: ("end", "")},
              "scripted_object_scripts": dict(enumerate(SCRIPTED_OBJECT.items()))}
# what the loader is told of each (it gives a number the bytes its type has)
BYTES_OF = {"u8": 1, "s8": 1, "u16": 2, "s16": 2, "sound": 2, "link": 2, "variable": 2}
