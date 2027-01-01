/**
 *    Name:        bosses/stage_bosses.c
 *    Description: what the bosses of stages 3, 4 and 5 share: states, hit checks, the floor, targets
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    01-01-2027
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (Konami, 1991), decompiled into C by tools/decompile.py with the names of
 *    symbols.txt.
 */
#include "game.h"

/* True when a player in play is in a state its class marks negative (down or hurt): the bosses taunt
   then */
bool stage_boss_any_player_down(void)
{
	uint8_t bits_from_marge = game.players_playing;

	if (!(bits_from_marge & 1) || !(game.objects[0].state & 0x80))
	{
		uint8_t bits_from_homer = bits_from_marge >> 1;

		if (!(bits_from_homer & 1) || !(game.objects[2].state & 0x80))
		{
			uint8_t bits_from_bart = bits_from_homer >> 1;
			uint8_t playing_bits = bits_from_bart >> 1;

			if ((!(bits_from_bart & 1) || !(game.objects[4].state & 0x80)) && (!(playing_bits & 1) || !(game.objects[6].state & 0x80)))
				return false;
		}
	}
	return true;
}

/* Stops the boss and gives it an animation, a state and that state's wait */
void stage_boss_set_state(struct object *object, uint8_t phase, uint8_t wait, uint8_t animation_number)
{
	object->animation = animation_number;
	object->x_speed = 0;
	object->y_speed = 0;
	object->stage_boss.phase = phase;
	object->stage_boss.wait = wait;
}

/* Marks the boss as in the air. */
void stage_boss_set_airborne(struct object *object)
{
	object->flags |= OBJECT_IN_AIR;
}

/* Clears the in-the-air mark of the boss's flags as it lands */
void stage_boss_clear_airborne(struct object *object)
{
	object->flags &= ~OBJECT_IN_AIR;
}

/* Throws the boss up and away from its attacker or the screen's edge, and marks it in the air */
void stage_boss_knock_away(struct object *object, int16_t z_speed, int16_t knock_speed)
{
	object->z_speed = z_speed;
	int16_t x_place;
	if (floor_ahead_x(object) == 0)
		x_place = object->x;
	else
	{
		x_place = object->x;
		if (x_place > 224)
		{
			if (x_place > 224)
			{
				object->x_speed = -knock_speed;
				stage_boss_set_airborne(object);
				return;
			}
			x_place = object->x;
		}
	}
	if (x_place < 120)
	{
		if (knock_speed >= 0)
			object->x_speed = knock_speed;
		else
			object->x_speed = -knock_speed;
		stage_boss_set_airborne(object);
		return;
	}
	if (x_place <= 312)
	{
		/* (stage 3's second boss goes with the first one, which was hit: to the right) */
		if (object->hit_by == NULL || !(object->hit_by->attributes & OBJECT_FACES_LEFT))
			object->x_speed = knock_speed;
		else
			object->x_speed = -knock_speed;
	}
	else if (knock_speed >= 0)
		object->x_speed = -knock_speed;
	else
		object->x_speed = knock_speed;
	stage_boss_set_airborne(object);
}

/* Unused: meant to mark the obstacle that beat the boss, though its two tests of the hit can never both
   pass. */
void unused_stage_boss_mark_obstacle_hitter(struct object *object)
{
	int8_t hit = object->hit;

	if (hit < 0x10)
		return;
	if (hit == -1)
	{
		struct object *hitter = object->hit_by;

		if (hitter->kind == KIND_OBSTACLES)
			hitter->enemy_class = ENEMY_CLASS_GOON;
	}
}

/* Gives the offset 24 pixels in front of the other object, by the way it faces. */
uint8_t stage_boss_offset_ahead_of(struct object *other)
{
	uint8_t offset = 24;

	if (other->attributes & OBJECT_FACES_LEFT)
		offset = -offset;
	return offset;
}

/* Stops the boss at the screen's sides and keeps it on the floor */
bool stage_boss_move_on_screen(struct object *object)
{
	int16_t next_x = (PIXELS(object->x) + object->x_fraction + object->x_speed) >> 8;

	if (next_x >= 112)
	{
		if (next_x <= 320 || object->x_speed < 0)
			return stage_boss_follow_floor(object);
		return stage_boss_stop_on_floor(object);
	}
	if (object->x_speed >= 0)
		return stage_boss_follow_floor(object);
	return stage_boss_stop_on_floor(object);
}

/* The boss takes the priority and the height of the floor under it and falls to it, or stops there when it
   is lower than the floor. */
static bool stage_boss_take_floor(struct object *object, uint8_t floor_value)
{
	object->attributes = (object->attributes & ~OBJECT_PRIORITY) | (floor_value & OBJECT_PRIORITY);
	int16_t floor_height = FLOOR_HEIGHT(floor_value);
	if (object->z < floor_height)
	{
		object->y_speed = 0;
		return stage_boss_stop_on_floor(object);
	}
	object->floor_z = floor_height;
	return stage_boss_settle(object, floor_height);
}

/* Stops the boss where there is no floor, takes the floor's priority and height, and falls to it */
bool stage_boss_follow_floor(struct object *object)
{
	uint8_t cell = floor_ahead(object);

	if (!(cell & 0x80))
		return stage_boss_take_floor(object, cell);
	cell = floor_ahead_x(object);
	if (!(cell & 0x80))
	{
		object->y_speed = 0;
		return stage_boss_take_floor(object, cell);
	}
	object->x_speed = 0;
	cell = floor_ahead_y(object);
	if (!(cell & 0x80))
		return stage_boss_take_floor(object, cell);
	object->y_speed = 0;
	return stage_boss_stop_on_floor(object);
}

/* Stops the boss's x speed and settles it on its floor height */
bool stage_boss_stop_on_floor(struct object *object)
{
	object->x_speed = 0;
	return stage_boss_settle(object, object->floor_z);
}

/* Pulls the boss down to its floor; on landing stops it and clears its in-the-air mark */
bool stage_boss_settle(struct object *object, int16_t z)
{
	if (z < object->z)
	{
		object->z_speed -= PIXELS(3) / 8;
		return false;
	}
	object->z = z;
	if (object->z_speed != 0)
	{
		object->z_speed = 0;
		stage_boss_clear_airborne(object);
	}
	return true;
}

/* Sets the object active and shown. */
void stage_boss_activate(struct object *object)
{
	object->flags = OBJECT_SHOWN | OBJECT_HITTABLE;
}

/* Returns a player's object, taking a random slot and going on from it to the first one in use. */
struct object *stage_boss_pick_random_player(void)
{
	struct object *player = stage_boss_next_player_slot(&game.objects[(random_byte() & 3) * 2]);

	if (player->flags != OBJECT_FREE)
		return player;
	player = stage_boss_next_player_slot(player);
	if (player->flags != OBJECT_FREE)
		return player;
	player = stage_boss_next_player_slot(player);
	if (player->flags == OBJECT_FREE)
		player = stage_boss_next_player_slot(player);
	return player;
}

/* The next player's slot after the one given, wrapping from Lisa's to Marge's. */
struct object *stage_boss_next_player_slot(struct object *player)
{
	player = player + 2;
	if (player == &game.objects[8])
		return &game.objects[0];
	return player;
}

/* Turns game.turning_direction 5 of the 256 in a turn toward the other object (a point 5 pixels beside
   it), the shorter way round. */
void stage_boss_turn_toward(struct object *object, struct object *other)
{
	uint8_t side_direction = direction_to_beside(object, other, 5);
	uint8_t turn = 5;
	int8_t way_round = side_direction - game.turning_direction;

	if (way_round < 0)
		turn = -turn;
	game.turning_direction += turn;
}

/* Notes which player's attack beat the boss, for the score. */
void stage_boss_note_beater(struct object *object)
{
	object->points = object->hit_by->shadow_player & ~SHADOW;
}

/* Asks the score routine to award the beater one score step */
void stage_boss_award_score(struct object *object, uint8_t points)
{
	object->points |= POINTS_DUE | points_of_its_own(points);
}

/* Looks for the first player in play within reach_x and reach_y of the boss; says whether there is one. */
bool stage_boss_find_near_player(struct object *object)
{
	uint8_t playing_bits = game.players_playing;
	bool player_near = stage_boss_player_is_near(object, &game.objects[0], playing_bits);

	playing_bits >>= 1;
	if (!player_near)
	{
		player_near = stage_boss_player_is_near(object, &game.objects[2], playing_bits);
		playing_bits >>= 1;
		if (!player_near)
		{
			player_near = stage_boss_player_is_near(object, &game.objects[4], playing_bits);
			playing_bits >>= 1;
			if (!player_near)
				player_near = stage_boss_player_is_near(object, &game.objects[6], playing_bits);
		}
	}
	return player_near;
}

/* Says whether the given player is in play and within reach_x and reach_y. */
bool stage_boss_player_is_near(struct object *object, struct object *player, uint8_t playing_bits)
{
	if (!(playing_bits & 1))
		return false;
	int16_t distance = object->x - player->x;
	int16_t x_distance = distance < 0 ? -distance : distance;
	if (game.reach_x <= x_distance)
		return false;
	distance = object->y - player->y;
	distance = distance < 0 ? -distance : distance;
	return game.reach_y > distance;
}

/* True when a player's object is in the air (its height not 0) */
bool stage_boss_any_player_off_floor(void)
{
	bool player_off_floor = stage_boss_player_off_floor(&game.objects[0]);

	if (!player_off_floor)
	{
		player_off_floor = stage_boss_player_off_floor(&game.objects[2]);
		if (!player_off_floor)
		{
			player_off_floor = stage_boss_player_off_floor(&game.objects[4]);
			if (!player_off_floor)
				player_off_floor = stage_boss_player_off_floor(&game.objects[6]);
		}
	}
	return player_off_floor;
}

/* Says whether the given player is in use and off the floor. */
bool stage_boss_player_off_floor(struct object *object)
{
	if (object->flags == OBJECT_FREE)
		return false;
	return object->z != 0;
}

/* Makes the boss invulnerable. */
void stage_boss_shield(struct object *object)
{
	object->flags |= OBJECT_INVULNERABLE;
}

/* Makes the boss hurtable again */
void stage_boss_unshield(struct object *object)
{
	object->flags &= ~OBJECT_INVULNERABLE;
}

/* A blow lands on the boss: it hits nothing meanwhile, and a player who gave the blow has it noted. */
void stage_boss_take_blow(struct object *object, int8_t hit)
{
	object->damage = 0;
	object->attack = HIT_NONE;
	struct object *striker = object->hit_by;
	if (is_player(striker))
	{
		striker->player.blow_landed = hit;
		striker->player.object_hit = object;
	}
	object->flags = OBJECT_SHOWN;
}

/* Takes a player's blow that landed on the boss and says whether there was one (false when none); when
   its health is then at or below the limit for the players in the game, makes it 0 (beaten) and notes
   who beat it. */
bool stage_boss_check_hit(struct object *object, const uint8_t *health_limits)
{
	if (!(object->flags & OBJECT_WAS_HIT))
		return false;
	int8_t hit = object->hit;
	if (hit < 0x11)
		return false;
	stage_boss_take_blow(object, hit);
	uint8_t health = object->vitality;
	uint8_t players = game.player_count;
	if (health <= health_limits[players])
		health = object->vitality;
	if (health <= health_limits[players])
	{
		object->vitality = 0;
		stage_boss_note_beater(object);
	}
	queue_sound(SOUND_BOSS_HIT);
	return true;
}

/* Blinks the beaten boss for its wait, then removes it and awards its score (true when gone) */
bool stage_boss_blink_out(struct object *object, uint8_t points)
{
	object->flags = (object->flags ^ OBJECT_SHOWN) | OBJECT_INVULNERABLE;
	if (--object->stage_boss.wait != 0)
		return false;
	object->flags = OBJECT_FREE;
	stage_boss_award_score(object, points);
	return true;
}

/* Gives the boss its attack's damage on the animation's attack frames, and says whether the animation
   ended */
bool stage_boss_attack_frame(struct object *object, uint8_t damage, uint8_t attack)
{
	if (object->animation_flags & ANIMATION_MARK)
		stage_boss_unshield(object);
	else
	{
		damage = 0;
		attack = HIT_NONE;
	}
	object->damage = damage;
	object->attack = attack;
	return (object->animation_flags & ANIMATION_ENDED) != 0;
}

/* Copies a hit box record into the boss's hit box. */
void stage_boss_set_hit_box(struct object *object, const struct boss_box *box)
{
	object->box_width = box->width;
	object->box_depth = box->depth;
	object->box_height = box->height;
	object->box_dx = box->dx;
	object->box_dz = box->height;
}

/* Turns the boss toward the nearest player. */
void stage_boss_face_nearest_player(struct object *object)
{
	struct object *target_player = enemy_target_nearest_player(object);

	object->attributes &= ~OBJECT_FACES_LEFT;
	if (is_left_of(target_player, object))
		object->attributes |= OBJECT_FACES_LEFT;
}

/* Sets the boss's speeds toward direction, at the speed the table gives for the rank. */
void stage_boss_walk_by_rank(struct object *object, const uint8_t *speeds_by_rank, uint8_t direction)
{
	set_speeds_from_direction(object, direction, speeds_by_rank[game.rank / 2]);
}

/* Unused: tests whether the boss stands still (both speeds zero). */
void unused_stage_boss_is_still(struct object *object)
{
	if (object->x_speed != 0 || object->y_speed != 0)
		return;
}

/* Shades the boss's colours by its health with the palette effects of the row given, each step standing
   for the health the table gives for the players in play. */
void stage_boss_set_gauge(struct object *object, const uint8_t *piece_health_by_players, uint8_t gauge_number)
{
	boss_shade_by_vitality(object, piece_health_by_players[game.player_count], gauge_number);
}

/* Turns the boss's colours to the new level if it is lower than the one they have. */
static void boss_shade_lower(struct object *object)
{
	uint8_t shade_level = game.shade_new_level;

	if (shade_level < object->boss_shade.shade_level)
	{
		object->boss_shade.shade_level = shade_level;
		game.palette_request_kind = PALETTE_REQUEST_SHADE;
		uint16_t normal = hurt_effect_rows[game.shade_effect_row][game.shade_new_level];
		request_palette_effect_in_slot(object->boss_shade.shade_job, normal);
	}
}

/* Turns the boss's colours by how much of its vitality is left, in 5 steps of the size given, with the
   palette effects of the row of hurt_effect_rows given; the first call starts the row's normal effect
   and keeps its job. */
void boss_shade_by_vitality(struct object *object, uint8_t step, uint8_t row)
{
	game.shade_effect_row = row;
	game.shade_new_level = 0;
	if (object->vitality == 0)
	{
		if (object->boss_shade.shade_job != NULL)
			boss_shade_lower(object);
		return;
	}
	if (object->boss_shade.shade_job == NULL)
	{
		object->boss_shade.shade_level = 5;
		object->boss_shade.full_vitality = object->vitality;
		object->boss_shade.shade_job = request_palette_effect(hurt_effect_rows[game.shade_effect_row][0]);
		return;
	}
	uint8_t shade_vitality_over = object->boss_shade.full_vitality - step * 5;
	shade_vitality_over = object->vitality - shade_vitality_over;
	uint8_t threshold = step;
	game.shade_new_level++;
	while (threshold < shade_vitality_over)
	{
		threshold += step;
		if (++game.shade_new_level == 5)
			return;
	}
	boss_shade_lower(object);
}
