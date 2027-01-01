/**
 *    Name:        bosses/burns_robot_parts.c
 *    Description: the robot's objects: the wall it breaks out of, the part it tosses, its debris, shots, bombs and held part, Mr. Burns and Maggie at the end
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    01-01-2027
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (Konami, 1991), decompiled into C by tools/decompile.py with the names of
 *    symbols.txt.
 */
#include "game.h"

/* The robot's shape in stage 8's wall: runs its step. */
void burns_breakout_run(struct object *shape)
{
	switch (shape->state)
	{
	case BURNS_BREAKOUT_START:
		burns_breakout_start(shape);
		return;
	case BURNS_BREAKOUT_WAIT:
		burns_breakout_wait(shape);
		return;
	case BURNS_BREAKOUT_BREAK_WALL:
		burns_breakout_break_wall(shape);
		return;
	case BURNS_BREAKOUT_END:
		burns_breakout_end(shape);
		return;
	}
	unreachable();
}

/* The part the robot tosses away before its fight: runs its step (launch, flight). */
void burns_tossed_part_run(struct object *part)
{
	part->flags |= OBJECT_ZOOMED;
	switch (part->state)
	{
	case BURNS_TOSSED_PART_LAUNCH:
		burns_tossed_part_launch(part);
		return;
	case BURNS_TOSSED_PART_FLY:
		burns_tossed_part_fly(part);
		return;
	}
	unreachable();
}

/* A piece of the robot breaking off: runs its step (bouncing, then blinking out). */
void burns_debris_run(struct object *debris)
{
	switch (debris->state)
	{
	case BURNS_DEBRIS_BOUNCE:
	case BURNS_DEBRIS_BOUNCE_2:
	case BURNS_DEBRIS_BOUNCE_3:
		burns_debris_bounce(debris);
		return;
	case BURNS_DEBRIS_BLINK:
		burns_debris_blink(debris);
		return;
	}
	unreachable();
}

/* What falls from the beaten robot and turns into Maggie: runs its step. */
void rescued_maggie_run(struct object *maggie, uint8_t state)
{
	switch (maggie->state + (game_rules.object_details && maggie->state > RESCUED_MAGGIE_BOUNCE_2 ? 2 : 0))
	{
	case RESCUED_MAGGIE_WAIT:
		rescued_maggie_wait();
		return;
	case RESCUED_MAGGIE_DROP:
		rescued_maggie_drop(maggie);
		return;
	case RESCUED_MAGGIE_FALL:
		rescued_maggie_fall(maggie);
		return;
	case RESCUED_MAGGIE_BOUNCE:
	case RESCUED_MAGGIE_BOUNCE_2:
	case RESCUED_MAGGIE_BOUNCE_3:
	case RESCUED_MAGGIE_BOUNCE_4:
		rescued_maggie_bounce(maggie);
		return;
	case RESCUED_MAGGIE_STOP:
		rescued_maggie_stop(maggie);
		return;
	case RESCUED_MAGGIE_POSE:
	case RESCUED_MAGGIE_POSE_2:
		rescued_maggie_pose(maggie);
		return;
	case RESCUED_MAGGIE_POSE_2_B:
	case RESCUED_MAGGIE_POSE_2_C:
		rescued_maggie_pose_2(maggie);
		return;
	case RESCUED_MAGGIE_CRAWL:
	case RESCUED_MAGGIE_CRAWL_2:
		rescued_maggie_crawl(maggie);
		return;
	case RESCUED_MAGGIE_SOUND_THEN_STOP:
		rescued_maggie_sound_then_stop(maggie);
		return;
	case RESCUED_MAGGIE_CRAWL_TO_BURNS:
		rescued_maggie_crawl_to_burns(maggie);
		return;
	case RESCUED_MAGGIE_FINISH:
		rescued_maggie_finish(maggie, state);
		return;
	}
	unreachable();
}

/* A bomb the robot throws: turned back by walls, runs its step. */
void burns_bomb_run(struct object *bomb)
{
	if (floor_ahead_x(bomb) & 0x80)
		bomb->x_speed = -bomb->x_speed;
	if (floor_ahead_y(bomb) & 0x80)
		bomb->y_speed = -bomb->y_speed;
	switch (bomb->state)
	{
	case BURNS_BOMB_FALL:
		burns_bomb_fall(bomb);
		return;
	case BURNS_BOMB_FUSE:
		burns_bomb_fuse(bomb);
		return;
	case BURNS_BOMB_BLAST:
		burns_bomb_blast(bomb);
		return;
	}
	unreachable();
}

/* A shot the robot fires: runs its step and bursts on a wall. */
void burns_shot_run(struct object *shot)
{
	switch (shot->state)
	{
	case BURNS_SHOT_ARM:
		burns_shot_arm(shot);
		break;
	case BURNS_SHOT_FLY:
		burns_shot_fly(shot);
		break;
	case BURNS_PART_VANISH:
		burns_part_vanish(shot);
		break;
	}
	if (floor_ahead(shot) & 0x80)
		burns_shot_burst(shot);
}

/* The part the robot holds out in front of it: kept 48 pixels in front of the robot while it holds it,
   gone after. */
void burns_held_part_run(struct object *part)
{
	struct object *holder = part->burns_held_part.robot;

	if (!holder->burns_robot.holding_part)
	{
		part->flags = OBJECT_FREE;
		return;
	}
	int16_t held_part_dx = 48;
	part->attributes = holder->attributes & OBJECT_FACES_LEFT;
	if (part->attributes != 0)
		held_part_dx = -held_part_dx;
	part->x = holder->x + held_part_dx;
	part->y = holder->y;
	part->x_speed = holder->x_speed;
	part->y_speed = holder->y_speed;
	part->animation_flags |= ANIMATION_DRAW_NOW;
}

/* Mr. Burns out of his beaten robot: runs his step. */
void mr_burns_run(struct object *burns, uint8_t state_number)
{
	switch (burns->state)
	{
	case MR_BURNS_APPEAR:
		mr_burns_appear(burns);
		return;
	case MR_BURNS_WAIT_FOR_BLOW:
		mr_burns_wait_for_blow(burns);
		return;
	case MR_BURNS_BEATEN:
		mr_burns_beaten(burns, state_number);
		return;
	case MR_BURNS_RELEASE_MAGGIE:
		mr_burns_release_maggie(burns);
		return;
	case MR_BURNS_SEE_MAGGIE:
		mr_burns_see_maggie(burns);
		return;
	case MR_BURNS_DONE:
		mr_burns_done();
		return;
	}
	unreachable();
}

/* Shows the robot's shape in the wall. */
void burns_breakout_start(struct object *shape)
{
	shape->flags = OBJECT_SHOWN;
	shape->kind = KIND_BURNS_ROBOT;
	shape->animation = ANIMATION_RESTART | 17;
	shape->state++;
}

/* Changes between two animations every 128 frames until the story after the first boss is over, then
   puts in the breaking piece. */
void burns_breakout_wait(struct object *shape)
{
	if (game.stage_cue)
	{
		struct object *piece;

		take_free_object(&piece, 2);
		burns_robot_place_part(shape, piece, 6);
		piece->flags = OBJECT_SHOWN;
		piece->flags = OBJECT_SHOWN;
		piece->kind = KIND_BOSS_DOORS_AND_RUBBLE;
		piece->animation = ANIMATION_RESTART | 9;
		shape->burns_breakout.piece = piece;
		shape->state++;
		return;
	}
	uint8_t frame_now = game.frame_count;
	if (frame_now == 0)
	{
		shape->animation = ANIMATION_RESTART | 17;
		return;
	}
	if (frame_now == 128)
		shape->animation = ANIMATION_RESTART | 19;
}

/* At the piece's frame knocks a hole in the wall's tiles (16 rows of 32), hides the shape and plays a
   sound. */
void burns_breakout_break_wall(struct object *shape)
{
	struct object *piece = shape->burns_breakout.piece;

	if (!(piece->animation_flags & ANIMATION_MARK))
		return;
	piece->y -= 16;
	uint8_t row = 2;
	for (uint8_t wall_rows_left = 16; wall_rows_left != 0; wall_rows_left--)
	{
		uint8_t column = 44;

		for (uint8_t wall_tiles_left = 32; wall_tiles_left != 0; wall_tiles_left--)
		{
			/* (past the layer's last column it goes on in the row below) */
			erase_cell(LAYER_B, column % LAYER_COLUMNS, row + column / LAYER_COLUMNS);
			column++;
		}
		row++;
	}
	shape->flags = OBJECT_HIDDEN;
	queue_sound(SOUND_WALL_BREAKS);
	shape->state++;
}

/* When the piece's animation ends, both are gone. */
void burns_breakout_end(struct object *shape)
{
	struct object *piece = shape->burns_breakout.piece;

	if (piece->animation_flags & ANIMATION_ENDED)
	{
		shape->flags = OBJECT_FREE;
		piece->flags = OBJECT_FREE;
		shape->state++;
	}
}

/* Sends the tossed part off left, up and toward the front, for 128 frames. */
void burns_tossed_part_launch(struct object *part)
{
	part->x_speed = -PIXELS(1);
	part->z_speed = PIXELS(1);
	part->y_speed = -PIXELS(1) / 4;
	part->burns_tossed_part.flight_frames = 128;
	part->state++;
}

/* The tossed part flies off, growing every 4 frames, gone after 128. */
void burns_tossed_part_fly(struct object *part)
{
	if (--part->burns_tossed_part.flight_frames == 0)
	{
		part->flags = OBJECT_FREE;
		return;
	}
	if (!(game.frame_count & 3))
	{
		part->zoom_x--;
		part->zoom_y--;
	}
}

/* A piece's last bounces, blinking, gone after 64 frames. */
void burns_debris_blink(struct object *debris)
{
	if (--debris->burns_debris.blink_frames == 0)
	{
		debris->flags = OBJECT_FREE;
		return;
	}
	debris->flags |= OBJECT_SHOWN;
	if (game.frame_count & 1)
		debris->flags &= ~OBJECT_SHOWN;
	burns_debris_bounce(debris);
}

/* A piece bouncing: turned back by walls, half its height speed back up at each landing; after 3 it
   starts blinking. */
void burns_debris_bounce(struct object *debris)
{
	if (floor_ahead(debris) & 0x80)
		debris->x_speed = -PIXELS(debris->x_speed >> 8) + PART_OF_PIXEL(debris->x_speed);
	if (burns_part_fall(debris))
	{
		debris->z_speed = PIXELS(-(debris->z_speed >> 8) >> 1) + PART_OF_PIXEL(debris->z_speed);
		if (debris->state != BURNS_DEBRIS_BLINK)
		{
			debris->state++;
			debris->burns_debris.blink_frames = 64;
		}
	}
}

/* Moves the object by its height speed with gravity: true when it is at the floor (height 0). */
bool burns_part_fall(struct object *part)
{
	part->z_speed -= PIXELS(3) / 8;
	uint32_t moved_z = part->z_speed + (PIXELS(part->z) + part->z_fraction);
	part->z = moved_z >> 8;
	part->z_fraction = moved_z;
	if (part->z <= 0)
	{
		part->z = 0;
		part->z_fraction = 0;
		return true;
	}
	return false;
}

/* Waits until Mr. Burns is out. */
void rescued_maggie_wait(void)
{
}

/* Appears beside Mr. Burns, high up, looking like a piece of the robot. */
void rescued_maggie_drop(struct object *maggie)
{
	struct object *mr_burns = maggie->rescued_maggie.burns;

	maggie->flags = OBJECT_SHOWN;
	maggie->x = mr_burns->x + 32;
	maggie->y = mr_burns->y;
	maggie->z = 256;
	maggie->kind = KIND_BURNS_ROBOT;
	maggie->animation = ANIMATION_RESTART | 2;
	maggie->state++;
}

/* Falls; near the floor tells Mr. Burns and bounces off right and toward the front. */
void rescued_maggie_fall(struct object *maggie)
{
	burns_part_fall(maggie);
	if (maggie->z <= 16)
	{
		maggie->rescued_maggie.burns->mr_burns.maggie_landed++;
		int16_t gravity = -maggie->z_speed;
		maggie->z_speed = gravity >> 1;
		maggie->x_speed = PIXELS(3);
		maggie->y_speed = -PIXELS(1) / 2;
		maggie->state++;
	}
}

/* Bounces, half as high each time. */
void rescued_maggie_bounce(struct object *maggie)
{
	if (burns_part_fall(maggie))
	{
		int16_t gravity = -maggie->z_speed;

		maggie->z_speed = gravity >> 1;
		maggie->state++;
	}
}

/* Its sound, then stops. */
void rescued_maggie_sound_then_stop(struct object *maggie)
{
	rescued_maggie_sound(0);
	rescued_maggie_stop(maggie);
}

/* After its wait, stops and shows as Maggie, with a sound, for 32 frames. */
void rescued_maggie_stop(struct object *maggie)
{
	if (maggie->rescued_maggie.wait_frames != 0)
	{
		maggie->rescued_maggie.wait_frames--;
		return;
	}
	queue_sound(SOUND_SHAKE);
	maggie->x_speed = 0;
	maggie->y_speed = 0;
	maggie->z_speed = 0;
	maggie->kind = KIND_MAGGIE;
	maggie->animation = ANIMATION_RESTART | 8;
	maggie->rescued_maggie.wait_frames = 32;
	maggie->state++;
}

/* After its wait, plays its next animation for 32 frames. */
void rescued_maggie_pose(struct object *maggie)
{
	if (--maggie->rescued_maggie.wait_frames == 0)
	{
		maggie->animation = ANIMATION_RESTART | 9;
		maggie->rescued_maggie.wait_frames = 32;
		maggie->state++;
	}
}

/* After its wait, plays its next animation for 64 frames. */
void rescued_maggie_pose_2(struct object *maggie)
{
	if (--maggie->rescued_maggie.wait_frames == 0)
	{
		maggie->animation = ANIMATION_RESTART | 7;
		maggie->rescued_maggie.wait_frames = 64;
		maggie->state++;
	}
}

/* With its sound every 16 frames; after its wait crawls left for 40 frames. */
void rescued_maggie_crawl(struct object *maggie)
{
	rescued_maggie_sound(0);
	if (--maggie->rescued_maggie.wait_frames == 0)
	{
		maggie->animation = ANIMATION_RESTART | 1;
		maggie->x_speed = -PIXELS(1) / 2;
		maggie->attributes = OBJECT_FACES_LEFT;
		maggie->rescued_maggie.wait_frames = 40;
		maggie->state++;
	}
}

/* Crawls on until within 96 pixels of Mr. Burns, then stops for 128 frames. */
void rescued_maggie_crawl_to_burns(struct object *maggie)
{
	rescued_maggie_sound(0);
	int16_t distance = maggie->x - maggie->rescued_maggie.burns->x;
	if (distance <= 96)
	{
		maggie->animation = ANIMATION_RESTART | 6;
		maggie->x_speed = 0;
		maggie->rescued_maggie.wait_frames = 128;
		maggie->state++;
	}
}

/* After its 128 frames the step moves on (the game's end). */
void rescued_maggie_finish(struct object *maggie, uint16_t state)
{
	state = rescued_maggie_sound(state);
	if (--maggie->rescued_maggie.wait_frames == 0)
	{
		game.step_phase++;
		game.step_subphase = state >> 8;
		game.step_countdown = state;
	}
}

/* Maggie's sound every 16 frames. */
uint16_t rescued_maggie_sound(uint16_t state)
{
	uint8_t frame_of_sixteen = game.frame_count & 0xF;

	if (frame_of_sixteen == 0)
	{
		queue_sound(SOUND_MAGGIE);
		return SOUND_MAGGIE;
	}
	return (frame_of_sixteen << 8) | (state & 0xFF);
}

/* A lobbed bomb falls; on landing, a sound and a fuse of 32 frames. */
void burns_bomb_fall(struct object *bomb)
{
	if (!apply_gravity(bomb))
		return;
	queue_sound(SOUND_BOMB_LANDS);
	bomb->animation = ANIMATION_RESTART | 7;
	bomb->burns_bomb.fuse = 32;
	bomb->state++;
}

/* Burns its fuse; touched or out of time it blows up: the screen shakes, a sound, a flash and its blast. */
void burns_bomb_fuse(struct object *bomb)
{
	if ((bomb->flags & OBJECT_WAS_HIT) || --bomb->burns_bomb.fuse == 0)
	{
		game.screen_shake_on = 1;
		game.screen_shake_kind = 0;
		queue_sound(SOUND_LIGHTNING);
		request_white_flash(0xE, 32);
		bomb->animation = ANIMATION_RESTART | 9;
		bomb->x_speed = 0;
		bomb->y_speed = 0;
		bomb->state++;
	}
}

/* The blast hits with its box at its frames; gone when its animation ends. */
void burns_bomb_blast(struct object *bomb)
{
	uint8_t box = 0;

	if (bomb->animation_flags & ANIMATION_MARK)
		box = 14;
	burns_robot_set_box(bomb, box);
	if (bomb->animation_flags & ANIMATION_ENDED)
		bomb->flags = OBJECT_FREE;
}

/* Gone when its animation ends (a shot's burst). */
void burns_part_vanish(struct object *part)
{
	if (part->animation_flags & ANIMATION_ENDED)
		part->flags = OBJECT_FREE;
}

/* A shot becomes harmful after its first 16 frames. */
void burns_shot_arm(struct object *shot)
{
	if (--shot->burns_shot.arm_frames == 0)
	{
		shot->flags |= OBJECT_HITTABLE;
		shot->state++;
	}
}

/* A shot flies on until it touches something. */
void burns_shot_fly(struct object *shot)
{
	if (shot->flags & OBJECT_WAS_HIT)
		burns_shot_burst(shot);
}

/* The shot bursts, stopped and harmless. */
void burns_shot_burst(struct object *shot)
{
	burns_robot_stop(shot);
	shot->flags &= ~OBJECT_HITTABLE;
	shot->kind = KIND_FIREMAN_GOON;
	shot->animation = ANIMATION_RESTART | 19;
	shot->state = BURNS_PART_VANISH;
}

/* Mr. Burns is out of the robot and can be hit, for 192 frames. */
void mr_burns_appear(struct object *burns)
{
	burns->flags |= OBJECT_HITTABLE;
	burns_robot_set_box(burns, 13);
	burns->mr_burns.wait_frames = 192;
	burns->state++;
}

/* Waits for a player's blow (noting who) or the end of his time; then the boss-beaten music, his voice,
   and he turns left. */
void mr_burns_wait_for_blow(struct object *burns)
{
	game.maggie_rescuer = 0;
	if (--burns->mr_burns.wait_frames != 0)
	{
		if (!(burns->flags & OBJECT_WAS_HIT) || burns->hit == HIT_NONE)
			return;
		game.maggie_rescuer = burns->hit_by->shadow_player & ~SHADOW;
		queue_sound(SOUND_HIT);
	}
	queue_sound(SONG_BOSS_DEFEATED);
	queue_sound(VOICE_BURNS_HIT);
	burns->attributes = OBJECT_FACES_LEFT;
	burns->animation = ANIMATION_RESTART | 1;
	burns->mr_burns.wait_frames = 32;
	burns->state++;
}

/* After 32 frames: keeps him for the stage to find, marks the boss beaten, and the step moves on. */
void mr_burns_beaten(struct object *burns, uint8_t state_number)
{
	if (--burns->mr_burns.wait_frames == 0)
	{
		game.stage_kept_object = burns;
		game.boss_beaten = true;
		game.step_phase++;
		game.step_subphase = 1;
		game.step_countdown = state_number;
		burns->state++;
	}
}

/* When his animation ends, Maggie's object starts falling. */
void mr_burns_release_maggie(struct object *burns)
{
	if (burns->animation_flags & ANIMATION_ENDED)
	{
		burns->mr_burns.maggie->state++;
		burns->state++;
	}
}

/* When Maggie lands: his voice, his place and the camera's kept for the reunion, and his next animation. */
void mr_burns_see_maggie(struct object *burns)
{
	if (!burns->mr_burns.maggie_landed)
		return;
	queue_sound(VOICE_BURNS_SEES_MAGGIE);
	game.reunion_spot_x = burns->x;
	game.reunion_spot_y = burns->y;
	game.reunion_camera_x = game.camera_x;
	game.reunion_camera_y = game.camera_y;
	burns->animation = ANIMATION_RESTART | 2;
	burns->mr_burns.wait_frames = 64;
	burns->state++;
}

/* His last state: nothing. */
void mr_burns_done(void)
{
}
