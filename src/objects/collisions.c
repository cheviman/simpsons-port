/**
 *    Name:        objects/collisions.c
 *    Description: the hit checks: the players against the enemies, the child objects, list 1's objects and each other
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    01-01-2027
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (Konami, 1991), decompiled into C by tools/decompile.py with the names of
 *    symbols.txt.
 */
#include "game.h"

/* When hit by a flinch, send-flying or knock-back blow, credits the player who hit an enemy, gives them
   its points and sends the object to its hit state, or its defeated state with no vitality left, safe
   from more hits. */
void object_take_flinching_hit(struct object *object)
{
	if (!(object->flags & OBJECT_WAS_HIT))
		return;
	if (object->hit < HIT_FLINCH || object->hit > (game_rules.knock_far ? HIT_KNOCK_FAR + 1 : 0x15))
		return;
	if (object->state & 0x80)
		return;
	struct object *attacker = object->hit_by;
	if ((object->kind & 0x80) && attacker->kind <= KIND_LISA)
	{
		attacker->player.blow_landed++;
		attacker->player.object_hit = object;
	}
	object->points = (object->points & ~(POINTS_FOR_NO_ONE | POINTS_PLAYER)) | (attacker->shadow_player & (POINTS_FOR_NO_ONE | POINTS_PLAYER));
	object->flags = OBJECT_SHOWN;
	if (object->vitality != 0)
		object->state = OBJECT_HURT;
	else
		object->state = OBJECT_BEATEN;
	object->action = 0;
	object->action_step = 0;
}

/* Checks the object's hit box against the 8 enemies' (list 0) that can be hit; each pair that touches
   takes the other's damage and attack. */
void check_hits_with_enemies(struct object *object)
{
	object->flags &= ~OBJECT_WAS_HIT;
	object->hit = HIT_NONE;
	struct object *other = &game.objects[14];
	for (uint8_t hit_check_enemies_left = 8; hit_check_enemies_left != 0; hit_check_enemies_left--)
	{
		if (other->flags & OBJECT_HITTABLE)
		{
			if (boxes_overlap(object, other))
				trade_hits(object, other);
		}
		other = other + 1;
	}
}

/* Each frame of play: clears last frame's hits, then checks the players and their partners against the
   enemies, the players against the child objects, the players and partners against list 1's objects, and
   the players against each other. */
void check_collisions(void)
{
	clear_hits();
	collide_players_with_enemies();
	collide_players_with_child_objects();
	collide_players_with_list_1_objects();
	collide_players_with_players();
}

/* Clears the hit flag and the kind of hit taken of the 32 objects from the players' on (all but the
   stage's event object). */
void clear_hits(void)
{
	struct object *object = &game.objects[0];

	for (uint8_t count = 0; count < 32; count++)
	{
		object->flags &= ~OBJECT_WAS_HIT;
		object->hit = HIT_NONE;
		object = object + 1;
	}
}

/* Every player and partner in the hit checks against every enemy in them: where their boxes overlap,
   they trade hits. */
void collide_players_with_enemies(void)
{
	struct object *object = &game.objects[0];

	for (uint8_t hit_check_players_left = 8; hit_check_players_left != 0; hit_check_players_left--)
	{
		if (object->flags & OBJECT_HITTABLE)
		{
			struct object *other = &game.objects[14];

			for (uint8_t hit_check_enemies_left = 8; hit_check_enemies_left != 0; hit_check_enemies_left--)
			{
				if (other->flags & OBJECT_HITTABLE)
				{
					if (boxes_overlap(object, other))
						trade_hits_with_enemy(object, other);
				}
				other = other + 1;
			}
		}
		object = object + 1;
	}
}

/* Every player in the hit checks against every child object in them: where their boxes overlap, they
   trade hits unless the player is attacking. */
void collide_players_with_child_objects(void)
{
	struct object *object = &game.objects[0];

	for (uint8_t hit_check_players_left = 4; hit_check_players_left != 0; hit_check_players_left--)
	{
		if (object->flags & OBJECT_HITTABLE)
		{
			struct object *other = &game.objects[8];

			for (uint8_t hit_check_children_left = 6; hit_check_children_left != 0; hit_check_children_left--)
			{
				if (other->flags & OBJECT_HITTABLE)
				{
					if (boxes_overlap(object, other))
						trade_hits_unless_attacking(object, other);
				}
				other = other + 1;
			}
		}
		object = object + 2;
	}
}

/* Checks the object's box against every object of list 1 in the hit checks: where they overlap they trade
   hits, unless the object is attacking. */
static void collide_with_list_1_objects(struct object *object)
{
	struct object *other = &game.objects[22];

	for (uint8_t hit_check_list_1_left = 10; hit_check_list_1_left != 0; hit_check_list_1_left--)
	{
		if (other->flags & OBJECT_HITTABLE)
		{
			if (boxes_overlap(object, other))
				trade_hits_unless_attacking(object, other);
		}
		other = other + 1;
	}
}

/* Every player and partner in the hit checks against every object of list 1 in them: where their boxes
   overlap, they trade hits unless the player is attacking. */
void collide_players_with_list_1_objects(void)
{
	struct object *object = &game.objects[0];

	for (uint8_t hit_check_players_left = 8; hit_check_players_left != 0; hit_check_players_left--)
	{
		if (object->flags & OBJECT_HITTABLE)
			collide_with_list_1_objects(object);
		object = object + 1;
	}
}

/* Unused: checks the object's box against list 1's objects, trading hits with each it touches. */
void unused_collide_with_list_1_objects(struct object *checked)
{
	checked->flags &= ~OBJECT_WAS_HIT;
	checked->hit = HIT_NONE;
	collide_with_list_1_objects(checked);
}

/* Whether two objects' hit boxes overlap: in depth, in x (the box's x offset mirrored by the
   facing) and in height, each the distance between the boxes' centres against their two half sizes. */
bool boxes_overlap(struct object *object, struct object *other)
{
	int16_t distance = other->box_dy + other->y - (object->box_dy + object->y);
	uint16_t box_distance = distance < 0 ? -distance : distance;

	if (object->box_depth + other->box_depth < box_distance)
		return false;
	int16_t box_x_offset = object->box_dx;
	if (!(object->attributes & OBJECT_FACES_LEFT))
		box_distance = object->x + box_x_offset;
	else
		box_distance = object->x - box_x_offset;
	box_x_offset = other->box_dx;
	uint16_t box_x;
	if (!(other->attributes & OBJECT_FACES_LEFT))
		box_x = other->x + box_x_offset;
	else
		box_x = other->x - box_x_offset;
	distance = box_x - box_distance;
	box_distance = distance < 0 ? -distance : distance;
	if (object->box_width + other->box_width < box_distance)
		return false;
	distance = other->box_dz + other->z - (object->box_dz + object->z);
	box_distance = distance < 0 ? -distance : distance;
	return box_distance <= object->box_height + other->box_height;
}

/* Every pair of the four players in the hit checks: where their boxes overlap, they touch (what the team
   moves start from). */
void collide_players_with_players(void)
{
	struct object *object = &game.objects[2];

	if (game.objects[0].flags & OBJECT_HITTABLE)
	{
		for (uint8_t hit_check_players_left = 2; hit_check_players_left != 0; hit_check_players_left--)
		{
			if (object->flags & OBJECT_HITTABLE)
			{
				if (boxes_overlap(&game.objects[0], object))
					players_touch(&game.objects[0], object);
			}
			object = object + 2;
		}
	}
	object = &game.objects[4];
	if (game.objects[2].flags & OBJECT_HITTABLE)
	{
		for (uint8_t hit_check_players_left = 2; hit_check_players_left != 0; hit_check_players_left--)
		{
			if (object->flags & OBJECT_HITTABLE)
			{
				if (boxes_overlap(&game.objects[2], object))
					players_touch(&game.objects[2], object);
			}
			object = object + 2;
		}
	}
	object = &game.objects[6];
	if ((game.objects[4].flags & OBJECT_HITTABLE) && (object->flags & OBJECT_HITTABLE))
	{
		if (boxes_overlap(&game.objects[4], object))
			players_touch(&game.objects[4], object);
	}
	object = &game.objects[0];
	if (!(game.objects[6].flags & OBJECT_HITTABLE) || !(object->flags & OBJECT_HITTABLE))
		return;
	if (boxes_overlap(&game.objects[6], object))
		players_touch(&game.objects[6], object);
}

/* The object takes the other one's hit: it loses its power from its life, keeps the strongest kind of hit
   and who gave it, and is marked hit. */
static void take_hit_from(struct object *object, struct object *other)
{
	uint8_t damage = other->damage;
	uint8_t old_vitality = object->vitality;

	object->vitality = old_vitality - damage;
	if (old_vitality < damage)
		object->vitality = 0;
	int8_t hit = object->hit;
	int8_t attack = other->attack;
	if (hit == HIT_NONE || hit <= attack)
	{
		object->hit = other->attack;
		object->hit_by = other;
	}
	object->flags |= OBJECT_WAS_HIT;
}

/* The object and the one it overlaps hit each other: each loses the other's power from its life unless
   it takes no damage, keeps the strongest kind of hit and who gave it, and is marked hit. */
void trade_hits_with_enemy(struct object *object, struct object *other)
{
	if (!(object->flags & OBJECT_INVULNERABLE))
		take_hit_from(object, other);
	give_hit(object, other);
}

/* The object's box hits the other: unless the other takes no damage, it loses the object's power from
   its life, keeps the stronger of its kind of hit and the object's, with the object as the one that hit
   it, and is marked hit. */
void give_hit(struct object *hitter, struct object *target)
{
	if (target->flags & OBJECT_INVULNERABLE)
		return;
	uint8_t damage = hitter->damage;
	if (damage)
	{
		uint8_t old_vitality = target->vitality;

		target->vitality = old_vitality - damage;
		if (old_vitality < damage)
			target->vitality = 0;
	}
	int8_t hit = target->hit;
	int8_t attack = hitter->attack;
	if (hit == HIT_NONE || hit <= attack)
	{
		target->hit = hitter->attack;
		target->hit_by = hitter;
	}
	target->flags |= OBJECT_WAS_HIT;
}

/* A player against an object of list 1 or a child object: while the player is attacking only its hit
   lands, otherwise they trade hits. */
void trade_hits_unless_attacking(struct object *object, struct object *other)
{
	if (object->flags & OBJECT_ATTACKING)
	{
		give_hit(object, other);
		return;
	}
	trade_hits(object, other);
}

/* The object and the one it overlaps hit each other: each loses the other's power from its life unless
   it takes no damage, keeps the strongest kind of hit and who gave it, and is marked hit. */
void trade_hits(struct object *object, struct object *other)
{
	if (!(object->flags & OBJECT_INVULNERABLE))
		take_hit_from(object, other);
	if (other->flags & OBJECT_INVULNERABLE)
		return;
	take_hit_from(other, object);
}

/* Two players whose boxes overlap, unless either was hit this frame: each takes the other's kind of hit
   and the other as the one that touched it, with no damage, and both are marked hit (what the team moves
   start from). */
void players_touch(struct object *object, struct object *other)
{
	if (!(object->flags & OBJECT_WAS_HIT) && !(other->flags & OBJECT_WAS_HIT))
	{
		object->hit = other->attack;
		object->hit_by = other;
		object->flags |= OBJECT_WAS_HIT;
		other->hit = object->attack;
		other->hit_by = object;
		other->flags |= OBJECT_WAS_HIT;
	}
}
