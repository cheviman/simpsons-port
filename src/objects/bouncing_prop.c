/**
 *    Name:        objects/bouncing_prop.c
 *    Description: the prop a stage event drops in, which bounces
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    01-01-2027
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (Konami, 1991), decompiled into C by tools/decompile.py with the names of
 *    symbols.txt.
 */
#include "game.h"

/* Runs an obstacle a stage event drops in: it moves at the players, bounces away when hit and goes after
   its third landing; removed off screen. */
void bouncing_prop_update(struct object *object, uint8_t state)
{
	switch (state)
	{
	case BOUNCING_PROP_SETUP:
		bouncing_prop_setup(object);
		break;
	case BOUNCING_PROP_FOLLOW:
	case BOUNCING_PROP_FOLLOW_2:
		bouncing_prop_follow(object);
		break;
	case BOUNCING_PROP_STOP:
		bouncing_prop_stop(object);
		break;
	case BOUNCING_PROP_BOUNCE_START:
		bouncing_prop_bounce_start(object);
		break;
	case BOUNCING_PROP_BOUNCE:
		bouncing_prop_bounce(object);
		break;
	case BOUNCING_PROP_KNOCKED:
		bouncing_prop_knocked(object);
		break;
	case BOUNCING_PROP_LEAVE:
		bouncing_prop_leave(object);
		break;
	case BOUNCING_PROP_FALL_IN:
		bouncing_prop_fall_in(object);
		break;
	}
	bouncing_prop_check_owner(object);
	remove_off_screen(object, false);
}

/* Marks the prop done once the object that owns it has gone. */
void bouncing_prop_check_owner(struct object *object)
{
	if (!object->bouncing_prop.done)
	{
		if (object->bouncing_prop.owner->flags == OBJECT_FREE)
			object->bouncing_prop.done++;
	}
}

/* The prop leaving, one stage of the action step at a time: among them, flying off into the distance. */
void bouncing_prop_leave(struct object *object)
{
	switch (object->action_step)
	{
	case BOUNCING_PROP_LEAVE_START:
		bouncing_prop_leave_start(object);
		return;
	case BOUNCING_PROP_FLY_AWAY:
		bouncing_prop_fly_away(object);
		return;
	case BOUNCING_PROP_SHRINK_AWAY:
		bouncing_prop_shrink_away(object);
		return;
	case BOUNCING_PROP_RISE_OUT:
		bouncing_prop_rise_out(object);
		return;
	}
	unreachable();
}

/* Stops the prop at its plain size and throws it up. */
void bouncing_prop_leave_start(struct object *object)
{
	object->zoom_x = NORMAL_SIZE;
	object->zoom_y = NORMAL_SIZE;
	object->x_speed = 0;
	object->y_speed = 0;
	object->z_speed = PIXELS(2);
	object->action_step++;
	bouncing_prop_fly_away(object);
}

/* Once 64 pixels up, sends the prop flying into the back for 64 frames; with the camera past 930 it just
   rises out of the screen. */
void bouncing_prop_fly_away(struct object *object)
{
	if (object->z >= 0 && object->z < 64)
		return;
	if (game.camera_x > 930)
	{
		object->animation = ANIMATION_RESTART | 21;
		object->action_step = BOUNCING_PROP_RISE_OUT;
		return;
	}
	object->animation = ANIMATION_RESTART | 20;
	object->y_speed = PIXELS(1);
	object->timer = 64;
	object->action_step++;
}

/* Slows the prop's rise and grows its zoom as it goes away, then frees its slot. */
void bouncing_prop_shrink_away(struct object *object)
{
	object->z_speed -= PIXELS(1) / 16;
	if (--object->timer != 0)
	{
		object->zoom_x += 3;
		object->zoom_y = object->zoom_x;
		object->flags = OBJECT_SHOWN | OBJECT_ZOOMED;
		return;
	}
	object->flags = OBJECT_FREE;
}

/* Frees the prop's slot once it has risen out of the screen. */
void bouncing_prop_rise_out(struct object *object)
{
	if (object->z < 0 || object->z >= 240)
		object->flags = OBJECT_FREE;
}

/* Stops the prop, unhittable, and sends it back to moving at the players. */
void bouncing_prop_stop(struct object *object)
{
	object->x_speed = 0;
	object->y_speed = 0;
	object->flags = OBJECT_SHOWN;
	object->state = BOUNCING_PROP_FOLLOW_2;
}

/* Sends the hit prop off one way at random. */
void bouncing_prop_knocked(struct object *object)
{
	object->x_speed = PIXELS(2);
	if (random_byte() & 0x80)
		object->x_speed = -object->x_speed;
	bouncing_prop_bounce_start(object);
}

/* Starts the prop's bounce with its bouncing hit box; with the camera past 930 it leaves instead. */
void bouncing_prop_bounce_start(struct object *object)
{
	if (game.camera_x > 930)
	{
		object->state = BOUNCING_PROP_LEAVE;
		object->action = 0;
		object->action_step = BOUNCING_PROP_BOUNCE_OFF_EDGE;
		return;
	}
	object->flags = game_rules.object_details ? OBJECT_SHOWN | OBJECT_IN_AIR : OBJECT_SHOWN;
	object->animation = ANIMATION_RESTART | 19;
	take_hit_box(object, bouncing_prop_bounce_start_box);
	face_movement(object);
	object->z_speed = -PIXELS(1);
	object->state = BOUNCING_PROP_BOUNCE;
	object->action = 0;
	object->action_step = 0;
}

/* Sets the prop up with three bounces, thrown up tiny from the back, falling in. */
void bouncing_prop_setup(struct object *object)
{
	start_object_from_setup(object, bouncing_prop_object_setup);
	object->bouncing_prop.bounces_left = 3;
	object->floor_z = 0;
	object->attributes = OBJECT_PRIORITY_1;
	object->flags = OBJECT_SHOWN | OBJECT_ZOOMED;
	object->y_speed = -PIXELS(1) / 2;
	object->z_speed = PIXELS(2);
	object->zoom_x = 255;
	object->zoom_y = 255;
	object->state = BOUNCING_PROP_FALL_IN;
}

/* Pulls the prop down, growing it to its plain size, until it lands; then it can be hit and moves at the
   players. */
void bouncing_prop_fall_in(struct object *object)
{
	object->z_speed -= PIXELS(1) / 16;
	if (land_if_falling(object))
	{
		object->y_speed = 0;
		object->flags = OBJECT_SHOWN | OBJECT_HITTABLE;
		object->state = BOUNCING_PROP_FOLLOW;
		return;
	}
	uint8_t zoom = object->zoom_x - 8;
	if (zoom >= NORMAL_SIZE)
	{
		object->zoom_x = zoom;
		object->zoom_y = zoom;
		object->flags = OBJECT_SHOWN | OBJECT_ZOOMED;
	}
}

/* Sends the prop away once it is done. */
static void bouncing_prop_check_done(struct object *object)
{
	if (object->bouncing_prop.done)
	{
		object->flags = OBJECT_SHOWN;
		object->state = BOUNCING_PROP_LEAVE;
		object->action = 0;
		object->action_step = BOUNCING_PROP_LEAVE_START;
	}
}

/* Every 64 frames sets the prop moving slowly at the nearest player unless it is close; stops it at the
   floor's edge; once done it leaves. */
void bouncing_prop_follow(struct object *object)
{
	if (object->bouncing_prop.carrier_kind != 0)
		return;
	if (!(game.frame_count & 0x3F))
	{
		struct object *player = enemy_target_nearest_player(object);
		int16_t difference_x = object->x - player->x;
		uint16_t distance_x = difference_x < 0 ? -difference_x : difference_x;

		if (distance_x < 64)
		{
			int16_t difference_y = object->y - player->y;
			uint16_t distance_y = difference_y < 0 ? -difference_y : difference_y;

			if (distance_y < 64)
			{
				object->x_speed = 0;
				object->y_speed = 0;
				bouncing_prop_check_done(object);
				return;
			}
		}
		set_speeds_from_direction(object, direction_to_beside(object, player, object->parameter), WALK_HALF_PIXELS(1));
	}
	if (object->x_speed == 0 || object->y_speed == 0 || !(floor_ahead(object) & 0x80))
	{
		bouncing_prop_check_done(object);
		return;
	}
	object->x_speed = 0;
	object->y_speed = 0;
	if (object->bouncing_prop.done)
	{
		object->flags = OBJECT_SHOWN;
		object->state = BOUNCING_PROP_LEAVE;
		object->action = 0;
		object->action_step = 0;
	}
}

/* Runs the prop's bounce: off the edge first, then the landing. */
void bouncing_prop_bounce(struct object *object)
{
	switch (object->action_step)
	{
	case BOUNCING_PROP_BOUNCE_OFF_EDGE:
		bouncing_prop_bounce_off_edge(object);
		return;
	case BOUNCING_PROP_LAND:
		bouncing_prop_land(object);
		return;
	}
	unreachable();
}

/* Moves the knocked prop; at the screen's edge it bounces back up with its hit box. */
void bouncing_prop_bounce_off_edge(struct object *object)
{
	if (object->x >= 96 && object->x <= 351)
	{
		object->z_speed += PIXELS(3) / 32;
		check_hits_with_enemies(object);
		return;
	}
	object->x_speed = -object->x_speed;
	object->z_speed = PIXELS(3) / 2;
	object->action_step++;
	object->animation = ANIMATION_RESTART | 21;
	object->bouncing_prop.carrier_kind = 0;
	object->flags = OBJECT_SHOWN | OBJECT_IN_AIR;
	take_hit_box(object, bouncing_prop_bounce_off_edge_box);
}

/* Pulls the prop down; when it lands, counts a bounce: after the third it is done, otherwise it can be
   hit again and moves at the players. */
void bouncing_prop_land(struct object *object)
{
	if (!apply_gravity(object))
		return;
	object->x_speed = 0;
	if (--object->bouncing_prop.bounces_left != 0)
		object->flags = OBJECT_SHOWN | OBJECT_HITTABLE;
	else
		object->bouncing_prop.done = 1;
	object->animation = ANIMATION_RESTART | 18;
	object->state = BOUNCING_PROP_FOLLOW_2;
}
