# license:BSD-3-Clause
# copyright-holders:Sebastian Toyos
"""
Name:        plain_rules/direct.py
Description: the entries of the banks' tables of jumps, for decompiler/direct.py: symbols.txt names an entry that only jumps
             vector_ and the function it goes to (unused_vector_ where nothing calls it)
Version:     0.1.0
Created:     30-12-2026
Modified:    30-12-2026
Author:      Sebastian Toyos
"""
JUMPS = r"(?:unused_)?vector_\w+"

INSTEAD = {
    # (the original's routine leaves the place in a register too, which the entry's caller reads: the C keeps it as a variable)
    "vector_high_score_rank": (
        "high_score_rank(score);\nreturn ram.high_score_place_found;",
        [("place = vector_high_score_rank(name_entry_player_score_of(player_record)->value);\n",
          "high_score_rank(name_entry_player_score_of(player_record)->value);\n\t\tplace = ram.high_score_place_found;\n",
          "the place it finds, where it leaves it")]),
}

UNCALLED = {
    "unused_vector_no_op_1": "an entry that returns at once",
    "unused_vector_no_op_2": "the same",
    "unused_vector_no_op_3": "the same",
    "unused_story_vector_no_op_1": "an entry of the stories' bank that returns at once",
    "unused_story_vector_no_op_2": "the same",
}
