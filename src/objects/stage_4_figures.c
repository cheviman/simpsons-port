/**
 *    Name:        objects/stage_4_figures.c
 *    Description: the figures of stages 4 and 5
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    01-01-2027
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (Konami, 1991), decompiled into C by tools/decompile.py with the names of
 *    symbols.txt.
 */
#include "game.h"

/* Runs Barney standing by in stage 4: he changes poses and walks off when the scroll gets far enough or
   he is hit; he can be hit and is removed off screen. */
void barney_bystander_update(struct object *object, uint8_t state)
{
	switch (state)
	{
	case BARNEY_BYSTANDER_SETUP:
		barney_bystander_setup(object);
		break;
	case BARNEY_BYSTANDER_POSE:
		barney_bystander_pose(object);
		break;
	case BARNEY_BYSTANDER_LEAVE:
		barney_bystander_leave(object);
		break;
	case OBJECT_BEATEN:
	case OBJECT_HURT:
		barney_bystander_hurt(object);
		break;
	}
	object_take_flinching_hit(object);
	remove_off_screen(object, false);
}

/* Runs the woman in green of stage 4: she brings in an obstacle on her back, tosses it and runs off; she
   can be hit and is removed off screen. */
void woman_in_green_carrier_update(struct object *object, uint8_t state)
{
	switch (state)
	{
	case WOMAN_IN_GREEN_CARRIER_SETUP:
		woman_in_green_carrier_setup(object);
		break;
	case WOMAN_IN_GREEN_CARRIER_PICK_UP:
		woman_in_green_carrier_pick_up(object);
		break;
	case WOMAN_IN_GREEN_CARRIER_CARRY:
		woman_in_green_carrier_carry(object);
		break;
	case WOMAN_IN_GREEN_CARRIER_SET_DOWN:
		woman_in_green_carrier_set_down(object);
		break;
	case WOMAN_IN_GREEN_CARRIER_STRAIGHTEN:
		woman_in_green_carrier_straighten(object);
		break;
	case WOMAN_IN_GREEN_CARRIER_DONE:
		woman_in_green_carrier_done(object);
		break;
	case OBJECT_BEATEN:
	case OBJECT_HURT:
		woman_in_green_carrier_hurt(object);
		break;
	}
	object_take_flinching_hit(object);
	enemy_remove_off_screen(object);
}

/* Runs a woman in an apron of stage 4: she waits for the scroll, steps out toward the front into the
   street, turns and walks off; removed off screen. */
void walking_woman_in_apron_update(struct object *object, uint8_t state)
{
	switch (state)
	{
	case WALKING_WOMAN_IN_APRON_SETUP:
		walking_woman_in_apron_setup(object);
		break;
	case WALKING_WOMAN_IN_APRON_WAIT:
		walking_woman_in_apron_wait(object);
		break;
	case WALKING_WOMAN_IN_APRON_STEP_OUT:
		walking_woman_in_apron_step_out(object);
		break;
	case WALKING_WOMAN_IN_APRON_STOP:
		walking_woman_in_apron_stop(object);
		break;
	case WALKING_WOMAN_IN_APRON_WALK_OFF:
		walking_woman_in_apron_walk_off(object);
		break;
	case WALKING_WOMAN_IN_APRON_RUN_OFF:
		walking_woman_in_apron_run_off(object);
		break;
	case WALKING_WOMAN_IN_APRON_RUNNING:
		walking_woman_in_apron_running();
		break;
	}
	remove_off_screen(object, false);
}

/* Runs a belly dancer of stages 4 and 5 standing in a pose; the one with parameter 0 waits for the
   rising scenery's cue and can then be hit; removed off screen. */
void belly_dancer_watcher_update(struct object *object, uint8_t state)
{
	switch (state)
	{
	case BELLY_DANCER_WATCHER_SETUP:
		belly_dancer_watcher_setup(object);
		break;
	case BELLY_DANCER_WATCHER_STAND:
		belly_dancer_watcher_stand();
		break;
	case BELLY_DANCER_WATCHER_WAIT_SIGNAL:
		belly_dancer_watcher_wait_signal(object);
		break;
	case BELLY_DANCER_WATCHER_WAIT_HIT:
		belly_dancer_watcher_wait_hit(object);
		break;
	}
	remove_off_screen(object, false);
}

/* Runs Moe in stage 4: he walks in, hides the object that let him out while he stands, shows it again,
   paces until the scroll moves on and leaves. */
void moe_update(struct object *object, uint8_t state)
{
	switch (state)
	{
	case MOE_SETUP:
		moe_setup(object);
		break;
	case MOE_STOP:
		moe_stop(object);
		break;
	case MOE_WAIT_POSE:
		moe_wait_pose(object);
		break;
	case MOE_WAIT_FOR_SCROLL:
		moe_wait_for_scroll(object);
		break;
	case MOE_SHOW_PARENT:
		moe_show_parent(object);
		break;
	case MOE_WALK_RIGHT:
		moe_walk_right(object);
		break;
	case MOE_WANDER:
		moe_wander(object);
		break;
	case MOE_PACE:
		moe_pace(object);
		break;
	case MOE_LEAVE:
		moe_leave(object);
		break;
	case MOE_REMOVE_AT_EDGE:
		moe_remove_at_edge(object);
		break;
	}
	remove_off_screen(object, false);
}

/* Sets the woman in an apron up, shown. */
void walking_woman_in_apron_setup(struct object *object)
{
	start_object_from_setup(object, walking_woman_in_apron_object_setup);
	object->flags = OBJECT_SHOWN;
	object->attributes = (object->attributes & ~OBJECT_PRIORITY) | OBJECT_OWN_COLOUR | OBJECT_PRIORITY_2 | 9;
	object->state++;
}

/* Waits for the scroll to bring the figure on, then waits 32 frames more. */
void walking_woman_in_apron_wait(struct object *object)
{
	if (object->x < 288)
	{
		object->timer = 32;
		object->state++;
	}
}

/* Counts down, then moves the figure toward the front for 16 frames. */
void walking_woman_in_apron_step_out(struct object *object)
{
	if (--object->timer == 0)
	{
		object->y_speed = -PIXELS(1);
		object->timer = 16;
		object->state++;
	}
}

/* Counts down, then stops the woman in an apron and plays her next animation. */
void walking_woman_in_apron_stop(struct object *object)
{
	if (--object->timer == 0)
	{
		object->attributes = (object->attributes & ~OBJECT_PRIORITY) | OBJECT_PRIORITY_1;
		object->y_speed = 0;
		object->animation = ANIMATION_RESTART | 1;
		object->state++;
	}
}

/* When that animation ends, walks the figure right and toward the front for 64 frames. */
void walking_woman_in_apron_walk_off(struct object *object)
{
	if (object->animation_flags & ANIMATION_ENDED)
	{
		object->x_speed = PIXELS(1);
		object->y_speed = -PIXELS(1);
		object->timer = 64;
		object->animation = ANIMATION_RESTART;
		object->state++;
	}
}

/* Counts down, then sends the figure right at a run. */
void walking_woman_in_apron_run_off(struct object *object)
{
	if (--object->timer == 0)
	{
		object->x_speed = PIXELS(2);
		object->y_speed = 0;
		object->state++;
	}
	walking_woman_in_apron_running();
}

/* The figure running off: nothing to do until it leaves the screen. */
void walking_woman_in_apron_running(void)
{
}

/* Sets Moe up a little above the ground, walking left for 72 frames. */
void moe_setup(struct object *object)
{
	start_object_from_setup(object, moe_object_setup);
	object->flags = OBJECT_SHOWN;
	object->z = 16;
	object->attributes = (object->attributes & ~OBJECT_PRIORITY) | OBJECT_PRIORITY_1;
	object->x_speed = -PIXELS(1);
	object->timer = 72;
	object->state++;
	face_movement(object);
}

/* Counts Moe's walk down, then stops him, hides his parent object and plays his next animation. */
void moe_stop(struct object *object)
{
	if (--object->timer == 0)
	{
		object->x_speed = 0;
		struct object *parent = object->parent;
		parent->flags = OBJECT_HIDDEN;
		parent->animation_flags = ANIMATION_DRAW_NOW;
		object->animation = ANIMATION_RESTART | 2;
		object->state++;
	}
}

/* When that animation ends, plays Moe's next one. */
void moe_wait_pose(struct object *object)
{
	if (object->animation_flags & ANIMATION_ENDED)
	{
		object->animation = ANIMATION_RESTART | 3;
		object->state++;
	}
}

/* Waits for the scroll to reach 568 pixels, then plays Moe's next animation. */
void moe_wait_for_scroll(struct object *object)
{
	if (game.camera_x >= 568)
	{
		object->animation = ANIMATION_RESTART | 4;
		object->state++;
	}
}

/* When that animation ends, shows its parent again and walks the figure right. */
void moe_show_parent(struct object *object)
{
	if (!(object->animation_flags & ANIMATION_ENDED))
		return;
	struct object *parent = object->parent;
	parent->flags = OBJECT_SHOWN;
	parent->animation_flags = ANIMATION_DRAW_NOW;
	object->animation = ANIMATION_RESTART | 1;
	object->x_speed = PIXELS(1);
	object->state++;
	face_movement(object);
}

/* Walks Moe right up to x 256 and stops him; once the scroll reaches 832 pixels, he stands and waits to
   leave. */
void moe_walk_right(struct object *object)
{
	if (object->x >= 256)
	{
		object->x_speed = 0;
		object->animation = ANIMATION_RESTART;
		object->state++;
	}
	if (game.camera_x >= 832)
	{
		object->x_speed = 0;
		object->animation = ANIMATION_RESTART;
		object->timer = 128;
		object->state = MOE_LEAVE;
	}
}

/* When its animation ends, walks the figure one way at random for 32 frames. */
void moe_wander(struct object *object)
{
	if (!(object->animation_flags & ANIMATION_ENDED))
		return;
	object->animation = ANIMATION_RESTART | 1;
	object->timer = 32;
	object->x_speed = PIXELS(1);
	if (random_byte() & 0x80)
		object->x_speed = -object->x_speed;
	object->state++;
	face_movement(object);
}

/* Keeps Moe pacing between x 224 and 256 until the scroll reaches 832 pixels, then makes him stand and
   wait. */
void moe_pace(struct object *object)
{
	if (game.camera_x >= 832)
	{
		object->x_speed = 0;
		object->animation = ANIMATION_RESTART;
		object->timer = 128;
		object->state++;
		return;
	}
	if (--object->timer == 0)
	{
		object->x_speed = 0;
		object->animation = ANIMATION_RESTART;
		object->state--;
		return;
	}
	uint16_t moe_x = object->x;
	if (moe_x < 224)
	{
		object->x_speed = PIXELS(1);
		return;
	}
	if (moe_x >= 256)
		object->x_speed = -PIXELS(1);
}

/* Counts the wait down, then walks the figure off to the left. */
void moe_leave(struct object *object)
{
	if (--object->timer != 0)
		return;
	object->animation = ANIMATION_RESTART | 1;
	object->x_speed = -PIXELS(1);
	object->state++;
	face_movement(object);
}

/* Frees the figure's slot when it reaches the screen's left edge. */
void moe_remove_at_edge(struct object *object)
{
	if (X_BETWEEN(object->x, PAST_LEFT(64), PAST_LEFT(16)))
		object->flags = OBJECT_FREE;
}

/* Sets the belly dancer watching up in its pose from belly_dancer_poses; the one with parameter 0 waits
   for the cue, the others just stand. */
void belly_dancer_watcher_setup(struct object *object)
{
	start_object_from_setup(object, belly_dancer_watcher_object_setup);
	object->flags = OBJECT_SHOWN;
	const struct pose *look = &belly_dancer_poses[object->parameter];
	object->attributes = look->flags;
	object->animation = look->animation;
	if (object->parameter != 0)
	{
		object->state++;
		belly_dancer_watcher_stand();
		return;
	}
	object->state = BELLY_DANCER_WATCHER_WAIT_SIGNAL;
}

/* The figure standing: nothing to do. */
void belly_dancer_watcher_stand(void)
{
}

/* When the rising scenery cue is set, sets the pose animation of the four players and makes the belly
   dancer hittable. */
void belly_dancer_watcher_wait_signal(struct object *object)
{
	if (game.rising_scenery_cue != 0)
	{
		game.objects[0].player.pose_animation = ANIMATION_RESTART | 31;
		game.objects[2].player.pose_animation = ANIMATION_RESTART | 31;
		game.objects[4].player.pose_animation = ANIMATION_RESTART | 31;
		game.objects[6].player.pose_animation = ANIMATION_RESTART | 31;
		object->flags = OBJECT_SHOWN | OBJECT_HITTABLE;
		object->state++;
	}
}

/* When the figure is hit, makes it unhittable and leaves it standing. */
void belly_dancer_watcher_wait_hit(struct object *object)
{
	if (object->flags & OBJECT_WAS_HIT)
	{
		object->flags = OBJECT_SHOWN;
		object->state = BELLY_DANCER_WATCHER_STAND;
	}
}

/* Unused: does nothing. */
void unused_belly_dancer_watcher_no_op(void)
{
}

/* Runs the step of Barney leaving as a bystander: turning away, walking off, then walking. */
void barney_bystander_leave(struct object *object)
{
	switch (object->action)
	{
	case BARNEY_BYSTANDER_TURN_AWAY:
		barney_bystander_turn_away(object);
		return;
	case BARNEY_BYSTANDER_WALK_OFF:
		barney_bystander_walk_off(object);
		return;
	case BARNEY_BYSTANDER_WALKING:
		barney_bystander_walking();
		return;
	}
}

/* Stops the bystander and plays its turning animation. */
void barney_bystander_turn_away(struct object *object)
{
	object->x_speed = 0;
	object->y_speed = 0;
	object->animation = ANIMATION_RESTART | 16;
	object->action++;
}

/* Runs the step of bystander Barney when hit: he reels and walks off. */
void barney_bystander_hurt(struct object *object)
{
	switch (object->action)
	{
	case BARNEY_BYSTANDER_REEL:
		barney_bystander_reel(object);
		return;
	case BARNEY_BYSTANDER_WALK_OFF:
		barney_bystander_walk_off(object);
		return;
	case BARNEY_BYSTANDER_WALKING:
		barney_bystander_walking();
		return;
	}
}

/* Stops the hit bystander with the hit sound and its hurt animation. */
void barney_bystander_reel(struct object *object)
{
	queue_sound(SOUND_HIT);
	object->x_speed = 0;
	object->y_speed = 0;
	object->animation = ANIMATION_RESTART | 9;
	object->action++;
}

/* When its animation ends, walks the bystander off to the left. */
void barney_bystander_walk_off(struct object *object)
{
	if (!(object->animation_flags & ANIMATION_ENDED))
		return;
	object->x_speed = -PIXELS(3) / 2;
	object->animation = ANIMATION_RESTART | 1;
	object->action++;
	face_movement(object);
}

/* The bystander walking off: nothing to do until it leaves the screen. */
void barney_bystander_walking(void)
{
}

/* Sets the bystander up facing left, out of the enemy count. */
void barney_bystander_setup(struct object *object)
{
	start_object_from_setup(object, barney_bystander_object_setup);
	object->attributes = OBJECT_FACES_LEFT;
	object->enemy_class = -1;
	object->entrance_pending = 0xFF;
	object->state++;
}

/* Every 128 frames shows Barney's next pose from barney_animations; when the scroll reaches 624 pixels
   he leaves. */
void barney_bystander_pose(struct object *object)
{
	if (!(game.frame_count & 0x7F))
	{
		object->barney_bystander.pose++;
		object->animation = barney_animations[object->barney_bystander.pose & 3];
	}
	if (game.camera_x >= 624)
	{
		object->flags = OBJECT_SHOWN;
		object->state = BARNEY_BYSTANDER_LEAVE;
		object->action = 0;
	}
}

/* Runs the step of the woman in green carrier when hit or once her obstacle is tossed: she runs off. */
void woman_in_green_carrier_hurt(struct object *object)
{
	switch (object->action)
	{
	case WOMAN_IN_GREEN_CARRIER_RUN_OFF:
		woman_in_green_carrier_run_off(object);
		return;
	case WOMAN_IN_GREEN_CARRIER_RUNNING:
		woman_in_green_carrier_running();
		return;
	}
}

/* Sends the carrier running off to the right. */
void woman_in_green_carrier_run_off(struct object *object)
{
	object->animation = ANIMATION_RESTART | 2;
	object->x_speed = PIXELS(2);
	object->action++;
	face_movement(object);
}

/* The carrier running off: nothing to do until it leaves the screen. */
void woman_in_green_carrier_running(void)
{
}

/* Sets the carrier up out of the enemy count, coming in from the right. */
void woman_in_green_carrier_setup(struct object *object)
{
	start_object_from_setup(object, woman_in_green_carrier_object_setup);
	object->enemy_class--;
	object->x_speed = -PIXELS(2);
	object->state++;
}

/* Puts in the obstacle she carries and walks in with it; with no free slot she runs off. */
void woman_in_green_carrier_pick_up(struct object *object)
{
	struct object *child = spawn_child_object(object, woman_in_green_carrier_pick_up_child);

	if (child == NULL)
	{
		object->state = OBJECT_BEATEN;
		object->action = 0;
		return;
	}
	object->woman_in_green_carrier.carried_obstacle = child;
	object->timer = 64;
	object->flags = OBJECT_SHOWN | OBJECT_HITTABLE;
	object->x_speed = -PIXELS(1);
	object->animation = ANIMATION_RESTART | 1;
	object->state++;
	face_movement(object);
}

/* Keeps the obstacle on the carrier's back while it walks in; when its walk is over it stops; if the
   obstacle is hit the carrier lets it go. */
void woman_in_green_carrier_carry(struct object *object)
{
	if (object->woman_in_green_carrier.carried_obstacle->state & 0x80)
	{
		object->state = WOMAN_IN_GREEN_CARRIER_DONE;
		return;
	}
	struct object *carried_obstacle = object->woman_in_green_carrier.carried_obstacle;
	carried_obstacle->animation_flags |= ANIMATION_DRAW_NOW;
	carried_obstacle->x = object->x;
	carried_obstacle->y = object->y - 4;
	carried_obstacle->z = object->z + 64;
	if (--object->timer == 0)
	{
		object->timer = 16;
		object->x_speed = 0;
		object->y_speed = 0;
		object->state++;
	}
}

/* Plays the carrier's toss and sends the obstacle flying. */
void woman_in_green_carrier_set_down(struct object *object)
{
	object->animation = ANIMATION_RESTART | 4;
	object->woman_in_green_carrier.carried_obstacle->state = 2;
	object->state++;
}

/* When that animation ends, plays the carrier's next one. */
void woman_in_green_carrier_straighten(struct object *object)
{
	if (object->animation_flags & ANIMATION_ENDED)
	{
		object->animation = ANIMATION_RESTART | 3;
		object->state++;
	}
}

/* When that animation ends, sends the carrier off. */
void woman_in_green_carrier_done(struct object *object)
{
	if (!(object->animation_flags & ANIMATION_ENDED))
		return;
	object->flags = OBJECT_SHOWN;
	object->state = OBJECT_BEATEN;
	object->action = 0;
}
