/**
 *    Name:        bosses/football_player.c
 *    Description: stage 4's boss, the football player, its football and its charge's line
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    01-01-2027
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (Konami, 1991), decompiled into C by tools/decompile.py with the names of
 *    symbols.txt.
 */
#include "game.h"

/* Runs the football player, stage 4's boss: shows its gauge and runs its state */
void football_player(struct object *object)
{
	stage_boss_set_gauge(object, football_player_gauge_healths, 2);
	switch (object->football_player.phase)
	{
	case FOOTBALL_PLAYER_START:
		football_player_start(object);
		return;
	case FOOTBALL_PLAYER_WAIT_CUE:
		football_player_wait_cue(object);
		return;
	case FOOTBALL_PLAYER_STAND:
	case FOOTBALL_PLAYER_STAND_2:
		football_player_stand(object);
		return;
	case FOOTBALL_PLAYER_RUN_AT_TARGET:
		football_player_run_at_target(object);
		return;
	case FOOTBALL_PLAYER_WANDER:
		football_player_wander(object);
		return;
	case FOOTBALL_PLAYER_APPEAR:
		football_player_appear(object);
		return;
	case FOOTBALL_PLAYER_READY:
		football_player_ready(object);
		return;
	case FOOTBALL_PLAYER_TACKLE:
		football_player_tackle(object);
		return;
	case FOOTBALL_PLAYER_REST:
		football_player_rest(object);
		return;
	case FOOTBALL_PLAYER_THROW:
		football_player_throw(object);
		return;
	case FOOTBALL_PLAYER_THROWING:
		football_player_throwing(object);
		return;
	case FOOTBALL_PLAYER_CHARGE_WINDUP:
		football_player_charge_windup(object);
		return;
	case FOOTBALL_PLAYER_CHARGE:
		football_player_charge(object);
		return;
	case FOOTBALL_PLAYER_HURT_POSE:
		football_player_hurt_pose(object);
		return;
	case FOOTBALL_PLAYER_HURT_POSE_WAIT:
		football_player_hurt_pose_wait(object);
		return;
	case FOOTBALL_PLAYER_FLINCH:
		football_player_flinch(object);
		return;
	case FOOTBALL_PLAYER_KNOCKED_BACK:
		football_player_knocked_back(object);
		return;
	case FOOTBALL_PLAYER_KNOCKED_OUT:
		football_player_knocked_out(object);
		return;
	case FOOTBALL_PLAYER_DEFEATED:
		football_player_defeated(object);
		return;
	case FOOTBALL_PLAYER_START_TACKLE:
		football_player_start_tackle(object);
		return;
	}
}

/* The football it throws: a hit box with damage for 21 frames */
void football_thrown(struct object *object)
{
	if (!(object->flags & OBJECT_INVULNERABLE))
	{
		if (--object->football_thrown.flight_frames == 0)
			object->flags = OBJECT_FREE;
		return;
	}
	stage_boss_activate(object);
	object->kind = KIND_FOOTBALL_PLAYER;
	object->animation = ANIMATION_RESTART | 8;
	stage_boss_set_hit_box(object, football_box);
	object->box_dz = 0;
	object->damage = 8;
	object->attack = HIT_KNOCK_UP;
	object->football_thrown.flight_frames = 21;
}

/* One of the 8 pieces of the line its charge puts in, each from the one before; the 1st, 4th and 7th
   hurt */
void football_line_piece(struct object *object)
{
	if (!(object->flags & OBJECT_INVULNERABLE))
	{
		int8_t step = object->football_line_piece.steps;

		if (step == 4)
		{
			object->football_line_piece.steps++;
			if (game.object_group_count < 7)
			{
				game.object_group_count++;
				spawn_list_2_child(object, football_line_piece_child);
			}
		}
		else if (step <= 4)
			object->football_line_piece.steps++;
		if (--object->football_line_piece.life_frames == 0)
			object->flags = OBJECT_FREE;
		return;
	}
	uint8_t line_piece_number = game.object_group_count;
	if (line_piece_number != 0 && line_piece_number != 3 && line_piece_number != 6)
		object->flags = OBJECT_SHOWN;
	else
	{
		stage_boss_set_hit_box(object, football_line_piece_box);
		object->box_dz = 1;
		object->damage = 12;
		object->attack = HIT_STUN_2;
		object->flags = OBJECT_SHOWN | OBJECT_HITTABLE;
	}
	const struct line_piece *piece_record = &football_player_line_pieces[game.object_group_count];
	object->kind = KIND_FOOTBALL_PLAYER;
	object->animation = piece_record->animation;
	int8_t dx = piece_record->dx;
	if (object->attributes & OBJECT_FACES_LEFT)
		dx = -dx;
	object->x += dx;
	object->football_line_piece.life_frames = 19;
}

/* Sets the football player up: kind, health, its first state, and the marker the story uses */
void football_player_start(struct object *object)
{
	stage_boss_activate(object);
	object->kind = KIND_FOOTBALL_PLAYER;
	object->vitality = 160;
	object->football_player.flinch_health = 160;
	object->football_player.attack_health = 160;
	object->attributes = OBJECT_PRIORITY_2;
	stage_boss_set_state(object, FOOTBALL_PLAYER_WAIT_CUE, 0, ANIMATION_RESTART | 2);
	object->y += 48;
	object->z -= 48;
	object->football_player.hurt_pose = 0x14;
	object->entrance_pending = 0x14;
	game.object_group_count = 0;
	struct object *marker = spawn_child_object(object, football_player_child);
	/* (with no room for it the story goes by the boss himself) */
	if (marker == NULL)
		marker = object;
	game.stage_kept_object = marker;
}

/* Waits for the story's cue that a group of objects is there, then drops to the floor. */
void football_player_wait_cue(struct object *object)
{
	if (game.object_group_count == 0)
		return;
	object->football_player.phase = FOOTBALL_PLAYER_APPEAR;
	object->football_player.wait = 20;
	object->y -= 48;
	object->z = 0;
	object->attributes = 0;
	object->entrance_pending = 0;
}

/* After its wait, marks the boss entering and starts its entrance animation */
void football_player_appear(struct object *object)
{
	if (--object->football_player.wait != 0)
		return;
	game.boss_arrived = 1;
	object->football_player.charge_wait = 134 - game.rank - game.rank;
	stage_boss_set_state(object, FOOTBALL_PLAYER_READY, 0, ANIMATION_RESTART | 3);
}

/* Looks for a player near enough to tackle: the tackle starts after a wait that depends on how many play,
   or at once if it has lost much of its life since the last one. With nobody near it only takes the hits. */
static void football_player_look_for_tackle(struct object *object)
{
	game.reach_x = 60;
	game.reach_y = 12;
	if (!stage_boss_find_near_player(object))
	{
		football_player_check_hit(object);
		return;
	}
	uint8_t health_lost = object->football_player.attack_health - object->vitality;
	if (health_lost < (game_rules.boss_balance ? 8 : 12))
	{
		object->football_player.wait = football_player_attack_delays_by_players[game.player_count - 1];
		object->football_player.phase = FOOTBALL_PLAYER_START_TACKLE;
	}
	else
	{
		object->football_player.attack_health = object->vitality;
		object->football_player.phase = FOOTBALL_PLAYER_START_TACKLE;
		object->football_player.wait = 1;
	}
	object->x_speed = 0;
	object->y_speed = 0;
	football_player_start_tackle(object);
}

/* At its entrance's end takes its stance, hit box and flags and looks for a player to tackle */
void football_player_ready(struct object *object)
{
	if (!(object->animation_flags & ANIMATION_ENDED))
		return;
	game.boss_arrived = 0;
	stage_boss_set_state(object, FOOTBALL_PLAYER_STAND, 20, ANIMATION_RESTART);
	stage_boss_set_hit_box(object, football_player_box);
	object->flags = (object->flags & ~OBJECT_INVULNERABLE) | OBJECT_SHOWN | OBJECT_HITTABLE;
	football_player_look_for_tackle(object);
}

/* Waits, then rests, charges or runs at the nearest player */
void football_player_stand(struct object *object)
{
	if (--object->football_player.wait != 0)
	{
		football_player_check_hit(object);
		return;
	}
	if (--object->football_player.runs_to_rest == 0)
	{
		football_player_start_rest(object);
		return;
	}
	if (--object->football_player.charge_wait == 0)
	{
		football_player_start_charge(object);
		return;
	}
	football_player_start_run(object);
}

/* Runs at the nearest player */
void football_player_start_run(struct object *object)
{
	stage_boss_set_state(object, FOOTBALL_PLAYER_RUN_AT_TARGET, 0, ANIMATION_RESTART | 1);
	struct object *chase_target = enemy_target_nearest_player(object);
	object->football_player.chase_target = chase_target;
	uint8_t direction = stage_boss_offset_ahead_of(chase_target);
	object->football_player.direction = direction_to_beside(object, chase_target, direction);
	object->football_player.speed = WALK_HALF_PIXELS(1);
	football_player_check_hit(object);
}

/* Starts a rest and checks for hits. */
void football_player_start_rest(struct object *object)
{
	stage_boss_set_state(object, FOOTBALL_PLAYER_REST, 0, ANIMATION_RESTART | 5);
	football_player_check_hit(object);
}

/* Runs turning toward its target until its charge is due, now and then wandering */
void football_player_run_at_target(struct object *object)
{
	if (--object->football_player.charge_wait == 0)
	{
		football_player_start_charge(object);
		return;
	}
	if (--object->football_player.runs_to_rest == 0)
	{
		football_player_start_rest(object);
		return;
	}
	struct object *target = object->football_player.chase_target;
	uint8_t direction = direction_to_beside(object, target, stage_boss_offset_ahead_of(target));
	int8_t way_round = direction - object->football_player.direction;
	uint8_t turn;
	if (direction == object->football_player.direction)
		turn = 28;
	else if (way_round < 0)
		turn = 249;
	else
		turn = 7;
	object->football_player.turn = turn;
	turn += object->football_player.direction;
	object->football_player.direction = turn;
	set_speeds_from_direction(object, turn, object->football_player.speed);
	if (!(random_byte() & 0x7F))
	{
		object->football_player.phase = FOOTBALL_PLAYER_WANDER;
		object->football_player.wait = 120;
		object->football_player.turn = 5;
	}
	football_player_run(object);
}

/* Winds up its charge (unhurtable with three or more players) */
void football_player_start_charge(struct object *object)
{
	if (game.player_count > 2)
		stage_boss_shield(object);
	uint8_t players_share = game.player_count / 2;
	object->football_player.charge_wait = 134 - players_share - players_share;
	stage_boss_set_state(object, FOOTBALL_PLAYER_CHARGE_WINDUP, 18, ANIMATION_RESTART | 9);
	football_player_check_hit(object);
}

/* Runs turning at random for its wait, then at its target again */
void football_player_wander(struct object *object)
{
	if (--object->football_player.wait == 0)
	{
		object->football_player.phase = FOOTBALL_PLAYER_RUN_AT_TARGET;
		object->football_player.chase_target = enemy_target_nearest_player(object);
	}
	if (--object->football_player.runs_to_rest == 0)
	{
		football_player_start_rest(object);
		return;
	}
	if (!(random_byte() & ~0xF))
		object->football_player.turn = -object->football_player.turn;
	object->football_player.direction += object->football_player.turn;
	set_speeds_from_direction(object, object->football_player.direction, object->football_player.speed);
	football_player_run(object);
}

/* Stops the football player and turns its run the other way. */
static void football_player_turn_back(struct object *object)
{
	object->football_player.direction -= TURN / 2;
	object->x_speed = 0;
	object->y_speed = 0;
}

/* Turns the football player back at a step of the floor and at the edges of its ground. */
static void football_player_turn_at_edges(struct object *object)
{
	if (floor_ahead(object) & 0xF)
		football_player_turn_back(object);
	else
	{
		int16_t next_x = (PIXELS(object->x) + object->x_fraction + object->x_speed) >> 8;

		if (next_x < 48)
		{
			object->x = 48;
			football_player_turn_back(object);
		}
		else if (next_x <= 384)
		{
			int16_t next_y = (PIXELS(object->y) + object->y_fraction + object->y_speed) >> 8;

			if (next_y < 88)
			{
				object->y = 88;
				football_player_turn_back(object);
			}
			else if (next_y > 368)
			{
				object->y = 368;
				football_player_turn_back(object);
			}
		}
		else
		{
			object->x = 384;
			football_player_turn_back(object);
		}
	}
}

/* Moves it on its run, bounces off the screen's sides and decides to pose, throw, taunt or tackle */
void football_player_run(struct object *object)
{
	uint8_t attributes = 0;

	if (object->x_speed < 0)
		attributes = OBJECT_FACES_LEFT;
	if (!((attributes ^ object->attributes) & 0x40))
		object->football_player.wrong_way = 0;
	else if (++object->football_player.wrong_way >= 16)
	{
		object->attributes = attributes;
		object->football_player.wrong_way = 0;
	}
	if (!((object->x_fraction + object->y_fraction) & 0x3C))
		object->football_player.speed = ((((255 - object->vitality) / 2 + football_player_speed_ranges_by_rank[game.rank / 2]) * random_byte()) >> 8) + WALK_HALF_PIXELS(1);
	football_player_turn_at_edges(object);
	if (object->vitality < 96 && object->football_player.hurt_pose != 0)
	{
		object->football_player.hurt_pose = 0;
		if (!(object->football_player.direction & 0xE0))
		{
			stage_boss_set_state(object, FOOTBALL_PLAYER_HURT_POSE, 0, ANIMATION_RESTART | 12);
			football_player_check_hit(object);
			return;
		}
	}
	if (--object->football_player.throw_wait == 0)
	{
		uint8_t players_share = game.player_count * 2;

		object->football_player.throw_wait = 198 - players_share - players_share - players_share;
		stage_boss_set_state(object, FOOTBALL_PLAYER_THROW, 24, ANIMATION_RESTART | 6);
		football_player_check_hit(object);
		return;
	}
	if (!stage_boss_any_player_down())
	{
		football_player_look_for_tackle(object);
		return;
	}
	uint8_t phase, wait;
	if (game.player_count == 1)
	{
		phase = FOOTBALL_PLAYER_STAND_2;
		wait = 254;
	}
	else
	{
		phase = FOOTBALL_PLAYER_STAND_2;
		wait = 80;
		if (!(random_byte() & 3))
		{
			phase = FOOTBALL_PLAYER_STAND_2;
			wait = 100;
		}
	}
	stage_boss_set_state(object, phase, wait, ANIMATION_RESTART | 16);
	football_player_check_hit(object);
}

/* After its wait, tackles: attack animation, hit box, unhurtable */
void football_player_start_tackle(struct object *object)
{
	if (--object->football_player.wait != 0)
	{
		football_player_check_hit(object);
		return;
	}
	stage_boss_set_state(object, FOOTBALL_PLAYER_TACKLE, 40, ANIMATION_RESTART | 4);
	object->box_width = 28;
	object->box_dx = 28;
	if (!game_rules.open_bosses)
		stage_boss_shield(object);
	stage_boss_face_nearest_player(object);
	object->football_player.wrong_way = 0;
	football_player_tackle(object);
}

/* Its tackle's damage on the attack frames, back to standing when done */
void football_player_tackle(struct object *object)
{
	stage_boss_attack_frame(object, 12, HIT_KNOCK_UP);
	if (object->football_player.charge_wait != 1)
		object->football_player.charge_wait--;
	if (object->football_player.throw_wait != 1)
		object->football_player.throw_wait--;
	if (--object->football_player.wait != 0)
	{
		football_player_check_hit(object);
		return;
	}
	stage_boss_set_state(object, FOOTBALL_PLAYER_STAND, 20, ANIMATION_RESTART);
	stage_boss_set_hit_box(object, football_player_box);
	object->flags = (object->flags & ~OBJECT_INVULNERABLE) | OBJECT_SHOWN | OBJECT_HITTABLE;
	football_player_look_for_tackle(object);
}

/* Rests until its animation ends, then runs again */
void football_player_rest(struct object *object)
{
	if (!(object->animation_flags & ANIMATION_ENDED))
	{
		football_player_check_hit(object);
		return;
	}
	football_player_start_run(object);
}

/* After its wait, throws a football */
void football_player_throw(struct object *object)
{
	if (--object->football_player.wait != 0)
	{
		football_player_shield_if_crowded(object);
		return;
	}
	stage_boss_set_state(object, FOOTBALL_PLAYER_THROWING, 0, ANIMATION_RESTART | 7);
	spawn_list_2_child(object, football_player_throw_child);
	queue_sound(SOUND_FOOTBALL_THROWN);
	football_player_check_hit(object);
}

/* Makes it unhurtable when three or four play */
void football_player_shield_if_crowded(struct object *object)
{
	if (game.player_count > 2)
		stage_boss_shield(object);
	football_player_check_hit(object);
}

/* Its throw's animation, hurting on the attack frames */
void football_player_throwing(struct object *object)
{
	object->flags |= OBJECT_SHOWN | OBJECT_HITTABLE;
	uint8_t frame = object->animation_flags;
	if (!(frame & ANIMATION_ENDED))
	{
		if (!(frame & ANIMATION_MARK))
		{
			object->damage = 0;
			object->attack = HIT_NONE;
		}
		else
		{
			object->damage = 4;
			object->attack = HIT_KNOCK_UP;
		}
		football_player_check_hit(object);
		return;
	}
	stage_boss_set_state(object, FOOTBALL_PLAYER_STAND, 20, ANIMATION_RESTART);
	stage_boss_set_hit_box(object, football_player_box);
	object->flags = (object->flags & ~OBJECT_INVULNERABLE) | OBJECT_SHOWN | OBJECT_HITTABLE;
	football_player_look_for_tackle(object);
}

/* Waits out the charge's wind-up, then charges */
void football_player_charge_windup(struct object *object)
{
	if (--object->football_player.wait != 0 && !(object->animation_flags & ANIMATION_ENDED))
	{
		football_player_shield_if_crowded(object);
		return;
	}
	stage_boss_set_state(object, FOOTBALL_PLAYER_CHARGE, 0, ANIMATION_RESTART | 10);
	object->flags = OBJECT_SHOWN | OBJECT_HITTABLE;
	football_player_check_hit(object);
}

/* Charges: on the animation's marked frame a line of pictures goes out in front of it. */
void football_player_charge(struct object *object)
{
	object->flags |= OBJECT_SHOWN | OBJECT_HITTABLE;
	uint8_t frame = object->animation_flags;
	if (frame & ANIMATION_ENDED)
	{
		stage_boss_set_state(object, FOOTBALL_PLAYER_STAND, 20, ANIMATION_RESTART);
		stage_boss_set_hit_box(object, football_player_box);
		object->flags = (object->flags & ~OBJECT_INVULNERABLE) | OBJECT_SHOWN | OBJECT_HITTABLE;
		football_player_look_for_tackle(object);
		return;
	}
	if (frame & ANIMATION_MARK)
	{
		spawn_list_2_child(object, football_player_charge_child);
		game.object_group_count = 0;
		queue_sound(SOUND_FOOTBALL_PLAYER_CHARGES);
	}
	football_player_check_hit(object);
}

/* The pose it strikes once when its health falls under 96 */
void football_player_hurt_pose(struct object *object)
{
	if (object->animation_flags & ANIMATION_ENDED)
		stage_boss_set_state(object, FOOTBALL_PLAYER_HURT_POSE_WAIT, 120, ANIMATION_RESTART | 2);
	football_player_check_hit(object);
}

/* Waits after the pose, then takes its stance again */
void football_player_hurt_pose_wait(struct object *object)
{
	if (--object->football_player.wait == 0)
	{
		object->football_player.charge_wait = 134 - game.rank - game.rank;
		stage_boss_set_state(object, FOOTBALL_PLAYER_READY, 0, ANIMATION_RESTART | 3);
		return;
	}
	football_player_check_hit(object);
}

/* Flinches until its animation ends */
void football_player_flinch(struct object *object)
{
	if (!(object->animation_flags & ANIMATION_ENDED))
		return;
	stage_boss_set_state(object, FOOTBALL_PLAYER_STAND, 6, ANIMATION_RESTART);
	stage_boss_set_hit_box(object, football_player_box);
	object->flags = (object->flags & ~OBJECT_INVULNERABLE) | OBJECT_SHOWN | OBJECT_HITTABLE;
	football_player_look_for_tackle(object);
}

/* Knocked back; stands up when it lands */
void football_player_knocked_back(struct object *object)
{
	if (!stage_boss_move_on_screen(object))
		return;
	stage_boss_set_state(object, FOOTBALL_PLAYER_READY, 0, ANIMATION_RESTART | 3);
}

/* Beaten and thrown; after landing goes to its last state with a cry */
void football_player_knocked_out(struct object *object)
{
	if (stage_boss_move_on_screen(object))
	{
		if (--object->football_player.wait == 0)
		{
			object->football_player.phase = FOOTBALL_PLAYER_DEFEATED;
			object->football_player.wait = 120;
			queue_sound(VOICE_FOOTBALL_PLAYER_OUT);
		}
	}
}

/* Blinks out; then plays area_clear, marks the boss beaten and moves the stage on */
void football_player_defeated(struct object *object)
{
	if (!stage_boss_blink_out(object, POINTS_30))
		return;
	queue_sound_unless_attract(SONG_AREA_CLEAR);
	stage_boss_is_beaten();
}

/* Its hits: a flinch, a knock back, or beaten (boss_defeated) and thrown */
void football_player_check_hit(struct object *object)
{
	if (!stage_boss_check_hit(object, football_player_beaten_vitality))
		return;
	if (object->vitality == 0)
	{
		queue_sound(SOUND_STOP);
		queue_sound_unless_attract(SONG_BOSS_DEFEATED);
		stage_boss_set_state(object, FOOTBALL_PLAYER_KNOCKED_OUT, 120, ANIMATION_RESTART | 15);
		stage_boss_knock_away(object, PIXELS(6), PIXELS(4));
		return;
	}
	request_palette_effect(14);
	uint8_t health_lost = object->football_player.flinch_health - object->vitality;
	if (health_lost <= 8)
	{
		stage_boss_set_state(object, FOOTBALL_PLAYER_FLINCH, 6, ANIMATION_RESTART | 13);
		return;
	}
	object->football_player.flinch_health = object->vitality;
	stage_boss_set_state(object, FOOTBALL_PLAYER_KNOCKED_BACK, 6, ANIMATION_RESTART | 14);
	stage_boss_knock_away(object, PIXELS(6), PIXELS(4));
	object->z++;
	football_player_knocked_back(object);
}
