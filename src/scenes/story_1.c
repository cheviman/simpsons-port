/**
 *    Name:        scenes/story_1.c
 *    Description: story 1: the opening
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    01-01-2027
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (Konami, 1991), decompiled into C by tools/decompile.py with the names of
 *    symbols.txt.
 */
#include "game.h"

/* Story 1, the opening: runs its part; when a part has ended the next one starts. */
void story_1(void)
{
	switch (game.scene_state)
	{
	case STORY_1_SET_UP_STREET:
		story_1_set_up_street();
		break;
	case STORY_1_STREET:
		story_1_street();
		break;
	case STORY_1_REDRAW:
		story_1_redraw();
		break;
	case STORY_1_RISE:
		story_1_rise();
		break;
	case STORY_1_PAN:
		story_1_pan();
		break;
	case STORY_1_END:
		story_1_end();
		break;
	}
	if (game.scene_countdown == 0)
		return;
	game.scene_countdown = 0;
	game.scene_state++;
	game.scene_substate = 0;
}

/* Story 1's first part: draws the stage 1 street, sets its palettes, plays the game start tune and a
   sound, puts two objects and gives the street 176 frames. */
void story_1_set_up_street(void)
{
	set_scroll_x(0);
	set_scroll_y(16);
	request_palette_sets(0xE, 0x81);
	request_palette_sets(8, 5);
	queue_sound(SONG_GAME_START);
	queue_sound(SOUND_STREET_SCENERY);
	show_map_screen(MAP_STAGE_1, 0, 44);
	story_put_object(story_1_street_object_start_1);
	story_put_object(story_1_street_object_start_2);
	game.scene_short_wait = 176;
	game.scene_countdown++;
}

/* Story 1's street: the family walks in; Smithers runs in, drops something and runs off with two goons;
   a text shows. After 176 frames or a button: a new view with a palette effect, a text and a screen
   shake for 80 frames. */
void story_1_street(void)
{
	if (!check_skip(64))
	{
		if (--game.scene_short_wait != 0)
		{
			story_1_family();
			story_1_runners();
			story_1_text();
			story_1_dropped_object();
			return;
		}
	}
	request_palette_sets(0xF, 5);
	blank_screen();
	game.layer_a_scroll_x = -16;
	game.layer_a_scroll_y = 0;
	game.map_scene = MAP_STORY_1;
	game.map_area = 0;
	set_area_tile_banks();
	draw_layer_columns(0, 44);
	clear_layer_b();
	show_screen();
	game.skip_wait = 0;
	game.story_1_palette_effect = request_palette_effect(3);
	queue_sound(VOICE_HURT_HOMER);
	clear_objects();
	struct object *object = story_put_object(story_1_street_text_start);
	object->y_speed = PIXELS(3) / 2;
	game.screen_shake_on = 1;
	game.screen_shake_kind = 1;
	game.scene_short_wait = 80;
	game.scene_countdown++;
}

/* Story 1, after the street's new view's 80 frames (or a button): stops the palette effect, draws both
   layers at their new places and shows the text again. */
void story_1_redraw(void)
{
	if (!check_skip(64))
	{
		if (--game.scene_short_wait != 0)
			return;
	}
	game.story_1_palette_effect->kind = 0;
	game.layer_b_scroll_x = game_rules.later_fixes ? 0 : -16;
	game.layer_b_scroll_y = 0;
	game.map_area = 0;
	blank_screen();
	draw_layer_columns(1, 36);
	game.layer_b_scroll_x = 240;
	game.layer_a_scroll_x = 16;
	game.layer_a_scroll_y = 512;
	game.map_area = 1;
	draw_layer_columns(0, 44);
	show_screen();
	clear_objects();
	story_put_object(story_1_redraw_text_start);
	game.scene_countdown++;
}

/* Story 1's rising part: runs its current step; a button skips to the last part. */
void story_1_rise(void)
{
	if (check_skip(64))
	{
		game.scene_state++;
		story_1_last_view();
		return;
	}
	switch (game.scene_substate)
	{
	case STORY_1_RISE_START:
		story_1_rise_start();
		return;
	case STORY_1_RISE_SLOW_DOWN:
		story_1_rise_slow_down();
		return;
	case STORY_1_RISE_COAST:
		story_1_rise_coast();
		return;
	}
}

/* The first step of the rise: zeroes layer A's y offset, sets a scroll speed of minus 6 pixels a frame
   and plays a sound. */
void story_1_rise_start(void)
{
	game.layer_a_offset_y = 0;
	game.scene_layer_a_speed = -PIXELS(6);
	game.layer_a_edges_on = 1;
	game.layer_rows_on = 1;
	game.draw_all_layer_edges = true;
	queue_sound(SOUND_RISE);
	game.scene_substate++;
}

/* Its second step: layer A scrolls with the speed slowing down while the text rises; when the speed has
   run out, palette effect 4 and 152 frames more. */
void story_1_rise_slow_down(void)
{
	game.objects[14].z_speed = PIXELS(7) / 16;
	game.scene_layer_a_speed += PIXELS(5) / 128;
	if (game.scene_layer_a_speed < 0 || game.scene_layer_a_speed >= PIXELS(1))
	{
		story_1_scroll_layer_a();
		return;
	}
	request_palette_effect(4);
	game.scene_short_wait = 152;
	game.layer_a_offset_y = 224;
	game.scene_substate++;
}

/* Its third step: for 152 frames layer A scrolls the other way, the text sinking; then the part ends. */
void story_1_rise_coast(void)
{
	if (--game.scene_short_wait != 0)
	{
		game.scene_layer_a_speed += PIXELS(5) / 128;
		game.objects[14].z_speed = -PIXELS(3) / 8;
		story_1_scroll_layer_a();
		return;
	}
	game.layer_a_edges_on = 0;
	game.layer_rows_on = 0;
	game.draw_all_layer_edges = false;
	game.scene_short_wait = 24;
	game.scene_countdown++;
}

/* Moves layer A's y scroll by the story's scroll speed. */
void story_1_scroll_layer_a(void)
{
	uint32_t moved_layer_a_y = PIXELS(game.layer_a_scroll_y) + game.layer_a_scroll_y_fraction + game.scene_layer_a_speed;

	game.layer_a_scroll_y = moved_layer_a_y >> 8;
	game.layer_a_scroll_y_fraction = moved_layer_a_y;
}

/* Story 1's panning part: runs its current step. */
void story_1_pan(void)
{
	switch (game.scene_substate)
	{
	case STORY_1_PAN_RIGHT:
		story_1_pan_right();
		return;
	case STORY_1_PAN_WAIT:
		story_1_pan_wait();
		return;
	}
}

/* The first step of the pan: layer B scrolls 10 pixels a frame; when the wait ends, a text shows with a
   sound, for 64 frames. */
void story_1_pan_right(void)
{
	if (--game.scene_short_wait != 0)
	{
		uint32_t moved_layer_b_x = PIXELS(game.layer_b_scroll_x) + game.layer_b_scroll_x_fraction + PIXELS(10);

		game.layer_b_scroll_x = moved_layer_b_x >> 8;
		game.layer_b_scroll_x_fraction = moved_layer_b_x;
		return;
	}
	struct object *object = story_put_object(story_1_pan_text_start);
	object->z_speed = 0;
	queue_sound(SOUND_LETTER_TAKEN);
	game.scene_short_wait = 64;
	game.scene_substate++;
}

/* Its second step: waits, then redraws for the last part. */
void story_1_pan_wait(void)
{
	if (--game.scene_short_wait == 0)
		story_1_last_view();
}

/* Draws both layers at the same new x position and shows the last text; the part ends. */
void story_1_last_view(void)
{
	game.layer_a_scroll_x = 272;
	game.layer_a_scroll_y = 0;
	game.layer_b_scroll_x = 272;
	game.layer_b_scroll_y = 0;
	blank_screen();
	game.map_area = 0;
	draw_layer_columns(0, 44);
	draw_layer_columns(1, 44);
	show_screen();
	clear_objects();
	story_put_object(story_1_last_view_text_start);
	game.scene_countdown++;
}

/* Story 1's last part: runs its current step; a button ends the story. */
void story_1_end(void)
{
	if (check_skip(64))
	{
		game.scene_running = 0;
		clear_objects();
		game.scene_countdown++;
		return;
	}
	switch (game.scene_substate)
	{
	case STORY_1_END_START:
		story_1_end_start();
		return;
	case STORY_1_END_SOUNDS:
		story_1_end_sounds();
		return;
	case STORY_1_HIDE_TEXT:
	case STORY_1_HIDE_TEXT_2:
	case STORY_1_HIDE_TEXT_3:
	case STORY_1_HIDE_TEXT_4:
		story_1_hide_text();
		return;
	case STORY_1_SHOW_TEXT:
	case STORY_1_SHOW_TEXT_2:
	case STORY_1_SHOW_TEXT_3:
	case STORY_1_SHOW_TEXT_4:
		story_1_show_text();
		return;
	case STORY_1_FINISH:
		story_1_finish();
		return;
	}
}

/* Its first step: sets a wait of 32 frames, which the next step replaces with its own. */
void story_1_end_start(void)
{
	game.scene_short_wait = 32;
	game.scene_substate++;
}

/* The second step of the last part: plays three sounds and waits 56 frames. */
void story_1_end_sounds(void)
{
	game.scene_short_wait = 56;
	queue_sound(VOICE_MAGGIE_HOMER);
	queue_sound(VOICE_MAGGIE_BART);
	queue_sound(VOICE_MAGGIE_LISA);
	game.scene_substate++;
}

/* Hides the text after its wait, for 8 frames. */
void story_1_hide_text(void)
{
	if (--game.scene_short_wait == 0)
	{
		game.objects[14].flags = OBJECT_HIDDEN;
		game.scene_short_wait = 8;
		game.scene_substate++;
	}
}

/* After its wait, shows the text again with a sound, for 8 frames (128 the last time): the text blinks
   four times. */
void story_1_show_text(void)
{
	if (--game.scene_short_wait != 0)
		return;
	queue_sound(SOUND_CAR);
	game.objects[14].flags = OBJECT_SHOWN;
	game.scene_short_wait = 8;
	if (game.scene_substate == STORY_1_SHOW_TEXT_4)
		game.scene_short_wait = 128;
	game.scene_substate++;
}

/* After the last wait the story ends and its objects are cleared. */
void story_1_finish(void)
{
	if (--game.scene_short_wait != 0)
		return;
	game.scene_running = 0;
	clear_objects();
	game.scene_countdown++;
}

/* Runs the script of each of the four family members' objects, each by its own step. */
void story_1_family(void)
{
	struct object *object = &game.objects[0];

	for (uint8_t family_member = 0; family_member < 4; family_member++)
	{
		switch (family_member)
		{
		case STORY_1_MARGE:
			object = story_1_marge(object);
			break;
		case STORY_1_HOMER:
			object = story_1_homer(object);
			break;
		case STORY_1_BART:
			object = story_1_bart(object);
			break;
		case STORY_1_LISA:
			object = story_1_lisa(object);
			break;
		}
		object = object + 2;
	}
}

/* Marge's player object, shown with the Maggie set's kind: runs her current step. */
struct object *story_1_marge(struct object *object)
{
	switch (object->type)
	{
	case STORY_1_MARGE_WALKS_IN:
		return story_1_marge_walks_in();
	case 1:
		story_1_character_done();
		return object;
	}
	unreachable();
}

/* Puts her in at the right, walking left. */
struct object *story_1_marge_walks_in(void)
{
	struct object *object = story_put_object(story_1_marge_start);

	object->attributes = OBJECT_FACES_LEFT;
	object->x_speed = -PIXELS(1);
	object->type++;
	return object;
}

/* Homer's player object: runs his current step. */
struct object *story_1_homer(struct object *object)
{
	switch (object->type)
	{
	case STORY_1_HOMER_WALKS_IN:
		return story_1_homer_walks_in();
	case 1:
		story_1_homer_stops(object);
		return object;
	case 2:
		story_1_character_done();
		return object;
	}
	unreachable();
}

/* Puts Homer in at the right, walking left for 168 frames. */
struct object *story_1_homer_walks_in(void)
{
	struct object *object = story_put_object(story_1_homer_start);

	object->attributes = OBJECT_FACES_LEFT;
	object->x_speed = -PIXELS(1);
	object->action = 168;
	object->type++;
	return object;
}

/* After his walk Homer stops and changes animation. */
void story_1_homer_stops(struct object *object)
{
	if (--object->action == 0)
	{
		object->animation = ANIMATION_RESTART | 81;
		object->x_speed = 0;
		object->type++;
	}
}

/* Bart's player object: runs his current step. */
struct object *story_1_bart(struct object *object)
{
	switch (object->type)
	{
	case STORY_1_BART_WALKS_IN:
		return story_1_bart_walks_in();
	case 1:
		story_1_character_done();
		return object;
	}
	unreachable();
}

/* Puts him in at the right, walking left. */
struct object *story_1_bart_walks_in(void)
{
	struct object *object = story_put_object(story_1_bart_start);

	object->attributes = OBJECT_FACES_LEFT;
	object->x_speed = -PIXELS(1);
	object->type++;
	return object;
}

/* Lisa's player object: runs her current step. */
struct object *story_1_lisa(struct object *object)
{
	switch (object->type)
	{
	case STORY_1_LISA_WALKS_IN:
		return story_1_lisa_walks_in();
	case 1:
		story_1_character_done();
		return object;
	}
	unreachable();
}

/* Puts her in at the right, walking left. */
struct object *story_1_lisa_walks_in(void)
{
	struct object *object = story_put_object(story_1_lisa_start);

	object->attributes = OBJECT_FACES_LEFT;
	object->x_speed = -PIXELS(1);
	object->type++;
	return object;
}

/* A story character's script has ended: nothing more. */
void story_1_character_done(void)
{
}

/* Runs the scripts of Smithers and his two goons, each facing the way it moves. */
void story_1_runners(void)
{
	struct object *object = &game.objects[15];

	for (uint8_t runner_number = 0; runner_number < 3; runner_number++)
	{
		switch (runner_number)
		{
		case STORY_1_SMITHERS:
			object = story_1_smithers(object);
			break;
		case STORY_1_FIRST_GOON:
			object = story_1_first_goon(object);
			break;
		case STORY_1_SECOND_GOON:
			object = story_1_second_goon(object);
			break;
		}
		object->attributes &= ~OBJECT_FACES_LEFT;
		if (object->x_speed < 0)
			object->attributes |= OBJECT_FACES_LEFT;
		object = object + 1;
	}
}

/* Smithers in the story: runs his current step. */
struct object *story_1_smithers(struct object *object)
{
	switch (object->type)
	{
	case STORY_1_SMITHERS_RUNS_IN:
		return story_1_smithers_runs_in();
	case 1:
		story_1_smithers_collide(object);
		return object;
	case 2:
		story_1_smithers_drop(object);
		return object;
	case 3:
		story_1_smithers_run_off(object);
		return object;
	case 4:
		story_1_smithers_gone();
		return object;
	}
	unreachable();
}

/* Puts him in running left fast. */
struct object *story_1_smithers_runs_in(void)
{
	struct object *object = story_put_object(story_1_smithers_start);

	object->x_speed = -PIXELS(2);
	object->action_step = 160;
	object->attributes = OBJECT_FACES_LEFT | OBJECT_PRIORITY_2;
	object->type++;
	return object;
}

/* When Smithers reaches x 160, he stops, moves 8 pixels down the screen and changes animation. */
void story_1_smithers_collide(struct object *object)
{
	int16_t object_x = object->x;

	if (object_x <= 160)
	{
		object->animation = ANIMATION_RESTART | 13;
		object->attributes = OBJECT_OWN_COLOUR | 8;
		object->x_speed = 0;
		object->y -= 8;
		object->type++;
	}
}

/* When his animation ends, Smithers lets go of an object and changes animation. */
void story_1_smithers_drop(struct object *object)
{
	if (!(object->animation_flags & ANIMATION_ENDED))
		return;
	object->attributes = 0;
	story_put_object(story_1_smithers_drop_start);
	object->animation = ANIMATION_RESTART;
	object->type++;
}

/* Turns the way it runs by 2 a frame; when the curve ends it runs straight right. True then. */
static bool story_1_run_off(struct object *object)
{
	uint8_t old_heading = object->action_step;

	object->action_step = old_heading + 2;
	if (old_heading + 2 > 0xFF)
	{
		object->x_speed = PIXELS(2);
		object->y_speed = 0;
		object->type++;
		return true;
	}
	return false;
}

/* Smithers runs off along a curve, his heading turning a little each frame, then straight right. */
void story_1_smithers_run_off(struct object *object)
{
	if (story_1_run_off(object))
		return;
	set_speeds_from_direction(object, object->action_step, WALK_HALF_PIXELS(4));
}

/* Smithers' script has ended: nothing more. */
void story_1_smithers_gone(void)
{
}

/* The first of Smithers' goons: runs its current step. */
struct object *story_1_first_goon(struct object *object)
{
	switch (object->type)
	{
	case STORY_1_FIRST_GOON_APPEARS:
		return story_1_first_goon_appears();
	case 1:
		story_1_goon_start_running(object);
		return object;
	case 2:
		story_1_goon_run_off(object);
		return object;
	case 3:
		story_1_goon_gone();
		return object;
	}
	unreachable();
}

/* Puts the first goon in standing, to wait 96 frames and then set off in its direction. */
struct object *story_1_first_goon_appears(void)
{
	struct object *object = story_put_object(story_1_first_goon_start);

	object->action = 96;
	object->action_step = 160;
	object->type++;
	return object;
}

/* The second of Smithers' goons: runs its current step. */
struct object *story_1_second_goon(struct object *object)
{
	switch (object->type)
	{
	case STORY_1_SECOND_GOON_APPEARS:
		return story_1_second_goon_appears();
	case 1:
		story_1_goon_start_running(object);
		return object;
	case 2:
		story_1_goon_run_off(object);
		return object;
	case 3:
		story_1_goon_gone();
		return object;
	}
	unreachable();
}

/* Puts it in standing, to wait 96 frames and set off to the direction 128 (left). */
struct object *story_1_second_goon_appears(void)
{
	struct object *object = story_put_object(story_1_second_goon_start);

	object->action = 96;
	object->action_step = 128;
	object->type++;
	return object;
}

/* After its wait the goon starts running. */
void story_1_goon_start_running(struct object *object)
{
	if (--object->action == 0)
	{
		object->animation = ANIMATION_RESTART | 16;
		object->type++;
	}
}

/* Runs off along a curve (its direction turning by 2 a frame), then straight right. */
void story_1_goon_run_off(struct object *object)
{
	if (story_1_run_off(object))
		return;
	set_speeds_from_direction(object, object->action_step, WALK_HALF_PIXELS(2));
}

/* A goon's script has ended: nothing more. */
void story_1_goon_gone(void)
{
}

/* The story's text: runs its current step. */
void story_1_text(void)
{
	switch (game.objects[14].type)
	{
	case STORY_1_TEXT_APPEARS:
		story_1_text_appears();
		return;
	case STORY_1_TEXT_SOUND:
		story_1_text_sound(&game.objects[14]);
		return;
	case STORY_1_TEXT_GOES:
		story_1_text_goes(&game.objects[14]);
		return;
	case STORY_1_TEXT_GONE:
		story_1_text_gone();
		return;
	}
}

/* Puts in a text, to be held 32 frames before its animation runs. */
void story_1_text_appears(void)
{
	struct object *object = story_put_object(story_1_text_start);

	object->action = 32;
	object->type++;
}

/* Holds the text's animation and, after its 32 frames, plays a sound. */
void story_1_text_sound(struct object *object)
{
	object->animation_flags |= ANIMATION_HELD;
	if (--object->action != 0)
		return;
	queue_sound(SOUND_STORY_TEXT);
	object->type++;
}

/* The text is gone at its animation's end. */
void story_1_text_goes(struct object *object)
{
	if (object->animation_flags & ANIMATION_ENDED)
	{
		object->flags = OBJECT_FREE;
		object->type++;
	}
}

/* The text's script has ended: nothing more. */
void story_1_text_gone(void)
{
}

/* What Smithers lets go of, while it is there: runs its current step. */
void story_1_dropped_object(void)
{
	struct object *object = &game.objects[8];

	if (game.objects[8].flags == OBJECT_FREE)
		return;
	switch (object->type)
	{
	case STORY_1_DROPPED_OBJECT_FALL:
		story_1_dropped_object_fall(object);
		return;
	case STORY_1_DROPPED_OBJECT_GONE:
		story_1_dropped_object_gone(object);
		return;
	}
}

/* The dropped object falls with gravity; on landing it crashes, with a sound. */
void story_1_dropped_object_fall(struct object *object)
{
	if (!apply_gravity(object))
		return;
	queue_sound(SOUND_EXPLOSION);
	object->animation = ANIMATION_RESTART | 10;
	object->type++;
}

/* Gone at its animation's end. */
void story_1_dropped_object_gone(struct object *object)
{
	if (object->animation_flags & ANIMATION_ENDED)
		object->flags = OBJECT_FREE;
}

/* Puts in an object from a story record (which object, its kind, animation and x, y and z) and returns
   it. */
struct object *story_put_object(const struct story_object_start *record)
{
	struct object *object = &game.objects[record->object];

	object->animation_flags = ANIMATION_DRAW_NOW;
	object->flags = OBJECT_SHOWN;
	object->kind = record->kind;
	object->animation = record->animation | ANIMATION_RESTART;
	object->x = record->x;
	object->y = record->y;
	object->z = record->z;
	return object;
}
