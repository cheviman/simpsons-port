/**
 *    Name:        objects/fat_goon.c
 *    Description: the fat goons: their setups, entrances and starts
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    01-01-2027
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (Konami, 1991), decompiled into C by tools/decompile.py with the names of
 *    symbols.txt.
 */
#include "game.h"

/* Runs a fat goon that grabs: its start, then the enemies' shared fight by its step. */
void fat_goon_grabber_update(struct object *object, uint8_t state)
{
	switch (state)
	{
	case FAT_GOON_GRABBER_START:
		fat_goon_grabber_start(object);
		break;
	case ENEMY_THINK:
		enemy_think(object);
		break;
	case ENEMY_ACT:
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

/* Runs the fat goon with a mallet: its start, then the enemies' shared fight by its step. */
void mallet_goon_update(struct object *object, uint8_t state)
{
	switch (state)
	{
	case MALLET_GOON_START:
		mallet_goon_start(object);
		break;
	case ENEMY_THINK:
		enemy_think(object);
		break;
	case ENEMY_ACT:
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

/* Runs the fat goon that carries an obstacle in and throws it, then fights. */
void fat_goon_thrower_update(struct object *object, uint8_t state)
{
	switch (state)
	{
	case FAT_GOON_THROWER_START:
		fat_goon_thrower_start(object);
		break;
	case FAT_GOON_THROWER_STEPS:
		fat_goon_thrower_steps(object);
		break;
	case ENEMY_THINK:
		enemy_think(object);
		break;
	case ENEMY_ACT:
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

/* Runs the fat goon that comes down from the front under a balloon, four times its size at first, then
   fights. */
void fat_goon_descent_update(struct object *object, uint8_t state)
{
	switch (state)
	{
	case FAT_GOON_DESCENT_START:
		fat_goon_descent_start(object);
		break;
	case FAT_GOON_DESCENT_STEPS:
		fat_goon_descent_steps(object);
		break;
	case ENEMY_THINK:
		enemy_think(object);
		break;
	case ENEMY_ACT:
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

/* Runs the fat goon that walks in for a time and then fights. */
void fat_goon_walk_in_update(struct object *object, uint8_t state)
{
	switch (state)
	{
	case FAT_GOON_WALK_IN_START:
		fat_goon_walk_in_start(object);
		break;
	case FAT_GOON_WALK_IN_STEPS:
		fat_goon_walk_in_steps(object);
		break;
	case ENEMY_THINK:
		enemy_think(object);
		break;
	case ENEMY_ACT:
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

/* Runs the fat goon that shows after a wait and moves onto the floor, then fights. */
void fat_goon_delayed_update(struct object *object, uint8_t state)
{
	switch (state)
	{
	case FAT_GOON_DELAYED_START:
		fat_goon_delayed_start(object);
		break;
	case FAT_GOON_DELAYED_STEPS:
		fat_goon_delayed_steps(object);
		break;
	case ENEMY_THINK:
		enemy_think(object);
		break;
	case ENEMY_ACT:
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

/* Runs the fat goon that comes in from the front, walking back into the stage, then fights. */
void fat_goon_from_front_update(struct object *object, uint8_t state)
{
	switch (state)
	{
	case FAT_GOON_FROM_FRONT_START:
		fat_goon_from_front_start(object);
		break;
	case FAT_GOON_FROM_FRONT_STEPS:
		fat_goon_from_front_steps(object);
		break;
	case ENEMY_THINK:
		enemy_think(object);
		break;
	case ENEMY_ACT:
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

/* Runs the fat goon that walks down the screen, toward the front, out onto the ground, then fights. */
void fat_goon_entrance_update(struct object *object, uint8_t state)
{
	switch (state)
	{
	case FAT_GOON_ENTRANCE_START:
		fat_goon_entrance_start(object);
		break;
	case FAT_GOON_ENTRANCE_STEPS:
		fat_goon_entrance_steps(object);
		break;
	case ENEMY_THINK:
		enemy_think(object);
		break;
	case ENEMY_ACT:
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

/* Runs the fat goon that drops in and walks a route to its floor, then fights. */
void fat_goon_drop_update(struct object *object, uint8_t state)
{
	switch (state)
	{
	case FAT_GOON_DROP_START:
		fat_goon_drop_start(object);
		break;
	case FAT_GOON_DROP_ROUTE_UPDATE:
		fat_goon_drop_route_update(object);
		break;
	case ENEMY_THINK:
		enemy_think(object);
		break;
	case ENEMY_ACT:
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

/* Runs the fat goon that walks down the screen, toward the front, onto any floor, then fights. */
void fat_goon_entrance_to_floor_update(struct object *object, uint8_t state)
{
	switch (state)
	{
	case FAT_GOON_ENTRANCE_START:
		fat_goon_entrance_start(object);
		break;
	case FAT_GOON_ENTRANCE_TO_FLOOR_STEPS:
		fat_goon_entrance_to_floor_steps(object);
		break;
	case ENEMY_THINK:
		enemy_think(object);
		break;
	case ENEMY_ACT:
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

/* Runs the fat goon that stands out of play until it comes left of x 256 or is hit, then fights. */
void fat_goon_waiting_update(struct object *object, uint8_t state)
{
	switch (state)
	{
	case FAT_GOON_WAITING_START:
		fat_goon_waiting_start(object);
		break;
	case FAT_GOON_WAITING:
		fat_goon_waiting(object);
		break;
	case ENEMY_THINK:
		enemy_think(object);
		break;
	case ENEMY_ACT:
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

/* Runs a fat goon that strikes: its start, then the enemies' shared fight. */
void fat_goon_puncher_update(struct object *object, uint8_t state)
{
	switch (state)
	{
	case FAT_GOON_PUNCHER_START:
		fat_goon_puncher_start(object);
		break;
	case ENEMY_THINK:
		enemy_think(object);
		break;
	case ENEMY_ACT:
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

/* Runs the plain fat goon: its start, then the enemies' shared fight. */
void fat_goon_update(struct object *object, uint8_t state)
{
	switch (state)
	{
	case FAT_GOON_START:
		fat_goon_start(object);
		break;
	case ENEMY_THINK:
		enemy_think(object);
		break;
	case ENEMY_ACT:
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

/* Runs the fat goon that jumps in from a side of the cemetery, then fights. */
void fat_goon_jump_in_update(struct object *object, uint8_t state)
{
	switch (state)
	{
	case FAT_GOON_JUMP_IN_START:
		fat_goon_jump_in_start(object);
		break;
	case FAT_GOON_JUMP_IN_STEPS:
		fat_goon_jump_in_steps(object);
		break;
	case ENEMY_THINK:
		enemy_think(object);
		break;
	case ENEMY_ACT:
		enemy_attack(object);
		break;
	case ENEMY_REACT:
		enemy_react_with_pits(object);
		break;
	case ENEMY_CLIMB:
		enemy_climb(object);
		break;
	}
	enemy_check_hit(object);
	enemy_remove_off_screen(object);
}

/* Runs the fat goon that comes up from below the cemetery's floor, then fights. */
void fat_goon_from_below_update(struct object *object, uint8_t state)
{
	switch (state)
	{
	case FAT_GOON_FROM_BELOW_START:
		fat_goon_from_below_start(object);
		break;
	case FAT_GOON_FROM_BELOW_STEPS:
		fat_goon_from_below_steps(object);
		break;
	case ENEMY_THINK:
		enemy_think(object);
		break;
	case ENEMY_ACT:
		enemy_attack(object);
		break;
	case ENEMY_REACT:
		enemy_react_with_pits(object);
		break;
	case ENEMY_CLIMB:
		enemy_climb(object);
		break;
	}
	enemy_check_hit(object);
	enemy_remove_off_screen(object);
}

/* Runs a fat goon that grabs and body-slams: its start, then the enemies' shared fight. */
void fat_goon_jumper_update(struct object *object, uint8_t state)
{
	switch (state)
	{
	case FAT_GOON_JUMPER_START:
		fat_goon_jumper_start(object);
		break;
	case ENEMY_THINK:
		enemy_think(object);
		break;
	case ENEMY_ACT:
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

/* Sets a fat goon up: its sprite, hit box and life, facing left, with the direction to the nearest
   player taken, and the plain fat goon's behaviour. */
void fat_goon_setup(struct object *object)
{
	start_object_from_setup(object, fat_goon_object_setup);
	object->attributes |= OBJECT_FACES_LEFT;
	object->enemy_class = ENEMY_CLASS_FAT_GOON;
	enemy_look_at_target(object, enemy_target_nearest_player(object));
	object->behaviour = fat_goon_behaviour;
	object->retarget_time = 16;
}

/* Sets up the plain fat goon (with less life when its spawn's state is set) and lets it fight at once. */
void fat_goon_start(struct object *object)
{
	fat_goon_setup(object);
	if (object->parameter != 0)
		object->vitality = 8;
	object->parameter = 0;
	object->state = ENEMY_THINK;
}

/* Unused: turns the object into a fat goon: its setup and behaviour, its old target's side given back,
   thinking as a fat goon. */
void unused_become_fat_goon(struct object *enemy)
{
	enemy_start_as_type(enemy, fat_goon_object_setup, ENEMY_CLASS_FAT_GOON, fat_goon_behaviour, 14);
}

/* Sets a fat goon up with the grabbing behaviour. */
void fat_goon_grabber_setup(struct object *object)
{
	fat_goon_base_setup(object);
	object->behaviour = fat_goon_grabber_setup_enemy_behaviour;
}

/* Sets up the grabbing fat goon and lets it fight at once. */
void fat_goon_grabber_start(struct object *object)
{
	fat_goon_grabber_setup(object);
	fat_goon_weaken(object);
	if (object->parameter != 0)
		object->vitality = 8;
	object->parameter = 0;
	object->state = ENEMY_THINK;
}

/* Sets a fat goon up with the striking behaviour. */
void fat_goon_puncher_setup(struct object *object)
{
	fat_goon_base_setup(object);
	object->behaviour = fat_goon_puncher_setup_enemy_behaviour;
}

/* Sets up the striking fat goon and lets it fight at once. */
void fat_goon_puncher_start(struct object *object)
{
	fat_goon_puncher_setup(object);
	fat_goon_weaken(object);
	object->parameter = 0;
	object->state = ENEMY_THINK;
}

/* Sets a fat goon up without a behaviour: its sprite, hit box and life, facing left, with the direction
   to the nearest player taken. */
void fat_goon_base_setup(struct object *object)
{
	start_object_from_setup(object, fat_goon_base_object_setup);
	object->retarget_time = 16;
	object->attributes |= OBJECT_FACES_LEFT;
	object->enemy_class = ENEMY_CLASS_FAT_GOON;
	enemy_look_at_target(object, enemy_target_nearest_player(object));
}

/* Gives the fat goon less life when its spawn's state is set. */
void fat_goon_weaken(struct object *object)
{
	if (object->parameter != 0)
		object->vitality = 8;
}

/* Sets a fat goon up with the grabbing and body-slamming behaviour. */
void fat_goon_jumper_setup(struct object *object)
{
	fat_goon_base_setup(object);
	object->behaviour = fat_goon_jumper_setup_enemy_behaviour;
}

/* Sets up the grabbing and body-slamming fat goon and lets it fight at once. */
void fat_goon_jumper_start(struct object *object)
{
	fat_goon_jumper_setup(object);
	fat_goon_weaken(object);
	object->parameter = 0;
	object->state = ENEMY_THINK;
}

/* Sets the fat goon with a mallet up on a fat goon's setup: its own sprites and a behaviour of heavy
   strikes only. */
void mallet_goon_setup(struct object *object)
{
	fat_goon_base_setup(object);
	fat_goon_weaken(object);
	if (game_rules.score_by_enemy)
		object->points = POINTS_3;
	object->kind = KIND_FAT_GOON_WITH_MALLET;
	object->behaviour = mallet_goon_setup_enemy_behaviour;
}

/* Sets up the fat goon with a mallet and lets it fight at once. */
void mallet_goon_start(struct object *object)
{
	mallet_goon_setup(object);
	fat_goon_weaken(object);
	object->parameter = 0;
	object->state = ENEMY_THINK;
}

/* Sets up the fat goon that stands still, out of play. */
void fat_goon_waiting_start(struct object *object)
{
	fat_goon_setup(object);
	object->animation = ANIMATION_RESTART | 51;
	object->entrance_pending = 1;
	object->parameter = 0;
	object->retarget_time = 16;
	object->state++;
}

/* Keeps the standing fat goon out of play until it is hit or comes left of x 256, then lets it fight. */
void fat_goon_waiting(struct object *object)
{
	if (!(object->flags & OBJECT_WAS_HIT))
	{
		if (object->x < 256)
		{
			object->entrance_pending = 0;
			object->state++;
		}
		return;
	}
	object->entrance_pending = 0;
	object->state++;
}

/* Sets up the dropping fat goon, shown at once. */
void fat_goon_drop_start(struct object *object)
{
	fat_goon_setup(object);
	object->flags = OBJECT_SHOWN;
	object->attributes = OBJECT_PRIORITY_2;
	object->animation = ANIMATION_RESTART | 51;
	object->state++;
}

/* Runs the dropping fat goon's route by its substep. */
void fat_goon_drop_route_update(struct object *object)
{
	switch (object->action_step)
	{
	case FAT_GOON_DROP_FALL:
		fat_goon_drop_fall(object);
		return;
	case FAT_GOON_DROP_TAKE_ROUTE:
		fat_goon_drop_take_route(object);
		return;
	case FAT_GOON_DROP_WALK_FRONT_LEFT:
		fat_goon_drop_walk_front_left(object);
		return;
	case FAT_GOON_DROP_WALK_TO_FLOOR:
	case FAT_GOON_DROP_WALK_TO_FLOOR_2:
		fat_goon_drop_walk_to_floor(object);
		return;
	case FAT_GOON_DROP_WALK_RIGHT:
		fat_goon_drop_walk_right(object);
		return;
	case FAT_GOON_DROP_STOP:
		fat_goon_drop_stop(object);
		return;
	case FAT_GOON_DROP_FALL_AGAIN:
		fat_goon_drop_fall_again(object);
		return;
	case FAT_GOON_DROP_WALK_FRONT:
		fat_goon_drop_walk_front(object);
		return;
	}
}

/* Starts the fat goon falling for 96 frames. */
void fat_goon_drop_fall(struct object *object)
{
	object->z_speed = -PIXELS(1);
	object->timer = 96;
	object->action_step++;
}

/* When the fall ends, takes its route by its spawn's state: the substep to go on with, the floor to walk
   to, the wait. */
void fat_goon_drop_take_route(struct object *object)
{
	if (--object->timer == 0)
	{
		object->z_speed = 0;
		const struct fat_goon_drop_route *fat_goon_drop_route = &fat_goon_drop_routes[object->parameter];
		object->fat_goon_drop.route_floor = fat_goon_drop_route->floor;
		object->action_step = fat_goon_drop_route->next_step;
		object->floor_z = object->fat_goon_drop.route_floor;
		object->fat_goon_drop.route_wait = fat_goon_drop_route->wait;
	}
}

/* Starts the fat goon walking toward the front and to the left. */
void fat_goon_drop_walk_front_left(struct object *object)
{
	object->x_speed = -PIXELS(1) / 2;
	object->y_speed = -PIXELS(1) / 2;
	object->animation = ANIMATION_RESTART | 17;
	object->action_step++;
}

/* Walks until the floor under it is the route's floor, then lets the fat goon fight. */
void fat_goon_drop_walk_to_floor(struct object *object)
{
	if (FLOOR_HEIGHT(floor_at_offset(object, 0)) != object->fat_goon_drop.route_floor)
	{
		if (--object->fat_goon_drop.route_wait == 0)
			object->attributes = OBJECT_PRIORITY_1;
		return;
	}
	object->parameter = 0;
	object->flags = OBJECT_SHOWN | OBJECT_HITTABLE;
	object->state = ENEMY_THINK;
	object->timer = 0;
}

/* Starts the fat goon walking right for 32 frames. */
void fat_goon_drop_walk_right(struct object *object)
{
	object->x_speed = PIXELS(1) / 2;
	object->timer = 32;
	object->action_step++;
}

/* Stops the fat goon after its walk and waits 96 frames. */
void fat_goon_drop_stop(struct object *object)
{
	if (--object->timer == 0)
	{
		object->x_speed = 0;
		object->timer = 96;
		object->action_step++;
	}
}

/* After the wait, starts the fat goon falling again. */
void fat_goon_drop_fall_again(struct object *object)
{
	if (--object->timer == 0)
	{
		object->z_speed = -PIXELS(1);
		object->timer = 96;
		object->action_step++;
	}
}

/* After the second fall, starts the fat goon walking toward the front. */
void fat_goon_drop_walk_front(struct object *object)
{
	if (--object->timer == 0)
	{
		object->y_speed = -PIXELS(1) / 2;
		object->z_speed = 0;
		object->animation = ANIMATION_RESTART | 17;
		object->action_step++;
	}
}

/* Runs the steps of the fat goon that walks toward the front onto any floor, by its substep. */
void fat_goon_entrance_to_floor_steps(struct object *object)
{
	switch (object->action_step)
	{
	case FAT_GOON_ENTRANCE_SHOW:
		fat_goon_entrance_show(object);
		return;
	case FAT_GOON_ENTRANCE_TO_FLOOR_WALK_OUT:
		fat_goon_entrance_walk_out(object);
		return;
	case FAT_GOON_REACH_ANY_FLOOR:
		fat_goon_reach_any_floor(object);
		return;
	case FAT_GOON_ENTRANCE_TO_FLOOR_END:
		fat_goon_entrance_end(object);
		return;
	}
}

/* Shows the fat goon with the first sprite priority. */
void fat_goon_entrance_show(struct object *object)
{
	object->flags = OBJECT_SHOWN;
	object->attributes = OBJECT_PRIORITY_1;
	object->action_step++;
}

/* Waits until there is floor under the fat goon, then takes that floor's height and priority. */
void fat_goon_reach_any_floor(struct object *object)
{
	uint8_t cell = floor_at_offset(object, 0);

	if (!(cell & 0x80))
		goon_take_floor(object, cell);
}

/* Sets up the entering fat goon: its wait and attributes by its spawn's state. */
void fat_goon_entrance_start(struct object *object)
{
	fat_goon_setup(object);
	object->flags = OBJECT_SHOWN;
	object->animation = ANIMATION_RESTART | 17;
	object->fat_goon_entrance.entrance_wait = fat_goon_entrances[object->parameter].wait;
	object->attributes = fat_goon_entrances[object->parameter].attributes;
	object->timer = 8;
	object->state++;
}

/* Runs the steps of the fat goon stepping out onto the ground, by its substep. */
void fat_goon_entrance_steps(struct object *object)
{
	switch (object->action_step)
	{
	case FAT_GOON_ENTRANCE_APPEAR:
		fat_goon_entrance_appear(object);
		return;
	case FAT_GOON_ENTRANCE_POSE:
		fat_goon_entrance_pose(object);
		return;
	case FAT_GOON_ENTRANCE_POSE_END:
		fat_goon_entrance_pose_end(object);
		return;
	case FAT_GOON_ENTRANCE_WALK_OUT:
		fat_goon_entrance_walk_out(object);
		return;
	case FAT_GOON_ENTRANCE_REACH_GROUND:
		fat_goon_reach_ground(object);
		return;
	case FAT_GOON_ENTRANCE_END:
		fat_goon_entrance_end(object);
		return;
	}
}

/* Shows the fat goon; without a pose in its spawn's state it goes straight to walking out. */
void fat_goon_entrance_appear(struct object *object)
{
	object->flags = OBJECT_SHOWN;
	if (!(object->parameter & 0x80))
	{
		object->action_step = FAT_GOON_ENTRANCE_WALK_OUT;
		return;
	}
	object->action_step++;
}

/* After its wait, starts the fat goon's pose. */
void fat_goon_entrance_pose(struct object *object)
{
	if (--object->fat_goon_entrance.entrance_wait == 0)
	{
		object->animation = ANIMATION_RESTART | 49;
		object->action_step++;
	}
}

/* When the pose ends, starts the walking animation. */
void fat_goon_entrance_pose_end(struct object *object)
{
	if (object->animation_flags & ANIMATION_ENDED)
	{
		object->fat_goon_entrance.entrance_wait = 1;
		object->animation = ANIMATION_RESTART | 17;
		object->action_step++;
	}
}

/* After its wait, starts the fat goon walking down the screen, toward the front. */
void fat_goon_entrance_walk_out(struct object *object)
{
	if (--object->fat_goon_entrance.entrance_wait == 0)
	{
		object->y_speed = -PIXELS(1);
		object->action_step++;
	}
}

/* Sets up the fat goon that walks in for as many frames as its spawn's state says. */
void fat_goon_walk_in_start(struct object *object)
{
	fat_goon_setup(object);
	object->timer = object->parameter;
	object->parameter = 0;
	object->state++;
}

/* Runs the steps of the walking-in fat goon by its substep, keeping its priority by the floor. */
void fat_goon_walk_in_steps(struct object *object)
{
	switch (object->action_step)
	{
	case FAT_GOON_WALK_IN_GO:
		goon_rush_in_start(object);
		break;
	case FAT_GOON_WALK_IN_END:
		fat_goon_walk_in_end(object);
		break;
	}
	goon_follow_floor(object);
}

/* When the walk's frames run out, faces the nearest player and lets the fat goon fight. */
void fat_goon_walk_in_end(struct object *object)
{
	if (--object->timer != 0)
		return;
	goon_walk_at_nearest_player(object);
}

/* Sets up the fat goon coming in from the front, facing the nearest player. */
void fat_goon_from_front_start(struct object *object)
{
	fat_goon_setup(object);
	goon_show_at_front(object);
}

/* Runs the steps of the fat goon coming in from the front, by its substep. */
void fat_goon_from_front_steps(struct object *object)
{
	switch (object->action_step)
	{
	case FAT_GOON_FROM_FRONT_PLACE:
		fat_goon_from_front_place(object);
		return;
	case FAT_GOON_FROM_FRONT_WALK:
		fat_goon_from_front_walk(object);
		return;
	case FAT_GOON_FROM_FRONT_WAIT:
		fat_goon_from_front_wait(object);
		return;
	}
}

/* Puts the fat goon toward the front, at the x its spawn's state picks, walking back into the stage. */
void fat_goon_from_front_place(struct object *object)
{
	object->flags = OBJECT_SHOWN;
	object->x = fat_goon_from_front_xs[object->parameter];
	object->y = 64;
	object->y_speed = PIXELS(1);
	object->action_step++;
}

/* Walks back into the stage until there is floor under it, facing its target every 8 frames. */
void fat_goon_from_front_walk(struct object *object)
{
	uint8_t cell = floor_at_offset(object, 0);

	if (!(cell & 0x80))
	{
		object->next_floor_cell = cell;
		object->floor_z = FLOOR_HEIGHT(cell);
		object->parameter = 0;
		object->flags = OBJECT_SHOWN | OBJECT_HITTABLE;
		object->timer = 32;
		object->action_step++;
	}
	goon_face_target_now_and_then(object);
}

/* Waits 32 frames on the floor facing its target, then lets the fat goon fight. */
void fat_goon_from_front_wait(struct object *object)
{
	if (--object->timer != 0)
	{
		goon_face_target_now_and_then(object);
		return;
	}
	object->state++;
}

/* Sets up the fat goon that carries an obstacle, its spawn's state kept to give to the obstacle. */
void fat_goon_thrower_start(struct object *object)
{
	object->fat_goon_thrower.carry_time = object->parameter;
	fat_goon_setup(object);
	object->animation = ANIMATION_RESTART | 38;
	object->fat_goon_thrower.start_cell = floor_at_offset(object, 0);
	object->parameter = 0;
	object->state++;
}

/* Runs the thrower's steps by its substep, stopping where the floor ahead changes. */
void fat_goon_thrower_steps(struct object *object)
{
	switch (object->action_step)
	{
	case FAT_GOON_THROWER_PICK_UP:
		fat_goon_thrower_pick_up(object);
		break;
	case FAT_GOON_THROWER_CARRY:
		fat_goon_thrower_carry(object);
		break;
	case FAT_GOON_THROWER_THROW:
		fat_goon_thrower_throw(object);
		break;
	case FAT_GOON_THROWER_END:
		enemy_end_action_with_time(object);
		break;
	}
	if (floor_ahead(object) != object->fat_goon_thrower.start_cell)
	{
		object->x_speed = 0;
		object->y_speed = 0;
	}
}

/* Puts in the obstacle the fat goon carries on its head and starts it walking; without a free slot it
   fights at once. */
void fat_goon_thrower_pick_up(struct object *object)
{
	object->timer = 64;
	if (object->target_direction < TURN / 4 || object->target_direction >= (TURN * 3) / 4)
		object->x_speed = PIXELS(2);
	else
		object->x_speed = -PIXELS(1);
	struct object *carried = spawn_child_object(object, fat_goon_thrower_pick_up_child);
	if (carried == NULL)
	{
		object->state = ENEMY_THINK;
		object->timer = 0;
		return;
	}
	object->fat_goon_thrower.carried_object = carried;
	carried->parameter = object->fat_goon_thrower.carry_time;
	carried->carried = true;
	object->fat_goon_thrower.carry_time = 8;
	object->action_step++;
}

/* Stops the fat goon and starts its throw. */
static void fat_goon_get_ready_to_throw(struct object *object)
{
	object->animation = ANIMATION_RESTART | 39;
	object->timer = 16;
	object->x_speed = 0;
	object->y_speed = 0;
	object->action_step++;
}

/* Walks with the obstacle on its head, and starts the throw when its steps run out or the target is
   near. */
void fat_goon_thrower_carry(struct object *object)
{
	struct object *carried = object->fat_goon_thrower.carried_object;

	carried->carried = true;
	if (carried->state & 0x80)
	{
		object->state = ENEMY_REACT;
		object->action = 0;
		object->action_step = 0;
		return;
	}
	enemy_look_at_target(object, enemy_target_nearest_player(object));
	if (--object->timer == 0)
	{
		object->timer = 16;
		if (--object->fat_goon_thrower.carry_time == 0)
		{
			fat_goon_get_ready_to_throw(object);
			enemy_face_target(object);
			return;
		}
		object->x_speed = PIXELS(1) / 64;
		object->y_speed = PIXELS(1) / 4;
		if (object->target_direction & 0x80)
			object->y_speed = -object->y_speed;
	}
	carried = object->fat_goon_thrower.carried_object;
	carried->animation_flags |= ANIMATION_DRAW_NOW;
	carried->x = object->x;
	carried->y = object->y;
	carried->z = object->z + 68;
	if (object->target_dy < 16 && object->target_dx < 96)
	{
		uint16_t screen_offset = object->x - 96;

		if (screen_offset < 256)
			fat_goon_get_ready_to_throw(object);
	}
	enemy_face_target(object);
}

/* At the throw's frame, sends the carried obstacle flying the way the fat goon faces. */
void fat_goon_thrower_throw(struct object *object)
{
	if (!(object->animation_flags & ANIMATION_MARK))
		return;
	struct object *carried = object->fat_goon_thrower.carried_object;
	carried->state = 2;
	carried->x_speed = PIXELS(7) / 2;
	carried->z_speed = PIXELS(1);
	if (object->attributes & OBJECT_FACES_LEFT)
		carried->x_speed = -carried->x_speed;
	object->timer = 32;
	object->action_step++;
}

/* Waits until the fat goon is over the ground floor, then takes its priority and height. */
void fat_goon_reach_ground(struct object *object)
{
	uint8_t cell = floor_at_offset(object, 0);

	if (!(cell & 0x80) && !(cell & 0xF))
		goon_take_floor(object, cell);
}

/* After its last wait, stops the fat goon and lets it fight. */
void fat_goon_entrance_end(struct object *object)
{
	if (--object->timer == 0)
	{
		object->parameter = 0;
		object->flags = OBJECT_SHOWN | OBJECT_HITTABLE;
		object->x_speed = 0;
		object->y_speed = 0;
		object->state++;
	}
}

/* Sets up the hidden fat goon: its wait, its floor wait and the direction and speed it comes in by. */
void fat_goon_delayed_start(struct object *object)
{
	fat_goon_puncher_setup(object);
	object->state++;
	object->animation = ANIMATION_RESTART | 2;
	object->attributes = (object->attributes & ~OBJECT_PRIORITY) | OBJECT_PRIORITY_2;
	object->flags = OBJECT_IN_AIR;
	const struct delayed_start *delayed_start = &delayed_fat_goon_starts[object->parameter];
	object->fat_goon_delayed.appear_wait = delayed_start->wait;
	object->timer = delayed_start->floor_wait;
	object->fat_goon_delayed.direction = delayed_start->direction;
	object->fat_goon_delayed.speed = delayed_start->speed;
	object->parameter = 0;
}

/* Runs the delayed fat goon's steps by its substep. */
void fat_goon_delayed_steps(struct object *object)
{
	switch (object->action_step)
	{
	case FAT_GOON_DELAYED_APPEAR:
		fat_goon_delayed_appear(object);
		return;
	case FAT_GOON_DELAYED_REACH_GROUND:
		fat_goon_reach_ground(object);
		return;
	case FAT_GOON_DELAYED_ENTRANCE_END:
		fat_goon_entrance_end(object);
		return;
	}
}

/* When its wait runs out, shows the fat goon and starts it moving by its direction and speed. */
void fat_goon_delayed_appear(struct object *object)
{
	if (--object->fat_goon_delayed.appear_wait != 0)
		return;
	object->flags = OBJECT_SHOWN;
	set_speeds_from_direction(object, object->fat_goon_delayed.direction, object->fat_goon_delayed.speed);
	object->action_step++;
}

/* Sets up the fat goon coming down from the front, high and four times its size, with the balloon it
   will let go of. */
void fat_goon_descent_start(struct object *object)
{
	fat_goon_setup(object);
	struct object *child = spawn_child_object(object, fat_goon_descent_child);
	if (child == NULL)
	{
		object->timer = 0;
		object->parameter = 0;
		object->state = ENEMY_THINK;
		return;
	}
	object->fat_goon.carried_object = child;
	object->animation = ANIMATION_RESTART | 47;
	object->timer = 104;
	const struct descent_start *descent_start = &fat_goon_descent_starts[object->parameter];
	object->x = descent_start->x;
	object->y = 96;
	object->z = 224;
	object->x_speed = descent_start->x_speed;
	object->y_speed = PIXELS(1);
	object->z_speed = -PIXELS(2);
	object->floor_z = 0;
	object->zoom_x = NORMAL_SIZE / 4;
	object->zoom_y = NORMAL_SIZE / 4;
	object->parameter = 0;
	object->state++;
}

/* Runs the descending fat goon's steps by its substep, facing its target. */
void fat_goon_descent_steps(struct object *object)
{
	switch (object->action_step)
	{
	case FAT_GOON_DESCENT_FALL:
		fat_goon_descent_fall(object);
		break;
	case FAT_GOON_DESCENT_LAND:
		fat_goon_descent_land(object);
		break;
	}
	enemy_face_target(object);
}

/* Shrinks the fat goon to its size as it goes back into the stage, and after its time lets the balloon
   go. */
void fat_goon_descent_fall(struct object *object)
{
	uint8_t cell = floor_at_offset(object, 0);

	if (!(cell & 0x80))
		object->floor_z = FLOOR_HEIGHT(cell);
	uint8_t bigger_zoom = object->zoom_x + 1;
	if (bigger_zoom <= NORMAL_SIZE)
	{
		object->zoom_x = bigger_zoom;
		object->zoom_y = bigger_zoom;
		object->flags = OBJECT_SHOWN | OBJECT_ZOOMED | OBJECT_IN_AIR;
	}
	if (--object->timer == 0)
	{
		object->y_speed = 0;
		object->fat_goon.carried_object->state = DESCENT_BALLOON_RELEASE;
		object->flags = OBJECT_SHOWN | OBJECT_HITTABLE | OBJECT_IN_AIR;
		object->animation = ANIMATION_RESTART | 40;
		object->action_step++;
	}
	land_if_falling(object);
}

/* Falls to the floor, then faces the nearest player and lets the fat goon fight. */
void fat_goon_descent_land(struct object *object)
{
	if (!apply_gravity(object))
		return;
	goon_walk_at_nearest_player(object);
}

/* Sets up the fat goon coming in from a side of the cemetery, walking in. */
void fat_goon_jump_in_start(struct object *object)
{
	object->x = fat_goon_jump_in_xs[object->parameter & 0x7F];
	if (object->parameter & 0x80)
		object->vitality = 1;
	object->parameter = 0;
	fat_goon_puncher_setup(object);
	object->flags = OBJECT_SHOWN;
	object->attributes = OBJECT_PRIORITY_2;
	goon_run_over_cemetery(object);
}

/* Runs the steps of the fat goon jumping in, by its substep. */
void fat_goon_jump_in_steps(struct object *object)
{
	switch (object->action_step)
	{
	case FAT_GOON_JUMP_IN_JUMP:
		fat_goon_jump_in_jump(object);
		return;
	case FAT_GOON_JUMP_IN_LAND:
		goon_jump_in_land(object);
		return;
	}
}

/* Walks in until there is floor ahead, then jumps onto it. */
void fat_goon_jump_in_jump(struct object *object)
{
	uint8_t cell = floor_ahead_x(object);

	object->floor_cell = cell;
	if (cell & 0x80)
	{
		object->z_speed = game.cemetery_scroll_speed;
		return;
	}
	object->floor_z = FLOOR_HEIGHT(cell);
	object->attributes &= OBJECT_OWN_COLOUR | OBJECT_FACES_LEFT;
	goon_start_leap(object);
}

/* Sets up the fat goon under the cemetery's floor, at the x its spawn's state picks. */
void fat_goon_from_below_start(struct object *object)
{
	object->x = fat_goon_from_below_xs[object->parameter];
	object->parameter = 0;
	object->z = -128;
	fat_goon_grabber_setup(object);
	object->flags = OBJECT_SHOWN;
	goon_start_under_cemetery(object);
}

/* Runs the steps of the fat goon coming up from below, by its substep. */
void fat_goon_from_below_steps(struct object *object)
{
	switch (object->action_step)
	{
	case FAT_GOON_FROM_BELOW_RISE:
		goon_from_below_leap(object);
		return;
	case FAT_GOON_FROM_BELOW_LAND:
		goon_jump_in_land(object);
		return;
	}
}
