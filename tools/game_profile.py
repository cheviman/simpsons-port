"""
Name:        game_profile.py
Description: what the shared decompiler core (tools/core) needs to know of The Simpsons: where the game is, its
             ROM set, and its settings
Version:     0.1.0
Created:     05-11-2026
Modified:    01-01-2027
Author:      Sebastian Toyos

The core (arcade-decomp: the decompiler, the CPU frontends, the analysis, the checks) is the same for every
game; this module gives it The Simpsons': the repository's root, the ROM set's module (simpsons_rom: the
regions as the board has them), the names the generated files carry, and the settings of each step for both
programs; a setting this module does not give keeps the core's neutral default. The core's frontend for Konami's
053248 is konami_cpu (its decoder, its static analysis with the banks followed, its lift, the translation scaffold
and the decompiler); the Z80's settings are the SOUND_ ones. The reference, kref, runs the original programs on
MAME's cores against the board model (runtime/).
"""
import importlib.util
import runpy
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent / "core"))

import simpsons_rom as rom  # noqa: E402,F401

ROOT = Path(__file__).resolve().parents[1]


def _set_from_command_line():
    """The set a tool's command line names with --set SET (taken out of it before the tool reads its own arguments),
    or the base"""
    if "--set" not in sys.argv:
        return rom.SET_NAME
    position = sys.argv.index("--set")
    if position + 1 >= len(sys.argv) or sys.argv[position + 1] not in rom.SETS:
        raise SystemExit(f"--set takes one of: {', '.join(rom.SETS)}")
    name = sys.argv[position + 1]
    del sys.argv[position:position + 2]
    return name


# The version the tools work on: the base (simpsons, the set the repository is made from) unless the command line says
# --set SET, another of simpsons_rom.SETS. A version's tools read its ROM (rom/SET.zip) and its symbols
# (build/versions/SET/symbols.txt and sound_symbols.txt, which tools/match_version.py writes from the base's and
# versions/SET/'s), write what they make in build/versions/SET, and take its own places (versions/SET/profile.py) in
# place of the base's below
SET = _set_from_command_line()
VERSION = SET != rom.SET_NAME
BUILD = ROOT / "build" / "versions" / SET if VERSION else ROOT / "build"
ROM = ROOT / "rom" / f"{SET}.zip" if VERSION else ROOT / "rom"
SYMBOLS = BUILD / "symbols.txt" if VERSION else ROOT / "symbols.txt"
SOUND_SYMBOLS = BUILD / "sound_symbols.txt" if VERSION else ROOT / "sound_symbols.txt"
# the C of the version (tools/decompile.py, decompile_sound.py), checked against its own scenarios; src/ is the C of
# every version in one (tools/merge_versions.py)
SOURCE = BUILD / "src" if VERSION else ROOT / "src"
MERGED = ROOT / "src"
ASSETS = BUILD / "assets" if VERSION else ROOT / "assets"                # tools/extract_assets.py's
CONTROLS = ROOT / "tests" / "controls" / SET if VERSION else ROOT / "tests" / "controls"
SCENARIOS = ROOT / "build" / (f"scenarios_{SET}" if VERSION else "scenarios_game_state")
# the runs by frames (the decompiled game's pace: the index says how much of each function they ran)
FRAME_SCENARIOS = SCENARIOS if VERSION else ROOT / "build" / "scenarios_frames"
READS = BUILD / "reads"                         # kref --rom-reads of the scenarios, a folder each
LISTING = BUILD / "listing"                     # the analyses' listings and reports
DECOMPILE_REPORTS = BUILD / "decompile"         # the decompiler's index.txt and unnamed_addresses.txt
SOUND_REPORTS = BUILD / "sound"                 # the sound decompiler's listing, index and timing.txt
SOUND_TIMING = SOUND_REPORTS / "timing.txt"
GAME = "The Simpsons (arcade, Konami 1991)"     # in the generated files' headers
ROM_SET_TITLE = "The Simpsons (simpsons, 4 Players World, set 1)"
CPU = "053248"                                  # Konami's 6809-derived CPU (MAME's konami_cpu_device)
BINARY = "simpsons"                             # its executables: simpsons_game_headless, simpsons_headless
GUARD = "SIMPSONS"                              # the generated headers' include guards: SIMPSONS_GAME_H...
DISASSEMBLER = "konami_cpu.disassembler"        # the 053248's decoder (checked against MAME's at every offset)
ANALYSIS = "konami_cpu.analysis"                # its static analysis, the banks followed
DATA_WALK = "data_walk"                         # the data the engines read, walked (tools/data_walk.py)
# ... and the places of the program it starts from: the engines whose reads in the scenarios it is checked against
# ([first, stop) each: the sprite engine in draw_object, the map engine, the palette effects' requests, the palettes'
# loads, the spawns); the fixed program's text printer (print_text, erase_text, and the one by a colour); the stories'
# operations (story_actor_operations, bank 1F) and where their handlers go back to the loop (story_actor_continue,
# story_actor_finish_frame: the next frame); the routines that take a record in a register (an object's setup,
# set_hit_box, story_put_object, spawn_child_object, and the child object of 6 bytes)
DATA_ENGINES = ((0x079B02, 0x079E39), (0x07C5A2, 0x07C931), (0x07BB12, 0x07BDE6), (0x07BF51, 0x07BF94),
                (0x07C954, 0x07CA50))
FIXED_PRINTER = (0x07936D, 0x079384, 0x07939B)
STORY_OPERATIONS = 0x03F000
STORY_LOOP = (0x03E67C, 0x03E67F)
RECORD_ROUTINES = (0x07D132, 0x07D1B7, 0x0277D6, 0x07CA8A, 0x07CA9E)
RESET_BANK = 0                                  # the bank the board's reset selects (MAME's machine_reset)
# the direct page byte the program keeps the bank it chooses in (LDB #n; STB <$0E; SETLN <$0E: the CPU cannot read
# its own lines back)
BANK_SHADOW = 0x0E
# Where the program waits for its next frame (the main loop with no job, the boot
# waiting for the FIRQ, then for the test switch to be let go), and where the IRQ handler takes the DMA's FIRQ
FRAME_WAITS = (0x0789D1, 0x078817, 0x078882)
FIRQ_POINT = 0x078F7A
# The program's code that the C has something else in place of: where it starts, the function,
# and where the game's code goes on after it. The boot's ROM test adds up the program's chips, which the game does not
# have: the board gives the sums the program keeps for good chips.
REPLACED_CODE = {0x078E68: ("sum_rom_bytes", 0x078E7A)}
# The direct page: the boot sets it to 48 at 07871B (LDA #$48; PUSHS A; PULLS DP), before any instruction reads through
# it, and nothing changes it after (an interrupt's RTI pulls the 48 it pushed): <$xx is the work RAM at 48xx
DIRECT_PAGE = 0x48
DIRECT_PAGE_SET = 0x07871B

# The decompiled program (tools/decompile.py: konami_cpu/decompile.py; it runs on runtime/src/game_program.c): the
# frame waits by name, and when src/ was first written
DECOMPILER = "konami_cpu.decompile"
NOISE_REPORT = "plain_noise_report"           # the meter for a C with nothing of its board's (the core's)
STRUCTURE_CHECK = "plain_check_structure"
# (FRAME_WAITS' places in the fixed program, in order: FRAME_WAIT_NAMES, at the end, keys them by their CPU address)
FRAME_WAIT_MACROS = ("SIMPSONS_FRAME_WAIT", "SIMPSONS_BOOT_WAIT", "SIMPSONS_SWITCH_WAIT")
DECOMPILED = "06-11-2026"
# The noise meter (tools/noise_report.py): the 053248's registers, which the C names its values after until a line
# names them (a, b, d, x, y, u), and the names made of an address (sub_078E68, unused_020686) counted as such
NOISE_REGISTERS = r"(?:[abdxyu]|r\d+)"
# ... and the ones of those (and of the flags' variables) that only pass a value along counted apart, as faithful:
# the handlers reached through the step tables hand D, U, X and the carry on to each other
NOISE_PASSED_VALUES = True
# ... and the plain stack the emitter gives a function's first stack slot when the name is free, counted with the
# stack_N ones (it is no name either)
NOISE_PLAIN_STACK_SLOTS = True
ADDRESS_NAMES = True
# ... and the board's memory model (the reference project's kinds): the places the game keeps variables at are
# RAM_STRUCTURE's below. The runtime's names of places of the memory:
NOISE_PLACE_NAMES = ("MEMORY_COLOURS", "MEMORY_SPRITES", "MEMORY_DEPTH_ROWS", "MEMORY_VARIABLES", "MEMORY_RAM_START",
                     "MEMORY_DATA", "FLOOR_AT")
# the variables that hold a place where the C still writes it as a number (main's 9053c56c: every number of the work
# RAM's places given to one of these is a place, the others are sound commands, waits and coordinates)
NOISE_ADDRESS_VARIABLES = (r"(?:setting|setting_place|playback|clear_to|clear_from|fill_to|health_address|player_fields|"
                           r"tile|tiles|tile_place|gauge_tile|place|sprite|start|controls_and_bit|object|object_place)")
# the screen (runtime/include/game/support.h): the calls that take a tile's cell by its number, the names a number is
# worked out with, the video chips' registers, and the structure of the sprites' words in the memory
NOISE_TILE_CALLS = ("tile_at", "put_tile", "put_two_tiles", "fill_tiles", "copy_tiles", "tile_colour_at",
                    "put_tile_colour", "two_tile_colours_at", "put_two_tile_colours", "draw_tile", "erase_tile",
                    "repeat_tile", "erase_tiles", "colour_tiles")
NOISE_CELL_NAMES = ("TEXT_AT", "LAYER_A_AT", "LAYER_B_AT", "TILE_PLACES", "TILE_TO_COLOUR", "LAYER_TILES",
                    "cell_number")
# (LAYER_COLUMNS is also how many columns there are: only where it moves a number by a row)
NOISE_ROW_STEP = r"[-+*]=?\s*LAYER_COLUMNS\b|\bLAYER_COLUMNS\s*\*"
# a sprite structure's field that is the game's own and no part of the picture: the object that lends it more sprites
NOISE_SPRITE_OWN_FIELDS = ("borrowed_object",)
# of BOARD_PLACES, the ones that take a coordinate and no place
NOISE_COORDINATE_CALLS = ("set_line_scroll",)
NOISE_VIDEO_PORTS = r"(?:tile_chip|sprite_chip)_\w+"
NOISE_SPRITE_STRUCTS = ("sprite_entry",)
# memory moved or filled through its address, what says which bank of the ROM is chosen, and the calls that do a CPU
# instruction's work (the flags' ones are flag_helpers)
NOISE_BLOCK_CALLS = ("copy_bytes", "fill_bytes", "fill_words", "put_bytes", "CLEAR_FIELDS", "COPY_FIELDS", "CLEAR_FROM")
NOISE_BANK_NAMES = ("window_bank", "BANK_WINDOW")
NOISE_CPU_HELPERS = r"konami_(?!(?:carry|overflow)_)\w+|bcd_\w+"
# the calls that keep a 16-bit number for a pointer to the program's data, or give the pointer of one
NOISE_CONVERSION_CALLS = ("keep_link", "kept_link", "game_data_number", "object_place", "held_place", "sprites_after",
                          "cell_number")    # (a helper that compares the data's cell number to know which record it is)
# what reaches the original's memory by its places (the record of no object is at 0, where the text's colours are)
NOISE_ACCESS_CALLS = ("nobody_byte", "nobody_word", "set_nobody_byte", "set_nobody_word")
# reads of the program's data by where it is in it, past the end of its own table as the original does
NOISE_TABLE_CALLS = ()
# the sound's call that stands for the board's bank register
NOISE_SOUND_BUS_CALLS = ("select_song_bank",)
# files of src/ that are the loader's, not the game's (the tables' registry, the places of struct work_ram checked)
NOISE_LOADER_FILES = ("table.c", "ram_places.c", "state_places.c")
# the sound program's C has the same model, in its own memory (SOUND_RAM_AREA), and the headers' data is counted where
# it has no comment
SOUND_MODEL = True
DATA_COMMENTS = True
# ... and the routines that work on memory by its address, whatever is there (a test, a sum), whose memory reached
# through an address they work out is the original's (the faithful measure): function -> why. (A stretch copied, cleared
# or filled is copy_bytes, fill_bytes or fill_words, konami_cpu/blocks.py, and a routine that clears one word at a time
# goes through a typed pointer: none of them is one of these)
MEMORY_ROUTINES = {
    # the boot tests the RAM at 5D00-5FFF with patterns written and read back and clears it, and writes 13 at 7C00, an
    # address with nothing the board writes
    "boot": "the reset: tests and clears the RAM it is about to use by its addresses",
    "test_ram_words": "the boot's RAM test: FFFF, AAAA, 5555 and 0000 written and read back at each word it is handed",
    "test_ram_bytes": "the boot's palette RAM test: FF, AA, 55 and 00 written and read back at every other byte it is "
                      "handed",
    "test_sum_tile_rom": "the test mode's ROM check: the sum of a tile ROM's bytes, read at every 4th byte of the "
                         "K052109's window at 2000, 2048 a page for 64 pages",
}
# The board's memories the program reaches by a place it works out, by what a place of each is (the types symbols.txt gives
# the pointers), and the functions that read and write them (runtime/include/game/support.h): a cell of the tile layers,
# its colour (0x2000 before it: the function takes the cell's place), a colour of the palette, a line's scroll, the
# sprite RAM's words, a byte of a player's inputs (a port, or where the demo plays them)
BOARD_PLACES = {
    "tile": {("read", 8): "tile_at", ("write", 8): "put_tile", ("write", 16): "put_two_tiles"},
    "tile_colour": {("read", 8): "tile_colour_at", ("write", 8): "put_tile_colour",
                    ("write", 16): "put_two_tile_colours", ("read", 16): "two_tile_colours_at"},
    "palette_colour": {("read", 16): "palette_colour_at", ("write", 16): "set_palette_colour",
                       ("write", 8): "set_palette_byte", ("read", 8): "palette_byte_at"},
    "line_scroll": {("write", 16): "set_line_scroll"},
    "sprite_ram": {("write", 16): "put_sprite_word"},
    "input_port": {("read", 8): "read_inputs"},
}
BOARD_NEIGHBOURS = {"tile": (-0x2000, "tile_colour"), "tile_colour": (0x2000, "tile")}
# The program's data read through the pointers the program keeps, by name (konami_cpu/emit.py): the values a pointer
# walks (symbols.txt elements lines) read one at a time at their address, NAME(p), and a record reached by a pointer
# moved any number of bytes, STRUCT(p + n)->field, as the records' copies are made from where they are read
ELEMENT_READS = True
# a table of records the code reads from one record before its start, its numbers counting from 1: bank 1C's team
# moves (0393xx: by the two players' characters, (first x 4 + second) x 8 from 7EA9, the table at 7EB1)
RECORDS_BEFORE = 1
# the data the fixed program reads in the window of a bank it chose by a table, whatever the bank: the sprite engine
# (079AE9) reads the animation set index at 6000 of the bank animation_sets gives the object's kind (079B11 "LDB ,U+;
# STB <$0E; SETLN <$0E", 079B3E "LDU #$6000; CLRA; LDU D,U")
WINDOW_ELEMENTS = {0x079AE9: {0x6000: "animation_set_index"}}
# The objects: 0x60 bytes each, 33 of them one after another from 4A40 (symbols.txt's struct object): the 4 players'
# (4A40 + C0 x player, each with its partner at +60: 07D30C "LDU #$4A40") and the 4 lists the objects' dispatchers run
# (object_lists, 07EFF8: 4D40 x 6, 4F80 x 8, 5280 x 10, 5640 x 1, each list right after the one before). The
# dispatchers hand each handler its object in X (07CB62 "LDX #$4F80" ... "JSR [A,U]")
STRUCT_ARRAYS = {"object": (0x4A40, 33)}
# The K052109's RAM its chip does not look at (after the columns' scroll, 1800-183F), where the game keeps variables as
# it does in the work RAM: the stage's and its players' (1840-185A, cleared with the camera's lines), the enemies'
# (1870-189E) and the scripted scenes' (18E0-18FC); and the name entry's, past its layer B's lines (3840-386F)
SPARE_RAM = ((0x1840, 0x1900), (0x3840, 0x3870))
# struct work_ram has them all by their places, from the first to the work RAM's end (runtime/include/game/memory.h)
RAM_STRUCTURE = ((0x1840, 0x6000),)
RAM_PLACE = "memory_at(MEMORY_RAM_START, MEMORY_RAM_SIZE)"
# Reading the rest of the K052109's RAM does nothing else, as reading its registers (1C00 on) and the board's ports may
PLAIN_BOARD_RAM = ((0x0000, 0x1C00),)
# A value shifted twice by a constant the same way is shifted once by both (decompiler/expressions.py)
JOINED_SHIFTS = True
# The copies of a variable that say nothing go once the C is written (decompiler/copies.py): a constant or a variable
# read where the copy of it was, a value handed back or tested where it comes. The two programs', this one's and the
# sound's
NO_COPIES = True
# The last step over the C (decompiler/open_ram.py): "variables", the work RAM as one structure whose
# fields the C reaches by name; "pointers", the records' addresses as C pointers too. None leaves the C as it was, macros
# over addresses, which decompile.py --closed DIR also writes
OPEN_RAM = "pointers"
OBJECT_REGISTER = "x"
# an object at a fixed address that is of one family in some functions only: the list at 5640 (one object, the
# stage's events) is the story actor in the stories' routines and stage 2's and 8's events (03E804 "LDX #$5640; LDA #$38; STA #$30,X; LBRA $605A":
# a scene's actor started on its script), whose fields an access by its address reads by the family's names (the
# players' objects at 4A40 + C0 n are not always the player family's: the bonus games' objects are there too)
INSTANCE_FAMILIES_BY_FUNCTION = {(0x5640, "story"): "story_actor", (0x5640, "stage_2_events"): "story_actor",
                                 (0x5640, "stage_8_events"): "story_actor"}
# and the players' objects in the routines that reach them by their address (story_actor_drop_players_held, the
# rock in the gorge and the stage 8 watcher waiting for a player's pose), the results' boxes in list 0's slots in
# bonus_results_read_places (symbols.txt's batch 4 has the evidence of each, as "# instance" lines)
INSTANCE_FAMILIES_BY_FUNCTION.update({(0x4A40 + 0xC0 * number, prefix): "player" for number in range(4)
                                      for prefix in ("story_actor_drop_players_held", "gorge_rock_start",
                                                     "belly_dancer_watcher_wait_signal")})
INSTANCE_FAMILIES_BY_FUNCTION.update({(0x4F80 + 0x60 * (2 * number), "bonus_results_read_places"): "bonus_results"
                                      for number in range(4)})
# object 14 in Marge's profile of the attract mode, whose byte 29 on holds its palette effect's job (0405AE, 040610)
INSTANCE_FAMILIES_BY_FUNCTION[(0x4F80, "attract_marge_profile")] = "attract_marge_profile"
OWN_OBJECT_POINTERS = True     # (the object register is the family's object in the pointer analysis too)
NESTED_FAMILIES = True         # (a family's view takes the fields of the families its name extends)
# names by use, as TMNT's: a parameter or result takes the name of the structure read through it, or of the variable
# every caller hands it; a variable stored into, or compared with, one field only takes its name; a constant stored
# into a field typed as a number is a number
PARAMS_BY_USE = True
PARAMS_FROM_CALLERS = True
NAMES_BY_STORES = True
NAMES_BY_COMPARISONS = True
NUMBERS_BY_FIELD = True
# the data flow by part, as TMNT's (konami_cpu/decompile.py): what a function reads to hand back a register, part by
# part (D's bytes, X's); a register written with an operation that leaves some of its parts writes only the others;
# what a function hands back is only what its callers read, once everything is known; a web two local lines name
# takes the name of its definition first in the program (the same C whatever the order of a set)
PASSES_BY_PART = True
UNCHANGED_PARTS = True
NARROW_OUTPUTS = True
CHOSEN_IN_ORDER = True
# the least outputs (dataflow.least_outputs): a step's handlers and the steps hand D, X and U back to each other through
# their tables with no caller that reads them (1587 of 1803 outputs): they are no results, and their callers pass
# nothing for them
LEAST_OUTPUTS = True
# what the registers carry from one routine to a later one that no call links to it (konami_cpu/decompile.py carry,
# decompiler/carried.py) is in global variables: the object lists' runners hand each handler what the handler before
# left in Y, which C would otherwise pass through hundreds of functions as a parameter and a result
CARRIED_REGISTERS = True
# (Y only: U carried too was a global the C used 3886 times as the pointer it is in most routines, with 65 more
# reads through it untyped and 1800 more lines: worse to read)
CARRIED_REGISTER_NAMES = ("y",)
# a parameter a function reads for itself, or a result it works out, stays its own; the carried value crosses by a copy
CARRIED_CUTS = True

# The Z80 sound program (072-e03.6g: 0000-7FFF fixed, 16 KB banks at 8000-BFFF by FE00, which the Z80 only reads as
# data; its RAM at F000): the reset (IM 1, then 0923), the interrupt (0038, from the 053248's read of 1FC4) and the
# NMI (0066, a RETN: the K053260's, which only wakes it), and the jumps through registers followed by what the
# registers hold
SOUND_ENTRIES = {0x0000: "func", 0x0038: "func", 0x0066: "func"}
SOUND_CODE_END = 0x8000
SOUND_FOLLOW_VALUES = True
SOUND_DATA_WALK = "sound_data_walk"             # the music the driver reads, walked (tools/sound_data_walk.py)
# ... and the driver's instructions that read the tracks, the songs' tables and the patches, which --reads checks
# the walk against
SOUND_DATA_READERS = (0x0359, 0x0366, 0x0368, 0x03D0, 0x03D2, 0x495D, 0x0C76, 0x0C80, 0x0C87, 0x0C8C, 0x0C93, 0x0C9A,
                      0x0CA1, 0x0CAB, 0x0CB2, 0x0CB7, 0x0CBE, 0x0CC5, 0x0CCC, 0x0CD6, 0x0CDD, 0x0CE2, 0x0CE9, 0x0CF0,
                      0x0CF7, 0x0D01, 0x0D08, 0x0D0D, 0x0D14, 0x0D1B, 0x0D22)
# The decompiled sound program (tools/decompile_sound.py; the game's runs on runtime/src/sound_program.c, the
# reference tools' on sound_cpu.c and sound_board.c): the Z80's own RAM (F000-F7FF) holds its variables and its 12
# channel records, the program ROM (0000-7FFF) its tables, which the game loads by name from its assets; the board's
# chips are registers on the Z80's bus: the YM2151 (F800-F801), FA00 (a write arms the NMI), the K053260
# (FC00-FC2F, its first four the ports with the 053248) and the bank of 8000-BFFF (FE00)
SOUND_RAM_AREA = (0xF000, 0xF800)
SOUND_ROM_AREA = (0x0000, 0x8000)
SOUND_HARDWARE = [(0xF800, 0xF802, "FM"), (0xFA00, 0xFA01, "NMI_ARM"), (0xFC00, 0xFC30, "PCM"),
                  (0xFE00, 0xFE01, "SOUND_BANK")]
SOUND_NOTES = {
    "variables": ["/* the sound program's variables and channel records, in the Z80's RAM (F000-F7FF) */"],
    "scoped": ["/* RAM as one family of functions uses it */"],
    "tables": ["/* data in the program ROM the code reads, which the game loads from its assets */"],
    "hardware": ["/* the board's registers on the Z80's bus: the YM2151, FA00 (the NMI's arming), the K053260 with",
                 "   the ports between the two CPUs, and the bank of 8000-BFFF (read and written through the bus) */"],
}
# the game's C of the sound program has no Z80 time in it and calls the game's sound layer where the program writes the
# chips (sound_symbols.txt's event lines); tools/decompile_sound.py --timed writes the one with both, for the reference
SOUND_PROGRAM_TIME = False
# its structures are declared for computers of either byte order: one of the other order than the Z80's keeps the
# program's RAM the other way round, so that a value of any width at any address is a plain one there too
# (runtime/include/sound/support.h, which gives the macro)
SOUND_BOTH_ORDERS = "!GAME_BIG_ENDIAN"
# the functions the game has its own of (runtime/sound_replaced.txt) go to a file of their own, which it does not build
SOUND_REPLACED_FILE = ("self_test", "the program's self test as it was, over the board's bus: the game has its own in its "
                       "place (runtime/src/sound_program.c) and does not build this file")
# what the C with the time includes for the board, and what that file does for the board's bus
SOUND_TIMED_SUPPORT = "sound/board_support.h"
SOUND_BUS_HEADER = "sound/board_bus.h"
SOUND_BLOCK_FETCHES = False                     # no LD A,R: the refresh register is never read
SOUND_INTERRUPT_WINDOWS = True                  # the main loop lets the 053248's command in for four NOPs only (EI ... DI)
SOUND_STACK_RESTARTS = True                     # the failed self test loops back to its own LD SP (0B28)
SOUND_CREATED = "06-11-2026"                    # when src/sound/ was first written (its files' headers)
# the registers the whole program keeps (global variables in C, by sound_symbols.txt's register lines): the self test
# leaves its results in the other bank's AF', BC', DE' and HL' (09E6-09FA, 0771-0785, 081F-0833), which the commands
# F1-F7 hand back to the 053248 (04BE-0533)
SOUND_CONTEXT = ("a_alt", "bc_alt", "de_alt", "hl_alt")
SOUND_LOADED_TABLES = True                      # the tables the C reads by name, which the board sets (src/sound/tables.c)
SOUND_TABLES_USED_ONLY = True                   # only the ones the C reads: ld bc,$0007 (a count) names none
SOUND_COUNTED_FROM_ONE = True                   # tables read from an element before them: effect_priorities[i - 1]
SOUND_NAMES_BEFORE_TABLES = 2                   # the base of a table indexed from past its start: effect_levels from level 1
SOUND_TABLE_REGISTERS = True                    # a table read through HL ("ld hl,TABLE; add hl,bc; ld e,(hl)"), by its name
# the handlers the program stores in its channel records (+43) and switches on (run_channel's JP (HL)), by name
SOUND_CODE_VALUES = True
# ... those an "ld hl,HANDLER" hands set_channel_handler (0C33: "ld hl,$436A; jp $0C33", stop_channel 0C30 "ld
# hl,$0C39" runs into it): a function's address loaded for something else is a number (self_test_failed 0B28 "ld
# bc,$1000", a delay; fm_effect_33_retrigger "ld hl,$1208", a pitch)
SOUND_HANDLER_SETTERS = (0x0C33,)
# music_tick's commands E0-FF (4659-4665 "ld l,c; ld h,$00; add hl,hl; ld de,$44A6; add hl,de ... jp (hl)"): a switch on
# the command, its cases the commands' numbers by the names of their code (TRACK_SET_TEMPO); run_channel's is on the
# record's handler itself
SOUND_SWITCH_ON_INDEX = True
SOUND_SWITCH_ON_VALUE = True
# write_operator_level (0DA7 "sla l; jp nc,...") hands back the carriers' mask in L: a byte, H nobody's
SOUND_RESULT_WIDTHS = True
# sound_command answers with two bytes, FC02 the answer and FC03 the command's argument back (04D1 "ld c,a; ld
# ($FC02),bc", B the argument)
SOUND_NAMED_KEPT_BYTES = True
# music_play_note saves BC and then AF at the same place of the stack (42DA "push bc", 42FA "push af"): two variables
SOUND_SEPARATE_SLOTS = {"music_play_note"}
# a pitch is a number, whatever data of the program ROM is at that address (fm_effect_0e "ld hl,$1400; ... call $0DE8"
# would read as a place in a patch): what set_pitch and pcm_set_pitch take in HL
SOUND_NUMBER_ARGUMENTS = {"set_pitch": ("hl",), "pcm_set_pitch": ("hl",)}
# the Z80 writes a record's words a byte at a time: two constant bytes stored at a field and the next are the field's
# word ("ld hl,$0600; ld (ix+$02),l; ld (ix+$03),h": pitch = 0x600; start_music_track 4255 "ld (ix+$3a),$FF; ld
# (ix+$3b),$FF": time = 0xFFFF), or the two fields' bytes (z80/pairs.py)
SOUND_JOIN_CONSTANT_STORES = True
# ... and a word of a record moved in HL ("ld l,(ix+$02); ld h,(ix+$03); add hl,de; ld (ix+$02),l; ld (ix+$03),h") is
# the word, not its two bytes (z80/pairs.py: the pair is not split into its bytes for that)
SOUND_WORDS_IN_MEMORY = True


def own_values(name):
    """A version's own values for the tools ({setting: value}, versions/NAME/profile.py's upper-case names), {} for
    the base"""
    path = ROOT / "versions" / name / "profile.py"
    if name == rom.SET_NAME or not path.exists():
        return {}
    spec = importlib.util.spec_from_file_location(f"profile_{name}", path)
    module = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(module)
    return {key: value for key, value in vars(module).items() if key.isupper()}


def earlier_program():
    """The program a version's chips were written over (coverage.py's residue: where the version's code got shorter,
    the earlier build's bytes are left after it): the set its profile names (EARLIER_SET), the base's by default; None
    for the base"""
    if not VERSION:
        return None
    return rom.build_program(rom.load_set(ROOT / "rom" / f"{globals().get('EARLIER_SET', rom.SET_NAME)}.zip"))


def version_places(values):
    """The places of the 053248 program a set's settings name, in one order ([(setting, place)]): tools/match_version.py
    checks that a version's are where the base's went. The frame waits, the FIRQ's point, the direct page's setting,
    the code the board replaces and where the game goes on after it, the routines that read a bank's window, and the
    data walk's"""
    return ([("FRAME_WAITS", place) for place in values["FRAME_WAITS"]]
            + [("FIRQ_POINT", values["FIRQ_POINT"]), ("DIRECT_PAGE_SET", values["DIRECT_PAGE_SET"])]
            + [("REPLACED_CODE", place) for start, (_, after) in sorted(values["REPLACED_CODE"].items())
               for place in (start, after)]
            + [("WINDOW_ELEMENTS", place) for place in sorted(values["WINDOW_ELEMENTS"])]
            + [("DATA_ENGINES", place) for engine in values["DATA_ENGINES"] for place in engine]
            + [("FIXED_PRINTER", place) for place in values["FIXED_PRINTER"]]
            + [("STORY_OPERATIONS", values["STORY_OPERATIONS"])]
            + [("STORY_LOOP", place) for place in values["STORY_LOOP"]]
            + [("RECORD_ROUTINES", place) for place in values["RECORD_ROUTINES"]])


def sound_version_places(values):
    """The places of the sound program a set's settings name, as version_places does for the 053248's: the
    routines that set a channel's handler, the instructions that read the music"""
    return ([("SOUND_HANDLER_SETTERS", place) for place in values["SOUND_HANDLER_SETTERS"]]
            + [("SOUND_DATA_READERS", place) for place in values["SOUND_DATA_READERS"]])


# the programs tools/match_version.py carries to a version: the CPU's versions module, its symbols, the ROM builder
VERSION_PROGRAMS = (("konami_cpu.versions", "symbols.txt", "build_program"),
                    ("z80.versions", "sound_symbols.txt", "build_sound"))

# (the version's own places in place of the base's; the frame waits' names by the CPU address of each)
globals().update(own_values(SET))
FRAME_WAIT_NAMES = {place & 0xFFFF: name for place, name in zip(FRAME_WAITS, FRAME_WAIT_MACROS)}
# The 12 channel records (sound_symbols.txt's array line) are structures at a fixed address too: an access by the
# address of a field of one reads that field, by the name of its chip's channel (sound_main 0A4D-0AF4 gives each its
# own: "ld ix,$F003; ld (ix+$40),$00" up to "ld ix,$F373; ld (ix+$40),$0B"; F003-F233 the YM2151's 0-7, F283-F373 the
# K053260's voices 0-3)
SOUND_INSTANCES = True
SOUND_NAMED_BASES = {0xF003: "FM_0", 0xF053: "FM_1", 0xF0A3: "FM_2", 0xF0F3: "FM_3", 0xF143: "FM_4", 0xF193: "FM_5",
                     0xF1E3: "FM_6", 0xF233: "FM_7", 0xF283: "PCM_0", 0xF2D3: "PCM_1", 0xF323: "PCM_2",
                     0xF373: "PCM_3"}
# every handler runs on its record in IX (run_channel 0C1B-0C21 "ld l,(ix+$43); ld h,(ix+$44); jp (hl)"): what an
# effect or a drum keeps in +00-+07 means one thing to each (sound_symbols.txt's scoped lines, by the families of the
# handlers' names), and +46-+4F one thing to the YM2151's records and another to the K053260's (the pcm family)
SOUND_FAMILY_STRUCT = "channel"
SOUND_OBJECT_REGISTER = "ix"
SOUND_NESTED_FAMILIES = True
# sound_main sets up the K053260's records by their addresses (0A8D-0B0D "ld ix,$F283 ... ld (ix+$4a),l; ld
# (ix+$4b),h; ld (ix+$4c),$FE"...): what it writes there are the pcm family's fields
SOUND_INSTANCE_FAMILIES = {(0xF283, "sound_main"): "pcm", (0xF2D3, "sound_main"): "pcm",
                           (0xF323, "sound_main"): "pcm", (0xF373, "sound_main"): "pcm"}
# the names of what the code does with a value (decompiler/emit.py, as the 053248's PARAMS_BY_USE and the rest): the
# record a handler runs on is its channel, a value stored into one field only is what that field holds, a loop's DJNZ
# counts its count
SOUND_PARAMS_BY_USE = True
SOUND_NAMES_BY_STORES = True
SOUND_PARAMS_FROM_CALLERS = True
SOUND_NAMES_BY_COMPARISONS = True
SOUND_LOOP_COUNTERS = True
# a value a function keeps as it is and hands to a routine is what that routine calls it (fm_effect_01_move_pitch:
# "ld (ix+$02),l; ld (ix+$03),h; call $0DE8", the pitch)
SOUND_NAMES_PAST_STORES = True

# the state is a structure of the computer's and no place of the Z80's RAM (z80/native.py), by the rules of
# tools/plain_rules/sound_native.py; the C with the time stays over the Z80's memory
SOUND_NATIVE = "sound_native.py"
# ... and what the 2 players versions' sound program has more (z80/variants.py)
SOUND_VARIANTS = "variants_sound.py"
# ... what its chip writes change is followed bit by bit, and a pointer stepped between them is stepped once (z80/events.py)
SOUND_EVENT_BITS = True
SOUND_EVENT_STEPS = True
# ... a result of a byte or a pair through its pointer, arrays only where the code indexes them, a function's first block
# copied for a jump back to it where that takes a control variable away, a value put into the rest a byte's write keeps,
# and the comments of sound_symbols.txt as they are
SOUND_NARROW_RESULTS = True
# no local of it takes the name of a register, which a parameter with no other name has
SOUND_REGISTER_NAMES_KEPT = True
SOUND_ARRAYS_ONLY_INDEXED = True
SOUND_COPIED_ENTRIES = True
SOUND_PARTS_INLINED = True
SOUND_DESCRIBED_AS_GIVEN = True

# ---- the last step over the 053248's C (decompiler/board_calls.py): the game calls no board ----
#
# What the program does to the chips becomes what the game wants of its screen, its sound and its cabinet
# (runtime/include/game/support.h declares the calls), and what only the board needed goes: the watchdog, the views of
# its memories (1FC2), the interrupts' masks and marks, the registers the program reads for nothing. What is left on
# purpose is said by each rule. $name is any expression, $S_name; any statement
BOARD_FUNCTIONS = (
    # the EEPROM's signals, a bit at a time through 1FC2 and 1F81
    "eeprom_write", "eeprom_read", "eeprom_send_unlock", "eeprom_send_write", "eeprom_send_address",
    "eeprom_send_data", "eeprom_deselect", "eeprom_wait_ready", "eeprom_send_lock", "eeprom_send_read",
    "eeprom_receive_data", "eeprom_delay", "unused_eeprom_send_ones")
# What tries the arcade's board out, which the game does not need: the power-on test and the pages of the test mode that
# look at the parts. What they leave is the game's options: the test switch opens them, and their exit starts the game
# again. They are apart with the board's, to be read (src/board/)
BOARD_TESTS = (
    # the power-on test: the memories, the program's chips, the sound computer's
    "ask_sound_cpu_check", "check_work_ram", "send_sound_command_and_wait", "add_bank_bytes", "add_fixed_bytes",
    "print_rom_sum", "set_check_colours", "print_check_result", "ram_rom_check", "read_sound_rom_sum",
    "print_hex_word", "test_ram_words", "test_ram_bytes", "add_rom_bytes",
    # the settings' chip
    "eeprom_verify", "eeprom_test", "eeprom_reset_settings",
    # their ways in from the test mode's bank, and the samples' chips
    "sample_rom_check_answered", "check_sample_rom_1d", "vector_print_game_text", "vector_print_hex_word",
    "start_sample_rom_check", "vector_ask_sound_cpu_check", "check_sample_rom_1f",
    # the test mode's pages: the ROM check
    "test_rom_check_page", "test_rom_check_open", "test_rom_check_run", "unused_test_rom_check_next_step",
    "test_rom_check_step", "test_rom_check_start", "test_rom_check_sum_tiles", "test_rom_check_tiles_result",
    "test_rom_check_sum_sprites", "test_rom_check_1f", "test_rom_check_1d", "test_rom_check_done",
    "test_check_rom_sum", "test_print_rom_ok", "test_print_rom_bad", "test_sum_tile_rom", "test_sum_sprite_rom",
    # the screen's and the colours'
    "test_screen_check_page", "test_screen_check_draw", "test_color_check_page", "test_color_check_draw",
    "test_color_check_draw_ramp",
    # the switches' and the coin slots'
    "test_io_check_page", "test_io_check_open", "test_io_check_run", "test_io_check_draw_bit",
    # the sounds, one by one
    "test_music_page", "test_music_open", "test_music_first_choice", "test_music_choice", "test_music_replay",
    "test_music_play", "test_sound_page", "test_sound_open", "test_sound_first_choice", "test_sound_choice",
    "test_sound_replay", "test_sound_play", "test_sound_test_next", "test_sound_test_first_press",
    # the start buttons', and the menu that led to all of them
    "test_menu_page", "test_start_buttons_page", "test_back_to_menu", "unused_test_print_hex_word",
)
_COLOURS = "io_write8(colour_bases_back_sprites_fixed, {}); io_write8(colour_bases_layers_a_b, {});"
_SPRITE_CONTROL = ("$c = ram.sprite_chip_control {}; ram.sprite_chip_control = $c; "
                   "io_write8(sprite_chip_control_register, $c);")
_LAYER = ("$x = $layer_x; $chip_x = $x - 0x5Au; $swapped = (($chip_x >> 8) & 1u) | 0x1000u; "
          "io_write16(tile_chip_layer_{0}_x, ((uint8_t)$chip_x << 8) | (uint8_t)$swapped); "
          "io_write8(tile_chip_layer_{0}_y, (uint8_t)$layer_y - 0x10u);")
_TEST_SWITCH = "$t = io_read8(test_eeprom_port); if (($t & 1u) == 0u) $S_held;"
# a line's scroll as the chip has it: the low 8 bits first, then the ninth
_WAVE = "set_line_scroll($at, ((uint8_t)($wave + 0x196u) << 8) | (((uint16_t)($wave + 0x196u) >> 8) & 1u)); $at += 2u;"
BOARD_CALLS = {
    "files": {"boot": "the start-up RAM ROM CHECK: the memory tests, the program ROMs' sums and the sound program's checks"},
    "apart": BOARD_FUNCTIONS,
    "tests": BOARD_TESTS,
    # the variables only the functions apart read (board/board.h has them at their places)
    "gone": {"board_control": 0x480F, "sprite_chip_control": 0x4855},
    # what the functions apart reach the board with (board/board.h)
    "bus": ("uint32_t io_read8(uint32_t place);", "void io_write8(uint32_t place, uint32_t value);",
            "uint32_t mem_read8(uint32_t place);", "uint32_t mem_read16(uint32_t place);",
            "void mem_write8(uint32_t place, uint32_t value);", "void mem_write16(uint32_t place, uint32_t value);",
            "void disable_irq(void);", "void enable_irq(void);", "void disable_firq(void);", "void enable_firq(void);",
            "void take_interrupts(void);"),
    "left": r"\b(?:io_\w+|mem_\w+|read_inputs|\w*_register\w*|\w*_port|\w*tile_chip\w*|"
            r"\w*sprite_chip\w*|\w*board_\w*|\w*irq\w*|\w*firq\w*|\w*watchdog\w*|frame_wait(?=\()|take_interrupts|"
            r"set_lines|SIMPSONS_\w+|colour_bases\w*|(?:background|fixed_layer|layer_[ab])_priority|VIDEO_\w+|"
            r"\w*k05\w*)\b",
    "statements": [
        # the colours the layers and the sprites take: a palette of nothing while a screen is drawn, then the game's
        (_COLOURS.format("0x3Fu", "0x36u"), "blank_screen();", "nothing shown"),
        (_COLOURS.format("0x13u", "0x2Cu"), "show_screen();", "the game's colours"),
        (_COLOURS.format("$back", "$layers"), "set_screen_colours($back, $layers);", "the white flash's"),
        # the sprites' chip: bits 0-1 of its control turn them round; the rest takes the sprites at each frame
        (_SPRITE_CONTROL.format("| 3u"), "flip_sprites(1u);", "turned round"),
        (_SPRITE_CONTROL.format("& ~3u"), "flip_sprites(0u);", "not turned round"),
        (_SPRITE_CONTROL.format("| 0x10u"), "", "the sprites are taken at each frame"),
        (_SPRITE_CONTROL.format("& 0xEFu"), "", "the same"),
        ("ram.sprite_chip_control = 0x34u; io_write8(sprite_chip_control_register, 0x34u);", "flip_sprites(0u);",
         "the reset"),
        ("io_write8(sprite_chip_control_register, 0x24u); ram.sprite_chip_control = 0x24u;", "",
         "the reset has not turned them round since"),
        # the views of the board's memories and its FIRQ (1FC2), and the copy the program keeps of it
        ("$c = ram.board_control;", "", "a copy kept to put it back"),
        ("$c = ram.board_control | $bits;", "", "a view"),
        ("$c = ram.board_control & $bits;", "", "a view"),
        ("ram.board_control = $c;", "", "the copy"),
        ("io_write8(board_control_register, $c);", "", "the port"),
        # the interrupts: the frame's routine runs whole, between two of the main loop's steps
        ("enable_irq();", "", ""), ("disable_irq();", "", ""), ("enable_firq();", "", ""),
        ("disable_firq();", "", ""), ("take_interrupts();", "", ""),
        ("io_write8(tile_chip_irq_control, $bits);", "", ""),
        ("do { } while (ram.sprites_pending != 0u);", "", "the sprites are taken before the frame's routine runs"),
        # sound: the command written, and the read of 1FC4 that has the Z80 take it
        ("io_write16(sound_command_port, $command); $r = io_read8(sound_irq_port);", "send_sound_command($command);",
         ""),
        ("io_write16(tile_chip_layer_a_x, $ax); io_write16(tile_chip_layer_b_x, $bx); "
         "io_write8(tile_chip_layer_a_y, $ay); io_write8(tile_chip_layer_b_y, $by);",
         "scroll_layer_a($ax, $ay); scroll_layer_b($bx, $by);", "the reset: 0"),
        ("io_write8(tile_chip_banks_0_1, $first); io_write8(tile_chip_banks_2_3, $last);",
         "set_tile_pages($first, $last);", ""),
        ("io_write8(fixed_layer_priority, $text); io_write8(layer_a_priority, $a); io_write8(layer_b_priority, $b);",
         "set_layer_depths($text, $a, $b);", ""),
        (_TEST_SWITCH, "if (test_switch_held()) $S_held;", ""),
        ("$p = io_read8(coin_switch_port); $to = ~$p;", "$to = ~coin_switches();", ""),
        # registers that change nothing the game shows
        ("io_write8(background_priority, 0x3Fu);", "", "the background is behind everything"),
        ("io_write8(0x1FB6u, 0x17u);", "", "no one knows what 1FB6-1FB8, 1FBB and 1FBC do (MAME)"),
        ("io_write8(0x1FB7u, 0x27u);", "", ""), ("io_write8(0x1FB8u, 0x37u);", "", ""),
        ("io_write8(0x1FBBu, 0u);", "", ""), ("io_write8(0x1FBCu, 5u);", "", ""),
        ("io_write8(sprite_chip_rom_bottom, 0x24u);", "", "the sprites' ROM read back: the ROM check's"),
        ("mem_write8(0x7C00u, 0x13u);", "", "no memory is there: the program's window"),
    ],
    "expressions": [
        ("set_lines($bank)", "select_data_bank($bank)", ""),
        # layer A scrolls whole, or each of its lines by itself (3: every line)
        ("io_write8(tile_chip_scroll_control, 0u)", "scroll_layer_a_by_lines(0u)", ""),
        ("io_write8(tile_chip_scroll_control, 3u)", "scroll_layer_a_by_lines(1u)", ""),
        ("io_write8(tile_chip_flip, $on)", "flip_layers($on)", ""),
        ("io_write16(sprite_chip_scroll_x, $x)", "place_sprites_x($x)", ""),
        ("io_write16(sprite_chip_scroll_y, $y)", "place_sprites_y($y)", ""),
        ("io_write8(board_output_register, $bits)", "set_cabinet_outputs($bits)", ""),
        ("io_write16(0xC00u, $colour)", "set_palette_colour(0xC00u, $colour)", "the background's"),
        ("io_write8($at - 0x2000u, $colour)", "put_tile_colour($at, $colour)", "test_put_tile"),
        ("fill_bytes(0x22CCu, 0x10u, 0x600u)", "fill_tiles(0x22CCu, 0x10u, 0x600u)", "the coinage pages' lines blank"),
        ("fill_bytes(0u, 0u, 0x1000u)", "clear_palette(0u, 0x1000u)", "the reset"),
        # the original's mistakes, a place of the memory where an object's field or a number was meant (symbols.txt):
        # what is there is the colours of the text layer's first tiles, said by the tile's place, 2000 further
        ("io_read8(0x2Fu)", "tile_colour_at(0x202Fu)", ""),
        ("io_write8(0x2Fu, $v)", "put_tile_colour(0x202Fu, $v)", ""),
        ("io_read8(0x31u)", "tile_colour_at(0x2031u)", ""),
        ("io_write8(0x3Cu, $v)", "put_tile_colour(0x203Cu, $v)", ""),
        ("io_read16(0xA0u)", "two_tile_colours_at(0x20A0u)", ""),
        ("io_read8(0xC0u)", "tile_colour_at(0x20C0u)", ""),
        # the objects by depth, a row for every two lines
        ("io_read16(0x3000u + $row)", "DEPTH_ROW(0x3000u + $row)->first", ""),
        ("io_write16(0x3000u + $row, $v)", "DEPTH_ROW(0x3000u + $row)->first = $v", ""),
    ],
    "signatures": {
        # the switches themselves, where the original has the place to read them at: a port, or the demo's own
        "read_controls": ("void read_controls(uint16_t controls, uint16_t port)",
                          "void read_controls(uint16_t controls, uint8_t player)"),
        "update_controls": ("void update_controls(struct player_input *controls, uint16_t port)",
                            "void update_controls(struct player_input *controls, uint8_t switches)"),
        "test_menu_open": ("void test_menu_open(uint16_t *p_text_number, uint32_t *p_line_chosen)",
                           "void test_menu_open(void)"),
    },
    "functions": {
        "boot": [
            ("io_write8(tile_chip_irq_control, 0xFBu);", "stop_frames();",
             "until the game is ready: the options' exit starts it again from a frame"),
            ("do { $d = ram.sprites_pending; leftover_y = 0xFFFu; frame_wait(SIMPSONS_BOOT_WAIT); leftover_y = 0xFFFu; "
             "take_interrupts(); } while ($d != 0u);", "while (ram.sprites_pending != 0u) next_frame();",
             "the wait for the sprites to be taken"),
            ("frame_wait(SIMPSONS_FRAME_WAIT); take_interrupts(); if ((int16_t)$job < 0) continue;",
             "if ((int16_t)$job < 0) { next_frame(); continue; }", "no job: the game has nothing to do"),
            # the power-on test: the first memory with patterns and the rest of it, cleared below anyway, and the
            # settings' chip written over while the test switch is held
            ("$p = 0u; do $S_passes; while ($p != 0x54u);", "", "patterns written and read back"),
            ("$at = ADDRESS(&ram.ram_test_start); $n = 0x300u; do $S_clear; while ($n != 0u);", "", "cleared after them"),
            ("$good = check_work_ram(); if ($good == 0u) $S_stop;", "", ""),
            ("$t = io_read8(test_eeprom_port); if (($t & 1u) == 0u) $S_check;", "", ""),
            ("enable_irq(); take_interrupts(); io_write8(tile_chip_irq_control, 0xFFu);", "start_frames();",
             "each frame runs the game's routine from here on"),
        ],
        "run_frame": [
            (_LAYER.format("a"), "scroll_layer_a(($layer_x - 0x5Au) & 0x1FFu, ($layer_y - 0x10u) & 0xFFu);", ""),
            (_LAYER.format("b"), "scroll_layer_b(($layer_x - 0x5Au) & 0x1FFu, ($layer_y - 0x10u) & 0xFFu);", ""),
            ("$m = ram.game_mode; firq_point(); take_interrupts(); if ($m != 0u) $S_play;",
             "if (ram.game_mode != 0u) $S_play;", "the FIRQ's routine, which came in between, leaves it alone"),
            ("$p = player_1_input_port; read_controls($to, $p);", "read_controls($to, 0u);", ""),
            ("$p = player_2_input_port; $c = $to; read_controls($c, $p);", "$c = $to; read_controls($c, 1u);", ""),
            ("$p = player_3_input_port; $c = $to; read_controls($c, $p);", "$c = $to; read_controls($c, 2u);", ""),
            # (the place it read the fourth player's at stays in U, which the modes' routines hand on: a palette request
            # that wants a job of the caller's looks for one there)
            ("$p = player_4_input_port; $c = $to; read_controls($c, $p);",
             "$p = 0x1F93u; $c = $to; read_controls($c, 3u);", ""),
        ],
        "read_controls": [("update_controls($to, port);", "update_controls($to, player_switches(player));", "")],
        "update_controls": [("$now = ~read_inputs(port);", "$now = ~switches;", "")],
        "demo_play": [("update_controls($to, ADDRESS(&$switches));", "update_controls($to, $switches);",
                       "the demo's switches", 4)],
        "test_menu_update": [("$p = io_read8(player_1_input_port); $b = $p & 0xCu;", "$b = player_switches(0u) & 0xCu;",
                              "")],
        "test_io_check_run": [("$p = player_1_input_port;", "$p = 0u;", "the first player"),
                              ("$b = read_inputs($p);", "$b = player_switches($p);", "")],
        # the test mode is its options' page: the menu's step that loaded the palettes goes there at once
        "test_menu_open": [
            ("copy_bytes($to, $from, 0x20u);", "copy_palette($to, $from, 0x20u);", ""),
            ("test_open_page($at, 0u); $setting = 0x5A60u; $word = 0u; test_read_setting(&$a, &$setting, &$word, &$off); "
             "$number = (uint8_t)($word >> 8); $buttons = (uint8_t)$word; $tiles = 0x255Bu; "
             "$text = test_text_without_ADDRESS; if ($buttons != 0u) $S_with; test_print(0u, &$tiles, &$text, &$chosen); "
             "*p_text_number = $number << 8; *p_line_chosen = $chosen;",
             "ram.test_page = 8u; ram.test_page_step = 0u;", "the options")],
        # (page 0 was the menu: where the options' exit goes, which is now the test mode's own; it starts by what was the
        # way back to the menu, 16)
        "test_run_page": [("test_menu_page(scroll_fraction_left);", "test_exit();", "the options' exit"),
                          ("test_back_to_menu();", "test_menu_open();", "")],
        "test_mode_start": [("ram.mode_step++;", "ram.test_page = 0x16u; ram.mode_step++;", "")],
        # (the step of the menu's page among theirs: their own step never gets there)
        "test_options_page": [("test_menu_open($a, $b);", "test_menu_page(0u);", "")],
        "test_choose_setting": [("test_menu_open($a, &$b);", "$b = test_menu_page(0u);", "")],
        "test_factory_setting_page": [("test_menu_open($a, $b);", "test_menu_page(0u);", "")],
        "test_put_tile": [("io_write8(tiles, $tile);", "put_tile(tiles, $tile);", "")],
        "palette_job_clear": [("fill_bytes($at, 0u, $n);", "clear_palette($at, $n);", "")],
        "bonus_results_draw_box": [("copy_bytes($to, $from, 8u);", "copy_tiles($to, $from, 8u);", "")],
        # the lines of layer A, each with its scroll: 0-255, a plain x
        "dream_wave_straighten": [("fill_words(tile_chip_layer_a_x, 0x9601u, 0x100u);",
                                   "uint16_t line = 0; line = 0u; do { set_line_scroll(line, 0x196u); line++; } "
                                   "while (line != 0x100u);", "")],
        "dream_wave_draw_lines": [("$at = tile_chip_layer_a_x;", "$at = 0u;", ""),
                                  (_WAVE, "set_line_scroll($at, ($wave + 0x196u) & 0x1FFu); $at++;", "")],
        "dream_wave_draw": [("$at = tile_chip_layer_a_x;", "$at = 0u;", ""),
                            (_WAVE, "set_line_scroll($at, ($wave + 0x196u) & 0x1FFu); $at++;", "")],
        "high_scores_wave_out": [
            ("$at = WORD_VARIABLE(tile_chip_layer_a_x);", "uint16_t row = 0; row = 0u;", ""),
            ("$at->value = ($scroll & ~0xFFu) | $low; $at = AFTER($at, 1);",
             "set_line_scroll(row, (($scroll & 1u) << 8) | ($scroll >> 8)); row++;", "")],
    },
}

# the pages of the test mode's options, by their step, as the C has them: every page's jump goes through the four tables
_OPTIONS_SWITCH = (
    "switch ((uint16_t)({page}_ADDRESS + (int8_t)(ram.test_page_step << 1))) {{ "
    "case 0x6049u: case 0x60CBu: case 0x60F4u: case 0x62CBu: test_menu_update({texts}, {chosen}); {back} "
    "case test_options_page_steps_ADDRESS: test_options_open({texts}, {chosen}); {back} "
    "case test_choose_setting_steps_ADDRESS: {setting} test_choose_setting_open({page}_ADDRESS, setting, "
    "&scroll_fraction_left, &line_chosen); {back} "
    "case 0x642Du: {setting} test_choose_setting_run(setting, &scroll_fraction_left, &line_chosen); {back} "
    "case test_factory_setting_page_steps_ADDRESS: test_factory_setting_apply({page}_ADDRESS, {texts}, {chosen}); {back} "
    "case 0x646Fu: test_factory_setting_wait({texts}, {chosen}); {back} }}")

# ---- what is left of the registers' halves and pointers (decompiler/leftovers.py), after the board's step ----
_OWN_OBJECT = ("scene_put_placement($left, $record)", "scene_put_placement(0u, $record)", "")

LEFTOVERS = {
    # a word of which the callers read the low byte alone (the step looks at each of them): the other half is what D's
    # high byte still held
    "low bytes": {"find_layer_column": "p_block_column", "find_layer_row": "p_block_row",
                  "stage_8_boss_player_is_close": "p_playing_bits", "stage_boss_player_is_near": "p_playing_bits",
                  "stage_boss_find_near_player": "p_playing_bits"},
    "functions": {
        # every speed of the table is a whole number of pixels (027D28: 0000, 0100, 0200, 0300, twice): the random byte
        # that takes its low half's place is its fraction
        "krusty_balloon_throw_spread": [
            ("(krusty_balloon_throw_y_speeds[$n] & ~0xFFu) | $random", "krusty_balloon_throw_y_speeds[$n] + $random",
             "")],
        # a direction and a speed, a byte each, are what the routine takes; the offset's low byte is not read
        "hurry_up_go_to_player": [
            ("$offset = vector_direction_to_offset(object, $target, $near); $heading = ($offset & ~0xFFu) | $speed;",
             "uint8_t direction = 0; $offset = vector_direction_to_offset(object, $target, $near); "
             "direction = (uint8_t)($offset >> 8); $heading = (direction << 8) | $speed;", "", 2)],
        # the unused dispatcher's table holds no code: whatever it reads there stops the game, and the address of the
        # table is for nothing else
        "unused_enemy_run_action_jump": [
            ("invalid_jump(UNUSED_HANDLER_ADDRESS(action_handlers + (int8_t)action));", "invalid_jump(action);", "")],
        # the frame gives each player the player's own block of the controls, by number
        "read_controls": [
            ("update_controls(PLAYER_INPUT(controls), player_switches(player));",
             "update_controls(PLAYER_INPUT(ADDRESS(&ram.player_controls) + player * 4u), player_switches(player));", "")],
        # a page's step is 0, and 1 once it is drawn (test_open_page, which the page's first step alone calls; leaving the
        # page clears it): the other cases are the tables that follow the page's own in the program, which no step reaches
        # (two of them would read a setting's record no routine of these pages gives)
        "test_options_page": [
            (_OPTIONS_SWITCH.format(page="test_options_page_steps", back="return;", texts="&ignored16", chosen="&line_chosen",
                                    setting="setting = (uint16_t)leftover_y;"),
             "switch (ram.test_page_step) { case 0: test_options_open(&ignored16, &line_chosen); return; "
             "case 1: test_menu_update(&ignored16, &line_chosen); return; }", "")],
        # every page's text, and the factory's, starts by saying where it goes: no caller's place reaches the screen
        "test_open_page": [
            ("test_print($colour, &tiles, &$text, &$chosen);",
             "uint16_t place = 0; place = 0u; test_print($colour, &place, &$text, &$chosen);", "")],
        "test_factory_setting_apply": [
            ("test_print($colour, &tiles, &$text, &$chosen);",
             "uint16_t place = 0; place = 0u; test_print($colour, &place, &$text, &$chosen);", "")],
        # the hints' and the titles' placements each have their object: the caller's, a list of steps in X, is for none
        "bonus_show_hints_1": [("OBJECT(default_object)", "NULL", "", 2)],
        "bonus_show_hints_2": [("OBJECT(default_object)", "NULL", "", 2)],
        "bonus_title_show": [
            ("title_object = ADDRESS(bonus_put_placement(OBJECT(default_object), bonus_number)); "
             "leftover_y = title_object; OBJECT(leftover_y)->flags = 0x80u;",
             "struct object *title = NULL; title = bonus_put_placement(NULL, bonus_number); title->flags = 0x80u;", "")],
        # a field of the object, given as it is
        "bonus_2_intro_set_up": [
            ("bonus_2_move_player($far, WORD_VARIABLE(ADDRESS(object)), 0xCu);",
             "bonus_2_move_player($far, WORD_VARIABLE(ADDRESS(&object->x)), 0u);", ""),
            ("bonus_2_move_player($far, WORD_VARIABLE(ADDRESS(object)), 0x16u);",
             "bonus_2_move_player($far, WORD_VARIABLE(ADDRESS(&object->z)), 0u);", "")],
        "bonus_2_move_player": [("player = WORD_VARIABLE(ADDRESS(player) + field_offset);", "", "")],
        # places 1 and 6 are all that is asked for: the records are the table's from the first place's on
        "high_scores_print_entries": [
            ("sprite = SPRITE_ENTRY(0x2000u); ram.table_place = first_place;",
             "struct high_score_record *score_record = NULL; struct byte_variable *initial_at = NULL; "
             "sprite = SPRITE_ENTRY(MEMORY_SPRITES); score_record = AFTER(HIGH_SCORE_RECORD(ADDRESS(&ram.high_scores)), "
             "(uint8_t)(first_place - 1u)); ram.table_place = first_place;", ""),
            ("saved_entry = entry;", "", ""),
            ("ram.table_characters_left = 3u; ram.sprite_text_x = 0xB8u;",
             "ram.table_characters_left = 3u; ram.sprite_text_x = 0xB8u; "
             "initial_at = BYTE_VARIABLE(ADDRESS(&score_record->initial_1));", ""),
            ("letter_and_colour = BYTE_VARIABLE(entry)->value << 8; entry++;",
             "letter_and_colour = initial_at->value << 8; initial_at = AFTER(initial_at, 1);", ""),
            ("entry_icon = BYTE_VARIABLE(entry + 2u); digits_shifted = WORD_VARIABLE(entry)->value;",
             "digits_shifted = score_record->score;", ""),
            ("kept_icon = entry_icon->value;", "kept_icon = score_record->icon;", ""),
            ("entry = saved_entry + 8u;", "score_record = AFTER(score_record, 1);", "")],
        "test_factory_setting_page": [
            (_OPTIONS_SWITCH.format(page="test_factory_setting_page_steps", back="return;", texts="&ignored16",
                                    chosen="&line_chosen", setting="setting = (uint16_t)leftover_y;"),
             "switch (ram.test_page_step) { case 0: test_factory_setting_apply(test_factory_setting_page_steps_ADDRESS, "
             "&ignored16, &line_chosen); return; case 1: test_factory_setting_wait(&ignored16, &line_chosen); return; }",
             "")],
        "test_choose_setting": [
            (_OPTIONS_SWITCH.format(page="test_choose_setting_steps", back="break;", texts="p_text_and_choice",
                                    chosen="&setting_chosen", setting="").replace("&scroll_fraction_left", "p_text_and_choice")
             .replace("&line_chosen", "&setting_chosen"),
             "switch (ram.test_page_step) { case 0: test_choose_setting_open(test_choose_setting_steps_ADDRESS, setting, "
             "p_text_and_choice, &setting_chosen); break; "
             "case 1: test_choose_setting_run(setting, p_text_and_choice, &setting_chosen); break; }", "")],
        # the pan starts in the bonus' first frame, with what gauges_count_delays, run before in every frame, left: the
        # last player's counters (the bonus' title, which would leave its object there, shows in the bonus' frame C0)
        "bonus_pan": [
            ("player_counters = (uint16_t)leftover_y; return bonus_pan_start(PLAYER_COUNTERS(player_counters));",
             "return bonus_pan_start(PLAYER_COUNTERS(GAUGE_PLAYER(gauge_player_records[3])->counters));", "")],
        # a palette request's routine by its kind, 0 to 8, as palette_request_handlers has them; kind 8 alone, a boss' shade,
        # which only boss_shade_by_vitality asks for, is given a job: the C asks for it by name
        "palette_request": [
            ("switch (palette_request_handlers[(int8_t)(ram.palette_request_kind << 1) / 2]) { "
             "case 0xBAECu: palette_job = request_palette_sets(request); break; "
             "case 0xBB12u: palette_job = request_palette_effect_in_slot(PALETTE_JOB(palette_job), request); break; "
             "case 0xBB1Fu: palette_job = request_palette_effect(request); break; "
             "case 0xBB71u: palette_job = request_background_colour(request); break; "
             "case 0xBB85u: palette_job = ADDRESS(request_palette_fade(request)); break; "
             "case 0xBBF6u: palette_job = ADDRESS(request_white_flash(request)); break; "
             "case 0xBC78u: palette_job = request_palette_clear(request_high); break; } return palette_job;",
             "switch (ram.palette_request_kind) { "
             "case 0: case 1: return request_palette_sets(request); "
             "case 2: return request_palette_effect(request); "
             "case 3: return request_background_colour(request); "
             "case 4: case 5: return ADDRESS(request_palette_fade(request)); "
             "case 6: return ADDRESS(request_white_flash(request)); "
             "case 7: return request_palette_clear(request_high); } unreachable();", "")],
        "boss_shade_by_vitality": [
            ("palette_request(shade_job_2, normal)", "request_palette_effect_in_slot(PALETTE_JOB(shade_job_2), normal)", ""),
            ("palette_request(palette_job, normal)", "request_palette_effect_in_slot(PALETTE_JOB(palette_job), normal)", "")],
        # a jumper's step is what the scene set, 0 to 3
        "stage_end_run_jumpers": [
            ("switch ((uint16_t)(stage_end_jumper_steps_ADDRESS + (int8_t)((uint32_t)object->type << 1))) { "
             "case stage_end_jumper_steps_ADDRESS: stage_end_jumper_wait(object); break; "
             "case 0x7720u: stage_end_jumper_fly(object); break; case 0x7722u: stage_end_jumper_last_leg(object); break; "
             "case 0x7724u: stage_end_jumper_vanish(object); break; }",
             "switch (object->type) { case 0: stage_end_jumper_wait(object); break; "
             "case 1: stage_end_jumper_fly(object); break; case 2: stage_end_jumper_last_leg(object); break; "
             "case 3: stage_end_jumper_vanish(object); break; }", "")],
        # 07AA03 "PULLS D" takes what 07A9FA "PUSHS D" kept, in the routine this one is the end of: no return address, so
        # it does not return past its caller, and the frame goes on to the points (07A3B9)
        "stage_3_forest_end_phase_tail": [("return 1u;", "return 0u;", "")],
        # a scene's placement goes in its record's own object: the two that take the one they are given (0257BA: hex 28 and 29,
        # their object FFFF) are the links of stage 7's chain (stage_7_scene_put_link). The others were given what the
        # routine before had left in X
        "stage_7_scene_set_up": [_OWN_OBJECT],
        "stage_7_end_board": [_OWN_OBJECT + (2,)],
        "stage_7_end_take_off": [_OWN_OBJECT + (2,)],
        "stage_8_start_show": [_OWN_OBJECT + (6,)],
        "stage_8_end_show": [_OWN_OBJECT],
        "stage_8_end_show_rubble": [_OWN_OBJECT + (3,)],
        "stage_8_end_run_family": [_OWN_OBJECT],
        "stage_end_put_jumpers": [_OWN_OBJECT],
        "stage_2_end_put_players": [_OWN_OBJECT],
        "stage_end_show_players": [_OWN_OBJECT],
        "stage_2_end_set_up": [_OWN_OBJECT],
        "stage_5_end_set_up": [_OWN_OBJECT],
        "post_bonus_2_scene_show": [_OWN_OBJECT],
        # a child's record comes back as it was given
        "vector_spawn_child": [
            ("*p_record = (uint16_t)leftover_y; spawn_child_object(object, *p_record, $child, $list, &$found);",
             "*p_record = (uint16_t)leftover_y; spawn_child_object(object, (uint16_t)leftover_y, $child, $list, &$found);", "")],
        # what it leaves in A: the child's height, upside down, or 0 where there was no free object
        "bear_change": [
            ("vector_spawn_child(object, &$record, &$child, &$height, &$found); $wait = (uint8_t)($height >> 8);",
             "struct object *new_child = NULL; vector_spawn_child(object, &$record, &new_child, &$height, &$found); "
             "$wait = $found ? (uint8_t)~(new_child->z >> 8) : 0u;", "")],
        # ... the animation it has just set
        "wrestler_take_hit": [("($number & 0xFFu) | 0xFF00u", "0xFF00u | object->animation", "")],
        # what its caller had in Y, kept and given back
        "gauges_at_most_99": [("saved_tiles = bcd_powers;", "", ""), ("*p_bcd_powers = saved_tiles;", "", "")],
        # ... the last colours the layer was cleared with, 0
        "test_menu_update": [("$line = (uint8_t)last_edge_colours;", "$line = 0u;", "")],
        # ... and the 0500 of the piece's last speed (03AACF "STD #$0C,U": what burns_robot_throw_piece leaves in D)
        "burns_robot_shed_form_3": [("$high = (uint8_t)(piece_word >> 8); $piece->x = $high << 8;", "$piece->x = 0x500u;", "")],
        # the start of the program is where the reset vector says
        "test_exit": [("switch (reset_vector[0]) { case 0x86CEu: break; }", "", "")],
        # nothing puts these two bosses in the state in which they wait for their target to get up (the original reads the
        # boss there by Y, where the last routine's value is, and not by X, where the boss is)
        "wrestler_wait_target_up": [
            ("boss = OBJECT(leftover_y); target_player = OBJECT(boss->wrestler.target);",
             "target_player = OBJECT(object->wrestler.target);", "")],
        "stage_7_boss_wait_target_up": [
            ("boss = OBJECT(leftover_y); target_player = OBJECT(boss->stage_7_boss.target);",
             "target_player = OBJECT(object->stage_7_boss.target);", "")],
    },
}

# The results, the parameters and the pointers no one reads: what a routine happened to leave in a register, handed on through
# the program (decompiler/demand.py)
DEMAND = True

# ... and then the addresses of the records of its data are pointers to them, and those records what the game loads by name
# (tools/core/decompiler/records.py)
# (the records the program also goes through a byte at a time: a shape's columns, four bytes from one row to the next, and what
# has a few bytes before its tiles or its text; and the ones it goes through a word at a time)
RECORDS = {"bytes": ("shape_column", "tile_block_picture", "name_entry_block", "profile_text_head", "profile_text_place"),
           "words": ("scroll_part",),
           # the variable that holds the bank the program sees at 6000-7FFF: the runtime reads it there
           "bank": "ram.window_bank",
           "functions": {
               # a page's menu follows its text: the address the game keeps of its lines, apart from the pointer that goes
               # through the text
               "test_open_page": [
                   ("text = test_mode_texts[$number]; $tiles = 0u; test_print($colour, &$tiles, &text); "
                    "ram.test_menu_length = TEST_PAGE_MENU(text)->length; $place = text + 1u; "
                    "$address = ((TEST_PAGE_MENU($place)->length << 8) | (TEST_PAGE_MENU($place)->cursor_variable >> 8)); "
                    "ram.test_menu_cursor_variable = $address; ram.test_check_cursor = 0u; ram.test_menu_lines = $place + 2u;",
                    "uint16_t menu = 0, text_start = 0; menu = test_mode_texts[$number]; text_start = menu; "
                    "text = text_start; $tiles = 0u; test_print($colour, &$tiles, &text); "
                    "menu += text - text_start; ram.test_menu_length = TEST_TEXT_BYTE(text); ram.test_menu_cursor_variable = TEST_TEXT_BYTE_16(text + 1u); "
                    "ram.test_check_cursor = 0u; ram.test_menu_lines = menu + 3u;", "")]}}
# ... and the rest of its rules, a file to each part of the game (tools/record_rules/)
# (a file may also have rules of LEFTOVERS' kind, "LEFTOVERS": they go after the ones above)
for part in sorted(Path(__file__).with_name("record_rules").glob("*.py")):
    found = runpy.run_path(str(part))
    rules = found["FUNCTIONS"]
    if set(rules) & set(RECORDS["functions"]):
        raise SystemExit(f"{part.name}: rules another file has: {', '.join(sorted(set(rules) & set(RECORDS['functions'])))}")
    RECORDS["functions"].update(rules)
    RECORDS["bytes"] += found.get("BYTES", ())      # (and the structures a part reads as plain bytes)
    for kind, some in found.get("LEFTOVERS", {}).items():
        own = LEFTOVERS.setdefault(kind, {})
        for name, more in some.items():
            own[name] = [*own.get(name, []), *more] if kind == "functions" else more

# What a routine leaves in Y for one it calls (decompiler/handed.py): a parameter of it. "names": how the value is called
# where the routine has no better name
HANDED = {
    "leftover_y": {
        "names": {
            **dict.fromkeys(("scripted_object_run_script", "scripted_object_set_attributes", "scripted_object_set_kind",
                             "scripted_object_set_animation", "scripted_object_set_place", "scripted_object_set_speeds",
                             "scripted_object_set_accelerations", "scripted_object_toggle_airborne",
                             "scripted_object_set_shadow", "scripted_object_play_sound", "scripted_object_set_zoom",
                             "scripted_object_set_zoom_step", "scripted_object_stop", "story_actor_put_in",
                             "story_actor_put_in_child"), "script"),
            "stage_boss_knock_away": "knock_speed",
            "bear_put_parts": "child_record", "bear_walk": "boulder_record", "bear_check_hit": "state_wait",
            "vector_set_hit_box": "box", "vector_spawn_child": "record",
        },
    },
}

# the passes after RECORDS (decompiler/plainer.py), in this order; what each needs of the game is in tools/plain_rules/
PLAINER = ("places", "fields", "halves", "indexes", "loops", "banks", "numbers",
           "casts", "bytes", "results", "flags", "links", "board", "units", "direct", "repeated",
           "requests", "pairs", "masks", "carry_bits", "heads", "wholes", "second_names", "literals", "declared", "cells",
           "by_name", "second_names", "scratch", "native", "variants")
