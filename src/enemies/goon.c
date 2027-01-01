/**
 *    Name:        enemies/goon.c
 *    Description: the plain goon
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    01-01-2027
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (Konami, 1991), decompiled into C by tools/decompile.py with the names of
 *    symbols.txt.
 */
#include "game.h"

/* The plain goon's handler: runs its state (entering, thinking, attacking, its hit reactions, climbing),
   then takes any hit and leaves when it walks off the screen. */
void enemy_goon_run(struct object *object, uint8_t state)
{
	switch (state)
	{
	case ENEMY_GOON_ENTER:
		enemy_goon_enter(object);
		break;
	case ENEMY_THINK:
		enemy_think(object);
		break;
	case ENEMY_ATTACK:
		enemy_attack(object);
		break;
	case ENEMY_REACT:
		enemy_hit_reaction(object);
		break;
	case ENEMY_CLIMB:
		enemy_climb(object);
		break;
	}
	enemy_check_hit(object);
	enemy_remove_off_screen(object);
}

/* Sets the object up as a goon: its setup, facing left, with walk animations by direction, the nearest
   player as its target, the goon's behaviour, and a new target looked for every 16 frames. */
void enemy_goon_set_up(struct object *object)
{
	start_object_from_setup(object, goon_setup);
	object->attributes |= OBJECT_FACES_LEFT;
	object->enemy_class = ENEMY_CLASS_GOON;
	enemy_look_at_target(object, enemy_target_nearest_player(object));
	object->behaviour = goon_behaviour;
	object->retarget_time = 16;
}

/* A goon's first frame: sets it up (with 1 life when its spawn's parameter is not 0) and starts it
   thinking. */
void enemy_goon_enter(struct object *object)
{
	enemy_goon_set_up(object);
	if (object->parameter != 0)
		object->vitality = 1;
	object->parameter = 0;
	object->state = ENEMY_THINK;
}

/* Sets an enemy up again as one of a class, with its behaviour and its type, thinking. */
void enemy_start_as_type(struct object *object, const struct object_setup *setup, int8_t enemy_class, const struct enemy_behaviour *behaviour, int8_t type)
{
	start_object_from_setup(object, setup);
	if (object->enemy_class >= 0)
		enemy_leave_side_if_holding(object, object->target);
	object->enemy_class = enemy_class;
	object->behaviour = behaviour;
	object->retarget_time = 16;
	object->parameter = 0;
	object->timer = 0;
	object->type = type;
	object->state = 2;
}

/* Turns the object into a plain goon: the goon's setup and behaviour, its old target's side given back,
   run from now on as a goon, thinking. */
void enemy_become_goon(struct object *object)
{
	enemy_start_as_type(object, goon_setup, ENEMY_CLASS_GOON, goon_behaviour, 0);
}
