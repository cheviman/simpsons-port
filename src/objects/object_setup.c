/**
 *    Name:        objects/object_setup.c
 *    Description: an object's setup and hit box, gravity and landing, the screen's edges
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    01-01-2027
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (Konami, 1991), decompiled into C by tools/decompile.py with the names of
 *    symbols.txt.
 */
#include "game.h"

/* Toggles whether the object is shown, with one more of its flags: called each frame, it blinks. */
void blink(struct object *object)
{
	object->flags ^= OBJECT_SHOWN | OBJECT_INVULNERABLE;
}

/* Removes a live object whose x is outside 64 to 447 and returns whether it is still inside. */
bool CONSOLE_ORIGINAL(remove_off_screen)(struct object *object, bool on_screen)
{
	if (object->flags != OBJECT_FREE)
	{
		uint16_t window_x = object->x - PAST_LEFT(0);

		on_screen = window_x < SCREEN_SPAN(0, 64);
		if (!on_screen)
			object->flags = OBJECT_FREE;
	}
	return on_screen;
}

/* Starts the object from a setup record: on and in the hit checks, its kind and animation (started
   again), its hit box, its life and its points, and its sprites' priority from the floor map where it
   stands. */
void start_object_from_setup(struct object *object, const struct object_setup *setup)
{
	object->flags = OBJECT_SHOWN | OBJECT_HITTABLE;
	object->kind = setup->kind;
	object->animation = setup->animation | ANIMATION_RESTART;
	object->hit_box = setup->box;
	take_hit_box(object, setup->box);
	object->vitality = setup->life;
	object->points = setup->points & 0x7F;
	uint8_t setup_attributes = object->attributes & ~OBJECT_PRIORITY;
	object->next_floor_cell = floor_at_offset(object, 0);
	object->attributes = (object->next_floor_cell & OBJECT_PRIORITY) | setup_attributes;
}

/* Pulls the object's height speed down by gravity and, once it falls, caps its fall and lands it on its
   floor (true when it lands). */
bool apply_gravity(struct object *object)
{
	int16_t z_speed = object->z_speed - PIXELS(3) / 8;

	object->z_speed = z_speed;
	if (z_speed >= 0)
		return false;
	return cap_fall_and_land(object, z_speed >> 8);
}

/* Caps the object's fall at 8 pixels a frame and, once it is within 7 pixels of its floor, lands it
   there (true): its height speed stopped, no longer in the air. */
bool cap_fall_and_land(struct object *object, uint8_t z_speed)
{
	if (z_speed < 248)
		object->z_speed = -PIXELS(8) + PART_OF_PIXEL(object->z_speed);
	uint16_t land_at_height = object->floor_z + 7;
	uint16_t height = object->z;
	if (land_at_height < height)
		return false;
	object->z_speed = 0;
	object->z = object->floor_z;
	object->flags &= ~OBJECT_IN_AIR;
	object->animation_flags |= ANIMATION_DRAW_NOW;
	return true;
}

/* While the object falls (its height speed below 0), caps its fall and lands it on its floor (true when it lands). */
bool land_if_falling(struct object *object)
{
	int8_t z_speed = object->z_speed >> 8;

	if (z_speed >= 0)
		return false;
	return cap_fall_and_land(object, z_speed);
}

/* Gives the object a hit box record's power, kind of hit, half sizes and first offset. */
void take_hit_box(struct object *object, const struct hit_box *box)
{
	object->damage = box->damage;
	object->attack = box->attack;
	object->box_width = box->box_width;
	object->box_depth = box->box_depth;
	object->box_height = box->box_height;
	object->box_dx = box->box_dx;
	object->box_dy = box->box_dy;
	object->box_dz = box->box_dz;
}

/* Stops the object's x speed when it is more than 48 pixels off either side of the screen (an object's x
   goes from 64 to 383 across it). */
void stop_beyond_screen_edge(struct object *object)
{
	if (object->flags != OBJECT_FREE && !X_BETWEEN(object->x, PAST_LEFT(48), PAST_RIGHT(48)))
		object->x_speed = 0;
}

/* Removes the object once it is more than 64 pixels off either side of the screen; an enemy also lets go
   of its target, and one with no life left is marked defeated. */
void enemy_remove_off_screen(struct object *object)
{
	if (object->flags == OBJECT_FREE || X_BETWEEN(object->x, PAST_LEFT(64), PAST_RIGHT(64)))
	{
		enemy_stop_deep_fall(object);
		return;
	}
	object->flags = OBJECT_FREE;
	if (object_number(object) >= 22)
	{
		enemy_stop_deep_fall(object);
		return;
	}
	if (object->vitality == 0)
	{
		enemy_mark_defeated(object);
		return;
	}
	enemy_release_target(object);
}

/* Whether the enemy is on the screen, 16 pixels in from its edges. */
bool enemy_on_screen(struct object *object)
{
	return X_BETWEEN(object->x, PAST_LEFT(-16), PAST_RIGHT(-16));
}

/* An enemy that is far down a pit falls no more. */
void enemy_stop_deep_fall(struct object *object)
{
	if (game_rules.enemy_balance && object->z >= -512 && object->z < -384)
		object->z_speed = 0;
}
