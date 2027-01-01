# license:BSD-3-Clause
# copyright-holders:Sebastian Toyos
"""
Name:        plain_rules/by_name.py
Description: what only the game can tell decompiler/by_name.py: what each function that followed an address of the program's data
             follows instead
Version:     0.1.0
Created:     30-12-2026
Modified:    30-12-2026
Author:      Sebastian Toyos

The records themselves are tools/data_records.py's.
"""

# what the original takes for an object's place where a boss has nobody to go to: the x (0C) and the y (11) of the bytes that follow
# one of its tables. {the function: (the table, the bytes from its start, x, y)}: tools/check_loaded_data.py sees that they are the ROM's
NOBODY = {
    "krusty_balloon_knocked_up_stomp": ("krusty_balloon_knocked_up_actions", 0, 0x6702, 0x5A67),
    "krusty_balloon_volley_shrink": ("krusty_balloon_volley_actions", 0, 0x68F5, 0x556A),
    "stage_7_boss_charging": ("stage_7_boss_hit_boxes", 24, 0x8080, 0x0000),
    "stage_7_boss_start_charge": ("stage_7_boss_hit_boxes", 24, 0x8080, 0x0000),
}


def nobody(name, tabs):
    _, _, x, y = NOBODY[name]
    return f"nobody.x = 0x{x:04X};\n{tabs}nobody.y = {f'0x{y:04X}' if y else '0'};\n{tabs}"


# what the state keeps of where it is in the data: (the state's record or None, its field, what it leads to, the name its functions
# take, what they are of)
LINKS = [
    (None, "stage_record_entry", "camera_entry", "stage_record_entry", "The entry of the stage's camera list the camera is at"),
    (None, "spawn_next", "spawn", "spawn_next", "The scene's next spawn to put in"),
    (None, "cage_part_offsets", "cage_part_offset", "cage_part_offsets", "Where the next part of the bear's cage goes"),
    (None, "entry_player_record", "name_entry_player", "entry_player_record", "The record of the player whose name is being entered"),
    (None, "test_menu_lines", "u8", "test_menu_lines", "The test mode's menu: 3 bytes a line, its cursor's tile and its page"),
    ("demo_playback", "input", "demo_input", "demo_input", "A demo's input a player is at"),
    ("palette_job", "effect.step", "palette_effect_step", "effect_step", "The step a palette effect is at"),
    ("object", "hit_box", "hit_box", "own_hit_box", "The hit box of an object's setup"),
    ("object", "behaviour", "enemy_behaviour", "behaviour", "How an enemy moves and attacks"),
    ("object", "story_actor.script", "u8", "story_script", "Where a story's actor is in its script"),
    ("object", "scripted_object.script", "u8", "object_script", "Where a scripted object is in its script"),
    ("object", "dreamland_boss_chain_head.path", "path_step", "chain_head_path", "The step the chain's head is at in its path"),
    ("object", "bystander.animations", "bystander_animation_set", "bystander_animations", "A bystander's animations"),
    ("object", "krustyland_door.release", "door_release", "next_release", "What a Krustyland door lets out next"),
    ("object", "krustyland_door.released_object", "child_object", "released_object", "The object a Krustyland door lets out"),
    ("object", "enemy_waves.spawns", "timed_spawn", "wave_spawns", "The next enemy of the waves"),
    ("object", "random_pose_figure.poses", "u8", "figure_poses", "A figure's four poses"),
    ("object", "shaking_scenery.pattern", "u8", "food_pattern", "The food a piece of scenery lets out"),
    ("object", "bonus_results.text", "u8", "bonus_text", "The next letter of a result's text"),
]

# the numbers of ram.h that change: (what finds the line, what is there instead, None for nothing)
NUMBERS = [
    (r"^#define \w+_DATA 0x[0-9A-F]+u?    /\*.*\*/$", None),
    (r"^/\* the program's data by the bank they are in \(DATA_OF, LIST_OF\) \*/$", None),
    (r"^#define ENEMY_DATA\(enemy\).*$", None),
    (r"^/\* the data of an enemy's kind: its behaviour, its hit boxes \*/$", None),
    # (what a second sprite was left with, which nobody hands on any more: plain_rules/heads.py; one of them is the hit of a throw)
    (r"^/\* What a player's second sprite \(its effects'\) is left with[^*]*\*/\n(?:#define LOOK_LEFT_BY_\w+ 0x\w+\n)+",
     "/* The damage and the hit, a byte each, that a throw or a shot in the air leaves as its move's. Nobody reads them: it is the thing\n"
     "   thrown that hits */\n"
     "#define THROW_HIT_IN_AIR 0x7DE1\n"),
]

HELPERS = """
/* A child's record in a story's script: its bytes, in the script's order */
static inline void read_child_object(struct child_object *child_object, const uint8_t *script)
{
	child_object->dx = data_word(script);
	child_object->dy = data_word(script + 2);
	child_object->dz = script[4];
	child_object->list = script[5];
	child_object->state = script[6];
	child_object->type = script[7];
}

/* The cells of a strip from one of them on, in the first, the second or the third a row goes over ('turn', 0 to 2). Past a map's ends
   there is no strip: the original takes the colours of the text layer's tiles for one, two for the number of a block */
static inline const uint16_t *map_strip_cells(const struct map_strip *strip, int16_t first, uint8_t turn)
{
	uint16_t text_cell = strip->text_cell + first * 2;

	return strip->cells != NULL ? strip->cells + first : text_colour_words(text_cell, turn);
}

/* A cell of one of the floor's patterns. There are 152, at the end of the original's program but for 4 bytes: a number past them, which
   only a block of a strip past a map's end has, is of the colours of the text layer's tiles too */
static inline uint8_t floor_pattern_cell(const uint8_t *patterns, uint8_t pattern, uint8_t cell)
{
	uint16_t number = pattern * 16 + cell;

	return number < 152 * 16 + 4 ? patterns[number] : text_cell_colours(number - (152 * 16 + 4));
}
"""

# what no C has after this
GONE = [r"\bDATA_(?:OF|LIST|AT|BESIDE)\b", r"\bLIST_OF\b", r"\bdata_(?:place|at|record|list)\w*\(", r"\b\w+_ADDRESS\b", r"\bTABLE(?:8|16)\b",
        r"\bDATA(?:8|16)S?\b", r"\b(?:window_bank|map_bank|palette_request_saved_bank)\b", r"\b[A-Z_0-9]+_DATA\b",
        r"\b\w+_banks\[", r"\bQUICK_ATTACK_CHANCE\b", r"\bdata_bytes_\w+\("]

EVERYWHERE = [
    # (the bank the original chose to read its data by, which no read of the C asks for)
    (r"^\t+ram\.window_bank = (?:\w+_DATA|enemy_banks\[object_type\]);\n", "", None),
    (r"^\t+ram\.palette_request_saved_bank = ram\.window_bank;\n", "", 2),
    # (an enemy's behaviour)
    (r"\bobject->behaviour = data_place\((\w+)\);", r"set_behaviour(object, \1);", None),
    # (its own hit box again)
    (r"\btake_hit_box\(object, DATA_OF\((?:\w+|ENEMY_DATA\(object\)), struct hit_box, object->hit_box\)\);",
     "take_hit_box(object, own_hit_box_of(object));", 6),
    # (the stages' camera lists)
    (r"\bram\.stage_record_entry = stage_slots\[(\d)\]\.record;", r"set_stage_record_entry(stage_slots[\1].entries);", 9),
    (r"\bram\.stage_record_entry \+= 4;", "set_stage_record_entry(stage_record_entry() + 1);", 4),
    # (a row or a column of the map)
    (r"^(\t\t?)uint16_t map_cell;$", r"\1const uint16_t *map_cell;", 5),
    (r"\bram\.spawn_next \+= 8;", "set_spawn_next(spawn_next() + 1);", 2),
    (r"\bLIST_OF\(STORIES_DATA, uint8_t, object->story_actor\.script\)", "story_script_of(object)", 2),
    (r"\bobject->story_actor\.script = data_place\((script(?: \+ \d)?)\);", r"set_story_script(object, \1);", 9),
    (r"\bobject->scripted_object\.script = data_place\((script_cursor \+ \d)\);", r"set_object_script(object, \1);", 3),
    (r"^\t\tspawn_child_object\(object, LIST_OF\(ROBOTS_DATA, struct child_object, spark_record\)\);",
     "\t\tspawn_child_object(object, spark_record);", None),
    (r"\buint16_t spark_record = robot_(advance|near|far)_shock_sparks_by_frame\[object->frame\];\n\t\tif \(!\(spark_record & 0x8000\)\)\n"
     r"\t\t\tspawn_child_object\(object, LIST_OF\(ROBOTS_DATA, struct child_object, spark_record\)\);",
     r"const struct child_object *sparks = robot_\1_shock_sparks_by_frame[object->frame];" "\n\t\tif (sparks != NULL)\n"
     "\t\t\tspawn_child_object(object, sparks);", 3),
]

MAP_ROW = [("\tuint16_t map_cell;\n", "\tstruct map_row map_row;\n"), (", &map_cell, ", ", &map_row, "),
           ("_map_row(map_cell, ", "_map_row(&map_row, ")]
FIND_CELL = ("uint16_t *p_map_cell", "const uint16_t **p_map_cell")
FLOOR_PATTERN = [("const uint8_t *pattern_cell = data_bytes_from(block_tile_flags, ram.floor_pattern * 16, 16) + ram.floor_pattern_offset;",
                  "uint8_t pattern_cell = ram.floor_pattern_offset;"),
                 (" = *pattern_cell;", " = floor_pattern_cell(block_tile_flags, ram.floor_pattern, pattern_cell);")]

FUNCTIONS = {
    # ---- the attract's demos ----
    "demo_start": [
        ("const struct demo *demo = DEMO(demos[ram.demo_number]);", "const struct demo *demo = demos[ram.demo_number];"),
        ("\tconst uint16_t *first_inputs = DATA_LIST(uint16_t, demos[ram.demo_number] + 4);\n", ""),
        ("\t\tplayback->input = *first_inputs;\n\t\tfirst_inputs++;\n"
         "\t\tplayback->frames = DATA_OF(DEMO_DATA, struct demo_input, playback->input)->frames;\n"
         "\t\tplayback->controls = DATA_OF(DEMO_DATA, struct demo_input, playback->input)->controls;\n",
         "\t\tset_demo_input(playback, demo->inputs[ram.demo_player]);\n"
         "\t\tplayback->frames = demo_input_of(playback)->frames;\n"
         "\t\tplayback->controls = demo_input_of(playback)->controls;\n"),
    ],
    "demo_play": [
        ("ram.demo_player;\n\t\tplayback->controls = DATA_OF(DEMO_DATA, struct demo_input, playback->input)->controls;",
         "ram.demo_player;\n\t\tplayback->controls = demo_input_of(playback)->controls;"),
        ("\t\t\tplayback->input += 2;\n\t\t\tplayback->controls = DATA_OF(DEMO_DATA, struct demo_input, playback->input)->controls;",
         "\t\t\tset_demo_input(playback, demo_input_of(playback) + 1);\n\t\t\tplayback->controls = demo_input_of(playback)->controls;"),
        ("playback->frames = DATA_OF(DEMO_DATA, struct demo_input, playback->input)->frames;",
         "playback->frames = demo_input_of(playback)->frames;"),
    ],
    # ---- the bonuses' results ----
    "bonus_results_show_place": [("box->bonus_results.text = data_place(text);", "set_bonus_text(box, text);")],
    "bonus_results_type_text": [
        ("letter = *DATA_OF(BONUS_DATA, uint8_t, box->bonus_results.text);", "letter = *bonus_text_of(box);"),
        ("*DATA_OF(BONUS_DATA, uint16_t, box->bonus_results.text + 1)", "data_word(bonus_text_of(box) + 1)"),
        ("box->bonus_results.text += 3;", "set_bonus_text(box, bonus_text_of(box) + 3);"),
        ("box->bonus_results.text++;", "set_bonus_text(box, bonus_text_of(box) + 1);"),
    ],
    # ---- the bosses ----
    "bear_start": [("ram.cage_part_offsets = data_place(bear_part_offsets);", "set_cage_part_offsets(bear_part_offsets);")],
    "bear_put_parts": [
        ("DATA_OF(STAGE_BOSSES_DATA, struct cage_part_offset, ram.cage_part_offsets);", "cage_part_offsets();"),
        ("ram.cage_part_offsets += 3;", "set_cage_part_offsets(offset + 1);"),
    ],
    "burns_robot_take_hit": [
        ("*DATA_OF(STAGE_8_BOSSES_DATA, uint8_t, burns_robot_beaten_healths[robot->burns_robot.form_base + "
         "robot->burns_robot.form_extra] + ram.player_count - 1)",
         "burns_robot_beaten_healths[robot->burns_robot.form_base + robot->burns_robot.form_extra][ram.player_count - 1]"),
    ],
    "burns_robot_start_attack": [
        ("uint16_t chances = burns", "const uint8_t *chances = burns"),
        ("*DATA_OF(STAGE_8_BOSSES_DATA, uint8_t, chances + ram.player_count - 1)", "chances[ram.player_count - 1]"),
    ],
    "dreamland_boss_chain_head_setup": [
        ("object->dreamland_boss_chain_head.path = data_place(dreamland_boss_first_swing_path);",
         "set_chain_head_path(object, dreamland_boss_first_swing_path);"),
    ],
    "dreamland_boss_chain_head_follow_path": [
        ("LIST_OF(DREAMLAND_BOSS_DATA, struct path_step, object->dreamland_boss_chain_head.path);", "chain_head_path_of(object);"),
        ("\t\tuint8_t path_high, path_low;\n\n", ""),
        ("\t\t{\n\t\t\tpath_high = step[1].direction;\n\t\t\tpath_low = step[1].speed;\n\t\t}\n", "\t\t\tstep = step[1].path;\n"),
        ("\t\t\tpath_high = step[2].direction;\n\t\t\tpath_low = step[2].speed;\n", "\t\t\tstep = step[2].path;\n"),
        ("\t\tobject->dreamland_boss_chain_head.path = (path_high << 8) | path_low;\n"
         "\t\tstep = DATA_OF(DREAMLAND_BOSS_DATA, struct path_step, object->dreamland_boss_chain_head.path);\n",
         "\t\tset_chain_head_path(object, step);\n"),
        ("object->dreamland_boss_chain_head.path += 2;", "set_chain_head_path(object, step + 1);"),
    ],
    "dreamland_boss_chain_head_choose_lash": [
        ("object->dreamland_boss_chain_head.path = start->path;", "set_chain_head_path(object, start->path);"),
    ],
    "dreamland_boss_chain_head_retract": [
        ("object->dreamland_boss_chain_head.path = data_place(dreamland_boss_beaten_path);",
         "set_chain_head_path(object, dreamland_boss_beaten_path);"),
    ],
    # (with no player standing, the original goes by what its program has where it looks for one's place: its x and its y)
    "krusty_balloon_knocked_up_stomp": [
        ("\tkrusty_balloon_stomp(object, object_in_data(STAGES_DATA, krusty_balloon_knocked_up_actions));\n",
         "\tstruct object nobody;    /* where it goes with no player standing */\n\n\t"
         + nobody("krusty_balloon_knocked_up_stomp", "\t") + "krusty_balloon_stomp(object, &nobody);\n"),
    ],
    "krusty_balloon_volley_shrink": [
        ("\tuint8_t zoom = object->zoom_x - 1;\n",
         "\tstruct object nobody;    /* where it goes with no player standing */\n\tuint8_t zoom = object->zoom_x - 1;\n"),
        ("\tkrusty_balloon_stomp(object, object_in_data(STAGES_DATA, krusty_balloon_volley_actions));\n",
         "\t" + nobody("krusty_balloon_volley_shrink", "\t") + "krusty_balloon_stomp(object, &nobody);\n"),
    ],
    # ---- the enemies ----
    "enemy_pick_attack": [
        (", const struct attack_range *range, const struct attack_range *first_range)", ", const struct attack_range *range)"),
        ("\tconst uint8_t *range_bytes = LIST_OF(ENEMY_DATA(object), uint8_t, object->behaviour + 0x28) + "
         "(range - first_range) * 12;\n", ""),
        ("range_bytes[7 + choice]", "range->action_chances[choice - 1]"),
        ("range_bytes[3 + choice]", "range->actions[choice - 1]"),
    ],
    "enemy_pick_action": [
        ("\tconst struct attack_range *first_range = LIST_OF(ENEMY_DATA(object), struct attack_range, object->behaviour + 0x28);\n", ""),
        ("enemy_find_attack_range(object, first_range)", "enemy_find_attack_range(object, behaviour_of(object)->ranges)"),
        ("enemy_pick_attack(object, range, first_range);", "enemy_pick_attack(object, range);"),
    ],
    "enemy_pick_move": [
        ("LIST_OF(ENEMY_DATA(object), uint8_t, object->behaviour + object->parameter * 8);",
         "behaviour_of(object)->moves[object->parameter];"),
    ],
    "enemy_start_as_type": [
        ("uint16_t behaviour, int8_t type)", "const struct enemy_behaviour *behaviour, int8_t type)"),
        ("object->behaviour = behaviour;", "set_behaviour(object, behaviour);"),
    ],
    "enemy_become_goon": [("data_place(goon_behaviour)", "goon_behaviour")],
    "unused_become_fat_goon": [("data_place(fat_goon_behaviour)", "fat_goon_behaviour")],
    "zombie_setup": [("object->behaviour = choice->behaviour;", "set_behaviour(object, choice->behaviour);")],
    # ---- the name entry ----
    "name_entry_find_places": [
        ("DATA_OF(ENDING_DATA, struct name_entry_player, name_entry_player_records[ranked->player]);",
         "name_entry_player_records[ranked->player];"),
    ],
    "name_entry_draw_column": [
        ("DATA_OF(ENDING_DATA, struct name_entry_player, ram.entry_player_record);", "entry_player_record();"),
    ],
    "name_entry_set_up": [
        ("\t\tram.entry_player_record = name_entry_player_records[ram.entry_player];\n"
         "\t\tconst struct name_entry_player *player_record = DATA_OF(ENDING_DATA, struct name_entry_player, ram.entry_player_record);\n",
         "\t\tconst struct name_entry_player *player_record = name_entry_player_records[ram.entry_player];\n"
         "\t\tset_entry_player_record(player_record);\n"),
    ],
    "name_entry_save": [
        ("DATA_OF(ENDING_DATA, struct name_entry_player, name_entry_player_records[ram.new_high_score_player]);",
         "name_entry_player_records[ram.new_high_score_player];"),
    ],
    "name_entry_edit_initials": [
        ("(struct name_entry_slot *entry, uint16_t name_entry_player)",
         "(struct name_entry_slot *entry, const struct name_entry_player *player_record)"),
        ("\tconst struct name_entry_player *player_record = DATA_OF(ENDING_DATA, struct name_entry_player, name_entry_player);\n\n", ""),
        ("ram.entry_player_record = name_entry_player;", "set_entry_player_record(player_record);"),
        ("DATA_OF(ENDING_DATA, struct name_entry_player, ram.entry_player_record)->colour", "entry_player_record()->colour"),
    ],
    # ---- the objects ----
    "start_object_from_setup": [
        ("\tobject->hit_box = setup->box;\n\ttake_hit_box(object, DATA_BESIDE(setup, struct hit_box, object->hit_box));\n",
         "\tset_own_hit_box(object, setup->box);\n\ttake_hit_box(object, setup->box);\n"),
    ],
    "bystander_start": [
        ("object->bystander.animations = bystander->animations;", "set_bystander_animations(object, bystander->animations);"),
        ("DATA_OF(ITEMS_DATA, struct bystander_animation_set, object->bystander.animations)->waiting", "bystander->animations->waiting"),
    ],
    "bystander_wait_car": [
        ("\t{\n\t\tconst struct bystander_animation_set *animations = DATA_OF(ITEMS_DATA, struct bystander_animation_set, "
         "object->bystander.animations);\n\n\t\tobject->animation = animations->startled;\n",
         "\t{\n\t\tobject->animation = bystander_animations_of(object)->startled;\n"),
    ],
    "bystander_flee": [
        ("DATA_OF(ITEMS_DATA, struct bystander_animation_set, object->bystander.animations)->fleeing",
         "bystander_animations_of(object)->fleeing"),
    ],
    "car_doors_let_out_enemies": [
        ("\tconst uint8_t *record = door_spawn_lists[object->car_doors.spawn_list];\n\tfor (;;)\n\t{\n"
         "\t\tuint8_t fewest_players = *record;\n\n\t\trecord++;\n\t\tif (fewest_players == 0x7F)\n\t\t\tbreak;\n"
         "\t\tif (fewest_players < ram.stage_player_count)\n",
         "\tfor (const struct let_out *let_out = door_spawn_lists[object->car_doors.spawn_list]; let_out->players != 0x7F; let_out++)\n"
         "\t{\n\t\tif (let_out->players < ram.stage_player_count)\n"),
        ("DATA_AT(struct child_object, record)", "&let_out->child"),
        ("\t\trecord += 8;\n", ""),
    ],
    "door_let_out_list": [
        ("const uint8_t **lists)", "const struct let_out **lists)"),
        ("\tconst uint8_t *record = lists[object->door.spawn_list];\n\tuint8_t fewest_players = *record;\n\n\trecord++;\n"
         "\tif (fewest_players == 0x7F)\n",
         "\tconst struct let_out *let_out = lists[object->door.spawn_list];\n\n\tif (let_out->players == 0x7F)\n"),
        ("if (fewest_players < ram.stage_player_count)", "if (let_out->players < ram.stage_player_count)"),
        ("DATA_AT(struct child_object, record)", "&let_out->child"),
        ("\t\trecord += 8;\n\t\tfewest_players = *record;\n\t\trecord++;\n\t} while (fewest_players != 0x7F);",
         "\t\tlet_out++;\n\t} while (let_out->players != 0x7F);"),
    ],
    "police_car_door_open": [
        ("\tconst uint8_t *record = police_car_door_lists[object->parameter];\n\tfor (;;)\n\t{\n"
         "\t\tuint8_t player_threshold = *record;\n\n\t\trecord++;\n\t\tif (player_threshold == 0x7F)\n\t\t\tbreak;\n"
         "\t\tif (player_threshold < ram.stage_player_count)\n",
         "\tfor (const struct let_out *let_out = police_car_door_lists[object->parameter]; let_out->players != 0x7F; let_out++)\n"
         "\t{\n\t\tif (let_out->players < ram.stage_player_count)\n"),
        ("DATA_AT(struct child_object, record)", "&let_out->child"),
        ("\t\trecord += 8;\n", ""),
    ],
    "random_pose_figure_start": [
        ("object->random_pose_figure.poses = random_pose_figure->poses;", "set_figure_poses(object, random_pose_figure->poses);"),
    ],
    "random_pose_figure_pose": [
        ("\t{\n\t\tconst uint8_t *figure_poses = LIST_OF(ITEMS_DATA, uint8_t, object->random_pose_figure.poses);\n\n"
         "\t\tobject->animation = figure_poses[", "\t{\n\t\tobject->animation = figure_poses_of(object)["),
    ],
    "scripted_object": [
        ("object->scripted_object.script = scripted_object_scripts[object->parameter & 0x7F];",
         "set_object_script(object, scripted_object_scripts[object->parameter & 0x7F]);"),
    ],
    "scripted_object_run_script": [
        ("LIST_OF(STAGE_BOSSES_DATA, uint8_t, object->scripted_object.script);", "object_script_of(object);"),
    ],
    "shaking_scenery_start": [
        ("object->shaking_scenery.pattern = pattern_start->pattern;", "set_food_pattern(object, pattern_start->pattern);"),
    ],
    "shaking_scenery_drop_food": [
        ("LIST_OF(OBSTACLES_DATA, uint8_t, object->shaking_scenery.pattern);", "food_pattern_of(object);"),
    ],
    "start_stage_objects": [("ram.spawn_next = *spawn_list_places[ram.scene];", "set_spawn_next(*spawn_list_places[ram.scene]);")],
    "spawn_stage_objects": [("DATA_OF(SPAWNS_DATA, struct spawn, ram.spawn_next);", "spawn_next();")],
    "krustyland_door_start": [
        ("object->krustyland_door.release = krustyland_door->releases;", "set_next_release(object, krustyland_door->releases);"),
        ("object->krustyland_door.released_object = (DATA_OF(FAT_GOONS_DATA, struct door_release, object->krustyland_door.release - 2)"
         "->players << 8) | DATA_OF(FAT_GOONS_DATA, struct door_release, object->krustyland_door.release - 2)->wait;",
         "set_released_object(object, *krustyland_door->released_object);"),
    ],
    "krustyland_door_open": [
        ("DATA_OF(FAT_GOONS_DATA, struct door_release, object->krustyland_door.release)->players", "next_release_of(object)->players"),
        ("DATA_OF(FAT_GOONS_DATA, struct door_release, object->krustyland_door.release)->wait", "next_release_of(object)->wait"),
        ("object->krustyland_door.release += 2;", "set_next_release(object, next_release_of(object) + 1);"),
        ("DATA_OF(FAT_GOONS_DATA, struct child_object, object->krustyland_door.released_object)", "released_object_of(object)"),
    ],
    # ---- the players ----
    # ---- the stories ----
    "story_actor_start_script": [
        ("object->story_actor.script = story_scripts[script_number & 0x7F];", "set_story_script(object, story_scripts[script_number & 0x7F]);"),
    ],
    "story_actor_put_in": [
        ("\tconst struct child_object *child_record = DATA_AT(struct child_object, script);\n\tuint8_t put_kind = child_record->list;\n",
         "\tstruct child_object child_record;\n\n\tread_child_object(&child_record, script);\n\tuint8_t put_kind = child_record.list;\n"),
        ("spawn_child_object(actor, child_record);", "spawn_child_object(actor, &child_record);"),
        ("object != NULL && child_record->list != 2", "object != NULL && child_record.list != 2"),
        ("object->x = child_record->dx + actor->x;", "object->x = child_record.dx + actor->x;"),
        ("object->y = child_record->dy + actor->y;", "object->y = child_record.dy + actor->y;"),
        ("object->z = child_record->dz + actor->z;", "object->z = child_record.dz + actor->z;"),
        ("object->parameter = child_record->state;", "object->parameter = child_record.state;"),
        ("story_put_players_in(child_record);", "story_put_players_in(&child_record);"),
    ],
    "story_actor_put_in_child": [
        ("\tspawn_child_object(object, DATA_AT(struct child_object, script));\n",
         "\tstruct child_object child_record;\n\n\tread_child_object(&child_record, script);\n\tspawn_child_object(object, &child_record);\n"),
    ],
    "story_actor_start_absent_players": [
        ("\tuint16_t absent_place = story_scripts[", "\tconst uint8_t *absent_script = story_scripts["),
        ("player->story_actor.script = absent_place;", "set_story_script(player, absent_script);"),
    ],
    # ---- the stages ----
    "camera_update": [
        ("const struct camera_check *checks = LIST_OF(STAGES_DATA, struct camera_check, DATA_OF(STAGES_DATA, struct camera_entry, "
         "ram.stage_record_entry)->data);", "const struct camera_check *checks = stage_record_entry()->checks;"),
        ("\tchecks = LIST_OF(STAGES_DATA, struct camera_check, DATA_OF(STAGES_DATA, struct camera_entry, "
         "ram.stage_record_entry)->data);", "\tchecks = stage_record_entry()->checks;"),
        ("DATA_OF(STAGES_DATA, struct camera_scroll, DATA_OF(STAGES_DATA, struct camera_entry, ram.stage_record_entry)->data + 12);",
         "stage_record_entry()->scroll;"),
    ],
    "camera_next_entry_at_x": [
        ("DATA_OF(STAGES_DATA, struct camera_entry, ram.stage_record_entry)->x", "stage_record_entry()->x"),
    ],
    "camera_next_entry": [
        ("LIST_OF(STAGES_DATA, struct camera_entry, ram.stage_record_entry);", "stage_record_entry();"),
        ("DATA_OF(STAGES_DATA, struct camera_check, entry->data)->kind", "entry->checks->kind"),
    ],
    "enemy_waves_start": [
        ("object->enemy_waves.spawns = enemy_wave_spawn_lists[wave];", "set_wave_spawns(object, enemy_wave_spawn_lists[wave]);"),
    ],
    "enemy_waves_spawn": [
        ("LIST_OF(FAT_GOONS_DATA, struct timed_spawn, object->enemy_waves.spawns);", "wave_spawns_of(object);"),
        ("object->enemy_waves.spawns += 8;", "set_wave_spawns(object, spawn);"),
    ],
    # ---- the test mode ----
    "test_menu_open": [
        ("LIST_OF(TEST_MODE_DATA, uint16_t, test_mode_palettes_ADDRESS)[loaded * 17 + 1 + colour]",
         "test_mode_palettes[loaded].colours[colour]"),
    ],
    "test_menu_update": [
        ("struct word_variable *menu_lines = WORD_VARIABLE(ADDRESS(&ram.test_menu_lines));", "const uint8_t *menu_lines = test_menu_lines();"),
        ("DATA_OF(TEST_MODE_DATA, struct test_menu_line, menu_lines->value + old_cursor)->cursor", "data_word(menu_lines + old_cursor)"),
        ("\tconst struct test_menu_line *line_record = DATA_OF(TEST_MODE_DATA, struct test_menu_line, menu_lines->value + "
         "test_menu_cursor_variable()->value);\n",
         "\tuint16_t cursor_cell = data_word(menu_lines + test_menu_cursor_variable()->value);\n"),
        ("cell_column(line_record->cursor)", "cell_column(cursor_cell)"),
        ("cell_row(line_record->cursor)", "cell_row(cursor_cell)"),
        ("LIST_OF(TEST_MODE_DATA, uint8_t, menu_lines->value)[", "menu_lines["),
    ],
    "test_mark_line": [
        ("DATA_OF(TEST_MODE_DATA, struct test_menu_line, ram.test_menu_lines + line_offset)->cursor",
         "data_word(test_menu_lines() + line_offset)"),
    ],
    "test_open_page": [
        ("\tuint16_t menu = test_mode_texts[text_number];\n\tconst uint8_t *text_start = LIST_OF(TEST_MODE_DATA, uint8_t, menu);\n"
         "\tuint8_t column = 0;\n\tuint8_t row = 0;\n\tconst uint8_t *text = test_print(0, &column, &row, text_start);\n\n"
         "\tmenu += text - text_start;\n"
         "\tram.test_menu_length = *text;\n\tram.test_menu_cursor_variable = data_word(text + 1);\n",
         "\tuint8_t column = 0;\n\tuint8_t row = 0;\n\tconst uint8_t *menu = test_print(0, &column, &row, test_mode_texts[text_number]);\n\n"
         "\tram.test_menu_length = *menu;\n\tram.test_menu_cursor_variable = data_word(menu + 1);\n"),
        ("ram.test_menu_lines = menu + 3;", "set_test_menu_lines(menu + 3);"),
    ],
    # ---- the maps ----
    "draw_tile_picture": [
        ("DATA_OF(picture_place->bank, struct tile_picture, picture_place->picture);", "picture_place->picture;"),
        ("LIST_OF(picture_place->bank, uint8_t, picture_place->picture + 3);", "picture_place->cells;"),
    ],
    "find_map_strips": [
        (", its bank switched in and kept. */", ". */"),
        ("static const uint16_t *find_map_strips(", "static const struct map_strip *find_map_strips("),
        ("const uint16_t *area_lists = DATA_LIST(uint16_t, map->maps);", "const struct map_area **area_lists = map->maps;"),
        ("area_lists = DATA_LIST(uint16_t, map->maps_high);", "area_lists = map->maps_high;"),
        ("\tconst struct scene_area *area = &DATA_LIST(struct scene_area, area_lists[scene_number])[ram.map_area];\n"
         "\tram.map_bank = area->bank;\n\treturn LIST_OF(area->bank, uint16_t, area->address);\n",
         "\treturn area_lists[scene_number][ram.map_area].strips;\n"),
    ],
    "find_layer_column": [
        ("\n   that x and the scroll y (the area's bank switched in and kept), and the tile's column in the block. */",
         "\n   that x and the scroll y, and the tile's column in the block. */"),
        FIND_CELL,
        ("const uint16_t *map_strips = ", "const struct map_strip *map_strips = "),
        ("\tuint16_t map_cell = map_strips[strip_index / 2];\n", ""),
        ("\tram.map_column_cell = map_cell + strip_column;\n", ""),
        ("uint16_t cell_offset = ", "int16_t cell_offset = "),
        ("map_cell += cell_offset;", "const uint16_t *map_cell = map_strip_cells(&map_strips[strip_index / 2], cell_offset / 2, 0);"),
    ],
    "find_layer_row": [
        ("\n   y and the scroll x (the area's bank switched in and kept), the step to the next strip, and the tile's\n   row in the block. */",
         "\n   y and the scroll x, in each of the strips it goes over, and the tile's row in the block. */"),
        ("uint16_t *p_map_cell", "struct map_row *map_row"),
        ("const uint16_t *map_strips = ", "const struct map_strip *map_strips = "),
        ("\tram.map_strip_step = map_strips[strip_index / 2];\n\tint8_t next_index = strip_index + 2;\n"
         "\tram.map_strip_step = map_strips[next_index / 2] - ram.map_strip_step - 16;\n\t*p_map_cell = map_strips[strip_index / 2];\n",
         "\tconst struct map_strip *strip = &map_strips[strip_index / 2];\n"),
        ("\tuint16_t cell_offset = ((view_y >> 1) & ~0xF) + ram.map_place_offset;\n\t*p_map_cell += cell_offset;\n",
         "\tint16_t row_in_strip = (view_y >> 1) & ~0xF;\n"
         "\tmap_row->cells[0] = map_strip_cells(strip, (row_in_strip + ram.map_place_offset) / 2, 0);\n"
         "\tmap_row->cells[1] = map_strip_cells(strip + 1, row_in_strip / 2, 1);\n"
         "\tmap_row->cells[2] = map_strip_cells(strip + 2, row_in_strip / 2, 2);\n"),
    ],
    "draw_floor_map_row": MAP_ROW,
    "draw_layer_a_row": MAP_ROW,
    "draw_layer_b_row": MAP_ROW,
    "copy_block_floor_column": FLOOR_PATTERN,
    "copy_block_floor_row": FLOOR_PATTERN,
    "draw_map_column": [
        ("uint16_t map_cell)", "const uint16_t *map_cell)"),
        ("ram.column_map_cell = map_cell;\n\t\tconst uint8_t *block = find_map_block(*DATA_OF(ram.map_bank, uint16_t, ram.column_map_cell) & 0x3FF);",
         "const uint8_t *block = find_map_block(*map_cell & 0x3FF);"),
        ("map_cell = ram.column_map_cell + 0x10;", "map_cell += 8;"),
    ],
    "fill_floor_map_column": [
        ("uint16_t map_cell)", "const uint16_t *map_cell)"),
        ("ram.column_map_cell = map_cell;\n\t\tconst uint8_t *block = find_map_block(*DATA_OF(ram.map_bank, uint16_t, ram.column_map_cell));",
         "const uint8_t *block = find_map_block(*map_cell);"),
        ("map_cell = ram.column_map_cell + 0x10;", "map_cell += 8;"),
    ],
    "draw_map_row": [
        ("(uint16_t map_cell, ", "(const struct map_row *map_row, "),
        ("*DATA_OF(ram.map_bank, uint16_t, map_cell);\n\n\t\tmap_cell += 2;", "*map_cell;\n\n\t\tmap_cell++;"),
        ("\tram.block_tile_row = block_row;\n", "\tconst uint16_t *map_cell = map_row->cells[0];\n\tuint8_t strip = 0;\n\n\tram.block_tile_row = block_row;\n"),
        ("\t\t\tmap_cell += ram.map_strip_step;\n", "\t\t{\n\t\t\tstrip++;\n\t\t\tmap_cell = map_row->cells[strip];\n\t\t}\n"),
    ],
    "fill_floor_map_row": [
        ("(uint16_t map_cell, ", "(const struct map_row *map_row, "),
        ("*DATA_OF(ram.map_bank, uint16_t, map_cell);\n\n\t\tmap_cell += 2;", "*map_cell;\n\n\t\tmap_cell++;"),
        ("\tram.block_tile_row = block_row;\n", "\tconst uint16_t *map_cell = map_row->cells[0];\n\tuint8_t strip = 0;\n\n\tram.block_tile_row = block_row;\n"),
        ("\t\t\tmap_cell += ram.map_strip_step;\n", "\t\t{\n\t\t\tstrip++;\n\t\t\tmap_cell = map_row->cells[strip];\n\t\t}\n"),
    ],
    "find_map_block": [("\n   (its bank switched in). */", ". */")],
    "find_area_block": [
        (", its bank switched in. */", ". */"),
        ("const struct scene_area **scene_lists", "const struct block_area **scene_lists"),
        ("\tconst struct scene_area *area = &scene_lists[scene_number][ram.map_area];\n", ""),
        ("\tuint16_t number_by = block_number * 16;\n"
         "\treturn data_bytes_of(area->bank, area->address + (number_by + ram.map_block), 18);",
         "\tuint16_t block_place = block_number * 18;\n"
         "\treturn &scene_lists[scene_number][ram.map_area].blocks[block_place];"),
    ],
    "find_layer_a_block": [
        (", its bank switched in. */", ". */"),
        ("const struct scene_area **scene_lists", "const struct block_area **scene_lists"),
    ],
    "find_layer_b_block": [
        (", its bank switched in. */", ". */"),
        ("const struct scene_area **scene_lists", "const struct block_area **scene_lists"),
    ],
    # ---- the palettes ----
    "start_palette_effect": [
        ("\tuint16_t effect_at = palette_effects[ram.palette_request_word];\n\tconst struct palette_effect *effect = "
         "DATA_OF(PALETTE_EFFECTS_DATA, struct palette_effect, effect_at);\n",
         "\tconst struct palette_effect *effect = palette_effects[ram.palette_request_word];\n"),
        ("palette_job->effect.step = effect_at + 4;", "set_effect_step(palette_job, effect->steps);"),
    ],
    "palette_job_load_sets": [("LIST_OF(PALETTES_DATA, uint16_t, palette_load->source)", "palette_load->colours")],
    "palette_effect_step": [("uint16_t step)", "const struct palette_effect_step *step)")],
    "palette_job_effect": [
        ("uint16_t step = palette_job->effect.step;", "const struct palette_effect_step *step = effect_step_of(palette_job);"),
        ("DATA_OF(PALETTE_EFFECTS_DATA, struct palette_effect_step, palette_job->effect.step)->address", "step->address"),
        ("palette_effect_step(palette_job, palette_job->effect.step);", "palette_effect_step(palette_job, effect_step_of(palette_job));"),
    ],
    "palette_effect_forward": [
        ("(uint16_t step, ", "(const struct palette_effect_step *step, "),
        ("palette_job->effect.step = step;", "set_effect_step(palette_job, step);"),
        ("DATA_OF(PALETTE_EFFECTS_DATA, struct palette_effect_step, palette_job->effect.step)->address", "effect_step_of(palette_job)->address"),
        ("DATA_OF(PALETTE_EFFECTS_DATA, struct palette_effect_step, palette_job->effect.step)->colour", "effect_step_of(palette_job)->colour"),
        ("palette_job->effect.step += 4;", "set_effect_step(palette_job, effect_step_of(palette_job) + 1);"),
    ],
    "palette_effect_backward": [
        ("(uint16_t step, ", "(const struct palette_effect_step *step, "),
        ("palette_job->effect.step = step;", "set_effect_step(palette_job, step);"),
        ("uint16_t colour_number = DATA_OF(PALETTE_EFFECTS_DATA, struct palette_effect_step, palette_job->effect.step)->address",
         "uint16_t colour_number = effect_step_of(palette_job)->address"),
        ("DATA_OF(PALETTE_EFFECTS_DATA, struct palette_effect_step, palette_job->effect.step)->colour", "effect_step_of(palette_job)->colour"),
        ("\n\n\t\tpalette_job->effect.step += 4;", "\n\n\t\tset_effect_step(palette_job, effect_step_of(palette_job) + 1);"),
        ("\n\t\tpalette_job->effect.step -= 8;", "\n\t\tset_effect_step(palette_job, effect_step_of(palette_job) - 2);"),
        ("\n\tpalette_job->effect.step -= 8;", "\n\tset_effect_step(palette_job, effect_step_of(palette_job) - 2);"),
        ("int16_t address = DATA_OF(PALETTE_EFFECTS_DATA, struct palette_effect_step, palette_job->effect.step)->address",
         "int16_t address = effect_step_of(palette_job)->address"),
        ("\n\t\tpalette_job->effect.step += 4;\n\t}", "\n\t\tset_effect_step(palette_job, effect_step_of(palette_job) + 1);\n\t}"),
    ],
    "palette_effect_command": [("uint16_t step)", "const struct palette_effect_step *step)")],
    "palette_effect_reverse": [
        ("uint16_t step)", "const struct palette_effect_step *step)"),
        ("palette_job->effect.step = step - 4;", "set_effect_step(palette_job, step - 1);"),
    ],
    "palette_effect_repeat": [
        ("uint16_t step)", "const struct palette_effect_step *step)"),
        ("\tconst struct palette_effect_repeat_step *repeat_step = DATA_OF(PALETTE_EFFECTS_DATA, struct palette_effect_repeat_step, step);\n", ""),
        ("repeat_step->repeats", "step->repeats"),
        ("if (repeat_count == 0xFF)\n\t\tpalette_job->effect.step = repeat_step->target + 4;",
         "if (repeat_count == 0xFF)\n\t\tset_effect_step(palette_job, step->again + 1);"),
        ("palette_job->effect.step = step + 4;", "set_effect_step(palette_job, step + 1);"),
        ("repeats++;\n\t\tpalette_job->effect.step = repeat_step->target + 4;", "repeats++;\n\t\tset_effect_step(palette_job, step->again + 1);"),
    ],
    # ---- the sprites ----
    "draw_object": [
        ("\tuint8_t animation_data, index;\n\tif (kind & 0x80)\n\t{\n\t\tanimation_data = animation_sets_high[kind & 0x7F].bank;\n"
         "\t\tindex = animation_sets_high[kind & 0x7F].index;\n\t}\n\telse\n\t{\n\t\tanimation_data = animation_sets[kind].bank;\n"
         "\t\tindex = animation_sets[kind].index;\n\t}\n",
         "\tconst struct animation_set *set = kind & 0x80 ? &animation_sets_high[kind & 0x7F] : &animation_sets[kind];\n"),
        ("const uint16_t *animations = LIST_OF(animation_data, uint16_t, *DATA_OF(animation_data, uint16_t, BANK_WINDOW + index));",
         "const struct animation_frame **animations = *set->animations;"),
        ("\tuint16_t frame_at = animations[animation] + object->frame * 4;\n\tconst struct animation_frame *frame_record = "
         "DATA_OF(animation_data, struct animation_frame, frame_at);\n",
         "\tconst struct animation_frame *frame_record = animations[animation] + object->frame;\n"),
        ("\t\tconst struct animation_end *end = DATA_OF(animation_data, struct animation_end, frame_at);\n", ""),
        ("object->frame = end->argument;", "object->frame = frame_record->time;"),
        ("object->animation = end->argument;", "object->animation = frame_record->time;"),
        ("frame_record = DATA_OF(animation_data, struct animation_frame, end->address);", "frame_record = frame_record->next;"),
        ("LIST_OF(animation_data, struct listed_sprite, frame_record->list)", "frame_record->list"),
    ],
    "stage_7_boss_charging": [
        ("\tuint8_t box_number = 0;\n",
         "\tuint8_t box_number = 0;\n\tstruct object nobody;    /* where it goes while its frame is marked */\n"),
        ("aimed_at = object_in_data(ENDING_DATA, &stage_7_boss_hit_boxes[2] + 1);",
         nobody("stage_7_boss_charging", "\t\t") + "aimed_at = &nobody;"),
    ],
    "stage_7_boss_start_charge": [
        ("\tobject->x_speed = 0;\n\tobject->y_speed = 0;\n\tobject->stage_7_boss.walk_time = 0;\n",
         "\tstruct object nobody;    /* where it goes with no player standing */\n\n\tobject->x_speed = 0;\n\tobject->y_speed = 0;\n"
         "\tobject->stage_7_boss.walk_time = 0;\n"),
        ("struct object *other = object_in_data(ENDING_DATA, &stage_7_boss_hit_boxes[2] + 1);",
         nobody("stage_7_boss_start_charge", "\t") + "struct object *other = &nobody;"),
    ],
}
