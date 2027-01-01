/**
 *    Name:        stages/scroll.c
 *    Description: the camera, the stages' scrolling and the screen shake
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    01-01-2027
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (Konami, 1991), decompiled into C by tools/decompile.py with the names of
 *    symbols.txt.
 */
#include "game.h"

/* Each frame of a step: clears the camera's move, runs the screen shake and the step's scrolling (the
   camera for stages 1-4 and 8, the special scrolls of the cemetery and stages 5-7, story 1's). */
void stage_scroll(void)
{
	game.camera_x_speed = 0;
	game.camera_y_speed = 0;
	screen_shake();
	switch (game.game_step)
	{
	case STEP_PORTRAITS:
	case STEP_BONUS_1:
	case STEP_STORY_2:
	case STEP_STORY_3:
	case STEP_BONUS_2:
	case STEP_STORY_4:
	case STEP_ENDING:
		stage_scroll_none();
		return;
	case STEP_STORY_1:
		story_1_scroll();
		return;
	case STEP_STAGE_1:
	case STEP_STAGE_2:
	case STEP_STAGE_3_FOREST:
	case STEP_STAGE_4:
	case STEP_STAGE_8:
		camera_update();
		return;
	case STEP_STAGE_3_CEMETERY:
		cemetery_scroll_update();
		return;
	case STEP_STAGE_5:
		stage_5_scroll();
		return;
	case STEP_STAGE_6:
		dreamland_scroll();
		return;
	case STEP_STAGE_7:
		stage_7_scroll();
		return;
	}
	unreachable();
}

/* Stage 3's cemetery: runs its scroll's step (stage_scroll_step). */
void cemetery_scroll_update(void)
{
	switch (game.stage_scroll_step)
	{
	case CEMETERY_SCROLL_START:
		cemetery_scroll_start();
		return;
	case CEMETERY_SCROLL_SPEED_UP:
		cemetery_scroll_speed_up();
		return;
	case CEMETERY_SCROLL_CRUISE:
		cemetery_scroll_cruise();
		return;
	case CEMETERY_SCROLL_SLOW_DOWN:
		cemetery_scroll_slow_down();
		return;
	case CEMETERY_PUT_IN_BOSS:
		cemetery_put_in_boss();
		return;
	case CEMETERY_FOLLOW_CAMERA:
		cemetery_follow_camera();
		return;
	}
	unreachable();
}

/* The cemetery's first step: makes layer B the camera's main layer, plays a sound and the next part's
   music, and goes on. */
void cemetery_scroll_start(void)
{
	game.layer_a_edges_on = 1;
	game.layer_rows_on = 1;
	game.camera_main_layer = 1;
	queue_sound(SOUND_HEAVY_MOVEMENT);
	game.stage_part++;
	play_stage_music();
	game.stage_scroll_step++;
}

/* The cemetery's second step: the picture rises, its speed growing every other frame up to 144 256ths of
   a pixel a frame. */
void cemetery_scroll_speed_up(void)
{
	if (!(game.frame_count & 1))
	{
		int16_t speed = game.cemetery_scroll_speed + 1;

		if (speed >= PIXELS(9) / 16)
		{
			game.cemetery_scroll_speed = PIXELS(9) / 16;
			game.stage_scroll_step++;
		}
		else
			game.cemetery_scroll_speed = speed;
	}
	cemetery_scroll_up();
}

/* The cemetery's third step: the picture rises until near the end of its way, where it starts slowing
   down. */
void cemetery_scroll_cruise(void)
{
	cemetery_scroll_up();
	int16_t cemetery_y = game.cemetery_scroll;
	if (cemetery_y > 1248)
		game.stage_scroll_step++;
}

/* The cemetery's fourth step: slows down; at the end of its way stops, lays 6 rows of 9 cells of floor
   in the floor map and plays a sound. */
void cemetery_scroll_slow_down(void)
{
	game.cemetery_scroll_speed--;
	cemetery_scroll_up();
	int16_t cemetery_y = game.cemetery_scroll;
	if (cemetery_y < 1280)
		return;
	game.cemetery_scroll_speed = 0;
	game.layer_a_scroll_y = 1280;
	game.cemetery_scroll = 1280;
	uint8_t row = 17;
	for (uint8_t cemetery_floor_rows_left = 6; cemetery_floor_rows_left != 0; cemetery_floor_rows_left--)
	{
		uint8_t column = 32;

		for (uint8_t cemetery_floor_cells_left = 9; cemetery_floor_cells_left != 0; cemetery_floor_cells_left--)
		{
			FLOOR_CELL_AT(column, row) = 0x10;
			column++;
		}
		row++;
	}
	queue_sound(SOUND_SCROLL_SLOWS_DOWN);
	game.stage_scroll_step++;
}

/* The cemetery's fifth step: once 2 enemies or fewer are left, puts in stage 3's boss and its door. */
void cemetery_put_in_boss(void)
{
	if (game.enemies_present > 2)
		return;
	struct object *new_object;
	take_free_object(&new_object, 0);
	new_object->type = 62;
	struct object *object;
	take_free_object(&object, 1);
	object->type = -19;
	game.stage_scroll_step++;
}

/* The cemetery's last step: the camera follows the stage's path, with both layers and layer A's second y
   at their fixed offsets. */
void cemetery_follow_camera(void)
{
	camera_update();
	game.layer_a_offset_x = 304;
	game.layer_b_offset_x = 304;
	game.layer_a_offset_y2 = -256;
}

/* Raises the cemetery's picture by its speed: layer A's y scroll, with layer A's y offset by
   stage_3_part_2_layer_offsets; the players can not push the camera meanwhile. */
void cemetery_scroll_up(void)
{
	const struct layer_offset_step *offset_record = &stage_3_part_2_layer_offsets[game.cemetery_layer_offset_step];
	int16_t offset_y = offset_record->offset_y;
	int16_t scroll_y = game.layer_a_scroll_y;

	if (offset_record->until <= scroll_y)
	{
		game.cemetery_layer_offset_step++;
		offset_y = offset_record[1].until;
	}
	game.layer_a_offset_y = offset_y;
	uint32_t moved_cemetery_y = PIXELS(game.cemetery_scroll) + game.cemetery_scroll_fraction + game.cemetery_scroll_speed;
	game.layer_a_scroll_y = moved_cemetery_y >> 8;
	game.layer_a_scroll_y_fraction = moved_cemetery_y;
	game.cemetery_scroll = moved_cemetery_y >> 8;
	game.cemetery_scroll_fraction = moved_cemetery_y;
	game.players_push_x = 0;
	game.players_push_y = 0;
}

/* Stage 5: the camera follows the stage's record and, by stage_scroll_step, the stage moves on to its
   next part at each of 8 places. */
void stage_5_scroll(void)
{
	camera_update();
	const uint16_t *part = &stage_5_scroll_parts[game.stage_scroll_step * 2];
	switch (game.stage_scroll_step)
	{
	case STAGE_5_NEXT_PART:
	case STAGE_5_NEXT_PART_2:
	case STAGE_5_NEXT_PART_3:
	case STAGE_5_NEXT_PART_4:
	case STAGE_5_NEXT_PART_5:
	case STAGE_5_NEXT_PART_6:
	case STAGE_5_NEXT_PART_7:
	case STAGE_5_NEXT_PART_8:
		stage_5_next_part(part);
		return;
	case STAGE_5_SCROLL_END:
		stage_5_scroll_end();
		return;
	}
	unreachable();
}

/* When the camera's x reaches the part's place, moves to the stage's next part and plays its sound. */
void stage_5_next_part(const uint16_t *part)
{
	int16_t camera_x = game.camera_x;
	int16_t part_x = *part;

	if (part_x <= camera_x)
	{
		game.stage_scroll_step++;
		game.stage_part++;
		queue_sound(part[1]);
	}
}

/* Stage 5 past its last part: nothing more. */
void stage_5_scroll_end(void)
{
}

/* Stage 7's first scroll step: when the camera's x reaches 1,552 pixels, moves to the stage's next part
   and its music. */
void stage_7_next_part(void)
{
	int16_t camera_x = game.camera_x;

	if (camera_x >= 1552)
	{
		game.stage_scroll_step++;
		game.stage_part++;
		play_stage_music();
	}
}

/* Stage 7 past its part: nothing more. */
void stage_7_scroll_end(void)
{
}

/* Steps without scrolling (the bonus stages, the stories but the first, the ending). */
void stage_scroll_none(void)
{
}

/* Story 1: adds the camera's move to layer A's x and y scroll. */
void story_1_scroll(void)
{
	uint32_t moved_layer_a_x = PIXELS(game.layer_a_scroll_x) + game.layer_a_scroll_x_fraction + game.camera_x_speed;

	game.layer_a_scroll_x = moved_layer_a_x >> 8;
	game.layer_a_scroll_x_fraction = moved_layer_a_x;
	uint32_t moved_layer_a_y = PIXELS(game.layer_a_scroll_y) + game.layer_a_scroll_y_fraction + game.camera_y_speed;
	game.layer_a_scroll_y = moved_layer_a_y >> 8;
	game.layer_a_scroll_y_fraction = moved_layer_a_y;
}

/* Runs the screen shake while one is on (screen_shake_on). */
void screen_shake(void)
{
	switch (game.screen_shake_on)
	{
	case SCREEN_SHAKE_NONE:
		screen_shake_none();
		return;
	case SCREEN_SHAKE_BY_KIND:
		screen_shake_by_kind();
		return;
	}
	unreachable();
}

/* No screen shake. */
void screen_shake_none(void)
{
}

/* Runs the screen shake of its kind (screen_shake_kind). */
void screen_shake_by_kind(void)
{
	switch (game.screen_shake_kind)
	{
	case 0:
	case 1:
	case 2:
		break;
	}
	screen_shake_advance();
}

/* Every frame after the shake's first, moves both layers by the shake's next step (screen_shake_steps)
   and the sprites the other way, until the kind's length (screen_shake_lengths), then ends the shake. */
void screen_shake_advance(void)
{
	if (game.screen_shake_frame != 1)
	{
		game.screen_shake_frame++;
		return;
	}
	game.screen_shake_frame = 0;
	const struct shake_step *shake = &screen_shake_steps[game.screen_shake_step & 7];
	int16_t pixels = PIXELS(shake->pixels) + shake->fraction;
	uint32_t moved_layer_a_x = PIXELS(game.layer_a_scroll_x) + game.layer_a_scroll_x_fraction + pixels;
	game.layer_a_scroll_x = moved_layer_a_x >> 8;
	game.layer_a_scroll_x_fraction = moved_layer_a_x;
	uint32_t moved_layer_b_x = PIXELS(game.layer_b_scroll_x) + game.layer_b_scroll_x_fraction + pixels;
	game.layer_b_scroll_x = moved_layer_b_x >> 8;
	game.layer_b_scroll_x_fraction = moved_layer_b_x;
	int8_t back_pixels = -shake->pixels;
	game.sprite_scroll_x += back_pixels;
	place_sprites_x(game.sprite_scroll_x);
	if (++game.screen_shake_step != screen_shake_lengths[game.screen_shake_kind])
	{
		game.screen_shake_frame++;
		return;
	}
	game.screen_shake_step = 0;
	game.screen_shake_on = SCREEN_SHAKE_NONE;
	game.screen_shake_kind = 0;
}

/* Moves the camera and layers by the players' push (unless held) within the current camera entry's
   limits, takes the entry's layer and scroll flags, advances the entry when due and caps fast x speed at
   3 pixels a frame. */
void camera_update(void)
{
	if (game.camera_x_held)
		game.players_push_x = 0;
	if (game.camera_y_held)
		game.players_push_y = 0;
	uint8_t camera_entry_advance = 0;
	const struct camera_check *checks = game.stage_record_entry->checks;
	game.camera_x_speed += game.players_push_x;
	game.camera_y_speed -= game.players_push_y;
	camera_check_x(checks);
	camera_check_y(game.stage_record_entry->checks + 2);
	uint32_t moved_camera_x = PIXELS(game.camera_x) + game.camera_x_fraction + game.camera_x_speed;
	game.camera_x = moved_camera_x >> 8;
	game.camera_x_fraction = moved_camera_x;
	uint32_t moved_camera_y = PIXELS(game.camera_y) + game.camera_y_fraction + game.camera_y_speed;
	game.camera_y = moved_camera_y >> 8;
	game.camera_y_fraction = moved_camera_y;
	const struct camera_scroll *scroll = game.stage_record_entry->scroll;
	camera_scroll_layers(scroll);
	game.layer_a_edges_on = scroll->layer_a_edges;
	game.layer_b_edges_on = scroll->layer_b_edges;
	game.layer_columns_on = scroll->columns;
	game.layer_rows_on = scroll->rows;
	game.stage_scrolls_on = scroll->scrolls;
	if (camera_entry_advance != 0)
		game.stage_record_entry = game.stage_record_entry + 1;
	if (!game.draw_all_layer_edges && game.layer_columns_on)
	{
		if (game.camera_x_speed >= PIXELS(3))
			game.camera_x_speed = PIXELS(3);
	}
	game.players_push_x = 0;
	game.players_push_y = 0;
}

/* Runs the entry's x check for the way the camera moves (its first record for right, its second for
   left). */
void camera_check_x(const struct camera_check *entry_data)
{
	if (game.camera_x_speed < 0)
	{
		entry_data++;
		switch (entry_data->kind)
		{
		case CAMERA_STOP_AT_X_LEFT:
			camera_stop_at_x_left(entry_data);
			break;
		case CAMERA_DROP_PUSH_X:
			camera_drop_push_x();
			break;
		case CAMERA_X_FREE_LEFT:
			camera_x_free_left();
			break;
		case CAMERA_X_FOLLOWS_Y_DOWN:
			camera_x_follows_y_down(entry_data);
			break;
		case CAMERA_X_FOLLOWS_Y_UP:
			camera_x_follows_y_up(entry_data);
			break;
		}
		return;
	}
	switch (entry_data->kind)
	{
	case CAMERA_STOP_AT_X:
		camera_stop_at_x(entry_data);
		break;
	case CAMERA_DROP_PUSH_X:
		camera_drop_push_x();
		break;
	case CAMERA_NEXT_ENTRY_AT_X:
		camera_next_entry_at_x();
		break;
	case CAMERA_X_FOLLOWS_Y_DOWN:
		camera_x_follows_y_down(entry_data);
		break;
	case CAMERA_X_FOLLOWS_Y_UP:
		camera_x_follows_y_up(entry_data);
		break;
	}
}

/* Moving right: the move is cut so that the camera stops at the check's x. */
void camera_stop_at_x(const struct camera_check *check)
{
	int16_t next_x = (game.camera_x_speed + (PIXELS(game.camera_x) + game.camera_x_fraction)) >> 8;

	if (check->place <= next_x)
		game.camera_x_speed = PIXELS(check->place - game.camera_x) - game.camera_x_fraction;
}

/* Moving right: moves to the record's next entry once the camera passes the entry's x. */
void camera_next_entry_at_x(void)
{
	uint32_t moved_camera_x = game.camera_x_speed + (PIXELS(game.camera_x) + game.camera_x_fraction);
	uint16_t next_x = moved_camera_x >> 8;
	if (game.stage_record_entry->x <= next_x)
		camera_next_entry();
}

/* The x move follows the y move going down, scaled by the check's ratio (the players' x push dropped). */
void camera_x_follows_y_down(const struct camera_check *check)
{
	camera_drop_push_x();
	if (game.camera_y_speed < 0)
	{
		camera_drop_push_y();
		return;
	}
	game.camera_scaled_move = game.camera_y_speed;
	game.camera_x_speed = camera_scale_move(check->ratio);
}

/* The x move follows the y move going up, scaled by the check's ratio (the players' x push dropped). */
void camera_x_follows_y_up(const struct camera_check *check)
{
	camera_drop_push_x();
	if (game.camera_y_speed >= 0)
	{
		camera_drop_push_y();
		return;
	}
	game.camera_scaled_move = -game.camera_y_speed;
	game.camera_x_speed = camera_scale_move(check->ratio);
}

/* Moving left: no check. */
void camera_x_free_left(void)
{
}

/* Moving left: the move is cut so that the camera stops at the check's x. */
void camera_stop_at_x_left(const struct camera_check *check)
{
	int16_t next_x = (game.camera_x_speed + (PIXELS(game.camera_x) + game.camera_x_fraction)) >> 8;

	if (next_x <= check->place)
		game.camera_x_speed = PIXELS(check->place - game.camera_x) - game.camera_x_fraction;
}

/* Takes the players' x push back out of the x move: the camera does not move in x. */
void camera_drop_push_x(void)
{
	game.camera_x_speed -= game.players_push_x;
}

/* Runs the entry's y check for the way the camera moves (its first record for down, its second for up). */
void camera_check_y(const struct camera_check *entry_data)
{
	if (game.camera_y_speed < 0)
	{
		entry_data++;
		switch (entry_data->kind)
		{
		case CAMERA_Y_FREE_UP:
			camera_y_free_up();
			break;
		case CAMERA_STOP_AT_Y_UP:
			camera_stop_at_y_up(entry_data);
			break;
		case CAMERA_DROP_PUSH_Y:
			camera_drop_push_y();
			break;
		case CAMERA_Y_FREE:
			camera_y_free();
			break;
		}
		return;
	}
	switch (entry_data->kind)
	{
	case CAMERA_Y_FREE_DOWN:
		camera_y_free_down();
		break;
	case CAMERA_STOP_AT_Y:
		camera_stop_at_y(entry_data);
		break;
	case CAMERA_DROP_PUSH_Y:
		camera_drop_push_y();
		break;
	case CAMERA_Y_FREE:
		camera_y_free();
		break;
	}
}

/* Moving down: no check. */
void camera_y_free_down(void)
{
}

/* Moving up: no check. */
void camera_y_free_up(void)
{
}

/* Moving down: the move is cut so that the camera stops at the check's y. */
void camera_stop_at_y(const struct camera_check *check)
{
	int16_t next_y = (game.camera_y_speed + (PIXELS(game.camera_y) + game.camera_y_fraction)) >> 8;

	if (check->place <= next_y)
		game.camera_y_speed = PIXELS(check->place - game.camera_y) - game.camera_y_fraction;
}

/* No y check. */
void camera_y_free(void)
{
}

/* Moving up: the move is cut so that the camera stops at the check's y. */
void camera_stop_at_y_up(const struct camera_check *check)
{
	int16_t next_y = (game.camera_y_speed + (PIXELS(game.camera_y) + game.camera_y_fraction)) >> 8;

	if (next_y <= check->place)
		game.camera_y_speed = PIXELS(check->place - game.camera_y) - game.camera_y_fraction;
}

/* Takes the players' y push back out of the y move: the camera does not move in y. */
void camera_drop_push_y(void)
{
	game.camera_y_speed += game.players_push_y;
}

/* Moves the camera's main layer by the camera's move and the other layer by the entry's x and y ratios,
   and sets the layers' offsets to the side the new tiles come in from. */
void camera_scroll_layers(const struct camera_scroll *entry_data)
{
	game.camera_main_layer = entry_data->main_layer;
	game.layer_move_x = game.camera_x_speed;
	game.layer_move_y = game.camera_y_speed;
	layer_scroll_move(game.camera_main_layer);
	game.camera_scaled_move = game.camera_x_speed;
	uint8_t ratio = entry_data->ratio;
	game.layer_move_x = camera_scale_move(ratio);
	game.camera_scaled_move = game.camera_y_speed;
	game.layer_move_y = camera_scale_move(ratio);
	layer_scroll_move((game.camera_main_layer + 1) & 1);
	game.layer_a_offset_x = 0;
	game.layer_b_offset_x = 0;
	if (game.camera_x_speed >= 0)
	{
		game.layer_a_offset_x = 352;
		game.layer_b_offset_x = 352;
	}
	game.layer_a_offset_y = 0;
	game.layer_b_offset_y = 0;
	if (game.camera_y_speed >= 0)
	{
		game.layer_a_offset_y = 224;
		game.layer_b_offset_y = 224;
	}
}

/* Adds the layer's x and y move to its two scroll positions (0 A, 1 B). */
void layer_scroll_move(uint8_t layer)
{
	uint16_t *scroll_x = layer == 0 ? &game.layer_a_scroll_x : &game.layer_b_scroll_x;
	uint8_t *x_fraction = layer == 0 ? &game.layer_a_scroll_x_fraction : &game.layer_b_scroll_x_fraction;
	uint32_t moved_x = game.layer_move_x + (PIXELS(*scroll_x) + *x_fraction);

	*scroll_x = moved_x >> 8;
	*x_fraction = moved_x;
	uint16_t *scroll_y = layer == 0 ? &game.layer_a_scroll_y : &game.layer_b_scroll_y;
	uint8_t *y_fraction = layer == 0 ? &game.layer_a_scroll_y_fraction : &game.layer_b_scroll_y_fraction;
	uint32_t moved_y = game.layer_move_y + (PIXELS(*scroll_y) + *y_fraction);
	*scroll_y = moved_y >> 8;
	*y_fraction = moved_y;
}

/* Moves to the stage record's next entry and runs its start (by its first byte). */
void camera_next_entry(void)
{
	game.stage_record_entry = game.stage_record_entry + 1;
	const struct camera_entry *entry = game.stage_record_entry;
	switch (entry->checks->kind)
	{
	case CAMERA_ENTRY_START_NONE:
	case CAMERA_ENTRY_START_NONE_2:
		camera_entry_start_none();
		return;
	case CAMERA_MOVE_TO_LAST_ENTRY_X:
		camera_move_to_last_entry_x(entry);
		return;
	case CAMERA_ENTRY_START_GOING_UP:
		camera_entry_start_going_up(entry);
		return;
	case CAMERA_ENTRY_START_GOING_DOWN:
		camera_entry_start_going_down(entry);
		return;
	}
	unreachable();
}

/* An entry with nothing to do at its start. */
void camera_entry_start_none(void)
{
}

/* Start of a camera entry going up: drops an upward push on y and sets the x move onto the last entry's
   x. */
void camera_entry_start_going_up(const struct camera_entry *entry)
{
	if (game.camera_y_speed < 0)
		camera_drop_push_y();
	camera_move_to_last_entry_x(entry);
}

/* Start of a camera entry going down: drops a downward push on y and sets the x move onto the last
   entry's x. */
void camera_entry_start_going_down(const struct camera_entry *entry)
{
	if (game.camera_y_speed >= 0)
		camera_drop_push_y();
	camera_move_to_last_entry_x(entry);
}

/* Sets the x move so that the camera goes just past the last entry's x. */
void camera_move_to_last_entry_x(const struct camera_entry *entry)
{
	uint16_t to_last_x = PIXELS((entry - 1)->x) - (PIXELS(game.camera_x) + game.camera_x_fraction);

	game.camera_x_speed = to_last_x + PIXELS(1);
}

/* Scales the camera's scaled move by ratio: -3 a quarter, -2 a half, -1 and 1 as it is, 0 none, 2
   double, 3 four times. */
int16_t camera_scale_move(uint8_t ratio)
{
	switch (ratio)
	{
	case CAMERA_SCALE_NONE:
		return camera_scale_none();
	case 1:
	case 0xFF:
		return camera_scale_same();
	case CAMERA_SCALE_DOUBLE:
		return camera_scale_double();
	case CAMERA_SCALE_QUADRUPLE:
		return camera_scale_quadruple();
	case CAMERA_SCALE_QUARTER:
		return camera_scale_quarter();
	case CAMERA_SCALE_HALF:
		return camera_scale_half();
	}
	unreachable();
}

/* Returns the camera's scaled move divided by 4. */
int16_t camera_scale_quarter(void)
{
	return game.camera_scaled_move >> 2;
}

/* Returns the camera's scaled move divided by 2. */
int16_t camera_scale_half(void)
{
	return game.camera_scaled_move >> 1;
}

/* Returns the camera's scaled move as it is. */
int16_t camera_scale_same(void)
{
	return game.camera_scaled_move;
}

/* No move. */
int16_t camera_scale_none(void)
{
	return 0;
}

/* Returns the camera's scaled move times 2. */
int16_t camera_scale_double(void)
{
	return game.camera_scaled_move * 2;
}

/* Returns the camera's scaled move times 4. */
int16_t camera_scale_quadruple(void)
{
	return game.camera_scaled_move * 4;
}

/* Stage 6, Dreamland: layer A scrolls down a line a frame without end, layer B and the sprites bob a
   pixel every 8 frames, turning every 32 frames, and the camera follows the stage's record. */
void dreamland_scroll(void)
{
	uint32_t moved_layer_a_y = PIXELS(game.layer_a_scroll_y) + game.layer_a_scroll_y_fraction + PIXELS(1);

	game.layer_a_scroll_y = (moved_layer_a_y >> 8) & 0x1FF;
	game.layer_a_scroll_y_fraction = moved_layer_a_y;
	uint8_t scroll_step = game.stage_scroll_step;
	if (scroll_step & 0x20)
	{
		if (!(scroll_step & 7))
			game.layer_b_scroll_y--;
	}
	else if (!(scroll_step & 7))
		game.layer_b_scroll_y++;
	scroll_step = game.stage_scroll_step;
	if (game_settings.flip_screen)
		scroll_step = ~scroll_step;
	if (scroll_step & 0x20)
	{
		if (!(game.stage_scroll_step & 7))
			game.sprite_scroll_y--;
	}
	else if (!(game.stage_scroll_step & 7))
		game.sprite_scroll_y++;
	game.stage_scroll_step++;
	place_sprites_x(game.sprite_scroll_x);
	place_sprites_y(game.sprite_scroll_y);
	camera_update();
}

/* Stage 7's scroll: the camera follows the stage's record and, by stage_scroll_step, the stage moves on
   to its next part or ends its scroll. */
void stage_7_scroll(void)
{
	camera_update();
	switch (game.stage_scroll_step)
	{
	case STAGE_7_NEXT_PART:
		stage_7_next_part();
		return;
	case STAGE_7_SCROLL_END:
		stage_7_scroll_end();
		return;
	}
	unreachable();
}
