/**
 *    Name:        bosses/stage_7_boss.c
 *    Description: stage 7's boss (Channel 6)
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    01-01-2027
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (Konami, 1991), decompiled into C by tools/decompile.py with the names of
 *    symbols.txt.
 */
#include "game.h"

/* Runs stage 7's boss each frame: reacts to a hit, runs its state, keeps it inside its area, has ninjas
   let in and draws its health gauge. */
void stage_7_boss_update(struct object *object)
{
	stage_7_boss_check_hit(object);
	switch (object->state)
	{
	case STAGE_7_BOSS_ENTRANCE:
		stage_7_boss_entrance(object);
		break;
	case STAGE_7_BOSS_WALK:
		stage_7_boss_walk(object);
		break;
	case STAGE_7_BOSS_ATTACK:
		stage_7_boss_attack(object);
		break;
	case STAGE_7_BOSS_CHARGE:
		stage_7_boss_charge(object);
		break;
	case STAGE_7_BOSS_JUMP_AWAY:
		stage_7_boss_jump_away(object);
		break;
	case STAGE_7_BOSS_IDLE:
		stage_7_boss_idle(object);
		break;
	case STAGE_7_BOSS_WAIT_TARGET_UP:
		stage_7_boss_wait_target_up(object);
		break;
	case STAGE_7_BOSS_BEATEN:
		stage_7_boss_beaten(object);
		break;
	case STAGE_7_BOSS_KNOCKED_DOWN:
		stage_7_boss_knocked_down(object);
		break;
	case STAGE_7_BOSS_FLINCH:
		stage_7_boss_flinch(object);
		break;
	}
	stage_7_boss_keep_in_x(object);
	stage_7_boss_keep_in_y(object);
	stage_7_boss_order_ninjas(object);
	boss_shade_by_vitality(object, stage_7_boss_gauge_piece_health_by_players[game.player_count - 1], 4);
}

/* Stage 7's boss beaten, by its step. */
void stage_7_boss_beaten(struct object *object)
{
	switch (object->action)
	{
	case STAGE_7_BOSS_BEATEN_WAIT:
		stage_7_boss_beaten_wait(object);
		return;
	case STAGE_7_BOSS_BLINK_OUT:
		stage_7_boss_blink_out(object);
		return;
	}
}

/* Stage 7's boss beaten: waits, then cries out. */
void stage_7_boss_beaten_wait(struct object *object)
{
	if (--object->action_step != 0)
		return;
	queue_sound(VOICE_STAGE_7_BOSS_BEATEN);
	object->action++;
}

/* Stage 7's boss beaten: blinks for 192 frames, then it is gone with a sound, the boss counts as beaten
   and the stage step goes on. */
void stage_7_boss_blink_out(struct object *object)
{
	object->flags &= ~OBJECT_SHOWN;
	object->flags |= (game.frame_count & 1) << 7;
	if (++object->action_step != 192)
		return;
	queue_sound(SONG_AREA_CLEAR);
	object->points |= POINTS_DUE | points_of_its_own(POINTS_50);
	object->flags = OBJECT_FREE;
	stage_boss_is_beaten();
}

/* Stage 7's boss knocked down, by its step. */
void stage_7_boss_knocked_down(struct object *object)
{
	switch (object->action)
	{
	case STAGE_7_BOSS_FALL:
		stage_7_boss_fall(object);
		return;
	case STAGE_7_BOSS_LIE:
		stage_7_boss_lie(object);
		return;
	case STAGE_7_BOSS_GET_UP:
		stage_7_boss_get_up(object);
		return;
	}
}

/* Stage 7's boss knocked down: falls; landing with too little health it is beaten, else it lies. */
void stage_7_boss_fall(struct object *object)
{
	if (!apply_gravity(object))
		return;
	object->x_speed = 0;
	object->y_speed = 0;
	if (object->vitality <= stage_7_boss_beaten_health_by_players[game.player_count - 1])
	{
		object->flags = (object->flags & ~OBJECT_HITTABLE) | OBJECT_INVULNERABLE;
		stage_7_boss_set_animation(object, 8);
		game.ninjas_dismissed++;
		queue_sound(SONG_BOSS_DEFEATED);
		object->points = object->hit_by->shadow_player & ~SHADOW;
		object->action_step = 192;
		object->vitality = 0;
		object->state = STAGE_7_BOSS_BEATEN;
		object->action = 0;
		return;
	}
	stage_7_boss_set_animation(object, 11);
	object->action_step = 64;
	object->action++;
}

/* Stage 7's boss knocked down: lies for 64 frames, then starts getting up. */
void stage_7_boss_lie(struct object *object)
{
	if (--object->action_step != 0)
		return;
	stage_7_boss_set_animation(object, 7);
	object->action++;
}

/* Stage 7's boss knocked down: once up, stands and picks its target again. */
void stage_7_boss_get_up(struct object *object)
{
	if (!(object->animation_flags & ANIMATION_ENDED))
		return;
	stage_7_boss_stand(object);
	stage_7_boss_pick_target(object);
}

/* Stage 7's boss hit, by its step. */
void stage_7_boss_flinch(struct object *object)
{
	switch (object->action)
	{
	case STAGE_7_BOSS_FLINCH_WAIT:
		stage_7_boss_flinch_wait(object);
		return;
	case STAGE_7_BOSS_FLINCH_LAND:
		stage_7_boss_flinch_land(object);
		return;
	}
}

/* Stage 7's boss hit: waits for its flinch's animation to end. */
void stage_7_boss_flinch_wait(struct object *object)
{
	if (object->animation_flags & ANIMATION_ENDED)
		object->action++;
}

/* Stage 7's boss hit: once back on the floor, stands and picks its target again. */
void stage_7_boss_flinch_land(struct object *object)
{
	if (!apply_gravity(object))
		return;
	stage_7_boss_stand(object);
	stage_7_boss_pick_target(object);
}

/* Stage 7's boss' entrance, by its step. */
void stage_7_boss_entrance(struct object *object)
{
	switch (object->action)
	{
	case STAGE_7_BOSS_PUT_IN:
		stage_7_boss_put_in(object);
		return;
	case STAGE_7_BOSS_START_ENTRANCE:
		stage_7_boss_start_entrance(object);
		return;
	case STAGE_7_BOSS_MOVE_DOORS:
		stage_7_boss_move_doors(object);
		return;
	case STAGE_7_BOSS_STEP_FORWARD:
		stage_7_boss_step_forward(object);
		return;
	case STAGE_7_BOSS_ARRIVE:
		stage_7_boss_arrive(object);
		return;
	case STAGE_7_BOSS_ENTRANCE_POSE:
		stage_7_boss_entrance_pose(object);
		return;
	case STAGE_7_BOSS_ENTRANCE_END:
		stage_7_boss_entrance_end(object);
		return;
	}
}

/* Stage 7's boss' entrance: puts its four doors in their places and itself, with its health. */
void stage_7_boss_put_in(struct object *object)
{
	for (uint8_t boss_door_number = 0; boss_door_number != 4; boss_door_number++)
	{
		struct object *door;

		take_free_object(&door, 1);
		door->flags = OBJECT_SHOWN;
		door->kind = KIND_CHANNEL_6_SCENERY;
		const struct door_start *door_start_record = &stage_7_boss_door_starts[boss_door_number];
		door->animation = door_start_record->animation;
		door->attributes = OBJECT_PRIORITY_2;
		door->x = door_start_record->x + 2335 - game.camera_x;
		door->y = 200 + game.camera_y;
		door->z = 32;
		door->type = 55;
		object->stage_7_boss.doors[(door_start_record->slot - 0x33) / 2] = door;
	}
	object->flags = OBJECT_SHOWN;
	object->attributes = OBJECT_PRIORITY_2;
	object->entrance_pending = 1;
	object->shadow_player = 1;
	stage_7_boss_set_animation(object, 1);
	object->x = 2415 - game.camera_x;
	object->vitality = 224;
	if (game_rules.boss_balance)
		object->stage_7_boss.ninjas_let_in = 0;
	object->stage_7_boss.last_health = 224;
	object->floor_z = 32;
	object->action++;
}

/* Stage 7's boss' entrance: once the camera's flag from the stage record clears, says a boss is in and
   sets two doors moving. */
void stage_7_boss_start_entrance(struct object *object)
{
	if (!game.stage_scrolls_on)
	{
		object->entrance_pending = 0;
		game.boss_arrived++;
		object->stage_7_boss.doors[1]->state = STAGE_7_BOSS_DOOR_MOVE_3;
		object->stage_7_boss.doors[2]->state = STAGE_7_BOSS_DOOR_MOVE;
		object->action++;
	}
}

/* Stage 7's boss' entrance: when the first door is done, sets all four moving. */
void stage_7_boss_move_doors(struct object *object)
{
	struct object *door = object->stage_7_boss.doors[1];

	if (door->state == STAGE_7_BOSS_DOOR_IDLE)
	{
		door->state = STAGE_7_BOSS_DOOR_MOVE_3;
		object->stage_7_boss.doors[2]->state = STAGE_7_BOSS_DOOR_MOVE;
		object->stage_7_boss.doors[0]->state = STAGE_7_BOSS_DOOR_MOVE_3;
		object->stage_7_boss.doors[3]->state = STAGE_7_BOSS_DOOR_MOVE;
		object->action++;
	}
}

/* Stage 7's boss' entrance: when the doors are done, comes forward. */
void stage_7_boss_step_forward(struct object *object)
{
	if (object->stage_7_boss.doors[1]->state == STAGE_7_BOSS_DOOR_IDLE)
	{
		object->y_speed = -PIXELS(1) / 4;
		object->action++;
	}
}

/* Stage 7's boss' entrance: stops in its place, poses and sends the doors to theirs. */
void stage_7_boss_arrive(struct object *object)
{
	int16_t screen_y = object->y - game.camera_y;

	if (screen_y > 200)
		return;
	object->attributes = 0;
	object->y_speed = 0;
	stage_7_boss_set_animation(object, 13);
	object->stage_7_boss.doors[1]->state = STAGE_7_BOSS_DOOR_MOVE_6;
	object->stage_7_boss.doors[2]->state = STAGE_7_BOSS_DOOR_MOVE_5;
	object->stage_7_boss.doors[0]->state = STAGE_7_BOSS_DOOR_MOVE_4;
	object->stage_7_boss.doors[3]->state = STAGE_7_BOSS_DOOR_MOVE_2;
	object->action++;
}

/* Stage 7's boss' entrance: waits for its pose to end. */
void stage_7_boss_entrance_pose(struct object *object)
{
	if (object->animation_flags & ANIMATION_ENDED)
	{
		object->action_step = 64;
		object->action++;
	}
}

/* Stage 7's boss' entrance: after 64 frames, starts fighting. */
void stage_7_boss_entrance_end(struct object *object)
{
	if (--object->action_step == 0)
	{
		object->flags = OBJECT_SHOWN | OBJECT_HITTABLE;
		object->action = 0;
		object->state = STAGE_7_BOSS_WALK;
	}
}

/* Stage 7's boss walks toward its target at its speed by rank. */
void stage_7_boss_walk(struct object *object)
{
	/* (the time of its walk is counted in any case, and not when it does not reach its target) */
	int16_t walk_time = object->stage_7_boss.walk_time;
	bool starts = stage_7_boss_approach(object);
	if (game_rules.boss_balance && object->state != STAGE_7_BOSS_CHARGE)
		object->stage_7_boss.walk_time = walk_time + 1;
	if (starts)
		return;
	stage_7_boss_pick_target(object);
	if (object->animation != 0)
		stage_7_boss_set_animation(object, 1);
	stage_7_boss_aim(object);
	set_speeds_from_direction(object, object->stage_7_boss.side_direction, stage_7_boss_speeds_by_rank[game.rank / 2]);
	stage_7_boss_face_target(object);
}

/* Stage 7's boss attacks, by its step. */
void stage_7_boss_attack(struct object *object)
{
	switch (object->action)
	{
	case STAGE_7_BOSS_WIND_UP:
		stage_7_boss_wind_up(object);
		return;
	case STAGE_7_BOSS_STRIKE:
		stage_7_boss_strike(object);
		return;
	case STAGE_7_BOSS_RECOVER:
		stage_7_boss_recover(object);
		return;
	}
}

/* Stage 7's boss attacks: after a wait, winds up with a sound, not to be hurt meanwhile. */
void stage_7_boss_wind_up(struct object *object)
{
	if (object->action_step != 0)
	{
		object->action_step--;
		return;
	}
	queue_sound(SOUND_SWING);
	stage_7_boss_set_animation(object, 2);
	if (!game_rules.open_bosses)
		object->flags |= OBJECT_INVULNERABLE;
	object->action++;
}

/* Stage 7's boss attacks: hits on the animation's marked frame. */
void stage_7_boss_strike(struct object *object)
{
	uint8_t own_box = 0;

	if (object->animation_flags & ANIMATION_MARK)
		own_box = 1;
	stage_7_boss_set_hit_box(object, own_box);
	if (!(object->animation_flags & ANIMATION_ENDED))
		return;
	stage_7_boss_set_animation(object, 0);
	object->action_step = 16;
	object->action++;
}

/* Stage 7's boss, after an attack or a charge: after its wait (16 frames, 32 after a charge), stands and
   picks its target again. */
void stage_7_boss_recover(struct object *object)
{
	if (--object->action_step != 0)
		return;
	stage_7_boss_stand(object);
	stage_7_boss_pick_target(object);
}

/* Stage 7's boss charges, by its step. */
void stage_7_boss_charge(struct object *object)
{
	if (game_rules.boss_balance)
	{
		stage_7_boss_charge_warned(object);
		return;
	}
	switch (object->action)
	{
	case STAGE_7_BOSS_CHARGING:
		stage_7_boss_charging(object);
		return;
	case STAGE_7_BOSS_CHARGE_END:
		stage_7_boss_recover(object);
		return;
	}
}

/* Stage 7's boss charges at the nearest player, turning toward it a little each frame (on its marked
   frames to the side that it is nearer instead), with a sound every 64 frames, until its time runs out or no player
   is left. */
void stage_7_boss_charging(struct object *object)
{
	uint8_t box_number = 0;
	stage_7_boss_set_hit_box(object, box_number);
	if (!(game.frame_count & 0x3F))
		queue_sound(SOUND_CHARGE);
	if (--object->stage_7_boss.charge_time == 0 || !find_nearest_player(object, NULL))
	{
		object->action_step = 32;
		object->x_speed = 0;
		object->y_speed = 0;
		stage_7_boss_set_hit_box(object, box_number);
		object->action++;
		return;
	}
	uint8_t direction = direction_to(object, game.nearest_player_found);
	if (object->animation_flags & ANIMATION_MARK)
	{
		stage_7_boss_set_hit_box(object, 2);
		if (game_rules.boss_balance)
			direction = object->y > 192 ? TURN / 4 : (TURN * 3) / 4;
		else
			direction = object->x > 128 ? 0 : TURN / 2;
	}
	uint8_t charge_direction = object->stage_7_boss.charge_direction;
	bool target_below = ((direction - charge_direction) & 0x80) != 0;
	if (direction != charge_direction)
	{
		if (!target_below)
			object->stage_7_boss.charge_direction++;
		else
			object->stage_7_boss.charge_direction--;
	}
	set_speeds_from_direction(object, object->stage_7_boss.charge_direction, WALK_HALF_PIXELS(4));
	object->attributes &= ~OBJECT_FACES_LEFT;
	if (object->stage_7_boss.charge_direction >= TURN / 4 && object->stage_7_boss.charge_direction < (TURN * 3) / 4)
		object->attributes |= OBJECT_FACES_LEFT;
}

/* Stage 7's boss jumps away, by its step. */
void stage_7_boss_jump_away(struct object *object)
{
	switch (object->action)
	{
	case STAGE_7_BOSS_JUMP_RISE:
		stage_7_boss_jump_rise(object);
		return;
	case STAGE_7_BOSS_JUMP_LAND:
		stage_7_boss_jump_land(object);
		return;
	case STAGE_7_BOSS_JUMP_END:
		stage_7_boss_jump_end(object);
		return;
	}
}

/* Stage 7's boss jumps away: in the air until its animation ends. */
void stage_7_boss_jump_rise(struct object *object)
{
	apply_gravity(object);
	if (!(object->animation_flags & ANIMATION_ENDED))
		return;
	stage_7_boss_set_animation(object, 12);
	object->action++;
}

/* Stage 7's boss jumps away: lands. */
void stage_7_boss_jump_land(struct object *object)
{
	if (!apply_gravity(object))
		return;
	object->x_speed = 0;
	object->flags &= ~OBJECT_IN_AIR;
	stage_7_boss_set_animation(object, 10);
	object->action++;
}

/* Stage 7's boss jumps away: when the landing's animation ends, stands. */
void stage_7_boss_jump_end(struct object *object)
{
	if (object->animation_flags & ANIMATION_ENDED)
		stage_7_boss_stand(object);
}

/* Stage 7's boss with no target: waits for a player. */
void stage_7_boss_idle(struct object *object)
{
	object->x_speed = 0;
	object->y_speed = 0;
	if (find_nearest_player(object, NULL))
	{
		object->flags |= OBJECT_HITTABLE;
		object->state = STAGE_7_BOSS_WALK;
		object->action = 0;
		stage_7_boss_pick_target(object);
	}
}

/* Unused (nothing puts stage 7's boss in this state): it waits while its target is down, then stands. */
void stage_7_boss_wait_target_up(struct object *object)
{
	if (!(object->stage_7_boss.target->state & 0x80))
		stage_7_boss_stand(object);
}

/* Stage 7's boss: when hit, takes the hit. */
void stage_7_boss_check_hit(struct object *object)
{
	if ((object->flags & OBJECT_WAS_HIT) && object->hit != HIT_NONE && !(object->hit & 0x80))
		stage_7_boss_take_hit(object);
}

/* Starts a charge at the nearest player or, with none standing, to the side that it is nearer. Gives 1: it walks no more. */
static bool stage_7_boss_start_charge(struct object *object)
{
	object->x_speed = 0;
	object->y_speed = 0;
	object->stage_7_boss.walk_time = 0;
	object->state = STAGE_7_BOSS_CHARGE;
	object->action = STAGE_7_BOSS_WIND_UP;
	stage_7_boss_set_animation(object, 3);
	stage_7_boss_set_hit_box(object, 2);
	uint8_t x_offset = stage_7_boss_hit_boxes[2].box_dz;
	find_nearest_player(object, &x_offset);
	if (game.stage_player_count != 0)
		object->stage_7_boss.charge_direction = direction_to_beside(object, game.nearest_player_found, x_offset);
	else if (game_rules.boss_balance)
		object->stage_7_boss.charge_direction = object->y > 192 ? TURN / 4 : (TURN * 3) / 4;
	else
		object->stage_7_boss.charge_direction = object->x - (int8_t)x_offset > 128 ? 0 : TURN / 2;
	if (game_rules.boss_balance)
		object->action_step = 64;
	else
		set_speeds_from_direction(object, object->stage_7_boss.charge_direction, WALK_HALF_PIXELS(4));
	object->stage_7_boss.charge_time = 160;
	return true;
}

/* Stage 7's boss walking: at its target, decides how to attack; after walking too long without reaching
   it, charges (true: it did either). */
bool stage_7_boss_approach(struct object *object)
{
	struct object *target = object->stage_7_boss.target;

	if (is_left_of(object, target))
	{
		if (object->attributes & OBJECT_FACES_LEFT)
		{
			object->stage_7_boss.walk_time++;
			return false;
		}
	}
	else if (!(object->attributes & OBJECT_FACES_LEFT))
	{
		object->stage_7_boss.walk_time++;
		return false;
	}
	int16_t x_difference = object->x - x_of_target(target);
	int16_t x_distance = x_difference < 0 ? -x_difference : x_difference;
	if (x_distance > 64)
	{
		if (object->stage_7_boss.walk_time + (game_rules.boss_balance ? 1 : 0) < stage_7_boss_charge_waits_by_players[game.player_count - 1])
		{
			object->stage_7_boss.walk_time++;
			return false;
		}
		return stage_7_boss_start_charge(object);
	}
	int16_t y_difference = object->y - y_of_target(target);
	int16_t y_distance = y_difference < 0 ? -y_difference : y_difference;
	if (y_distance > 8)
	{
		object->stage_7_boss.walk_time++;
		return false;
	}
	if (target_is_down(target))
	{
		stage_7_boss_go_idle(object);
		return false;
	}
	object->action_step = 0;
	object->x_speed = 0;
	object->y_speed = 0;
	object->state = STAGE_7_BOSS_ATTACK;
	object->action = 0;
	stage_7_boss_set_animation(object, 1);
	stage_7_boss_face_target(object);
	uint8_t health_lost = game_rules.open_bosses ? 0 : object->stage_7_boss.last_health - object->vitality;
	if (random_byte() < stage_7_boss_quick_attack_chances_by_players[game.player_count - 1] || health_lost >= 20)
	{
		if (game_rules.open_bosses)
			stage_7_boss_guard(object);
		else
			object->stage_7_boss.last_health = object->vitality;
		return true;
	}
	object->action_step = 32;
	return true;
}

/* Stage 7's boss: keeps its target a while, then takes the nearest player; with none present, goes idle. */
void stage_7_boss_pick_target(struct object *object)
{
	if (!find_nearest_player(object, NULL))
	{
		stage_7_boss_go_idle(object);
		return;
	}
	struct object *nearest = game.nearest_player_found;
	struct object *target_player = object->stage_7_boss.target;
	if (target_player == NULL || target_player->flags == OBJECT_FREE || (target_player->state & 0x80) || object->stage_7_boss.target_wait == 0)
	{
		object->stage_7_boss.target_wait = 64;
		object->stage_7_boss.target = nearest;
		return;
	}
	object->stage_7_boss.target_wait--;
}

/* Stage 7's boss takes the direction to the side of its target and the direction to the target itself. */
void stage_7_boss_aim(struct object *object)
{
	struct object *target_player = object->stage_7_boss.target;
	uint8_t side_offset;

	if (is_left_of(target_player, object))
		side_offset = 32;
	else
		side_offset = -32;
	object->stage_7_boss.side_direction = direction_to_beside(object, target_player, side_offset);
	object->stage_7_boss.direction = direction_to(object, target_player);
}

/* Stage 7's boss: turns to face its target. */
void stage_7_boss_face_target(struct object *object)
{
	if (object->stage_7_boss.direction >= TURN / 4 && object->stage_7_boss.direction < (TURN * 3) / 4)
	{
		object->attributes |= OBJECT_FACES_LEFT;
		return;
	}
	object->attributes &= ~OBJECT_FACES_LEFT;
}

/* Stage 7's boss: sets the given animation (stage_7_boss_animations). */
void stage_7_boss_set_animation(struct object *object, uint8_t animation_number)
{
	object->kind = stage_7_boss_animations[animation_number].kind;
	object->animation = stage_7_boss_animations[animation_number].animation | ANIMATION_RESTART;
}

/* Stage 7's boss: sets the given hit box (stage_7_boss_hit_boxes). */
void stage_7_boss_set_hit_box(struct object *object, uint8_t box_number)
{
	take_hit_box(object, &stage_7_boss_hit_boxes[box_number]);
}

/* Stage 7's boss: stops it at the left and right edges of its area. */
void stage_7_boss_keep_in_x(struct object *object)
{
	int16_t next_stage_x = stage_boss_next_x(object);

	if (next_stage_x <= 2224 || next_stage_x >= 2575)
		object->x_speed = 0;
}

/* Stage 7's boss: stops it at the front and back edges of its area. */
void stage_7_boss_keep_in_y(struct object *object)
{
	if (object->state != STAGE_7_BOSS_ENTRANCE)
	{
		uint32_t moved_y = PIXELS(object->y) + object->y_fraction + object->y_speed;
		uint16_t y_low_and_fraction = moved_y;
		uint16_t camera_y_low_and_fraction = PIXELS(game.camera_y) + game.camera_y_fraction;
		bool borrow = y_low_and_fraction < camera_y_low_and_fraction;
		uint8_t area_next_y_pixels = (y_low_and_fraction - camera_y_low_and_fraction) >> 8;
		int16_t screen_y = (((game.camera_y >> 8) + (moved_y >> 16) + borrow) << 8) | area_next_y_pixels;

		if (screen_y <= 120 || screen_y >= 200)
			object->y_speed = 0;
	}
}

/* Stage 7's boss: every so often by the rank, has some of its idle doors let a ninja in. */
void stage_7_boss_order_ninjas(struct object *object)
{
	if (object->state != STAGE_7_BOSS_ENTRANCE && object->vitality != 0 &&
		!(game_rules.boss_balance && object->stage_7_boss.ninjas_let_in > 10))
	{
		object->stage_7_boss.ninja_wait++;
		if (stage_7_boss_door_open_times_by_rank[game.rank / 2] <= object->stage_7_boss.ninja_wait)
		{
			object->stage_7_boss.ninja_wait = 0;
			uint8_t next_door = random_byte() & 3;
			uint8_t ninjas_allowed = (game.player_count + 1) / 2;
			int8_t ninjas_wanted = ninjas_allowed - (game.enemies_present_last_frame - 1);
			if (ninjas_wanted > 0)
			{
				uint8_t ninjas_left = ninjas_wanted;

				do
				{
					stage_7_boss_order_ninja(object, next_door & 3);
					next_door++;
					ninjas_left--;
				} while (ninjas_left != 0);
			}
		}
	}
}

/* Stage 7's boss: the given door, if idle, opens and a ninja comes in at it. */
void stage_7_boss_order_ninja(struct object *object, uint8_t door_number)
{
	struct object *door = object->stage_7_boss.doors[door_number];

	if (door->state != STAGE_7_BOSS_DOOR_IDLE)
		return;
	if (spawn_child_object(door, stage_7_boss_door_ninja_child) != NULL)
	{
		door->state = STAGE_7_BOSS_DOOR_LET_IN;
		if (game_rules.boss_balance)
			object->stage_7_boss.ninjas_let_in++;
	}
}

/* Stage 7's boss stands and goes back to walking. */
void stage_7_boss_stand(struct object *object)
{
	stage_7_boss_set_animation(object, 1);
	stage_7_boss_set_hit_box(object, 0);
	object->flags = (object->flags | OBJECT_HITTABLE) & ~OBJECT_INVULNERABLE;
	object->state = STAGE_7_BOSS_WALK;
	object->action = 0;
	object->action_step = 0;
}

/* Stage 7's boss has no target left: waits. */
void stage_7_boss_go_idle(struct object *object)
{
	object->state = STAGE_7_BOSS_IDLE;
	object->action = 0;
	stage_7_boss_set_animation(object, 10);
	object->flags &= ~OBJECT_HITTABLE;
}

/* Knocks the boss down: it flies up and back from the way it faces. */
static void stage_7_boss_throw_down(struct object *object)
{
	stage_7_boss_set_animation(object, 5);
	object->state = STAGE_7_BOSS_KNOCKED_DOWN;
	object->action = STAGE_7_BOSS_JUMP_RISE;
	object->y_speed = 0;
	object->z_speed = PIXELS(4);
	if (object->stage_7_boss.direction < TURN / 4 || object->stage_7_boss.direction >= (TURN * 3) / 4)
	{
		object->x_speed = -PIXELS(3);
		return;
	}
	object->x_speed = PIXELS(3);
}

/* Stage 7's boss takes a hit: flashes; with no health left it is knocked down; on a heavy hit (or every
   third) it jumps away to the middle or is knocked down, else it flinches. */
void stage_7_boss_take_hit(struct object *object)
{
	stage_boss_stop_struck(object);
	request_palette_effect(40);
	queue_sound(SOUND_BOSS_HIT);
	stage_7_boss_set_hit_box(object, 0);
	if (object->vitality == 0)
	{
		queue_sound_unless_attract(SOUND_BOSS_HIT);
		stage_7_boss_throw_down(object);
		return;
	}
	if (object->hit != HIT_SEND_FLYING && object->stage_7_boss.hits != 2)
	{
		object->stage_7_boss.hits++;
		stage_7_boss_set_animation(object, 4);
		object->state = STAGE_7_BOSS_FLINCH;
		object->action = STAGE_7_BOSS_JUMP_RISE;
		return;
	}
	object->stage_7_boss.hits = 0;
	if (stage_7_boss_jump_away_chances_by_players[game.player_count - 1] < random_byte())
	{
		stage_7_boss_throw_down(object);
		return;
	}
	object->flags = (object->flags & ~OBJECT_HITTABLE) | OBJECT_IN_AIR;
	int16_t object_x = object->x;
	if (object_x <= 224)
	{
		object->attributes |= OBJECT_FACES_LEFT;
		object->x_speed = PIXELS(3);
	}
	else
	{
		object->attributes &= ~OBJECT_FACES_LEFT;
		object->x_speed = -PIXELS(3);
	}
	object->z_speed = PIXELS(9);
	stage_7_boss_set_animation(object, 9);
	object->state = STAGE_7_BOSS_JUMP_AWAY;
	object->action = 0;
}

/* As it attacks at once, it may be that it can not be hurt. */
void stage_7_boss_guard(struct object *object)
{
	uint8_t guard_roll = random_byte() + game.frame_count;

	if (guard_roll < stage_7_boss_guard_chances_by_players[game.player_count - 1])
		object->flags |= OBJECT_INVULNERABLE;
}

/* Stage 7's boss, before it charges: it stands for 64 frames with the charge's sound. */
void stage_7_boss_charge_warning(struct object *object)
{
	stage_7_boss_set_hit_box(object, 0);
	if (!(game.frame_count & 0x3F))
		queue_sound(SOUND_CHARGE);
	if (object->animation_flags & ANIMATION_MARK)
		stage_7_boss_set_hit_box(object, 2);
	if (--object->action_step == 0)
		object->action++;
}

/* Stage 7's boss charges, after a warning. */
void stage_7_boss_charge_warned(struct object *object)
{
	switch (object->action)
	{
	case STAGE_7_BOSS_WIND_UP:
		stage_7_boss_charge_warning(object);
		return;
	case STAGE_7_BOSS_CHARGING + 1:
		stage_7_boss_charging(object);
		return;
	case STAGE_7_BOSS_CHARGE_END + 1:
		stage_7_boss_recover(object);
		return;
	}
}
