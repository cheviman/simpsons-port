# license:BSD-3-Clause
# copyright-holders:Sebastian Toyos
"""
Name:        clock.py
Description: the game's time is its frames, and a sound is played by its number: nothing waits for a processor or asks one
Version:     0.1.0
Created:     01-01-2027
Modified:    01-01-2027
Author:      Sebastian Toyos

tools/core/decompiler/complete.py says how it is written. The sound's own part is sound.py.
"""
EDITS = {
    "boot": [("	send_sound_command(0);\n", "	play_sound(SOUND_STOP);\n")],
    "send_queued_sound": [("Sends the sound board one of the commands the queue holds.", "Plays one of the sounds the queue holds."),
                          ("		send_sound_command(", "		play_sound(")],
    "run_frame": [("when its switch is pressed, sends one queued sound command, then runs the palette jobs, reads the",
                   "when its switch is pressed, plays one queued sound, then runs the palette jobs, reads the")],
    "test_exit": [("Leaves the test mode: resets the sound, then starts the game again", "Leaves the test mode: the game starts again"),
                  ("	reset_sound();\n", "")],
}
GONE = ["reset_sound"]
