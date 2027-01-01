/**
 *    Name:        stages/title_cards.c
 *    Description: the stages' title cards
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    01-01-2027
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (Konami, 1991), decompiled into C by tools/decompile.py with the names of
 *    symbols.txt.
 */
#include "game.h"

/* A stage step's title card phase: the card of the scene's stage, or none for the stories' scenes, the
   cemetery and the attract's demo. */
void stage_title_card(void)
{
	game.gauges_shown = false;
	if (game.in_attract)
	{
		start_player_colour_cycles();
		title_card_forget_frames();
		game.step_phase++;
		return;
	}
	switch (game.scene)
	{
	case SCENE_STAGE_1:
		stage_1_title_card();
		return;
	case SCENE_STAGE_2:
		stage_2_title_card();
		return;
	case 2:
	case SCENE_CEMETERY:
	case 7:
	case 10:
		title_card_none();
		return;
	case SCENE_FOREST:
		stage_3_title_card();
		return;
	case SCENE_STAGE_4:
		stage_4_title_card();
		return;
	case SCENE_STAGE_5:
		stage_5_title_card();
		return;
	case SCENE_STAGE_6:
		stage_6_title_card();
		return;
	case SCENE_STAGE_7:
		stage_7_title_card();
		return;
	case SCENE_STAGE_8:
		stage_8_title_card();
		return;
	}
}

/* No title card: starts the players' colour cycles and ends the substep. */
void title_card_none(void)
{
	start_player_colour_cycles();
	title_card_forget_frames();
	game.step_phase++;
}

/* Shows stage 1's title card for 192 frames, or until a player presses a button after 64, running the
   step given by title_card_step. */
void stage_1_title_card(void)
{
	if (title_card_next_frame() == 192 || check_skip(64))
	{
		title_card_end();
		return;
	}
	switch (game.title_card_step)
	{
	case STAGE_1_TITLE_SOUND:
		stage_1_title_sound();
		return;
	case STAGE_1_TITLE_SHOW:
		stage_1_title_show();
		return;
	case TITLE_CARD_COUNT_FRAMES:
		title_card_count_frames();
		return;
	}
}

/* First step of stage 1's title card: queues its sound and readies the screen. */
void stage_1_title_sound(void)
{
	queue_sound(SOUND_STAGE_1_CARD);
	title_card_ready_screen();
}

/* First step of stage 8's title card: queues its sound and readies the screen. */
void stage_8_title_sound(void)
{
	queue_sound(SOUND_STAGE_8_CARD);
	title_card_ready_screen();
}

/* First step of stage 7's title card: queues its sound and readies the screen. */
void stage_7_title_sound(void)
{
	queue_sound(SOUND_STAGE_7_CARD);
	title_card_ready_screen();
}

/* Queues stage 5's title card sound and readies the screen. */
void stage_5_title_sound(void)
{
	queue_sound(SOUND_STAGE_5_CARD);
	title_card_ready_screen();
}

/* First step of stage 6's title card: queues its sound and readies the screen. */
void stage_6_title_sound(void)
{
	queue_sound(SOUND_STAGE_6_CARD);
	title_card_ready_screen();
}

/* Puts the layers and camera at x -16, y 0, queues the screen job that the next step waits for, and
   moves to the next title card step. */
void title_card_ready_screen(void)
{
	if (game_rules.vital_bonus)
		players_refill_health();
	set_scroll_x(-16);
	set_scroll_y(0);
	queue_job(0, 1);
	game.title_card_step++;
}

/* Once the screen is cleared, sets up stage 1's card, prints "STAGE 1 / DOWNTOWN SPRINGFIELD" and puts
   in its picture, sliding left, and the card's own object. */
void stage_1_title_show(void)
{
	if (game.layer_clear_pending)
		return;
	title_card_load_palettes();
	title_card_set_up_screen();
	print_text(stage_1_title_text, 0);
	struct object *object = title_card_put_picture(0);
	object->x_speed = -PIXELS(2);
	object = title_card_put_picture(9);
	object->attributes = 0;
	game.title_card_step++;
}

/* Queues stage 3's card sound at its picture's animation event, and counts the card's frames
   (title_card_count_frames). */
void stage_3_title_picture_sound(void)
{
	if (game.objects[8].animation_flags & ANIMATION_MARK)
		queue_sound(SOUND_STAGE_3_CARD);
	title_card_count_frames();
}

/* Queues stage 4's card sound at its picture's animation event, and counts the card's frames
   (title_card_count_frames). */
void stage_4_title_picture_sound(void)
{
	if (game.objects[8].animation_flags & ANIMATION_MARK)
		queue_sound(SOUND_STAGE_4_CARD);
	title_card_count_frames();
}

/* Queues stage 2's card sound at its picture's animation event, and counts the card's frames
   (title_card_count_frames). */
void stage_2_title_picture_sound(void)
{
	if (game.objects[8].animation_flags & ANIMATION_MARK)
		queue_sound(SOUND_SAXOPHONE_VOLLEY);
	title_card_count_frames();
}

/* The cards' last step: shows the screen and counts frames in the card object's action; after 64 flags
   its animation, and at 160 queues a sound. */
void title_card_count_frames(void)
{
	show_screen();
	struct object *object = &game.objects[9];
	uint8_t action = game.objects[9].action;
	if (action <= 64)
	{
		object->action++;
		return;
	}
	if (action == 160)
	{
		object->action++;
		queue_sound(SOUND_WAVE_OUT);
		return;
	}
	if (action >= 160)
		return;
	object->action++;
	object->animation_flags |= ANIMATION_HELD;
}

/* Shows stage 2's title card for 192 frames, or until a player presses a button after 64, running its
   current step. */
void stage_2_title_card(void)
{
	if (title_card_next_frame() == 192 || check_skip(64))
	{
		title_card_end();
		return;
	}
	switch (game.title_card_step)
	{
	case TITLE_CARD_READY_SCREEN:
		title_card_ready_screen();
		return;
	case STAGE_2_TITLE_SHOW:
		stage_2_title_show();
		return;
	case STAGE_2_TITLE_PICTURE_SOUND:
		stage_2_title_picture_sound();
		return;
	}
}

/* Sets up stage 2's card once the screen is cleared, prints "STAGE 2 / KRUSTYLAND" and puts in its
   picture and the card's own object. */
void stage_2_title_show(void)
{
	if (game.layer_clear_pending)
		return;
	title_card_load_palettes();
	title_card_set_up_screen();
	print_text(stage_2_title_text, 0);
	title_card_put_picture(1);
	struct object *object = title_card_put_picture(9);
	object->attributes = 0;
	game.title_card_step++;
}

/* Shows stage 3's title card for 192 frames, or until a player presses a button after 64, running its
   current step. */
void stage_3_title_card(void)
{
	if (title_card_next_frame() == 192 || check_skip(64))
	{
		title_card_end();
		return;
	}
	switch (game.title_card_step)
	{
	case STAGE_3_TITLE_READY_SCREEN:
		stage_3_title_ready_screen();
		return;
	case STAGE_3_TITLE_SHOW:
		stage_3_title_show();
		return;
	case STAGE_3_TITLE_PICTURE_SOUND:
		stage_3_title_picture_sound();
		return;
	}
}

/* Stage 3's card, first step: readies the screen with layer A's y scroll at 32. */
void stage_3_title_ready_screen(void)
{
	title_card_ready_screen();
	game.layer_a_scroll_y = 32;
}

/* Sets up stage 3's card over the forest drawn on layer A, prints "STAGE 3 / SPRINGFIELD / DISCOUNT
   CEMETERY" and puts in its picture and the card's own object. */
void stage_3_title_show(void)
{
	if (game.layer_clear_pending)
		return;
	title_card_load_palettes();
	title_card_set_up_screen();
	game.map_scene = MAP_FOREST;
	game.map_area = 1;
	set_area_tile_banks();
	draw_layer_columns(0, 44);
	print_text(stage_3_title_text, 0);
	title_card_put_picture(2);
	struct object *object = title_card_put_picture(9);
	object->attributes = 0;
	game.title_card_step++;
}

/* Shows stage 4's title card for 192 frames, or until a player presses a button after 64, running its
   current step. */
void stage_4_title_card(void)
{
	if (title_card_next_frame() == 192 || check_skip(64))
	{
		title_card_end();
		return;
	}
	switch (game.title_card_step)
	{
	case TITLE_CARD_READY_SCREEN:
		title_card_ready_screen();
		return;
	case STAGE_4_TITLE_SHOW:
		stage_4_title_show();
		return;
	case STAGE_4_TITLE_PICTURE_SOUND:
		stage_4_title_picture_sound();
		return;
	}
}

/* Sets up stage 4's card once the screen is cleared, prints "STAGE 4 / MOE'S TAVERN" and puts in its
   picture and the card's own object. */
void stage_4_title_show(void)
{
	if (game.layer_clear_pending)
		return;
	title_card_load_palettes();
	title_card_set_up_screen();
	print_text(stage_4_title_text, 0);
	title_card_put_picture(3);
	struct object *object = title_card_put_picture(9);
	object->attributes = 0;
	game.title_card_step++;
}

/* Shows stage 5's title card for 192 frames, or until a player presses a button after 64, running its
   current step. */
void stage_5_title_card(void)
{
	if (title_card_next_frame() == 192 || check_skip(64))
	{
		title_card_end();
		return;
	}
	switch (game.title_card_step)
	{
	case STAGE_5_TITLE_READY_SCREEN:
		stage_5_title_ready_screen();
		return;
	case STAGE_5_TITLE_SHOW:
		stage_5_title_show();
		return;
	case TITLE_CARD_COUNT_FRAMES:
		title_card_count_frames();
		return;
	}
}

/* Stage 5's card, first step: queues its sound and readies the screen with layer A's y scroll at 40. */
void stage_5_title_ready_screen(void)
{
	stage_5_title_sound();
	game.layer_a_scroll_y = 40;
}

/* Sets up stage 5's card over the gorge drawn on layer A, prints "STAGE 5 / SPRINGFIELD BUTTE" and puts
   in its picture and the card's own object. */
void stage_5_title_show(void)
{
	if (game.layer_clear_pending)
		return;
	title_card_load_palettes();
	title_card_set_up_screen();
	game.map_scene = MAP_STAGE_5;
	game.map_area = 2;
	set_area_tile_banks();
	game.map_area = 4;
	draw_layer_columns(0, 44);
	print_text(stage_5_title_text, 0);
	title_card_put_picture(4);
	struct object *object = title_card_put_picture(9);
	object->attributes = 0;
	game.title_card_step++;
}

/* Shows stage 6's title card for 192 frames, or until a player presses a button after 64, running its
   current step. */
void stage_6_title_card(void)
{
	if (title_card_next_frame() == 192 || check_skip(64))
	{
		title_card_end();
		return;
	}
	switch (game.title_card_step)
	{
	case STAGE_6_TITLE_SOUND:
		stage_6_title_sound();
		return;
	case STAGE_6_TITLE_SHOW:
		stage_6_title_show();
		return;
	case TITLE_CARD_COUNT_FRAMES:
		title_card_count_frames();
		return;
	}
}

/* Sets up stage 6's card once the screen is cleared, prints "STAGE 6 / DREAMLAND" and puts in its
   picture and the card's own object. */
void stage_6_title_show(void)
{
	if (game.layer_clear_pending)
		return;
	title_card_load_palettes();
	title_card_set_up_screen();
	print_text(stage_6_title_text, 0);
	title_card_put_picture(5);
	struct object *object = title_card_put_picture(9);
	object->attributes = 0;
	game.title_card_step++;
}

/* Shows stage 7's title card for 192 frames, or until a player presses a button after 64, running its
   current step. */
void stage_7_title_card(void)
{
	if (title_card_next_frame() == 192 || check_skip(64))
	{
		title_card_end();
		return;
	}
	switch (game.title_card_step)
	{
	case STAGE_7_TITLE_SOUND:
		stage_7_title_sound();
		return;
	case STAGE_7_TITLE_SHOW:
		stage_7_title_show();
		return;
	case STAGE_7_TITLE_SECOND_PICTURE:
		stage_7_title_second_picture();
		return;
	case STAGE_7_TITLE_CARD_COUNT_FRAMES:
		title_card_count_frames();
		return;
	}
}

/* Sets up stage 7's card, prints "STAGE 7 / CHANNEL 6", puts in its first picture, sliding left and up,
   and the card's own object, and starts a 128-frame wait. */
void stage_7_title_show(void)
{
	title_card_load_palettes();
	title_card_set_up_screen();
	print_text(stage_7_title_text, 0);
	struct object *object = title_card_put_picture(6);
	object->y = 130;
	object->x_speed = -PIXELS(1);
	object->z_speed = PIXELS(1);
	object = title_card_put_picture(9);
	object->attributes = 0;
	if (game_rules.later_fixes)
		game.title_card.picture_wait = 128;
	else
		game.step_countdown = 128;
	game.title_card_step++;
}

/* Stops stage 7's first card picture at x 224 and height 70 and, when the 128-frame wait ends, puts in
   the second picture. */
void stage_7_title_second_picture(void)
{
	game.objects[9].animation_flags |= ANIMATION_HELD;
	show_screen();
	struct object *object = &game.objects[8];
	if (game.objects[8].x == 224)
		object->x_speed = 0;
	if (object->z == 70)
		object->z_speed = 0;
	uint8_t *picture_wait = game_rules.later_fixes ? &game.title_card.picture_wait : &game.step_countdown;
	if (--*picture_wait == 0)
	{
		struct object *picture = title_card_put_picture(7);

		picture->y = 130;
		game.title_card_step++;
	}
	title_card_count_frames();
}

/* Shows stage 8's title card for 192 frames, or until a player presses a button after 64, running its
   current step. */
void stage_8_title_card(void)
{
	if (title_card_next_frame() == 192 || check_skip(64))
	{
		title_card_end();
		return;
	}
	switch (game.title_card_step)
	{
	case STAGE_8_TITLE_SOUND:
		stage_8_title_sound();
		return;
	case STAGE_8_TITLE_SHOW:
		stage_8_title_show();
		return;
	case TITLE_CARD_COUNT_FRAMES:
		title_card_count_frames();
		return;
	}
}

/* Sets up stage 8's card, prints "STAGE 8 / SPRINGFIELD / NUCLEAR POWER PLANT" and puts in its picture
   and the card's own object. */
void stage_8_title_show(void)
{
	title_card_load_palettes();
	title_card_set_up_screen();
	print_text(stage_8_title_text, 0);
	title_card_put_picture(8);
	struct object *object = title_card_put_picture(9);
	object->attributes = 0;
	game.title_card_step++;
}

/* Ends a title card: stops the sound, loads the plain palettes, clears the text layer, layer A and all
   the objects, and moves to the next phase. */
void title_card_end(void)
{
	queue_sound(SOUND_STOP);
	request_palette_sets(8, 128);
	clear_text_layer();
	clear_layer_a();
	clear_objects();
	title_card_forget_frames();
	game.step_phase++;
}

/* Puts in entry record_number of stage_title_placements (0 to 8 a stage's picture, 9 the card's own
   object) and returns the object. */
struct object *title_card_put_picture(uint8_t record_number)
{
	struct object *object = show_placement(&stage_title_placements[record_number]);

	object->attributes = OBJECT_PRIORITY_2;
	return object;
}

/* Clears the text layer, takes MAP_HIGH_SCORES's area 0 (its tile banks), blanks the screen and draws it
   on layer B. */
void title_card_set_up_screen(void)
{
	clear_text_layer();
	game.map_scene = MAP_HIGH_SCORES;
	game.map_area = 0;
	set_area_tile_banks();
	blank_screen();
	draw_layer_columns(1, 44);
}

/* Loads the title card's palettes and starts the players' colour cycles. */
void title_card_load_palettes(void)
{
	request_palette_sets(0xF, 12);
	start_player_colour_cycles();
}

/* Starts palette effects 7-10, which cycle colour 5 of each player's sprite palette (32-35) through
   white and pinks. */
void start_player_colour_cycles(void)
{
	request_palette_effect(7);
	request_palette_effect(8);
	request_palette_effect(9);
	request_palette_effect(10);
}

/* Counts a frame of the title card: how many it has been up. The later program counts them apart from the step's own number. */
uint8_t title_card_next_frame(void)
{
	if (!game_rules.later_fixes)
		return ++game.step_subphase;
	return ++game.title_card.frames;
}

/* A title card's count back to 0. */
void title_card_forget_frames(void)
{
	if (game_rules.later_fixes)
		game.title_card.frames = 0;
	else
		game.step_subphase = 0;
}

/* Each player in the game starts the stage with its health full. */
void players_refill_health(void)
{
	for (uint8_t player = 0; player < 4; player++)
		if (game.players_playing & (1 << player))
			game.player_variables[player].kept_life = 40;
}
