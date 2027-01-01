/**
 *    Name:        scenes/stage_ends.c
 *    Description: the scripted scenes at the ends of stages 1, 2, 5 and 6 and after bonus 2, and the runners of stage 7's scenes and stage 8's opening and end
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    01-01-2027
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (Konami, 1991), decompiled into C by tools/decompile.py with the names of
 *    symbols.txt.
 */
#include "game.h"

/* Runs stage 1's closing scene by its state: the police car comes in (Downtown). */
void stage_1_end(void)
{
	switch (game.scene_state)
	{
	case STAGE_1_END_START:
		stage_1_end_start();
		return;
	case STAGE_1_END_PUT_POLICE_CAR:
		stage_1_end_put_police_car();
		return;
	case STAGE_1_END_MOVE_POLICE_CAR:
		stage_1_end_move_police_car();
		return;
	case STAGE_1_END_WAIT:
		stage_1_end_wait();
		return;
	case STAGE_1_END_CAR_SOUND:
		stage_1_end_car_sound();
		return;
	}
}

/* Runs stage 2's closing scene by its state: the players jump off after Smithers (who runs off at the
   stages' ends and is stage 8's first boss), then Krustyland's fourth area. */
void stage_2_end(void)
{
	game.gauges_shown = false;
	switch (game.scene_state)
	{
	case SCENE_CLEAR:
		scene_clear();
		return;
	case STAGE_2_END_SET_UP:
		stage_2_end_set_up();
		return;
	case STAGE_END_JUMP_AWAY:
		stage_end_jump_away();
		return;
	case STAGE_2_END_SHOW_AREA_3:
		stage_2_end_show_area_3();
		return;
	case STAGE_2_END_PUT_PLAYERS:
		stage_2_end_put_players();
		return;
	case STAGE_2_END_PLAYERS_SWAY:
	case STAGE_2_END_PLAYERS_SWAY_2:
		stage_2_end_players_sway();
		return;
	case SCENE_END:
		scene_end();
		return;
	}
}

/* Runs stage 5's closing scene by its state, in the gorge. */
void stage_5_end(void)
{
	game.gauges_shown = false;
	switch (game.scene_state)
	{
	case SCENE_CLEAR:
		scene_clear();
		return;
	case STAGE_5_END_SET_UP:
		stage_5_end_set_up();
		return;
	case STAGE_END_JUMP_AWAY:
		stage_end_jump_away();
		return;
	case STAGE_5_END_SHOW_PLAYERS:
		stage_5_end_show_players();
		return;
	case STAGE_5_END_FADE:
		stage_5_end_fade();
		return;
	case STAGE_5_END_FINISH:
		stage_5_end_finish();
		return;
	}
}

/* Runs the scene after bonus 2 by its state: the view pans up and the step goes on. */
void post_bonus_2_scene(void)
{
	game.gauges_shown = false;
	switch (game.scene_state)
	{
	case POST_BONUS_2_SCENE_SET_UP:
		post_bonus_2_scene_set_up();
		return;
	case POST_BONUS_2_SCENE_SHOW:
		post_bonus_2_scene_show();
		return;
	case POST_BONUS_2_SCENE_WAIT:
		post_bonus_2_scene_wait();
		return;
	case POST_BONUS_2_SCENE_PAN:
		post_bonus_2_scene_pan();
		return;
	case POST_BONUS_2_SCENE_FINISH:
		post_bonus_2_scene_finish();
		return;
	}
}

/* Runs stage 7's scripted scene: two tracks at once, by the scene's state and sub-state. */
void stage_7_scene(void)
{
	switch (game.scene_state)
	{
	case STAGE_7_SCENE_SET_UP:
		stage_7_scene_set_up();
		break;
	case STAGE_7_SCENE_WAIT_SCROLL:
		stage_7_scene_wait_scroll();
		break;
	case STAGE_7_SCENE_WAIT_SIGNAL:
		stage_7_scene_wait_signal();
		break;
	case STAGE_7_SCENE_LIFT:
		stage_7_scene_lift();
		break;
	}
	switch (game.scene_substate)
	{
	case STAGE_7_SCENE_WAIT_TRAIN:
		stage_7_scene_wait_train();
		return;
	case STAGE_7_SCENE_PUT_CHAIN:
		stage_7_scene_put_chain();
		return;
	case STAGE_7_SCENE_MOVE_CHAIN:
		stage_7_scene_move_chain();
		return;
	case STAGE_7_SCENE_CHAIN_DONE:
		stage_7_scene_chain_done();
		return;
	}
}

/* Runs stage 7's closing scene by its state: the family leaves Channel 6 aboard the Krusty Toys
   helicopter; after 128 frames a player's button skips it. */
void stage_7_end(void)
{
	if (check_skip(128))
	{
		clear_objects();
		game.scene_running = 0;
		return;
	}
	game.gauges_shown = false;
	switch (game.scene_state)
	{
	case STAGE_7_END_SET_UP:
		stage_7_end_set_up();
		return;
	case STAGE_7_END_SHOW:
		stage_7_end_show();
		return;
	case STAGE_7_END_BOARD:
		stage_7_end_board();
		return;
	case STAGE_7_END_TAKE_OFF:
		stage_7_end_take_off();
		return;
	case STAGE_7_END_SLOW_DOWN:
		stage_7_end_slow_down();
		return;
	case STAGE_7_END_FINISH:
		stage_7_end_finish();
		return;
	}
	unreachable();
}

/* Runs the scene after stage 8's last boss by its state: the family gets Maggie back. */
void stage_8_end(void)
{
	game.gauges_shown = false;
	switch (game.scene_state)
	{
	case STAGE_8_END_SET_UP:
		stage_8_end_set_up();
		return;
	case STAGE_8_END_SHOW:
		stage_8_end_show();
		return;
	case STAGE_8_END_HOLD:
		stage_8_end_hold();
		return;
	case STAGE_8_END_SWITCH_VIEW:
		stage_8_end_switch_view();
		return;
	case STAGE_8_END_SHOW_RUBBLE:
		stage_8_end_show_rubble();
		return;
	case STAGE_8_END_REUNION:
		stage_8_end_reunion();
		return;
	case STAGE_8_END_RUN_FAMILY:
		stage_8_end_run_family();
		return;
	case STAGE_8_END_FINISH:
		stage_8_end_finish();
		return;
	}
}

/* Draws the dream's wave once: each line of layer A's x scroll swung by a sine of 64. */
void dream_wave_draw(void)
{
	game.dream_wave_line = 0;
	uint16_t line = 0;
	do
	{
		uint16_t wave_value = wave_sine((game.dream_wave_line + game.dream_wave_phase) * 2, 64);

		set_line_scroll(line, wave_value + 0x196);
		line++;
	} while (--game.dream_wave_line != 0);
}

/* Runs stage 8's opening scene by its state: the family comes down into the power plant; after 128
   frames a player's button skips it. */
void stage_8_start(void)
{
	if (check_skip(128))
	{
		stage_8_start_finish();
		return;
	}
	game.gauges_shown = false;
	switch (game.scene_state)
	{
	case STAGE_8_START_SET_UP:
		stage_8_start_set_up();
		return;
	case STAGE_8_START_SHOW:
		stage_8_start_show();
		return;
	case STAGE_8_START_DESCEND:
		stage_8_start_descend();
		return;
	case STAGE_8_START_STOP:
		stage_8_start_stop();
		return;
	case STAGE_8_START_LANDING:
		stage_8_start_landing();
		return;
	case STAGE_8_START_RUN_OFF:
		stage_8_start_run_off();
		return;
	case STAGE_8_START_WAIT_END:
		stage_8_start_wait_end();
		return;
	}
}

/* Runs the first part of stage 6's closing scene by its state: a long palette effect. */
void stage_6_end(void)
{
	switch (game.scene_state)
	{
	case STAGE_6_END_START:
		stage_6_end_start();
		return;
	case STAGE_6_END_EFFECT:
		stage_6_end_effect();
		return;
	case STAGE_6_END_FINISH:
		stage_6_end_finish();
		return;
	}
}

/* Runs the second part of stage 6's closing scene by its state: back in the gorge, the dream's wave
   fades away; after 96 frames a player's button skips it. */
void stage_6_wake(void)
{
	if (check_skip(96))
	{
		game.scene_running = 0;
		return;
	}
	game.gauges_shown = false;
	switch (game.scene_state)
	{
	case STAGE_6_WAKE_SET_UP:
		stage_6_wake_set_up();
		return;
	case STAGE_6_WAKE_SHOW_PLAYERS:
		stage_6_wake_show_players();
		return;
	case STAGE_6_WAKE_START:
		stage_6_wake_start();
		return;
	case STAGE_6_WAKE_WAVE:
		stage_6_wake_wave();
		return;
	}
}

/* Stage 1's closing scene: sets a 128-frame wait. */
void stage_1_end_start(void)
{
	game.scene_second_wait = 128;
	game.scene_state++;
}

/* Puts a part of the police car, the car itself or a door, in stage 1's closing scene. */
static void police_car_place_part(struct object *part, uint8_t animation, int16_t place_y, int16_t place_z)
{
	part->flags = OBJECT_SHOWN;
	part->type = 0;
	part->kind = KIND_STAGE_SCENERY;
	part->animation = animation;
	part->attributes = OBJECT_PRIORITY_2;
	part->x = 224;
	part->y = place_y;
	part->z = place_z;
}

/* Stage 1's closing scene: after the wait, the area clear tune and the police car with its two doors. */
void stage_1_end_put_police_car(void)
{
	if (--game.scene_second_wait != 0)
		return;
	queue_sound_unless_attract(SONG_AREA_CLEAR);
	uint8_t list_number = 2;
	struct object *car;
	take_free_object(&car, list_number);
	game.police_car_part_1 = car;
	police_car_place_part(car, ANIMATION_RESTART | 19, 256, -240);
	take_free_object(&car, list_number);
	game.police_car_part_2 = car;
	police_car_place_part(car, ANIMATION_RESTART | 18, 256, -144);
	struct object *car_part;
	take_free_object(&car_part, list_number);
	game.police_car_part_3 = car_part;
	police_car_place_part(car_part, ANIMATION_RESTART | 33, 254, -240);
	game.scene_second_wait = 224;
	game.scene_state++;
}

/* Stage 1's closing scene: after the wait, a tune, and the police car and its doors start moving up the
   screen. */
void stage_1_end_move_police_car(void)
{
	if (--game.scene_second_wait != 0)
		return;
	queue_sound_unless_attract(SONG_AFTER_STAGES_1_AND_5);
	game.police_car_part_1->z_speed = PIXELS(1);
	game.police_car_part_2->z_speed = PIXELS(1);
	game.police_car_part_3->z_speed = PIXELS(1);
	game.scene_second_wait = 256;
	game.scene_state++;
}

/* Stage 1's closing scene: when the wait is over, sets a 192-frame wait for the car's sound. */
void stage_1_end_wait(void)
{
	if (--game.scene_second_wait == 0)
	{
		game.scene_second_wait = 192;
		game.scene_state++;
	}
}

/* Stage 1's closing scene: the car's sound every 16 frames while it is low on the screen; when the time
   is up the scene is over. */
void stage_1_end_car_sound(void)
{
	if (!(game.frame_count & 0xF))
	{
		if (game.police_car_part_1->z <= 176)
			queue_sound(SOUND_CAR);
	}
	if (--game.scene_second_wait == 0)
		game.scene_running = 0;
}

/* The end of a scene's setup: the scroll at its start, no objects and no sprites. */
void scene_empty_screen(void)
{
	set_scroll_x(-16);
	set_scroll_y(0);
	clear_objects();
	clear_sprites();
	game.scene_state++;
}

/* A scripted scene: loads its colours and clears the screen, the objects and the sprites. */
void scene_clear(void)
{
	request_palette_sets(8, 0x80);
	request_palette_sets(0xE, 0x89);
	queue_job(0, 0);
	scene_empty_screen();
}

/* Stage 2's closing scene: its music, Krustyland's third area and Smithers close up. */
void stage_2_end_set_up(void)
{
	if (game.layer_clear_pending)
		return;
	queue_sound_unless_attract(SONG_AFTER_STAGE_2);
	blank_screen();
	game.map_scene = MAP_STAGE_2;
	game.map_area = 2;
	draw_layer_columns(0, 38);
	show_screen();
	struct object *jumper = scene_put_placement(NULL, 13);
	jumper->zoom_x = (NORMAL_SIZE * 3) / 4;
	jumper->zoom_y = (NORMAL_SIZE * 3) / 4;
	jumper->parameter = 4;
	jumper->stage_end_jumper.jumper_player = 4;
	jumper->stage_end_jumper.jump_wait = 1;
	game.scene_state++;
}

/* A stage's closing scene: the players jump off after Smithers, by the sub-state. */
void stage_end_jump_away(void)
{
	switch (game.scene_substate)
	{
	case STAGE_END_PUT_JUMPERS:
		stage_end_put_jumpers();
		return;
	case STAGE_END_RUN_JUMPERS:
		stage_end_run_jumpers();
		return;
	}
}

/* A stage's closing scene: puts each player who played the stage close up, each with a wait by its
   order. */
void stage_end_put_jumpers(void)
{
	uint8_t scene_player_bit = 1;
	uint8_t jumper_order = 0;

	for (uint8_t scene_player = 0; scene_player < 4; scene_player++)
	{
		if (game.players_present & scene_player_bit)
		{
			struct object *jumper = scene_put_placement(NULL, scene_player);

			jumper->stage_end_jumper.jumper_player = scene_player;
			jumper->zoom_x = (NORMAL_SIZE * 3) / 4;
			jumper->zoom_y = (NORMAL_SIZE * 3) / 4;
			jumper->parameter = jumper_order;
			jumper->stage_end_jumper.jump_wait = stage_end_exit_waits[jumper->parameter];
			jumper_order++;
		}
		scene_player_bit <<= 1;
	}
	game.scene_wait = 176;
	if (game.scene == SCENE_STAGE_5)
		game.scene_wait = 320;
	game.scene_substate++;
}

/* A stage's closing scene: runs the jumping objects until the time is up, then clears them. */
void stage_end_run_jumpers(void)
{
	if (--game.scene_wait == 0)
	{
		clear_layer_b();
		clear_objects();
		game.scene_state++;
		game.scene_substate = 0;
		return;
	}
	struct object *object = &game.objects[8];
	for (uint8_t jumpers_to_run = 0; jumpers_to_run < 5; jumpers_to_run++)
	{
		if (object->flags != OBJECT_FREE)
		{
			switch (object->type)
			{
			case STAGE_END_JUMPER_WAIT:
				stage_end_jumper_wait(object);
				break;
			case STAGE_END_JUMPER_FLY:
				stage_end_jumper_fly(object);
				break;
			case STAGE_END_JUMPER_LAST_LEG:
				stage_end_jumper_last_leg(object);
				break;
			case STAGE_END_JUMPER_VANISH:
				stage_end_jumper_vanish(object);
				break;
			}
		}
		object = object + 1;
	}
}

/* A stage's closing scene: a jumper waits its turn, then jumps, with a shout if it is a player. */
void stage_end_jumper_wait(struct object *object)
{
	if (object->stage_end_jumper.jump_wait != 0)
	{
		object->stage_end_jumper.jump_wait--;
		return;
	}
	uint8_t player = object->stage_end_jumper.jumper_player;
	if (player != 4)
		queue_sound(player + 0x3F28);
	const struct exit_speed *exit_speed_record = &stage_end_exit_speeds[object->parameter];
	object->x_speed = exit_speed_record->x_speed;
	object->z_speed = exit_speed_record->z_speed;
	object->type++;
}

/* A stage's closing scene (stage 5's): on its second leg, once small enough, a jumper plays a sound and
   its last animation. */
void stage_end_jumper_last_leg(struct object *object)
{
	if (object->stage_end_jumper.legs_flown == 0 || object->zoom_x < NORMAL_SIZE * 2)
	{
		stage_end_jumper_fly(object);
		return;
	}
	queue_sound(SOUND_PLAYERS_LEAP_AWAY);
	object->animation = ANIMATION_RESTART | 28;
	object->zoom_x = NORMAL_SIZE;
	object->zoom_y = NORMAL_SIZE;
	object->type++;
}

/* A stage's closing scene: a jumper flies off into the distance, shrinking; at the smallest it shows
   again at normal size with its next animation. */
void stage_end_jumper_fly(struct object *object)
{
	uint8_t old_zoom = object->zoom_x;

	object->zoom_x = old_zoom + 2;
	object->zoom_y = object->zoom_x;
	if (old_zoom + 2 > 0xFF)
	{
		object->animation = 0x98 + object->stage_end_jumper.jumper_player;
		if (object->stage_end_jumper.jumper_player == 4)
			object->animation = ANIMATION_RESTART | 14;
		object->zoom_x = NORMAL_SIZE;
		object->zoom_y = NORMAL_SIZE;
		object->stage_end_jumper.legs_flown++;
		if (game.scene == SCENE_STAGE_5)
			object->type++;
	}
	object->flags |= OBJECT_ZOOMED;
	uint16_t x_speed = object->x_speed;
	int16_t speed = x_speed - PIXELS(1) / 32;
	if (x_speed < PIXELS(1) / 32)
		speed = 0;
	object->x_speed = speed;
	speed = object->z_speed + PIXELS(11) / 128;
	if (speed >= -PIXELS(1) / 16)
		speed = -PIXELS(1) / 16;
	object->z_speed = speed;
}

/* A stage's closing scene: a jumper is gone when its animation ends. */
void stage_end_jumper_vanish(struct object *object)
{
	if (object->animation_flags & ANIMATION_ENDED)
		object->flags = OBJECT_FREE;
}

/* Stage 2's closing scene: draws Krustyland's area 3. */
void stage_2_end_show_area_3(void)
{
	game.map_area = 3;
	blank_screen();
	draw_layer_columns(0, 38);
	show_screen();
	game.scene_state++;
}

/* Stage 2's closing scene: puts the players, each with its voice. */
void stage_2_end_put_players(void)
{
	uint8_t scene_player_bit = 1;

	for (uint8_t scene_player = 0; scene_player != 4; scene_player++)
	{
		if (game.players_present & scene_player_bit)
		{
			scene_put_placement(NULL, scene_player + 4);
			queue_sound(scene_player + 0x3F28);
		}
		scene_player_bit <<= 1;
	}
	game.scene_wait = 128;
	game.scene_state++;
}

/* Stage 2's closing scene: the view goes down 16 pixels a frame while the players sway from side to
   side; then the colours fade (in stage 5's step the objects are cleared instead). */
void stage_2_end_players_sway(void)
{
	if (--game.scene_wait == 0)
	{
		game.scene_state++;
		if (game.game_step == STEP_STAGE_5)
		{
			clear_objects();
			return;
		}
		request_palette_fade(PALETTE_REQUEST_DARKEN, 0x1E, 224);
		game.scene_wait = 256;
		return;
	}
	game.layer_a_scroll_y += 16;
	struct object *object = &game.objects[11];
	uint8_t scene_player_bit = 1;
	for (uint8_t scene_player = 0; scene_player < 4; scene_player++)
	{
		if (game.players_present & scene_player_bit)
		{
			if ((32 * (scene_player + 1) + game.frame_count) & 0x40)
				object->x_speed = -PIXELS(1) / 2;
			else
				object->x_speed = PIXELS(1) / 2;
		}
		object = object - 1;
		scene_player_bit <<= 1;
	}
}

/* A scripted scene: is over, and the objects are cleared. */
void scene_end(void)
{
	game.scene_running = 0;
	clear_objects();
}

/* Stage 5's closing scene: a sound and its music, two palette effects, the gorge's second area and an
   object of the Moe's and gorge scenery. */
void stage_5_end_set_up(void)
{
	if (game.layer_clear_pending)
		return;
	queue_sound(SOUND_STAGE_5_END);
	queue_sound_unless_attract(SONG_AFTER_STAGE_5);
	game.scene_palette_effect = request_palette_effect(16);
	game.scene_second_palette_effect = request_palette_effect(17);
	show_map_screen(MAP_STAGE_5, 1, 38);
	scene_put_placement(NULL, 8);
	game.scene_state++;
}

/* Stage 5's closing scene: stops its palette effects and shows the players. */
void stage_5_end_show_players(void)
{
	game.scene_palette_effect->kind = 0;
	game.scene_second_palette_effect->kind = 0;
	stage_end_show_players();
}

/* A stage's closing scene: two palette effects, the gorge's area 3 and the players who played, the
   absent players' places blanked. */
void stage_end_show_players(void)
{
	game.scene_palette_effect = request_palette_effect(18);
	game.scene_second_palette_effect = request_palette_effect(19);
	game.map_area = 3;
	set_scroll_x(-16);
	if (game_rules.later_fixes)
		game.layer_a_scroll_x = 0;
	set_scroll_y(0);
	blank_screen();
	draw_layer_columns(0, 64);
	draw_layer_columns(1, 38);
	uint8_t shown_player_bit = 1;
	for (uint8_t shown_player = 0; shown_player != 4; shown_player++)
	{
		if (game.players_present & shown_player_bit)
		{
			struct object *object = scene_put_placement(NULL, shown_player + 9);

			object->attributes = OBJECT_PRIORITY_2;
		}
		else
			blank_absent_player(shown_player, 0);
		shown_player_bit <<= 1;
	}
	show_screen();
	game.scene_wait = 64;
	game.scene_state++;
}

/* Stage 5's closing scene: stops the palette effects and fades the colours. */
void stage_5_end_fade(void)
{
	if (--game.scene_wait != 0)
		return;
	game.scene_palette_effect->kind = 0;
	game.scene_second_palette_effect->kind = 0;
	request_palette_fade(PALETTE_REQUEST_DARKEN, 0x1E, 224);
	game.scene_wait = 224;
	game.scene_state++;
}

/* Stage 5's closing scene: the dream's wave runs while the colours fade; then it is over and the objects
   and sprites are cleared. */
void stage_5_end_finish(void)
{
	if (--game.scene_wait == 0)
	{
		game.scene_running = 0;
		clear_objects();
		clear_sprites();
		return;
	}
	switch (game.dream_wave_step)
	{
	case DREAM_WAVE_START:
		dream_wave_start();
		return;
	case DREAM_WAVE_GROW:
		dream_wave_grow();
		return;
	case DREAM_WAVE_KEEP:
		dream_wave_keep();
		return;
	}
}

/* Stage 6's closing scene: sets a 128-frame wait. */
void stage_6_end_start(void)
{
	game.scene_countdown = 128;
	game.scene_state++;
}

/* Stage 6's closing scene: after the wait, a palette effect and the music that follows the stage, for
   512 frames. */
void stage_6_end_effect(void)
{
	if (--game.scene_countdown != 0)
		return;
	game.scene_palette_effect = request_palette_fade(PALETTE_REQUEST_BRIGHTEN, 0xE, 255);
	if (!game_rules.vital_bonus)
		queue_sound(SONG_AFTER_STAGE_6);
	game.scene_wait = game_rules.vital_bonus ? 432 : 512;
	game.scene_state++;
}

/* Stage 6's closing scene, first part: stops the effect and is over. */
void stage_6_end_finish(void)
{
	if (--game.scene_wait == 0)
	{
		game.scene_palette_effect->kind = 0;
		clear_scene_variables();
		game.scene_running = 0;
	}
}

/* Stage 6's closing scene, second part: back to the gorge's area 1, the screen cleared. */
void stage_6_wake_set_up(void)
{
	game.map_scene = MAP_STAGE_5;
	game.map_area = 1;
	set_area_tile_banks();
	scene_clear();
}

/* Stage 6's closing scene: once the screen is clear, shows the players in the gorge. */
void stage_6_wake_show_players(void)
{
	if (!game.layer_clear_pending)
		stage_end_show_players();
}

/* Stage 6's closing scene: sets 192 frames for the wave. */
void stage_6_wake_start(void)
{
	game.scene_wait = 192;
	game.scene_state++;
}

/* Stage 6's closing scene: runs the dream's wave for 192 frames, then it is over. */
void stage_6_wake_wave(void)
{
	dream_wave_fade_out();
	if (--game.scene_wait == 0)
		game.scene_running = 0;
}

/* The scene after bonus 2: its colours and the layers' places, the screen cleared. */
void post_bonus_2_scene_set_up(void)
{
	request_palette_sets(0xE, 140);
	queue_job(0, 0);
	game.layer_a_scroll_x = 16;
	game.layer_b_scroll_x = -16;
	game.layer_a_scroll_y = 288;
	game.layer_b_scroll_y = 0;
	clear_objects();
	clear_sprites();
	game.scene_state++;
}

/* The scene after bonus 2: its music and bonus 2's third area with the Krusty Toys helicopter, the
   absent players' places blanked. */
void post_bonus_2_scene_show(void)
{
	if (game.layer_clear_pending)
		return;
	queue_sound_unless_attract(SONG_AFTER_BONUS_2);
	scene_put_placement(NULL, 19);
	blank_screen();
	game.map_scene = MAP_BONUS_2;
	game.map_area = 2;
	set_area_tile_banks();
	draw_layer_columns(0, 38);
	draw_layer_columns(1, 38);
	uint8_t shown_player_bit = 1;
	for (uint8_t shown_player = 0; shown_player != 4; shown_player++)
	{
		if (!(game.players_present & shown_player_bit))
			blank_absent_player(shown_player, 1);
		shown_player_bit <<= 1;
	}
	show_screen();
	game.scene_wait = 128;
	game.scene_state++;
}

/* The scene after bonus 2: waits 128 frames and lets the layers move. */
void post_bonus_2_scene_wait(void)
{
	if (--game.scene_wait == 0)
	{
		game.layer_a_offset_y = 0;
		game.layer_rows_on = 1;
		game.layer_a_edges_on = 1;
		game.draw_all_layer_edges = true;
		game.scene_state++;
	}
}

/* The scene after bonus 2: the two layers part as the view moves, the helicopter going with it. */
void post_bonus_2_scene_pan(void)
{
	uint32_t moved_layer_a_y = PIXELS(game.layer_a_scroll_y) + game.layer_a_scroll_y_fraction - PIXELS(1) / 2;

	game.layer_a_scroll_y = moved_layer_a_y >> 8;
	game.layer_a_scroll_y_fraction = moved_layer_a_y;
	uint32_t moved_layer_b_y = PIXELS(game.layer_b_scroll_y) + game.layer_b_scroll_y_fraction + PIXELS(1) / 4;
	game.layer_b_scroll_y = moved_layer_b_y >> 8;
	game.layer_b_scroll_y_fraction = moved_layer_b_y;
	game.objects[8].y_speed = -PIXELS(1) / 2;
	int16_t layer_b_y = moved_layer_b_y >> 8;
	if (layer_b_y >= 32)
	{
		game.objects[8].y_speed = 0;
		game.scene_wait = 96;
		game.scene_state++;
	}
}

/* The scene after bonus 2: after 96 frames, it is over. */
void post_bonus_2_scene_finish(void)
{
	if (--game.scene_wait == 0)
		game.scene_running = 0;
}
