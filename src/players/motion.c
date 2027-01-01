/**
 *    Name:        players/motion.c
 *    Description: a player's motion against walls, floors, the screen's edges and the scroll, and helpers on its speeds and partner
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    01-01-2027
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (Konami, 1991), decompiled into C by tools/decompile.py with the names of
 *    symbols.txt.
 */
#include "game.h"

/* Stops the player at the screen's right edge, which is farther off in the cemetery and for one with no
   life left. */
static void player_stop_at_right_edge(struct object *player, int16_t next_x)
{
	int16_t player_x_limit = 320;

	if (player->vitality != 0)
	{
		if (game.scene == SCENE_CEMETERY)
			player_x_limit = 336;
	}
	else
		player_x_limit += 38;
	if (player_x_limit < next_x)
		player->x_speed = 0;
}

/* The player takes the height and the priority of its floor, its partner goes as fast, and its life is
   kept. */
static void player_stand_on_floor(struct object *player, struct object *mover, int16_t floor_z)
{
	player->floor_z = floor_z;
	player->attributes = (player->attributes & ~OBJECT_PRIORITY) | game.player_floor_priority;
	mover->x_speed = player->x_speed;
	game.running_player_values->kept_life = player->vitality;
	if (game_rules.later_fixes)
		player->player.blow_landed = false;
}

/* Stops the player before the front line and at the screen's edges. */
static void player_stop_at_edges(struct object *player, struct object *mover)
{
	uint32_t moved_y = PIXELS(player->y) + player->y_fraction + player->y_speed;
	int16_t next_y = moved_y >> 8;

	if (next_y < 152)
	{
		player->y_speed = 0;
		mover->y_speed = 0;
	}
	uint32_t moved_x = PIXELS(player->x) + player->x_fraction + player->x_speed;
	int16_t next_x = moved_x >> 8;
	if (player->vitality == 0)
	{
		if (next_x >= 90)
			player_stop_at_right_edge(player, next_x);
		else
			player->x_speed = 0;
	}
	else if (next_x >= 112)
		player_stop_at_right_edge(player, next_x);
	else
		player->x_speed = 0;
}

/* Stops the player's (and its partner's) x or y speed where the next place is past the front line, the
   screen's edge, a wall or a floor too high, takes the floor it stands on and its priority, and keeps
   its life in its record. */
void CONSOLE_ORIGINAL(player_check_motion)(struct object *player)
{
	struct object *mover;

	if (player->player.teamed >= 0)
		mover = player;
	else
		mover = player->player.partner;
	player_stop_at_edges(player, mover);
	uint8_t cell = floor_ahead(player);
	if (!(cell & 0x80))
	{
		int16_t floor_z = player_take_floor_cell(cell);

		if (floor_z <= player->z)
		{
			player_stand_on_floor(player, mover, floor_z);
			return;
		}
	}
	cell = floor_ahead_x(player);
	if (!(cell & 0x80))
	{
		int16_t floor_z = player_take_floor_cell(cell);

		if (floor_z <= player->z)
		{
			player->y_speed = 0;
			mover->y_speed = 0;
			player_stand_on_floor(player, mover, floor_z);
			return;
		}
	}
	player->x_speed = 0;
	cell = floor_ahead_y(player);
	if (cell & 0x80)
	{
		player->y_speed = 0;
		mover->y_speed = 0;
	}
	else
	{
		int16_t floor_z = player_take_floor_cell(cell);

		if (floor_z <= player->z)
		{
			player->floor_z = floor_z;
			player->attributes = (player->attributes & ~OBJECT_PRIORITY) | game.player_floor_priority;
		}
		else
		{
			player->y_speed = 0;
			mover->y_speed = 0;
		}
	}
	mover->x_speed = player->x_speed;
	game.running_player_values->kept_life = player->vitality;
	if (game_rules.later_fixes)
		player->player.blow_landed = false;
}

/* The height of a floor cell, 8 pixels a step; keeps the floor's priority. */
int16_t player_take_floor_cell(uint8_t floor_cell)
{
	game.player_floor_priority = floor_cell & 0x30;
	return FLOOR_HEIGHT(floor_cell);
}

/* Saves the player's life in its record; the player states that do nothing else run just this. */
void player_keep_life(struct object *player)
{
	game.running_player_values->kept_life = player->vitality;
	if (game_rules.later_fixes)
		player->player.blow_landed = false;
}

/* The floor's height at the player's next place. True when it is a wall. */
bool player_floor_at_next_place(struct object *player, int8_t *p_floor_z)
{
	uint8_t cell = floor_ahead(player);

	if (cell == 0xFF)
	{
		*p_floor_z = 0;
		return true;
	}
	*p_floor_z = FLOOR_HEIGHT(cell);
	return false;
}

/* Stops the player: no x, y or height speed. */
void player_stop(struct object *player)
{
	player->x_speed = 0;
	player->y_speed = 0;
	player->z_speed = 0;
}

/* Steers the player by the joystick: its x speed and facing from player_walk_velocities, then its y
   speed and the screen's scroll. */
void player_steer(struct object *player, uint8_t joystick)
{
	const struct velocity *steered = &player_walk_velocities[joystick & JOYSTICK];
	int16_t x_speed = steered->x_speed;

	if (x_speed)
	{
		player->x_speed = x_speed;
		player->attributes = (player->attributes & ~OBJECT_FACES_LEFT) | (x_speed < 0 ? OBJECT_FACES_LEFT : 0);
	}
	player_request_scroll(steered, player);
}

/* Sets the player's y speed and asks the screen to scroll with it: sideways or up and down when it walks
   past the scroll line with no player left too far behind. */
void player_request_scroll(const struct velocity *velocity, struct object *player)
{
	int16_t place_x = player->x;

	if (player->attributes & OBJECT_FACES_LEFT)
	{
		if (place_x < 192)
		{
			uint16_t scroll_line_x = 280;
			int16_t player_4_x = game.objects[6].x;
			int16_t player_3_x = game.objects[4].x;
			int16_t player_2_x = game.objects[2].x;
			int16_t player_1_x = game.objects[0].x;

			if ((game.objects[0].flags == OBJECT_FREE || player_1_x < scroll_line_x) && (game.objects[2].flags == OBJECT_FREE || player_2_x < scroll_line_x) && (game.objects[4].flags == OBJECT_FREE || player_3_x < scroll_line_x) && (game.objects[6].flags == OBJECT_FREE || player_4_x < scroll_line_x))
				game.players_push_x = player->x_speed;
		}
	}
	else if (place_x > 256)
	{
		uint16_t scroll_line_x = 152;
		int16_t player_4_x = game.objects[6].x;
		int16_t player_3_x = game.objects[4].x;
		int16_t player_2_x = game.objects[2].x;
		int16_t player_1_x = game.objects[0].x;

		if ((game.objects[0].flags == OBJECT_FREE || scroll_line_x < player_1_x) && (game.objects[2].flags == OBJECT_FREE || scroll_line_x < player_2_x) && (game.objects[4].flags == OBJECT_FREE || scroll_line_x < player_3_x) && (game.objects[6].flags == OBJECT_FREE || scroll_line_x < player_4_x))
			game.players_push_x = player->x_speed;
	}
	int16_t place_y = player->y;
	int16_t y_speed = velocity->y_speed;
	player->y_speed = y_speed;
	if (y_speed == 0)
		return;
	if (y_speed < 0)
	{
		if (place_y < game.front_scroll_line_y)
		{
			int16_t others_line_y = game.front_others_line_y;

			if ((game.objects[0].flags == OBJECT_FREE || game.objects[0].y < others_line_y) && (game.objects[2].flags == OBJECT_FREE || game.objects[2].y < others_line_y) && (game.objects[4].flags == OBJECT_FREE || game.objects[4].y < others_line_y) && (game.objects[6].flags == OBJECT_FREE || game.objects[6].y < others_line_y))
				game.players_push_y += player->y_speed;
		}
	}
	else if (game.back_scroll_line_y < place_y)
	{
		int16_t others_line_y = game.back_others_line_y;

		if ((game.objects[0].flags == OBJECT_FREE || others_line_y < game.objects[0].y) && (game.objects[2].flags == OBJECT_FREE || others_line_y < game.objects[2].y) && (game.objects[4].flags == OBJECT_FREE || others_line_y < game.objects[4].y) && (game.objects[6].flags == OBJECT_FREE || others_line_y < game.objects[6].y))
			game.players_push_y += player->y_speed;
	}
}

/* Places a carried object at the offsets for the player's character, x turned by the way it faces, then
   its height. */
void player_place_carried(struct object *carried, const struct carried_offset *offsets, struct object *player)
{
	const struct carried_offset *offset = &offsets[player->kind];
	int8_t x_offset = offset->x;

	if (player->attributes & OBJECT_FACES_LEFT)
		x_offset = -x_offset;
	if (carried == NULL)
	{
		/* (it has just been thrown, and this is where from) */
		game.last_throw.x = x_offset + player->x;
		game.last_throw.y = player->y - 2;
		game.last_throw.z = offset->height + player->z;
		return;
	}
	carried->x = x_offset + player->x;
	player_place_carried_above(carried, player, offset->height);
}

/* Puts the carried object the height given above the player, just in front of it, with the player's
   speeds in depth and height. */
void player_place_carried_above(struct object *carried, struct object *player, int8_t height)
{
	carried->z = height + player->z;
	carried->y = player->y - 2;
	carried->x_fraction = player->x_fraction;
	carried->y_fraction = player->y_fraction;
	carried->z_fraction = player->z_fraction;
	carried->y_speed = player->y_speed;
	carried->z_speed = player->z_speed;
	carried->animation_flags |= ANIMATION_DRAW_NOW;
}

/* Undoes a team-up: both players stand again. */
void player_team_split(struct object *partner, struct object *player)
{
	player->player.player_state = PLAYER_STAND;
	partner->player.player_state = PLAYER_STAND;
	player->animation = ANIMATION_RESTART;
	partner->animation = ANIMATION_RESTART;
	player_team_release(partner, player);
}

/* Lets the two players of a team-up go: shown, no longer teamed, the partner on the same floor, each
   with its own shadow. */
void player_team_release(struct object *partner, struct object *player)
{
	player->flags |= OBJECT_SHOWN;
	partner->flags |= OBJECT_SHOWN;
	player->timer = 0;
	player->player.attack_started = 0;
	partner->timer = 0;
	partner->player.attack_started = 0;
	player->player.state_frames = 1;
	player->player.teamed = 0;
	partner->player.state_frames = 1;
	partner->player.teamed = 0;
	player->player.hold_presses = 0;
	partner->player.hold_presses = 0;
	partner->floor_z = player->floor_z;
	player->shadow_player = player->kind << 4;
	partner->shadow_player = partner->kind << 4;
}

/* The partner takes the player's speeds and place. */
void player_team_follow(struct object *partner, struct object *player)
{
	partner->x_speed = player->x_speed;
	partner->y_speed = player->y_speed;
	partner->z_speed = player->z_speed;
	partner->x = player->x;
	partner->y = player->y;
	partner->z = player->z;
}

/* Checks the player's next x against the screen's edges and the floor ahead: stops it where it can not
   go (true), else takes that floor. */
bool CONSOLE_ORIGINAL(player_check_screen_edges)(struct object *player)
{
	int16_t screen_left_edge = 112;
	int16_t screen_right_edge = 320;

	if (player->vitality == 0 && player->z != 0)
	{
		screen_left_edge -= 22;
		screen_right_edge += 38;
	}
	uint8_t cell = floor_ahead_x(player);
	if (!(cell & 0x80))
	{
		player->attributes = (player->attributes & ~OBJECT_PRIORITY) | (cell & 0x30);
		int16_t height = FLOOR_HEIGHT(cell);
		if (player->z >= height)
		{
			int16_t next_x = (player->x_speed + (PIXELS(player->x) + player->x_fraction)) >> 8;

			if (screen_left_edge <= next_x && next_x <= screen_right_edge)
			{
				player->floor_z = height;
				return false;
			}
		}
	}
	player->x_speed = 0;
	player->y_speed = 0;
	return true;
}
