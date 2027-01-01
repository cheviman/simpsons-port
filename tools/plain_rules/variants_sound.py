# license:BSD-3-Clause
# copyright-holders:Sebastian Toyos
"""
Name:        variants_sound.py
Description: what the sound program of the 2 players versions (the chip 072-g03) has more than the 4 players one's (072-e03)
Version:     0.1.0
Created:     01-01-2027
Modified:    01-01-2027
Author:      Sebastian Toyos

tools/core/z80/variants.py says how it is written. The two programs are the same but for four effects more, 39 to 3C, where the
4 players one has a group that nothing asks for; some songs' instruments and volumes and one effect's volume, which are data
(game/rules.h's later_sound).
"""
from pathlib import Path

FOLDER = Path(__file__).resolve().parents[2] / "variants" / "sound"
EDITS = {
    "start_sound": [
        ("   keyed off, released at the fastest, no noise. 3C-3F: the unused group on FM_7 (no such command is\n   sent). ",
         "   keyed off, released at the fastest, no noise. 39-3C are the same, of the 2 players versions\n"
         "   (later_effect_handlers), where their data is. 3C-3F: the unused group on FM_7 (no such command is\n   sent). "),
        ("	if (sound >= 0x3C)\n", "	bool later = sound >= 0x39 && sound <= 0x3C && has_later_effects();\n	if (sound >= 0x3C && !later)\n"),
        ("	if (sound >= 0x39)\n", "	if (sound >= 0x39 && !later)\n"),
        ("	channel->handler = effect_handlers[sound - 1];\n",
         "	channel->handler = later ? later_effect_handlers[sound - 0x39] : effect_handlers[sound - 1];\n"),
    ],
}
HANDLERS = {
    "later_effect_handlers": ("the first step of the FM effects 0x39 to 0x3C, by the number less 0x39",
                              ["fm_effect_39", "fm_effect_3a", "fm_effect_3b", "fm_effect_3c"]),
}
TABLES = {"fm_effect_39_patch": "fm_patch", "fm_effect_3b_patch": "fm_patch", "fm_effect_3c_patch": "fm_patch"}
