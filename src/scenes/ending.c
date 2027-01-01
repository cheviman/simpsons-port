/**
 *    Name:        scenes/ending.c
 *    Description: the ending
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    01-01-2027
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (Konami, 1991), decompiled into C by tools/decompile.py with the names of
 *    symbols.txt.
 */
#include "game.h"

/* Runs the ending by the scene's state: the family, the staff roll and the last fade; after 192 frames a
   player's button skips it. */
void ending(void)
{
	if (check_skip(192))
	{
		clear_objects();
		game.scene_running = 0;
		return;
	}
	game.gauges_shown = false;
	switch (game.scene_state)
	{
	case ENDING_SET_UP:
		ending_set_up();
		return;
	case ENDING_SHOW_FAMILY:
		ending_show_family();
		return;
	case ENDING_ROLL_CREDITS:
		ending_roll_credits();
		return;
	case ENDING_TOSS:
		ending_toss();
		return;
	case ENDING_CATCH:
		ending_catch();
		return;
	case ENDING_FADE_START:
		ending_fade_start();
		return;
	case ENDING_FADE:
		ending_fade();
		return;
	}
}

/* The ending: clears the screen and loads its colours. */
void ending_set_up(void)
{
	queue_job(0, 0);
	request_palette_sets(0xF, 144);
	request_palette_effect(58);
	set_scroll_x(-16);
	set_scroll_y(0);
	clear_objects();
	clear_sprites();
	reserve_objects_for_sprites(&game.objects[14], 8);
	game.staff_roll_line = 0;
	game.scene_state++;
}

/* Draws an area of a scene's map on both layers, so many columns wide, and shows the screen. */
void show_map_screen(uint8_t map_scene, uint8_t area, uint8_t columns)
{
	blank_screen();
	game.map_scene = map_scene;
	game.map_area = area;
	set_area_tile_banks();
	draw_layer_columns(0, columns);
	draw_layer_columns(1, columns);
	show_screen();
}

/* The ending: draws its background and puts the family. */
void ending_show_family(void)
{
	if (game.layer_clear_pending)
		return;
	show_map_screen(MAP_ENDING, 0, 38);
	ending_put_placement(0);
	struct object *object = ending_put_placement(1);
	object->zoom_x = NORMAL_SIZE;
	object->zoom_y = NORMAL_SIZE;
	game.scene_state++;
}

/* The ending: rolls the staff and moves the family through its animations while the picture rises on the
   screen; then the next pose. */
void ending_roll_credits(void)
{
	ending_staff_roll();
	ending_family_animations();
	if (!ending_scroll_up())
		return;
	ending_put_placement(4);
	game.scene_state++;
}

/* The ending: runs the staff roll and, on the family's cue, tosses something small up with a sound. */
void ending_toss(void)
{
	ending_staff_roll();
	game.objects[9].animation_flags = ANIMATION_HELD;
	if (!(game.objects[8].animation_flags & ANIMATION_MARK))
		return;
	queue_sound(SOUND_RISE);
	struct object *object = ending_put_placement(5);
	object->y -= 2;
	object->x_speed = -PIXELS(1) / 16;
	object->z_speed = PIXELS(15) / 8;
	object->zoom_x = NORMAL_SIZE;
	object->zoom_y = NORMAL_SIZE;
	game.scene_state++;
}

/* The ending: the tossed object rises while the family's pose plays out. */
void ending_catch(void)
{
	ending_staff_roll();
	ending_tossed_rise();
	game.objects[9].animation_flags = ANIMATION_HELD;
	if (!(game.objects[8].animation_flags & ANIMATION_ENDED))
		return;
	game.scene_state++;
}

/* The ending: the family floats away while the tossed object finishes; once it is gone, the colours
   start to fade. */
void ending_fade_start(void)
{
	game.objects[9].animation_flags = ANIMATION_HELD;
	ending_staff_roll();
	if (ending_tossed_rise())
	{
		request_palette_fade(PALETTE_REQUEST_DARKEN, 4, 64);
		request_palette_fade(PALETTE_REQUEST_DARKEN, 8, 64);
		request_palette_fade(PALETTE_REQUEST_DARKEN, 2, 32);
		game.scene_wait = 384;
		game.scene_state++;
		return;
	}
	ending_family_float();
}

/* The ending: the family floats away while the colours fade; then the ending is over. */
void ending_fade(void)
{
	game.objects[9].animation_flags = ANIMATION_HELD;
	ending_family_float();
	if (--game.scene_wait == 0)
	{
		clear_objects();
		game.scene_running = 0;
		return;
	}
	if (game.scene_wait == 128)
	{
		request_palette_effect(72);
	}
}

/* The ending: raises the picture a pixel every 104 frames, 27 at most; true once it is there. */
bool ending_scroll_up(void)
{
	if (game.ending_scroll_wait == 104)
	{
		game.ending_scroll_wait = 0;
		if (game.layer_a_scroll_y == 27)
			return true;
		game.layer_a_scroll_y++;
	}
	game.ending_scroll_wait++;
	return false;
}

/* The ending: every 160 frames, replaces the staff roll's title and name with the next ones. */
void ending_staff_roll(void)
{
	if (game.staff_roll_wait != 0)
	{
		game.staff_roll_wait--;
		return;
	}
	erase_big_text(staff_roll_names[game.staff_roll_line]);
	erase_text(staff_roll_titles[game.staff_roll_line]);
	game.staff_roll_line++;
	print_big_text(staff_roll_names[game.staff_roll_line], 0x40);
	print_text(staff_roll_titles[game.staff_roll_line], 0);
	game.staff_roll_wait = 160;
}

/* The ending: after each wait of ending_family_waits, once the family's animation has ended, puts in the
   same one again (ending_placements record 2). */
void ending_family_animations(void)
{
	uint16_t wait = ending_family_waits[game.ending_family_step];

	if (wait == 0xFFFF)
		return;
	if (game.ending_family_frames < wait)
	{
		game.ending_family_frames++;
		return;
	}
	if (!(game.objects[8].animation_flags & ANIMATION_ENDED))
		return;
	ending_put_placement(2);
	game.ending_family_frames = 0;
	game.ending_family_step++;
}

/* The ending: the tossed object goes up and falls back, coming closer and growing through its animations
   until gone (true). */
bool ending_tossed_rise(void)
{
	struct object *object = &game.objects[10];

	game.objects[10].flags |= OBJECT_ZOOMED;
	game.objects[10].z_speed -= PIXELS(1) / 64;
	if (++game.objects[10].action != 3)
		return false;
	object->action = 0;
	uint8_t zoom = object->zoom_x - 1;
	if (zoom != (NORMAL_SIZE * 3) / 4)
	{
		object->zoom_x = zoom;
		object->zoom_y = zoom;
		return false;
	}
	if (object->animation == 7)
	{
		object->flags = OBJECT_FREE;
		return true;
	}
	object->animation++;
	object->zoom_x = (NORMAL_SIZE * 3) / 2;
	object->zoom_y = (NORMAL_SIZE * 3) / 2;
	return false;
}

/* The ending: the family floats up, slowly getting smaller. */
void ending_family_float(void)
{
	struct object *object = &game.objects[8];

	game.objects[8].flags |= OBJECT_ZOOMED;
	game.objects[8].z_speed = PIXELS(1) / 64;
	if (!(game.frame_count & 0xF))
	{
		object->zoom_x++;
		object->zoom_y++;
	}
}

/* Shows an object as its placement says: what it is, its animation and its place on the screen. Gives the
   object. */
struct object *show_placement(const struct placement *placement_record)
{
	struct object *object = &game.objects[placement_record->object];

	object->flags = OBJECT_SHOWN;
	object->kind = placement_record->kind;
	object->animation = placement_record->animation | ANIMATION_RESTART;
	object->x = placement_record->x;
	object->y = 128;
	object->z = placement_record->z;
	return object;
}

/* The ending: puts the given record of ending_placements and hands back its object. */
struct object *ending_put_placement(uint8_t record_number)
{
	return show_placement(&ending_placements[record_number]);
}

/* Step 16, the ending, by step_phase, the gauges hidden */
void step_ending(void)
{
	game.gauges_shown = false;
	switch (game.step_phase)
	{
	case ENDING_SETUP:
		ending_setup();
		return;
	case ENDING_RUN:
		ending_run();
		return;
	case ENDING_END:
		ending_end();
		return;
	}
}

/* Clears the sprites, the tile layers and the scene's variables for the ending */
void ending_setup(void)
{
	clear_sprites();
	clear_tile_layers();
	reset_for_stage();
	if (game_rules.longer_ending)
		ending_forget_players();
	game.step_phase++;
}

/* A frame of the ending (the family, the staff roll) until it clears scene_running; then queues the tile
   layers' clear and goes on to the next phase. */
void ending_run(void)
{
	game.scene_running = 1;
	ending();
	if (game.scene_running)
		return;
	if (game_rules.longer_ending)
	{
		clear_tile_layers();
		queue_sound_always(SONG_GAME_OVER);
		game.mode_phase = GAME_OVER_PHASE;
		game.game_step = 0;
		return;
	}
	game.gauges_shown = false;
	queue_job(0, 0);
	game.step_phase++;
}

/* Once the layers are clear, clears the objects and ends the game as after GAME OVER: the high scores
   checked */
void ending_end(void)
{
	game.gauges_shown = false;
	if (game.layer_clear_pending)
		return;
	clear_objects();
	game_finish();
}
