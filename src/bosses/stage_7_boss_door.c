/**
 *    Name:        bosses/stage_7_boss_door.c
 *    Description: the four doors of stage 7's boss
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    01-01-2027
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (Konami, 1991), decompiled into C by tools/decompile.py with the names of
 *    symbols.txt.
 */
#include "game.h"

/* Runs one of the four doors of stage 7's boss by its state: waits, moves as the boss says, or lets a
   ninja in. */
void stage_7_boss_door_update(struct object *object)
{
	switch (object->state)
	{
	case STAGE_7_BOSS_DOOR_IDLE:
		stage_7_boss_door_idle();
		return;
	case STAGE_7_BOSS_DOOR_MOVE:
	case STAGE_7_BOSS_DOOR_MOVE_2:
	case STAGE_7_BOSS_DOOR_MOVE_3:
	case STAGE_7_BOSS_DOOR_MOVE_4:
	case STAGE_7_BOSS_DOOR_MOVE_5:
	case STAGE_7_BOSS_DOOR_MOVE_6:
		stage_7_boss_door_move(object);
		return;
	case STAGE_7_BOSS_DOOR_LET_IN:
		stage_7_boss_door_let_in(object);
		return;
	}
	unreachable();
}

/* A door of stage 7's boss waiting: does nothing. */
void stage_7_boss_door_idle(void)
{
}

/* A door of stage 7's boss moving, by its step. */
void stage_7_boss_door_move(struct object *object)
{
	switch (object->action)
	{
	case STAGE_7_BOSS_DOOR_START_MOVE:
		stage_7_boss_door_start_move(object);
		return;
	case STAGE_7_BOSS_DOOR_MOVING:
		stage_7_boss_door_moving(object);
		return;
	}
	unreachable();
}

/* A door of stage 7's boss: starts its move at the state's speed. */
void stage_7_boss_door_start_move(struct object *object)
{
	object->x_speed = stage_7_boss_door_speeds[object->state - 1];
	object->stage_7_boss_door.distance = 0;
	object->stage_7_boss_door.distance_fraction = 0;
	object->action++;
}

/* A door of stage 7's boss: moves until it has gone the state's distance, then waits. */
void stage_7_boss_door_moving(struct object *object)
{
	const uint16_t *distance = &stage_7_boss_door_distances[object->state - 1];
	uint32_t moved_distance = PIXELS(object->stage_7_boss_door.distance) + object->stage_7_boss_door.distance_fraction + object->x_speed;

	object->stage_7_boss_door.distance = moved_distance >> 8;
	object->stage_7_boss_door.distance_fraction = moved_distance;
	int16_t signed_distance = moved_distance >> 8;
	uint16_t distance_gone = signed_distance < 0 ? -signed_distance : signed_distance;
	if (distance_gone == *distance)
	{
		object->x_speed = 0;
		object->state = STAGE_7_BOSS_DOOR_IDLE;
		object->action = 0;
	}
}

/* A door of stage 7's boss letting a ninja in, by its step. */
void stage_7_boss_door_let_in(struct object *object)
{
	switch (object->action)
	{
	case STAGE_7_BOSS_DOOR_OPEN:
		stage_7_boss_door_open(object);
		return;
	case STAGE_7_BOSS_DOOR_WAIT_SHUT:
		stage_7_boss_door_wait_shut(object);
		return;
	}
	unreachable();
}

/* A door of stage 7's boss opens, with its sound. */
void stage_7_boss_door_open(struct object *object)
{
	queue_sound(SOUND_DOOR_OPENS);
	object->animation = (object->animation - 3) | ANIMATION_RESTART;
	object->action++;
}

/* A door of stage 7's boss: when the animation of its opening ends, it is shut and waits again. */
void stage_7_boss_door_wait_shut(struct object *object)
{
	if (object->animation_flags & ANIMATION_ENDED)
	{
		object->animation -= 125;
		object->state = STAGE_7_BOSS_DOOR_IDLE;
		object->action = 0;
	}
}
