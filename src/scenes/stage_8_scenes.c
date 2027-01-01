/**
 *    Name:        scenes/stage_8_scenes.c
 *    Description: stage 8's opening and the scene after its last boss
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    01-01-2027
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (Konami, 1991), decompiled into C by tools/decompile.py with the names of
 *    symbols.txt.
 */
#include "game.h"

/* Stage 8's opening: stops the sound, loads its colours and clears the screen. */
void stage_8_start_set_up(void)
{
	queue_job(0, 0);
	queue_sound_always(0);
	request_palette_sets(0xE, 145);
	set_scroll_x(-16);
	game.layer_b_scroll_x = 0;
	set_scroll_y(0);
	game.layer_b_scroll_y = 256;
	game.layer_b_edges_on = 1;
	game.layer_rows_on = 1;
	clear_objects();
	clear_sprites();
	game.scene_state++;
}

/* Stage 8's opening: draws the power plant's first area, puts the helicopter objects, a doors and rubble
   object and the players who played, then starts the area clear tune. */
void stage_8_start_show(void)
{
	if (game.layer_clear_pending)
		return;
	show_map_screen(MAP_STAGE_8, 0, 38);
	scene_put_placement(NULL, 46);
	scene_put_placement(NULL, 47);
	struct object *object = scene_put_placement(NULL, 48);
	object->flags |= OBJECT_IN_AIR;
	object->shadow_player = 1;
	scene_put_placement(NULL, 49);
	object = scene_put_placement(NULL, 50);
	object->attributes = OBJECT_PRIORITY_1;
	uint8_t rider_bits = game.players_present;
	uint8_t rider_kind = 42;
	for (uint8_t scene_riders_left = 4; scene_riders_left != 0; scene_riders_left--)
	{
		if (rider_bits & 1)
		{
			object = scene_put_placement(NULL, rider_kind);
			object->flags |= OBJECT_IN_AIR;
			object->action = scene_riders_left * 16 + 16;
		}
		rider_bits >>= 1;
		rider_kind++;
	}
	queue_sound(SONG_AREA_CLEAR);
	game.scene_layer_b_speed = PIXELS(4);
	game.scene_state++;
}

/* Stage 8's opening: the picture and what stands on it come down the screen, slowing; at the bottom one
   of the objects aboard turns into Smithers and jumps out. */
void stage_8_start_descend(void)
{
	stage_8_start_run_players();
	game.scene_layer_b_speed -= 9;
	if (game.scene_layer_b_speed <= 9)
		game.scene_layer_b_speed = 9;
	uint32_t moved_layer_b_y = PIXELS(game.layer_b_scroll_y) + game.layer_b_scroll_y_fraction - game.scene_layer_b_speed;
	game.layer_b_scroll_y = moved_layer_b_y >> 8;
	game.layer_b_scroll_y_fraction = moved_layer_b_y;
	int16_t layer_b_y = moved_layer_b_y >> 8;
	if (layer_b_y <= 32)
	{
		game.objects[26].kind = KIND_SMITHERS;
		game.objects[26].animation = ANIMATION_RESTART | 3;
		game.objects[26].x_speed = PIXELS(3);
		game.objects[26].z_speed = PIXELS(2);
		game.scene_wait = 128;
		game.layer_b_scroll_y = 32;
		game.layer_b_scroll_y_fraction = 0;
		game.scene_state++;
	}
	struct object *object = &game.objects[26];
	for (uint8_t scene_objects_left = 4; scene_objects_left != 0; scene_objects_left--)
	{
		object->z_speed = -game.scene_layer_b_speed;
		object = object + 1;
	}
}

/* Stage 8's opening: the descent is over. */
void stage_8_start_stop(void)
{
	struct object *object = &game.objects[27];

	for (uint8_t scene_objects_left = 3; scene_objects_left != 0; scene_objects_left--)
	{
		object->z_speed = 0;
		object = object + 1;
	}
	stage_8_start_run_players();
	game.scene_state++;
}

/* Falls to the street and stops there with an animation. True while it falls. */
static bool stage_8_start_fall_to_floor(struct object *object, uint8_t animation)
{
	apply_gravity(object);
	if (object->z > 56)
		return true;
	object->animation = animation;
	object->z_speed = 0;
	return false;
}

/* Stage 8's opening: Smithers lands with a sound and starts to run. */
void stage_8_start_landing(void)
{
	struct object *object = &game.objects[26];

	if (stage_8_start_fall_to_floor(object, ANIMATION_RESTART | 1))
		return;
	queue_sound(SOUND_DOOR_OPENS);
	game.objects[30].flags = OBJECT_FREE;
	object->animation = ANIMATION_RESTART | 1;
	game.scene_state++;
}

/* Stage 8's opening: Smithers runs off the screen. */
void stage_8_start_run_off(void)
{
	stage_8_start_run_players();
	int16_t figure_x = game.objects[26].x;
	if (figure_x >= 336)
	{
		game.scene_wait = 128;
		game.objects[26].flags = OBJECT_FREE;
		game.scene_state++;
	}
}

/* Stage 8's opening: runs the players for the last 128 frames, then ends the scene. */
void stage_8_start_wait_end(void)
{
	if (--game.scene_wait != 0)
	{
		stage_8_start_run_players();
		return;
	}
	stage_8_start_finish();
}

/* Stage 8's opening is over: the scene's variables, the sound and the objects cleared. */
void stage_8_start_finish(void)
{
	clear_scene_variables();
	queue_sound(SOUND_STOP);
	clear_objects();
	game.scene_running = 0;
}

/* Stage 8's opening: runs the players' objects by their state. */
void stage_8_start_run_players(void)
{
	struct object *object = &game.objects[22];

	for (uint8_t players_to_run = 0; players_to_run < 4; players_to_run++)
	{
		if (object->flags & 0x80)
		{
			switch (object->state)
			{
			case STAGE_8_START_PLAYER_RIDE:
				stage_8_start_player_ride(object);
				break;
			case STAGE_8_START_PLAYER_DROP:
				stage_8_start_player_drop(object);
				break;
			case STAGE_8_START_PLAYER_LOOK:
				stage_8_start_player_look(object);
				break;
			case STAGE_8_START_PLAYER_TURN:
				stage_8_start_player_turn(object);
				break;
			case STAGE_8_START_PLAYER_RUN:
				stage_8_start_player_run(object);
				break;
			case STAGE_8_START_PLAYER_GONE:
				stage_8_start_player_gone(object);
				break;
			}
		}
		object = object + 1;
	}
}

/* Stage 8's opening: a player comes down the screen with the picture. */
void stage_8_start_player_ride(struct object *object)
{
	if (object->z > 191)
	{
		object->z_speed = -game.scene_layer_b_speed;
		return;
	}
	object->animation = ANIMATION_RESTART | 23;
	object->z_speed = 0;
	object->state++;
}

/* Stage 8's opening: a player drops to the floor and says something. */
void stage_8_start_player_drop(struct object *object)
{
	if (stage_8_start_fall_to_floor(object, ANIMATION_RESTART | 84))
		return;
	queue_sound(object->kind + 0x3F24);
	object->state++;
}

/* Stage 8's opening: a player looks around. */
void stage_8_start_player_look(struct object *object)
{
	if (object->frame == 3)
	{
		object->animation = ANIMATION_RESTART | 95;
		object->action_step = 96;
		object->state++;
	}
}

/* Stage 8's opening: a player turns after 96 frames. */
void stage_8_start_player_turn(struct object *object)
{
	if (--object->action_step == 0)
	{
		object->animation = ANIMATION_RESTART | 92;
		object->state++;
	}
}

/* Stage 8's opening: a player runs off to the right. */
void stage_8_start_player_run(struct object *object)
{
	if (object->animation_flags & ANIMATION_ENDED)
	{
		object->animation = ANIMATION_RESTART | 1;
		object->x_speed = PIXELS(3);
		object->attributes = 0;
		object->state++;
	}
}

/* Stage 8's opening: a player past the right edge is gone. */
void stage_8_start_player_gone(struct object *object)
{
	int16_t object_x = object->x;

	if (object_x >= 336)
		object->flags = OBJECT_FREE;
}

/* The scene after stage 8's last boss: stops the sound, clears the tiles, loads its colours and clears
   the screen. */
void stage_8_end_set_up(void)
{
	queue_job(0, 0);
	queue_sound_always(0);
	memset(game.palette_job_slots, 0, sizeof(game.palette_job_slots));
	request_palette_sets(0xE, 0x8F);
	scene_empty_screen();
}

/* The scene after stage 8's last boss: draws the power plant's third area with a doors and rubble object
   and starts the area clear tune. */
void stage_8_end_show(void)
{
	if (game.layer_clear_pending)
		return;
	blank_screen();
	game.map_scene = MAP_STAGE_8;
	game.map_area = 2;
	set_area_tile_banks();
	draw_layer_columns(0, 38);
	draw_layer_columns(1, 38);
	struct object *object = scene_put_placement(NULL, 35);
	object->attributes = OBJECT_PRIORITY_1;
	show_screen();
	queue_sound(SONG_AREA_CLEAR);
	game.scene_wait = 48;
	game.scene_state++;
}

/* The scene after stage 8's last boss: holds the picture of the doors and rubble object for a while. */
void stage_8_end_hold(void)
{
	game.objects[8].animation_flags |= ANIMATION_HELD;
	if (--game.scene_wait == 0)
	{
		game.scene_wait = 96;
		game.scene_state++;
	}
}

/* Draws layer B again from another place across, with no objects. */
static void stage_8_end_draw_layer_b(uint16_t scroll_x)
{
	blank_screen();
	game.layer_b_scroll_x = scroll_x;
	game.layer_b_last_scroll_x = scroll_x;
	game.layer_b_offset_x = 0;
	draw_layer_columns(1, 38);
	clear_objects();
}

/* The scene after stage 8's last boss: moves layer B and clears the objects. */
void stage_8_end_switch_view(void)
{
	stage_8_end_draw_layer_b(288);
	game.scene_wait = 96;
	clear_child_objects();
	game.scene_state++;
}

/* The scene after stage 8's last boss: after a wait, redraws the view with the doors and rubble objects
   in it. */
void stage_8_end_show_rubble(void)
{
	show_screen();
	if (--game.scene_wait != 0)
		return;
	stage_8_end_draw_layer_b(-16);
	scene_put_placement(NULL, 36);
	scene_put_placement(NULL, 37);
	scene_put_placement(NULL, 38);
	game.scene_wait = 256;
	game.scene_state++;
}

/* Leaves the player who gets Maggie as its bit: the one noted, or with none noted the first who plays. */
static void reunion_choose_rescuer(void)
{
	uint8_t shifts = game.maggie_rescuer >> 4;

	if (shifts != 0)
	{
		game.maggie_rescuer = 1;
		while (shifts != 0)
		{
			game.maggie_rescuer <<= 1;
			shifts--;
		}
	}
	else
	{
		uint8_t present = game.players_present;
		uint8_t reunion_player = 1;

		for (uint8_t count = 0; count < 4; count++)
		{
			if (present & reunion_player)
				break;
			reunion_player <<= 1;
		}
		game.maggie_rescuer = present & reunion_player;
	}
}

/* Puts the four of the family in: the one who gets Maggie beside her, the others who played standing by,
   and those nobody played walking in. Gives the object after them. */
static struct object *reunion_place_players(void)
{
	uint8_t reunion_player_bits = game.players_present;
	uint16_t reunion_standing_x = 96;
	uint16_t reunion_walker_x = -384;
	uint16_t reunion_walker_stop_offset = -32;
	struct object *object = &game.objects[22];

	for (uint8_t reunion_player = 0; reunion_player < 4; reunion_player++)
	{
		if (!(reunion_player_bits & 1))
		{
			object->flags = OBJECT_SHOWN;
			object->kind = reunion_player;
			object->animation = ANIMATION_RESTART;
			object->x = game.reunion_spot_x + reunion_walker_x;
			object->y = game.reunion_spot_y - 16;
			reunion_walker_x -= 32;
			reunion_walker_stop_offset += 32;
			object->stage_8_end.stop_offset = reunion_walker_stop_offset;
			object->type = -12;
			object->state = 1;
		}
		else if (game.maggie_rescuer & 1)
		{
			game.maggie_rescuer = 0;
			object->flags = OBJECT_SHOWN;
			object->kind = reunion_player;
			object->animation = ANIMATION_RESTART;
			object->x = game.reunion_spot_x + 112;
			object->y = game.reunion_spot_y - 14;
			object->attributes = OBJECT_FACES_LEFT;
			object->type = -12;
			object->state = 2;
		}
		else
		{
			object->flags = OBJECT_SHOWN;
			object->kind = reunion_player;
			object->animation = ANIMATION_RESTART | 30;
			object->x = game.reunion_spot_x + reunion_standing_x;
			object->y = game.reunion_spot_y + 16;
			reunion_standing_x -= game_rules.longer_ending ? 24 : 32;
			object->attributes = OBJECT_FACES_LEFT;
			object->type = -12;
			object->state = 0;
		}
		object->stage_8_end.actor_player = reunion_player;
		object = object + 1;
		game.maggie_rescuer >>= 1;
		reunion_player_bits >>= 1;
	}
	return object;
}

/* Puts Patty, Selma and Grandpa in, walking in behind. */
static void reunion_place_relatives(struct object *object)
{
	uint8_t reunion_player = 0x81;
	uint16_t reunion_walker_stop_offset = 0;
	uint16_t reunion_walker_x = -384;

	for (uint8_t reunion_player_bits = 2; reunion_player_bits != 0; reunion_player_bits--)
	{
		object->flags = OBJECT_SHOWN;
		object->kind = KIND_PATTY_AND_SELMA;
		object->animation = reunion_player;
		reunion_player++;
		reunion_player++;
		object->x = game.reunion_spot_x + reunion_walker_x;
		object->y = game.reunion_spot_y + (game_rules.longer_ending ? 8 : 16);
		reunion_walker_x -= 32;
		reunion_walker_stop_offset += 32;
		object->stage_8_end.stop_offset = reunion_walker_stop_offset;
		object->type = -12;
		object->state = 3;
		object = object + 1;
	}
	object->flags = OBJECT_SHOWN;
	object->kind = KIND_GRANDPA;
	object->animation = ANIMATION_RESTART | 1;
	object->x = game.reunion_spot_x - 384;
	object->y = game.reunion_spot_y + (game_rules.longer_ending ? 8 : 16);
	object->stage_8_end.stop_offset = reunion_walker_stop_offset + 32;
	object->type = -12;
	object->state = 4;
}

/* Puts Maggie and Mr. Burns where the fight ended. */
static void reunion_place_maggie_and_mr_burns(void)
{
	game.objects[29].flags = OBJECT_SHOWN;
	game.objects[29].kind = KIND_MAGGIE;
	game.objects[29].animation = ANIMATION_RESTART | 6;
	game.objects[29].attributes = OBJECT_FACES_LEFT;
	game.objects[29].x = game.reunion_spot_x + 96;
	game.objects[29].y = game.reunion_spot_y - 16;
	game.objects[29].type = -12;
	game.objects[30].flags = OBJECT_SHOWN;
	game.objects[30].kind = KIND_MR_BURNS;
	game.objects[30].animation = ANIMATION_RESTART | 3;
	game.objects[30].attributes = OBJECT_FACES_LEFT;
	game.objects[30].x = game.reunion_spot_x;
	game.objects[30].y = game.reunion_spot_y;
	game.objects[30].type = -12;
}

/* The scene after stage 8's last boss: back where the fight ended, Maggie, Mr. Burns and the family: the
   player whose blow on Mr. Burns was noted gets Maggie (with none, the first who plays), the others who
   played stand by and those nobody played walk in. */
void stage_8_end_reunion(void)
{
	show_screen();
	if (--game.scene_wait != 0)
	{
		game.objects[9].flags = OBJECT_FREE;
		if (game.frame_count & 0x20)
			game.objects[9].flags = OBJECT_SHOWN;
		game.objects[9].animation_flags = game.objects[9].flags;
		if (!(game.frame_count & 0x1F))
			queue_sound(SOUND_MAGGIE);
		return;
	}
	clear_child_objects();
	game.layer_a_scroll_x = game.reunion_camera_x;
	game.layer_b_scroll_x = game.layer_a_scroll_x;
	game.layer_a_scroll_y = game.reunion_camera_y;
	game.layer_b_scroll_y = game.layer_a_scroll_y;
	request_palette_sets(8, 0x80);
	request_palette_sets(0xF, 0x8E);
	blank_screen();
	game.map_scene = MAP_STAGE_8;
	game.map_area = 1;
	set_area_tile_banks();
	draw_layer_columns(0, 44);
	clear_layer_b();
	show_screen();
	reunion_choose_rescuer();
	struct object *object = reunion_place_players();
	if ((game.players_present & 0xF) == 0xF)
		reunion_place_relatives(object);
	reunion_place_maggie_and_mr_burns();
	if (game_rules.longer_ending)
		reunion_place_crowd();
	game.scene_wait = 448;
	game.scene_state++;
}

/* The scene after stage 8's last boss: runs each actor by its state; when the time is up, moves to the
   power plant's fourth area with the ending music. */
void stage_8_end_run_family(void)
{
	if (--game.scene_wait != 0)
	{
		if (game_rules.longer_ending)
			reunion_run_crowd();
		struct object *object = &game.objects[22];

		for (uint8_t actors_to_run = 0; actors_to_run < 7; actors_to_run++)
		{
			switch (object->state)
			{
			case STAGE_8_END_ACTOR_REST:
				stage_8_end_actor_rest();
				break;
			case STAGE_8_END_WALKER:
				stage_8_end_walker(object);
				break;
			case STAGE_8_END_MAGGIE_TAKER:
				stage_8_end_maggie_taker(object);
				break;
			case STAGE_8_END_EXTRA:
				stage_8_end_extra(object);
				break;
			case STAGE_8_END_SLOW_EXTRA:
				stage_8_end_slow_extra(object);
				break;
			}
			object = object + 1;
		}
		return;
	}
	game.scene_wait = 192;
	clear_list_1_objects();
	set_scroll_x(-16);
	set_scroll_y(0);
	request_palette_sets(0xE, 143);
	game.map_scene = MAP_STAGE_8;
	game.map_area = 3;
	set_area_tile_banks();
	blank_screen();
	draw_layer_columns(0, 38);
	draw_layer_columns(1, 38);
	clear_objects();
	scene_put_placement(NULL, 39);
	game.scene_wait = 320;
	request_palette_effect(57);
	queue_sound(SONG_ENDING);
	game.scene_wait = 320;
	game.scene_state++;
}

/* The scene after stage 8's last boss: an actor that does nothing. */
void stage_8_end_actor_rest(void)
{
}

/* The scene after stage 8's last boss: a player walking in, by its step. */
void stage_8_end_walker(struct object *object)
{
	switch (object->action)
	{
	case STAGE_8_END_ACTOR_START:
		stage_8_end_actor_start(object);
		return;
	case STAGE_8_END_WALKER_GO:
		stage_8_end_walker_go(object);
		return;
	case STAGE_8_END_WALKER_ARRIVE:
		stage_8_end_walker_arrive(object);
		return;
	case STAGE_8_END_ACTOR_DONE:
		stage_8_end_actor_done();
		return;
	}
}

/* The scene after stage 8's last boss: an actor's 32-frame wait. */
void stage_8_end_actor_start(struct object *object)
{
	object->stage_8_end.actor_wait = 32;
	object->action++;
}

/* The scene after stage 8's last boss: after the wait, the player runs in. */
void stage_8_end_walker_go(struct object *object)
{
	if (--object->stage_8_end.actor_wait == 0)
	{
		object->x_speed = PIXELS(3);
		object->animation = ANIMATION_RESTART | 1;
		object->action++;
	}
}

/* The scene after stage 8's last boss: the player stops by Maggie with a shout. */
void stage_8_end_walker_arrive(struct object *object)
{
	int16_t past_spot = object->x + object->stage_8_end.stop_offset - game.reunion_spot_x;

	if (past_spot < 0x20)
		return;
	queue_sound(object->stage_8_end.actor_player + 0x3F08);
	object->x_speed = 0;
	object->animation = ANIMATION_RESTART | 30;
	object->action++;
}

/* The scene after stage 8's last boss: an actor that has finished. */
void stage_8_end_actor_done(void)
{
}

/* The scene after stage 8's last boss: an extra character walking in, by its step. */
void stage_8_end_extra(struct object *object)
{
	switch (object->action)
	{
	case STAGE_8_END_ACTOR_START:
		stage_8_end_actor_start(object);
		return;
	case STAGE_8_END_EXTRA_GO:
		stage_8_end_extra_go(object);
		return;
	case STAGE_8_END_EXTRA_ARRIVE:
		stage_8_end_extra_arrive(object);
		return;
	case STAGE_8_END_ACTOR_DONE:
		stage_8_end_actor_done();
		return;
	}
}

/* The scene after stage 8's last boss: after the wait, the extra walks in. */
void stage_8_end_extra_go(struct object *object)
{
	if (--object->stage_8_end.actor_wait == 0)
	{
		object->x_speed = PIXELS(2);
		object->action++;
	}
}

/* The scene after stage 8's last boss: the extra stops by Maggie. */
void stage_8_end_extra_arrive(struct object *object)
{
	int16_t past_spot = object->x + object->stage_8_end.stop_offset - game.reunion_spot_x;

	if (past_spot >= 0x20)
	{
		object->x_speed = 0;
		object->animation = (object->animation - 1) | ANIMATION_RESTART;
		object->action++;
	}
}

/* The scene after stage 8's last boss: the slow extra walking in, by its step. */
void stage_8_end_slow_extra(struct object *object)
{
	switch (object->action)
	{
	case STAGE_8_END_ACTOR_START:
		stage_8_end_actor_start(object);
		return;
	case STAGE_8_END_SLOW_EXTRA_GO:
		stage_8_end_slow_extra_go(object);
		return;
	case STAGE_8_END_EXTRA_ARRIVE:
		stage_8_end_extra_arrive(object);
		return;
	case STAGE_8_END_ACTOR_DONE:
		stage_8_end_actor_done();
		return;
	}
}

/* The scene after stage 8's last boss: after the wait, the slow extra walks in. */
void stage_8_end_slow_extra_go(struct object *object)
{
	if (--object->stage_8_end.actor_wait == 0)
	{
		object->x_speed = PIXELS(1);
		object->action++;
	}
}

/* The scene after stage 8's last boss: the player picked to get Maggie, by its step. */
void stage_8_end_maggie_taker(struct object *object)
{
	switch (object->action)
	{
	case STAGE_8_END_TAKER_WAIT:
		stage_8_end_taker_wait(object);
		return;
	case STAGE_8_END_TAKE_MAGGIE:
		stage_8_end_take_maggie(object);
		return;
	case STAGE_8_END_HOLDING_MAGGIE:
		stage_8_end_holding_maggie(object);
		return;
	case STAGE_8_END_TAKER_DONE:
		stage_8_end_taker_done();
		return;
	}
}

/* The scene after stage 8's last boss: the picked player waits 128 frames. */
void stage_8_end_taker_wait(struct object *object)
{
	object->stage_8_end.actor_wait = 128;
	object->action++;
}

/* The scene after stage 8's last boss: the picked player takes Maggie. */
void stage_8_end_take_maggie(struct object *object)
{
	if (--object->stage_8_end.actor_wait == 0)
	{
		object->animation = ANIMATION_RESTART | 46;
		object->action++;
	}
	if (!(game.frame_count & 0x1F))
		queue_sound(SOUND_MAGGIE);
}

/* The scene after stage 8's last boss: Maggie is in the player's arms (with two voices when all four
   played). */
void stage_8_end_holding_maggie(struct object *object)
{
	if (!(object->animation_flags & ANIMATION_ENDED))
		return;
	if (game.players_present == 0xF)
	{
		queue_sound(VOICE_MAGGIE_HOMER);
		queue_sound(VOICE_MAGGIE_BART);
	}
	game.objects[29].flags = OBJECT_FREE;
	object->action++;
}

/* The scene after stage 8's last boss: the picked player has finished. */
void stage_8_end_taker_done(void)
{
}

/* The scene after stage 8's last boss: waits in area 3, then it is over. */
void stage_8_end_finish(void)
{
	show_screen();
	if (--game.scene_wait == 0)
	{
		clear_objects();
		game.scene_running = 0;
		return;
	}
	if (!(game.frame_count & 0x1F))
		queue_sound(SOUND_MAGGIE);
}

/* Unused: would blink an object by the frame count and play a sound every 32 frames. */
void unused_stage_8_end_blink(void)
{
	game.objects[9].flags = (game.frame_count & 0x10) << 3;
	game.objects[9].animation_flags = ANIMATION_DRAW_NOW;
	if (!(game.frame_count & 0x1F))
		queue_sound(SOUND_MAGGIE);
}
