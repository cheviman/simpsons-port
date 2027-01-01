# license:BSD-3-Clause
# copyright-holders:Sebastian Toyos
"""
Name:        plain_rules/wholes.py
Description: what only the game can tell decompiler/wholes.py
Version:     0.1.0
Created:     31-12-2026
Modified:    31-12-2026
Author:      Sebastian Toyos
"""
import runpy
from pathlib import Path

# who runs which objects, as the pass before this one has it
MASKS = runpy.run_path(str(Path(__file__).with_name("masks.py")))
ENTRIES, RUNS, FRESH, UNLISTED, PUTS, STEPS = (MASKS[one] for one in ("ENTRIES", "RUNS", "FRESH", "UNLISTED", "PUTS", "STEPS"))
HEADERS = runpy.run_path(str(Path(__file__).with_name("casts.py")))["HEADERS"]

SPEEDS = r"(_speed|_speed_\w|rise)$"

CLEARED = "its object has just been given out, cleared (take_free_object), and this is the first thing it does"
SCENE = "the scene's objects are all cleared before it starts, and nothing has moved this one yet"
JUMPS = "a boss's fastest jump is of 9 pixels a frame, 3/8 less each frame: 108 pixels, over a floor of 120 at the most"
HOLDS = {
    "bonus_1_put_players: HIGH_BYTE(balloon->bonus_1.width_zoom) = 0xB0u": SCENE,
    "bonus_1_put_players: HIGH_BYTE(balloon->bonus_1.height_zoom) = 0xB0u": SCENE,
    "bonus_2_put_player: LOW_BYTE(player->y) = 0xC0u": SCENE,
    "bonus_2_put_player: LOW_BYTE(AFTER(player, 22)->y) = 0x90u": SCENE,
    "bonus_2_put_player: LOW_BYTE(AFTER(player, 22)->z) = 0x30u": SCENE,
    "cloud_devil_setup: HIGH_BYTE(object->cloud_devil.heading) = cloud_devil_headings[variant]": CLEARED,
    "flying_saxophone_setup: HIGH_BYTE(object->flying_saxophone.heading) = flying_saxophone_headings[variant]": CLEARED,
    "robot_piece_setup: HIGH_BYTE(object->z_speed) = piece->rise": CLEARED,
    "bear_part: HIGH_BYTE(object->y_speed) = flight_record->speed_y": "a piece of the cage has no speed until it flies, here",
    "bear_part: HIGH_BYTE(object->z_speed) = flight_record->speed_z": "a piece of the cage has no speed until it flies, here",
    "food_jump_out_bounce: HIGH_BYTE(object->z_speed) = object->food_jump_out.bounces_left << 1": "it has just landed, and land_if_falling leaves it no speed then",
    "stage_3_boss_reach_partner: LOW_BYTE(partner_2->z) = 0x7u": JUMPS,
    "stage_3_boss_knock_away: LOW_BYTE(boss->z) = 0x1u": JUMPS,
    "stage_3_boss_attack: LOW_BYTE(object->z)++": JUMPS,
    "stage_8_boss_keep_away: LOW_BYTE(boss->z)++": JUMPS,
    "football_player_check_hit: LOW_BYTE(object->z)++": JUMPS,
    "enemy_sent_flying_step: LOW_BYTE(object->z)++": "a pixel a frame for 32 frames at the most, over a floor of 120 and a jump of 64",
    "unused_take_floor_height_and_priority: LOW_BYTE(object->floor_z) = (floor_cell & 0xFu) << 3": "nothing calls it, and of all the objects only a goon's hat has more than a byte there",
}
FRACTION = "the original puts the whole pixels and leaves the fraction it had"
KEPT = {
    "bonus_2_end_pose: HIGH_BYTE(player->bonus_2.level) = 0x5Cu": FRACTION,
    "bonus_results_animate: HIGH_BYTE(box->z_speed) = z_speed": FRACTION,
    "bonus_results_animate: HIGH_BYTE(AFTER(box, 1)->z_speed) = z_speed": FRACTION,
    "boulder_bounce: HIGH_BYTE(object->z_speed) = 0xFCu": FRACTION,
    "boulder_fall_away: HIGH_BYTE(object->z_speed) = 0xFCu": FRACTION,
    "dreamland_boss_fall: HIGH_BYTE(object->z_speed) = 0xF0u": FRACTION,
    "cap_fall_and_land: HIGH_BYTE(object->z_speed) = 0xF8u": FRACTION,
    "player_bounce_away: HIGH_BYTE(player->x_speed) = 0xFCu": FRACTION,
    "burns_debris_bounce: HIGH_BYTE(debris->x_speed) = -(debris->x_speed >> 8)": FRACTION,
    "burns_debris_bounce: HIGH_BYTE(debris->z_speed) = (int8_t)-(debris->z_speed >> 8) >> 1": FRACTION,
    "food_jump_out_start: LOW_BYTE(object->x_speed) = half_roll": "the original changes the fraction by chance and leaves the whole pixels",
    "goon_hat_floor_priority: HIGH_BYTE(object->floor_z) = (cell & 0xFu) << 3": "the original's own fault: the height goes in the high byte, where nothing reads it",
}
# what counts bits or fields and no number: a shift of it stays one
BITS = r"bit|playing|_loads|ranges_left|rescuer|reunion_player\b|slots|shadow_player|digit|coin|seconds|points|priority|up_down|status|flags|quarter_wave"
SLOT = """slot_{0}_credit_count = ram.slot_{1}credits;
credits_high = slot_{0}_credit_count >> 8;
if (slot_{0}_credit_count == 0u)
{{
{2}
}}"""
NO_CREDITS = "attract_run_scene();\nreturn;"
LINES = {
    "gauge_draw_steps": [(
        "steps_before = gauge_steps; gauge_steps = steps_before - 8u; if (steps_before < 8u) gauge_steps = 0u;",
        "if (gauge_steps < 8u) gauge_steps = 0u; else gauge_steps -= 8u;", "less than a tile's is none")],
    "obstacle_throw": [(
        "if ((uint8_t)object->z <= ((floor_at_offset(object, 0u) & 0xFu) << 3)) { object->x_speed = 0; object->state = OBJECT_BEATEN; return; }",
        "if (object->z <= FLOOR_HEIGHT(floor_at_offset(object, 0u))) { object->x_speed = 0; object->state = OBJECT_BEATEN; return; }",
        "it is thrown up from a floor, and comes down to one", "object->z >= 0 && object->z <= 0xFF")],
    "gauges_count_delays": [(
        """player_index = 0u;
        player_counter = 0u;
        do
        {
            gauge_counters = gauge_player_counters_of(gauge_player_records[player_index]);
            if (gauge_counters->gauge_delay != 0u)
                gauge_counters->gauge_delay--;
            player_counter++;
            player_index = player_counter;
        } while (player_index != 4u);""",
        """for (player_index = 0u; player_index != 4u; player_index++)
        {
            gauge_counters = gauge_player_counters_of(gauge_player_records[player_index]);
            if (gauge_counters->gauge_delay != 0u)
                gauge_counters->gauge_delay--;
        }""", "the number of the player, in two registers")],
    "continue_draw_count": [(
        """seconds = ram.continue_seconds;
        seconds_bcd = seconds;
        seconds >>= 4;
        picture = continue_digit_pictures[seconds];
        tens_or_blank = seconds;
        if (tens_or_blank == 0u)
            tens_or_blank = 0x80u;
        gauges_put_picture(TEXT_AT(24, 16), picture, (tens_or_blank & 0x80u) != 0u);
        picture = continue_digit_pictures[seconds_bcd & 0xFu];
        gauges_put_picture(TEXT_AT(32, 16), picture, false);""",
        """seconds = ram.continue_seconds;
        gauges_put_picture(TEXT_AT(24, 16), continue_digit_pictures[seconds >> 4], seconds >> 4 == 0u);
        gauges_put_picture(TEXT_AT(32, 16), continue_digit_pictures[seconds & 0xFu], false);""",
        "two decimal digits, and no 0 at the front: the tens are up to 15")],
    "request_palette_effect_in_slot": [(
        """request = (job_kind << 8) | effect_low;
        ram.palette_request_word = request;""",
        "ram.palette_request_word = (job_kind << 8) | (request & 0xFFu);", "the request's low byte")],
    "bonus_2_player": [(
        "LOW_BYTE(player->target_dy) = controls;", "player->player.controls_pressed = controls;", "the byte's own name"), (
        "player->target_dy &= 0xFF00u;", "player->player.controls_pressed = 0u;", "the same"), (
        "LOW_BYTE(player->target_dy) = 0x10u;", "player->player.controls_pressed = BUTTON_ATTACK;", "the same, and the button's")],
    "rescued_maggie_sound": [(
        """if (phase_then_sound == 0u)
        {
            state = 0x4500u;
            phase_then_sound = 0x45u;
            queue_sound(state);
        }
        return (state & 0xFFu) | (phase_then_sound << 8);""",
        """if (phase_then_sound == 0u)
        {
            queue_sound(SOUND_MAGGIE);
            return SOUND_MAGGIE;
        }
        return (phase_then_sound << 8) | (state & 0xFFu);""", "what the register was left with, which rescued_maggie_finish keeps: the sound, or the frame and what there was")],
    "boulder_bounce": [(
        "object->floor_z &= 0xFF00u;", "object->floor_z = 0u;", "the low byte cleared: no floor", "HIGH_BYTE(object->floor_z) == 0u")],
    "car_doors_shake": [(
        "object->z &= 0xFF00u;", "object->z = 0u;", "the low byte cleared: a door shakes between 0 and 1", "HIGH_BYTE(object->z) == 0u")],
    "car_doors_shake_and_unload": [(
        "object->z &= 0xFF00u;", "object->z = 0u;", "the same", "HIGH_BYTE(object->z) == 0u")],
    "print_game_text": [(
        """text_offset = text_number << 1;
        text_entry_offset = text_offset & 0x7Fu;
        text = game_texts[text_entry_offset / 2];""",
        "text = game_texts[text_number & 0x3Fu];", "twice the number in seven bits, and the half of it")],
    "player_team_thrown": [(
        """x_speed = 8u;
        player->attributes ^= OBJECT_FACES_LEFT;
        if ((player->attributes & OBJECT_FACES_LEFT) != 0u)
            x_speed = -x_speed;
        HIGH_BYTE(player->x_speed) = x_speed;""",
        """player->attributes ^= OBJECT_FACES_LEFT;
        if ((player->attributes & OBJECT_FACES_LEFT) != 0u)
            player->x_speed = -PIXELS(8);
        else
            player->x_speed = PIXELS(8);""", "the lines above go back where it has a speed", "player->x_speed == 0")],
    "player_stand_jump": [(
        """weapon_effect = (player->player.held << 8) | 0x80u;
        if (!player_start_effect(weapon_effect >> 8u, weapon_effect, player, 10u))
        {
            set_held_object(player, NO_OBJECT);
            player_set_move_on_floor(weapon_effect, player, PLAYER_THROW_WEAPON_AWAY, ANIMATION_RESTART | 49u);
            return;
        }""",
        """uint8_t weapon = player->player.held;
        if (!player_start_effect(weapon, ANIMATION_RESTART, player, 10u))
        {
            set_held_object(player, NO_OBJECT);
            player_set_move_on_floor((weapon << 8) | ANIMATION_RESTART, player, PLAYER_THROW_WEAPON_AWAY, ANIMATION_RESTART | 49u);
            return;
        }""", "the kind and the animation of what flies, each on its own")],
    "player_show_balloon": [(
        "LOW_BYTE(AFTER(player, 1)->player.held) = balloon_kind;", "AFTER(player, 1)->second_sprite.balloon = balloon_kind;", "the byte's own name")],
    "player_second_sprite_start_balloon": [(
        "balloon = AFTER(player, 1)->player.held;", "balloon = AFTER(player, 1)->second_sprite.balloon;", "the byte's own name")],
    "player_pick_up_weapon": [(
        "HIGH_BYTE(AFTER(player, 1)->player.held) = 0x14u;", "AFTER(player, 1)->second_sprite.weapon_uses = 20u;", "the byte's own name")],
    "player_stand_attack": [(
        "HIGH_BYTE(AFTER(player, 1)->player.held) = 0x14u;", "AFTER(player, 1)->second_sprite.weapon_uses = 20u;", "the byte's own name")],
    "player_slingshot_shot": [(
        """weapon_uses = AFTER(player, 1)->player.held >> 8;
        AFTER(player, 1)->player.held -= 0x100u;
        if (weapon_uses == 1u)
            set_held_object(player, NO_OBJECT);""",
        """if (--AFTER(player, 1)->second_sprite.weapon_uses == 0u)
            set_held_object(player, NO_OBJECT);""", "one use less, and it is seen after it whether it was the last")],
    "dreamland_scroll": [(
        """moved_layer_a_y = ((ram.layer_a_scroll_y << 8) | ram.layer_a_scroll_y_fraction) + PIXELS(1);
        layer_a_scroll_y_halfword = (uint16_t)moved_layer_a_y;
        LOW_BYTE(ram.layer_a_scroll_y) = layer_a_scroll_y_halfword >> 8;
        ram.layer_a_scroll_y_fraction = layer_a_scroll_y_halfword;
        HIGH_BYTE(ram.layer_a_scroll_y) = (moved_layer_a_y >> 16) & 1u;""",
        """moved_layer_a_y = ((ram.layer_a_scroll_y << 8) | ram.layer_a_scroll_y_fraction) + PIXELS(1);
        ram.layer_a_scroll_y = (moved_layer_a_y >> 8) & 0x1FFu;
        ram.layer_a_scroll_y_fraction = moved_layer_a_y;""",
        "a layer has 512 lines: its place is the nine bits over the fraction")],
    "bonus_show_go": [(
        """type = (((uint8_t)OBJECT_NUMBER(30)->type << 8) | OBJECT_NUMBER(30)->state);
        if (type == 0u)
            return;
        if (type == 160u)
            queue_sound(VOICE_GO);
        type_2 = (((uint8_t)object->type << 8) | object->state);
        type_halfword = type_2 - 1u;
        object->type = type_halfword >> 8;
        object->state = type_halfword;
        if (type_2 != 1u)
        {
            object->x = 232u;
            object->y = 284;
            object->kind = KIND_SCREEN_PIECES;
            object->animation = ANIMATION_RESTART | 7u;
            return;
        }""",
        """if (object->state == 0u)
            return;
        if (object->state == 160u)
            queue_sound(VOICE_GO);
        object->state--;
        if (object->state != 0u)
        {
            object->x = 232u;
            object->y = 284;
            object->kind = KIND_SCREEN_PIECES;
            object->animation = ANIMATION_RESTART | 7u;
            return;
        }""",
        "the frames left, 160 at the most: the type over them is 0", "OBJECT_NUMBER(30)->type == 0")],
    "bonus_results_show_place": [(
        """kind = ram.placed_sign;
        box->kind = kind >> 8;
        box->animation = kind;
        kind_halfword = kind + 5u;
        AFTER(box, 1)->kind = kind_halfword >> 8;
        AFTER(box, 1)->animation = kind_halfword;""",
        """box->kind = ram.placed_kind;
        box->animation = ram.placed_animation;
        AFTER(box, 1)->kind = ram.placed_kind;
        AFTER(box, 1)->animation = ram.placed_animation + 5u;""",
        "the sign's kind and animation, and its text's, five animations further: the four signs are 11 to 14", "ram.placed_animation < 0xFB")],
    "bonus_1_blow": [(
        "scaled_box_size = konami_divx(0x4000u, object->zoom_x) * 0u; object->box_dx = scaled_box_size >> 8;",
        "object->box_dx = 0u;", "nothing times 0")],
    "attract": [(
        SLOT.format(1, "", SLOT.format(2, "2_", SLOT.format(3, "3_", SLOT.format(4, "4_", NO_CREDITS)))),
        """credit_count = ram.slot_credits;
        if (credit_count == 0u)
            credit_count = ram.slot_2_credits;
        if (credit_count == 0u)
            credit_count = ram.slot_3_credits;
        if (credit_count == 0u)
            credit_count = ram.slot_4_credits;
        if (credit_count == 0u)
        {
            attract_run_scene();
            return;
        }""", "the first slot with credits"), (
        """credit_count = ram.credits;
        credits_high = credit_count >> 8;""", "credit_count = ram.credits;", "its high byte is asked of the count itself"), (
        "ram.players_joined = credits_high;", "ram.players_joined = credit_count >> 8;", "the high byte of the count")],
    "bear_start_charge": [(
        """charge_speed = bear_charge_speeds_by_rank[ram.rank / 4];
        speed_low = charge_speed;
        speed_high = charge_speed >> 8;
        if ((object->attributes & OBJECT_FACES_LEFT) != 0u)
        {
            reversed_speed = 0u - charge_speed;
            speed_low = reversed_speed;
            speed_high = reversed_speed >> 8;
        }
        object->x_speed = (speed_high << 8) | speed_low;""",
        """object->x_speed = bear_charge_speeds_by_rank[ram.rank / 4];
        if ((object->attributes & OBJECT_FACES_LEFT) != 0u)
            object->x_speed = -object->x_speed;""", "a speed in two registers of a byte")],
    "bonus_2_level": [(
        """random_bits = ram.random_number;
        random_rolled_once = (random_bits << 1) | level_full;
        level_full = (random_bits & 0x80u) != 0u;
        random_bits = random_rolled_once;
        random_rolled_twice = (random_bits << 1) | level_full;
        level_full = (random_bits & 0x80u) != 0u;
        level_quarter = 16u;
        player->bonus_2.reaction = (((random_rolled_twice << 1) | level_full) & 3u) + 8u;""",
        """random_bits = ram.random_number;
        level_quarter = 16u;
        player->bonus_2.reaction = (random_bits >> 6) + 8u;""", "a random number turned through the carry to have its top two bits at the bottom"), (
        """player->bonus_2.level -= 8u;
        if ((player->bonus_2.level & 0x8000u) != 0u)
            player->bonus_2.level = 0u;""",
        """if (player->bonus_2.level < 8u)
            player->bonus_2.level = 0u;
        else
            player->bonus_2.level -= 8u;""", "it goes down to 0", "player->bonus_2.level < 0x8000u"), (
        """player->bonus_2.level -= 176u;
        if ((player->bonus_2.level & 0x8000u) != 0u)
        {
            player->bonus_2.level = 0u;
            player->bonus_2.quiet_frames = 0u;
        }""",
        """if (player->bonus_2.level < 176u)
        {
            player->bonus_2.level = 0u;
            player->bonus_2.quiet_frames = 0u;
        }
        else
            player->bonus_2.level -= 176u;""", "the same", "player->bonus_2.level < 0x8000u")],
    "boxes_overlap": [(
        """ram.box_distance = other->box_dy + other->y - ram.box_distance;
        if ((ram.box_distance & 0x8000u) != 0u)
            ram.box_distance = -ram.box_distance;""",
        """int16_t distance = other->box_dy + other->y - ram.box_distance;
        ram.box_distance = distance < 0 ? -distance : distance;""", "a distance is a number with a sign until it has none"), (
        """ram.box_distance = box_x - ram.box_distance;
        if ((ram.box_distance & 0x8000u) != 0u)
            ram.box_distance = -ram.box_distance;""",
        """distance = box_x - ram.box_distance;
        ram.box_distance = distance < 0 ? -distance : distance;""", "the same"), (
        """ram.box_distance = other->box_dz + other->z - ram.box_distance;
        if ((ram.box_distance & 0x8000u) != 0u)
            ram.box_distance = -ram.box_distance;""",
        """distance = other->box_dz + other->z - ram.box_distance;
        ram.box_distance = distance < 0 ? -distance : distance;""", "the same")],
    "request_white_flash": [(
        """flash_priorities = ram.white_flash_priorities;
        palette_job->flash.background_sprites_text = flash_priorities >> 8;
        palette_job->flash.layers_a_b = flash_priorities;""",
        """palette_job->flash.background_sprites_text = ram.white_flash_priorities_high;
        palette_job->flash.layers_a_b = ram.white_flash_priorities_low;""", "each byte by its name")],
    "bluebird_launch_fly": [(
        """parameter_or_timer = object->parameter;
        if (parameter_or_timer == 2u)
        {
            object->flags = OBJECT_SHOWN | OBJECT_ZOOMED | OBJECT_IN_AIR;
            parameter_or_timer = object->timer;
            if (parameter_or_timer >= 48u)
            {
                object->zoom_x += 3u;
                object->zoom_y = object->zoom_x;
                return;
            }
        }
        if (parameter_or_timer == 8u)
            object->animation = ANIMATION_RESTART | 2u;""",
        """if (object->parameter != 2u)
        {
            if (object->parameter == 8u)
                object->animation = ANIMATION_RESTART | 2u;
            return;
        }
        object->flags = OBJECT_SHOWN | OBJECT_ZOOMED | OBJECT_IN_AIR;
        if (object->timer >= 48u)
        {
            object->zoom_x += 3u;
            object->zoom_y = object->zoom_x;
        }
        else if (object->timer == 8u)
            object->animation = ANIMATION_RESTART | 2u;""", "the parameter and the timer in one register")],
    "wrestler_check_hit": [(
        """state_or_hit = state;
        if ((object->flags & OBJECT_WAS_HIT) != 0u)
        {
            state_or_hit = object->hit;
            if (state_or_hit != 0u && (object->hit & 0x80u) == 0u)
                state_or_hit = wrestler_take_hit(object);
        }
        return state_or_hit;""",
        """if ((object->flags & OBJECT_WAS_HIT) == 0u)
            return state;
        if (object->hit == 0u || (object->hit & 0x80u) != 0u)
            return object->hit;
        return wrestler_take_hit(object);""", "what each way leaves in a register")],
    "fat_goon_thrower_pick_up": [(
        """if (object->target_direction < TURN / 4 || object->target_direction >= TURN * 3 / 4)
            x_speed_high = 2u;
        else
            x_speed_high = -1;
        object->x_speed = x_speed_high << 8;""",
        """if (object->target_direction < TURN / 4 || object->target_direction >= TURN * 3 / 4)
            object->x_speed = PIXELS(2);
        else
            object->x_speed = -PIXELS(1);""", "whole pixels")],
    "player_team_go_on": [(
        """action = ((player->action << 8) | player->action_step);
        action_halfword = action - 1u;
        player->action = action_halfword >> 8;
        player->action_step = action_halfword;
        if (action != 1u)
        {
            player_take_touches(player);
            return;
        }""",
        """action = ((player->action << 8) | player->action_step) - 1u;
        player->action = action >> 8;
        player->action_step = action;
        if (action != 0u)
        {
            player_take_touches(player);
            return;
        }""", "a count of 16 bits over the two fields")],
    "player_knocked_up": [(
        """x_speed_high = player->x_speed >> 8;
        player->x_speed = 0;
        state_value = player->player.player_state;
        if (state_value == PLAYER_KNOCKED_UP)
        {
            place_x = player->x;
            if (place_x < 320 && place_x > 112)
            {
                state_value = player->x;
                if ((state_value & 1u) == PLAYER_STAND)
                {
                    player_end_state(player);
                    return;
                }
            }
        }
        if ((state_value & 2u) == PLAYER_STAND)
        {
            player_fall_down(player);
            return;
        }
        x_speed = PIXELS(4);
        if (x_speed_high == 0u)
        {
            player_fall_down(player);
            return;
        }
        if (x_speed_high < 0)
            x_speed = -PIXELS(4);
        player->x_speed = x_speed;
        time = 32;
        if (player->player.player_state != PLAYER_KNOCKED_UP_2)
            time = 8;
        player_set_floor_state(PLAYER_KNOCKED_FLYING, time, player, ANIMATION_RESTART | 83u);""",
        """x_speed = player->x_speed;
        player->x_speed = 0;
        place_x = player->x;
        if (player->player.player_state != PLAYER_KNOCKED_UP || place_x <= 112 || place_x >= 320)
        {
            player_fall_down(player);
            return;
        }
        if ((place_x & 1u) == 0u)
        {
            player_end_state(player);
            return;
        }
        if ((place_x & 2u) == 0u || x_speed >= 0 && x_speed < PIXELS(1))
        {
            player_fall_down(player);
            return;
        }
        player->x_speed = x_speed < 0 ? -PIXELS(4) : PIXELS(4);
        player_set_floor_state(PLAYER_KNOCKED_FLYING, 8, player, ANIMATION_RESTART | 83u);""",
        "where it falls is as good as a random number; the two states it is run for, 24 and 25, have no bit 1: the second always falls down",
        "player->player.player_state == PLAYER_KNOCKED_UP || player->player.player_state == PLAYER_KNOCKED_UP_2")],
    "scaled_sine_from_table": [(
        """if (walk_speed != 0u)
        {
            sine_2 = (sine * walk_speed) >> 8;
            walk_speed = sine * walk_speed;
            sine = sine_2;
        }
        heading = ((sine << 8) | walk_speed) >> 4;""",
        """if (walk_speed != 0u)
            heading = (sine * walk_speed) >> 4;
        else
            heading = sine << 4;""", "a product in two registers of a byte; a factor of 0 is one of 256")],
    "goon_keep_distance_check": [(
        """speed = 0x80u;
        if (object->target_direction >= TURN / 4)
            speed_sign = 0u;
        else
            speed_sign = 0xFFu;
        object->x_speed = (speed_sign << 8) | speed;""",
        """if (object->target_direction >= TURN / 4)
            object->x_speed = PIXELS(1) / 2;
        else
            object->x_speed = -PIXELS(1) / 2;""", "half a pixel a frame, its sign put on by hand")],
}
DROPS = {
    "test_open_page: (uint16_t)(text - text_start)": "how far a text is from its start: what is added to a number of 16 bits",
}
RANK = "rank_update stops it at 31"
FOUR = "there are four players"
BOMB = "a bomb is thrown at some pixels a frame, and each bounce takes a quarter"
BY_RANK = "football_player_speed_ranges_by_rank[ram.rank >> 1]"
# what a byte carries in its top bit, by the name of the field or of the parameter: (the mark, its value)
TOP_MARKS = {"animation": ("ANIMATION_RESTART", 0x80)}

WRITTEN = [
    # a speed downwards, which the processor compares without its sign
    ("dreamland_boss_fall", "(uint16_t)z_speed >> 8 < 240u", "z_speed < -PIXELS(16)", {}, "z_speed < 0", "it falls: the lines before are for one that rises"),
    ("boulder_bounce", "dropping_z_speed >= 0 || z_speed_high >= 252u", "dropping_z_speed >= -PIXELS(4)", {"z_speed_high": "dropping_z_speed >> 8"}),
    ("boulder_fall_away", "z_speed >= 0 || (uint16_t)z_speed >> 8 >= 252u", "z_speed >= -PIXELS(4)", {}),
    ("boulder_fall_away", "z < 0 && (uint16_t)z < 0xFF80", "z < -128", {}),
    (".*", "falling_z_speed >= 0 || (uint16_t)falling_z_speed >= 0xFC00", "falling_z_speed >= -PIXELS(4)", {}),
    # a bit that is the sign of a byte
    (".*", "(int8_t)ram.frame_count < 0", "(ram.frame_count & 0x80u) != 0u", {}),
    (".*", "(int8_t)ram.frame_count >= 0", "(ram.frame_count & 0x80u) == 0u", {}),
    (".*", "(uint8_t)ram.frame_count != 0u", "(ram.frame_count & 0xFFu) != 0u", {}),
    (".*", "(int8_t)((ram.target_left_bit ^ target->attributes) << 1) >= 0", "((ram.target_left_bit ^ target->attributes) & OBJECT_FACES_LEFT) == 0u", {}),
    (".*", "(int8_t)--hub->teacup_goon_ride.riders_out < 0", "(--hub->teacup_goon_ride.riders_out & 0x80u) != 0u", {}),
    # a sum that goes past the most its byte or its word has
    (".*", "(uint8_t)(lives_before + lives_added) < lives_before", "lives_before + lives_added > 0xFF", {}),
    (".*", "life_lost <= (uint8_t)(life_lost + vitality_2)", "life_lost + vitality_2 <= 0xFF", {}),
    (".*", "(uint8_t)(old_zoom + 2u) < old_zoom", "old_zoom + 2u > 0xFFu", {}),
    (".*", "(uint8_t)(old_heading + 2u) < old_heading", "old_heading + 2u > 0xFFu", {}),
    (".*", "(uint8_t)(old_skip_wait + 1u) < old_skip_wait", "old_skip_wait == 0xFFu", {}),
    (".*", "scroll_y_read <= (uint16_t)(scroll_y_read + 3u)", "scroll_y_read + 3u <= 0xFFFFu", {}),
    # two halves of one sum
    ("camera_move_to_last_entry_x", "(((to_last_x >> 8) + 1u) << 8) | (uint8_t)to_last_x", "to_last_x + PIXELS(1)", {}),
    ("camera_scale_double", "(uint32_t)ram.camera_scaled_move << 1", "ram.camera_scaled_move * 2", {}),
    (".*", "((uint8_t)shake->pixels << 8) | shake->fraction", "PIXELS(shake->pixels) + shake->fraction", {}),
    ("move_objects", "(uint8_t)ram.camera_move_x << 8", "PIXELS(ram.camera_move_x)", {}),
    ("move_objects", "(uint8_t)ram.camera_move_y << 8", "PIXELS(ram.camera_move_y)", {}),
    (".*", "(((map_word >> 8) & 3u) << 8) | (uint8_t)map_word", "map_word & 0x3FFu", {}),
    (".*", "(wrapped << 8) | (uint8_t)next_scroll", "(wrapped << 8) | (next_scroll & 0xFFu)", {}),
    (".*_sweep", "(heading_whole << 8) | (uint8_t)heading_down", "heading_down & 0xFFFu", {"heading_whole": "(heading_down >> 8) & 0xFu"}),
    (".*_sweep", "(heading_whole << 8) | (uint8_t)heading_up", "heading_up & 0xFFFu", {"heading_whole": "(heading_up >> 8) & 0xFu"}),
    (".*", "((zoomed_product_x >> 16) << 8) | ((uint16_t)zoomed_product_x >> 8)", "zoomed_product_x >> 8", {}),
    (".*", "(uint8_t)ram.entry_score >> 4", "(ram.entry_score >> 4) & 0xFu", {}),
    # a count that is far from the sign of its byte
    # a byte that was compared with a sign
    ("bear_break_out", "(int8_t)wait_left > 75", "wait_left > 75u && wait_left < 0x80u", {}),
    ("bear_break_out", "(int8_t)wait_left < 75", "wait_left != 75u", {}, "wait_left <= 75u || wait_left >= 0x80u", "the line before returns for the others"),
    ("bear_stomp", "(int8_t)object->vitality < 32", "object->vitality < 32u || object->vitality >= 0x80u", {}),
    ("player_attack_walking", "(int8_t)(player->animation & ~ANIMATION_RESTART)", "player->animation & ~ANIMATION_RESTART", {}),
    ("bear_knocked_down", "(int8_t)ram.rank", "ram.rank", {}, "ram.rank <= 31u", RANK),
    ("football_line_piece", "(int8_t)ram.object_group_count", "ram.object_group_count", {}, "ram.object_group_count <= 7u", "it stops at 7, on this line"),
    ("bonus_2_contest", "(int8_t)state_number", "state_number", {}, "state_number < 8u", "the bonus stage has eight states"),
    ("enemy_take_hit", "x_speed == 0u", "hitter->x_speed == 0", {"x_speed": "hitter->x_speed"}),
    ("enemy_take_hit", "(x_speed & 0x8000u) != 0u", "hitter->x_speed < 0", {"x_speed": "hitter->x_speed"}),
    ("stage_end_jumper_wait", "((jump_wait << 8) | player) + 0x3F28u", "player + 0x3F28u", {}, "jump_wait == 0u", "it has waited: more returns above"),
    ("attract_opening_zoom|attract_opening_end_start|attract_opening_end_scroll", "(action - 192u) >> 8", "(action - 192) >> 8", {}, "action >= 192u",
     "the title gets smaller until a quarter of its size, and is taken away there"),
    ("story_1_rise_slow_down", "speed_high != 0u", "ram.scene_layer_a_speed < 0 || ram.scene_layer_a_speed >= PIXELS(1)", {"speed_high": "ram.scene_layer_a_speed >> 8"}),
    ("player_steer", "x_speed_high & OBJECT_FACES_LEFT", "x_speed < 0 ? OBJECT_FACES_LEFT : 0u", {"x_speed_high": "x_speed >> 8"},
     "x_speed >= -0x4000 && x_speed < 0x4000", "it walks two pixels a frame at the most: player_walk_velocities has -512, 0 and 512"),
    ("stage_8_boss_next_random", "previous + seed->value + seed->value + seed->value + previous + 0x3711u", "seed->value * 5 + 0x3711u", {"previous": "seed->value"}),
    ("teacup_goon_keep_on_screen", "0xFF00u | random", "random - PIXELS(1)", {}),
    ("high_scores_print_entries", "(((digits_shifted & ~0xFFu) >> 8) & ~0xFu) != 0u", "(digits_shifted & 0xF000u) != 0u", {}),
    (r"\w+", "(object->parameter & 0x7Fu) >> 1", "(object->parameter & 0x7Fu) / 2", {}),
    (r"\w+", "(object->parameter << 1) | ANIMATION_RESTART", "(object->parameter * 2) | ANIMATION_RESTART", {}),
    (r"\w+", "(object->parameter & 1u) << 1", "(object->parameter & 1u) * 2", {}),
    (r"\w+", "(ram.frame_count & 0x1Fu) >> 1", "(ram.frame_count & 0x1Fu) / 2", {}),
    ("scripted_object", "(int16_t)object->x", "object_x", {}, "(int16_t)object->x == object_x",
     "it was read at the start, and floor_ahead, the one it calls until here, only looks at the floor under it"),
    ("bonus_2_level", "(int8_t)reaction", "reaction", {}, "reaction < 0x80u", "a step of the switches of bonus_2_not_full and bonus_2_full"),
    ("burns_robot_lob_end", "(int8_t)++robot->burns_robot.bombs_lobbed < 3", "++robot->burns_robot.bombs_lobbed < 3u", {},
     "robot->burns_robot.bombs_lobbed < 0x7Fu", "burns_robot_start_attack puts it back to 0, and past 3 it lobs no more"),
    ("player_stand_attack", "(int8_t)kind <= 5 || (int8_t)kind >= 9", "kind <= 5 || kind >= 9", {}),      # (the same for the 256 values: a kind of 0x80 or more is picked up in stage 5, and both say yes)
    ("player_lose_life", "(int8_t)(timer_value - 30u) >= 0 && timer_value < 80", "timer_value >= 30 && timer_value < 80", {},
     "timer_value >= 0", "it counts down from 120 at the most, and returned above at 0"),
    # a number cut to a byte that it fits in
    ("bear_stomp", "(uint8_t)(ram.rank << 3)", "ram.rank << 3", {}, "ram.rank <= 31u", RANK),
    ("stage_3_boss_update", "(uint8_t)(100u - ram.rank - ram.rank)", "100 - ram.rank * 2", {}, "ram.rank <= 31u", RANK),
    ("football_player_run", "(uint8_t)(((255u - object->vitality) >> 1) + " + BY_RANK + ")", "((255 - object->vitality) >> 1) + " + BY_RANK, {},
     f"object->vitality <= 160u && {BY_RANK} >= -42 && {BY_RANK} <= 42",
     "it starts at 160, and is beaten before a blow could take it under 0; the table goes from -42 to 42, and 30 is after it"),
    ("platform_scenery_press", "(uint8_t)(ram.stage_player_count << 1)", "ram.stage_player_count * 2", {}, "ram.stage_player_count <= 4u", FOUR),
    ("stage_7_boss_order_ninjas", "((uint8_t)(ram.player_count - 1u) >> 1) + 1u", "(ram.player_count + 1) / 2", {}, "ram.player_count >= 1u && ram.player_count <= 4u", FOUR),
    ("burns_robot_lob_end", "(uint8_t)(robot->burns_robot.form_base + robot->burns_robot.form_extra)", "robot->burns_robot.form_base + robot->burns_robot.form_extra", {},
     "robot->burns_robot.form_base <= 2u && robot->burns_robot.form_extra <= 2u", "the robot has three forms, and sheds each in up to two parts"),
    ("write_frame_sprites", "(uint8_t)(ram.frame_sprites_left + ram.draw_shadow_sprite) < 8u", "ram.frame_sprites_left + ram.draw_shadow_sprite < 8", {},
     "ram.frame_sprites_left <= 15u && ram.draw_shadow_sprite <= 1u", "the low four bits of a frame's first byte, and whether there is a shadow"),
    ("draw_object", "(int8_t)(object->frame << 2)", "object->frame * 4", {}, "object->frame < 32u", "no animation of the game has more frames"),
    ("boulder_start", "(uint8_t)object->boulder.wait_count", "object->parameter", {"object->boulder.wait_count": "object->parameter"}),
    ("story_actor_waits", "(uint8_t)(awaited_height - 1u)", "awaited_height - 1u", {}, "awaited_height != 0u", "it is only done where it is not 0"),
    ("enemy_choose_target_again", "(uint8_t)target_player->player.attackers", "target_player->player.attackers", {}, "target_player->player.attackers >= 0",
     "a count of those that attack a player: each one adds itself, and where one less would be under 0 it is 0"),
    ("enemy_find_attack_range", "(uint8_t)object->target_dy", "object->target_dy", {}, "object->target_dy <= 0xFFu", "more returns above"),
    ("enemy_target_nearest_player", "(uint16_t)distance", "distance", {}, "distance >= 0", "the two are in the stage: no farther than some hundreds of pixels each way"),
    ("cemetery_scroll_up", "(uint16_t)ram.cemetery_scroll_speed", "ram.cemetery_scroll_speed", {}, "ram.cemetery_scroll_speed >= 0",
     "it goes up from 0 to 9 / 16 of a pixel and down again, and stops at the top before it is 0"),
    ("stage_8_start_descend", "(uint16_t)descent_speed", "descent_speed", {}, "descent_speed >= 9", "it is 9 where it was less"),
    ("player_start_jump_in", "(uint8_t)ram.entry_floor_height", "ram.entry_floor_height", {}, "ram.entry_floor_height >= 0", "a floor's height, 120 at the most"),
    ("ninja_leap_find_floor", "(uint8_t)object->z", "object->z", {}, "object->z >= 0 && object->z <= 0xFF", "it is over a floor, and no more than a leap over it"),
    ("goon_run_through", "(uint8_t)object->target_dx", "object->target_dx", {}, "object->target_dx <= 0xFFu", "it runs through a player that is near"),
    ("player_pick_up_weapon", "(uint8_t)(player->hit + 0x10u)", "player->hit - 0xF0u", {}, "player->hit >= 0xF0u", "a weapon touches with 0xF0 and its number"),
    ("player_take_team_offer", "(uint8_t)(other->hit + 0x80u) != player->kind", "other->hit != 0x80u + player->kind", {}, "player->kind < 4u", "one of the four players"),
    ("player_take_team_offer|player_team_set_animation|player_team_start_attack", "(uint8_t)player->player.team_move_number", "player->player.team_move_number", {},
     "player->player.team_move_number >= 0", "the number of a move, from the table of the moves"),
    ("player_team_fall", "(int8_t)-(bounce_up_speed >> 8)", "-(bounce_up_speed >> 8)", {}, "bounce_up_speed > 0", "it fell, and goes up"),
    ("player_show_hurt_spark", "(int8_t)player->box_dz", "player->box_dz", {}, "player->box_dz < 0x80u", "a player's hit box is over its feet"),
    ("burns_debris_bounce", "(int8_t)-(debris->z_speed >> 8)", "-(debris->z_speed >> 8)", {}, "debris->z_speed >= -0x7F00", "nothing falls that fast"),
    ("stage_8_boss_bomb_fly", "(int16_t)(bomb->x_speed * 2u + bomb->x_speed)", "bomb->x_speed * 3", {}, "bomb->x_speed >= -0x2AAA && bomb->x_speed <= 0x2AAA", BOMB),
    ("stage_8_boss_bomb_fly", "(int16_t)(bomb->y_speed * 2u + bomb->y_speed)", "bomb->y_speed * 3", {}, "bomb->y_speed >= -0x2AAA && bomb->y_speed <= 0x2AAA", BOMB),
    # a number doubled for a table's entries
    ("player_set_animation", "(int8_t)(animation_offset + player->kind + player->kind) / 2", "animation_offset / 2 + player->kind", {},
     "animation_offset < 0x78u && (animation_offset & 7u) == 0u && player->kind < 4u", "eight for each kind of what is held, and one of the four players"),
    # two bytes that are one number
    ("bear_break_out", "(saved_place_high << 8) | ((uint8_t)cell_place & tile_colour_at(TEXT_AT(0, 3)))", "cell_place & (0xFF00u | tile_colour_at(TEXT_AT(0, 3)))",
     {"saved_place_high": "cell_place >> 8"}),
    ("football_player_turn_at_edges", "((object->x << 8) | object->x_fraction) + ((speed_sign << 16) | (uint16_t)object->x_speed)",
     "PIXELS(object->x) + object->x_fraction + object->x_speed", {"speed_sign": "object->x_speed >> 16"}),
    ("football_player_turn_at_edges", "(((uint16_t)object->y << 8) | object->y_fraction) + ((y_speed_sign << 16) | (uint16_t)object->y_speed)",
     "PIXELS(object->y) + object->y_fraction + object->y_speed", {"y_speed_sign": "object->y_speed >> 16"}),
    ("floor_cell_at", "((ram.floor_offset_x_sign << 16) | (uint16_t)x_offset_read) + ((object->x << 8) | object->x_fraction)",
     "PIXELS(object->x) + object->x_fraction + x_offset_read", {}, "ram.floor_offset_x_sign == (x_offset_read < 0 ? 0xFFu : 0u)", "the lines before put it so"),
    ("floor_cell_at", "((ram.floor_offset_y_sign << 16) | (uint16_t)y_offset_read) + (((uint16_t)object->y << 8) | object->y_fraction)",
     "PIXELS(object->y) + object->y_fraction + y_offset_read", {}, "ram.floor_offset_y_sign == (y_offset_read < 0 ? 0xFFu : 0u)", "the lines before put it so"),
    # the processor's division, which gives 0 for one by 0
    ("bonus_1_blow", "konami_divx(0x4000u, object->zoom_x)", "0x4000u / object->zoom_x", {}, "object->zoom_x != 0u", "a balloon starts at 0xB0"),
    ("direction_by_x_distance", "konami_divx(ram.direction_dx, ram.direction_dy_low)", "ram.direction_dx / ram.direction_dy_low", {}, "ram.direction_dy_low != 0u",
     "dy is the greater of the two, shifted right until it fits in a byte: its top bit is still there"),
    ("direction_by_x_distance", "konami_divx(ram.direction_dy, ram.direction_dx_low)", "ram.direction_dx_low == 0u ? 0u : ram.direction_dy / ram.direction_dx_low", {}),
    ("gauge_draw_health", "konami_divx(division, 0x28u)", "division / 0x28u", {}),
    ("test_choose_setting_run", "(uint8_t)konami_divx((int8_t)test_menu_cursor_variable()->value, 3u)", "test_menu_cursor_variable()->value / 3u", {},
     "test_menu_cursor_variable()->value < 0x80u", "a line of a page"),
    ("test_options_open", "(int8_t)(setting_byte_2 << 1) / 2", "setting_byte_2", {}, "setting_byte_2 < 0x40u", "one of the four difficulties"),
    # a random number doubled, whose low byte's carry the original loses
    ("krusty_balloon_throw_spread", "((signed_random >> 8) << 9) | (uint8_t)(signed_random << 1)",
     "(ram.random_number & 0x7Fu) * 2 - ((ram.random_number & 0x80u) != 0u ? PIXELS(2) : 0)", {"signed_random": "(int8_t)ram.random_number"}),
    # whether the frame is odd
    ("stage_7_boss_blink_out|wrestler_blink_out", "(frame_bit >> 2) | (frame_bit << 7)", "(ram.frame_count & 1u) << 7", {"frame_bit": "ram.frame_count & 1u"}),
    ("player_show_hurt_spark", "(int16_t)spark_x", "(int16_t)player->x", {"spark_x": "player->x"}),
]
HALVED = {
    "player_take_touches": ("hit_offset", "hit", "hit >= -0x10 && hit < 0x10", "the others have returned above"),
}
LETS = [
    (r"\w+: \(u?int16_t\)\((\w+) < 0 \? -\1 : \1\)", "apart"),
    (r"\w+: \(uint8_t\)\([\w>.\[\]-]*(health|health_mark)\w* - [\w>.-]+->vitality\)", "health_lost"),
    (r"\w+: \(int16_t\)-(\w+->)?z_speed", "gravity"),
    (r"bonus_2_full: \(uint8_t\)\(ram\.random_number \+ player->kind\)", "roll"),
    (r"stage_8_boss_wait_to_throw: \(int8_t\)ram\.random_number", "roll"),
    (r"\w+: \(int8_t\)\(player->bonus_2\.level >> 8\)", "level"),
    (r"bonus_results_\w+: \(uint8_t\)AFTER\(box, -14\)->type", "player_result"),
    # places
    (r"\w+: \(int16_t\)\(152u? \+ ram\.camera_y\)", "row"),
    (r"\w+: \(int16_t\)\(256u? \+ ram\.camera_y\)", "row"),
    (r"\w+: \(int16_t\)object->x", "object_x"),
    (r"\w+: \(int16_t\)player->x", "player_x"),
    (r"\w+: \(int16_t\)target->x", "target_x"),
    (r"\w+: \(int16_t\)partner->x", "partner_x"),
    (r"player_take_team_offer: \(int16_t\)saved_team_member->x", "member_x"),
    (r"\w+: \(int16_t\)OBJECT_NUMBER\((18|8|26)u?\)->x", "figure_x"),
    (r"player_request_scroll: \(int16_t\)OBJECT_NUMBER\(0\)->x", "player_1_x"),
    (r"player_request_scroll: \(int16_t\)OBJECT_NUMBER\(2\)->x", "player_2_x"),
    (r"player_request_scroll: \(int16_t\)OBJECT_NUMBER\(4\)->x", "player_3_x"),
    (r"player_request_scroll: \(int16_t\)OBJECT_NUMBER\(6\)->x", "player_4_x"),
    (r"\w+: \(int16_t\)ram\.camera_x", "camera_x"),
    (r"\w+: \(int16_t\)ram\.cemetery_scroll", "cemetery_y"),
    (r"cemetery_scroll_up: \(int16_t\)ram\.layer_a_scroll_y", "scroll_y"),
    (r"stage_5_next_part: \(int16_t\)\*part_x_at", "part_x"),
    (r"(camera_stop_at_x|camera_stop_at_x_left): .*", "next_x"),
    (r"(camera_stop_at_y|camera_stop_at_y_up): .*", "next_y"),
    (r"camera_next_entry_at_x: .*", "next_x"),
    (r"(post_bonus_2_scene_pan|stage_8_start_descend): \(int16_t\)\(moved_layer_b_y >> 8\)", "layer_b_y"),
    (r"player_stop_at_edges: \(int16_t\)\(moved_y >> 8\)", "next_y"),
    (r"stage_3_boss_reach_partner: \(int16_t\)\(low_x \+ 20u\)", "high_x"),
    (r"stage_3_boss_reach_partner: \(int16_t\)\(low_y \+ 20u\)", "high_y"),
    (r"hurry_up_go_to_player: \(int16_t\)\(edge_or_direction - 48u\)", "left_edge"),
    (r"hurry_up_go_to_player: \(int16_t\)\(edge_or_direction - 32u\)", "near_edge"),
    (r"story_actor_walk_to_target: \(int16_t\)\(ram\.actor_reach_centre_x - ram\.actor_reach\)", "left_edge"),
    (r"story_actor_walk_to_target: \(int16_t\)\(ram\.actor_reach_centre_x \+ ram\.actor_reach\)", "right_edge"),
    (r"story_actor_walk_to_target: \(int16_t\)\(object->y - ram\.actor_reach\)", "near_edge"),
    (r"story_actor_walk_to_target: \(int16_t\)\(object->y \+ ram\.actor_reach\)", "far_edge"),
    (r"marge_cloud_wander: \(int16_t\)\(ram\.camera_x \+ object->x\)", "stage_x"),
    (r"(stage_7_boss_arrive|wrestler_entrance_drop): .*", "screen_y"),
    (r"stage_7_scene_move_chain: \(uint16_t\)\(end_link->x.*", "end_x"),
    (r"stage_7_scene_move_chain: \(uint16_t\)\(link->x.*", "next_link_x"),
    (r"rescued_maggie_crawl_to_burns: .*", "distance"),
    (r"find_layer_\w+: \(int16_t\).*", "view_y"),
    (r"find_layer_row: \(uint8_t\).*", "edge_y"),
    (r"find_layer_column: \(int8_t\).*", "strip_index"),
    (r"find_layer_row: \(int8_t\).*", "next_index"),
    (r"floor_cell_at: \(uint8_t\)\(112u .*", "map_y"),
    # heights
    (r"\w+: \(uint16_t\)object->z", "height"),
    (r"\w+: \(uint16_t\)\(object->z - object->floor_z\)", "height"),
    (r"player_start_jump_attack: \(int16_t\)\(z - player->floor_z\)", "height"),
    (r"palette_effect_backward: \(int16_t\).*", "address"),
    # turns, the short way round
    (r"\w+: \(int8_t\)\(object->target_direction - TURN / 4 - object->\w+\.(side|side_flip|approach_side)\)", "past_side"),
    (r"(football_player_run_at_target|stage_boss_turn_toward|boss_ball_fly_out): .*", "way_round"),
    # what has a sign
    (r"(give_hit|take_hit_from): \(int8_t\)(hitter|other)->attack", "attack"),
    (r"stage_8_boss_take_hits: \(int8_t\)boss->hit", "hit"),
    (r"(stage_3_boss_knocked|stage_3_boss_partner_ready): \(int8_t\)\w+->stage_3_boss\.phase", "partner_phase"),
    (r"(player_show_hurt_spark|player_start_effect): \(int8_t\)AFTER\(player, 1\)->player\.player_state", "running_effect"),
    (r"story_actor_line_up_players: \(uint8_t\)-x_step", "back_step"),
]
