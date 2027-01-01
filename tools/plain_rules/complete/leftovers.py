# license:BSD-3-Clause
# copyright-holders:Sebastian Toyos
"""
Name:        leftovers.py
Description: what the arcade's processor did with one byte of a number, as a sum of the whole of it
Version:     0.1.0
Created:     01-01-2027
Modified:    01-01-2027
Author:      Sebastian Toyos

Where the program changed the whole pixels of a speed and left what comes after them, the C says both (PART_OF_PIXEL). Where the other byte
is one that nobody reads, or is always 0, the number is given whole. And a few numbers that went round at a byte, where no data gets there.
"""
SPEED = "	object->z_speed = -PIXELS(%d) + PART_OF_PIXEL(object->z_speed);\n"


def fall(tabs, byte, pixels):
    return "\t" * (tabs - 1) + f"	HIGH_BYTE(object->z_speed) = {byte};\n", "\t" * (tabs - 1) + SPEED % pixels


def camera(axis):
    return [(f"PIXELS((uint8_t)check->place) - (PIXELS(game.camera_{axis}) + game.camera_{axis}_fraction)",
             f"PIXELS(check->place - game.camera_{axis}) - game.camera_{axis}_fraction")]


EDITS = {
    "cap_fall_and_land": [fall(2, "0xF8", 8)],
    "dreamland_boss_fall": [fall(2, "0xF0", 16)],
    "cemetery_umbrella_goon_float_down": [fall(2, "0xFC", 4)],
    "boulder_bounce": [fall(3, "0xFC", 4)],
    "boulder_fall_away": [fall(1, "0xFC", 4)],
    "player_bounce_away": [("HIGH_BYTE(player->x_speed) = 0xFC;", "player->x_speed = -PIXELS(4) + PART_OF_PIXEL(player->x_speed);")],
    "burns_debris_bounce": [
        ("HIGH_BYTE(debris->x_speed) = -(debris->x_speed >> 8);",
         "debris->x_speed = -PIXELS(debris->x_speed >> 8) + PART_OF_PIXEL(debris->x_speed);"),
        ("HIGH_BYTE(debris->z_speed) = -(debris->z_speed >> 8) >> 1;",
         "debris->z_speed = PIXELS(-(debris->z_speed >> 8) >> 1) + PART_OF_PIXEL(debris->z_speed);")],
    "bonus_results_animate": [
        ("			uint8_t z_speed = bonus_results_hop_speeds[hop];\n			HIGH_BYTE(box->z_speed) = z_speed;\n"
         "			HIGH_BYTE(box[1].z_speed) = z_speed;\n",
         "			uint8_t z_speed = bonus_results_hop_speeds[hop];\n			box->z_speed = PIXELS(z_speed) + PART_OF_PIXEL(box->z_speed);\n"
         "			box[1].z_speed = PIXELS(z_speed) + PART_OF_PIXEL(box[1].z_speed);\n")],
    "stage_8_boss_phase_2": [
        ("(boss->stage_8_boss.run_speed << 8) | (uint8_t)(row << 6) | game.floor_cell_column;",
         "PIXELS(boss->stage_8_boss.run_speed) + PART_OF_PIXEL(row * 64 + game.floor_cell_column);")],
    "food_jump_out_start": [("		LOW_BYTE(object->x_speed) = half_roll;\n",
                             "		object->x_speed += half_roll - PART_OF_PIXEL(object->x_speed);\n")],
    # (a result is the whole of its high byte, and nobody reads the other)
    "bonus_1_blow_until_done": [("HIGH_BYTE(game.objects[2 * bonus_character_of(balloon_count)].bonus_player.result) = size_over_minimum / 4;",
                                 "game.objects[2 * bonus_character_of(balloon_count)].bonus_player.result = size_over_minimum / 4 * 256;")],
    "bonus_2_end_pose": [("	HIGH_BYTE(player->bonus_2.level) = 0x5C;\n", "	player->bonus_2.level = 92 * 256;\n")],
    "goon_hat_floor_priority": [("HIGH_BYTE(object->floor_z) = FLOOR_HEIGHT(cell);",
                                 "object->floor_z = FLOOR_HEIGHT(cell) * 256 + (object->floor_z & 0xFF);")],
    "portraits_run": [("HIGH_BYTE(game.step_timer) = 64;", "game.step_timer = 64;")],
    "portraits_wait": [("/* The portraits' last 64 frames after a player has pressed, counted in the high byte of step_timer */",
                        "/* The portraits' last 64 frames after a player has pressed */"),
                       ("	game.step_timer -= 0x100;\n	if (game.step_timer >> 8 != 0)\n", "	if (--game.step_timer != 0)\n")],
    "bonus_2_wait": [
        ("/* Waits after bonus stage 2's game until the low byte of scene_timer is 64, then notes players_present:\n"
         "   64 frames, or as many as there are from what was left of the instructions' time when a button skipped\n"
         "   them. */",
         "/* Waits after bonus stage 2's game, then notes players_present: 64 frames, or, when a button skipped the instructions, as many as there are\n"
         "   from what was left of their time to the next 64 of each 256. */"),
        ("	if (++LOW_BYTE(game.scene_timer) == 64)\n", "	if ((++game.scene_timer & 0xFF) == 64)\n"),
        ("		game.scene_timer -= 64;\n", "		game.scene_timer = 0;\n")],
    # (the attract mode's first scene gives both their time before it waits)
    "end_game": [
        ("	/* (what a skipped bonus left of its time: the original has the attract's waits in those two bytes) */\n"
         "	game.page_wait = game.scene_timer >> 8;\n	game.step_wait = game.scene_timer;\n",
         "	game.page_wait = 0;\n	game.step_wait = 0;\n")],
    "take_service_credit": [("game.coin_slots[slot].own_credits = (game.coin_slots[slot].own_credits & 0xFF00) | (uint8_t)(game.coin_slots[slot].own_credits + 1);",
                             "game.coin_slots[slot].own_credits++;")],
    "set_named": [
        ("/* Writes a byte of what a script names:", "/* Gives a number to what a script names:"),
        ("		case FIELD_Y_LOW:\n			LOW_BYTE(object->y) = value;\n", "		case FIELD_Y:\n			object->y = value;\n"),
        ("		case FIELD_Y_SPEED_LOW:\n			LOW_BYTE(object->y_speed) = value;\n", "		case FIELD_Y_SPEED:\n			object->y_speed = value;\n"),
        ("		case FIELD_Z_HIGH:\n			HIGH_BYTE(object->z) = value;\n			break;\n", ""),
        ("		case FIELD_Z_LOW:\n			LOW_BYTE(object->z) = value;\n", "		case FIELD_Z:\n			object->z = value;\n")],
    "goon_walk_in_set_up": [("goon_walk_in_starts[(int8_t)(object->parameter * 4) / 4]", "goon_walk_in_starts[object->parameter & 0x7F]")],
    "goon_drop_set_up": [("goon_drop_xs[(int8_t)(object->parameter * 2) / 2]", "goon_drop_xs[object->parameter & 0x7F]")],
    "rising_zombie_setup": [("rising_zombie_appearances[(int8_t)(object->parameter * 4) / 4]", "rising_zombie_appearances[object->parameter & 0x7F]")],
    "wandering_zombie_setup": [("wandering_zombie_moves[(int8_t)(object->parameter * 4) / 4]", "wandering_zombie_moves[object->parameter & 0x7F]")],
    # (the files have the objects' own numbers)
    "player_take_team_offer": [("game.objects[move_record->first_object / 24]", "game.objects[move_record->first_object]"),
                               ("game.objects[move_record->second_object / 24]", "game.objects[move_record->second_object]")],
    "camera_stop_at_x": camera("x"),
    "camera_stop_at_x_left": camera("x"),
    "camera_stop_at_y": camera("y"),
    "camera_stop_at_y_up": camera("y"),
}
HEADERS = {"ram.h": [
    ("the player object that stays shown, as 24 times its place among the objects", "the player object that stays shown, by its number"),
    ("the player object that is hidden, as 24 times its place among the objects", "the player object that is hidden, by its number"),
    ("static inline uint8_t *player_lives_of(const struct player *player)\n{\n	return &LOW_BYTE(game.player_variables[player->number].lives);\n",
     "static inline uint16_t *player_lives_of(const struct player *player)\n{\n	return &game.player_variables[player->number].lives;\n"),
    ("#define PIXELS(n) ((n) * 256)\n",
     "#define PIXELS(n) ((n) * 256)\n/* ... and what such a number has after its whole pixels */\n#define PART_OF_PIXEL(n) ((n) & 0xFF)\n"),
    ("32 seconds; after a press\n\t                                                         its high byte counts 64 more */",
     "32 seconds; after a press,\n\t                                                         64 more */"),
]}
