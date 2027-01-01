/**
 *    Name:        enemies/enemy_hits.c
 *    Description: an enemy taking a hit, the reaction it starts, letting go of its target
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    01-01-2027
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (Konami, 1991), decompiled into C by tools/decompile.py with the names of
 *    symbols.txt.
 */
#include "game.h"

/* Starts the reaction a hit calls for by its kind: a flinch or a fall, sent flying, or knocked down. True
   for a hit of one of these kinds. */
static bool enemy_react_to_heavy_hit(struct object *object)
{
	switch (object->hit)
	{
	case HIT_FLINCH:
	case HIT_FLINCH_HARD:
		enemy_react_to_hit(object);
		return true;
	case HIT_SEND_FLYING:
		enemy_react_sent_flying(object);
		return true;
	case HIT_KNOCK_BACK:
		enemy_react_knocked_down(object);
		return true;
	case HIT_KNOCK_FAR:
		enemy_react_knocked_far(object);
		return true;
	}
	return false;
}

/* The hit check of the timed lists' goon: a player's attack starts the reaction it calls for, or, with
   its vitality gone, the defeat. */
void enemy_take_special_hit_or_fall(struct object *object)
{
	if (enemy_take_hit(object))
		return;
	if (object->vitality == 0)
	{
		if (!object->hit_from_behind)
			object->action = ENEMY_DEFEATED_BACKWARD;
		else
			object->action = ENEMY_DEFEATED_FORWARD;
		object->action_step = 0;
		return;
	}
	if (enemy_react_to_heavy_hit(object))
		return;
	unreachable();
}

/* When a player's attack hits an enemy not going down: credits the player, takes it out of the hit
   checks into its hit reactions, and notes which way it is pushed and who scores; else the caller
   returns at once. */
bool enemy_take_hit(struct object *object)
{
	if (!(object->flags & OBJECT_WAS_HIT) || object->hit < HIT_FLINCH || object->hit > (game_rules.knock_far ? HIT_KNOCK_FAR : HIT_KNOCK_BACK) || (object->state & 0x80))
		return true;
	struct object *hitter_player = object->hit_by;
	if ((object->kind & 0x80) && hitter_player->kind <= KIND_LISA)
	{
		hitter_player->player.blow_landed++;
		hitter_player->player.object_hit = object;
	}
	object->flags = OBJECT_SHOWN;
	object->state = 4;
	if (game_rules.knock_far)
		object->z_speed = 0;
	object->hit_from_behind = object->attributes & OBJECT_FACES_LEFT;
	struct object *hitter = object->hit_by;
	enemy_set_knock_direction(object, hitter, hitter->x_speed == 0, hitter->x_speed < 0);
	return false;
}

/* Notes whether the hit pushes the enemy the way it faces (by the hitter's x speed, or by the side the
   hitter stands when it does not move) and takes the hitter's player number for its score. */
void enemy_set_knock_direction(struct object *object, struct object *hitter, bool hitter_still, bool hitter_moving_left)
{
	if (!hitter_moving_left)
	{
		if (hitter_still)
		{
			if (hitter->x < object->x)
				object->hit_from_behind ^= 0x40;
		}
		else
			object->hit_from_behind ^= 0x40;
	}
	object->points = (object->points & ~(POINTS_FOR_NO_ONE | POINTS_PLAYER)) | (hitter->shadow_player & (POINTS_FOR_NO_ONE | POINTS_PLAYER));
}

/* When the enemy was hit by an attack: takes the hit and, by the kind of hit, makes it flinch or fall,
   sends it flying or knocks it down. */
void enemy_check_hit(struct object *object)
{
	if (!enemy_take_hit(object))
		enemy_react_to_heavy_hit(object);
}

/* Reaction to a lighter hit: with no life left or in the air, knocked down or sent flying by turns; hit
   from behind, the flinch for that; else the flinch for the kind of hit. */
void enemy_react_to_hit(struct object *object)
{
	if (object->vitality == 0 || (game_rules.knock_far ? (object->blocked & BLOCKED_IN_AIR) != 0 : object->z_speed != 0))
	{
		if (!(--game.knockdown_turn & 1))
		{
			enemy_react_knocked_down(object);
			return;
		}
		enemy_react_sent_flying(object);
		return;
	}
	if (!object->hit_from_behind)
	{
		if (object->hit == HIT_FLINCH)
			object->action = ENEMY_FLINCH;
		else
			object->action = ENEMY_FLINCH_HARD;
	}
	else
		object->action = ENEMY_FLINCH_FROM_BEHIND;
	object->action_step = 0;
}

/* Starts the hit reaction of being sent flying, forward or backward by which way the hit pushes it. */
void enemy_react_sent_flying(struct object *object)
{
	if (!object->hit_from_behind)
		object->action = ENEMY_SPIN_BACKWARD;
	else
		object->action = ENEMY_SENT_FLYING;
	object->action_step = 0;
}

/* Starts the hit reaction of being knocked down, forward or backward by which way the hit pushes it. */
void enemy_react_knocked_down(struct object *object)
{
	if (!object->hit_from_behind)
		object->action = ENEMY_KNOCKED_BACK;
	else
		object->action = ENEMY_KNOCKED_FORWARD;
	object->action_step = 0;
}

/* Marks the enemy defeated (its score is given) and lets go of its target. */
void enemy_mark_defeated(struct object *object)
{
	object->points |= POINTS_DUE;
	enemy_release_target(object);
}

/* An enemy that counts as one goes off its target: one attacker fewer on that player, and the side it
   took given back. */
void enemy_release_target(struct object *object)
{
	if (object->enemy_class < 0)
		return;
	/* (the goons' bomb has none) */
	struct object *target = object->target;
	if (target != NULL && --target->player.attackers < 0)
		target->player.attackers = 0;
	enemy_leave_side(object, target);
}

/* Gives the target's side back when the enemy holds one. */
void enemy_leave_side_if_holding(struct object *object, struct object *target)
{
	if (object->parameter != 1)
		return;
	enemy_leave_side(object, target);
}

/* Gives back the side of its target the enemy took (one of the player's two attack slots) and goes back
   to coming at it. */
void enemy_leave_side(struct object *object, struct object *target)
{
	uint8_t side = object->enemy.side;

	if (!(side & 0x80))
		*sides_of_target(target) &= 0x7F;
	else
	{
		object->enemy.side = side & 0x7F;
		*sides_of_target(target) &= 0xBF;
	}
	object->parameter = 0;
	object->timer = 0;
}

/* Starts the reaction to a blow that knocks it far: backward, or forward if it came from behind. */
void enemy_react_knocked_far(struct object *object)
{
	object->action = object->hit_from_behind ? ENEMY_KNOCKED_FORWARD_FAR : ENEMY_KNOCKED_BACK_FAR;
	object->action_step = 0;
}
