/**
 *    Name:        enemies/knight.c
 *    Description: stage 6's knight: its ways in, its blow and its fall out of its first form
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    01-01-2027
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (Konami, 1991), decompiled into C by tools/decompile.py with the names of
 *    symbols.txt.
 */
#include "game.h"

/* Runs a knight of stage 6: its setup, its way in and the shared enemy steps; beaten while in its first
   form, it falls instead of dying. */
void knight_update(struct object *object, uint8_t state)
{
	switch (state)
	{
	case KNIGHT_SETUP:
		knight_setup(object);
		break;
	case KNIGHT_COME_IN:
		knight_come_in(object);
		break;
	case ENEMY_THINK:
		enemy_think(object);
		break;
	case ENEMY_ACT:
		enemy_attack(object);
		break;
	case ENEMY_HURT:
		enemy_hurt(object);
		break;
	case ENEMY_CLIMB:
		enemy_climb(object);
		break;
	case KNIGHT_LOSE_FIRST_FORM:
		knight_lose_first_form(object);
		break;
	}
	if (!object->knight.first_form || object->vitality != 0 || (object->state & 0x80))
	{
		enemy_check_hit(object);
		enemy_remove_off_screen(object);
		return;
	}
	if (game_rules.score_by_enemy)
		object->points = (object->points & ~(POINTS_FOR_NO_ONE | POINTS_PLAYER)) |
			(object->hit_by->shadow_player & (POINTS_FOR_NO_ONE | POINTS_PLAYER));
	take_hit_box(object, knight_body_box);
	queue_sound(SOUND_HIT);
	object->flags = OBJECT_SHOWN;
	object->state = KNIGHT_LOSE_FIRST_FORM;
	object->action_step = 0;
	enemy_remove_off_screen(object);
}

/* The knight's attack by its step: a blow on the animation's marked frame. */
void knight_strike_action(struct object *object, uint8_t step)
{
	switch (step)
	{
	case KNIGHT_STRIKE_START:
		knight_strike_start(object);
		return;
	case KNIGHT_STRIKE_HIT:
		knight_strike_hit(object);
		return;
	case KNIGHT_STRIKE_END:
		knight_strike_end(object);
		return;
	}
	unreachable();
}

/* The knight beaten in its first form, by its action_step: it falls and comes back as its fighting kind. */
void knight_lose_first_form(struct object *object)
{
	switch (object->action_step)
	{
	case KNIGHT_FALL:
		knight_fall(object);
		return;
	case KNIGHT_GET_UP:
		knight_get_up(object);
		return;
	}
}

/* Pulls the beaten knight down; when it lands, puts in what it leaves behind, plays its next animation
   and gives back the side of its target it held. */
void knight_fall(struct object *object)
{
	object->x_speed = 0;
	object->y_speed = 0;
	if (!apply_gravity(object))
		return;
	spawn_child_object(object, knight_fall_child);
	enemy_leave_side_if_holding(object, object->target);
	if (game_rules.enemy_balance && object->carried != 0)
	{
		knight_fall_for_good(object);
		return;
	}
	object->animation = ANIMATION_RESTART | 8;
	object->action_step++;
}

/* When that animation ends, the knight takes its fighting kind (fighting_kind) with one vitality point
   and fights again. */
void knight_get_up(struct object *object)
{
	if (object->animation_flags & ANIMATION_ENDED)
	{
		object->kind = object->knight.second_form_kind;
		object->animation = ANIMATION_RESTART;
		object->flags = OBJECT_SHOWN | OBJECT_HITTABLE;
		object->state = ENEMY_THINK;
		object->vitality = 1;
		object->action = 0;
		object->action_step = 0;
		object->parameter = 0;
		object->knight.first_form = 0;
	}
}

/* Sets the knight up with its behaviour knight_behaviour in its first form, its fighting kind from
   knight_entrances: with 128 added to its parameter hidden, with the entrance kind, wait and x from
   there too; otherwise fighting at once. */
void knight_setup(struct object *object)
{
	start_object_from_setup(object, knight_object_setup);
	object->knight.vanishes = 1;
	object->knight.first_form++;
	object->behaviour = knight_behaviour;
	object->retarget_time = 16;
	object->floor_z = 0;
	const struct knight_entrance *entrance = knight_entrances;
	uint8_t parameter = object->parameter;
	if (!(parameter & 0x80))
	{
		entrance += parameter;
		object->knight.second_form_kind = entrance->second_form_kind;
		knight_may_fall_in_one(object, parameter);
		object->parameter = 0;
		object->state = ENEMY_THINK;
		return;
	}
	object->flags = OBJECT_HIDDEN;
	entrance += object->parameter & 0x7F;
	object->timer = entrance->wait;
	object->kind = entrance->first_form_kind;
	knight_may_fall_in_one(object, entrance->wait);
	object->knight.second_form_kind = entrance->second_form_kind;
	object->x = entrance->x * 16;
	object->state++;
}

/* The knight's way in, by its action_step (knight_entrance_styles gives where it starts). */
void knight_come_in(struct object *object)
{
	switch (object->action_step)
	{
	case KNIGHT_CHOOSE_ENTRANCE:
		knight_choose_entrance(object);
		return;
	case KNIGHT_JUMP_IN:
		knight_jump_in(object);
		return;
	case KNIGHT_JUMP_RISE:
	case KNIGHT_JUMP_RISE_2:
		knight_jump_rise(object);
		return;
	case KNIGHT_JUMP_LAND:
	case KNIGHT_JUMP_LAND_2:
		knight_jump_land(object);
		return;
	case KNIGHT_WALK_IN_START:
		knight_walk_in_start(object);
		return;
	case KNIGHT_WALK_IN:
		knight_walk_in(object);
		return;
	case KNIGHT_WALK_IN_END:
		knight_walk_in_end(object);
		return;
	case KNIGHT_JUMP_IN_STRAIGHT:
		knight_jump_in_straight(object);
		return;
	case KNIGHT_LEAP_IN:
		knight_leap_in(object);
		return;
	case KNIGHT_LEAP_RISE:
		knight_leap_rise(object);
		return;
	case KNIGHT_LEAP_LAND:
		knight_leap_land(object);
		return;
	}
}

/* Takes the step the knight's way in starts at and its slowdown from knight_entrance_styles. */
void knight_choose_entrance(struct object *object)
{
	object->action_step = knight_entrance_styles[object->parameter & 0x7F].step;
	object->knight.entrance_slowdown = knight_entrance_styles[object->parameter & 0x7F].slowdown;
	object->parameter = 0;
}

/* Counts the knight's wait down; when it is over the knight appears far back, small, with a sound. True
   while it waits. */
static bool knight_waits_to_jump_in(struct object *object)
{
	if (--object->timer != 0)
		return true;
	queue_sound(SOUND_FALL);
	object->flags = OBJECT_SHOWN | OBJECT_ZOOMED | OBJECT_IN_AIR;
	object->zoom_x = NORMAL_SIZE * 2;
	object->zoom_y = NORMAL_SIZE * 2;
	object->attributes = OBJECT_PRIORITY_2;
	return false;
}

/* After its wait, the knight jumps in from the back, drawn small, with a sound. */
void knight_jump_in(struct object *object)
{
	if (knight_waits_to_jump_in(object))
		return;
	object->x_speed = PIXELS(1) / 2;
	object->z_speed = PIXELS(3);
	object->action_step++;
}

/* Grows the jumping knight and slows its rise; once it falls, moves it toward the front. */
void knight_jump_rise(struct object *object)
{
	knight_grow(object);
	object->z_speed -= PIXELS(1) / 16;
	if (object->z_speed < 0)
	{
		object->y_speed = -PIXELS(1) / 2;
		object->attributes = OBJECT_PRIORITY_1;
		object->action_step++;
	}
}

/* Pulls the knight down until it lands with a sound, then lets it be hit and fight. */
static void knight_fall_to_fight(struct object *object)
{
	object->z_speed -= PIXELS(1) / 8;
	if (!land_if_falling(object))
		return;
	queue_sound(SOUND_THUD);
	object->flags = OBJECT_SHOWN | OBJECT_HITTABLE;
	object->x_speed = 0;
	object->y_speed = 0;
	object->z_speed = 0;
	object->action = 0;
	object->action_step = 0;
	object->state++;
}

/* Grows the knight and pulls it down until it lands with a sound, then makes it hittable and lets it
   fight. */
void knight_jump_land(struct object *object)
{
	knight_grow(object);
	knight_fall_to_fight(object);
}

/* Shows an enemy that comes in from the back at its zoom, or plain once it reaches its size. */
void show_coming_down(struct object *object, uint8_t zoom)
{
	if (zoom < NORMAL_SIZE)
		object->flags = OBJECT_SHOWN | OBJECT_IN_AIR;
	else
	{
		object->zoom_x = zoom;
		object->zoom_y = zoom;
		object->flags = OBJECT_SHOWN | OBJECT_ZOOMED | OBJECT_IN_AIR;
	}
}

/* Grows the jumping knight by a step each frame until it reaches its normal size. */
void knight_grow(struct object *object)
{
	show_coming_down(object, object->zoom_x - 1);
}

/* Shows the knight that walks in from the right. */
void knight_walk_in_start(struct object *object)
{
	object->flags = OBJECT_SHOWN;
	object->attributes = OBJECT_FACES_LEFT | OBJECT_PRIORITY_1;
	object->action_step++;
}

/* When the scroll brings the knight on, walks it in from the right toward the front for 32 frames. */
void knight_walk_in(struct object *object)
{
	if (object->x < 352)
	{
		object->x_speed = -PIXELS(1) / 4;
		object->y_speed = -PIXELS(1) / 2;
		object->animation = ANIMATION_RESTART | 1;
		object->timer = 32;
		object->action_step++;
	}
}

/* Counts the walk down, then makes the knight hittable and lets it fight. */
void knight_walk_in_end(struct object *object)
{
	if (--object->timer == 0)
	{
		object->flags = OBJECT_SHOWN | OBJECT_HITTABLE;
		object->state = ENEMY_THINK;
	}
}

/* After its wait, the knight jumps in from the back straight up, small, with a sound. */
void knight_jump_in_straight(struct object *object)
{
	if (knight_waits_to_jump_in(object))
		return;
	object->z_speed = PIXELS(3);
	object->action_step++;
}

/* After its wait, the knight leaps in from the back fast across, small, with a sound. */
void knight_leap_in(struct object *object)
{
	if (knight_waits_to_jump_in(object))
		return;
	object->x_speed = PIXELS(4);
	object->z_speed = PIXELS(2);
	object->action_step++;
}

/* Grows the leaping knight and slows it; once it falls, moves it toward the front with a sound. */
void knight_leap_rise(struct object *object)
{
	knight_grow(object);
	object->x_speed -= PIXELS(1) / 16;
	object->z_speed -= PIXELS(1) / 16;
	if (object->z_speed >= 0)
		return;
	queue_sound(SOUND_THUD);
	object->y_speed = -PIXELS(1) / 2;
	object->attributes = OBJECT_PRIORITY_1;
	object->action_step++;
}

/* Grows the knight, slows it by its slowdown (entrance_slowdown) and pulls it down until it lands with a
   sound, then lets it fight. */
void knight_leap_land(struct object *object)
{
	knight_grow(object);
	object->x_speed -= object->knight.entrance_slowdown;
	knight_fall_to_fight(object);
}

/* Starts the knight's blow, turned to its player. */
void knight_strike_start(struct object *object)
{
	object->animation = ANIMATION_RESTART | 16;
	object->action_step++;
	face_target(object);
}

/* On the blow's marked frame, gives the knight its attacking hit box. */
void knight_strike_hit(struct object *object)
{
	if (!(object->animation_flags & ANIMATION_MARK))
		return;
	take_hit_box(object, knight_strike_hit_box);
	object->action_step++;
	knight_strike_end(object);
}

/* When the blow ends, gives the knight back its plain hit box and ends the action. */
void knight_strike_end(struct object *object)
{
	if (!(object->animation_flags & ANIMATION_ENDED))
		return;
	take_hit_box(object, knight_body_box);
	object->state = ENEMY_THINK;
	object->timer = 0;
}

/* One with an odd number has 1 of health, and does not get up once it falls. */
void knight_may_fall_in_one(struct object *object, uint8_t number)
{
	if (!game_rules.enemy_balance || !(number & 1))
		return;
	object->carried = 1;
	object->vitality = 1;
}

/* It fell and does not get up: it is beaten in its second form. */
void knight_fall_for_good(struct object *object)
{
	object->state = ENEMY_HURT;
	object->action = 0;
	object->action_step = 0;
	object->parameter = 0;
	object->knight.first_form = 0;
	object->kind = object->knight.second_form_kind;
}
