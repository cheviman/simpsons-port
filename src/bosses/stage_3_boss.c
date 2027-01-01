/**
 *    Name:        bosses/stage_3_boss.c
 *    Description: stage 3's two bosses
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    01-01-2027
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (Konami, 1991), decompiled into C by tools/decompile.py with the names of
 *    symbols.txt.
 */
#include "game.h"

/* Runs one of stage 3's two bosses by its state */
void stage_3_boss(struct object *object)
{
	object->damage = 0;
	object->attack = HIT_NONE;
	switch (object->stage_3_boss.phase)
	{
	case STAGE_3_BOSS_START:
		stage_3_boss_start(object);
		return;
	case STAGE_3_BOSS_ENTER:
		stage_3_boss_enter(object);
		return;
	case STAGE_3_BOSS_ARRIVE:
		stage_3_boss_arrive(object);
		return;
	case STAGE_3_BOSS_WAIT:
		stage_3_boss_wait(object);
		return;
	case STAGE_3_BOSS_WALK:
		stage_3_boss_walk(object);
		return;
	case STAGE_3_BOSS_LEAP:
		stage_3_boss_leap(object);
		return;
	case STAGE_3_BOSS_ATTACK:
		stage_3_boss_attack(object);
		return;
	case STAGE_3_BOSS_STRIKE:
	case STAGE_3_BOSS_STRIKE_2:
		stage_3_boss_strike(object);
		return;
	case STAGE_3_BOSS_FOLLOW_UP:
		stage_3_boss_follow_up(object);
		return;
	case STAGE_3_BOSS_REACH_PARTNER:
		stage_3_boss_reach_partner(object);
		return;
	case STAGE_3_BOSS_FOLLOW_PARTNER:
		stage_3_boss_head_to_partner(object);
		return;
	case STAGE_3_BOSS_JOIN:
		stage_3_boss_join(object);
		return;
	case STAGE_3_BOSS_JUMP_ON:
		stage_boss_move_on_screen(object);
		return;
	case STAGE_3_BOSS_TOGETHER:
		stage_3_boss_together(object);
		return;
	case STAGE_3_BOSS_PARTNER_READY:
		stage_3_boss_partner_ready(object);
		return;
	case STAGE_3_BOSS_PAUSE:
		stage_3_boss_pause(object);
		return;
	case STAGE_3_BOSS_FLINCH:
		stage_3_boss_flinch(object);
		return;
	case STAGE_3_BOSS_KNOCKED:
		stage_3_boss_knocked(object);
		return;
	case STAGE_3_BOSS_DOWN:
		stage_3_boss_down(object);
		return;
	case STAGE_3_BOSS_DEFEATED:
		stage_3_boss_defeated(object);
		return;
	case STAGE_3_BOSS_PUSH:
		stage_3_boss_push(object);
		return;
	}
}

/* Sets a boss up; the first puts in the second and links them */
void stage_3_boss_start(struct object *object)
{
	if (object->stage_3_boss.second == 0)
	{
		struct object *partner = spawn_child_object(object, stage_3_boss_child);

		/* (it waits for there to be room for both) */
		if (partner == NULL)
			return;
		/* (79 to 82 frames, by which object the first is) */
		partner->stage_3_boss.join_wait = 74 + (3 * object_number(object) + 2) / 8;
		object->stage_3_boss.partner = partner;
		partner->stage_3_boss.partner = object;
	}
	object->vitality = 128;
	object->kind = KIND_GANGSTER_2;
	if (object->stage_3_boss.second != 0)
	{
		object->vitality = 192;
		object->kind = KIND_GANGSTER;
	}
	object->attributes = OBJECT_FACES_LEFT;
	object->stage_3_boss.phase++;
	object->entrance_pending = 1;
}

/* When the stage lets it, comes in from the right and opens the boss door, with its sound */
void stage_3_boss_enter(struct object *object)
{
	if (game.stage_scrolls_on)
		return;
	object->entrance_pending = 0;
	game.boss_arrived = 1;
	object->flags = OBJECT_SHOWN;
	object->attributes = OBJECT_FACES_LEFT | OBJECT_PRIORITY_2;
	object->x = 416;
	object->y = 232;
	stage_boss_set_state(object, STAGE_3_BOSS_ARRIVE, 224, ANIMATION_RESTART | 1);
	int16_t x_speed = -PIXELS(3) / 4;
	if (object->stage_3_boss.second != 0)
		x_speed = -PIXELS(9) / 8;
	object->x_speed = x_speed;
	object->y_speed = -PIXELS(1) / 8;
	game.stage_kept_object->boss_door.open = 1;
	queue_sound(SOUND_DOOR_OPENS);
}

/* Arrives, with its cry, and waits */
void stage_3_boss_arrive(struct object *object)
{
	if (--object->stage_3_boss.wait != 0)
	{
		if (object->stage_3_boss.wait != 20)
			return;
		game.stage_kept_object->boss_door.open = 0;
		queue_sound(SOUND_DOOR_OPENS);
		return;
	}
	stage_boss_set_state(object, STAGE_3_BOSS_WAIT, 192, ANIMATION_RESTART | 9);
	if (object->stage_3_boss.second != 0)
		return;
	queue_sound(VOICE_BOSS_ARRIVES);
	spawn_list_2_child(object, stage_3_boss_arrive_child);
}

/* Waits, then walks */
void stage_3_boss_wait(struct object *object)
{
	if (--object->stage_3_boss.wait == 0)
		stage_3_boss_start_walk(object);
}

/* Takes the carrying state (13) and picks a target */
void stage_3_boss_start_together(struct object *object)
{
	stage_boss_set_state(object, STAGE_3_BOSS_TOGETHER, 0, ANIMATION_RESTART | 7);
	stage_3_boss_pick_target(object);
}

/* Starts walking and picks a target */
void stage_3_boss_start_walk(struct object *object)
{
	object->attributes &= ~OBJECT_PRIORITY;
	stage_boss_set_state(object, STAGE_3_BOSS_WALK, 0, ANIMATION_RESTART | 1);
	stage_3_boss_pick_target(object);
}

/* Its hit box, then its target: the nearest player for the first, a random one for the second */
void stage_3_boss_pick_target(struct object *object)
{
	stage_3_boss_set_hit_box(object, stage_3_boss_box);
	object->flags = (object->flags | OBJECT_SHOWN | OBJECT_HITTABLE) & ~OBJECT_INVULNERABLE;
	struct object *chase_target;
	if (object->stage_3_boss.second != 0)
		chase_target = stage_boss_pick_random_player();
	else
		chase_target = enemy_target_nearest_player(object);
	object->stage_3_boss.chase_target = chase_target;
	object->stage_3_boss.direction = direction_to(object, chase_target);
	stage_3_boss_taunt(object);
}

/* Walks carrying its partner, and attacks a player in reach at random */
void stage_3_boss_together(struct object *object)
{
	if (object->stage_3_boss.second != 0)
	{
		stage_3_boss_update(object);
		return;
	}
	struct object *partner = object->stage_3_boss.partner;
	partner->x = object->x;
	partner->x_fraction = object->x_fraction;
	partner->x_speed = object->x_speed;
	partner->y = object->y;
	partner->y_fraction = object->y_fraction;
	partner->y_speed = object->y_speed;
	partner->z = object->z;
	partner->z_fraction = object->z_fraction;
	partner->z_speed = object->z_speed;
	struct object *target = object->stage_3_boss.chase_target;
	int16_t distance = object->x - target->x;
	int16_t apart = distance < 0 ? -distance : distance;
	if (apart < 74)
	{
		distance = object->y - target->y;
		apart = distance < 0 ? -distance : distance;
		if (apart < 18 && (random_byte() & 0x30))
		{
			stage_3_boss_attack_or_wait(object, target);
			return;
		}
	}
	stage_3_boss_move(object, target);
}

/* Walks at its target, stopping after a while, and attacks it in reach */
void stage_3_boss_walk(struct object *object)
{
	if (--object->stage_3_boss.walk_time != 0)
	{
		struct object *target = object->stage_3_boss.chase_target;
		int16_t distance = object->x - target->x;
		int16_t apart = distance < 0 ? -distance : distance;

		if (apart < 58)
		{
			distance = object->y - target->y;
			apart = distance < 0 ? -distance : distance;
			if (apart < 10 && ((random_byte() + object->stage_3_boss.second) & 0x30))
			{
				stage_3_boss_attack_or_wait(object, target);
				return;
			}
		}
		stage_3_boss_move(object, target);
		return;
	}
	stage_boss_set_state(object, STAGE_3_BOSS_PUSH, 0, ANIMATION_RESTART | 3);
	stage_3_boss_push(object);
}

/* Faces its target and attacks now or after a pause */
void stage_3_boss_attack_or_wait(struct object *object, struct object *target)
{
	stage_3_boss_set_hit_box(object, stage_3_boss_attack_box);
	object->attributes |= OBJECT_FACES_LEFT;
	if (is_left_of(object, target))
		object->attributes &= ~OBJECT_FACES_LEFT;
	object->x_speed = 0;
	object->y_speed = 0;
	object->stage_3_boss.phase = STAGE_3_BOSS_ATTACK;
	if ((game.player_count == 1 || target->z == 0) && ((random_byte() ^ object->stage_3_boss.second) & 0xF) <= stage_3_boss_slow_attack_chances_by_players[game.player_count - 1])
		object->stage_3_boss.wait = 14;
	else
		object->stage_3_boss.wait = 1;
	stage_3_boss_update(object);
}

/* Turns toward its target and moves on */
void stage_3_boss_move(struct object *object, struct object *target)
{
	bool facing = (object->attributes & OBJECT_FACES_LEFT) != 0;

	if (!is_left_of(object, target))
	{
		if (!facing)
		{
			object->attributes |= OBJECT_FACES_LEFT;
			object->animation_flags |= ANIMATION_DRAW_NOW;
		}
	}
	else if (facing)
	{
		object->attributes &= ~OBJECT_FACES_LEFT;
		object->animation_flags |= ANIMATION_DRAW_NOW;
	}
	game.turning_direction = object->stage_3_boss.direction;
	stage_boss_turn_toward(object, target);
	object->stage_3_boss.direction = game.turning_direction;
	stage_3_boss_walk_speed(object, object->stage_3_boss.direction);
	object->x_speed *= 2;
	stage_boss_move_on_screen(object);
	stage_3_boss_taunt(object);
}

/* Picks its attack: a strike, or at a player who is attacking a leap (the second) or the follow-up
   strike (the first); carrying, the carried one's */
void stage_3_boss_attack(struct object *object)
{
	if (--object->stage_3_boss.wait != 0)
	{
		stage_3_boss_update(object);
		return;
	}
	stage_boss_shield(object);
	if (object->stage_3_boss.together)
	{
		stage_boss_set_state(object, STAGE_3_BOSS_STRIKE_2, 0, ANIMATION_RESTART | 8);
		struct object *other_object = object->stage_3_boss.partner;
		other_object->x_speed = 0;
		other_object->y_speed = 0;
		other_object->z_speed = 0;
		stage_3_boss_update(object);
		return;
	}
	if (object->stage_3_boss.chase_target->state != 1)
	{
		stage_boss_face_nearest_player(object);
		stage_boss_set_state(object, STAGE_3_BOSS_STRIKE, 0, ANIMATION_RESTART | 3);
		stage_3_boss_strike(object);
		return;
	}
	if (object->stage_3_boss.second != 1)
	{
		stage_boss_set_hit_box(object, stage_3_boss_strike_box);
		if (game_rules.open_bosses)
			stage_boss_unshield(object);
		stage_boss_set_state(object, STAGE_3_BOSS_FOLLOW_UP, 0, ANIMATION_RESTART | 4);
		return;
	}
	stage_boss_set_state(object, STAGE_3_BOSS_LEAP, 0, ANIMATION_RESTART | 2);
	stage_boss_set_airborne(object);
	object->flags = OBJECT_SHOWN;
	object->z++;
	stage_boss_knock_away(object, PIXELS(11) / 2, PIXELS(4));
	stage_boss_move_on_screen(object);
}

/* A strike that pushes without damage */
void stage_3_boss_push(struct object *object)
{
	stage_3_boss_strike_frames(object, 0, HIT_FLINCH);
}

/* Its follow-up strike (damage 4) */
void stage_3_boss_follow_up(struct object *object)
{
	stage_3_boss_strike_frames(object, 4, HIT_BLOW);
}

/* Its strike (damage 8) */
void stage_3_boss_strike(struct object *object)
{
	stage_3_boss_strike_frames(object, 8, HIT_BLOW);
}

/* A strike's damage on its attack frames, then walking or a follow-up */
void stage_3_boss_strike_frames(struct object *object, uint8_t damage, uint8_t attack)
{
	if (!stage_boss_attack_frame(object, damage, attack))
	{
		stage_3_boss_update(object);
		return;
	}
	object->damage = 0;
	object->attack = HIT_NONE;
	if (object->stage_3_boss.together)
	{
		stage_3_boss_start_together(object);
		return;
	}
	if (object->stage_3_boss.second == 1 || object->stage_3_boss.phase == STAGE_3_BOSS_FOLLOW_UP || stage_3_boss_follow_up_chances_by_players[game.player_count] < random_byte())
	{
		stage_3_boss_start_walk(object);
		return;
	}
	stage_boss_set_hit_box(object, stage_3_boss_strike_box);
	if (game_rules.open_bosses)
		stage_boss_unshield(object);
	stage_boss_set_state(object, STAGE_3_BOSS_FOLLOW_UP, 0, ANIMATION_RESTART | 4);
}

/* Waits, then walks (or carries) */
void stage_3_boss_pause(struct object *object)
{
	if (--object->stage_3_boss.wait != 0)
	{
		stage_3_boss_update(object);
		return;
	}
	if (object->stage_3_boss.together)
	{
		stage_3_boss_start_together(object);
		return;
	}
	stage_3_boss_start_walk(object);
}

/* In the air on its leap; walks on landing */
void stage_3_boss_leap(struct object *object)
{
	if (stage_boss_move_on_screen(object))
		stage_3_boss_start_walk(object);
}

/* Flinches until its animation ends */
void stage_3_boss_flinch(struct object *object)
{
	if (object->animation_flags & ANIMATION_ENDED)
		stage_3_boss_start_walk(object);
}

/* Knocked away; walks on landing, or lies beaten */
void stage_3_boss_knocked(struct object *object)
{
	if (!stage_boss_move_on_screen(object))
		return;
	if (object->vitality != 0)
	{
		stage_3_boss_start_walk(object);
		return;
	}
	int8_t partner_phase = object->stage_3_boss.partner->stage_3_boss.phase;
	if (partner_phase >= STAGE_3_BOSS_DOWN && !(game_rules.boss_balance && partner_phase > STAGE_3_BOSS_DOWN + 1))
	{
		queue_sound(SOUND_STOP);
		queue_sound_unless_attract(SONG_BOSS_DEFEATED);
	}
	stage_boss_set_state(object, STAGE_3_BOSS_DOWN, 60, ANIMATION_RESTART | 6);
	object->flags = OBJECT_SHOWN;
	object->damage = 0;
	object->attack = HIT_NONE;
}

/* Lies beaten, then blinks out */
void stage_3_boss_down(struct object *object)
{
	if (--object->stage_3_boss.wait == 0)
	{
		object->stage_3_boss.phase = STAGE_3_BOSS_DEFEATED;
		object->stage_3_boss.wait = 60;
	}
}

/* Marks the stage's boss beaten and moves the stage on. */
void stage_boss_is_beaten(void)
{
	game.boss_beaten = true;
	game.step_phase++;
	game.step_subphase = 1;
	game.step_countdown = 0;
}

/* Blinks out; the last of the two marks the bosses beaten and moves the stage on */
void stage_3_boss_defeated(struct object *object)
{
	if (!stage_boss_blink_out(object, POINTS_10))
		return;
	object->flags = OBJECT_FREE;
	if (object->stage_3_boss.partner->flags != OBJECT_FREE)
		return;
	queue_sound(SOUND_DOOR_OPENS);
	game.stage_kept_object->boss_door.open = 1;
	stage_boss_is_beaten();
}

/* Taunts when a player is down */
void stage_3_boss_taunt(struct object *object)
{
	if (stage_boss_any_player_down())
	{
		if (object->stage_3_boss.together)
			stage_boss_set_state(object, STAGE_3_BOSS_PAUSE, 40, ANIMATION_RESTART | 11);
		else
			stage_boss_set_state(object, STAGE_3_BOSS_PAUSE, 40, ANIMATION_RESTART);
	}
	stage_3_boss_update(object);
}

/* Knocks the boss away through the air. */
static void stage_3_boss_knock_away(struct object *boss)
{
	stage_boss_set_state(boss, STAGE_3_BOSS_KNOCKED, 0, ANIMATION_RESTART | 5);
	stage_boss_knock_away(boss, PIXELS(5), PIXELS(7) / 2);
	boss->z = 1;
	stage_boss_move_on_screen(boss);
}

/* Each frame: its floor, joining its partner again, and its hits */
void stage_3_boss_update(struct object *boss)
{
	stage_boss_follow_floor(boss);
	if (--boss->stage_3_boss.join_wait == 0 && !boss->stage_3_boss.together && boss->stage_3_boss.second == 0)
	{
		if (stage_3_boss_partner_ready(boss))
		{
			if (boss->stage_3_boss.partner->z == 0 && 100 - game.rank * 2 <= boss->stage_3_boss.apart_time)
			{
				boss->stage_3_boss.apart_time = 0;
				boss->flags = OBJECT_SHOWN;
				stage_boss_set_state(boss, STAGE_3_BOSS_REACH_PARTNER, 0, ANIMATION_RESTART | 1);
				struct object *partner = boss->stage_3_boss.partner;
				partner->flags = OBJECT_SHOWN;
				partner->z_speed = 0;
				stage_boss_set_state(partner, STAGE_3_BOSS_FOLLOW_PARTNER, 0, ANIMATION_RESTART | 1);
			}
		}
	}
	if (boss->stage_3_boss.apart_time != 255)
		boss->stage_3_boss.apart_time++;
	if (!stage_boss_check_hit(boss, stage_3_boss_beaten_vitality))
		return;
	boss->stage_3_boss.join_wait = 16;
	if (boss->stage_3_boss.together)
	{
		struct object *partner = boss->stage_3_boss.partner;

		partner->x = boss->x;
		partner->y = boss->y;
		partner->z = 36;
		partner->flags = OBJECT_SHOWN;
		stage_boss_set_state(partner, STAGE_3_BOSS_KNOCKED, 0, ANIMATION_RESTART | 5);
		stage_boss_knock_away(partner, PIXELS(7), PIXELS(2));
		stage_boss_move_on_screen(partner);
		partner->stage_3_boss.together = false;
		boss->stage_3_boss.together = false;
		stage_3_boss_knock_away(boss);
		return;
	}
	if (boss->vitality == 0 || boss->hit >= HIT_FLINCH_HARD)
	{
		stage_3_boss_knock_away(boss);
		return;
	}
	stage_boss_set_state(boss, STAGE_3_BOSS_FLINCH, 0, ANIMATION_RESTART | 5);
}

/* Walks to its partner; reaching it, the partner jumps onto it */
void stage_3_boss_reach_partner(struct object *object)
{
	stage_3_boss_head_to_partner(object);
	struct object *partner = object->stage_3_boss.partner;
	int16_t low_x = object->x - 10;
	int16_t partner_x = partner->x;
	int16_t high_x = low_x + 20;
	if (partner_x <= low_x || high_x <= partner_x)
		return;
	int16_t low_y = object->y - 10;
	int16_t high_y = low_y + 20;
	if (partner->y <= low_y || high_y < partner->y)
		return;
	stage_boss_set_state(object, STAGE_3_BOSS_JOIN, 28, ANIMATION_RESTART);
	partner = object->stage_3_boss.partner;
	partner->z_speed = PIXELS(7);
	partner->z = 7;
	partner->z_fraction = 0;
	stage_boss_set_state(partner, STAGE_3_BOSS_JUMP_ON, 0, ANIMATION_RESTART | 2);
}

/* Turns and moves toward its partner */
void stage_3_boss_head_to_partner(struct object *object)
{
	stage_3_boss_walk_speed(object, direction_to(object, object->stage_3_boss.partner));
	object->attributes &= ~OBJECT_FACES_LEFT;
	if (object->x_speed < 0)
		object->attributes |= OBJECT_FACES_LEFT;
}

/* After its wait the two are one: the partner carried, a shared hit box */
void stage_3_boss_join(struct object *object)
{
	if (--object->stage_3_boss.wait != 0)
		return;
	struct object *partner = object->stage_3_boss.partner;
	partner->stage_3_boss.phase = STAGE_3_BOSS_TOGETHER;
	partner->stage_3_boss.wait = 0;
	partner->animation = ANIMATION_RESTART | 7;
	partner->x_speed = 0;
	partner->y_speed = 0;
	partner->z_speed = 0;
	partner->flags = OBJECT_SHOWN | OBJECT_HITTABLE;
	object->stage_3_boss.together = true;
	partner->stage_3_boss.together = true;
	stage_boss_set_hit_box(object, stage_3_bosses_joined_box);
	stage_3_boss_start_together(object);
}

/* Whether its partner is still a boss standing */
bool stage_3_boss_partner_ready(struct object *object)
{
	struct object *partner = object->stage_3_boss.partner;
	int8_t partner_phase = partner->stage_3_boss.phase;

	return partner->type == 62 && partner->flags != OBJECT_FREE && partner_phase < STAGE_3_BOSS_DOWN;
}

/* Gives its hit box from boxes, taking the next record for the first boss and one more when they are
   together. */
void stage_3_boss_set_hit_box(struct object *object, const struct boss_box *boxes)
{
	if (object->stage_3_boss.second == 0)
	{
		boxes++;
		if (object->stage_3_boss.together)
			boxes++;
	}
	stage_boss_set_hit_box(object, boxes);
}

/* Its speed by the rank, one table for each of the two */
void stage_3_boss_walk_speed(struct object *object, uint8_t direction)
{
	if (object->stage_3_boss.second == 0)
	{
		stage_boss_walk_by_rank(object, stage_3_boss_walk_speeds_1, direction);
		return;
	}
	stage_boss_walk_by_rank(object, stage_3_boss_walk_speeds_2, direction);
}
