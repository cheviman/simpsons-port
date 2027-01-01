/**
 *    Name:        enemies/ghost_on_rope.c
 *    Description: stage 3's ghost on a rope, which hangs above and drops on the players
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    01-01-2027
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (Konami, 1991), decompiled into C by tools/decompile.py with the names of
 *    symbols.txt.
 */
#include "game.h"

/* Runs the ghost on a rope of stage 3: it hangs out of sight, drops on a player who comes near and
   climbs back up; when hit it falls. */
void ghost_on_rope_update(struct object *object, uint8_t state)
{
	switch (state)
	{
	case GHOST_ON_ROPE_SETUP:
		ghost_on_rope_setup(object);
		break;
	case GHOST_ON_ROPE_WAIT_MODE:
		ghost_on_rope_wait_mode(object);
		break;
	case GHOST_ON_ROPE_WATCH:
		ghost_on_rope_watch(object);
		break;
	case GHOST_ON_ROPE_DROP:
		ghost_on_rope_drop(object);
		break;
	case GHOST_ON_ROPE_HANG:
		ghost_on_rope_hang(object);
		break;
	case GHOST_ON_ROPE_CLIMB:
		ghost_on_rope_climb(object);
		break;
	case OBJECT_BEATEN:
		ghost_on_rope_fall(object);
		break;
	case OBJECT_HURT:
		ghost_on_rope_hurt(object);
		break;
	}
	object_take_flinching_hit(object);
	enemy_remove_off_screen(object);
}

/* The hit on the ghost on a rope, by its action_step: it flashes, then falls. */
void ghost_on_rope_hurt(struct object *object)
{
	switch (object->action_step)
	{
	case GHOST_ON_ROPE_HURT_START:
		ghost_on_rope_hurt_start(object);
		return;
	case GHOST_ON_ROPE_HURT_FLASH:
		ghost_on_rope_hurt_flash(object);
		return;
	}
}

/* Stops the hit object with the hit sound and a short wait. */
void ghost_on_rope_hurt_start(struct object *object)
{
	object->z_speed = 0;
	object->flags = OBJECT_SHOWN | OBJECT_IN_AIR;
	object->timer = 8;
	object->action_step++;
	queue_sound(SOUND_HIT);
}

/* Flashes the hit object for 8 frames, then lets it fall (OBJECT_BEATEN). */
void ghost_on_rope_hurt_flash(struct object *object)
{
	if (--object->timer != 0)
		object->attributes ^= OBJECT_OWN_COLOUR;
	else
	{
		object->state = OBJECT_BEATEN;
		object->timer = 1;
		object->attributes &= ~OBJECT_OWN_COLOUR;
	}
	object->animation_flags = ANIMATION_DRAW_NOW;
}

/* Pulls the beaten object down; when it lands, with a sound, it turns into a plain goon lying knocked
   out (stars and the knocked-down animation), left one vitality point, which then gets up and fights. */
void ghost_on_rope_fall(struct object *object)
{
	if (!apply_gravity(object))
		return;
	object->entrance_pending = 0;
	object->x_speed = 0;
	object->z_speed = 0;
	object->shadow_player = 0;
	object->enemy_class = ENEMY_CLASS_NONE;
	struct object *nearest_player = enemy_target_nearest_player(object);
	queue_sound(SOUND_BURST);
	enemy_look_at_target(object, nearest_player);
	spawn_beaten_enemy_effect(object);
	enemy_hurt_become_goon(object);
	object->vitality = 1;
}

/* Sets the ghost on a rope up out of the enemy count, with its x offset and its mode from
   ghost_on_rope_drop_starts, keeping its place along the stage in stage_x. */
void ghost_on_rope_setup(struct object *object)
{
	start_object_from_setup(object, ghost_on_rope_object_setup);
	object->flags = OBJECT_SHOWN | OBJECT_HITTABLE | OBJECT_IN_AIR;
	object->box_depth = 16;
	object->shadow_player = 1;
	object->floor_z = 0;
	object->entrance_pending = 1;
	object->enemy_class--;
	const struct drop_start *start = &ghost_on_rope_drop_starts[object->parameter];
	object->ghost_on_rope.drop_x_offset = start->x_offset;
	object->parameter = start->mode;
	object->ghost_on_rope.stage_x = object->x + game.camera_x;
	object->state++;
}

/* With a parameter of 0 starts watching for players; otherwise lets it fall, beaten, once it comes onto
   the screen's left part. */
void ghost_on_rope_wait_mode(struct object *object)
{
	if (object->parameter == 0)
	{
		object->state++;
		return;
	}
	if (object->x < 256)
		object->state = OBJECT_BEATEN;
}

/* Every 4 frames looks for the nearest player; within 64 pixels across and in depth, drops from its
   place, moved by its x offset to one side and the next time to the other, with a sound, facing him. */
void ghost_on_rope_watch(struct object *object)
{
	if (game.frame_count & 3)
		return;
	enemy_look_at_target(object, enemy_target_nearest_player(object));
	if (object->target_dx >= 64 || object->target_dy >= 64)
		return;
	object->animation_flags = ANIMATION_DRAW_NOW;
	object->flags = OBJECT_SHOWN | OBJECT_HITTABLE | OBJECT_IN_AIR;
	object->x = object->ghost_on_rope.stage_x - game.camera_x + object->ghost_on_rope.drop_x_offset;
	object->ghost_on_rope.drop_x_offset = -object->ghost_on_rope.drop_x_offset;
	object->z_speed = -PIXELS(2);
	queue_sound(SOUND_GHOST_DROPS);
	object->state++;
	enemy_face_target(object);
}

/* When it has dropped near the ground, stops it there for a random 8 to 39 frames with its attacking hit
   box, facing the player. */
void ghost_on_rope_drop(struct object *object)
{
	if (object->z < 0 || object->z >= 16)
		return;
	object->timer = (random_byte() & 0x1F) + 8;
	object->z_speed = 0;
	object->animation = ANIMATION_RESTART;
	take_hit_box(object, ghost_on_rope_drop_box);
	object->state++;
	enemy_look_at_target(object, enemy_target_nearest_player(object));
	enemy_face_target(object);
}

/* Counts its time down at the bottom, then sends it climbing back up with its plain hit box. */
void ghost_on_rope_hang(struct object *object)
{
	if (--object->timer != 0)
		return;
	take_hit_box(object, ghost_on_rope_body_box);
	object->animation = ANIMATION_RESTART | 1;
	object->x_speed = 0;
	object->z_speed = PIXELS(2);
	object->state++;
}

/* Stops it at the top and makes it watch for players again. */
void ghost_on_rope_climb(struct object *object)
{
	if (object->z < 0 || object->z >= 128)
	{
		object->z_speed = 0;
		object->state = GHOST_ON_ROPE_WATCH;
	}
}
