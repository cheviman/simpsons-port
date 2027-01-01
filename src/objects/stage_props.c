/**
 *    Name:        objects/stage_props.c
 *    Description: Krustyland's doors and booths, props, the cemetery's pieces
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    01-01-2027
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (Konami, 1991), decompiled into C by tools/decompile.py with the names of
 *    symbols.txt.
 */
#include "game.h"

/* Runs a prop standing in the stage until the scroll takes it away. */
void prop_update(struct object *object, uint8_t state)
{
	switch (state)
	{
	case PROP_START:
		prop_start(object);
		return;
	case PROP_LEAVE:
		prop_leave(object);
		return;
	}
	unreachable();
}

/* Runs the caged gorilla object that leaps off when its bear starts, by its step. */
void caged_gorilla_leaper_update(struct object *object, uint8_t state)
{
	switch (state)
	{
	case CAGED_GORILLA_LEAPER_START:
		caged_gorilla_leaper_start(object);
		break;
	case CAGED_GORILLA_LEAPER_JUMP:
		caged_gorilla_leaper_jump(object);
		break;
	case CAGED_GORILLA_LEAPER_FALL:
		caged_gorilla_leaper_fall(object);
		break;
	case CAGED_GORILLA_LEAPER_CRASH:
		caged_gorilla_leaper_crash(object);
		break;
	case CAGED_GORILLA_LEAPER_WAIT:
		caged_gorilla_leaper_wait(object);
		break;
	case CAGED_GORILLA_LEAPER_VANISH:
		caged_gorilla_leaper_vanish(object);
		break;
	case CAGED_GORILLA_LEAPER_IDLE:
		caged_gorilla_leaper_idle();
		break;
	}
	remove_off_screen(object, false);
}

/* Runs a Krustyland door that opens to let out objects, by its step. */
void krustyland_door_update(struct object *object, uint8_t state)
{
	switch (state)
	{
	case KRUSTYLAND_DOOR_START:
		krustyland_door_start(object);
		break;
	case KRUSTYLAND_DOOR_WAIT_CAMERA:
		krustyland_door_wait_camera(object);
		break;
	case KRUSTYLAND_DOOR_OPEN:
		krustyland_door_open(object);
		break;
	case KRUSTYLAND_DOOR_OPENED:
		krustyland_door_opened(object);
		break;
	case KRUSTYLAND_DOOR_CLOSE:
		krustyland_door_close(object);
		break;
	case KRUSTYLAND_DOOR_CLOSED:
		krustyland_door_closed(object);
		break;
	}
	remove_off_screen(object, false);
}

/* Runs the drink vendor, which lets out an object each time it is hit, three times. */
void drink_vendor_update(struct object *object, uint8_t state)
{
	switch (state)
	{
	case DRINK_VENDOR_START:
		drink_vendor_start(object);
		break;
	case DRINK_VENDOR_WAIT_HIT:
		drink_vendor_wait_hit(object);
		break;
	case DRINK_VENDOR_LET_OUT:
		drink_vendor_let_out(object);
		break;
	case DRINK_VENDOR_WAIT_CHILD:
		drink_vendor_wait_child(object);
		break;
	case DRINK_VENDOR_REST:
		drink_vendor_rest(object);
		break;
	case DRINK_VENDOR_DONE:
		drink_vendor_done();
		break;
	}
	remove_off_screen(object, false);
}

/* Runs the burger eater, which drops food, by its step. */
void burger_eater_update(struct object *object, uint8_t state)
{
	switch (state)
	{
	case BURGER_EATER_START:
		burger_eater_start(object);
		break;
	case BURGER_EATER_WAIT:
		burger_eater_wait();
		break;
	case BURGER_EATER_DROP_FOOD:
		burger_eater_drop_food(object);
		break;
	case BURGER_EATER_DONE:
		burger_eater_done();
		break;
	}
	remove_off_screen(object, false);
}

/* Runs a cemetery piece that moves up with the cemetery's scroll, gone out of its height range. */
void cemetery_piece_update(struct object *object, uint8_t state)
{
	switch (state)
	{
	case CEMETERY_PIECE_START:
		cemetery_piece_start(object);
		break;
	case CEMETERY_PIECE_FOLLOW_SCROLL:
		cemetery_piece_follow_scroll(object);
		break;
	}
	if (object->z < -128 || object->z >= 160)
		object->flags = OBJECT_FREE;
}

/* Runs the poster that stands still in stage 8. */
void poster_update(struct object *object, uint8_t state)
{
	switch (state)
	{
	case POSTER_START:
		poster_start(object);
		return;
	case POSTER_IDLE:
		poster_idle();
		return;
	}
	unreachable();
}

/* Runs the posters of stage 7 that come in pairs, gone near the left edge. */
void poster_pair_update(struct object *object, uint8_t state)
{
	switch (state)
	{
	case POSTER_PAIR_START:
		poster_pair_start(object);
		return;
	case POSTER_PAIR_LEAVE:
		poster_pair_leave(object);
		return;
	}
	unreachable();
}

/* Runs Bleeding Gums Murphy, who reacts to three hits, by his step. */
void bleeding_gums_murphy_update(struct object *object, uint8_t state)
{
	switch (state)
	{
	case BLEEDING_GUMS_MURPHY_START:
		bleeding_gums_murphy_start(object);
		break;
	case BLEEDING_GUMS_MURPHY_WAIT_HIT:
		bleeding_gums_murphy_wait_hit(object);
		break;
	case BLEEDING_GUMS_MURPHY_HIT_END:
		bleeding_gums_murphy_hit_end(object);
		break;
	case BLEEDING_GUMS_MURPHY_REST:
		bleeding_gums_murphy_rest(object);
		break;
	case BLEEDING_GUMS_MURPHY_DONE:
		bleeding_gums_murphy_done();
		break;
	}
	remove_off_screen(object, false);
}

/* Runs the ball of the dreamland boss that is flung off, growing until it vanishes. */
void dream_ball_fling_update(struct object *object, uint8_t state)
{
	switch (state)
	{
	case DREAM_BALL_FLING_START:
		dream_ball_fling_start(object);
		return;
	case DREAM_BALL_FLING_GROW:
		dream_ball_fling_grow(object);
		return;
	}
	unreachable();
}

/* Runs the object that puts in another object, Moe, once the camera gets there; Moe hides it while he
   stands. */
void moe_spawner_update(struct object *object, uint8_t state)
{
	switch (state)
	{
	case MOE_SPAWNER_START:
		moe_spawner_start(object);
		break;
	case MOE_SPAWNER_PUT_IN_OBJECT:
		moe_spawner_put_in_object(object);
		break;
	case MOE_SPAWNER_WAIT:
		moe_spawner_wait();
		break;
	}
	remove_off_screen(object, false);
}

/* Sets up Moe's spawner object. */
void moe_spawner_start(struct object *object)
{
	start_object_from_setup(object, moe_spawner_setup);
	object->flags = OBJECT_SHOWN;
	object->attributes = OBJECT_FACES_LEFT | OBJECT_PRIORITY_1;
	object->state++;
	moe_spawner_wait();
}

/* Does nothing once the object has been put in. */
void moe_spawner_wait(void)
{
}

/* Once the camera reaches 400 pixels, puts in its object beside it. */
void moe_spawner_put_in_object(struct object *object)
{
	if (game.camera_x < 400)
		return;
	spawn_child_object(object, moe_spawner_object_child);
	object->state++;
}

/* Sets up the burger eater. */
void burger_eater_start(struct object *object)
{
	start_object_from_setup(object, burger_eater_setup);
	object->attributes = OBJECT_PRIORITY_1;
	object->state++;
}

/* Does nothing until something moves the object to its next step. */
void burger_eater_wait(void)
{
}

/* Drops a piece of food and shows its next animation. */
void burger_eater_drop_food(struct object *object)
{
	object->flags = OBJECT_SHOWN;
	if (spawn_child_object(object, burger_eater_drop_food_child) != NULL)
	{
		object->animation = ANIMATION_RESTART | 2;
		object->state++;
	}
	burger_eater_done();
}

/* Does nothing after the food is dropped. */
void burger_eater_done(void)
{
}

/* Sets up the drink vendor, good for three hits. */
void drink_vendor_start(struct object *object)
{
	start_object_from_setup(object, drink_vendor_setup);
	object->attributes = OBJECT_PRIORITY_1;
	object->drink_vendor.let_outs_left = 3;
	object->state++;
}

/* Waits until a player hits it, then shows its hit animation. */
void drink_vendor_wait_hit(struct object *object)
{
	if (object->flags & OBJECT_WAS_HIT)
	{
		object->flags = OBJECT_SHOWN;
		object->animation = ANIMATION_RESTART | 2;
		object->state++;
	}
}

/* When the hit animation ends, lets out an object; after the third one the vendor stays still. */
void drink_vendor_let_out(struct object *object)
{
	if (!(object->animation_flags & ANIMATION_ENDED))
		return;
	object->drink_vendor.child_out = 0;
	struct object *child = spawn_child_object(object, drink_vendor_let_out_child);
	if (child != NULL)
	{
		object->parent = child;
		object->drink_vendor.child_out++;
	}
	object->timer = 64;
	object->animation = ANIMATION_RESTART | 1;
	if (--object->drink_vendor.let_outs_left != 0)
	{
		object->state++;
		return;
	}
	object->animation = ANIMATION_RESTART;
	object->state = DRINK_VENDOR_DONE;
}

/* Waits until a player picks up the object it let out. */
void drink_vendor_wait_child(struct object *object)
{
	if (!object->drink_vendor.child_out)
	{
		object->state++;
		return;
	}
	if (object->parent->state == 2)
	{
		object->state++;
		object->drink_vendor.child_out = 0;
	}
}

/* Rests 64 frames, then waits for the next hit. */
void drink_vendor_rest(struct object *object)
{
	if (--object->timer == 0)
	{
		object->flags = OBJECT_SHOWN | OBJECT_HITTABLE;
		object->state = DRINK_VENDOR_WAIT_HIT;
	}
	drink_vendor_done();
}

/* Does nothing (the step after its last hit). */
void drink_vendor_done(void)
{
}

/* Sets up a Krustyland door: its wait, its list of releases and the object it lets out. */
void krustyland_door_start(struct object *object)
{
	start_object_from_setup(object, krustyland_door_setup);
	object->flags = OBJECT_SHOWN;
	object->attributes = OBJECT_PRIORITY_2;
	const struct krustyland_door *krustyland_door = &krustyland_doors[object->parameter];
	object->timer = krustyland_door->wait;
	object->krustyland_door.release = krustyland_door->releases;
	object->krustyland_door.released_object = *krustyland_door->released_object;
	object->krustyland_door.list_ended = 0;
	object->state++;
}

/* Waits until the camera reaches 1,248 pixels. */
void krustyland_door_wait_camera(struct object *object)
{
	if (game.camera_x >= 1248)
		object->state++;
}

/* After its wait, with at most 4 enemies about, opens with a sound and lets out its object if enough
   players play. */
void krustyland_door_open(struct object *object)
{
	if (--object->timer != 0)
		return;
	if (game.enemies_present > 4)
	{
		object->timer = 1;
		return;
	}
	queue_sound(SOUND_BIG_DOOR);
	object->animation = ANIMATION_RESTART | 35;
	uint8_t players_needed = object->krustyland_door.release->players;
	if (players_needed & 0x80)
	{
		object->krustyland_door.list_ended++;
		object->state++;
		return;
	}
	object->timer = object->krustyland_door.release->wait;
	object->krustyland_door.release = object->krustyland_door.release + 1;
	if (players_needed < game.player_count)
		spawn_child_object(object, object->krustyland_door.released_object);
	object->state++;
}

/* When the door has opened, waits 96 frames; after its last release it goes away. */
void krustyland_door_opened(struct object *object)
{
	if (object->animation_flags & ANIMATION_ENDED)
	{
		object->state++;
		object->krustyland_door.open_time = 96;
		if (object->krustyland_door.list_ended)
			object->flags = OBJECT_FREE;
	}
}

/* After the wait, closes the door. */
void krustyland_door_close(struct object *object)
{
	if (--object->krustyland_door.open_time == 0)
	{
		object->animation = ANIMATION_RESTART | 36;
		object->state++;
	}
}

/* When the door has closed, waits for the next release. */
void krustyland_door_closed(struct object *object)
{
	if (object->animation_flags & ANIMATION_ENDED)
		object->state = KRUSTYLAND_DOOR_OPEN;
}

/* Sets up the caged gorilla with its bear beside it; with no free slot for the bear it just stays idle. */
void caged_gorilla_leaper_start(struct object *object)
{
	start_object_from_setup(object, caged_gorilla_leaper_setup);
	object->flags = OBJECT_SHOWN;
	object->shadow_player = OF_NO_PLAYER;
	object->attributes = OBJECT_PRIORITY_1;
	struct object *parent = spawn_child_object(object, caged_gorilla_leaper_child);
	if (parent == NULL)
	{
		object->state = CAGED_GORILLA_LEAPER_IDLE;
		caged_gorilla_leaper_idle();
		return;
	}
	object->parent = parent;
	object->state++;
}

/* Does nothing (when there was no slot for its bear). */
void caged_gorilla_leaper_idle(void)
{
}

/* When its bear starts off, leaps away with a sound. */
void caged_gorilla_leaper_jump(struct object *object)
{
	if (object->parent->state != 3)
		return;
	queue_sound(SOUND_GORILLA_LEAPS);
	object->floor_z = 0;
	object->x_speed = PIXELS(1) / 2;
	object->y_speed = -PIXELS(1);
	object->z_speed = PIXELS(6);
	object->timer = 16;
	object->state++;
}

/* Falls; on landing plays a sound and stops. */
void caged_gorilla_leaper_fall(struct object *object)
{
	if (!apply_gravity(object))
	{
		if (--object->timer == 0)
			object->animation = ANIMATION_RESTART | 4;
		return;
	}
	queue_sound(SOUND_GORILLA_LANDS);
	object->x_speed = 0;
	object->y_speed = 0;
	object->flags = OBJECT_SHOWN | OBJECT_HITTABLE;
	object->timer = 32;
	object->state++;
}

/* Hurts the enemies it lands on for a frame. */
void caged_gorilla_leaper_crash(struct object *object)
{
	object->flags = OBJECT_SHOWN;
	object->attack = HIT_KNOCK_BACK;
	object->state++;
	check_hits_with_enemies(object);
}

/* Waits 32 frames after landing. */
void caged_gorilla_leaper_wait(struct object *object)
{
	if (--object->timer == 0)
	{
		object->timer = 16;
		object->state++;
	}
}

/* Blinks for 16 frames and goes away. */
void caged_gorilla_leaper_vanish(struct object *object)
{
	object->flags ^= OBJECT_SHOWN | OBJECT_INVULNERABLE;
	if (--object->timer == 0)
		object->flags = OBJECT_FREE;
}

/* Sets a prop up by its spawn's state: its kind, animation, attributes and the x it goes away at. */
void prop_start(struct object *object)
{
	start_object_from_setup(object, prop_setup);
	object->flags = OBJECT_SHOWN;
	const struct prop *prop = &props[object->parameter];
	object->kind = prop->kind;
	object->animation = prop->animation;
	object->attributes = prop->attributes;
	object->prop.leave_x = prop->leave_x * 16;
	object->state++;
}

/* Takes the prop away once the scroll brings it left of its x. */
void CONSOLE_ORIGINAL(prop_leave)(struct object *object)
{
	if (object->x < object->prop.leave_x)
		object->flags = OBJECT_FREE;
}

/* Sets up a poster of stage 8. */
void poster_start(struct object *object)
{
	start_object_from_setup(object, poster_setup);
	object->flags = OBJECT_SHOWN;
	object->attributes = OBJECT_PRIORITY_1;
	object->state++;
	poster_idle();
}

/* Does nothing. */
void poster_idle(void)
{
}

/* Sets up a poster of stage 7; the first one puts in its pair ahead of it. */
void poster_pair_start(struct object *object)
{
	start_object_from_setup(object, poster_pair_setup);
	object->flags = OBJECT_SHOWN;
	object->state++;
	if (object->parameter != 0)
	{
		object->attributes = OBJECT_PRIORITY_1;
		object->animation = ANIMATION_RESTART | 4;
		object->z = 0;
		return;
	}
	object->attributes = OBJECT_PRIORITY_2;
	spawn_child_object(object, poster_pair_child);
}

/* Takes the object away near the screen's left edge. */
void poster_pair_leave(struct object *object)
{
	if (X_BETWEEN(object->x, PAST_LEFT(64), PAST_LEFT(32)))
		object->flags = OBJECT_FREE;
}

/* Sets up Bleeding Gums Murphy, good for three hits. */
void bleeding_gums_murphy_start(struct object *object)
{
	start_object_from_setup(object, bleeding_gums_murphy_setup);
	object->attributes = OBJECT_FACES_LEFT | OBJECT_PRIORITY_2;
	object->bleeding_gums_murphy.hits_left = 3;
	object->state++;
	bleeding_gums_murphy_done();
}

/* Does nothing after its third hit. */
void bleeding_gums_murphy_done(void)
{
}

/* Waits until a player hits it, then shows its hit animation. */
void bleeding_gums_murphy_wait_hit(struct object *object)
{
	if (object->flags & OBJECT_WAS_HIT)
	{
		object->flags = OBJECT_SHOWN;
		object->animation = ANIMATION_RESTART | 1;
		object->state++;
	}
}

/* When the hit animation ends, rests; after the third hit it stays as it is. */
void bleeding_gums_murphy_hit_end(struct object *object)
{
	if (!(object->animation_flags & ANIMATION_ENDED))
		return;
	object->timer = 128;
	object->animation = ANIMATION_RESTART;
	if (--object->bleeding_gums_murphy.hits_left != 0)
	{
		object->state++;
		return;
	}
	object->state = BLEEDING_GUMS_MURPHY_DONE;
}

/* Rests 128 frames, then waits for the next hit. */
void bleeding_gums_murphy_rest(struct object *object)
{
	if (--object->timer == 0)
	{
		object->flags = OBJECT_SHOWN | OBJECT_HITTABLE;
		object->state = BLEEDING_GUMS_MURPHY_WAIT_HIT;
	}
}

/* Sets up a flung piece of the dreamland boss's balls, its x and height speeds picked by its parameter. */
void dream_ball_fling_start(struct object *object)
{
	start_object_from_setup(object, dream_ball_fling_setup);
	object->attributes = OBJECT_PRIORITY_1;
	object->zoom_x = (NORMAL_SIZE * 3) / 2;
	object->zoom_y = (NORMAL_SIZE * 3) / 2;
	object->flags = OBJECT_SHOWN | OBJECT_ZOOMED;
	const struct dream_ball_fling *dream_ball_fling = &dream_ball_flings[object->parameter & 3];
	object->x_speed = dream_ball_fling->x_speed;
	object->z_speed = dream_ball_fling->z_speed;
	object->timer = 64;
	object->state++;
}

/* Grows the piece as it flies; after 64 frames it vanishes with a sound. */
void dream_ball_fling_grow(struct object *object)
{
	object->flags = OBJECT_SHOWN | OBJECT_ZOOMED;
	uint8_t zoom = object->zoom_x - 1;
	if (zoom >= NORMAL_SIZE / 4)
	{
		object->zoom_x = zoom;
		object->zoom_y = zoom;
	}
	if (--object->timer != 0)
		return;
	queue_sound(SOUND_THUD);
	object->flags = OBJECT_FREE;
}

/* Sets a cemetery piece up at x 154, with the height and animation its parameter picks. */
void cemetery_piece_start(struct object *object)
{
	start_object_from_setup(object, cemetery_piece_setup);
	object->x = 154;
	const struct cemetery_piece *cemetery_piece = &cemetery_pieces[object->parameter];
	object->z = cemetery_piece->z;
	object->animation = cemetery_piece->animation;
	object->attributes = OBJECT_PRIORITY_2;
	object->state++;
	cemetery_piece_follow_scroll(object);
}

/* Moves the piece up at the cemetery's vertical scroll speed. */
void cemetery_piece_follow_scroll(struct object *object)
{
	object->z_speed = game.cemetery_scroll_speed;
}
