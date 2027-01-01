/**
 *    Name:        objects/floor_scenery.c
 *    Description: the stages' scenery: the pieces that write their shape into the floor map, the rising, looping and solid ones, and debris
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    01-01-2027
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (Konami, 1991), decompiled into C by tools/decompile.py with the names of
 *    symbols.txt.
 */
#include "game.h"

/* Runs a scenery object that writes its shape into the floor map as the scroll brings it in; nothing
   puts one in. */
void floor_blocker_update(struct object *object, uint8_t state)
{
	switch (state)
	{
	case FLOOR_BLOCKER_START:
		floor_blocker_start(object);
		break;
	case FLOOR_BLOCKER_STEPS:
		floor_blocker_steps(object);
		break;
	case FLOOR_BLOCKER_WAIT:
		floor_blocker_wait();
		break;
	}
	remove_off_screen(object, false);
}

/* Sets up the floor blocker scenery at x 384 and takes the floor map's row and column under it. */
void floor_blocker_start(struct object *object)
{
	start_object_from_setup(object, floor_blocker_setup);
	object->flags = OBJECT_SHOWN;
	object->x = 384;
	object->y -= 2;
	object->blocked++;
	uint8_t row = floor_cell_under(object);
	object->floor_blocker.floor_start = game.floor_cell_column;
	object->floor_blocker.floor_row = row;
	object->floor_blocker.part = 0;
	object->blocked = 0;
	object->state++;
	floor_blocker_wait();
}

/* Does nothing once all its floor cells are written. */
void floor_blocker_wait(void)
{
}

/* Writes the next part of its floor shape as the scroll brings it in. */
void floor_blocker_steps(struct object *object)
{
	switch (object->floor_blocker.part)
	{
	case FLOOR_BLOCKER_FIRST_PART:
		floor_blocker_first_part(object);
		return;
	case FLOOR_BLOCKER_SECOND_PART:
		floor_blocker_second_part(object);
		return;
	case FLOOR_BLOCKER_LAST_PART:
		floor_blocker_last_part(object);
		return;
	case FLOOR_BLOCKER_PART_WAIT:
		floor_blocker_part_wait();
		return;
	}
	unreachable();
}

/* Writes the first part of its shape into the floor map once the scroll brings it left of x 384. */
void floor_blocker_first_part(struct object *object)
{
	if (object->x >= 384)
		return;
	floor_blocker_write_cells(object, floor_blocker_shape_1);
	object->floor_blocker.part++;
}

/* Writes the second part once left of x 352. */
void floor_blocker_second_part(struct object *object)
{
	if (object->x >= 352)
		return;
	floor_blocker_write_cells(object, floor_blocker_shape_2);
	object->floor_blocker.part++;
}

/* Writes the last part once left of x 320. */
void floor_blocker_last_part(struct object *object)
{
	if (object->x < 320)
	{
		floor_blocker_write_cells(object, floor_blocker_shape_3);
		object->state++;
	}
	floor_blocker_part_wait();
}

/* Does nothing until the scroll brings the next part in. */
void floor_blocker_part_wait(void)
{
}

/* Writes 4 columns of 3 floor cells from the given shape into the floor map at the object's column. */
void floor_blocker_write_cells(struct object *object, const uint8_t *cells)
{
	uint8_t floor_column = object->floor_blocker.floor_start + object->floor_blocker.part * 4 - 3;
	uint8_t row = object->floor_blocker.floor_row;
	for (uint8_t floor_columns_left = 4; floor_columns_left != 0; floor_columns_left--)
	{
		FLOOR_CELL_AT(floor_column, row - 1) = *cells;
		FLOOR_CELL_AT(floor_column, row) = cells[4];
		FLOOR_CELL_AT(floor_column, row + 1) = cells[8];
		floor_column++;
		cells++;
	}
}

/* Runs a piece of stage 1's scenery that no one can walk into, gone once off screen. */
void solid_scenery_update(struct object *object, uint8_t state)
{
	switch (state)
	{
	case SOLID_SCENERY_START:
		solid_scenery_start(object);
		break;
	case SOLID_SCENERY_IDLE:
		solid_scenery_idle();
		break;
	}
	if (!X_BETWEEN(object->x, PAST_LEFT(64), PAST_RIGHT(112)))
		object->flags = OBJECT_FREE;
}

/* Runs the scenery of stage 2 that sets its shape in the floor, then charges with one goon, or two with
   three or more players; each of its parts has its own steps. */
void charging_scenery_update(struct object *object, uint8_t state)
{
	switch (state)
	{
	case CHARGING_SCENERY_START:
		charging_scenery_start(object);
		break;
	case CHARGING_SCENERY_WAIT_SHAPE:
		charging_scenery_wait_shape(object);
		break;
	case CHARGING_SCENERY_WAIT_TARGET:
		charging_scenery_wait_target(object);
		break;
	case CHARGING_SCENERY_CHARGE:
		charging_scenery_charge(object);
		break;
	}
	switch (object->charging_scenery.part)
	{
	case CHARGING_SCENERY_FIRST_PART:
		charging_scenery_first_part(object);
		return;
	case CHARGING_SCENERY_SECOND_PART:
		charging_scenery_second_part(object);
		return;
	case CHARGING_SCENERY_LAST_PART:
		charging_scenery_last_part(object);
		return;
	case CHARGING_SCENERY_PART_WAIT:
		charging_scenery_part_wait();
		return;
	}
	unreachable();
}

/* Runs a piece flying off the platform scenery when it crashes. */
void scenery_debris_update(struct object *object, uint8_t state)
{
	switch (state)
	{
	case SCENERY_DEBRIS_START:
		scenery_debris_start(object);
		break;
	case SCENERY_DEBRIS_BOUNCE:
		scenery_debris_bounce(object);
		break;
	case SCENERY_DEBRIS_LAND:
		scenery_debris_land(object);
		break;
	case SCENERY_DEBRIS_IDLE:
		scenery_debris_idle();
		break;
	}
	remove_off_screen(object, false);
}

/* Runs the scenery of stage 1 that sets its shape in the floor as it scrolls in; each of its parts has
   its own steps. */
void platform_scenery_update(struct object *object, uint8_t state)
{
	switch (state)
	{
	case PLATFORM_SCENERY_START:
		platform_scenery_start(object);
		break;
	case PLATFORM_SCENERY_IDLE:
		platform_scenery_idle();
		break;
	case PLATFORM_SCENERY_REACT:
		platform_scenery_react_steps(object);
		break;
	case PLATFORM_SCENERY_CLEAR_FLOOR:
		platform_scenery_clear_floor(object);
		break;
	case PLATFORM_SCENERY_LAUNCH:
		platform_scenery_launch(object);
		break;
	case PLATFORM_SCENERY_CRASH:
		platform_scenery_crash(object);
		break;
	case PLATFORM_SCENERY_CRASH_WAIT:
		platform_scenery_crash_wait(object);
		break;
	case PLATFORM_SCENERY_VANISH:
		platform_scenery_vanish(object);
		break;
	}
	switch (object->platform_scenery.part)
	{
	case PLATFORM_SCENERY_SECOND_PART:
		platform_scenery_second_part(object);
		return;
	case PLATFORM_SCENERY_THIRD_PART:
		platform_scenery_third_part(object);
		return;
	case PLATFORM_SCENERY_FOURTH_PART:
		platform_scenery_fourth_part(object);
		return;
	case PLATFORM_SCENERY_LAST_PART:
		platform_scenery_last_part(object);
		return;
	case PLATFORM_SCENERY_PART_WAIT:
		platform_scenery_part_wait();
		return;
	case PLATFORM_SCENERY_FIRST_PART:
		platform_scenery_first_part(object);
		return;
	}
	unreachable();
}

/* Runs the scenery that rises out of the stage once the camera reaches it. */
void rising_scenery_update(struct object *object, uint8_t state)
{
	switch (state)
	{
	case RISING_SCENERY_START:
		rising_scenery_start(object);
		break;
	case RISING_SCENERY_WAIT_CAMERA:
		rising_scenery_wait_camera(object);
		break;
	case RISING_SCENERY_RISE:
		rising_scenery_rise(object);
		break;
	}
	remove_off_screen(object, false);
}

/* Writes the first part of its shape into the floor map. */
void platform_scenery_first_part(struct object *object)
{
	platform_scenery_write_cells(object, platform_scenery_shape_1);
	object->platform_scenery.part++;
}

/* Writes the second part once the scroll brings it left of x 432. */
void platform_scenery_second_part(struct object *object)
{
	if (object->x >= 432)
		return;
	platform_scenery_write_cells(object, platform_scenery_shape_2);
	object->platform_scenery.part++;
}

/* Writes the third part once left of x 400. */
void platform_scenery_third_part(struct object *object)
{
	if (object->x >= 400)
		return;
	platform_scenery_write_cells(object, platform_scenery_shape_3);
	object->platform_scenery.part++;
}

/* Writes the fourth part once left of x 368. */
void platform_scenery_fourth_part(struct object *object)
{
	if (object->x >= 368)
		return;
	platform_scenery_write_cells(object, platform_scenery_shape_4);
	object->platform_scenery.part++;
}

/* Writes the last part once left of x 336, and settles. */
void platform_scenery_last_part(struct object *object)
{
	if (object->x < 336)
	{
		platform_scenery_write_cells(object, platform_scenery_shape_5);
		object->platform_scenery.part++;
		object->state = PLATFORM_SCENERY_REACT;
	}
	platform_scenery_part_wait();
}

/* Does nothing until the scroll brings the next part in. */
void platform_scenery_part_wait(void)
{
}

/* Writes 4 columns of 3 floor cells from the given shape into the floor map at the object's column. */
void platform_scenery_write_cells(struct object *object, const uint8_t *cells)
{
	uint8_t floor_column = object->platform_scenery.floor_start + object->platform_scenery.part * 4 - 3;
	uint8_t row = object->platform_scenery.floor_row;
	for (uint8_t floor_columns_left = 4; floor_columns_left != 0; floor_columns_left--)
	{
		FLOOR_CELL_AT(floor_column, row - 1) = *cells;
		FLOOR_CELL_AT(floor_column, row) = cells[4];
		FLOOR_CELL_AT(floor_column, row + 1) = cells[8];
		floor_column++;
		cells++;
	}
}

/* Sets up the platform scenery at the screen's right edge, taking the floor map's row and column there. */
void platform_scenery_start(struct object *object)
{
	start_object_from_setup(object, platform_scenery_setup);
	object->shadow_player = OF_NO_PLAYER;
	object->platform_scenery.held_up = 0x40;
	object->x = 447;
	object->y -= 2;
	uint8_t row = floor_cell_under(object);
	object->platform_scenery.floor_cell = FLOOR_CELL_AT(game.floor_cell_column, row);
	object->platform_scenery.floor_row = row;
	uint8_t scenery_floor_column = cell_column(game.floor_cell_column - 2);
	object->platform_scenery.floor_start = scenery_floor_column;
	object->platform_scenery.part = PLATFORM_SCENERY_FIRST_PART;
	object->state++;
}

/* Gives its 20 columns of floor back to the cell it stood on (or, not held, crashes down). */
void platform_scenery_clear_floor(struct object *object)
{
	if (!object->platform_scenery.held_up)
	{
		object->state = PLATFORM_SCENERY_CRASH;
		platform_scenery_crash(object);
		return;
	}
	object->state--;
	object->action = 0;
	object->attack = HIT_NONE;
	uint8_t floor_column = object->platform_scenery.floor_start - 7;
	uint8_t row = object->platform_scenery.floor_row;
	uint8_t stood_cell = object->platform_scenery.floor_cell;
	for (uint8_t floor_columns_left = 20; floor_columns_left != 0; floor_columns_left--)
	{
		FLOOR_CELL_AT(floor_column, row - 1) = stood_cell;
		FLOOR_CELL_AT(floor_column, row) = stood_cell;
		FLOOR_CELL_AT(floor_column, row + 1) = stood_cell;
		floor_column++;
	}
	platform_scenery_react_steps(object);
}

/* Leaves the platform idle, settles it or raises it, by its action. */
void platform_scenery_react_steps(struct object *object)
{
	switch (object->action)
	{
	case PLATFORM_SCENERY_REACT_IDLE:
		platform_scenery_idle();
		return;
	case PLATFORM_SCENERY_SETTLE:
		platform_scenery_settle(object);
		return;
	case PLATFORM_SCENERY_PRESS:
		platform_scenery_press(object);
		return;
	}
}

/* Puts the platform back on its floor and redraws its frame. */
void platform_scenery_settle(struct object *object)
{
	object->z = object->floor_z;
	object->animation_flags = ANIMATION_DRAW_NOW;
	object->action--;
	platform_scenery_idle();
}

/* Does nothing. */
void platform_scenery_idle(void)
{
}

/* Raises the platform by twice the players present and redraws its frame. */
void platform_scenery_press(struct object *object)
{
	object->z += game.stage_player_count * 2;
	object->animation_flags = ANIMATION_DRAW_NOW;
	object->action--;
}

/* Sends the platform flying with its hit box. */
void platform_scenery_launch(struct object *object)
{
	object->platform_scenery.held_up = 0;
	object->x_speed = PIXELS(4);
	object->z_speed = PIXELS(4);
	object->flags = OBJECT_SHOWN;
	take_hit_box(object, platform_scenery_launch_box);
	if (game_rules.hidden_items)
		spawn_child_object(object, platform_scenery_launch_child_object);
	object->state++;
}

/* Falls, hurting the enemies it touches, and lands with a crash that throws off two pieces. */
void platform_scenery_crash(struct object *object)
{
	if (apply_gravity(object))
	{
		queue_sound(SOUND_BREAKS_IN_PIECES);
		object->animation = ANIMATION_RESTART | 1;
		object->timer = 4;
		spawn_list_2_child(object, platform_scenery_crash_debris_1);
		spawn_list_2_child(object, platform_scenery_crash_debris_2);
		object->state++;
	}
	check_hits_with_enemies(object);
}

/* Waits 4 frames after the crash, then stops. */
void platform_scenery_crash_wait(struct object *object)
{
	if (--object->timer == 0)
	{
		object->flags = OBJECT_SHOWN | OBJECT_INVULNERABLE;
		object->x_speed = 0;
		object->timer = 16;
		object->state++;
	}
	check_hits_with_enemies(object);
}

/* Blinks for 16 frames and goes away. */
void platform_scenery_vanish(struct object *object)
{
	object->flags ^= OBJECT_SHOWN | OBJECT_INVULNERABLE;
	if (--object->timer == 0)
		object->flags = OBJECT_FREE;
}

/* Sends a piece of the crashed platform flying. */
void scenery_debris_start(struct object *object)
{
	start_object_from_setup(object, scenery_debris_setup);
	object->flags = OBJECT_SHOWN | OBJECT_IN_AIR;
	object->x_speed = -PIXELS(2);
	object->z_speed = PIXELS(4);
	object->state++;
}

/* Bounces the piece once on landing. */
void scenery_debris_bounce(struct object *object)
{
	if (apply_gravity(object))
	{
		object->z_speed = PIXELS(2);
		object->state++;
	}
}

/* Lands the piece for good. */
void scenery_debris_land(struct object *object)
{
	if (apply_gravity(object))
		object->state++;
	scenery_debris_idle();
}

/* Does nothing once the piece lies. */
void scenery_debris_idle(void)
{
}

/* Writes its three floor parts back to plain floor as it leaves. */
void charging_scenery_clear_floor(struct object *object)
{
	object->charging_scenery.part = CHARGING_SCENERY_FIRST_PART;
	platform_scenery_write_cells(object, plain_floor_shape);
	object->charging_scenery.part++;
	platform_scenery_write_cells(object, plain_floor_shape);
	object->charging_scenery.part++;
	platform_scenery_write_cells(object, plain_floor_shape);
	object->charging_scenery.part++;
}

/* Writes the first part of its shape into the floor map. */
void charging_scenery_first_part(struct object *object)
{
	platform_scenery_write_cells(object, charging_scenery_shape_1);
	object->charging_scenery.part++;
}

/* Writes the second part once the scroll brings it left of x 384. */
void charging_scenery_second_part(struct object *object)
{
	if (object->x >= 384)
		return;
	platform_scenery_write_cells(object, charging_scenery_shape_2);
	object->charging_scenery.part++;
}

/* Writes the last part once left of x 416. */
void charging_scenery_last_part(struct object *object)
{
	if (object->x < 416)
	{
		platform_scenery_write_cells(object, charging_scenery_shape_3);
		object->charging_scenery.part++;
	}
	charging_scenery_part_wait();
}

/* Does nothing until the scroll brings the next part in. */
void charging_scenery_part_wait(void)
{
}

/* Sets up the charging scenery behind the players, taking the floor map's row and column under it. */
void charging_scenery_start(struct object *object)
{
	start_object_from_setup(object, charging_scenery_setup);
	object->flags = OBJECT_SHOWN;
	object->shadow_player = OF_NO_PLAYER;
	object->y -= 2;
	object->attributes = (object->attributes & ~OBJECT_PRIORITY) | OBJECT_PRIORITY_1;
	uint8_t row = floor_cell_under(object);
	object->charging_scenery.floor_row = row;
	uint8_t scenery_floor_column = cell_column(game.floor_cell_column - 2);
	object->charging_scenery.floor_start = scenery_floor_column;
	object->charging_scenery.part = CHARGING_SCENERY_FIRST_PART;
	object->state++;
}

/* Waits until its three floor parts are written. */
void charging_scenery_wait_shape(struct object *object)
{
	if (object->charging_scenery.part == CHARGING_SCENERY_PART_WAIT)
		object->state++;
}

/* Returns one of the four player objects, picked by the frame count's low bits, if it is in play;
   otherwise the second one, in play or not. */
struct object *pick_random_player(void)
{
	uint8_t slot = game.frame_count;
	struct object *player = NULL;

	for (uint8_t tries = 0; tries < 4; tries++)
	{
		player = &game.objects[(slot & 3) * 2];
		slot = player->flags;
		if (slot != 0)
			break;
		slot++;
	}
	return player;
}

/* Once on screen with a player at the right angle, charges down and left, letting out one or two goons
   with hats. */
void charging_scenery_wait_target(struct object *object)
{
	if (object->x >= 296)
		return;
	enemy_look_at_target(object, pick_random_player());
	if (object->target_direction != (TURN * 5) / 8)
		return;
	object->flags = OBJECT_SHOWN | OBJECT_HITTABLE;
	object->x_speed = -PIXELS(2);
	object->y_speed = -PIXELS(4);
	object->state++;
	charging_scenery_clear_floor(object);
	spawn_child_object(object, charging_scenery_goon_left);
	if (game.player_count <= 2)
		return;
	spawn_child_object(object, charging_scenery_goon_right);
}

/* Charges, hurting the players and the enemies in turn, until it leaves at the bottom. */
void charging_scenery_charge(struct object *object)
{
	if (object->y >= 0 && object->y < 64)
	{
		object->flags = OBJECT_FREE;
		return;
	}
	object->flags ^= OBJECT_HITTABLE;
	if (object->flags & OBJECT_HITTABLE)
	{
		object->attack = HIT_HEAVY_BLOW;
		return;
	}
	object->attack = HIT_KNOCK_BACK;
	check_hits_with_enemies(object);
}

/* Sets up the solid scenery raised off the floor and blocks the floor cells under it. */
void solid_scenery_start(struct object *object)
{
	start_object_from_setup(object, solid_scenery_setup);
	object->flags = OBJECT_SHOWN;
	object->attributes = (object->attributes & ~OBJECT_PRIORITY) | OBJECT_PRIORITY_1;
	object->z += 76;
	scenery_block_floor(object);
	object->state++;
	solid_scenery_idle();
}

/* Does nothing. */
void solid_scenery_idle(void)
{
}

/* Sets the rising scenery up, with a different look and place for the second one, and the camera x it
   waits for. */
void rising_scenery_start(struct object *object)
{
	start_object_from_setup(object, rising_scenery_setup);
	object->flags = OBJECT_SHOWN;
	object->attributes = (object->attributes & ~OBJECT_PRIORITY) | OBJECT_PRIORITY_2;
	if (object->parameter != 0)
	{
		game.rising_scenery_cue = 0;
		object->kind = KIND_MOES_AND_GORGE_SCENERY;
		object->animation = 7;
		object->x += 8;
		object->y -= 2;
	}
	object->rising_scenery.trigger_x = rising_scenery_camera_xs[object->parameter];
	object->state++;
}

/* Waits for the camera, then starts rising, with a sound for the first. */
void rising_scenery_wait_camera(struct object *object)
{
	if (game.camera_x < object->rising_scenery.trigger_x)
		return;
	if (object->parameter == 0)
		queue_sound(SOUND_STREET_SCENERY);
	object->z_speed = PIXELS(2);
	object->timer = 64;
	object->state++;
}

/* Rises out of the stage for 64 frames holding the scroll, then goes away. */
void rising_scenery_rise(struct object *object)
{
	game.camera_x_held--;
	if (--object->timer == 0)
		object->flags = OBJECT_FREE;
	uint8_t timer_left = object->timer;
	if (timer_left == 32)
		game.rising_scenery_cue = timer_left;
}

/* Runs stage 1's scenery that moves across the screen and comes round again. */
void looping_scenery_update(struct object *object, uint8_t state)
{
	switch (state)
	{
	case LOOPING_SCENERY_START:
		looping_scenery_start(object);
		return;
	case LOOPING_SCENERY_WRAP:
		looping_scenery_wrap(object);
		return;
	}
	unreachable();
}

/* Runs the forest's looping scenery, which wraps round until the camera passes 1,712 pixels and then
   leaves. */
void looping_scenery_leaving_update(struct object *object, uint8_t state)
{
	switch (state)
	{
	case LOOPING_SCENERY_START:
		looping_scenery_start(object);
		return;
	case LOOPING_SCENERY_WRAP_UNTIL_CAMERA:
		looping_scenery_wrap_until_camera(object);
		return;
	case LOOPING_SCENERY_LEAVE:
		looping_scenery_leave(object);
		return;
	}
	unreachable();
}

/* Sets the scenery up at x 416 with the speed, animation and attributes its parameter picks. */
void looping_scenery_start(struct object *object)
{
	start_object_from_setup(object, looping_scenery_setup);
	object->flags = OBJECT_SHOWN;
	object->x = 416;
	const struct looping_scenery_move *looping_scenery_move = &looping_scenery_moves[object->parameter];
	object->x_speed = looping_scenery_move->x_speed;
	object->animation = looping_scenery_move->animation | ANIMATION_RESTART;
	object->attributes = looping_scenery_move->attributes;
	object->state++;
}

/* Keeps the scenery's x within 0 to 511 so it comes round again. */
void looping_scenery_wrap(struct object *object)
{
	object->x &= 0x1FF;
}

/* Keeps the scenery coming round until the camera passes 1,712. */
void looping_scenery_wrap_until_camera(struct object *object)
{
	object->x &= 0x1FF;
	if (game.camera_x >= 1712)
		object->state++;
}

/* Lets the scenery move off, gone past x 448. */
void looping_scenery_leave(struct object *object)
{
	object->x &= 0x1FF;
	if (!X_BETWEEN(object->x, PAST_LEFT(64), PAST_RIGHT(64)))
		object->flags = OBJECT_FREE;
}
