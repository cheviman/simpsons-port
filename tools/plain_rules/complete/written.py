# license:BSD-3-Clause
# copyright-holders:Sebastian Toyos
"""
Name:        written.py
Description: the last of the parts: how the files are called and what they say of themselves, and the last turns of the arcade's in the C
Version:     0.1.0
Created:     01-01-2027
Modified:    01-01-2027
Author:      Sebastian Toyos

A frame's work ends before the next frame comes, so nothing has to say that it is running. When the options are left the game starts again: the
arcade's program did it from within the frame's work, over its stack, and here the frame ends and the main loop with it, and the start comes again
(runtime/src/game_program.c). The runtime calls the game's three routines by their own names. A few loops and lines are as one writes them.
"""
import re

GONE = ["story_clear_player"]

HEADERS = {"ram.h": [
    ("""	uint8_t frame_busy;                                   /* true while a frame's work runs; a frame that comes
	                                                         meanwhile does only its first part */
""", """	bool start_again;                                     /* true once the options are left: after the frame the game starts
	                                                         again */
"""),
]}

NEW_LINE = ("			%s;\n			column = line_column;\n			row = line_row;\n			game.test_print_down = 0;\n			continue;\n")
ACROSS_OR_DOWN = "if (game.test_print_down)\n				line_column += %s;\n			else\n				line_row += %s"

EDITS = {
    "run_frame": [
        ("	if (game.frame_busy)\n		return;\n	game.frame_count++;\n	game.frame_busy = true;\n", "	game.frame_count++;\n"),
        ("	update_sprites();\n	game.frame_busy = false;\n", "	update_sprites();\n")],
    "boot": [("	game.frame_busy = false;\n", ""),
             ("starts the frames and runs the main loop: the gauges' drawing and the queued jobs, one\n   at a time. */",
              "starts the frames and runs the main loop: the gauges' drawing and the queued jobs, one\n   at a time. It comes back when the game is to start again. */")],
    "run_jobs": [
        ("with none left it waits\n   for the next frame. */", "with none left it waits\n   for the next frame. It ends when the game is to start again. */"),
        ("			next_frame();\n			continue;\n", "			next_frame();\n			if (game.start_again)\n				return;\n			continue;\n")],
    "test_exit": [("	boot();\n", "	game.start_again = true;\n")],
    "story_actor_waits": [(f"		story_clear_player(&game.objects[{2 * seat}]);\n", f"		clear_object_kind_fields(&game.objects[{2 * seat}]);\n")
                        for seat in range(4)],
    "bear_break_out": [
        ("	for (uint16_t cell = 0; cell < 4 * LAYER_COLUMNS; cell++)\n"
         "		FLOOR_CELL_AT(cell % LAYER_COLUMNS, first_row + cell / LAYER_COLUMNS) = 0;\n",
         "	for (uint8_t floor_row = first_row; floor_row < first_row + 4; floor_row++)\n"
         "		for (uint8_t column = 0; column < LAYER_COLUMNS; column++)\n"
         "			FLOOR_CELL_AT(column, floor_row) = 0;\n")],
    # (its four new lines, each of so many rows)
    "test_print": [
        ("		case 1:\n" + NEW_LINE % "line_row++" + "		case 2:\n" + NEW_LINE % "line_row += 2"
         + "		case 3:\n" + NEW_LINE % (ACROSS_OR_DOWN % (3, 3)) + "		case 4:\n" + NEW_LINE % (ACROSS_OR_DOWN % (4, 4)),
         "		case 1:\n		case 2:\n		case 3:\n		case 4:\n"
         "			/* a new line, so many rows down; or, printing down, so many columns to the right */\n"
         "			if (command > 2 && game.test_print_down)\n				line_column += command;\n			else\n				line_row += command;\n"
         "			column = line_column;\n			row = line_row;\n			game.test_print_down = 0;\n			continue;\n")],
}


def change(c):
    """The state's header by its name, and what the files say of the game"""
    c.text["state.h"] = c.text.pop("ram.h")
    for old, new in (("Name:        ram.h", "Name:        state.h"),
                     ("Description: the game's variables, tables and structures", "Description: the game's state, its objects, its records and its numbers by name"),
                     ("#ifndef SIMPSONS_RAM_H\n#define SIMPSONS_RAM_H\n", "#ifndef SIMPSONS_STATE_H\n#define SIMPSONS_STATE_H\n")):
        c.once("state.h", old, new, "state.h")
    c.once("game.h", '#include "ram.h"', '#include "state.h"', "game.h")
    for name in ("game_entry", "game_frame_routine", "game_sprites_taken"):       # (their prototypes are the runtime's: game/support.h)
        one = c.function("table.c", name)
        c.text["table.c"] = c.text["table.c"][:one.start()] + c.text["table.c"][one.end():].lstrip("\n")
    c.once("table.c", "what the game starts with, what it does at each frame, and the tables it loads by name", "the tables that the game loads by name",
           "table.c")
    for file, text in c.text.items():
        c.text[file], many = re.subn(r"The Simpsons \(arcade, Konami 1991\): the game's 053248 program decompiled into C by\n \*    tools/decompile\.py, "
                                     r"with the names of symbols\.txt\.", "The Simpsons (Konami, 1991), decompiled into C by tools/decompile.py with the names of\n"
                                     " *    symbols.txt.", text)
        if many != 1:
            c.wrong.append(f"{file}: {many} times what it is")
