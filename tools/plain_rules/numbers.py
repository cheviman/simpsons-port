# license:BSD-3-Clause
# copyright-holders:Sebastian Toyos
"""
Name:        plain_rules/numbers.py
Description: what only the game can tell decompiler/numbers.py: the names of its numbers, by families
Version:     0.1.0
Created:     30-12-2026
Modified:    30-12-2026
Author:      Sebastian Toyos

FAMILIES: 'at', the places that hold a value of the family: "object.flags", "ram.scene", "queue_sound(command)" (a
          parameter or a variable of a function), "story_scene()" (what a function answers),
          "byte_variable.value of status" (a field, only through that pointer).
          'names' {value: name} names whole values, 'bits' {bits: name} the parts of a word of flags; both may be there (a
          value that has a name of its own keeps it). 'fields' {mask: {value: name}}: what some of the bits say together.
          'not in': the functions that keep something else in that place.
          'whole': all the names go to the header, also those that only the data has.
          'macros': the names are "#define"s with the "u" of the number, without it an enum.
          The pass names a number only by its place, and says which names no number of the code has.
SHARED:   the values any function of the game may put in a field that otherwise each object has its own steps in, and the
          functions that put them ('set by').
WORDS:    (a field, a dispatcher or None for all; pattern; its replacement): how the name of the function a case runs becomes
          the name of its value.
SAME_AS:  {a switch's function: the one whose names it takes}: a second switch of the same field.
ALIKE:    {a field: the one that holds the same}: what is kept to be put back in it later.
OTHERS:   (a field, functions, pointers, a switch's function): whose steps a field of another object has, where the way to it is
          not through the calls but through a pointer kept in the work RAM, whose name says what it points to.
NAMES:    {(a switch's function, value): its name}, where the function the case runs does not say what the value is.
The rest, the steps of each object and mode, comes from the switches alone.
"""

# What the sounds are is told by who plays them (every caller is in the comment); what the songs are, by
# assets/sound_data/music/music.txt. The command goes in the high byte; the low one says how many of the next ones start with it.
SONGS = {
    0x8000: "SONG_ATTRACT", 0x8100: "SONG_STAGE_1", 0x8200: "SONG_STAGE_2", 0x8300: "SONG_AFTER_STAGE_7",
    0x8400: "SONG_STAGE_3", 0x8500: "SONG_STAGE_4", 0x8600: "SONG_STAGE_5", 0x8700: "SONG_BONUS_START",
    0x8800: "SONG_BONUS_END", 0x8900: "SONG_BONUS_1", 0x8A00: "SONG_BONUS_2", 0x8B00: "SONG_ENDING",
    0x8C00: "SONG_STAGE_4_BOSS", 0x8D00: "SONG_STAGE_2_BOSS", 0x8E00: "SONG_STAGE_5_BOSS", 0x8F00: "SONG_STAGE_1_BOSS",
    0x9000: "SONG_NAME_ENTRY", 0x9100: "SONG_GAME_START", 0x9200: "SONG_GAME_OVER", 0x9300: "SONG_STAGE_7",
    0x9400: "SONG_STAGE_3_PART_1_END", 0x9500: "SONG_AFTER_STAGES_1_AND_5", 0x9600: "SONG_AREA_CLEAR",
    0x9700: "SONG_AFTER_STAGE_4", 0x9800: "SONG_BOSS_DEFEATED", 0x9900: "SONG_STAGE_8_PART_2", 0x9A00: "SONG_AFTER_STAGE_5",
    0x9B00: "SONG_STAGE_7_ALIENS", 0x9C00: "SONG_STAGE_7_BOSS", 0x9D00: "SONG_STAGE_7_JAPAN", 0x9E00: "SONG_AFTER_STAGE_2",
    0xA000: "SONG_AFTER_BONUS_2", 0xA100: "SONG_CONTINUE", 0xA400: "SONG_STAGE_6", 0xA500: "SONG_STAGE_6_BOSS",
    0xA700: "SONG_STAGE_3_PART_2", 0xA800: "SONG_STAGE_3_BOSS_AND_STAGE_8", 0xAA00: "SONG_STAGE_8_BOSS",
    0xAB00: "SONG_AFTER_STAGE_6", 0xAC00: "SONG_FINAL_BOSS", 0xAD00: "SONG_AFTER_BONUS_1",
}
EFFECTS = {
    0x0000: "SOUND_STOP",                  # test_silence, stage_1_setup, title_card_end: what plays stops
    0x0101: "SOUND_RISE",                  # story_1_rise_start, ending_toss
    0x0301: "SOUND_FALL",                  # enemy_pit_fall, stage_8_boss_bomb_throw, knight_jump_in
    0x0501: "SOUND_CONTINUE_COUNT",        # continue_screen, each second
    0x0700: "SOUND_WAVE_OUT",              # high_scores_show_first, title_card_count_frames: the screen waves out
    0x0801: "SOUND_RESULTS_COUNT",         # bonus_results_count_points, each step
    0x0A01: "SOUND_RESULTS_COUNTED",       # bonus_results_count_points, at the end
    0x0C01: "SOUND_SCENERY_SHAKES",        # shaking_scenery_shake_second
    0x0E00: "SOUND_MARGE_CLOUD_WANDERS",   # marge_cloud_wander
    0x0F00: "SOUND_SAXOPHONE_VOLLEY",      # flying_saxophone_volley; stage 2's card, whose picture has the saxophone's sound
    0x1000: "SOUND_MARGE_CLOUD_HIT",       # marge_cloud_check_hit
    0x1100: "SOUND_BURNS_ROBOT_RAISES_PART",    # burns_robot_part_attack_raise
    0x1300: "SOUND_MACHINE_MOVES",         # burns_robot_walk_form_1, moes_street_scenery_dropper_come_down
    0x1400: "SOUND_BIG_DOOR",              # krustyland_door_open, burns_robot_start_fight
    0x1500: "SOUND_SCENERY_RISES",         # moes_street_scenery_riser_wait_boss
    0x1601: "SOUND_PLAYER_COMES_IN",       # player_drop_in_here, player_start_jump_in
    0x1800: "SOUND_PLAYER_JUMPS",          # player_stand, as it starts a jump
    0x1900: "SOUND_THROW",                 # player_throw_weapon_away, player_release_throw
    0x1A00: "SOUND_PLAYER_DIES",           # player_die
    0x1B00: "SOUND_PLAYER_CRASHES",        # player_crash_into_edge, player_flung_at_screen
    0x1C00: "SOUND_DROP",                  # shaking_scenery_drop_food, marge_cloud_windup
    0x1D00: "SOUND_SHOT",                  # burns_robot_fire_shot, boss_ball_setup
    0x1E00: "SOUND_PLAYER_SWINGS",         # player_hammer_swing
    0x1F00: "SOUND_HURRY_UP",              # hurry_up_enter
    0x2000: "SOUND_THUD",                  # knight_jump_land, zombie_leap_land, fat_goon_heavy_strike_hit
    0x2200: "SOUND_DOOR_VANISHES",         # police_car_door_vanish
    0x2300: "SOUND_ROBOT_SPARKS",          # robot_near_shock_sparks, robot_advance_shock_sparks
    0x2401: "SOUND_FOOD_EATEN",            # food_eaten
    0x2600: "SOUND_DONUT_THROWN",          # donut_fly_across, donut_shot_setup, krusty_balloon_throw
    0x2700: "SOUND_ROBOT_MOVES",           # robot_update, robot_combo_wind_up
    0x2800: "SOUND_NINJA_SPLITS",          # ninja_split_move
    0x2900: "SOUND_BONUS_1_BLOW",          # bonus_1_press_sound
    0x2A01: "SOUND_MARGE_CLOUD_IDLE",      # marge_cloud_idle
    0x2C02: "SOUND_STAGE_4_CARD",          # stage_4_title_picture_sound
    0x3003: "SOUND_STAGE_6_CARD",          # stage_6_title_sound
    0x3800: "SOUND_DREAMLAND_BOSS_LEAPS",  # dreamland_boss_leap_take_off
    0x4002: "SOUND_COIN",                  # coin_inserted
    0x4300: "SOUND_MARGE_SCENE",           # attract_marge_scene_animate
    0x4400: "SOUND_LETTER_TAKEN",          # name_entry_edit_initials
    0x4500: "SOUND_MAGGIE",                # rescued_maggie_sound, stage_8_end_take_maggie; each letter of name_entry
    0x4600: "SOUND_STREET_SCENERY",        # story_1_set_up_street, rising_scenery_wait_camera
    0x4700: "SOUND_STAGE_8_BOSS_MOVES",    # stage_8_boss_next_state
    0x4800: "SOUND_SHAKE",                 # shaking_scenery_shake, grabbing_zombie_rise, cloud_devil_die_fall
    0x4900: "SOUND_BONUS_2_SHAKE",         # bonus_2_player
    0x4A00: "SOUND_CAR",                   # stage_1_end_car_sound; story_1_show_text
    0x4B00: "SOUND_CLOUD_DEVIL_FLIES",     # cloud_devil_start_flying
    0x4C00: "SOUND_LIGHTNING",             # lightning_bolt_setup; burns_bomb_fuse
    0x4E00: "SOUND_PLAYERS_LEAP_AWAY",     # stage_end_jumper_last_leg
    0x4F00: "SOUND_WALL_BREAKS",           # burns_breakout_break_wall, stage_2_after_boss
    0x5000: "SOUND_GHOST_DROPS",           # ghost_on_rope_watch
    0x5200: "SOUND_BOMB_LANDS",            # burns_bomb_fall
    0x5300: "SOUND_SAXOPHONE_HURT",        # flying_saxophone_hurt_start, flying_saxophone_die_start
    0x5400: "SOUND_STAGE_1_CARD",          # stage_1_title_sound
    0x5500: "SOUND_STAGE_3_CARD",          # stage_3_title_picture_sound
    0x5600: "SOUND_STAGE_5_CARD",          # stage_5_title_sound
    0x5700: "SOUND_STAGE_7_CARD",          # stage_7_title_sound
    0x5800: "SOUND_STAGE_8_CARD",          # stage_8_title_sound
    0x5900: "SOUND_STORY_TEXT",            # story_1_text_sound
    0x5A00: "SOUND_HEAVY_MOVEMENT",        # cemetery_scroll_start, burns_robot_walk_form_0
    0x5B00: "SOUND_SCROLL_SLOWS_DOWN",     # cemetery_scroll_slow_down
    0x5C00: "SOUND_GORILLA_LEAPS",         # caged_gorilla_leaper_jump
    0x5D00: "SOUND_GORILLA_LANDS",         # caged_gorilla_leaper_fall
    0x5E00: "SOUND_PLAYER_STUNNED",        # player_take_stun_blow
    0x5F00: "SOUND_ANIMAL_THROWN",         # running_animal_thrown
    0x6000: "SOUND_DOOR_OPENS",            # door_shop_open, car_doors_open, stage_3_boss_enter
    0x6100: "SOUND_FIRE_THROWN",           # fireman_goon_throw
    0x6200: "SOUND_FOOTBALL_PLAYER_CHARGES",    # football_player_charge
    0x6300: "SOUND_HIT",                   # enemy_flinch_from_behind_start, ghost_on_rope_hurt_start, police_car_hit
    0x6400: "SOUND_HEAVY_THUD",            # wrestler_jump_land, dreamland_boss_knocked_land
    0x6500: "SOUND_CRASH",                 # boulder_bounce, obstacle_fall_and_break, krusty_balloon_stomp_land
    0x6501: "SOUND_KRUSTY_BALLOON_HIT",    # krusty_balloon_hit
    0x6600: "SOUND_BOSS_HIT",              # stage_boss_check_hit, wrestler_take_hit, stage_8_boss_take_hit
    0x6700: "SOUND_BOSS_CRIES",            # wrestler_entrance_pose, dreamland_boss_setup, wrestler_beaten_wait
    0x6800: "SOUND_BOSS_IDLE",             # wrestler_go_idle, caged_gorilla_idle
    0x6900: "SOUND_WRESTLER_HURT",         # wrestler_take_hit
    0x6A00: "SOUND_SWING",                 # lumberjack_axe_swing, player_start_broom_swing, stage_7_boss_wind_up
    0x6B00: "SOUND_TEACUP_LANDS",          # teacup_goon_leap_land, teacup_goon_hop_land
    0x6C00: "SOUND_BURST",                 # bonus_1_pop, boss_ball_burst, obstacle_smash, ninja_vanish_puff
    0x6D00: "SOUND_FOOTBALL_THROWN",       # football_player_throw
    0x6E00: "SOUND_BREAKS_IN_PIECES",      # robot_put_in_pieces, platform_scenery_crash, burns_robot_start_breaking
    0x6F00: "SOUND_EXPLOSION",             # stage_8_boss_bomb_explode, krusty_balloon_shot_burst, goon_bomb_fly
    0x7000: "SOUND_BEAR_BREAKS_OUT",       # bear_break_out
    0x7100: "SOUND_DREAMLAND_BOSS_BURSTS",      # dreamland_boss_defeat_burst
    0x7200: "SOUND_BUZZING",               # buzzing_chaser_chase
    0x7300: "SOUND_BEAR_STARTS_OFF",       # krustyland_bear_start_off
    0x7400: "SOUND_BEAR_ROARS",            # krustyland_bear_wake, bear_step_out
    0x7500: "SOUND_BEAR_WALKS",            # bear_walk
    0x7600: "SOUND_CHARGE",                # stage_7_boss_charging, fat_goon_bump_move
    0x7700: "SOUND_SAXOPHONE_FALLS",       # flying_saxophone_die_fall
    0x7900: "SOUND_BOSS_LAUGHS",           # stage_8_boss_walk_on, krusty_balloon_rise
    0x7A00: "SOUND_LIFT",                  # stage_7_scene_wait_scroll, stage_7_end_set_up
    0x7B00: "SOUND_ZOMBIE_RISES",          # zombie_start_coming_out, rising_zombie_wait
    0x7D00: "SOUND_BURNS_ROBOT_WINDS_UP",  # burns_robot_wind_up
    0x7E00: "SOUND_STAGE_5_END",           # stage_5_end_set_up
    0x7F00: "SOUND_CONTINUE_OVER",         # continue_screen, when the count ends
    0xFD00: "SOUND_FADE_OUT",              # name_entry_linger, dreamland_boss_appear: the song fades out
    0xFFFF: "SOUND_NONE",                  # queue_sound returns without a sound
}
# The sampled voices: command 3F and the voice's number. Those with one for each player are given by Marge's, the first
VOICES = {
    0x3F00: "VOICE_FLUNG",                 # player_flung_at_screen, player_squash
    0x3F04: "VOICE_STUNNED_HARD",          # player_take_stun_blow_2
    0x3F08: "VOICE_MAGGIE_MARGE",          # story_actor_player_speaks: the family calls Maggie, one voice each
    0x3F09: "VOICE_MAGGIE_HOMER",          # story_1_end_sounds, stage_8_end_holding_maggie
    0x3F0A: "VOICE_MAGGIE_BART",
    0x3F0B: "VOICE_MAGGIE_LISA",
    0x3F0C: "VOICE_EATS",                  # player_eat_food
    0x3F10: "VOICE_BORED",                 # player_stand, when it has stood for long
    0x3F14: "VOICE_STORY_MARGE",           # story_actor_player_speaks: from this one
    0x3F17: "VOICE_STORY_LISA",            # to this one
    0x3F20: "VOICE_ATTACK",                # player_choose_attack, player_start_jump_attack
    0x3F24: "VOICE_HURT",                  # player_hurt_voice, player_grabbed
    0x3F25: "VOICE_HURT_HOMER",            # story_1_street
    0x3F28: "VOICE_STUNNED",               # player_take_stun_blow, player_take_pose_blow
    0x3F2A: "VOICE_TEAM_MOVE",             # player_team_move
    0x3F2B: "VOICE_TEAM_MOVE_2",
    0x3F2C: "VOICE_BURNS_SEES_MAGGIE",     # mr_burns_see_maggie
    0x3F2D: "VOICE_WRESTLER_SHOUTS",       # wrestler_entrance_shout
    0x3F32: "VOICE_READY",                 # bonus_show_ready
    0x3F33: "VOICE_GO",                    # bonus_show_go
    0x3F34: "VOICE_STAGE_8_BOSS_SPEAKS",   # stage_8_boss_speak
    0x3F35: "VOICE_BOSS_ARRIVES",          # stage_3_boss_arrive, burns_robot_rise_as_next_form
    0x3F36: "VOICE_BURNS_SPEAKS",          # burns_robot_speak
    0x3F37: "VOICE_BEAR_STEPS_OUT",        # bear_step_out
    0x3F38: "VOICE_BURNS_GLOATS",          # burns_robot_start_gloating
    0x3F39: "VOICE_BURNS_HIT",             # mr_burns_wait_for_blow
    0x3F3A: "VOICE_FOOTBALL_PLAYER_OUT",   # football_player_knocked_out
    0x3F3B: "VOICE_STAGE_7_BOSS_BEATEN",   # stage_7_boss_beaten_wait
}
# The animation set an object is drawn with, by the names of the assets' animation tables
KINDS = ("marge homer bart lisa hit_sparks obstacles broom hammer slingshot food marge_portrait homer_portrait bart_portrait "
         "lisa_portrait screen_pieces stage_scenery moes_and_gorge_scenery maggie channel_6_scenery "
         "boss_doors_and_rubble family").split()
KINDS_80 = ("goon fat_goon goon_with_umbrella goon_with_shovel goon_with_hat fat_goon_with_mallet dog woman_in_apron "
            "fat_goon_in_teacup squirrel woman_in_green bird barney lumberjack belly_dancer robot "
            "fireman_goon zombie football_player kid_in_sunglasses wrestler rabbit clown_on_ball grabbing_zombie "
            "one_eared_rabbit clown_on_ball_2 ghost_on_rope ghost smithers krusty_balloon moe gorilla "
            "bluebird ninja bear kabuki_warrior krusty_toys_helicopter girl_with_food nelson milhouse "
            "skinner sideshow_bob posters drink_vendor burger_eater - hurry_up boulder "
            "speech_balloons speech_balloons_2 caged_gorilla kent_brockman octopus schoolboy_with_books - walking_donut "
            "flying_saxophone marge_cloud bubbles bubbles_2 knight knight_2 knight_3 knight_4 "
            "knight_5 knight_6 grim_reaper gangster gangster_2 dog_2 crypt_slab cloud_devil "
            "pointing_hand patty_and_selma grandpa bleeding_gums_murphy burns_robot burns_robot_2 burns_robot_3 frog "
            "bubbles_3 dreamland_boss_balls burns_robot_4 mr_burns burns_robot_5 numbers crawling_man "
            "itchy_and_scratchy_heads").split()

FAMILIES = [
    {"name": "the sounds: a song, a sound or a sampled voice, as queue_sound takes them",
     "at": ["queue_sound(command)", "vector_queue_sound(command)", "queue_sound_always(command)",
            "queue_sound_unless_attract(command)", "vector_queue_sound_unless_attract(command)", "player_play_voice(command)"],
     "whole": True,                            # (the steps of the game and the actors' scripts have theirs in the data)
     "names": {**EFFECTS, **VOICES, **SONGS}},
    {"name": "an object's flags",
     "at": ["object.flags"],
     "names": {0: "OBJECT_FREE",               # the slot is no one's: the searches for a place take the first of these
               1: "OBJECT_LENDS_SPRITES",      # reserve_objects_for_sprites: another object draws with its sprites
               4: "OBJECT_HIDDEN"},            # take_free_object, story_1_hide_text: taken, and not shown
     "bits": {0x80: "OBJECT_SHOWN",            # drawn: write_object_sprites skips the others
              0x40: "OBJECT_HITTABLE",         # the collisions look at no other: collide_players_with_enemies
              0x20: "OBJECT_WAS_HIT",          # trade_hits puts it in, clear_hits takes it away
              0x10: "OBJECT_ZOOMED",           # drawn with its zoom: write_object_sprites
              0x08: "OBJECT_IN_AIR",           # player_set_in_air: its shadow stays on the floor
              0x04: "OBJECT_INVULNERABLE",     # stage_8_boss_make_invulnerable: trade_hits gives it no hit
              0x02: "OBJECT_ATTACKING"}},      # player_start_attack: trade_hits_unless_attacking
    {"name": "how an object's animation goes",
     "at": ["object.animation_flags", "ram.drawn_animation_flags"],
     "bits": {0x80: "ANIMATION_DRAW_NOW",      # animate_object: drawn again though its frame is not over
              0x40: "ANIMATION_HELD",          # animate_object: it stays in its frame
              0x02: "ANIMATION_MARK",          # a marked frame came: a blow lands, a thing is let go
              0x01: "ANIMATION_ENDED"}},       # its last frame is over
    {"name": "an object's animation: its number, and whether it starts again",
     "at": ["object.animation"],
     "bits": {0x80: "ANIMATION_RESTART"}},     # animate_object: goes to the first frame and takes the bit away
    {"name": "an object's sprite attributes",
     "at": ["object.attributes"],
     "bits": {0x80: "OBJECT_OWN_COLOUR",       # its colour is in bits 0-3
              0x40: "OBJECT_FACES_LEFT",       # drawn the other way round
              0x30: "OBJECT_PRIORITY"},        # against the tile layers: set_object_priority
     "fields": {0x30: {0x10: "OBJECT_PRIORITY_1", 0x20: "OBJECT_PRIORITY_2", 0x30: "OBJECT_PRIORITY_3"}}},
    {"name": "an object's priority, alone",
     "at": ["ram.priority_bits"],
     "bits": {0x30: "OBJECT_PRIORITY"}},       # set_object_priority: as in the attributes
    {"name": "an enemy's points, and the player who gets them",
     "at": ["object.points"],
     "bits": {0x80: "POINTS_DUE",              # enemy_mark_defeated: award_enemy_points gives them
              0x40: "POINTS_FOR_NO_ONE",       # set_enemy_points_player
              0x30: "POINTS_PLAYER"}},         # the player's number
    {"name": "the shadow of an object, and the player it is of",
     "at": ["object.shadow_player"],
     "bits": {0x40: "OF_NO_PLAYER",            # thrown by no one: boulder_start
              0x30: "OF_PLAYER",               # the player's number
              0x0F: "SHADOW"}},                # which shadow: write_shadow_sprite
    {"name": "what is in the way of an enemy",
     "at": ["object.blocked"],
     "not in": ("bonus_results_place_next", "bonus_results_animate"),      # (the results' boxes keep their time there)
     "bits": {0x80: "BLOCKED_BY_WALL", 0x40: "BLOCKED_IN_AIR", 0x20: "BLOCKED_BY_FLOOR",    # check_floor, check_floor_ahead
              0x10: "BLOCKED_BEFORE",          # check_floor: kept from the frame before
              0x08: "BLOCKED_EVERYWHERE"}},    # enemy_line_up_in_depth: nowhere to go
    {"name": "whose fight an enemy has",
     "at": ["object.enemy_class"],
     "names": {0: "ENEMY_CLASS_NONE", 1: "ENEMY_CLASS_GOON", 2: "ENEMY_CLASS_FAT_GOON"}},    # goon_base_set_up, fat_goon_base_setup
    {"name": "what an attack does to whom it hits; the touches of what is picked up are negative",
     "at": ["object.hit", "object.attack"],
     "names": {0: "HIT_NONE",
               # (player_take_touches, by the function each runs)
               1: "HIT_BLOW", 2: "HIT_HEAVY_BLOW", 3: "HIT_GRAB", 4: "HIT_STUN", 5: "HIT_STUN_2", 6: "HIT_KNOCK_AWAY",
               7: "HIT_SQUASH", 8: "HIT_FLING", 9: "HIT_KNOCK_DOWN", 10: "HIT_KNOCK_UP", 13: "HIT_POSE", 14: "HIT_BOUNCE_AWAY",
               -12: "TOUCH_ITEM", -11: "TOUCH_ITEM_2", -10: "TOUCH_WEAPON", -9: "TOUCH_WEAPON_2", -8: "TOUCH_WEAPON_3",
               -7: "TOUCH_FOOD", -6: "TOUCH_FOOD_2", -5: "TOUCH_FOOD_3", -4: "TOUCH_FOOD_4",
               # (an enemy's: enemy_check_hit, enemy_react_to_hit)
               0x11: "HIT_FLINCH", 0x12: "HIT_FLINCH_HARD", 0x13: "HIT_SEND_FLYING", 0x14: "HIT_KNOCK_BACK"}},
    {"name": "the kinds of objects: the set of animations each is drawn with",
     "at": ["object.kind"],
     "whole": True,                            # (most objects get theirs from the tables they are put in from)
     "names": {number: "KIND_" + name.upper() for first, names in ((0, KINDS), (0x80, KINDS_80))
               for number, name in enumerate(names, first) if name != "-"}},
    {"name": "the controls",
     "at": ["object.player.controls", "object.player.controls_pressed", "player_jump_kick(joystick_bits)"],
     "macros": True,
     "names": {0x30: "BUTTONS_ATTACK_JUMP"},
     "bits": {0x20: "BUTTON_JUMP", 0x10: "BUTTON_ATTACK", 0x0F: "JOYSTICK",
              0x04: "JOYSTICK_UP", 0x02: "JOYSTICK_RIGHT", 0x01: "JOYSTICK_LEFT"}},
    {"name": "the modes of the program",
     "at": ["ram.game_mode"],
     "names": {0: "MODE_TEST", 1: "MODE_ATTRACT", 2: "MODE_GAME"}},              # run_frame: test_mode, attract, game_mode_frame
    {"name": "whether a player is in the game",
     "at": ["ram.marge_play_status", "ram.homer_play_status", "ram.bart_play_status", "ram.lisa_play_status",
            "byte_variable.value of BYTE_VARIABLE(player->play_status)", "byte_variable.value of status"],
     # (player_out and player_game_over, player_continue_countdown, player_playing)
     "names": {0: "PLAY_STATUS_OUT", 1: "PLAY_STATUS_CONTINUING", 2: "PLAY_STATUS_PLAYING"}},
    {"name": "the stages' scenes",             # (2, 7 and 10 are run by functions that do nothing)
     "at": ["ram.scene"],
     "names": {0: "SCENE_STAGE_1", 1: "SCENE_STAGE_2", 3: "SCENE_FOREST", 4: "SCENE_CEMETERY", 5: "SCENE_STAGE_4",
               6: "SCENE_STAGE_5", 8: "SCENE_STAGE_6", 9: "SCENE_STAGE_7", 11: "SCENE_STAGE_8"}},      # stage_opening
    {"name": "the maps the tile layers are drawn from",                          # by who asks for each
     "at": ["ram.map_scene"],
     "names": {0: "MAP_ATTRACT", 2: "MAP_HIGH_SCORES", 3: "MAP_NAME_ENTRY", 0x80: "MAP_PORTRAITS", 0x81: "MAP_STORY_1",
               0x82: "MAP_STAGE_1", 0x83: "MAP_BONUS_1", 0x84: "MAP_STAGE_2", 0x86: "MAP_FOREST", 0x87: "MAP_CEMETERY",
               0x88: "MAP_STAGE_4", 0x89: "MAP_STAGE_5", 0x8A: "MAP_STAGE_6", 0x8B: "MAP_BONUS_2", 0x8C: "MAP_STAGE_7",
               0x8D: "MAP_STAGE_8", 0x8E: "MAP_ENDING"}},
    {"name": "what is asked of the palettes",                                    # palette_request, by the function each runs
     "at": ["ram.palette_request_kind"],
     "names": {0: "PALETTE_REQUEST_NONE", 1: "PALETTE_REQUEST_SETS", 2: "PALETTE_REQUEST_EFFECT",
               3: "PALETTE_REQUEST_BACKGROUND_COLOUR", 4: "PALETTE_REQUEST_DARKEN", 5: "PALETTE_REQUEST_BRIGHTEN",
               6: "PALETTE_REQUEST_WHITE_FLASH", 7: "PALETTE_REQUEST_CLEAR", 8: "PALETTE_REQUEST_SHADE"}},
]

SHARED = {
    # object_take_flinching_hit: hit by what beats it or not, whatever it was doing
    "object.state": {"name": "the states a hit puts any object in",
                     "set by": {"object_take_flinching_hit"},
                     "names": {0xFE: "OBJECT_BEATEN", 0xFF: "OBJECT_HURT"}},
}

WORDS = [
    # what the functions are called by their number, by what they are of (the comments of each in symbols.txt)
    (None, r"door_street", "street_door"), (None, r"door_shop", "shop_door"), (None, r"door_glass", "glass_door"),
    (None, r"enemy_flinch_from_first_move", "enemy_flinch"), (None, r"enemy_flinch_from_third_move", "enemy_flinch_hard"),
    (None, r"stage_8_end_show_rubble", "stage_8_end_show_rubble"), (None, r"_toggle_flag_08$", "_toggle_flag"),
    # the types of the four lists of objects
    ("run_list_1_objects", r"^burns_debris_run_other$", "burns_debris_2"),
    ("object.type", r"^empty_(?:object_type|child_type|stage_event)_\w+$", "nothing"),
    ("object.type", r"^object_does_nothing$", "nothing"),
    ("run_enemies", r"^(?:enemy_(?=goon_run$))?(\w+?)(?:_update|_run)?$", r"enemy_type_\1"),
    ("run_list_1_objects", r"^(\w+?)(?:_update|_run)?$", r"object_type_\1"),
    ("run_child_objects", r"^(\w+?)(?:_update|_run)?$", r"child_type_\1"),
    ("run_stage_event", r"^(?:stage_event_)?(\w+?)(?:_update)?$", r"stage_event_\1"),
    # the enemies' attacks
    ("enemy_attack", r"^enemy_attack_nothing$", "nothing"),
    ("enemy_attack", r"^(\w+?)(?:_update|_action)?$", r"attack_\1"),
    # the state in which an enemy takes a hit, whatever is near it
    ("object.state", r"^enemy_(?:react_with_(?:walls|pits)|hit_reaction)$", "enemy_react"),
]

SAME_AS = {"stage_scroll": "game_run_step", "game_phase_check": "game_mode_frame",
           # (each command of an actor's script goes on with the next one itself)
           **{"scripted_object_" + one: "scripted_object_run_script" for one in (
               "set_attributes", "set_kind", "set_animation", "set_place", "set_speeds", "set_accelerations",
               "toggle_airborne", "set_shadow", "play_sound", "set_zoom", "set_zoom_step", "stop")}}

ALIKE = {"object.dreamland_boss.resume_step": "object.state",   # dreamland_boss_run_step runs either
         "player_values.state": "byte_variable.value"}          # the same byte, among the player's others

OTHERS = [
    ("object.state", r"stage_7_boss_\w+", r"(?:\w+_)?door", "stage_7_boss_door_update"),
    ("object.state", r"teacup_goon_\w+", r"arm", "teacup_goon_ride_arm_update"),
    ("object.state", r"teacup_goon_ride_arm_\w+", r"hub", "teacup_goon_ride_update"),
    ("object.state", r"dreamland_boss_\w+", r"chain_head", "dreamland_boss_chain_head_update"),
    ("object.state", r"dreamland_boss_\w+", r"link", "dreamland_boss_chain_update"),
    ("object.state", r"(?:fat_)?goon_descent_\w+", r"balloon|OBJECT\(object->goon_descent\.balloon\)", "descent_balloon_update"),
    ("object.state", r"woman_in_apron_\w+", r"device", "woman_in_apron_device_update"),
    ("object.state", r"woman_in_apron_\w+", r"keeper", "woman_in_apron_update"),
    ("byte_variable.value", r"\w+", r"player_vars|BYTE_VARIABLE\((?:player->state|gauge_player->status)\)", "update_players"),
    # (what an enemy does of a hit, chosen before its state goes to ENEMY_REACT)
    ("object.action", r"enemy_react_(?:to_hit|sent_flying|knocked_down)", r"object", "enemy_react_with_pits"),
    # (an enemy that holds, carries or threw something: all of them share these states)
    ("object.state", r"player_struggle|carried_obstacle_held|goon_\w+", r"holder|carrier|goon|thrower", "enemy_goon_run"),
]

NAMES = {
    # the player's, by who puts it in each (the functions they run only wait for the animation or keep its life)
    ("player_run_state", 0x01): "PLAYER_HOLDS_BALLOON",        # player_second_sprite_start_balloon
    ("player_run_state", 0x17): "PLAYER_CRASHED",              # player_crash_into_edge
    ("player_run_state", 0x1C): "PLAYER_HELD",                 # player_grabbed_and_hit
    ("update_players", 5): "PLAYER_JOIN_AGAIN",                # player_continue_countdown, when it gets a credit
    ("run_palette_jobs", 0): "PALETTE_JOB_NONE",               # palette_effect_stop: the slot is free
    ("player_run_state", 0x1D): "PLAYER_PICKS_UP",             # player_pick_up_item, player_pick_up_weapon, player_eat_food
}
