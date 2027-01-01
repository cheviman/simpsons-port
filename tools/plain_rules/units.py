# license:BSD-3-Clause
# copyright-holders:Sebastian Toyos
"""
Name:        plain_rules/units.py
Description: what the numbers of the game count, for decompiler/units.py

  MEASURES   the kinds, the first that has a place being its own ('at': regular expressions of places as numbers.py writes them,
             "object.timer", "ram.scene_timer", "place_object(x)" for a parameter or a variable of a function, "object.f of
             POINTER" for a field through one pointer). 'written' says how: "decimal" if nothing else, "signed" (a word whose
             top bit is set is a negative), "signed byte" (a byte too), one of WHOLES, "hexadecimal" (left as it is), a dict
             (LETTER, BITS, a flag and a number, the names of a switch's steps or of an enum) or two of them, for the two
             bytes of a word; None for places that hold too many things to be of a kind. 'high': it is counted in the high
             byte of its word too. 'unit': kinds with the same one are added to and compared with one another
  WHOLES     the macros of the numbers written in parts of something, 'least' the smallest part worth writing so
  HALVES     {a kind: what the high byte of its word is of}
  ASKED      {a parameter: (the variable that says what it is, {its value: the kind})}
Version:     0.1.0
Created:     30-12-2026
Modified:    30-12-2026
Author:      Sebastian Toyos
"""
from pathlib import Path

# what the C uses besides its own: the runtime's functions and macros
# (what this pass is given still has the memory by its places: the headers of then, tools/placed)
PLACED = Path(__file__).resolve().parents[1] / "placed" / "game"
HEADERS = [PLACED / "screen.h", PLACED / "memory.h", PLACED / "places.h", PLACED / "support.h"]

# the wholes some numbers are parts of
WHOLES = {
    # x_speed is added to the x and its fraction, a byte (object_move_x)
    "speed": {"macro": "PIXELS", "is": 256, "least": 128, "takes": True,
              "says": "so many pixels in a speed or in a place with its fraction: they count 256ths of a pixel"},
    # scaled_sine_from_table: a sine, 128 at most, times the speed, over 16, is the 256ths of a pixel of x_speed: 32 is one pixel
    "walk": {"macro": "WALK_HALF_PIXELS", "is": 16, "takes": True,
             "says": "so many half pixels a frame in a speed given with its direction: it counts 32nds of a pixel"},
    # a byte that goes round; a quarter more of it is the cosine (set_speeds_from_direction)
    "turn": {"macro": "TURN", "is": 256, "least": 32, "says": "a whole turn, in the directions: 0 is to the right"},
    # what write_object_sprites gives a sprite that is not zoomed
    "zoom": {"macro": "NORMAL_SIZE", "is": 64, "least": 4, "says": "the zoom of what is drawn as big as its picture"},
}
HALVES = {"speed": "pixels", "zoom and its fraction": "zoom"}   # the high byte of the one is the other

# what a request for the palettes is, by what is asked for: request_palette_sets, _effect, _background_colour, _fade, _white_flash
REQUESTS = {"PALETTE_REQUEST_EFFECT": "palette effect", "PALETTE_REQUEST_SETS": "palettes and set",
            "PALETTE_REQUEST_DARKEN": "layers and frames", "PALETTE_REQUEST_BRIGHTEN": "layers and frames",
            "PALETTE_REQUEST_WHITE_FLASH": "layers and frames", "PALETTE_REQUEST_BACKGROUND_COLOUR": "colour"}
ASKED = {"vector_palette_request(request)": ("ram.palette_request_kind", REQUESTS),
         "palette_request(request)": ("ram.palette_request_kind", REQUESTS)}

BITS, LETTER, DECIMAL, ANIMATION = {"bits": True}, {"letter": True}, {"plain": True}, {"flag": "ANIMATION_RESTART"}
BOSSES, BOMBS = {"steps": ["bear", "football_player", "stage_3_boss"]}, {"steps": ["stage_8_boss_bomb_run"]}

MEASURES = (
    # ---- what stays in hexadecimal ----
    {"name": "decimal digits", "written": "hexadecimal", "at": [
        r"player_counters\.seconds", r"ram\.bonus_seconds", r"ram\.bonus_frames", r"ram\.continue_seconds", r"bcd_add8\(\d\)",
        r"\w+\(\w+_bcd\)", r"continue_screen\(seconds\)",
    ]},
    {"name": "colour", "written": "hexadecimal", "at": [r"fill_palette\(2\)", r"(draw|repeat)_tile\(3\)",
        r"\w+\(colour(_2)?\)"]},
    {"name": "tile", "written": "hexadecimal", "at": [
        r"put_tile\(2\)", r"put_tile_colour\(2\)", r"put_two_tiles\(2\)", r"(draw|repeat)_tile\(2\)", r"\w+\(tiles?\)"]},
    {"name": "the screen's registers", "written": "hexadecimal", "at": [
        r"place_sprites_[xy]\(1\)", r"ram\.sprite_scroll_[xy]", r"set_tile_pages\(\d\)", r"set_layer_depths\(\d\)",
        r"set_cabinet_outputs\(1\)"]},
    {"name": "sound", "written": "hexadecimal", "at": [r"\w*queue_sound\w*\(\w+\)", r"send_sound_command\(1\)",
        r"rescued_maggie_sound\((phase_then_sound)?\)", r"\w+\(jump_shout\)"]},
    # ---- words of two numbers ----
    {"name": "bomb's state and wait", "unit": "state and wait", "written": (BOMBS, DECIMAL), "at": [
        r"stage_8_boss_bomb_set_state\(state_wait\)", r"object\.stage_8_boss_bomb\.phase_and_timer"]},
    {"name": "state and wait", "written": (BOSSES, DECIMAL), "at": [r"stage_boss_set_state\(state_wait\)",
        r"\w+\(state_wait\)"]},
    {"name": "damage and hit", "written": (DECIMAL, {"starts": "HIT_"}), "at": [r"\w+\(move_hit\)"]},
    {"name": "width and depth of a box", "unit": "kind and animation", "written": (DECIMAL, DECIMAL), "at": [
        r"player_reset_box\(\)"]},
    {"name": "kind and animation", "written": ({"starts": "KIND_"}, ANIMATION), "at": [
        r"player_start_effect\(kind\)",
        r"\w+\((sign_kind|effect_look|held_look|masked_look)\)"]},
    {"name": "palettes and set", "written": (BITS, DECIMAL), "at": []},
    {"name": "layers and frames", "written": (BITS, DECIMAL), "at": []},
    # ---- steps by their names ----
    {"name": "state", "written": {"steps": ["player_second_sprite_update"]}, "at": [
        r"object\.player\.player_state of AFTER\(player, 1\)", r"player_start_effect\(effect_state\)"]},
    {"name": "player's state", "unit": "state", "written": {"steps": ["player_run_state"]}, "at": [
        r"object\.player\.player_state", r"player_\w+\((state|player_state|state_value)\)"]},
    {"name": "boss's state", "unit": "state", "written": BOSSES, "at": [
        r"object\.(bear|football_player|stage_3_boss)\.phase"]},
    {"name": "stage 8 boss's state", "unit": "state", "written": {"steps": ["stage_8_boss_run"]}, "at": [
        r"stage_8_boss_\w+\(new_phase\)"]},
    {"name": "a state of any object", "written": None, "at": [r"\w+\(state(_number)?\)"]},      # (each object has its own)
    # ---- parts of a whole ----
    {"name": "speed", "written": "speed", "at": [
        r"object\.[xyz]_speed", r"object\.story_actor\.acceleration_[xy]", r"ram\.(shot|lob|stagger)_speed",
        r"ram\.scene_layer_[ab]_speed", r"ram\.camera_x_speed", r"ram\.cemetery_scroll_speed",
        r"stage_boss_knock_away\((z|knock)_speed\)",
        r"object\.player\.attack_gravity", r"object\.enemy_rush\.slow_down", r"\w+\((throw|push|leap)_speed\)",
        r"player_attack_end\(x_speed\)",
    ]},
    {"name": "walk speed", "written": "walk", "at": [
        r"\w+\(walk_speed\)", r"object\.(football_player|buzzing_chaser)\.speed"]},
    {"name": "direction", "written": "turn", "at": [
        r"object\.target_direction", r"\w+\(walk_direction\)", r"object\.\w+\.(\w+_)?direction", r"object\.\w+\.target_heading",
        r"object\.boss_ball\.heading", r"object\.teacup_goon(_ride_arm)?\.angle", r"ram\.ride_part_angle",
        r"ram\.(orbit|wave_sine)_angle", r"ram\.sine_direction", r"ram\.chain_direction",
    ]},
    {"name": "zoom and its fraction", "written": ("zoom", DECIMAL), "at": [r"object\.bonus_1\.(width|height)_zoom"]},
    {"name": "zoom", "written": "zoom", "at": [r"object\.zoom_[xy]", r"sprite_entry\.zoom_[xy](_word)?"]},
    # ---- plain numbers ----
    {"name": "frames", "high": True, "at": [
        r"object\.(\w+\.)?(\w+_)?(timer|wait|time|frames|count_down)", r"ram\.(\w+_)?(timer|wait|time|frames|countdown)",
        r"\w+\((\w+_)?(wait|time|frames)\)", r"object\.\w+\.frames_\w+", r"object\.burns_bomb\.fuse",
        r"player_counters\.(frames|gauge_delay)", r"ram\.frame_count", r"object\.bonus_results\.hop",
        r"object\.bonus_1\.growing",
        r"object\.goon_hat\.flight", r"byte_variable\.value of name_entry_player_repeat_wait_of\(player_record\)",
    ]},
    {"name": "pixels", "written": "signed", "at": [
        r"object\.[xyz]", r"object\.target_d[xy]", r"object\.floor_z", r"object\.box_\w+", r"object\.\w+\.(\w+_)?[xyz]",
        r"ram\.camera_[xy]", r"ram\.layer_[ab]_(last_)?(scroll|offset)_[xy]2?", r"ram\.(\w+_)?(reach|limit|edge)(_[xy])?",
        r"PAST_LEFT\(1\)", r"PAST_RIGHT\(1\)", r"SCREEN_SPAN\(\d\)", r"ram\.\w+_[xy]", r"ram\.cemetery_scroll",
        r"ram\.reunion_walker_stop_offset", r"ram\.\w+_[xy]_(offset|limit)", r"\w+\(\w*screen_[xy]\)",
        r"ram\.held_part_dx", r"ram\.chain_offset_biased", r"ram\.map_(next|draw)_scroll",
        r"object\.stage_8_end\.stop_offset", r"object\.teacup_goon(_ride_arm)?\.radius",
    ]},
    {"name": "pixels to a side", "unit": "pixels", "written": "signed byte", "at": [r"\w+\(x_offset\)",
        r"\w+\(side_offset\)", r"\w+\(x_speed_high(_2)?\)"]},
    {"name": "health", "at": [
        r"object\.vitality", r"object\.\w+\.\w*health\w*", r"player_values\.kept_life", r"object\.damage", r"\w+\(damage\)",
        r"byte_variable\.value of player_(object_)?life_of\(player\)"]},
    {"name": "count", "at": [
        r"(fill_bytes|fill_words|fill_tiles|copy_bytes|colour_tiles|fill_palette)\(3\)",
        r"erase_tiles\(2\)", r"repeat_tile\(4\)", r"\w+\(columns\)", r"ram\.\w+_left", r"\w+\(\w+_(left|to_go)\)",
        r"load_palettes\(palette_count\)", r"object\.player\.\w*presses", r"object\.krusty_balloon\.throws",
        r"object\.football_player\.wrong_way", r"ram\.rank",
        r"\w+\(count\)", r"object\.stage_8_boss\.steps_left", r"player_counters\.gauge_step", r"ram\.dream_wave_size",
        r"wave_sine\(size\)",
        r"object\.bonus_[12]\.(size|level)", r"ram\.step_subphase", r"ram\.map_strip_step", r"ram\.high_score_place_found",
        r"dream_wave_\w+\(line\)",
    ]},
    {"name": "animation", "written": ANIMATION, "at": [
        r"object\.animation", r"\w+\(\w*animation(_number|_base)?\)", r"ram\.portrait_animation",
        r"object\.player\.pose_animation"]},
    {"name": "letter", "written": LETTER, "at": [
        r"\w*print_\w*letter\(letter\)", r"\w+\(character\)", r"data coin_setting_(coin|credit)_digits",
        r"name_initials\.initial_\d"]},
    {"name": "palette effect", "at": []},
    {"name": "number of a text", "written": {"flag": None}, "at": [r"\w+\(text_number\)"]},
    {"name": "number of a piece", "written": {"flag": None}, "at": [r"\w+\(piece_number\)"]},
    {"name": "number of a record", "at": [
        r"\w+\(record_number\)", r"\w+\(look\)", r"\w+\(box_number\)", r"object\.story_actor\.script_number",
        r"object\.parameter",
        r"object\.type", r"object\.action(_step)?", r"\w+\(new_phase\)",
        r"object\.frame", r"object\.portrait\.portrait_frame", r"ram\.cage_part_number", r"ram\.rider_kind", r"ram\.test_page",
        r"test_\w+\((choice(_2)?|next_page|page|page_and_line)\)",
        r"gauge_draw_picture\(picture\)"]},
)
