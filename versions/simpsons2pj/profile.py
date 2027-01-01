"""
Name:        profile.py
Description: the 2 players Japan version's (simpsons2pj) own places for the tools, in place of the base's in
             tools/game_profile.py
Version:     0.1.0
Created:     28-11-2026
Modified:    28-11-2026
Author:      Sebastian Toyos

A tool run with --set simpsons2pj takes these instead of the base's (game_profile.own_values), and tools/match_version.py
--from simpsons2p checks that each is where the 2 players World version's went in this one (game_profile.version_places): the fixed program moved, the
code around these places did not change.
"""
# where the program waits for its next frame (the main loop with no job, the boot waiting for the FIRQ, then for the
# test switch to be let go: runtime/include/simpsons/frame.h's), and where the IRQ handler takes the DMA's FIRQ
FRAME_WAITS = (0x0784B5, 0x078317, 0x078371)
FIRQ_POINT = 0x078A8D
# the boot's ROM test's sum, which the board gives (runtime/src/board_code.c), and where the game goes on after it
REPLACED_CODE = {0x078955: ("sum_rom_bytes", 0x078967)}
# the boot's LDA #$48; PUSHS A; PULLS DP
DIRECT_PAGE_SET = 0x07821B
# the sprite engine (draw_object) reading the animation set index at 6000 of the bank animation_sets gives
WINDOW_ELEMENTS = {0x0795E6: {0x6000: "animation_set_index"}}
# the data walk's places (tools/data_walk.py): the engines, the fixed program's text printer, the stories' operations
# and loop (bank 1F, where the base has them), the routines that take a record in a register
DATA_ENGINES = ((0x0795FF, 0x079936), (0x07C208, 0x07C597), (0x07B77F, 0x07BA53), (0x07BBBE, 0x07BC01),
                (0x07C5BA, 0x07C6B6))
FIXED_PRINTER = (0x078EAD, 0x078EC4, 0x078EDD)
STORY_OPERATIONS = 0x03F023
STORY_LOOP = (0x03E7CF, 0x03E7D2)
RECORD_ROUTINES = (0x07CDAF, 0x07CE34, 0x0277DF, 0x07C6F0, 0x07C704)
# the sound program's (the 072-g03 Z80 chip, another revision of the driver): the routine that sets a channel's
# handler, and the instructions that read the music, which --reads checks the sound data walk against
SOUND_HANDLER_SETTERS = (0x0CBD,)
SOUND_DATA_READERS = (0x0359, 0x0366, 0x0368, 0x03D0, 0x03D2, 0x49F7, 0x0D00, 0x0D0A, 0x0D11, 0x0D16, 0x0D1D, 0x0D24,
                      0x0D2B, 0x0D35, 0x0D3C, 0x0D41, 0x0D48, 0x0D4F, 0x0D56, 0x0D60, 0x0D67, 0x0D6C, 0x0D73, 0x0D7A,
                      0x0D81, 0x0D8B, 0x0D92, 0x0D97, 0x0D9E, 0x0DA5, 0x0DAC)
# the program the Japan version's chips were written over (coverage.py's residue): the World version's, which its code
# is made from
EARLIER_SET = "simpsons2p"
# the records that name variables of the game's, as tools/data_names.py has the base's: where in each of the version's own
# the words are, and the variables that are the version's own (two seats, and what each character has by the character)
DATA_FIELDS = {
    "gauge_player": {at: "unread" for at in (0x01, 0x0D, 0x0F, 0x11, 0x17)},
    "gauge_character": {at: "unread" for at in (0x00, 0x02, 0x04)},
    "name_entry_player": {at: "unread" for at in (0x00, 0x02, 0x04, 0x06, 0x08, 0x0A, 0x0E, 0x19, 0x1B)},
    "player": {at: "unread" for at in (0x00, 0x02, 0x04, 0x07, 0x09, 0x0F, 0x11, 0x13, 0x15, 0x17, 0x19, 0x1B, 0x1D, 0x1F, 0x23,
                                       0x25)},
    "portrait_seat": {0x00: "unread", 0x02: "object", 0x04: "unread", 0x06: "unread"},
}
DATA_VARIABLES = {
    0x4A30: "seat_inputs[0]", 0x4A31: "seat_inputs[0].last", 0x4A32: "seat_inputs[0].pressed",
    0x4A33: "seat_inputs[1]", 0x4A34: "seat_inputs[1].last", 0x4A35: "seat_inputs[1].pressed",
    0x4A38: "seat_characters[0]", 0x4A39: "seat_characters[1]",
    0x49F4: "seat_chosen_characters[0]", 0x49F5: "seat_chosen_characters[1]",
}
# the stories' operation that only this version has, the last one (03E7C8): the bonus for the vitality left, after a stage
DATA_STORY_OPERATIONS = {"give_vital_bonus": ""}
# the records whose shape is the version's own, {record: (its bytes, {a part's declaration in tools/data_records.py: here})}:
# a demo is of two players
DATA_RECORDS = {"demo": (8, {"const struct demo_input *inputs[4]": "const struct demo_input *inputs[2]"})}
