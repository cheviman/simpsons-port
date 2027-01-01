/**
 *    Name:        objects/object_lists.c
 *    Description: the four object lists' dispatchers and the share of attackers per player
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    01-01-2027
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (Konami, 1991), decompiled into C by tools/decompile.py with the names of
 *    symbols.txt.
 */
#include "game.h"

/* Unused: a handler that does nothing, for one of the objects the others put in; no such object is ever
   put in. */
void empty_child_type_03_handler(void)
{
}

/* Unused: another handler that does nothing, for one of the objects the others put in; no such object is
   ever put in. */
void empty_child_type_04_handler(void)
{
}

/* Unused: a handler of the scenery and things that does nothing; no object that would use it is put in. */
void empty_object_type_13_handler(void)
{
}

/* Unused: another handler of the scenery and things that does nothing; no object that would use it is
   put in. */
void empty_object_type_14_handler(void)
{
}

/* Unused: one more handler of the scenery and things that does nothing; no object that would use it is
   put in. */
void empty_object_type_24_handler(void)
{
}

/* Unused: a further handler of the scenery and things that does nothing; no object that would use it is
   put in. */
void empty_object_type_0a_handler(void)
{
}

/* A handler of the scenery and things that does nothing. */
void empty_object_type_19(void)
{
}

/* A stage event's handler that does nothing. */
void empty_stage_event_02(void)
{
}

/* An object handler that does nothing. */
void empty_object_handler_1a(void)
{
}

/* Runs the enemies' list by type through their handlers, after sharing out the attackers per player,
   counting the enemies again (last frame's count kept) and those of them in play (no entrance still to
   come), the count that holds off the HURRY UP. */
void run_enemies(void)
{
	empty_object_handler_1a();
	share_out_attackers();
	game.enemies_present_last_frame = game.enemies_present;
	game.enemies_present = 0;
	game.enemies_entered = 0;
	game.walk_delay_turn = 0;
	for (struct object *object = &game.objects[14]; object != &game.objects[22]; object = object + 1)
		if (object->flags > OBJECT_LENDS_SPRITES)
		{
			int8_t object_type = object->type;
			uint8_t state = object->state;

			switch (object_type & 0x7F)
			{
			case ENEMY_TYPE_GOON:
				enemy_goon_run(object, state);
				break;
			case ENEMY_TYPE_HAT_GOON:
				hat_goon(object, state);
				break;
			case ENEMY_TYPE_FIREMAN_GOON:
				fireman_goon_update(object, state);
				break;
			case ENEMY_TYPE_GOON_CLOSE_GRABBER:
				goon_close_grabber(object, state);
				break;
			case ENEMY_TYPE_NOTHING:
				object_does_nothing();
				break;
			case ENEMY_TYPE_KRUSTY_BALLOON:
				krusty_balloon(object);
				break;
			case ENEMY_TYPE_HAT_GOON_WAITING:
				hat_goon_waiting(object, state);
				break;
			case ENEMY_TYPE_ONE_EARED_RABBIT:
				one_eared_rabbit_update(object, state);
				break;
			case ENEMY_TYPE_UMBRELLA_GOON_FLOAT_DOWN:
				umbrella_goon_float_down(object, state);
				break;
			case ENEMY_TYPE_CLOWN_ON_BALL:
				clown_on_ball_update(object, state);
				break;
			case ENEMY_TYPE_UMBRELLA_GOON:
				umbrella_goon(object, state);
				break;
			case ENEMY_TYPE_BEAR_PART:
				bear_part(object);
				break;
			case ENEMY_TYPE_GOON_STRIKER:
				goon_striker(object, state);
				break;
			case ENEMY_TYPE_SHOVEL_GOON:
				shovel_goon(object, state);
				break;
			case ENEMY_TYPE_FAT_GOON:
				fat_goon_update(object, state);
				break;
			case ENEMY_TYPE_MALLET_GOON:
				mallet_goon_update(object, state);
				break;
			case ENEMY_TYPE_ZOMBIE:
				zombie_update(object, state);
				break;
			case ENEMY_TYPE_GHOST_ON_ROPE:
				ghost_on_rope_update(object, state);
				break;
			case ENEMY_TYPE_FAT_GOON_THROWER:
				fat_goon_thrower_update(object, state);
				break;
			case ENEMY_TYPE_FAT_GOON_DROP:
				fat_goon_drop_update(object, state);
				break;
			case ENEMY_TYPE_GRABBING_ZOMBIE:
				grabbing_zombie_update(object, state);
				break;
			case ENEMY_TYPE_GOON_WALK_IN:
				goon_walk_in(object, state);
				break;
			case ENEMY_TYPE_GOON_STEP_OUT:
				goon_step_out(object, state);
				break;
			case ENEMY_TYPE_GOON_RUN_IN:
				goon_run_in(object, state);
				break;
			case ENEMY_TYPE_HAT_GOON_JUMP_IN:
				hat_goon_jump_in(object, state);
				break;
			case ENEMY_TYPE_FOOTBALL_PLAYER:
				football_player(object);
				break;
			case ENEMY_TYPE_TEACUP_GOON:
				teacup_goon_update(object, state);
				break;
			case ENEMY_TYPE_SHOVEL_GOON_STEP_OUT:
				shovel_goon_step_out(object, state);
				break;
			case ENEMY_TYPE_GOON_FROM_TIMED_LIST:
				goon_from_timed_list(object, state);
				break;
			case ENEMY_TYPE_GOON_DELAYED:
				goon_delayed(object, state);
				break;
			case ENEMY_TYPE_GOON_DROP:
				goon_drop(object, state);
				break;
			case ENEMY_TYPE_WRESTLER:
				wrestler_update(object, state);
				break;
			case ENEMY_TYPE_BEAR:
				bear(object);
				break;
			case ENEMY_TYPE_WOMAN_IN_GREEN_CARRIER:
				woman_in_green_carrier_update(object, state);
				break;
			case ENEMY_TYPE_BARNEY_BYSTANDER:
				barney_bystander_update(object, state);
				break;
			case ENEMY_TYPE_WANDERING_ZOMBIE:
				wandering_zombie_update(object, state);
				break;
			case ENEMY_TYPE_BELLY_DANCER_THROWER:
				belly_dancer_thrower_update(object, state);
				break;
			case ENEMY_TYPE_GOON_RUSH_IN:
				goon_rush_in(object, state);
				break;
			case ENEMY_TYPE_GOON_FROM_FRONT:
				goon_from_front(object, state);
				break;
			case ENEMY_TYPE_HAT_GOON_RUN_ACROSS:
				hat_goon_run_across(object, state);
				break;
			case ENEMY_TYPE_FAT_GOON_WALK_IN:
				fat_goon_walk_in_update(object, state);
				break;
			case ENEMY_TYPE_SHOVEL_GOON_RUSH_IN:
				shovel_goon_rush_in(object, state);
				break;
			case ENEMY_TYPE_UMBRELLA_GOON_RUSH_IN:
				umbrella_goon_rush_in(object, state);
				break;
			case ENEMY_TYPE_GOON_DESCENT:
				goon_descent(object, state);
				break;
			case ENEMY_TYPE_FAT_GOON_DELAYED:
				fat_goon_delayed_update(object, state);
				break;
			case ENEMY_TYPE_FAT_GOON_FROM_FRONT:
				fat_goon_from_front_update(object, state);
				break;
			case ENEMY_TYPE_GOON_BOMB_RUN_IN:
				goon_bomb_run_in(object, state);
				break;
			case ENEMY_TYPE_LUMBERJACK:
				lumberjack_update(object, state);
				break;
			case ENEMY_TYPE_ROBOT:
				robot_update(object, state);
				break;
			case ENEMY_TYPE_GORILLA:
				gorilla_update(object, state);
				break;
			case ENEMY_TYPE_NINJA:
				ninja_update(object, state);
				break;
			case ENEMY_TYPE_NINJA_FIGHTER:
				ninja_fighter_update(object, state);
				break;
			case ENEMY_TYPE_GOON_STRIKER_RUSH_IN:
				goon_striker_rush_in(object, state);
				break;
			case ENEMY_TYPE_FAT_GOON_DESCENT:
				fat_goon_descent_update(object, state);
				break;
			case ENEMY_TYPE_FAT_GOON_ENTRANCE:
				fat_goon_entrance_update(object, state);
				break;
			case ENEMY_TYPE_STAGE_7_BOSS:
				stage_7_boss_update(object);
				break;
			case ENEMY_TYPE_FAT_GOON_ENTRANCE_TO_FLOOR:
				fat_goon_entrance_to_floor_update(object, state);
				break;
			case ENEMY_TYPE_GOON_WALK_FORWARD:
				goon_walk_forward(object, state);
				break;
			case ENEMY_TYPE_FAT_GOON_WAITING:
				fat_goon_waiting_update(object, state);
				break;
			case ENEMY_TYPE_BOMB_GOON:
				bomb_goon(object, state);
				break;
			case ENEMY_TYPE_HAT_GOON_STEP_OUT:
				hat_goon_step_out(object, state);
				break;
			case ENEMY_TYPE_NINJA_THROWER:
				ninja_thrower_update(object, state);
				break;
			case ENEMY_TYPE_STAGE_3_BOSS:
				stage_3_boss(object);
				/* (it is counted as an enemy, below, or not, by which object its partner is) */
				object->enemy_class = 96 * object_number(object->stage_3_boss.partner) + 64;
				break;
			case ENEMY_TYPE_GOON_FROM_SIDE:
				goon_from_side(object, state);
				break;
			case ENEMY_TYPE_UNUSED_WALKING_DONUT:
				unused_walking_donut_update(object, state);
				break;
			case ENEMY_TYPE_FAT_GOON_JUMPER:
				fat_goon_jumper_update(object, state);
				break;
			case ENEMY_TYPE_HAT_GOON_BRAWLER:
				hat_goon_brawler(object, state);
				break;
			case ENEMY_TYPE_SCRIPTED_OBJECT:
				scripted_object(object);
				/* (it is counted as an enemy, below, but while it waits for an x left of 0) */
				object->enemy_class = object->scripted_object.wait_x >> 8;
				break;
			case ENEMY_TYPE_POLICE_CAR:
				police_car_update(object, state);
				break;
			case ENEMY_TYPE_BURNS_HELD_PART:
				burns_held_part_run(object);
				break;
			case ENEMY_TYPE_GOON_KEEPS_AWAY:
				goon_keeps_away(object, state);
				break;
			case ENEMY_TYPE_BURNS_ROBOT:
				burns_robot_run(object);
				/* (it is counted as an enemy, below, 128 frames of every 256) */
				object->enemy_class = object->burns_robot.part_frames;
				break;
			case ENEMY_TYPE_CEMETERY_UMBRELLA_GOON:
				cemetery_umbrella_goon(object, state);
				break;
			case ENEMY_TYPE_GOON_STRIKER_JUMP_IN:
				goon_striker_jump_in(object, state);
				break;
			case ENEMY_TYPE_FAT_GOON_JUMP_IN:
				fat_goon_jump_in_update(object, state);
				break;
			case ENEMY_TYPE_FAT_GOON_FROM_BELOW:
				fat_goon_from_below_update(object, state);
				break;
			case ENEMY_TYPE_GOON_FROM_BELOW:
				goon_from_below(object, state);
				break;
			case ENEMY_TYPE_CLOUD_DEVIL:
				cloud_devil_update(object, state);
				break;
			case ENEMY_TYPE_GOON_JUMP_IN:
				goon_jump_in(object, state);
				break;
			case ENEMY_TYPE_GOON_STRIKER_FROM_SIDE:
				goon_striker_from_side(object, state);
				break;
			case ENEMY_TYPE_KNIGHT:
				knight_update(object, state);
				break;
			case ENEMY_TYPE_STAGE_8_BOSS:
				stage_8_boss_run(object);
				break;
			case ENEMY_TYPE_CHAIN_HOLDER:
				chain_holder_update(object, state);
				break;
			case ENEMY_TYPE_DREAMLAND_BOSS:
				dreamland_boss_run_step(object, state);
				break;
			case ENEMY_TYPE_MARGE_CLOUD:
				marge_cloud(object);
				break;
			case ENEMY_TYPE_FAT_GOON_PUNCHER:
				fat_goon_puncher_update(object, state);
				break;
			case ENEMY_TYPE_FAT_GOON_GRABBER:
				fat_goon_grabber_update(object, state);
				break;
			case ENEMY_TYPE_FLYING_SAXOPHONE:
				flying_saxophone_update(object, state);
				break;
			case ENEMY_TYPE_DONUT:
				donut_update(object, state);
				break;
			case ENEMY_TYPE_DREAMLAND_BOSS_CHAIN_HEAD:
				dreamland_boss_chain_head_update(object, state);
				break;
			case ENEMY_TYPE_DREAMLAND_BOSS_CHAIN:
				dreamland_boss_chain_update(object, state);
				break;
			}
			if (object->enemy_class >= 0)
				game.enemies_present++;
			if (!object->entrance_pending)
				game.enemies_entered++;
		}
}

/* Runs list 1's objects by type through their handlers. */
void run_list_1_objects(void)
{
	for (struct object *object = &game.objects[22]; object != &game.objects[32]; object = object + 1)
		if (object->flags > OBJECT_LENDS_SPRITES)
		{
			int8_t object_type = object->type;
			uint8_t state = object->state;
			bool on_screen = object_type < 0;

			switch (object_type & 0x7F)
			{
			case OBJECT_TYPE_OBSTACLE:
				obstacle_update(object, on_screen);
				break;
			case OBJECT_TYPE_THROWABLE:
				throwable_update(object, on_screen);
				break;
			case OBJECT_TYPE_UNUSED_HOMER_OBJECT:
				unused_homer_object_update(object, state);
				break;
			case OBJECT_TYPE_RUNNING_ANIMAL:
				running_animal_update(object, state);
				break;
			case OBJECT_TYPE_BEATEN_ENEMY_EFFECT:
				beaten_enemy_effect(object, state);
				break;
			case OBJECT_TYPE_PLATFORM_SCENERY:
				platform_scenery_update(object, state);
				break;
			case OBJECT_TYPE_SHAKING_SCENERY:
				shaking_scenery_update(object, state);
				break;
			case OBJECT_TYPE_FLOOR_BLOCKER:
				floor_blocker_update(object, state);
				break;
			case OBJECT_TYPE_WOMAN_IN_APRON:
				woman_in_apron_update(object, state);
				break;
			case OBJECT_TYPE_RABBIT:
				rabbit_update(object, state);
				break;
			case OBJECT_TYPE_NOTHING:
				empty_object_type_0a_handler();
				break;
			case OBJECT_TYPE_SHOP_DOOR:
				door_shop_run(object, state);
				break;
			case OBJECT_TYPE_STREET_DOOR:
				door_street_run(object, state);
				break;
			case OBJECT_TYPE_GOON_BALLOON:
				goon_balloon(object, state);
				break;
			case OBJECT_TYPE_BEAR_PART:
				bear_part(object);
				break;
			case OBJECT_TYPE_TEACUP_GOON_RIDE:
				teacup_goon_ride_update(object, state);
				break;
			case OBJECT_TYPE_SOLID_SCENERY:
				solid_scenery_update(object, state);
				break;
			case OBJECT_TYPE_CAR_DOORS:
				car_doors_run(object, state);
				break;
			case OBJECT_TYPE_NOTHING_2:
				empty_object_type_13_handler();
				break;
			case OBJECT_TYPE_NOTHING_3:
				empty_object_type_14_handler();
				break;
			case OBJECT_TYPE_RANDOM_POSE_FIGURE:
				random_pose_figure_update(object, state);
				break;
			case OBJECT_TYPE_RISING_SCENERY:
				rising_scenery_update(object, state);
				break;
			case OBJECT_TYPE_TOSSED_OBSTACLE:
				tossed_obstacle_update(object, state);
				break;
			case OBJECT_TYPE_RISING_ZOMBIE:
				rising_zombie_update(object, state);
				break;
			case OBJECT_TYPE_NOTHING_4:
				empty_object_type_19();
				break;
			case OBJECT_TYPE_POLICE_CAR_DOOR:
				police_car_door_update(object, state);
				break;
			case OBJECT_TYPE_CHARGING_SCENERY:
				charging_scenery_update(object, state);
				break;
			case OBJECT_TYPE_BLUEBIRD:
				bluebird_update(object, state);
				break;
			case OBJECT_TYPE_WALKING_WOMAN_IN_APRON:
				walking_woman_in_apron_update(object, state);
				break;
			case OBJECT_TYPE_STORY_MARKER:
				story_marker();
				break;
			case OBJECT_TYPE_MOES_STREET_SCENERY_DROPPER:
				moes_street_scenery_dropper_update(object, state);
				break;
			case OBJECT_TYPE_BELLY_DANCER_WATCHER:
				belly_dancer_watcher_update(object, state);
				break;
			case OBJECT_TYPE_MOES_STREET_SCENERY_RISER:
				moes_street_scenery_riser_update(object, state);
				break;
			case OBJECT_TYPE_MOE:
				moe_update(object, state);
				break;
			case OBJECT_TYPE_SHAKEN_BIT:
				shaken_bit_update(object, state);
				break;
			case OBJECT_TYPE_NOTHING_5:
				empty_object_type_24_handler();
				break;
			case OBJECT_TYPE_LOOPING_SCENERY:
				looping_scenery_update(object, state);
				break;
			case OBJECT_TYPE_WOMAN_IN_APRON_DEVICE:
				woman_in_apron_device_update(object, state);
				break;
			case OBJECT_TYPE_FOOD:
				food_update(object, state);
				break;
			case OBJECT_TYPE_CARRIED_OBSTACLE:
				carried_obstacle_update(object, state);
				break;
			case OBJECT_TYPE_BYSTANDER:
				bystander_update(object, state);
				break;
			case OBJECT_TYPE_KID_IN_SUNGLASSES:
				kid_in_sunglasses_run(object, state);
				break;
			case OBJECT_TYPE_GORGE_ROCK:
				gorge_rock_update(object, state);
				break;
			case OBJECT_TYPE_BOULDER:
				boulder_update(object, state);
				break;
			case OBJECT_TYPE_BOUNCING_THROWABLE:
				bouncing_throwable_update(object, state);
				break;
			case OBJECT_TYPE_BIRD_ITEM:
				bird_item_update(object, state);
				break;
			case OBJECT_TYPE_SHAKEN_OBJECT:
				shaken_object_update(object, state);
				break;
			case OBJECT_TYPE_GIRL_WITH_FOOD:
				girl_with_food_update(object, state);
				break;
			case OBJECT_TYPE_KRUSTY_BALLOON_SHOT:
				krusty_balloon_shot(object);
				break;
			case OBJECT_TYPE_KENT_BROCKMAN:
				kent_brockman_update(object, state);
				break;
			case OBJECT_TYPE_ROBOT_PIECE:
				robot_piece_update(object, state);
				break;
			case OBJECT_TYPE_DESCENT_BALLOON:
				descent_balloon_update(object, state);
				break;
			case OBJECT_TYPE_BEAR_BOULDER:
				bear_boulder(object);
				break;
			case OBJECT_TYPE_BEAR_CHANGE_EFFECT:
				bear_change_effect(object);
				break;
			case OBJECT_TYPE_STAGE_7_BOSS_DOOR:
				stage_7_boss_door_update(object);
				break;
			case OBJECT_TYPE_GLASS_DOOR:
				door_glass_run(object, state);
				break;
			case OBJECT_TYPE_GOON_LIFT:
				goon_lift_update(object, state);
				break;
			case OBJECT_TYPE_GOON_LIFT_PART:
				goon_lift_part_update(object, state);
				break;
			case OBJECT_TYPE_UNUSED_GOON:
				unused_goon_update(object, state);
				break;
			case OBJECT_TYPE_CAGED_GORILLA:
				caged_gorilla_update(object, state);
				break;
			case OBJECT_TYPE_PROP:
				prop_update(object, state);
				break;
			case OBJECT_TYPE_CAGED_GORILLA_LEAPER:
				caged_gorilla_leaper_update(object, state);
				break;
			case OBJECT_TYPE_KRUSTYLAND_BEAR:
				krustyland_bear_update(object, state);
				break;
			case OBJECT_TYPE_SCENERY_DROPPER:
			case OBJECT_TYPE_POPPED_FOOD:
			case OBJECT_TYPE_FOOD_ROCK:
			case OBJECT_TYPE_RELEASED_ITEM:
			case OBJECT_TYPE_HIDDEN_ITEM:
			case OBJECT_TYPE_BOMB:
			case OBJECT_TYPE_STAGE_8_BOSS_FOOD:
				run_hidden_object(object, object_type & 0x7F, on_screen);
				break;
			case OBJECT_TYPE_MOE_SPAWNER:
				moe_spawner_update(object, state);
				break;
			case OBJECT_TYPE_DONUT_SHOT:
				donut_shot_update(object, state);
				break;
			case OBJECT_TYPE_CEMETERY_OBSTACLE:
				cemetery_obstacle_update(object, state);
				break;
			case OBJECT_TYPE_HEAVY_OBSTACLE:
				heavy_obstacle_update(object, on_screen);
				break;
			case OBJECT_TYPE_TIMED_THROWABLE:
				timed_throwable_update(object, state);
				break;
			case OBJECT_TYPE_MR_BURNS:
				mr_burns_run(object, state);
				break;
			case OBJECT_TYPE_DREAMLAND_BOSS_SHADOW:
				dreamland_boss_shadow_update(object, state);
				break;
			case OBJECT_TYPE_BURNS_TOSSED_PART:
				burns_tossed_part_run(object);
				break;
			case OBJECT_TYPE_BURNS_DEBRIS:
				burns_debris_run(object);
				break;
			case OBJECT_TYPE_BURNS_DEBRIS_2:
				burns_debris_run(object);
				break;
			case OBJECT_TYPE_RESCUED_MAGGIE:
				rescued_maggie_run(object, state);
				break;
			case OBJECT_TYPE_LOOPING_SCENERY_LEAVING:
				looping_scenery_leaving_update(object, state);
				break;
			case OBJECT_TYPE_SCRIPTED_OBJECT:
				scripted_object(object);
				break;
			case OBJECT_TYPE_BOSS_BALL_TRAIL:
				boss_ball_trail_update(object, state);
				break;
			case OBJECT_TYPE_BLEEDING_GUMS_MURPHY:
				bleeding_gums_murphy_update(object, state);
				break;
			case OBJECT_TYPE_POLICE_CAR:
				police_car_update(object, state);
				break;
			case OBJECT_TYPE_BOSS_DOOR:
				boss_door(object);
				break;
			case OBJECT_TYPE_POSTER_PAIR:
				poster_pair_update(object, state);
				break;
			case OBJECT_TYPE_POSTER:
				poster_update(object, state);
				break;
			case OBJECT_TYPE_CEMETERY_PIECE:
				cemetery_piece_update(object, state);
				break;
			case OBJECT_TYPE_STAGE_8_BOSS_BOMB:
				stage_8_boss_bomb_run(object);
				break;
			case OBJECT_TYPE_DREAMLAND_OBSTACLE:
				dreamland_obstacle_update(object, state);
				break;
			case OBJECT_TYPE_FLYING_SAXOPHONE_SHOT:
				flying_saxophone_shot_update(object, state);
				break;
			case OBJECT_TYPE_NOTHING_6:
				object_does_nothing();
				break;
			case OBJECT_TYPE_ROBOT_SCRAP:
				robot_scrap_update(object, state);
				break;
			case OBJECT_TYPE_ROBOT_SPARK:
				robot_spark_update(object, state);
				break;
			case OBJECT_TYPE_BURGER_EATER:
				burger_eater_update(object, state);
				break;
			case OBJECT_TYPE_DRINK_VENDOR:
				drink_vendor_update(object, state);
				break;
			case OBJECT_TYPE_ITEM_CARRIER:
				item_carrier_update(object, state);
				break;
			case OBJECT_TYPE_SIDESHOW_BOB:
				sideshow_bob_update(object, state);
				break;
			case OBJECT_TYPE_BOUNCING_PROP:
				bouncing_prop_update(object, state);
				break;
			case OBJECT_TYPE_ITEM:
				item_update(object, state);
				break;
			case OBJECT_TYPE_KRUSTYLAND_DOOR:
				krustyland_door_update(object, state);
				break;
			case OBJECT_TYPE_DREAMLAND_BOSS_CHAIN_HEAD:
				dreamland_boss_chain_head_update(object, state);
				break;
			case OBJECT_TYPE_DREAMLAND_BOSS_CHAIN:
				dreamland_boss_chain_update(object, state);
				break;
			}
		}
}

/* Runs the child objects' list by type through their handlers. */
void run_child_objects(void)
{
	for (struct object *object = &game.objects[8]; object != &game.objects[14]; object = object + 1)
		if (object->flags > OBJECT_LENDS_SPRITES)
		{
			uint8_t state = object->state;

			switch (object->type & 0x7F)
			{
			case CHILD_TYPE_NOTHING:
			case CHILD_TYPE_NOTHING_2:
			case CHILD_TYPE_NOTHING_3:
			case CHILD_TYPE_NOTHING_4:
				object_does_nothing();
				break;
			case CHILD_TYPE_BEAR_PART:
				bear_part(object);
				break;
			case CHILD_TYPE_GOON_HAT:
				goon_hat_update(object, state);
				break;
			case CHILD_TYPE_NOTHING_5:
				empty_child_type_03_handler();
				break;
			case CHILD_TYPE_NOTHING_6:
				empty_child_type_04_handler();
				break;
			case CHILD_TYPE_FOOTBALL_THROWN:
				football_thrown(object);
				break;
			case CHILD_TYPE_FOOTBALL_LINE_PIECE:
				football_line_piece(object);
				break;
			case CHILD_TYPE_STORY_EXTRA_ACTOR:
				story_actor_run(object);
				break;
			case CHILD_TYPE_HURRY_UP:
				hurry_up(object);
				break;
			case CHILD_TYPE_CLOWN_BALL:
				clown_ball_update(object, state);
				break;
			case CHILD_TYPE_FIREMAN_GOON_MISSILE:
				fireman_goon_missile_update(object, state);
				break;
			case CHILD_TYPE_TEACUP_GOON_PIECE:
				teacup_goon_piece_update(object, state);
				break;
			case CHILD_TYPE_STORY_NOTED_ACTOR:
				story_noted_actor(object);
				break;
			case CHILD_TYPE_SCENERY_DEBRIS:
				scenery_debris_update(object, state);
				break;
			case CHILD_TYPE_FOOD_JUMP_OUT:
				food_jump_out_update(object, state);
				break;
			case CHILD_TYPE_STORY_FOLLOWER:
				story_follower(object);
				break;
			case CHILD_TYPE_KRUSTY_BALLOON_SHOT:
				krusty_balloon_shot(object);
				break;
			case CHILD_TYPE_SPARK_SHOT:
				spark_shot_update(object, state);
				break;
			case CHILD_TYPE_DROPPED_FOOD:
				dropped_food_update(object, state);
				break;
			case CHILD_TYPE_BEATEN_ENEMY_EFFECT:
				beaten_enemy_effect(object, state);
				break;
			case CHILD_TYPE_STORY_EXTRA_ACTOR_2:
				story_actor_run(object);
				break;
			case CHILD_TYPE_STORY_EXTRA_ACTOR_3:
				story_actor_run(object);
				break;
			case CHILD_TYPE_GOON_BOMB:
				goon_bomb(object, state);
				break;
			case CHILD_TYPE_ROBOT_PART:
				robot_part_update(object, state);
				break;
			case CHILD_TYPE_BUZZING_CHASER:
				buzzing_chaser_update(object, state);
				break;
			case CHILD_TYPE_NINJA_STAR:
				ninja_star_update(object, state);
				break;
			case CHILD_TYPE_CARRIED_ITEM:
				carried_item_update(object, state);
				break;
			case CHILD_TYPE_BOSS_SPEECH_BALLOON:
				boss_speech_balloon_run(object);
				break;
			case CHILD_TYPE_STAGE_8_BOSS_BOMB:
				stage_8_boss_bomb_run(object);
				break;
			case CHILD_TYPE_TEACUP_GOON_RIDE_ARM:
				teacup_goon_ride_arm_update(object, state);
				break;
			case CHILD_TYPE_BOSS_DOOR_STAGE_8:
				boss_door_stage_8(object);
				break;
			case CHILD_TYPE_BOSS_BALL:
				boss_ball_update(object, state);
				break;
			case CHILD_TYPE_BURNS_BREAKOUT:
				burns_breakout_run(object);
				break;
			case CHILD_TYPE_BURNS_SHOT:
				burns_shot_run(object);
				break;
			case CHILD_TYPE_BURNS_BOMB:
				burns_bomb_run(object);
				break;
			case CHILD_TYPE_DREAM_BALL_FLING:
				dream_ball_fling_update(object, state);
				break;
			case CHILD_TYPE_LIGHTNING_BOLT:
				lightning_bolt_update(object, state);
				break;
			case CHILD_TYPE_SPEECH_BALLOON:
				speech_balloon_update(object);
				break;
			case CHILD_TYPE_SCRIPTED_OBJECT:
				scripted_object(object);
				break;
			case CHILD_TYPE_DREAMLAND_BOSS_CHAIN_HEAD:
				dreamland_boss_chain_head_update(object, state);
				break;
			case CHILD_TYPE_DREAMLAND_BOSS_CHAIN:
				dreamland_boss_chain_update(object, state);
				break;
			}
		}
}

/* Runs the stage's event object by type through its handlers. */
void run_stage_event(void)
{
	for (struct object *object = &game.objects[32]; object != game.objects + 33; object = object + 1)
		if (object->flags > OBJECT_LENDS_SPRITES)
		{
			uint8_t object_type = object->type;
			uint8_t state = object->state;

			switch (object_type)
			{
			case STAGE_EVENT_SCROLL_LOCK:
				scroll_lock_update(object, state);
				break;
			case STAGE_EVENT_ENEMY_WAVES:
				enemy_waves_update(object, state);
				break;
			case STAGE_EVENT_NOTHING:
				empty_stage_event_02();
				break;
			case STAGE_EVENT_ACTOR:
				stage_event_actor(object);
				break;
			case STAGE_EVENT_CLEARED_WAVE:
				cleared_wave_update(object, state);
				break;
			}
		}
}

/* Unused: notes the number of players in a scene variable. */
void unused_note_player_count(void)
{
	game.stage_player_count = game.player_count;
}

/* Finds the player in play the fewest enemies go after (its attackers' count) and keeps it for
   enemy_think. */
void find_least_attacked_player(void)
{
	uint8_t fewest_attackers = 0x7F;
	struct object *player = &game.objects[0];

	for (uint8_t players_left = 4; players_left != 0; players_left--)
	{
		if (player->flags != OBJECT_FREE)
		{
			uint8_t attackers = player->player.attackers;

			if (attackers < fewest_attackers)
			{
				fewest_attackers = attackers;
				game.least_attacked_player = player;
			}
		}
		player = player + 2;
	}
}

/* Works out how many enemies may go after one player: by the enemies in play shared out between the
   players in the game (attackers_per_player), all of them with one player, 4 from 16 enemies. */
void share_out_attackers(void)
{
	if (game.enemies_present >= 0x10)
	{
		game.attackers_per_player_limit = 4;
		return;
	}
	uint8_t enemies = game.enemies_present;
	uint8_t players_now = game.stage_player_count;
	if (players_now == 0)
		return;
	uint8_t other_players = players_now - 1;
	if (players_now != 1)
	{
		game.attackers_per_player_limit = attackers_per_player[other_players * 16 + enemies - 16];
		return;
	}
	game.attackers_per_player_limit = enemies;
}

/* The handler of an object type that does nothing. */
void object_does_nothing(void)
{
}
