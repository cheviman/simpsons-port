# license:BSD-3-Clause
# copyright-holders:Sebastian Toyos
"""The stories' scripts and the scripted object's: their interpreters read them through a pointer, the operands as bytes,
and the state keeps the place the runtime gives back for it. A part of records.py's rules (tools/game_profile.py)."""

# (the operands of the story actor's operations, and the blanks of an absent player, are read as the bytes they are: they
# stand at any place in their lists, a word's two bytes wherever they fall)
BYTES = tuple(f"story_{name}_operands" for name in (
    "kind", "animation", "place", "speed", "acceleration", "acceleration_xy", "variable", "face", "target", "wait",
    "hit_box", "line_up", "sound_if_player", "sound", "attributes", "players_animation", "height", "camera",
    "set_variable", "x", "place_players", "floor", "wait_or_presses")) + ("story_operation", "player_blank")

# (every command ends by reading the next one's byte: the rules keep it in 'command', and the script stands after it)
_CASE = "SCRIPT_COMMAND({0}) & 0x7Fu"
_NEXT = "command & 0x7Fu"
_READ = "command = SCRIPT_COMMAND(script); script++;"
_COMMAND = "uint8_t command = 0; "


def _command(old, new, place="script_cursor", more=()):
    """A command's statements 'old' up to the next command's byte, written as 'new', and the switch on that byte"""
    return [(old, _COMMAND + new, ""), *more, (_CASE.format(place), _NEXT, "")]


def _byte_command(target):
    """A command that puts its one operand somewhere and goes on"""
    return _command(f"script_cursor = script + 1u; {target} = SCRIPT_COMMAND(script); script = script_cursor + 1u;",
                    f"{target} = SCRIPT_COMMAND(script); command = SCRIPT_COMMAND(script + 1u); script += 2u;")


def _wait(field, operand, size):
    """A command that waits: the state keeps where the script goes on"""
    return [(f"script = script_cursor + {size}u; object->scripted_object.{field} = {operand}(script_cursor); "
             "object->scripted_object.script = script;",
             f"object->scripted_object.{field} = {operand}(script_cursor); "
             f"object->scripted_object.script = script_cursor + {size}u;", "")]


def _no_operand():
    return _command("command_place = script; script = command_place + 1u;", _READ, "command_place")


def _three_words(x, y, z, added=""):
    return _command(f"{x} = SCRIPT_COMMAND_16(script); $y_place = script + 2u; {y} = SCRIPT_COMMAND_16($y_place){added}; "
                    f"$z_place = $y_place + 2u; script_cursor = $z_place + 2u; {z} = SCRIPT_COMMAND_16($z_place); "
                    "script = script_cursor + 1u;",
                    f"{x} = SCRIPT_COMMAND_16(script); {y} = SCRIPT_COMMAND_16(script + 2u){added}; "
                    f"{z} = SCRIPT_COMMAND_16(script + 4u); command = SCRIPT_COMMAND(script + 6u); script += 7u;")


# the players' objects by their number, two to a player (each with its partner)
_CLEARED = [(f"story_clear_player(0x{place:X}u)", f"story_clear_player(ADDRESS(OBJECT_NUMBER({number})) + 0x28u)", "")
            for place, number in ((0x4A68, 0), (0x4B28, 2), (0x4BE8, 4), (0x4CA8, 6))]

# a variable the script names by its place holds an object, whose x the actor looks at: a number, no object
_OTHER_X = "OBJECT(OBJECT_VARIABLE({0}(script)->variable)->object)->x"

FUNCTIONS = {
    # ---- the scripted object ----
    "scripted_object_run_script": _command("command_place = object->scripted_object.script; script = command_place + 1u;",
                                           "script = object->scripted_object.script; " + _READ, "command_place"),
    "scripted_object_set_attributes": _byte_command("object->attributes"),
    "scripted_object_wait": _wait("wait", "SCRIPT_OPERAND", 1),
    "scripted_object_set_kind": _command(
        "script_cursor = script + 2u; kind_with_animation = SCRIPT_COMMAND_16(script); "
        "object->kind = (uint8_t)(kind_with_animation >> 8); object->animation = (uint8_t)kind_with_animation; "
        "script = script_cursor + 1u;",
        "object->kind = SCRIPT_COMMAND(script); object->animation = SCRIPT_COMMAND(script + 1u); "
        "command = SCRIPT_COMMAND(script + 2u); script += 3u;"),
    "scripted_object_set_animation": _byte_command("object->animation"),
    "scripted_object_set_place": _three_words("object->x", "object->y", "object->z", " + ram.camera_y"),
    "scripted_object_set_speeds": _three_words("object->x_speed", "object->y_speed", "object->z_speed"),
    "scripted_object_set_accelerations": _three_words("object->scripted_object.acceleration_x",
                                                      "object->scripted_object.acceleration_y",
                                                      "object->scripted_object.acceleration_z"),
    "scripted_object_toggle_airborne": _no_operand(),
    "scripted_object_set_shadow": _byte_command("object->shadow_player"),
    "scripted_object_wait_landing": _wait("landing_floor", "SCRIPT_OPERAND", 1),
    "scripted_object_play_sound": _command(
        "script_cursor = script + 2u; sound_word = SCRIPT_COMMAND_16(script);",
        "sound_word = SCRIPT_COMMAND_16(script); script += 2u;",
        more=[("script = script_cursor + 1u;", _READ, "")]),
    "scripted_object_set_zoom": _command(
        "script_cursor = script + 1u; zoom = SCRIPT_COMMAND(script);",
        "zoom = SCRIPT_COMMAND(script); script++;",
        more=[("script = script_cursor + 1u;", _READ, "")]),
    "scripted_object_set_zoom_step": _byte_command("object->scripted_object.zoom_step"),
    "scripted_object_stop": _no_operand(),
    "scripted_object_wait_x": _wait("wait_x", "SCRIPT_OPERAND_16", 2),

    # ---- the story actor ----
    "story_actor_run": [
        ("controls_offset = 4u * object->kind; controls_at = controls_offset + (ADDRESS(&ram.player_controls) + 0x2u); "
         "operations = OBJECT(controls_at);", "", ""),
        ("PLAYER_INPUT(ADDRESS(operations))->now", "ELEMENT(ram.player_controls, 4u * object->kind + 2u)", ""),
        # every wait that is over goes on to the script's next operation
        ("script = object->story_actor.script; story_actor_next_operation(script, object);",
         "story_actor_next_operation(object->story_actor.script, object);", "", 9),
        *_CLEARED],
    # the children it keeps are its fields child_actor_1 to 11, one after another
    "story_actor_finish_frame": [
        ("STORY_CHILD_SLOT(ADDRESS(object) + 0x43u)", "STORY_CHILD_SLOT(ADDRESS(&object->story_actor.child_actor_1))", "")],
    "story_actor_remove_children": [
        ("STORY_CHILD_SLOT(parent + 0x43u)", "STORY_CHILD_SLOT(ADDRESS(&parent_2->story_actor.child_actor_1))", "")],
    # operation 06's record is a child object's, at the script's place
    "story_actor_put_in": [
        ("put_kind = CHILD_OBJECT(script)->list;",
         "const struct child_object *child_record = NULL; child_record = CHILD_OBJECT(data_place(script)); "
         "put_kind = child_record->list;", ""),
        ("vector_spawn_child(actor, &object, &slot_found, script)",
         "vector_spawn_child(actor, &object, &slot_found, child_record)", ""),
        ("CHILD_OBJECT(script - 0x8u)->list", "child_record->list", ""),
        ("actor = OBJECT(ADDRESS(actor) + 0x43u);",
         "struct story_child_slot *child_slot = NULL; "
         "child_slot = STORY_CHILD_SLOT(ADDRESS(&actor->story_actor.child_actor_1));", ""),
        ("STORY_CHILD_SLOT(ADDRESS(actor))->child", "child_slot->child", "", 2),
        ("actor = OBJECT(ADDRESS(actor) + 2u);", "child_slot = AFTER(child_slot, 1);", ""),
        ("saved_actor_or_script = actor;", "", ""),
        ("actor = saved_actor_or_script;", "", ""),
        ("offset_dx = CHILD_OBJECT(script)->dx; child_x = offset_dx + actor->x; object->x = child_x; "
         "dy_at = script + 2u; offset_dy = CHILD_OBJECT(dy_at - 0x2u)->dy; child_y = offset_dy + actor->y; "
         "object->y = child_y; dz_at = dy_at + 2u; child_z = CHILD_OBJECT(dz_at - 0x4u)->dz + actor->z; "
         "object->z = child_z; state_at = dz_at + 2u; script = state_at + 2u; "
         "object->parameter = CHILD_OBJECT(state_at - 0x6u)->state;",
         "object->x = child_record->dx + actor->x; object->y = child_record->dy + actor->y; "
         "object->z = child_record->dz + actor->z; object->parameter = child_record->state; script += 8u;", ""),
        ("CHILD_OBJECT(script)->state", "child_record->state", ""),
        ("CHILD_OBJECT(script)->type", "child_record->type", "")],
    "story_actor_put_in_child": [
        ("vector_spawn_child(object, &operations, &slot_found, script)",
         "vector_spawn_child(object, &operations, &slot_found, data_place(script))", "")],
    "story_actor_walk_to_object_in": [
        ("target_address = OBJECT(STORY_VARIABLE_OPERANDS(script)->variable); script += 2u; "
         "object_2 = OBJECT(OBJECT_VARIABLE(ADDRESS(target_address))->object);",
         "object_2 = OBJECT(OBJECT_VARIABLE(STORY_VARIABLE_OPERANDS(script)->variable)->object); script += 2u;", "")],
    "story_actor_set_target": [
        ("margin_and_speed = ((STORY_TARGET_OPERANDS(script)->x_offset << 8) | STORY_TARGET_OPERANDS(script)->walk_speed); "
         "script += 2u; object->story_actor.target_x_offset = (uint8_t)(margin_and_speed >> 8); "
         "object->story_actor.walk_speed = (uint8_t)margin_and_speed;",
         "object->story_actor.target_x_offset = STORY_TARGET_OPERANDS(script)->x_offset; "
         "object->story_actor.walk_speed = STORY_TARGET_OPERANDS(script)->walk_speed; script += 2u;", "")],
    "story_actor_set_hit_box": [
        ("width_and_depth = ((STORY_HIT_BOX_OPERANDS(script)->width << 8) | STORY_HIT_BOX_OPERANDS(script)->depth); "
         "object->box_width = (uint8_t)(width_and_depth >> 8); object->box_depth = (uint8_t)width_and_depth; "
         "height_at = script + 2u; script = height_at + 1u; "
         "object->box_height = STORY_HIT_BOX_OPERANDS(height_at - 0x2u)->height;",
         "object->box_width = STORY_HIT_BOX_OPERANDS(script)->width; "
         "object->box_depth = STORY_HIT_BOX_OPERANDS(script)->depth; "
         "object->box_height = STORY_HIT_BOX_OPERANDS(script)->height; script += 3u;", "")],
    "story_actor_wait_or_presses": [
        ("wait_and_step = ((STORY_WAIT_OR_PRESSES_OPERANDS(script)->frames << 8) | "
         "STORY_WAIT_OR_PRESSES_OPERANDS(script)->step); object->damage = (uint8_t)(wait_and_step >> 8); "
         "object->attack = (uint8_t)wait_and_step;",
         "object->damage = STORY_WAIT_OR_PRESSES_OPERANDS(script)->frames; "
         "object->attack = STORY_WAIT_OR_PRESSES_OPERANDS(script)->step;", "")],
    "story_actor_play_sound_if_player": [
        ("sound = OBJECT(STORY_SOUND_IF_PLAYER_OPERANDS(script)->sound); player_at = script + 2u; "
         "script = player_at + 1u; player_offset = 0xC0u * STORY_SOUND_IF_PLAYER_OPERANDS(player_at - 0x2u)->player; "
         "player_object = OBJECT(player_offset + ADDRESS(OBJECT_NUMBER(0)));",
         "uint16_t sound_command = 0; sound_command = STORY_SOUND_IF_PLAYER_OPERANDS(script)->sound; "
         "player_object = AFTER(OBJECT_NUMBER(0), 2u * STORY_SOUND_IF_PLAYER_OPERANDS(script)->player); script += 3u;", ""),
        ("command = sound; vector_queue_sound(ADDRESS(command));", "vector_queue_sound(sound_command);", "")],
    "story_random_player": [
        ("player_offset = (ram.random_number & 3u) * 0xC0u; random_player = OBJECT(player_offset + ADDRESS(OBJECT_NUMBER(0)));",
         "random_player = OBJECT_NUMBER(2u * (ram.random_number & 3u));", "")],
    "story_actor_face_object": [
        (f"target_x = OBJECT({_OTHER_X.format('STORY_VARIABLE_OPERANDS')});",
         f"uint16_t other_x = 0; other_x = {_OTHER_X.format('STORY_VARIABLE_OPERANDS')};", ""),
        ("(int16_t)ADDRESS(target_x)", "(int16_t)other_x", "")],
    "story_actor_random_player_faces": [
        ("variable_at = script + 1u; script = variable_at + 2u; "
         "target_x = OBJECT(OBJECT(OBJECT_VARIABLE(STORY_FACE_OPERANDS(variable_at - 0x1u)->variable)->object)->x);",
         f"uint16_t other_x = 0; other_x = {_OTHER_X.format('STORY_FACE_OPERANDS')}; script += 3u;", ""),
        ("(int16_t)ADDRESS(target_x)", "(int16_t)other_x", "")],
    "story_actor_set_variable": [
        ("variable = OBJECT(STORY_SET_VARIABLE_OPERANDS(script)->variable); value_at = script + 2u; "
         "script = value_at + 1u; "
         "BYTE_VARIABLE(ADDRESS(variable))->value = STORY_SET_VARIABLE_OPERANDS(value_at - 0x2u)->value;",
         "BYTE_VARIABLE(STORY_SET_VARIABLE_OPERANDS(script)->variable)->value = "
         "STORY_SET_VARIABLE_OPERANDS(script)->value; script += 3u;", "")],
    "story_actor_start_absent_players": [
        ("absent_script = OBJECT(story_scripts[$n]);",
         "uint16_t absent_place = 0; absent_place = story_scripts[$n];", ""),
        ("player->story_actor.script = ADDRESS(absent_script);", "player->story_actor.script = absent_place;", "")],
    # the offsets of the four players' places are a list of pairs
    "story_actor_place_players": [
        ("place_y_at = script + 2u; script = place_y_at + 2u; "
         "ram.place_players_y = STORY_PLACE_PLAYERS_OPERANDS(place_y_at - 0x2u)->y; "
         "places = OBJECT(story_player_place_offsets_ADDRESS);",
         "uint16_t place_offset = 0; ram.place_players_y = STORY_PLACE_PLAYERS_OPERANDS(script)->y; script += 4u; "
         "place_offset = story_player_place_offsets_ADDRESS;", ""),
        ("offset_x_at = ADDRESS(places); player->x = STORY_PLAYER_OFFSET(offset_x_at)->x + ram.place_players_x; "
         "offset_y_at = offset_x_at + 2u; places = OBJECT(offset_y_at + 2u); "
         "player->y = STORY_PLAYER_OFFSET(offset_y_at - 0x2u)->y + ram.place_players_y;",
         "player->x = STORY_PLAYER_OFFSET(place_offset)->x + ram.place_players_x; "
         "player->y = STORY_PLAYER_OFFSET(place_offset)->y + ram.place_players_y; place_offset += 4u;", ""),
        ("run_in_at = script; script = run_in_at + 1u;", "uint8_t run_in = 0; run_in = SCRIPT_COMMAND(script); script++;", ""),
        ("(uint8_t)(STORY_PLACE_PLAYERS_OPERANDS(run_in_at)->x >> 8)", "run_in", "")],
    # the voice of each character: four words after the operation
    "story_actor_player_speaks": [("PLAYER_VOICE($place)", "SCRIPT_COMMAND_16($place)", "")],

    # ---- the scenes ----
    # 025962, stage_end_exit_waits, is the four bytes before stage_end_exit_speeds
    "stage_end_put_jumpers": [
        ("(uint8_t)(EXIT_SPEED(stage_end_exit_speeds_ADDRESS + (int8_t)jumper_number - 0x4u)->x_speed >> 8)",
         "stage_end_exit_waits[(int8_t)jumper_number]", "")],
    # a blank is its width, height, tile and colour, then where each of the four players' goes
    "blank_absent_player": [
        ("height_at = blank + 1u; ram.blank_rows_left = PLAYER_BLANK(height_at - 0x1u)->height; "
         "tile_at = height_at + 1u; colour_at = tile_at + 1u; colour = PLAYER_BLANK(colour_at - 0x3u)->colour; "
         "tile = PLAYER_BLANK(tile_at - 0x2u)->tile; "
         "place = PLAYER_BLANK(colour_at + (int8_t)(ram.blank_player << 1) - 0x3u)->marge_place;",
         "ram.blank_rows_left = PLAYER_BLANK(blank)->height; colour = PLAYER_BLANK(blank)->colour; "
         "tile = PLAYER_BLANK(blank)->tile; "
         "place = SCRIPT_COMMAND_16(blank + 4u + (int8_t)(ram.blank_player << 1));", "")],
    "scene_load_story_settings": [
        ("copy_bytes(ADDRESS(&ram.bonus_2_state_and_timer), story_scene_settings_ADDRESS + (int8_t)(ram.scene << 3), 8u);",
         "put_bytes(ADDRESS(&ram.bonus_2_state_and_timer), "
         "&SCRIPT_COMMAND(story_scene_settings_ADDRESS + (int8_t)(ram.scene << 3)), 8u);", "")],
}
