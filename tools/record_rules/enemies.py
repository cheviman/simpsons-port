# license:BSD-3-Clause
# copyright-holders:Sebastian Toyos
"""The rules of records.py for the enemies' and the system's files: (old C, new C, why[, times])"""

# The bob of the flyers: the upward half's table is typed as unsigned and the other's as signed, and what is added
# to the height is a byte of either
_BOB = ("if ((phase & 0xE0u) != 0u) heights = {who}_bob_up_ADDRESS; else heights = {who}_bob_down_ADDRESS; "
        "object->z_speed = (uint8_t)((uint8_t)((uint8_t)BOB_HEIGHT(heights + (phase & 0x1Fu)) + 0x40u) - object->z) << 8;",
        "uint8_t height = 0; if ((phase & 0xE0u) != 0u) height = {who}_bob_up[phase & 0x1Fu]; "
        "else height = (uint8_t){who}_bob_down[phase & 0x1Fu]; "
        "object->z_speed = (uint8_t)((uint8_t)(height + 0x40u) - object->z) << 8;",
        "a byte of one of the two tables")

# The waits are read a byte at a time through the table that follows them, from 4 bytes before it
_WAIT = "(uint8_t)(VELOCITY({who}_ADDRESS + $n - 0x4u)->x_speed >> 8)"

FUNCTIONS = {
    "cloud_devil_bob": [(_BOB[0].format(who="cloud_devil"), _BOB[1].format(who="cloud_devil"), _BOB[2])],
    "flying_saxophone_bob": [(_BOB[0].format(who="flying_saxophone"), _BOB[1].format(who="flying_saxophone"), _BOB[2])],
    "cloud_devil_choose_shot_wait": [
        (_WAIT.format(who="cloud_devil_slow_velocities"), "cloud_devil_shot_waits[$n]",
         "the four bytes before the velocities are the shot waits")],
    "flying_saxophone_choose_throw_wait": [
        (_WAIT.format(who="flying_saxophone_velocities"), "flying_saxophone_shot_waits[$n]",
         "the four bytes before the velocities are the shot waits")],
    "robot_hit_choose_action": [
        ("(uint8_t)(CHILD_OBJECT(robot_piece_children_ADDRESS + $n - 0x8u)->dx >> 8)", "robot_status_after_hit[$n]",
         "the eight bytes before the robot's pieces are robot_status_after_hit")],

    # the range the finder stops at, and that range's 4 actions and 4 chances, which are bytes of it
    "enemy_pick_action": [
        ("range = object->behaviour + 0x28u; enemy_find_attack_range(object, &range, &roll_word, &may_attack);",
         "uint16_t first_range = 0; first_range = object->behaviour + 0x28u; range = first_range; "
         "enemy_find_attack_range(object, &range, &roll_word, &may_attack);",
         "the finder moves on from the first range"),
        ("choice = 4u; range += 7u; for (;;) { action_chance = BEHAVIOUR_CHANCE(range + (int8_t)choice); "
         "remaining_roll = roll; roll = remaining_roll - action_chance; if (remaining_roll < action_chance) break; "
         "choice--; if (choice == 0u) { enemy_go_on_moving(object); return; } } range -= 4u; "
         "object->action = BEHAVIOUR_ACTION(range + (int8_t)choice);",
         "const uint8_t *range_bytes = NULL; "
         "range_bytes = DATA_LIST(uint8_t, object->behaviour + 0x28u) "
         "+ (range - first_range); "
         "choice = 4u; for (;;) { action_chance = range_bytes[7u + choice]; "
         "remaining_roll = roll; roll = remaining_roll - action_chance; if (remaining_roll < action_chance) break; "
         "choice--; if (choice == 0u) { enemy_go_on_moving(object); return; } } "
         "object->action = range_bytes[3u + choice];",
         "the range's actions are its bytes 4-7 and their chances its bytes 8-11")],

    # the objects the state keeps, by pointer
    "enemy_walk_to_target_side_step": [
        ("target_address = object->target;", "struct object *target = NULL; target = OBJECT(object->target);",
         "its target"),
        ("OBJECT(target_address)", "target", "its target", 3)],
    "enemy_line_up_in_x": [
        ("object_2 = object->target;", "", "read where it is used"),
        ("OBJECT(object_2)", "OBJECT(object->target)", "its target")],
    "enemy_back_off_step": [
        ("target = object->target;", "", "read where it is used"),
        ("OBJECT(target)", "OBJECT(object->target)", "its target")],
    "goon_grab_hold": [
        ("target_player = object->target;", "struct object *player = NULL; player = OBJECT(object->target);",
         "the player it holds"),
        ("OBJECT(target_player)", "player", "the player it holds", 3)],
    "rising_zombie_aim": [
        ("drift_target = object->rising_zombie.drift_target;", "", "read where it is used"),
        ("OBJECT(drift_target)", "OBJECT(object->rising_zombie.drift_target)", "the object it drifts to")],
    "object_take_flinching_hit": [
        ("hitter = object->hit_by;", "struct object *attacker = NULL; attacker = OBJECT(object->hit_by);",
         "the object that hit it"),
        ("OBJECT(hitter)", "attacker", "the object that hit it", 4)],
    "boss_shade_by_vitality": [
        ("PALETTE_JOB(shade_job_2)", "PALETTE_JOB(object->boss_shade.shade_job)", "the job the boss keeps"),
        ("PALETTE_JOB(palette_job)", "PALETTE_JOB(object->boss_shade.shade_job)", "the job the boss keeps")],

    # an object's 48 words cleared, counted down to 0 in the work RAM, then the next object
    "clear_child_objects": [
        ("if (object_place->flags != 1u) { ram.cleared_object_words_left = 0x30u; saved_sprites = SPRITE_ENTRY(object_place->sprites); "
         "do { WORD_VARIABLE(ADDRESS(object_place))->value = 0u; object_place = OBJECT(ADDRESS(object_place) + 2u); "
         "object_words_left_was = ram.cleared_object_words_left; "
         "ram.cleared_object_words_left = object_words_left_was - 1u; } while (object_words_left_was != 1u); "
         "AFTER(object_place, -1)->sprites = ADDRESS(saved_sprites); } else object_place = AFTER(object_place, 1);",
         "if (object_place->flags != 1u) { saved_sprites = SPRITE_ENTRY(object_place->sprites); fill_words(ADDRESS(object_place), 0u, 0x30u); "
         "ram.cleared_object_words_left = 0u; object_place->sprites = ADDRESS(saved_sprites); "
         "} object_place = AFTER(object_place, 1);",
         "all its 48 words, as take_free_object clears one")],

    # the queues and the table by their elements
    "boot": [
        ("queue_place = ADDRESS(&ram.job_queue); ram.job_queue_write = ADDRESS(&ram.job_queue); "
         "ram.job_queue_read = ADDRESS(&ram.job_queue); do { QUEUED_JOB(queue_place)->job = 0xFFFFu; "
         "queue_place += 2u; } while (queue_place != ADDRESS(&ram.high_scores));",
         "uint8_t entry = 0; ram.job_queue_write = ADDRESS(&ram.job_queue); "
         "ram.job_queue_read = ADDRESS(&ram.job_queue); "
         "for (entry = 0u; entry < 30u; entry++) ELEMENT(ram.job_queue, entry) = 0xFFFFu;",
         "every entry of the job queue empty"),
        ("queue_place = ADDRESS(&ram.sound_queue); ram.sound_queue_write = ADDRESS(&ram.sound_queue); "
         "ram.sound_queue_read = ADDRESS(&ram.sound_queue); do { QUEUED_SOUND(queue_place)->command = 0xFFFFu; "
         "queue_place += 2u; } while (queue_place != ADDRESS(&ram.job_queue_write));",
         "ram.sound_queue_write = ADDRESS(&ram.sound_queue); ram.sound_queue_read = ADDRESS(&ram.sound_queue); "
         "for (entry = 0u; entry < 30u; entry++) ELEMENT(ram.sound_queue, entry) = 0xFFFFu;",
         "every entry of the sound queue empty"),
        ("high_score_place = ADDRESS(&ram.high_scores); default_entries = default_high_scores_ADDRESS; "
         "table_bytes_left = 0x50u; do { BYTE_VARIABLE(high_score_place)->value = "
         "DEFAULT_HIGH_SCORE_BYTE(default_entries); high_score_place++; default_entries++; table_bytes_left--; } "
         "while (table_bytes_left != 0u);",
         "for (entry = 0u; entry < 80u; entry++) ELEMENT(ram.high_scores, entry) = "
         "DEFAULT_HIGH_SCORE_BYTE(default_high_scores_ADDRESS + entry);",
         "the default high score table")],

    # the settings' copy starts a byte before the first of them that has a name
    "eeprom_load_settings": [
        ("setting_place = BYTE_VARIABLE(0x59F0u);",
         "setting_place = BYTE_VARIABLE(ADDRESS(&ram.coin_setting) - 1u);", "the settings' copy"),
        ("setting_place = BYTE_VARIABLE(ADDRESS(setting_place) + 1u);", "setting_place = AFTER(setting_place, 1);",
         "the next setting")],
    "run_frame": [
        ("slot = ADDRESS($place); add_coin(COIN_SLOT(slot));", "add_coin(COIN_SLOT(ADDRESS($place)));",
         "the coin slot's record", 4),
        ("QUEUED_SOUND(queue_place)", "QUEUED_SOUND(ram.sound_queue_read)", "the queue's next entry")],
}
