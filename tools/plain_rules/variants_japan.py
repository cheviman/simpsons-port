"""
Name:        variants_japan.py
Description: what the 2 players Japan version (simpsons2pj) has of its own, by rules (tools/plain_rules/variants.py takes it from here)
Version:     0.1.0
Created:     31-12-2026
Modified:    31-12-2026
Author:      Sebastian Toyos

versions/simpsons2pj/differences.md says what each is and where it was read. Each rule is on or off by itself (game/rules.h):
none of them asks for two seats, nor for another of them.
"""


def unless(rule, line):
    """A line that the rule takes out"""
    indent = line[:len(line) - len(line.lstrip("\t"))]
    return line, f"{indent}if (!game_rules.{rule})\n\t{line}"


def own_points(points, line="	object->points |= POINTS_DUE | 1;\n"):
    """What is beaten gives its own points"""
    return line, line.replace("| 1;", f"| points_of_its_own({points});")


# ---- the bosses ----
# a boss can be hurt as it winds up an attack, and what it has lost does not make it strike back
OPEN_BOSSES = {
    "bear_attack_wait": [unless("open_bosses", "	stage_boss_shield(object);\n")],
    "bear_walk": [unless("open_bosses", "			stage_boss_shield(object);\n")],
    "football_player_start_tackle": [unless("open_bosses", "	stage_boss_shield(object);\n")],
    "krusty_balloon_attack_start": [unless("open_bosses", "	object->flags |= OBJECT_INVULNERABLE;\n")],
    "krusty_balloon_appear": [unless("open_bosses", "	object->krusty_balloon.last_attack_health = 160;\n")],
    "krusty_balloon_check_attack_reach": [
        ("	uint8_t health_lost = object->krusty_balloon.last_attack_health - object->vitality;\n",
         "	uint8_t health_lost = game_rules.open_bosses ? 0 : object->krusty_balloon.last_attack_health - object->vitality;\n"),
        ("health_lost >= 12)\n		object->krusty_balloon.last_attack_health = object->vitality;\n	else\n",
         "health_lost >= 12)\n	{\n		if (!game_rules.open_bosses)\n"
         "			object->krusty_balloon.last_attack_health = object->vitality;\n	}\n	else\n")],
    "burns_robot_wind_up": [unless("open_bosses", "	robot->flags |= OBJECT_INVULNERABLE;\n")],
    "burns_robot_place": [unless("open_bosses", "	robot->burns_robot.health_mark = 160;\n")],
    "burns_robot_begin_form": [unless("open_bosses", "	robot->burns_robot.health_mark = robot->vitality;\n")],
    "burns_robot_start_attack": [
        ("	uint8_t health_lost = robot->burns_robot.health_mark - robot->vitality;\n",
         "	uint8_t health_lost = game_rules.open_bosses ? 0 : robot->burns_robot.health_mark - robot->vitality;\n"),
        ("health_lost > 12)\n		robot->burns_robot.health_mark = robot->vitality;\n	else\n",
         "health_lost > 12)\n	{\n		if (!game_rules.open_bosses)\n"
         "			robot->burns_robot.health_mark = robot->vitality;\n	}\n	else\n")],
    "stage_3_boss_attack": [("		stage_boss_set_hit_box(object, stage_3_boss_strike_box);\n",
                             "		stage_boss_set_hit_box(object, stage_3_boss_strike_box);\n"
                             "		if (game_rules.open_bosses)\n			stage_boss_unshield(object);\n")],
    "stage_3_boss_strike_frames": [("	stage_boss_set_hit_box(object, stage_3_boss_strike_box);\n",
                                    "	stage_boss_set_hit_box(object, stage_3_boss_strike_box);\n"
                                    "	if (game_rules.open_bosses)\n		stage_boss_unshield(object);\n")],
    "stage_7_boss_wind_up": [unless("open_bosses", "	object->flags |= OBJECT_INVULNERABLE;\n")],
    "stage_7_boss_approach": [
        ("		if (object->stage_7_boss.walk_time < stage_7_boss_charge_waits_by_players[game.player_count - 1])\n",
         "		if (object->stage_7_boss.walk_time + (game_rules.boss_balance ? 1 : 0) < stage_7_boss_charge_waits_by_players[game.player_count - 1])\n"),
        ("	uint8_t health_lost = object->stage_7_boss.last_health - object->vitality;\n",
         "	uint8_t health_lost = game_rules.open_bosses ? 0 : object->stage_7_boss.last_health - object->vitality;\n"),
        ("		object->stage_7_boss.last_health = object->vitality;\n		return true;\n",
         "		if (game_rules.open_bosses)\n			stage_7_boss_guard(object);\n		else\n"
         "			object->stage_7_boss.last_health = object->vitality;\n		return true;\n")],
    "wrestler_punch_wind_up": [unless("open_bosses", "	object->flags |= OBJECT_INVULNERABLE;\n")],
    "wrestler_put_in": [unless("open_bosses", "	object->wrestler.last_health = 192;\n")],
    "wrestler_approach": [
        ("	uint8_t health_lost = object->wrestler.last_health - object->vitality;\n",
         "	uint8_t health_lost = game_rules.open_bosses ? 0 : object->wrestler.last_health - object->vitality;\n"),
        unless("open_bosses", "	object->wrestler.last_health = object->vitality;\n"),
        unless("open_bosses", "			object->flags |= OBJECT_INVULNERABLE;\n")],
}
# how fast they are, how far they reach, how often they attack
END = "	nobody.x = 0x8080;\n	nobody.y = 0;\n"
BOSS_BALANCE = {
    "stage_7_boss_put_in": [("	object->vitality = 224;\n", "	object->vitality = 224;\n	if (game_rules.boss_balance)\n		object->stage_7_boss.ninjas_let_in = 0;\n")],
    "bear_stomp": [("	if (boulder_roll >= 0x3000)\n", "	if (boulder_roll >= (game_rules.boss_balance ? 0x8000 : 0x3000))\n")],
    "bear_knocked_down": [("		if (game.rank > 12)\n", "		if (game.rank > (game_rules.boss_balance ? 13 : 12))\n"),
                          ("			if (game.rank > 20)\n", "			if (game.rank > (game_rules.boss_balance ? 21 : 20))\n"),
                          ("	if (game.rank > 15)\n", "	if (game.rank > (game_rules.boss_balance ? 17 : 15))\n")],
    "football_player_look_for_tackle": [("	if (health_lost < 12)\n", "	if (health_lost < (game_rules.boss_balance ? 8 : 12))\n")],
    "krusty_balloon_aim": [("		side_offset = 64;\n", "		side_offset = game_rules.boss_balance ? 80 : 64;\n"),
                           ("		side_offset = -64;\n", "		side_offset = game_rules.boss_balance ? -80 : -64;\n")],
    "krusty_balloon_check_attack_reach": [("	if (distance > 64 || distance < 16)\n",
                                           "	if (distance > (game_rules.boss_balance ? 80 : 64) || distance < 16)\n")],
    "stage_3_boss_knocked": [("	if (partner_phase >= STAGE_3_BOSS_DOWN)\n",
                              "	if (partner_phase >= STAGE_3_BOSS_DOWN && !(game_rules.boss_balance && partner_phase > STAGE_3_BOSS_DOWN + 1))\n")],
    "stage_7_boss_walk": [("	if (stage_7_boss_approach(object))\n",
                           "	/* (the time of its walk is counted in any case, and not when it does not reach its target) */\n"
                           "	int16_t walk_time = object->stage_7_boss.walk_time;\n	bool starts = stage_7_boss_approach(object);\n"
                           "	if (game_rules.boss_balance && object->state != STAGE_7_BOSS_CHARGE)\n"
                           "		object->stage_7_boss.walk_time = walk_time + 1;\n	if (starts)\n")],
    "stage_7_boss_start_charge": [
        (END, "	nobody.x = game_rules.boss_balance ? 0 : 0x8080;\n	nobody.y = game_rules.boss_balance ? 0x80C0 : 0;\n"),
        ("	set_speeds_from_direction(object, object->stage_7_boss.charge_direction, WALK_HALF_PIXELS(4));\n",
         "	if (game_rules.boss_balance)\n		object->action_step = 64;\n	else\n"
         "		set_speeds_from_direction(object, object->stage_7_boss.charge_direction, WALK_HALF_PIXELS(4));\n")],
    "stage_7_boss_charging": [("		nobody.x = 0x8080;\n		nobody.y = 0;\n",
                               "		nobody.x = game_rules.boss_balance ? 0 : 0x8080;\n		nobody.y = game_rules.boss_balance ? 0x80C0 : 0;\n")],
    "stage_7_boss_charge": [("	switch (object->action)\n",
                             "	if (game_rules.boss_balance)\n	{\n		stage_7_boss_charge_warned(object);\n		return;\n	}\n	switch (object->action)\n")],
    "stage_7_boss_order_ninjas": [("	if (object->state != STAGE_7_BOSS_ENTRANCE && object->vitality != 0)\n",
                                   "	if (object->state != STAGE_7_BOSS_ENTRANCE && object->vitality != 0 &&\n"
                                   "		!(game_rules.boss_balance && object->stage_7_boss.ninjas_let_in > 10))\n")],
    "stage_7_boss_order_ninja": [("	if (spawn_child_object(door, stage_7_boss_door_ninja_child) != NULL)\n		door->state = STAGE_7_BOSS_DOOR_LET_IN;\n",
                                  "	if (spawn_child_object(door, stage_7_boss_door_ninja_child) != NULL)\n	{\n		door->state = STAGE_7_BOSS_DOOR_LET_IN;\n"
                                  "		if (game_rules.boss_balance)\n			object->stage_7_boss.ninjas_let_in++;\n	}\n")],
    "stage_8_boss_run_around": [("			stage_8_boss_throw_bombs(boss, game.player_count * 2);\n",
                                 "			stage_8_boss_throw_bombs(boss, game_rules.boss_balance ? game.player_count : game.player_count * 2);\n")],
    "dreamland_boss_first_form_hit_start": [("	if (!(--object->dreamland_boss.hit_count & 7))\n",
                                             "	if (!(--object->dreamland_boss.hit_count & (game_rules.boss_balance ? 3 : 7)))\n")],
    "boss_ball_fly_out": [("		object->z_speed += PIXELS(1) / 4;\n",
                           "		object->z_speed += game_rules.boss_balance ? random_byte() & 0x3F : PIXELS(1) / 4;\n")],
    "dreamland_boss_chain_head_retract": [("	object->dreamland_boss_chain_head.path_loops = -1;\n",
                                           "	if (game_rules.boss_balance)\n		object->flags = OBJECT_SHOWN;\n"
                                           "	object->dreamland_boss_chain_head.path_loops = -1;\n")],
    "burns_robot_lob_due": [("	int16_t lob_time = ", "	if (game_rules.boss_balance)\n		return robot->burns_robot.lob_frames > 1152;\n	int16_t lob_time = ")],
    "burns_robot_part_attack_hold": [("	if (!(robot->animation_flags & ANIMATION_MARK))\n",
                                      "	if (!(robot->animation_flags & (game_rules.boss_balance ? ANIMATION_ENDED : ANIMATION_MARK)))\n")],
    "burns_robot_slow_down": [("	robot->x_speed >>= 2;\n	robot->y_speed >>= 2;\n",
                               "	uint8_t halvings = game_rules.boss_balance ? 4 : 2;\n	robot->x_speed >>= halvings;\n	robot->y_speed >>= halvings;\n")],
    "burns_robot_slow_down_step": [unless("boss_balance", "	burns_robot_slow_down(robot);\n")],
    "burns_robot_stop": [unless("boss_balance", "	self->z_speed = 0;\n")],
    "burns_robot_take_hit": [
        ("	if (robot->burns_robot.form_base != 2)\n", "	if (game_rules.boss_balance)\n		burns_robot_knock_back(robot);\n"
                                                       "	else if (robot->burns_robot.form_base != 2)\n"),
        ("		robot->flags &= ~OBJECT_HITTABLE;\n", "		robot->flags &= ~OBJECT_HITTABLE;\n"
                                                      "		if (game_rules.boss_balance)\n			burns_robot_stop(robot);\n")],
    "burns_robot_walk_form_0": [("	robot->burns_robot.walk_direction = robot->burns_robot.aim;\n",
                                 "	if (game_rules.boss_balance)\n		burns_robot_turn_to_aim(robot);\n	else\n"
                                 "		robot->burns_robot.walk_direction = robot->burns_robot.aim;\n")],
    "burns_robot_run": [("	if (floor_at_scratch_offset(robot) >= 0)\n		return;\n",
                         "	if (floor_at_scratch_offset(robot) >= 0)\n	{\n		if (game_rules.boss_balance)\n"
                         "			burns_robot_keep_from_top(robot);\n		return;\n	}\n")],
    "wrestler_approach": [
        ("		if (random_byte() < wrestler_guard_chances_by_players[game.player_count - 1])\n",
         "		uint8_t guard_roll = random_byte() + (game_rules.boss_balance ? game.frame_count : 0);\n"
         "		if (guard_roll < wrestler_guard_chances_by_players[game.player_count - 1])\n"),
        ("	uint8_t attack_roll = random_byte() + game.frame_count;\n	if (wrestler_jump_chances_by_rank[game.rank / 2] <= attack_roll)\n",
         "	/* (the chances are by the players then, not by the rank) */\n"
         "	uint8_t attack_roll = game_rules.boss_balance ? random_byte() * 2 : random_byte() + game.frame_count;\n"
         "	if (wrestler_jump_chances_by_rank[game_rules.boss_balance ? game.player_count - 1 : game.rank / 2] <= attack_roll)\n")],
}
# each gives its own points
BOSS_POINTS = {
    "stage_boss_award_score": [("void stage_boss_award_score(struct object *object)", "void stage_boss_award_score(struct object *object, uint8_t points)"),
                               own_points("points")],
    "stage_boss_blink_out": [("bool stage_boss_blink_out(struct object *object)", "bool stage_boss_blink_out(struct object *object, uint8_t points)"),
                             ("	stage_boss_award_score(object);\n", "	stage_boss_award_score(object, points);\n")],
    **{name: [("	if (!stage_boss_blink_out(object))\n", f"	if (!stage_boss_blink_out(object, {points}))\n")]
       for name, points in (("bear_defeated", "POINTS_30"), ("football_player_defeated", "POINTS_30"), ("stage_3_boss_defeated", "POINTS_10"))},
    "marge_cloud_vanish": [("	stage_boss_award_score(object);\n", "	stage_boss_award_score(object, POINTS_3);\n")],
    "krusty_balloon_fall_and_land": [own_points("POINTS_20")],
    "stage_7_boss_blink_out": [own_points("POINTS_50")],
    "stage_8_boss_give_score": [own_points("POINTS_100", "	boss->points |= POINTS_DUE | 1;\n")],
    "burns_robot_leave": [own_points("POINTS_200", "		robot->points |= POINTS_DUE | 1;\n")],
    "wrestler_blink_out": [own_points("POINTS_20", "		object->points |= POINTS_DUE | 1;\n")],
}

# ---- the enemies ----
# a blow that sends them far; any blow stops a fall
KNOCK_FAR = {
    "enemy_take_hit": [("object->hit > HIT_KNOCK_BACK ||", "object->hit > (game_rules.knock_far ? HIT_KNOCK_FAR : HIT_KNOCK_BACK) ||"),
                       ("	object->state = 4;\n", "	object->state = 4;\n	if (game_rules.knock_far)\n		object->z_speed = 0;\n")],
    "enemy_react_to_hit": [("	if (object->vitality == 0 || object->z_speed != 0)\n",
                            "	if (object->vitality == 0 || (game_rules.knock_far ? (object->blocked & BLOCKED_IN_AIR) != 0 : object->z_speed != 0))\n")],
    "enemy_react_to_heavy_hit": [("		enemy_react_knocked_down(object);\n		return true;\n",
                                  "		enemy_react_knocked_down(object);\n		return true;\n"
                                  "	case HIT_KNOCK_FAR:\n		enemy_react_knocked_far(object);\n		return true;\n")],
    "enemy_run_reaction": [("	case ENEMY_GET_UP:\n", "	case ENEMY_KNOCKED_FORWARD_FAR:\n		enemy_knocked_forward_far(object, step);\n		break;\n"
                                                     "	case ENEMY_KNOCKED_BACK_FAR:\n		enemy_knocked_back_far(object, step);\n		break;\n"
                                                     "	case ENEMY_GET_UP:\n")],
    "enemy_hurt_start": [("	object->y_speed = 0;\n	object->z_speed = PIXELS(4);\n	object->x_speed = -PIXELS(2);\n",
                          "	if (reaction >= ENEMY_KNOCKED_FORWARD_FAR)\n	{\n		object->z_speed = PIXELS(8);\n		object->x_speed = -PIXELS(6);\n	}\n"
                          "	else\n	{\n		object->y_speed = 0;\n		object->z_speed = PIXELS(4);\n		object->x_speed = -PIXELS(2);\n	}\n")],
}
STRAIGHT_HATS = {
    "hat_goon_throw_release": [("	object->hat_goon_throw.hat = hat;\n	object->timer = 48;\n",
                                "	if (!game_rules.straight_hats)\n		object->hat_goon_throw.hat = hat;\n"
                                "	object->timer = game_rules.straight_hats ? 16 : 48;\n")],
    "hat_goon_throw_wait": [("	if (object->hat_goon_throw.hat->flags == OBJECT_FREE)\n",
                             "	if (!game_rules.straight_hats && object->hat_goon_throw.hat->flags == OBJECT_FREE)\n")],
    "goon_hat_update": [("	case GOON_HAT_TURN_BACK:\n		goon_hat_turn_back(object);\n",
                         "	case GOON_HAT_TURN_BACK:\n		if (game_rules.straight_hats)\n			goon_hat_done();\n		else\n			goon_hat_turn_back(object);\n")],
}
NO_WANDERING_ZOMBIE = {
    "wandering_zombie_update": [("void wandering_zombie_update(struct object *object, uint8_t state)\n{\n",
                                 "void wandering_zombie_update(struct object *object, uint8_t state)\n{\n"
                                 "	if (game_rules.no_wandering_zombie)\n		return;\n")],
}
ENEMY_BALANCE = {
    "goon_hat_update": [("	object->damage = 2;\n", "	object->damage = game_rules.enemy_balance ? 4 : 2;\n")],
    "goon_bomb_set_up": [("	object->x_speed = PIXELS(2);\n",
                          "	object->x_speed = PIXELS(game_rules.enemy_balance && (game.frame_count & 1) ? 4 : 2);\n")],
    "cemetery_umbrella_goon_float_down": [("	object->z_speed -= PIXELS(1) / 16;\n",
                                           "	object->z_speed -= game_rules.enemy_balance ? PIXELS(3) / 8 : PIXELS(1) / 16;\n"
                                           "	if (game_rules.enemy_balance && object->z_speed < -PIXELS(4))\n		HIGH_BYTE(object->z_speed) = 0xFC;\n")],
    # (it throws in threes: how many it has thrown starts from elsewhere)
    "flying_saxophone_setup": [("	object->flying_saxophone.throw_count = 0x7E68;\n",
                                "	object->flying_saxophone.throw_count = game_rules.enemy_balance ? 0x7DC4 : 0x7E68;\n")],
    "cemetery_umbrella_goon_set_up": [("	object->flags = OBJECT_SHOWN | OBJECT_IN_AIR;\n",
                                       "	object->flags = OBJECT_SHOWN | OBJECT_IN_AIR;\n	if (game_rules.enemy_balance)\n"
                                       "		object->flags |= OBJECT_HITTABLE;\n")],
    "knight_setup": [("		object->knight.second_form_kind = entrance->second_form_kind;\n		object->parameter = 0;\n",
                      "		object->knight.second_form_kind = entrance->second_form_kind;\n		knight_may_fall_in_one(object, parameter);\n"
                      "		object->parameter = 0;\n"),
                     ("	object->kind = entrance->first_form_kind;\n",
                      "	object->kind = entrance->first_form_kind;\n	knight_may_fall_in_one(object, entrance->wait);\n")],
    "knight_fall": [("	object->animation = ANIMATION_RESTART | 8;\n	object->action_step++;\n	enemy_leave_side_if_holding(object, object->target);\n",
                     "	enemy_leave_side_if_holding(object, object->target);\n	if (game_rules.enemy_balance && object->carried != 0)\n	{\n		knight_fall_for_good(object);\n"
                     "		return;\n	}\n	object->animation = ANIMATION_RESTART | 8;\n	object->action_step++;\n")],
    "robot_setup": [("	if (game.player_count & 1)\n		object->vitality = 48;\n",
                     "	object->vitality = game_rules.enemy_balance ? 48 : 64;\n	if (game.player_count & 1)\n"
                     "		object->vitality = game_rules.enemy_balance ? 32 : 48;\n")],
    "enemy_remove_off_screen": [
        ("	if (object->flags == OBJECT_FREE)\n		return;\n	if (X_BETWEEN(object->x, PAST_LEFT(64), PAST_RIGHT(64)))\n		return;\n"
         "	object->flags = OBJECT_FREE;\n	if (object_number(object) >= 22)\n		return;\n",
         "	if (object->flags == OBJECT_FREE || X_BETWEEN(object->x, PAST_LEFT(64), PAST_RIGHT(64)))\n	{\n"
         "		enemy_stop_deep_fall(object);\n		return;\n	}\n	object->flags = OBJECT_FREE;\n"
         "	if (object_number(object) >= 22)\n	{\n		enemy_stop_deep_fall(object);\n		return;\n	}\n")],
}
# each gives its own points: they are in what each starts with
ENEMY_POINTS = {
    "mallet_goon_setup": [("	object->kind = KIND_FAT_GOON_WITH_MALLET;\n",
                           "	if (game_rules.score_by_enemy)\n		object->points = POINTS_3;\n	object->kind = KIND_FAT_GOON_WITH_MALLET;\n")],
    "knight_update": [("	take_hit_box(object, knight_body_box);\n",
                       "	if (game_rules.score_by_enemy)\n		object->points = (object->points & ~(POINTS_FOR_NO_ONE | POINTS_PLAYER)) |\n"
                       "			(object->hit_by->shadow_player & (POINTS_FOR_NO_ONE | POINTS_PLAYER));\n	take_hit_box(object, knight_body_box);\n")],
    "gauge_print_score": [("	print_four_digits(cell_column(gauge_player->score_tiles), cell_row(gauge_player->score_tiles), *gauge_player_score_of(gauge_player));\n",
                           "	print_score(cell_column(gauge_player->score_tiles), cell_row(gauge_player->score_tiles), *gauge_player_score_of(gauge_player));\n")],
    "high_scores_print_entries": [
        ("		game.sprite_text_x = 224;\n", "		game.sprite_text_x = game_rules.score_by_enemy ? 236 : 224;\n"),
        ("		game.sprite_text_x = 296;\n",
         "		if (game_rules.score_by_enemy)\n			sprite = print_sprite_hundreds(sprite);\n"
         "		game.sprite_text_x = game_rules.score_by_enemy ? 168 : 296;\n")],
}

# ---- the players ----
STARTS_SWING = "	if (game_rules.player_balance)\n	{\n		player->player.jump_attack = 1;\n		player->player.attack_started = 1;\n	}\n"
SWING_ANIMATION = "use_index + 4, ANIMATION_RESTART + 0x30 + use_index);\n"
THROWN_BY = ("	player_place_carried(held_object, carry_offsets_throwing, player);\n",
             "	if (game_rules.player_balance)\n		player_face_joystick(player);\n	player_place_carried(held_object, carry_offsets_throwing, player);\n")
PLAYER_BALANCE = {
    "player_reset_box": [("	player->box_depth = 6;\n", "	player->box_depth = 6;\n	if (game_rules.player_balance)\n	{\n"
                                                         "		player->box_height = 24;\n		player->box_dz = 24;\n	}\n")],
    "player_throw_throwable": [THROWN_BY],
    "player_second_sprite_throw_fast": [("(10, object, 4);", "(10, object, game_rules.player_balance ? 12 : 4);")],
    "player_second_sprite_throw_slow": [("(3, object, 8);", "(game_rules.player_balance ? 6 : 3, object, 8);")],
    "player_start_broom_swing": [("	player_start_swing(player, use_index);\n", STARTS_SWING + "	player_start_swing(player, use_index);\n")],
    "player_use_held": [("	case PLAYER_START_SWING:\n		player_start_swing(player, held_kind);\n",
                         "	case PLAYER_START_SWING:\n		if (game_rules.player_balance)\n		{\n			queue_sound(SOUND_PLAYER_SWINGS);\n"
                         "			player->player.jump_attack = 1;\n			player->player.attack_started = 1;\n		}\n"
                         "		player_start_swing(player, held_kind);\n")],
    "player_start_swing": [("	player_set_move_with_hit(8, HIT_SEND_FLYING, player, " + SWING_ANIMATION,
                            "	uint8_t hit = game_rules.knock_far ? HIT_KNOCK_FAR : HIT_SEND_FLYING;\n	if (game_rules.player_balance)\n	{\n"
                            "		/* (it can swing in the air too) */\n		player->player.move_damage = 12;\n		player->player.move_attack = hit;\n"
                            "		player_start_move(12, hit, player, " + SWING_ANIMATION + "	}\n	else\n"
                            "		player_set_move_with_hit(8, hit, player, " + SWING_ANIMATION)],
    "player_start_jump_attack": [
        ("	player_play_voice(player, VOICE_ATTACK);\n",
         "	/* (with a weapon it is the weapon's blow, without the shout) */\n"
         "	bool with_weapon = game_rules.player_balance && !holds_nothing(player);\n	if (!with_weapon)\n		player_play_voice(player, VOICE_ATTACK);\n"),
        ("	uint16_t move_hit = *cursor;\n",
         "	uint16_t move_hit = with_weapon ? (player->player.move_damage << 8) | player->player.move_attack : *cursor;\n")],
    "player_team_walk": [("	if (!(game.frame_count & 0xF))\n",
                          "	bool moves = player->x_speed != 0 || player->y_speed != 0 || player->z_speed != 0;\n"
                          "	if (!(game.frame_count & 0xF) && (moves || !game_rules.player_balance))\n")],
    "player_stand_idle": [("		if (player->player.teamed != 0x20)\n", "		if (player->player.teamed != (game_rules.player_balance ? 0x18 : 0x20))\n")],
    "player_work_heavy_object": [("	if (player->player.heavy_object_presses >= 3)\n	{\n",
                                  "	if (player->player.heavy_object_presses >= 3)\n	{\n		if (game_rules.player_balance)\n"
                                  "			player_work_on(player);\n		else\n	")],
}
for name in ("run_state",):
    PLAYER_BALANCE["player_" + name] = [("	case PLAYER_HAMMER_SWING:\n		player_hammer_swing(player);\n",
                                         "	case PLAYER_HAMMER_SWING:\n		if (game_rules.player_balance)\n			player_attack_move(player);\n"
                                         "		else\n			player_hammer_swing(player);\n")]
# ---- what the stages hide, and what lets food out ----
def hides(new, old="", rule="hidden_items"):
    return f"\t\tif (game_rules.{rule})\n\t\t\t{new}\n\t\telse\n\t\t\t{old}\n"


HIDDEN_ITEMS = {
    "run_list_1_objects": [("			case OBJECT_TYPE_MOE_SPAWNER:\n",
                            "			case OBJECT_TYPE_SCENERY_DROPPER:\n			case OBJECT_TYPE_POPPED_FOOD:\n			case OBJECT_TYPE_FOOD_ROCK:\n"
                            "			case OBJECT_TYPE_RELEASED_ITEM:\n			case OBJECT_TYPE_HIDDEN_ITEM:\n			case OBJECT_TYPE_BOMB:\n"
                            "			case OBJECT_TYPE_STAGE_8_BOSS_FOOD:\n				run_hidden_object(object, object_type & 0x7F, on_screen);\n				break;\n"
                            "			case OBJECT_TYPE_MOE_SPAWNER:\n")],
    "stage_8_boss_defeat_blast": [
        ("	if (!(animation_bits & ANIMATION_MARK))\n",
         "	if (game_rules.hidden_items)\n"
         "		spawn_child_object(boss, random_byte() & 0x80 ? stage_8_boss_defeat_blast_child_object_2 : stage_8_boss_defeat_blast_child_object);\n"
         "	if (!(animation_bits & ANIMATION_MARK))\n")],
    "platform_scenery_launch": [("	take_hit_box(object, platform_scenery_launch_box);\n",
                                 "	take_hit_box(object, platform_scenery_launch_box);\n	if (game_rules.hidden_items)\n"
                                 "		spawn_child_object(object, platform_scenery_launch_child_object);\n")],
    "food_set_hit_kind": [("	object->attack = food_hit_kinds[(object->parameter & 0x7F) / 2];\n",
                           "	uint8_t food = (object->parameter & 0x7F) / 2;\n	object->attack = food_hit_kinds[food];\n"
                           "	if (game_rules.hidden_items && (food == 10 || food == 11))\n	{\n		object->attack = HIT_BIG_FOOD;\n"
                           "		take_hit_box(object, food_set_hit_kind_box);\n	}\n")],
    "carried_obstacle_update": [
        ("	case CARRIED_OBSTACLE_BREAK_STEPS:\n	case OBJECT_BEATEN:\n		carried_obstacle_break_steps(object);\n",
         "	case CARRIED_OBSTACLE_BREAK_STEPS:\n" + hides("tossed_obstacle_drop_and_open(object);", "carried_obstacle_break_steps(object);")
         + "		break;\n	case OBJECT_BEATEN:\n		carried_obstacle_break_steps(object);\n")],
    "tossed_obstacle_update": [("	case OBJECT_HURT:\n		carried_obstacle_drop_steps(object);\n",
                                "	case OBJECT_HURT:\n		carried_obstacle_drop_steps(object);\n		break;\n	case 0xFD:\n		tossed_obstacle_drop_and_open(object);\n")],
    "tossed_obstacle_held": [("		object->state = OBJECT_HURT;\n", "		object->state = game_rules.hidden_items ? 0xFD : OBJECT_HURT;\n")],
    # (what it holds may be a thing to be thrown, and a cemetery obstacle may be one out of the cemetery)
    "cemetery_obstacle_break": [("	object->z_speed = PIXELS(8);\n",
                                 "	if (game_rules.hidden_items && !(object->cemetery_obstacle.holds_food & 1))\n	{\n		object->parameter = ANIMATION_RESTART | 38;\n"
                                 "		object->type = OBJECT_TYPE_TIMED_THROWABLE;\n		object->state = 0;\n		object->action = 0;\n"
                                 "		object->action_step = 0;\n		return;\n	}\n	object->z_speed = PIXELS(8);\n")],
    "cemetery_obstacle_food_fall": [("		object->state = 0;\n", "		object->state = 0;\n		if (game_rules.hidden_items)\n		{\n"
                                                                            "			object->action = 0;\n			object->action_step = 0;\n		}\n")],
    "cemetery_obstacle_start": [("	object->attributes = OBJECT_PRIORITY_1;\n",
                                 "	object->attributes = OBJECT_PRIORITY_1;\n	if (game_rules.hidden_items && object->parameter & 0x80)\n	{\n"
                                 "		object->cemetery_obstacle.holds_food = 1;\n		object->state++;\n		return;\n	}\n")],
    "cemetery_obstacle_wait_boss": [("	if (game.boss_beaten)\n",
                                     "	if (game_rules.hidden_items && game.scene != 4)\n	{\n		if (object->x < PAST_LEFT(0))\n"
                                     "			object->flags = OBJECT_FREE;\n		return;\n	}\n	if (game.boss_beaten)\n")],
    "timed_throwable_wait": [("	if (--object->timer == 0)\n", "	if (!(game_rules.hidden_items && object->parameter & 0x80) && --object->timer == 0)\n")],
    "timed_throwable_update": [("	switch (state)\n", "	if (game_rules.hidden_items && object->x >= PAST_RIGHT(128))\n	{\n"
                                                        "		object->flags = OBJECT_FREE;\n		return;\n	}\n	switch (state)\n")],
}
# small things of the objects
OBJECT_DETAILS = {
    # (Maggie bounces twice less, and her steps go on from there)
    "rescued_maggie_run": [("	switch (maggie->state)\n",
                            "	switch (maggie->state + (game_rules.object_details && maggie->state > RESCUED_MAGGIE_BOUNCE_2 ? 2 : 0))\n")],
    "food_jump_out_update": [("			object->kind = KIND_HIT_SPARKS;\n			object->state++;\n",
                              "			object->kind = KIND_HIT_SPARKS;\n			if (game_rules.object_details)\n"
                              "				object->animation = ANIMATION_RESTART;\n			object->state++;\n")],
    "food_jump_out_start": [("	object->food_jump_out.bounces_left = 3;\n",
                             "	if (game_rules.object_details)\n"
                             "		object->y_speed = food_jump_out_start_table[object->parent->shaking_scenery.food_left & 7];\n"
                             "	object->food_jump_out.bounces_left = 3;\n")],
    "food_jump_out_bounce": [("		object->timer = 64;\n", "		if (game_rules.object_details)\n			object->y_speed = 0;\n"
                                                                 "		object->timer = game_rules.object_details ? 128 : 64;\n")],
    "bouncing_prop_bounce_start": [("	object->flags = OBJECT_SHOWN;\n", "	object->flags = game_rules.object_details ? OBJECT_SHOWN | OBJECT_IN_AIR : OBJECT_SHOWN;\n")],
    "running_animal_thrown": [("	if (!object->running_animal.quiet)\n", "	if (game_rules.object_details && floor_at_offset(object, 0) & 0x80)\n	{\n"
                                                                              "		running_animal_fall(object);\n		return;\n	}\n"
                                                                              "	if (!object->running_animal.quiet)\n")],
    "running_animal_update": [("	case RUNNING_ANIMAL_IDLE:\n", "	case RUNNING_ANIMAL_FALLING:\n		if (object->animation_flags & ANIMATION_ENDED)\n"
                                                                   "			object->flags = OBJECT_FREE;\n		break;\n	case RUNNING_ANIMAL_IDLE:\n")],
}
# a burst has its widest blow later on, and things take the far blow too
KNOCK_FAR_OBJECTS = {
    "object_take_flinching_hit": [("object->hit > 0x15)", "object->hit > (game_rules.knock_far ? HIT_KNOCK_FAR + 1 : 0x15))")],
    "obstacle_smash": [("	take_hit_box(object, obstacle_smash_box);\n	object->kind = KIND_SMITHERS;\n	object->animation = ANIMATION_RESTART | 34;\n"
                        "	object->action++;\n	check_hits_with_enemies(object);\n",
                        "	object->action++;\n	if (game_rules.knock_far)\n	{\n		object->kind = KIND_MOE;\n		object->animation = ANIMATION_RESTART | 7;\n"
                        "		return;\n	}\n	take_hit_box(object, obstacle_smash_box);\n	object->kind = KIND_SMITHERS;\n"
                        "	object->animation = ANIMATION_RESTART | 34;\n	check_hits_with_enemies(object);\n")],
    "heavy_obstacle_hit_steps": [("	case OBSTACLE_SMASH_END:\n		obstacle_smash_end(object);\n",
                                  "	case OBSTACLE_SMASH_END:\n" + hides("obstacle_smash_hit(object);", "obstacle_smash_end(object);", "knock_far")
                                  + "		return;\n	case OBSTACLE_SMASH_END + 1:\n		obstacle_smash_end(object);\n")],
    "timed_throwable_fall": [("	take_hit_box(object, obstacle_smash_box);\n",
                              "	take_hit_box(object, game_rules.knock_far ? timed_throwable_fall_box : obstacle_smash_box);\n")],
}
# the health left at a stage's end is points, each stage starts with it full, food heals past full
VITAL_BONUS = {
    # (the story plays the music, after the count)
    "step_stage_6": [("	switch (game.step_phase)\n",
                      "	/* (the health is counted in a scene of its own, before the closing one) */\n"
                      "	if (game_rules.vital_bonus && game.step_phase == STAGE_6_CLOSING_SCENE)\n	{\n		stage_6_vital_scene();\n		return;\n	}\n"
                      "	switch (game.step_phase - (game_rules.vital_bonus && game.step_phase > STAGE_6_CLOSING_SCENE ? 1 : 0))\n")],
    "stage_6_end_effect": [("	queue_sound(SONG_AFTER_STAGE_6);\n	game.scene_wait = 512;\n",
                            "	if (!game_rules.vital_bonus)\n		queue_sound(SONG_AFTER_STAGE_6);\n	game.scene_wait = game_rules.vital_bonus ? 432 : 512;\n")],
    "story_actor_run": [("		queue_sound(SOUND_CAR);\n", "		queue_sound(SOUND_CAR);\n"
                         "	if (game_rules.vital_bonus && object == &game.objects[32] && object->story_actor.vital_step != 0)\n		vital_bonus_run(object);\n")],
    "story_actor_next_operation": [("	case STORY_ACTOR_STOP:\n", "	case STORY_ACTOR_COUNT_VITALITY:\n		story_actor_count_vitality(script, object);\n		return;\n"
                                                                 "	case STORY_ACTOR_STOP:\n")],
    "story_actor_remove": [("		object->flags = OBJECT_FREE;\n		struct object *player = story_first_player();\n",
                            "		object->flags = OBJECT_FREE;\n		if (game_rules.vital_bonus && object->story_actor.vital_step != 0)\n			vital_bonus_erase();\n"
                            "		struct object *player = story_first_player();\n")],
    "title_card_ready_screen": [("void title_card_ready_screen(void)\n{\n", "void title_card_ready_screen(void)\n{\n"
                                 "	if (game_rules.vital_bonus)\n		players_refill_health();\n")],
    "player_take_touches": [("		player_eat_food(player);\n", "		if (game_rules.vital_bonus && !player_presses_attack(player))\n"
                                                                    "			player_check_motion(player);\n		else\n			player_eat_food(player);\n")],
    "player_eat_food": [("	if (player->vitality > 40)\n		player->vitality = 40;\n",
                         "	uint8_t most = game_rules.vital_bonus ? 120 : 40;\n	if (player->vitality > most)\n		player->vitality = most;\n")],
}

# ---- what the bonus rounds and the letters show ----
BONUS_DETAILS = {
    "bonus_draw_timer": [("void bonus_draw_timer(void)\n{\n", "void bonus_draw_timer(void)\n{\n	if (game_rules.bonus_details)\n		bonus_print_time();\n")],
    **{name: [(f"void {name}(void)\n{{\n", f"void {name}(void)\n{{\n	if (game_rules.bonus_details)\n		print_big_text(bonus_time_text, 0);\n")]
       for name in ("bonus_1_draw_sign", "bonus_2_draw_sign")},
    # (who was not there blows and yells a little otherwise, a balloon grows less)
    "bonus_1_take_press": [("		object->bonus_1.growth = 0x1C00;\n", "		object->bonus_1.growth = game_rules.bonus_details ? 0x1800 : 0x1C00;\n")],
    "bonus_1_set_absent_rates": [("		player_object->bonus_1.press_rate += 5;\n", "		player_object->bonus_1.press_rate += game_rules.bonus_details ? 4 : 5;\n")],
    "bonus_2_player": [("random_byte()) & 0xF) < 2)\n", "random_byte()) & 0xF) < (game_rules.bonus_details ? 3 : 2))\n")],
    "bonus_2_set_up": [("	game.bonus_draw_x = 224;\n	game.bonus_draw_y = 184;\n",
                        "	if (!game_rules.bonus_details)\n	{\n		game.bonus_draw_x = 224;\n		game.bonus_draw_y = 184;\n	}\n")],
    "bonus_2_results": [("		game.bonus_2_timer = 10;\n", "		game.bonus_2_timer = game_rules.bonus_details ? 20 : 10;\n")],
    # (the results are points, and so is the time left, in place of health)
    "bonus_reward_winners": [("	struct object *box = &game.objects[14];\n", "	if (game_rules.bonus_details)\n		return;\n	struct object *box = &game.objects[14];\n")],
    "bonus_results_count_points": [
        ("	uint8_t column = 17;\n", "	uint8_t column = game_rules.bonus_details ? 16 : 17;\n"),
        ("				game.results_print_column = 17 + 9 * game.seats.bonus_places[4 - results_boxes_left];\n			bonus_results_print_number(points);\n",
         "				game.results_print_column = (game_rules.bonus_details ? 16 : 17) + 9 * game.seats.bonus_places[4 - results_boxes_left];\n"
         "			if (game_rules.bonus_details)\n			{\n				bonus_results_print_hundreds(points);\n"
         "				set_cell_tile(LAYER_TEXT, game.results_print_column + 3, game.results_print_row, 0);\n"
         "				if (box->bonus_results.look == 3)\n					bonus_results_add_to_score(4 - results_boxes_left, 1);\n			}\n			else\n"
         "				bonus_results_print_number(points);\n"),
        ("	if (results_counts_done == 4)\n	{\n", "	if (results_counts_done == 4)\n	{\n		if (game_rules.bonus_details)\n			bonus_results_give_time();\n")],
    "bonus_results_type_text": [("			bonus_results_print_number(game.results_number);\n", "			if (!game_rules.bonus_details)\n				bonus_results_print_number(game.results_number);\n")],
    "put_sprite": [("	set_sprite_colours(sprite, colour | 0x20, colour >> 8);\n",
                    "	set_sprite_colours(sprite, colour | 0x20, game_rules.bonus_details ? (colour >> 8) | 2 : colour >> 8);\n")],
}

# ---- the attract mode ----
FOUR_DEMOS = {
    "attract_run_scene": [("game.mode_step != ATTRACT_COIN_TITLE", "attract_scene() != ATTRACT_COIN_TITLE"),
                          ("		game.mode_step = ATTRACT_COIN_TITLE;\n", "		game.mode_step = attract_step_of(ATTRACT_COIN_TITLE);\n"),
                          ("	switch (game.mode_step)\n", "	switch (attract_scene())\n")],
    "name_entry_end": [("	game.mode_step = ATTRACT_HIGH_SCORES;\n", "	game.mode_step = attract_step_of(ATTRACT_HIGH_SCORES);\n")],
    "demo_start": [("demos[game.demo_number]", "demos[demo_to_play()]")],
    "demo_play": [("		if (++game.demo_number >= 3)\n", "		if (!game_rules.four_demos && ++game.demo_number >= 3)\n")],
    "attract_warning": [("		attract_restart();\n", "		if (game_rules.four_demos)\n			warning_start();\n		else\n			attract_restart();\n")],
}

LONGER_ENDING = {
    "ending_setup": [("	reset_for_stage();\n",
                      "	reset_for_stage();\n	if (game_rules.longer_ending)\n		ending_forget_players();\n")],
    "ending_run": [("	game.gauges_shown = false;\n	queue_job(0, 0);\n",
                    "	if (game_rules.longer_ending)\n	{\n		clear_tile_layers();\n		queue_sound_always(SONG_GAME_OVER);\n"
                    "		game.mode_phase = GAME_OVER_PHASE;\n		game.game_step = 0;\n		return;\n	}\n"
                    "	game.gauges_shown = false;\n	queue_job(0, 0);\n")],
    "name_entry": [("		return name_entry_type_initials();\n",
                    "		if (game_rules.longer_ending)\n			name_entry_run_maggies();\n		return name_entry_type_initials();\n"),
                   ("		return name_entry_linger();\n",
                    "		if (game_rules.longer_ending)\n			name_entry_run_maggies();\n		return name_entry_linger();\n")],
    "name_entry_edit_initials": [("		queue_sound_always(0x4400);\n",
                                  "		queue_sound_always(0x4400);\n		if (game_rules.longer_ending)\n			game.name_entry_maggies.letter_chosen++;\n")],
    "reunion_place_players": [("			object->y = game.reunion_spot_y + 16;\n			reunion_standing_x -= 32;\n",
                               "			object->y = game.reunion_spot_y + 16;\n			reunion_standing_x -= game_rules.longer_ending ? 24 : 32;\n")],
    "reunion_place_relatives": [("		object->y = game.reunion_spot_y + 16;\n		reunion_walker_x -= 32;\n",
                                 "		object->y = game.reunion_spot_y + (game_rules.longer_ending ? 8 : 16);\n		reunion_walker_x -= 32;\n"),
                                ("	object->y = game.reunion_spot_y + 16;\n	object->stage_8_end.stop_offset",
                                 "	object->y = game.reunion_spot_y + (game_rules.longer_ending ? 8 : 16);\n	object->stage_8_end.stop_offset")],
    "stage_8_end_reunion": [("	reunion_place_maggie_and_mr_burns();\n",
                             "	reunion_place_maggie_and_mr_burns();\n	if (game_rules.longer_ending)\n		reunion_place_crowd();\n")],
    "stage_8_end_run_family": [("	if (--game.scene_wait != 0)\n	{\n", "	if (--game.scene_wait != 0)\n	{\n		if (game_rules.longer_ending)\n			reunion_run_crowd();\n")],
}
# the score in hundreds there too
NAME_ENTRY_SCORE = {
    "name_entry_draw_column": [("	game.entry_digit_state = 0;\n",
                                "	if (game_rules.score_by_enemy)\n	{\n		name_entry_print_score(player_record, place);\n		return;\n	}\n"
                                "	game.entry_digit_state = 0;\n")],
}
EDITS = (NAME_ENTRY_SCORE, LONGER_ENDING, HIDDEN_ITEMS, OBJECT_DETAILS, KNOCK_FAR_OBJECTS, FOUR_DEMOS, BONUS_DETAILS, OPEN_BOSSES, BOSS_BALANCE, BOSS_POINTS, KNOCK_FAR, STRAIGHT_HATS, NO_WANDERING_ZOMBIE, ENEMY_BALANCE, ENEMY_POINTS, PLAYER_BALANCE,
         VITAL_BONUS)
TABLES = {
    "boss_balance": (2, [
        "football_player_attack_delays_by_players", "football_player_beaten_vitality", "football_player_gauge_healths", "krusty_balloon_hit_boxes",
        "krusty_balloon_hit_limits_by_players", "stage_3_boss_beaten_vitality", "stage_3_boss_follow_up_chances_by_players",
        "stage_3_boss_slow_attack_chances_by_players", "stage_7_boss_hit_boxes", "stage_7_boss_quick_attack_chances_by_players",
        "stage_8_boss_invulnerable_times_by_players", "stage_8_boss_run_skip_attack_chances_by_players", "burns_robot_held_part_times",
        "burns_robot_quick_attack_chances", "burns_robot_hit_boxes", "boss_ball_land_box", "dreamland_boss_vitality_level_rows", "dreamland_boss_leap_heights",
        "boss_ball_object_setup", "boss_ball_trail_object_setup", "dreamland_boss_shadow_object_setup",
        "wrestler_guard_chances_by_players", "wrestler_jump_chances_by_rank", "wrestler_quick_attack_chances_by_players", "wrestler_speeds_by_rank"]),
    "open_bosses": (2, ["stage_7_boss_guard_chances_by_players"]),
    "enemy_balance": (2, [
        "animation_sets", "animation_sets_high",
        "goon_behaviour", "goon_close_grabber_set_up_enemy_behaviour", "goon_striker_set_up_enemy_behaviour", "goon_keeps_away_set_up_enemy_behaviour",
        "hat_goon_brawler_set_up_enemy_behaviour", "goon_bomb_burst_box", "fat_goon_behaviour", "fat_goon_grabber_setup_enemy_behaviour",
        "fat_goon_jumper_setup_enemy_behaviour", "mallet_goon_setup_enemy_behaviour", "robot_behaviour", "robot_actions_after_hit", "robot_status_after_hit",
        "goon_strike_waits_by_players", "shovel_goon_near_strike_waits_by_players", "shovel_goon_far_strike_waits_by_players",
        "fat_goon_strike_waits_by_players", "ninja_attack_delays_by_players", "unused_goon_waits_by_rank", "enemy_waves_end_enemies",
        "enemy_wave_spawn_lists", "enemy_waves_next_wave_enemies", "knight_entrances"]),
    "score_by_enemy": (2, [
        "score_additions", "bomb_goon_setup", "hat_goon_setup", "umbrella_goon_setup", "shovel_goon_setup", "fat_goon_object_setup",
        "fat_goon_base_object_setup", "police_car_setup", "fireman_goon_object_setup", "teacup_goon_setup", "one_eared_rabbit_setup",
        "clown_on_ball_setup", "unused_homer_object_setup", "wandering_zombie_object_setup", "zombie_object_setup", "ghost_on_rope_object_setup",
        "grabbing_zombie_object_setup", "lumberjack_object_setup", "gorilla_object_setup", "knight_object_setup", "cloud_devil_object_setup",
        "spark_shot_object_setup", "belly_dancer_thrower_object_setup", "walking_woman_in_apron_object_setup", "moe_object_setup",
        "belly_dancer_watcher_object_setup", "barney_bystander_object_setup", "woman_in_green_carrier_object_setup", "ninja_object_setup",
        "robot_object_setup", "donut_object_setup", "flying_saxophone_object_setup", "flying_saxophone_shot_object_setup", "dreamland_boss_object_setup"]),
    "knock_far": (2, ["hit_animations", "obstacle_smash_box", "timed_throwable_fall_box"]),
    "longer_ending": (2, ["animation_sets", "animation_sets_high", "stage_8_end_crowd_records"]),
    "player_balance": (2, ["animation_sets", "animation_sets_high", "player_state_classes", "carry_offsets_walking"]),
    "hidden_items": (2, [
        "food_jump_out_start_table",
        "animation_sets", "animation_sets_high",
        "spawn_list_places", "cemetery_obstacle_food", "obstacle_heights",
        "released_item_records", "released_item_pickup_parameters", "hidden_item_uses_sparks", "scenery_item_object_setup",
        "hidden_item_released_child", "scenery_dropper_popped_foods", "scenery_dropper_released_obstacle", "popped_food_object_setup",
        "popped_food_animations", "bomb_setup", "bomb_explosion_box", "bomb_blast_box",
        "food_rock_object_setup", "food_rock_thrown_box", "food_rock_released_food", "tossed_obstacle_food_child_object",
        "platform_scenery_launch_child_object", "food_set_hit_kind_box", "stage_8_boss_defeat_blast_child_object", "stage_8_boss_defeat_blast_child_object_2"]),
    # (the kid in sunglasses has a box that nothing touches)
    "object_details": (2, [
        "animation_sets", "animation_sets_high", "burns_robot_animations",
        "food_jump_out_start_table", "food_jump_out_setup", "food_setup", "car_doors_setup", "rising_scenery_setup", "rabbit_setup",
        "kid_in_sunglasses_setup", "woman_in_apron_setup"]),
    # (the seats' colours and the demos of two are in these too)
    "hidden_items+choose_character": (2, ["palette_sets", "palette_sets_high"]),
    "bonus_details": (2, ["bonus_result_box_tiles", "bonus_results_hop_speeds", "bonus_time_box_rows", "bonus_time_box_tiles", "bonus_time_text"]),
    "bonus_details+choose_character": (2, ["palette_effects"]),
    "four_demos+choose_character": (2, ["demos", "game_texts"]),
    "vital_bonus": (2, ["pickup_vitality", "food_hit_kinds", "food_move_choices", "story_scripts", "vital_bonus_box_tiles"]),
}
NEW_TABLES = {
    "stage_8_end_crowd_records": ("struct stage_8_end_crowd_record", "the seven more who come to the reunion"),
    "vital_bonus_box_tiles": ("uint8_t", "the tiles of a player's box as the health left is counted, 7 a row"),
    "bonus_time_box_rows": ("uint8_t", "how many rows the box of the time left has, in a bonus's results"),
    "bonus_time_box_tiles": ("uint8_t", "its tiles, 8 a row"),
    "bonus_time_text": ("uint8_t", "what is beside the bonuses' timer: print_big_text"),
    "stage_7_boss_guard_chances_by_players": ("uint8_t", "chances in 256 that the boss of stage 7 can not be hurt as it attacks at once, by the players less one"),
    "released_item_records": ("struct released_item_record", "what a released item is as it falls and what it turns into, by its number"),
    "released_item_pickup_parameters": ("uint8_t", "the parameter of what a released item turns into, by its number"),
    "hidden_item_uses_sparks": ("uint8_t", "not 0 for the hidden items that are not seen, by their number"),
    "scenery_item_object_setup": ("struct object_setup", "the setup of what the scenery hides and lets out"),
    "hidden_item_released_child": ("struct child_object", "the item that a hidden one lets out"),
    "scenery_dropper_popped_foods": ("struct child_object", "the foods a dropper lets out: two high ones, two low ones"),
    "scenery_dropper_released_obstacle": ("struct child_object", "the obstacle a dropper lets out"),
    "popped_food_object_setup": ("struct object_setup", "the setup of a food that appears in the air"),
    "popped_food_animations": ("uint8_t", "the food that one in the air is, by its parameter"),
    "bomb_setup": ("struct object_setup", "the setup of a bomb that lies in the stage"),
    "bomb_explosion_box": ("struct hit_box", "the hit box of a bomb's explosion"),
    "bomb_blast_box": ("struct hit_box", "the hit box of its blast, all around"),
    "food_rock_object_setup": ("struct object_setup", "the setup of a rock with food"),
    "food_rock_thrown_box": ("struct hit_box", "its hit box as it is thrown"),
    "food_rock_released_food": ("struct child_object", "the food it lets out"),
    "tossed_obstacle_food_child_object": ("struct child_object", "the food that an obstacle lets out as it breaks"),
    "platform_scenery_launch_child_object": ("struct child_object", "the item that a platform lets out as it is sent flying"),
    "food_set_hit_kind_box": ("struct hit_box", "the hit box of the two foods that only the hidden items are"),
    "stage_8_boss_defeat_blast_child_object": ("struct child_object", "one of the foods that stage 8's boss lets out, beaten"),
    "stage_8_boss_defeat_blast_child_object_2": ("struct child_object", "... and the other"),
    "food_jump_out_start_table": ("int16_t", "the speeds in depth of food that jumps out"),
    "timed_throwable_fall_box": ("struct hit_box", "the hit box of a timed throwable that falls"),
}
NEW_RECORDS = {
    "stage_8_end_crowd_record": ([("uint8_t", "kind", "what it is"), ("uint8_t", "animation", "its animation as it walks in"),
                                  ("uint8_t", "resting_animation", "its animation once it stands"), ("uint16_t", "x_offset", "its place from the spot they meet at"),
                                  ("uint16_t", "y_offset", "its depth from it"), ("uint8_t", "wait", "the frames before it walks"),
                                  ("uint8_t", "walk_frames", "the frames it walks")], "one more who comes to the reunion"),
    "released_item_record": ([("uint8_t", "kind", "its kind as it falls"), ("uint8_t", "animation", "its animation then"),
                              ("int8_t", "landed_type", "the type of object it turns into where it lands"),
                              ("uint8_t", "attributes", "its sprites' colour and priority")], "an item that something hit lets out"),
}
