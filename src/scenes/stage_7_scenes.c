/**
 *    Name:        scenes/stage_7_scenes.c
 *    Description: stage 7's two scripted scenes
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    01-01-2027
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (Konami, 1991), decompiled into C by tools/decompile.py with the names of
 *    symbols.txt.
 */
#include "game.h"

/* Stage 7's scene: puts four Krusty Toys helicopter objects at their places in the stage. */
void stage_7_scene_set_up(void)
{
	clear_child_objects();
	int16_t scene_x_offset = 2255 - game.camera_x;
	for (uint8_t record_number = 20; record_number < 24; record_number++)
	{
		struct object *object = scene_put_placement(NULL, record_number);

		object->x += scene_x_offset;
		object->z += game.camera_y;
		object->y = 216;
	}
	game.scene_state++;
}

/* Stage 7's scene: waits for the scroll to reach them, then plays a sound. */
void stage_7_scene_wait_scroll(void)
{
	int16_t camera_x = game.camera_x;

	if (camera_x < 2480)
		return;
	queue_sound(SOUND_LIFT);
	game.scene_state++;
}

/* Unused: would wait for the camera to scroll to a further point before the scene goes on. */
void unused_stage_7_scene_wait_far(void)
{
	int16_t camera_x = game.camera_x;

	if (camera_x >= 2639)
		game.scene_state++;
}

/* Stage 7's scene: waits for the stage's signal to go on. */
void stage_7_scene_wait_signal(void)
{
	if (game.stage_cue)
	{
		game.scene_wait = 0xFFFF;
		game.scene_state++;
	}
}

/* Stage 7's scene: the picture and the objects rise on the screen faster and faster, a row of tiles
   blanked as it goes; when the time is up, the scene's variables are cleared and it is over. */
void stage_7_scene_lift(void)
{
	if (--game.scene_wait == 0)
	{
		clear_scene_variables();
		clear_objects();
		game.scene_running = 0;
		return;
	}
	game.scene_layer_b_speed += PIXELS(1) / 128;
	uint32_t moved_layer_b_y = PIXELS(game.layer_b_scroll_y) + game.layer_b_scroll_y_fraction + game.scene_layer_b_speed;
	game.layer_b_scroll_y = moved_layer_b_y >> 8;
	game.layer_b_scroll_y_fraction = moved_layer_b_y;
	struct object *object = &game.objects[8];
	for (uint8_t lift_items_left = 4; lift_items_left != 0; lift_items_left--)
	{
		object->z_speed = game.scene_layer_b_speed;
		object = object + 1;
	}
	if (game.objects[10].z >= 143)
		game.objects[10].shadow_player = 1;
	erase_cells(LAYER_B, 0, game.layer_b_scroll_y / 8 + 28, LAYER_COLUMNS, 1);
}

/* Stage 7's scene, second track: waits for its signal from the stage. */
void stage_7_scene_wait_train(void)
{
	if (game.stage_cue_timer != 0)
		game.scene_substate++;
}

/* Stage 7's scene, second track: puts a ring of six linked pairs of objects and plays the tune that
   follows stage 7. */
void stage_7_scene_put_chain(void)
{
	game.chain_spacing = 0x808;
	struct object *slot = stage_7_scene_new_object();
	game.chain_lead_link = slot;
	game.chain_end_link = slot;
	struct object *chain_last_link = slot;
	for (uint8_t chain_links_left = 6; chain_links_left != 0; chain_links_left--)
	{
		chain_last_link->stage_7_link.next_link = stage_7_scene_put_link(slot, 40);
		chain_last_link = chain_last_link->stage_7_link.next_link;
		chain_last_link->stage_7_link.pair = stage_7_scene_put_link(stage_7_scene_new_object(), 41);
		slot = stage_7_scene_new_object();
	}
	chain_last_link->stage_7_link.next_link = game.chain_lead_link;
	queue_sound(SONG_AFTER_STAGE_7);
	game.scene_substate++;
}

/* Stops the chain's six links and the pair of each, and goes on with the scene. */
static void stage_7_scene_stop_chain(void)
{
	struct object *link = game.chain_lead_link;

	for (uint8_t chain_links_left = 6; chain_links_left != 0; chain_links_left--)
	{
		link->x_speed = 0;
		link->stage_7_link.pair->x_speed = 0;
		link = link->stage_7_link.next_link;
	}
	game.scene_substate++;
}

/* Stage 7's scene, second track: moves the chain along until it is in place, then stops it. */
void stage_7_scene_move_chain(void)
{
	uint16_t end_x = game.chain_end_link->x - 64 + game.camera_x;

	if (end_x == 2536)
	{
		stage_7_scene_stop_chain();
		return;
	}
	struct object *link = game.chain_lead_link;
	uint16_t next_link_x = link->x - 64 + game.camera_x - game.chain_spacing;
	if (next_link_x == 96)
	{
		if (++game.chain_links_moved == 6)
		{
			stage_7_scene_stop_chain();
			return;
		}
		link = link->stage_7_link.next_link;
		game.chain_lead_link = link;
	}
	link->x_speed = PIXELS(2);
	link->stage_7_link.pair->x_speed = PIXELS(2);
}

/* Stage 7's scene, second track: clears its signal. */
void stage_7_scene_chain_done(void)
{
	game.stage_cue_timer = 0;
}

/* Stage 7's scene: puts the given record of scene_placements as a link of the chain at the chain's
   start. */
struct object *stage_7_scene_put_link(struct object *new_object, uint8_t record_number)
{
	struct object *link = scene_put_placement(new_object, record_number);

	link->type = -12;
	link->x = 2056 - game.camera_x + 64;
	link->y = 144 + game.camera_y;
	return link;
}

/* Stage 7's scene: takes a free object from the first list, or else the second. */
struct object *stage_7_scene_new_object(void)
{
	struct object *free_slot;

	if (!take_free_object(&free_slot, 0))
		take_free_object(&free_slot, 1);
	return free_slot;
}

/* Stage 7's closing scene: stops the sound, loads its colours and clears the screen. */
void stage_7_end_set_up(void)
{
	queue_job(0, 0);
	queue_sound_always(0);
	queue_sound_always(0x7A00);
	request_palette_sets(0xC, 0x8C);
	scene_empty_screen();
}

/* Stage 7's closing scene: Channel 6's area 1 with its colours. */
void stage_7_end_show(void)
{
	if (game.layer_clear_pending)
		return;
	blank_screen();
	game.map_scene = MAP_STAGE_7;
	game.map_area = 1;
	set_area_tile_banks();
	draw_layer_columns(1, 38);
	show_screen();
	request_background_colour(0x7A53);
	game.scene_state++;
}

/* Stage 7's closing scene: puts the Krusty Toys helicopter moving off and the players who played aboard
   it. */
void stage_7_end_board(void)
{
	struct object *object = scene_put_placement(NULL, 24);

	object->x_speed = PIXELS(2);
	object->zoom_x = NORMAL_SIZE;
	object->zoom_y = NORMAL_SIZE;
	object->attributes = OBJECT_FACES_LEFT;
	uint8_t rider_bits = game.players_present;
	uint8_t record = 25;
	for (uint8_t scene_riders_left = 4; scene_riders_left != 0; scene_riders_left--)
	{
		if (rider_bits & 1)
		{
			object = scene_put_placement(NULL, record);
			object->zoom_x = NORMAL_SIZE;
			object->zoom_y = NORMAL_SIZE;
			object->attributes = OBJECT_FACES_LEFT;
		}
		record++;
		rider_bits >>= 1;
	}
	game.scene_wait = 240;
	game.scene_state++;
}

/* Stage 7's closing scene: the helicopter flies up into the distance with the players aboard, then
   crosses back far off, small. */
void stage_7_end_take_off(void)
{
	struct object *object = &game.objects[8];
	int16_t figure_x = game.objects[8].x;

	if (figure_x >= 224)
	{
		object->z_speed += PIXELS(1) / 64;
		if (!(game.frame_count & 3))
		{
			object->zoom_x++;
			object->zoom_y++;
		}
	}
	stage_7_end_zoom_riders();
	if (--game.scene_wait != 0)
	{
		stage_7_end_move_riders();
		return;
	}
	struct object *placed_object = scene_put_placement(NULL, 29);
	placed_object->x_speed = -PIXELS(1) / 2;
	placed_object->x_speed = -PIXELS(1) / 2;
	placed_object->z_speed = PIXELS(1) / 2;
	placed_object->flags |= OBJECT_ZOOMED;
	placed_object->attributes = 0;
	placed_object->zoom_x = NORMAL_SIZE * 3;
	placed_object->zoom_y = NORMAL_SIZE * 3;
	uint8_t rider_bits = game.players_present;
	uint8_t record = 30;
	for (uint8_t scene_riders_left = 4; scene_riders_left != 0; scene_riders_left--)
	{
		if (rider_bits & 1)
		{
			placed_object = scene_put_placement(NULL, record);
			placed_object->flags |= OBJECT_ZOOMED;
			placed_object->attributes = 0;
			placed_object->zoom_x = NORMAL_SIZE * 3;
			placed_object->zoom_y = NORMAL_SIZE * 3;
		}
		record++;
		rider_bits >>= 1;
	}
	game.objects[8].attributes = OBJECT_PRIORITY_2;
	game.objects[9].attributes = OBJECT_PRIORITY_2;
	game.objects[10].attributes = OBJECT_PRIORITY_2;
	game.objects[11].attributes = OBJECT_PRIORITY_2;
	game.objects[12].attributes = OBJECT_PRIORITY_2;
	game.scene_state++;
	stage_7_end_zoom_riders();
}

/* Stage 7's closing scene: the helicopter slows down until it is in place. */
void stage_7_end_slow_down(void)
{
	int16_t old_z_speed = game.objects[8].z_speed;
	int16_t z_speed = old_z_speed - 1;

	if (old_z_speed == 0)
		z_speed = 0;
	game.objects[8].z_speed = z_speed;
	int16_t figure_x = game.objects[8].x;
	if (figure_x > 304)
	{
		stage_7_end_zoom_riders();
		return;
	}
	game.scene_wait = 256;
	game.scene_state++;
	stage_7_end_finish();
}

/* Stage 7's closing scene: after its time, it is over and the objects are cleared. */
void stage_7_end_finish(void)
{
	game.objects[8].z_speed--;
	if (--game.scene_wait != 0)
	{
		stage_7_end_zoom_riders();
		return;
	}
	clear_objects();
	game.scene_running = 0;
}

/* Stage 7's closing scene: the helicopter and its riders are drawn zoomed, the riders moving with it. */
void stage_7_end_zoom_riders(void)
{
	struct object *object = &game.objects[8];

	for (uint8_t scene_objects_left = 5; scene_objects_left != 0; scene_objects_left--)
	{
		object->flags |= OBJECT_ZOOMED;
		object = object + 1;
	}
	stage_7_end_move_riders();
}

/* Stage 7's closing scene: the riders take the helicopter's speeds and size. */
void stage_7_end_move_riders(void)
{
	struct object *object = &game.objects[9];

	for (uint8_t scene_objects_left = 4; scene_objects_left != 0; scene_objects_left--)
	{
		object->x_speed = game.objects[8].x_speed;
		object->z_speed = game.objects[8].z_speed;
		object->zoom_x = game.objects[8].zoom_x;
		object->zoom_y = object->zoom_x;
		object = object + 1;
	}
}
