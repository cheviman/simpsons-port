/**
 *    Name:        objects/police_car.c
 *    Description: the police car that drives into stage 1 and stage 2
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    01-01-2027
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (Konami, 1991), decompiled into C by tools/decompile.py with the names of
 *    symbols.txt.
 */
#include "game.h"

/* Runs the police car by its step: drives in, stops, then reacts to the players' hits. */
void police_car_update(struct object *object, uint8_t state)
{
	switch (state)
	{
	case POLICE_CAR_START:
		police_car_start(object);
		break;
	case POLICE_CAR_DRIVE_IN:
		police_car_drive_in(object);
		break;
	case POLICE_CAR_STOPPED:
		police_car_stopped(object);
		break;
	case POLICE_CAR_WAIT:
		police_car_wait(object);
		break;
	case POLICE_CAR_LEAVE:
		police_car_leave(object);
		break;
	case POLICE_CAR_DRIVING_OFF:
		police_car_take_hits(object);
		break;
	case POLICE_CAR_HIT_STEPS:
	case POLICE_CAR_HIT_STEPS_2:
		police_car_hit_steps(object);
		break;
	}
	remove_off_screen(object, false);
}

/* Runs the police car's reaction to a hit, by its substep. */
void police_car_hit_steps(struct object *object)
{
	switch (object->action_step)
	{
	case POLICE_CAR_HIT:
		police_car_hit(object);
		return;
	case POLICE_CAR_DRIVE_OFF:
		police_car_drive_off(object);
		return;
	case POLICE_CAR_HIT_WAIT:
		police_car_hit_wait();
		return;
	}
	unreachable();
}

/* Plays the car's hit sound and animation. */
void police_car_hit(struct object *object)
{
	queue_sound(SOUND_HIT);
	object->animation = ANIMATION_RESTART | 5;
	object->action_step++;
	police_car_hit_wait();
}

/* Does nothing (the step after the hit). */
void police_car_hit_wait(void)
{
}

/* When the hit animation ends, drives away to the right. */
void police_car_drive_off(struct object *object)
{
	if (!(object->animation_flags & ANIMATION_ENDED))
		return;
	object->animation = ANIMATION_RESTART | 1;
	object->x_speed = PIXELS(2);
	object->action_step++;
	face_movement(object);
}

/* Sets the police car up by its spawn's state: its speed, the frames it drives and its kind. */
void police_car_start(struct object *object)
{
	start_object_from_setup(object, police_car_setup);
	object->flags = OBJECT_SHOWN;
	const struct police_car_arrival *police_car_arrival = &police_car_arrivals[object->parameter];
	object->x_speed = police_car_arrival->x_speed;
	object->timer = police_car_arrival->frames;
	object->kind = police_car_arrival->kind;
	object->state++;
	face_movement(object);
}

/* Drives in (holding the scroll in stage 1), then stops and tells the doors and bystanders
   (police_car_stop_signal). */
void police_car_drive_in(struct object *object)
{
	if (game.scene == SCENE_STAGE_1)
		game.camera_x_held--;
	if (--object->timer == 0)
	{
		object->flags = OBJECT_SHOWN | OBJECT_HITTABLE;
		game.police_car_stop_signal = 0xC0;
		object->x_speed = 0;
		object->animation = ANIMATION_RESTART | 9;
		object->state++;
	}
}

/* Takes the players' hits and, outside stage 1, hurts the enemies it runs into. */
void police_car_take_hits(struct object *object)
{
	police_car_check_hit(object);
	if (game.scene == SCENE_STAGE_1)
		return;
	check_hits_with_enemies(object);
	police_car_check_hit(object);
}

/* After stopping, waits for the animation's end, taking hits (and hurting enemies outside stage 1). */
void police_car_stopped(struct object *object)
{
	if (object->animation_flags & ANIMATION_ENDED)
	{
		object->animation = ANIMATION_RESTART;
		object->timer = 128;
		object->state++;
	}
	police_car_take_hits(object);
}

/* When a hit of HIT_BLOW or stronger lands on the car, counts it for the player if one dealt it and
   starts the car's hit reaction. */
void police_car_check_hit(struct object *object)
{
	if (!(object->flags & OBJECT_WAS_HIT))
		return;
	if (object->hit < HIT_BLOW || object->hit > 0x15)
		return;
	if (object->state & 0x80)
		return;
	struct object *hitter = object->hit_by;
	if ((object->kind & 0x80) && hitter->kind <= KIND_LISA)
	{
		hitter->player.blow_landed++;
		hitter->player.object_hit = object;
	}
	object->flags = OBJECT_SHOWN;
	object->state = POLICE_CAR_HIT_STEPS_2;
	object->action = 0;
	object->action_step = 0;
}

/* Waits 128 frames, taking hits. */
void police_car_wait(struct object *object)
{
	if (--object->timer == 0)
		object->state++;
	police_car_take_hits(object);
}

/* When its animation ends, drives away to the right. */
void police_car_leave(struct object *object)
{
	if (!(object->animation_flags & ANIMATION_ENDED))
	{
		police_car_take_hits(object);
		return;
	}
	object->flags = OBJECT_SHOWN;
	object->animation = ANIMATION_RESTART | 1;
	object->x_speed = PIXELS(2);
	object->state++;
	face_movement(object);
}

/* Runs a door of the police car, which lets goons out once the car has stopped. */
void police_car_door_update(struct object *object, uint8_t state)
{
	switch (state)
	{
	case POLICE_CAR_DOOR_START:
		police_car_door_start(object);
		break;
	case POLICE_CAR_DOOR_WAIT_CAR:
		police_car_door_wait_car(object);
		break;
	case POLICE_CAR_DOOR_OPEN:
		police_car_door_open(object);
		break;
	case POLICE_CAR_DOOR_VANISH:
		police_car_door_vanish(object);
		break;
	case POLICE_CAR_DOOR_IDLE:
		police_car_door_idle();
		break;
	}
	remove_off_screen(object, false);
}

/* Sets up a door of the police car: its wait and release list, or nothing if too few players are
   present. */
void police_car_door_start(struct object *object)
{
	start_object_from_setup(object, police_car_door_setup);
	object->flags = OBJECT_SHOWN;
	object->attributes = (object->attributes & ~OBJECT_PRIORITY) | OBJECT_PRIORITY_1;
	const struct police_car_door *police_car_door = &police_car_doors[object->parameter];
	if (game.stage_player_count < police_car_door->players)
	{
		object->state = POLICE_CAR_DOOR_IDLE;
		return;
	}
	object->timer = police_car_door->wait;
	object->parameter = police_car_door->releases;
	object->state++;
	police_car_door_idle();
}

/* Does nothing (a door too few players are present for). */
void police_car_door_idle(void)
{
}

/* Waits until the police car has stopped. */
void police_car_door_wait_car(struct object *object)
{
	if (game.police_car_stop_signal)
		object->state++;
}

/* After its wait, opens and lets out the goons its list holds for the players present. */
void police_car_door_open(struct object *object)
{
	if (--object->timer != 0)
		return;
	object->animation = ANIMATION_RESTART | 21;
	object->state++;
	for (const struct let_out *let_out = police_car_door_lists[object->parameter]; let_out->players != 0x7F; let_out++)
	{
		if (let_out->players < game.stage_player_count)
			spawn_child_object(object, &let_out->child);
	}
}

/* When the door's animation ends, takes it away with its sound. */
void police_car_door_vanish(struct object *object)
{
	if (!(object->animation_flags & ANIMATION_ENDED))
		return;
	object->flags = OBJECT_FREE;
	queue_sound(SOUND_DOOR_VANISHES);
}
