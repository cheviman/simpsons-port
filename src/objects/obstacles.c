/**
 *    Name:        objects/obstacles.c
 *    Description: the obstacles: raising the floor, picked up, thrown and broken
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    01-01-2027
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (Konami, 1991), decompiled into C by tools/decompile.py with the names of
 *    symbols.txt.
 */
#include "game.h"

/* Runs the obstacle a fat goon carries and throws: carried, thrown, bouncing and breaking. */
void CONSOLE_ORIGINAL(carried_obstacle_update)(struct object *object, uint8_t state)
{
	switch (state)
	{
	case CARRIED_OBSTACLE_START:
		carried_obstacle_start(object);
		break;
	case CARRIED_OBSTACLE_HELD:
		carried_obstacle_held(object);
		break;
	case CARRIED_OBSTACLE_THROWN:
		carried_obstacle_thrown(object);
		break;
	case CARRIED_OBSTACLE_FLY:
		carried_obstacle_fly(object);
		break;
	case CARRIED_OBSTACLE_BOUNCE:
		carried_obstacle_bounce(object);
		break;
	case CARRIED_OBSTACLE_LAND:
		carried_obstacle_land(object);
		break;
	case CARRIED_OBSTACLE_SLIDE:
		carried_obstacle_slide(object);
		break;
	case CARRIED_OBSTACLE_BREAK_STEPS:
		if (game_rules.hidden_items)
			tossed_obstacle_drop_and_open(object);
		else
			carried_obstacle_break_steps(object);
		break;
	case OBJECT_BEATEN:
		carried_obstacle_break_steps(object);
		break;
	case CARRIED_OBSTACLE_DROP_STEPS:
	case OBJECT_HURT:
		carried_obstacle_drop_steps(object);
		break;
	}
	object_take_flinching_hit(object);
	carried_obstacle_check_floor(object);
	if (object->flags != OBJECT_FREE)
	{
		uint16_t screen_offset = object->x - PAST_LEFT(48);

		if (screen_offset >= SCREEN_SPAN(48, 48))
			object->flags = OBJECT_FREE;
	}
}

/* Runs an obstacle that raises the floor under it and can be picked up, thrown and broken. */
void obstacle_update(struct object *object, bool on_screen)
{
	if (remove_off_screen(object, on_screen))
	{
		switch (object->state)
		{
		case OBSTACLE_START:
			obstacle_start(object);
			break;
		case OBSTACLE_SETTLE:
			obstacle_settle(object);
			break;
		case OBSTACLE_LIE:
			obstacle_lie();
			break;
		case OBSTACLE_PICK_UP:
			obstacle_pick_up(object);
			break;
		case OBSTACLE_THROW:
			obstacle_throw(object);
			break;
		case OBSTACLE_FLY:
			obstacle_fly(object);
			break;
		case OBSTACLE_REBOUND:
			obstacle_rebound(object);
			break;
		case OBSTACLE_REBOUND_RISE:
			obstacle_rebound_rise(object);
			break;
		case OBSTACLE_REBOUND_FALL:
			obstacle_rebound_fall(object);
			break;
		case OBJECT_BEATEN:
			obstacle_smashed_steps(object);
			break;
		case OBJECT_HURT:
			obstacle_knocked_steps(object);
			break;
		}
		uint8_t state = object->state;
		if (!(state & 0x80) && state < OBSTACLE_THROW)
		{
			object_take_flinching_hit(object);
			if (object->state & 0x80)
				object->shadow_player = (object->shadow_player & ~OF_PLAYER) | (object->points & POINTS_PLAYER);
		}
		throwable_follow_floor(object);
	}
}

/* Runs a small object lying in the stage that a player can pick up and throw at the enemies. */
void throwable_update(struct object *object, bool on_screen)
{
	if (!remove_off_screen(object, on_screen))
		return;
	switch (object->state)
	{
	case THROWABLE_START:
		throwable_start(object);
		break;
	case THROWABLE_LIE:
	case THROWABLE_LIE_2:
		throwable_lie();
		break;
	case THROWABLE_PICK_UP:
		throwable_pick_up(object);
		break;
	case THROWABLE_THROW:
		throwable_throw(object);
		break;
	case THROWABLE_HURT_ENEMIES:
		check_hits_with_enemies(object);
		break;
	case THROWABLE_REBOUND:
		throwable_rebound(object);
		break;
	case THROWABLE_FALL:
		throwable_fall(object);
		break;
	case OBJECT_BEATEN:
	case OBJECT_HURT:
		throwable_stop_steps(object);
		break;
	}
	if (!(object->state & 0x80) && object->state > THROWABLE_LIE_2)
	{
		object_take_flinching_hit(object);
		throwable_check_hit(object);
	}
	throwable_follow_floor(object);
}

/* Runs an obstacle that raises the floor by 4 steps; nothing puts one in. */
void heavy_obstacle_update(struct object *object, bool on_screen)
{
	if (remove_off_screen(object, on_screen))
	{
		switch (object->state)
		{
		case HEAVY_OBSTACLE_START:
			heavy_obstacle_start(object);
			break;
		case HEAVY_OBSTACLE_IDLE:
			heavy_obstacle_idle();
			break;
		case HEAVY_OBSTACLE_HIT_STEPS:
		case HEAVY_OBSTACLE_HIT_STEPS_2:
			heavy_obstacle_hit_steps(object);
			break;
		case OBJECT_BEATEN:
			obstacle_smashed_steps(object);
			break;
		case OBJECT_HURT:
			obstacle_knocked_steps(object);
			break;
		}
		object_take_flinching_hit(object);
		uint8_t state = object->state;
		if (state & 0x80)
		{
			if (state == OBJECT_HURT && !(game.frame_count & 0x1F))
				queue_sound(SOUND_CRASH);
			object->shadow_player = (object->shadow_player & ~OF_PLAYER) | (object->points & POINTS_PLAYER);
		}
		throwable_follow_floor(object);
	}
}

/* Runs a throwable that smashes when it lands. */
void timed_throwable_update(struct object *object, uint8_t state)
{
	if (game_rules.hidden_items && object->x >= PAST_RIGHT(128))
	{
		object->flags = OBJECT_FREE;
		return;
	}
	switch (state)
	{
	case THROWABLE_START:
		throwable_start(object);
		break;
	case TIMED_THROWABLE_WAIT:
		timed_throwable_wait(object);
		break;
	case TIMED_THROWABLE_IDLE:
		timed_throwable_idle();
		break;
	case THROWABLE_PICK_UP:
		throwable_pick_up(object);
		break;
	case TIMED_THROWABLE_THROW:
		timed_throwable_throw(object);
		break;
	case THROWABLE_HURT_ENEMIES:
		check_hits_with_enemies(object);
		break;
	case THROWABLE_REBOUND:
		throwable_rebound(object);
		break;
	case TIMED_THROWABLE_FALL:
		timed_throwable_fall(object);
		break;
	case TIMED_THROWABLE_SMASH_END:
		timed_throwable_smash_end(object);
		break;
	case OBJECT_BEATEN:
	case OBJECT_HURT:
		heavy_obstacle_hit_steps(object);
		break;
	}
	if (!(object->state & 0x80) && object->state > TIMED_THROWABLE_IDLE)
	{
		object_take_flinching_hit(object);
		throwable_check_hit(object);
	}
	throwable_follow_floor(object);
}

/* Runs a cemetery obstacle that raises the floor and breaks when hit, some into food. */
void cemetery_obstacle_update(struct object *object, uint8_t state)
{
	switch (state)
	{
	case CEMETERY_OBSTACLE_START:
		cemetery_obstacle_start(object);
		break;
	case CEMETERY_OBSTACLE_RAISE_FLOOR:
		cemetery_obstacle_raise_floor(object);
		break;
	case CEMETERY_OBSTACLE_WAIT_BOSS:
		cemetery_obstacle_wait_boss(object);
		break;
	case CEMETERY_OBSTACLE_IDLE:
		cemetery_obstacle_idle();
		break;
	case OBJECT_BEATEN:
	case OBJECT_HURT:
		cemetery_obstacle_broken_steps(object);
		break;
	}
	object_take_flinching_hit(object);
	check_hits_with_enemies(object);
	object_take_flinching_hit(object);
}

/* Runs an obstacle held by another object, dropped when the holder is hit or tossed after a moment. */
void tossed_obstacle_update(struct object *object, uint8_t state)
{
	switch (state)
	{
	case CARRIED_OBSTACLE_START:
		carried_obstacle_start(object);
		break;
	case TOSSED_OBSTACLE_HELD:
		tossed_obstacle_held(object);
		break;
	case TOSSED_OBSTACLE_TOSS:
		tossed_obstacle_toss(object);
		break;
	case CARRIED_OBSTACLE_FLY:
		carried_obstacle_fly(object);
		break;
	case CARRIED_OBSTACLE_BOUNCE:
		carried_obstacle_bounce(object);
		break;
	case CARRIED_OBSTACLE_LAND:
		carried_obstacle_land(object);
		break;
	case CARRIED_OBSTACLE_SLIDE:
		carried_obstacle_slide(object);
		break;
	case OBJECT_BEATEN:
		carried_obstacle_break_steps(object);
		break;
	case OBJECT_HURT:
		carried_obstacle_drop_steps(object);
		break;
	case 0xFD:
		tossed_obstacle_drop_and_open(object);
		break;
	}
	object_take_flinching_hit(object);
	carried_obstacle_check_floor(object);
	remove_off_screen(object, false);
}

/* Runs a throwable that bounces once when it lands. */
void bouncing_throwable_update(struct object *object, uint8_t state)
{
	switch (state)
	{
	case BOUNCING_THROWABLE_START:
		bouncing_throwable_start(object);
		break;
	case BOUNCING_THROWABLE_LIE:
	case BOUNCING_THROWABLE_LIE_2:
		bouncing_throwable_lie();
		break;
	case BOUNCING_THROWABLE_PICK_UP:
		bouncing_throwable_pick_up(object);
		break;
	case BOUNCING_THROWABLE_THROW:
		bouncing_throwable_throw(object);
		break;
	case BOUNCING_THROWABLE_FLY:
		bouncing_throwable_fly(object);
		break;
	case THROWABLE_REBOUND:
		throwable_rebound(object);
		break;
	case THROWABLE_FALL:
		throwable_fall(object);
		break;
	case OBJECT_BEATEN:
	case OBJECT_HURT:
		throwable_stop_steps(object);
		break;
	}
	throwable_follow_floor(object);
	remove_off_screen(object, false);
}

/* Runs an obstacle thrown into Dreamland that then lies as an obstacle to pick up. */
void dreamland_obstacle_update(struct object *object, uint8_t state)
{
	switch (state)
	{
	case DREAMLAND_OBSTACLE_START:
		dreamland_obstacle_start(object);
		break;
	case DREAMLAND_OBSTACLE_DROP_STEPS:
		dreamland_obstacle_drop_steps(object);
		break;
	case DREAMLAND_OBSTACLE_IDLE:
		dreamland_obstacle_idle();
		break;
	case DREAMLAND_OBSTACLE_PICK_UP:
		dreamland_obstacle_pick_up(object);
		break;
	case OBSTACLE_THROW:
		obstacle_throw(object);
		break;
	case OBSTACLE_FLY:
		obstacle_fly(object);
		break;
	case OBSTACLE_REBOUND:
		obstacle_rebound(object);
		break;
	case OBSTACLE_REBOUND_RISE:
		obstacle_rebound_rise(object);
		break;
	case OBSTACLE_REBOUND_FALL:
		obstacle_rebound_fall(object);
		break;
	case OBJECT_BEATEN:
		obstacle_smashed_steps(object);
		break;
	case OBJECT_HURT:
		obstacle_knocked_steps(object);
		break;
	}
	throwable_follow_floor(object);
	if (object->flags != OBJECT_FREE)
	{
		uint16_t screen_offset = object->x - PAST_LEFT(0);

		if (screen_offset >= SCREEN_SPAN(0, 128))
			object->flags = OBJECT_FREE;
	}
}

/* Runs the cemetery obstacle's breaking by its substep. */
void cemetery_obstacle_broken_steps(struct object *object)
{
	switch (object->action_step)
	{
	case CEMETERY_OBSTACLE_BREAK:
		cemetery_obstacle_break(object);
		return;
	case CEMETERY_OBSTACLE_VANISH:
		cemetery_obstacle_vanish(object);
		return;
	case CEMETERY_OBSTACLE_FOOD_FALL:
		cemetery_obstacle_food_fall(object);
		return;
	}
	unreachable();
}

/* Breaks the obstacle with its sound, gives the floor back, and either jumps out as food or vanishes. */
void cemetery_obstacle_break(struct object *object)
{
	spawn_list_2_child(object, cemetery_obstacle_break_child);
	queue_sound(SOUND_BURST);
	obstacle_restore_floor(object);
	if (!object->cemetery_obstacle.holds_food)
	{
		object->timer = 16;
		object->action_step++;
		return;
	}
	if (game_rules.hidden_items && !(object->cemetery_obstacle.holds_food & 1))
	{
		object->parameter = ANIMATION_RESTART | 38;
		object->type = OBJECT_TYPE_TIMED_THROWABLE;
		object->state = 0;
		object->action = 0;
		object->action_step = 0;
		return;
	}
	object->z_speed = PIXELS(8);
	object->kind = KIND_FOOD;
	object->parameter = (object->parameter & 1) * 2;
	object->animation = object->parameter | ANIMATION_RESTART;
	object->action_step = CEMETERY_OBSTACLE_FOOD_FALL;
}

/* Takes the broken obstacle away after 16 frames. */
void cemetery_obstacle_vanish(struct object *object)
{
	if (--object->timer == 0)
		object->flags = OBJECT_FREE;
}

/* Lets the food fall and, on landing, turns the object into food lying on the floor. */
void cemetery_obstacle_food_fall(struct object *object)
{
	if (apply_gravity(object))
	{
		object->type = OBJECT_TYPE_FOOD;
		object->state = 0;
		if (game_rules.hidden_items)
		{
			object->action = 0;
			object->action_step = 0;
		}
	}
}

/* Sets a cemetery obstacle up at the x its spawn's state picks, deciding by the players' scores whether
   it holds food. */
void cemetery_obstacle_start(struct object *object)
{
	start_object_from_setup(object, cemetery_obstacle_setup);
	object->y -= 2;
	object->attributes = OBJECT_PRIORITY_1;
	if (game_rules.hidden_items && object->parameter & 0x80)
	{
		object->cemetery_obstacle.holds_food = 1;
		object->state++;
		return;
	}
	object->cemetery_obstacle.holds_food = cemetery_obstacle_food[((game.player_variables[0].score % 10 + game.player_variables[1].score % 10 + game.player_variables[2].score % 10 + game.player_variables[3].score % 10) & 7) * 8 + object->parameter];
	object->x = cemetery_obstacle_xs[object->parameter];
	object->state++;
}

/* Once on screen, raises the floor under it by 2 steps. */
void CONSOLE_ORIGINAL(cemetery_obstacle_raise_floor)(struct object *object)
{
	if (X_BETWEEN(object->x, PAST_LEFT(64), PAST_RIGHT(-32)))
	{
		if (!obstacle_raise_floor(object, 2))
			object->state++;
	}
}

/* Gives the floor back once the stage's boss is beaten. */
void cemetery_obstacle_wait_boss(struct object *object)
{
	if (game_rules.hidden_items && game.scene != 4)
	{
		if (object->x < PAST_LEFT(0))
			object->flags = OBJECT_FREE;
		return;
	}
	if (game.boss_beaten)
	{
		obstacle_restore_floor(object);
		object->state++;
	}
	cemetery_obstacle_idle();
}

/* Does nothing. */
void cemetery_obstacle_idle(void)
{
}

/* Unused: sets up the obstacle (animation by its spawn's state) and raises the floor under it by 4
   steps. */
void heavy_obstacle_start(struct object *object)
{
	start_object_from_setup(object, obstacle_setup);
	object->attack = HIT_NONE;
	object->animation = object->parameter | ANIMATION_RESTART;
	object->parameter = object->animation + 1;
	object->y -= 2;
	if (!obstacle_raise_floor(object, 4))
	{
		object->state++;
		heavy_obstacle_idle();
	}
}

/* Unused: does nothing while the obstacle stands. */
void heavy_obstacle_idle(void)
{
}

/* Runs a timed throwable's smashing (or the unused heavy obstacle's), then its end. */
void heavy_obstacle_hit_steps(struct object *object)
{
	switch (object->action)
	{
	case OBSTACLE_SMASH:
		obstacle_smash(object);
		return;
	case OBSTACLE_SMASH_END:
		if (game_rules.knock_far)
			obstacle_smash_hit(object);
		else
			obstacle_smash_end(object);
		return;
	case OBSTACLE_SMASH_END + 1:
		obstacle_smash_end(object);
		return;
	}
	unreachable();
}

/* Turns the object into a smash with its sound, hurting the enemies it touches. */
void obstacle_smash(struct object *object)
{
	queue_sound(SOUND_BURST);
	object->flags = OBJECT_SHOWN;
	object->x_speed = 0;
	object->action++;
	if (game_rules.knock_far)
	{
		object->kind = KIND_MOE;
		object->animation = ANIMATION_RESTART | 7;
		return;
	}
	take_hit_box(object, obstacle_smash_box);
	object->kind = KIND_SMITHERS;
	object->animation = ANIMATION_RESTART | 34;
	check_hits_with_enemies(object);
}

/* When the smash's animation ends, takes the object away. */
void obstacle_smash_end(struct object *object)
{
	if (object->animation_flags & ANIMATION_ENDED)
		object->flags = OBJECT_FREE;
}

/* Counts its timer down, then starts falling. */
void timed_throwable_wait(struct object *object)
{
	if (!(game_rules.hidden_items && object->parameter & 0x80) && --object->timer == 0)
		object->state = TIMED_THROWABLE_FALL;
	timed_throwable_idle();
}

/* Does nothing while it lies. */
void timed_throwable_idle(void)
{
}

/* Thrown: shows its flying animation and hurts the enemies it touches. */
void timed_throwable_throw(struct object *object)
{
	object->flags = OBJECT_SHOWN;
	object->carried = false;
	object->animation = (object->animation + 1) | ANIMATION_RESTART;
	take_hit_box(object, timed_throwable_throw_box);
	object->state++;
	check_hits_with_enemies(object);
}

/* Falls and, on landing, smashes with its sound. */
void timed_throwable_fall(struct object *object)
{
	if (!apply_gravity(object))
		return;
	queue_sound(SOUND_BURST);
	object->x_speed = 0;
	object->flags = OBJECT_SHOWN | OBJECT_HITTABLE;
	take_hit_box(object, game_rules.knock_far ? timed_throwable_fall_box : obstacle_smash_box);
	object->kind = KIND_SMITHERS;
	object->animation = ANIMATION_RESTART | 10;
	object->state++;
}

/* Takes the smash away when its animation ends. */
void timed_throwable_smash_end(struct object *object)
{
	object->flags = OBJECT_SHOWN;
	if (object->animation_flags & ANIMATION_ENDED)
		object->flags = OBJECT_FREE;
}

/* While carried, drops when the carrier is hit. */
void carried_obstacle_held(struct object *object)
{
	if (object->parent->state == ENEMY_REACT)
	{
		object->state = OBJECT_HURT;
		object->action = 0;
	}
}

/* Starts the obstacle's flight when thrown. */
void carried_obstacle_thrown(struct object *object)
{
	object->flags = OBJECT_SHOWN | OBJECT_HITTABLE | OBJECT_IN_AIR;
	object->state++;
}

/* The obstacle is beaten where it hits, with a sound. */
static void carried_obstacle_crash(struct object *object, uint8_t action)
{
	object->x_speed = 0;
	object->y_speed = 0;
	object->state = OBJECT_BEATEN;
	object->flags = OBJECT_SHOWN;
	object->action = action;
	queue_sound(SOUND_CRASH);
}

/* Breaks the flying obstacle with its sound at a wall or a missing floor, else follows the floor's
   height and priority. */
void carried_obstacle_check_floor(struct object *object)
{
	if (object->flags == OBJECT_FREE || (object->state & 0x80))
		return;
	game.thrown_cell_here = floor_at_offset(object, 0);
	if (game.thrown_cell_here & 0x80)
	{
		carried_obstacle_crash(object, CARRIED_OBSTACLE_BREAK);
		return;
	}
	object->floor_z = FLOOR_HEIGHT(game.thrown_cell_here);
	if (thrown_object_take_floor(object))
		return;
	if (game.thrown_cell_ahead & 0x80)
	{
		carried_obstacle_crash(object, CARRIED_OBSTACLE_BREAK);
		return;
	}
	if (thrown_object_over_next_floor(object))
		return;
	carried_obstacle_crash(object, 0);
}

/* Sets up the obstacle with the animation its spawn's state gives, facing as its carrier. */
void carried_obstacle_start(struct object *object)
{
	start_object_from_setup(object, carried_obstacle_setup);
	object->flags = OBJECT_SHOWN;
	object->animation = object->parameter | ANIMATION_RESTART;
	object->parameter = object->animation + 1;
	if (object->parent->attributes & OBJECT_FACES_LEFT)
		object->attributes |= OBJECT_FACES_LEFT;
	object->timer = 8;
	object->state++;
}

/* Runs the obstacle's breaking, then its end. */
void carried_obstacle_break_steps(struct object *object)
{
	switch (object->action)
	{
	case CARRIED_OBSTACLE_BREAK:
		obstacle_break(object);
		return;
	case CARRIED_OBSTACLE_BREAK_END:
		obstacle_break_end(object);
		return;
	}
	unreachable();
}

/* Stops the object and starts its breaking animation. */
void obstacle_break(struct object *object)
{
	object->x_speed = 0;
	object->z_speed = 0;
	object->animation = ANIMATION_RESTART;
	object->action++;
}

/* Takes the object away when its breaking animation ends. */
void obstacle_break_end(struct object *object)
{
	if (object->animation_flags & ANIMATION_ENDED)
		object->flags = OBJECT_FREE;
}

/* Runs the dropped obstacle's fall and breaking, one step at a time. */
void carried_obstacle_drop_steps(struct object *object)
{
	switch (object->action)
	{
	case OBSTACLE_FALL_AND_BREAK:
		obstacle_fall_and_break(object);
		return;
	case CARRIED_OBSTACLE_DROP_OBSTACLE_BREAK:
		obstacle_break(object);
		return;
	case CARRIED_OBSTACLE_DROP_OBSTACLE_BREAK_END:
		obstacle_break_end(object);
		return;
	}
	unreachable();
}

/* Falls and, on landing, plays its sound and goes on to break. */
void obstacle_fall_and_break(struct object *object)
{
	if (!apply_gravity(object))
		return;
	queue_sound(SOUND_CRASH);
	object->action++;
}

/* While held, drops when the holder is hit. */
void tossed_obstacle_held(struct object *object)
{
	if (object->parent->state & 0x80)
	{
		object->state = game_rules.hidden_items ? 0xFD : OBJECT_HURT;
		object->action = 0;
	}
}

/* After 8 frames, is tossed to the left. */
void tossed_obstacle_toss(struct object *object)
{
	if (--object->timer == 0)
	{
		object->flags = OBJECT_SHOWN | OBJECT_HITTABLE | OBJECT_IN_AIR;
		object->x_speed = -PIXELS(3);
		object->z_speed = PIXELS(3);
		object->state++;
	}
}

/* Puts out the flying obstacle's hit box (stronger with 3 or more players) and its flying animation. */
void carried_obstacle_fly(struct object *object)
{
	take_hit_box(object, carried_obstacle_fly_box);
	if (game.player_count >= 3)
		object->damage = 16;
	object->animation = object->parameter | ANIMATION_RESTART;
	object->state++;
	face_movement(object);
}

/* Falls and, on landing, bounces up again with its sound. */
void carried_obstacle_bounce(struct object *object)
{
	if (!apply_gravity(object))
		return;
	object->z_speed = PIXELS(5);
	object->flags |= OBJECT_IN_AIR;
	queue_sound(SOUND_CRASH);
	object->state++;
}

/* Falls and lands again with its sound. */
void carried_obstacle_land(struct object *object)
{
	if (!apply_gravity(object))
		return;
	queue_sound(SOUND_CRASH);
	object->state++;
}

/* Slides along the floor, falling again off an edge, and breaks once it stops. */
void carried_obstacle_slide(struct object *object)
{
	if (object->z != object->floor_z)
	{
		object->state--;
		object->flags |= OBJECT_IN_AIR;
	}
	if (object->x_speed == 0)
	{
		object->state = OBJECT_BEATEN;
		object->action = 0;
		object->flags = OBJECT_SHOWN;
	}
}

/* Stops a thrown object in flight when something hits it. */
void throwable_check_hit(struct object *object)
{
	if (object->state == THROWABLE_HURT_ENEMIES && (object->flags & OBJECT_WAS_HIT))
	{
		object->state = OBJECT_HURT;
		object->action = 0;
	}
}

/* Runs a throwable's end: the stop, then its last step. */
void throwable_stop_steps(struct object *object)
{
	switch (object->action)
	{
	case THROWABLE_STOP:
		throwable_stop(object);
		return;
	case THROWABLE_STOP_END:
		throwable_stop_end(object);
		return;
	}
	unreachable();
}

/* Stops the throwable with a little hop and starts its end animation. */
void throwable_stop(struct object *object)
{
	object->flags = OBJECT_SHOWN;
	object->x_speed = 0;
	object->z_speed = PIXELS(1) / 2;
	object->animation = ANIMATION_RESTART;
	object->action++;
}

/* Takes the throwable away when its end animation ends. */
void throwable_stop_end(struct object *object)
{
	if (object->animation_flags & ANIMATION_ENDED)
		object->flags = OBJECT_FREE;
}

/* Sets up a throwable with the animation its spawn's state gives. */
void throwable_start(struct object *object)
{
	start_object_from_setup(object, throwable_setup);
	object->shadow_player = 2;
	object->animation = object->parameter | ANIMATION_RESTART;
	object->blocked++;
	object->state++;
}

/* Does nothing while the throwable lies or is carried. */
void throwable_lie(void)
{
}

/* Picked up: marks it carried. */
void throwable_pick_up(struct object *object)
{
	object->blocked = 0;
	object->carried = true;
	object->flags = OBJECT_SHOWN;
	object->state--;
}

/* Thrown: shows its flying animation with its hit box, facing its way. */
void throwable_throw(struct object *object)
{
	object->flags = OBJECT_SHOWN;
	object->carried = false;
	object->animation = (object->animation + 1) | ANIMATION_RESTART;
	take_hit_box(object, throwable_throw_box);
	object->state++;
	face_movement(object);
	check_hits_with_enemies(object);
}

/* Bounces a thrown thing up and back toward the one who threw it. */
static void bounce_back_from_thrower(struct object *object)
{
	object->z_speed = PIXELS(6);
	object->x_speed = PIXELS(1);
	if (!(object->parent->attributes & OBJECT_FACES_LEFT))
		object->x_speed = -object->x_speed;
}

/* Bounces the throwable up and back after it hits something. */
void throwable_rebound(struct object *object)
{
	object->flags = OBJECT_SHOWN | OBJECT_IN_AIR;
	take_hit_box(object, throwable_rebound_box);
	bounce_back_from_thrower(object);
	uint8_t cell = floor_at_offset(object, 0);
	object->floor_z = FLOOR_HEIGHT(cell);
	object->animation = (object->animation + 1) | ANIMATION_RESTART;
	object->state++;
}

/* Falls back to the floor, hurting enemies on the way down, then ends. */
void throwable_fall(struct object *object)
{
	if (apply_gravity(object))
	{
		object->state = OBJECT_HURT;
		object->action = 0;
		return;
	}
	if (object->z_speed < 0)
		check_hits_with_enemies(object);
}

/* While something is carried it has the priority of the one who carries it. True if it is so. */
bool thrown_object_carried(struct object *object)
{
	if (object->carried)
	{
		/* (while the player bends down for it, it is no one's yet) */
		game.thrown_cell_here = object->parent != NULL ? object->parent->attributes & OBJECT_PRIORITY : 0;
		object->attributes = (object->attributes & ~OBJECT_PRIORITY) | game.thrown_cell_here;
		return true;
	}
	return false;
}

/* Marks whether a thrown object is in the air over its floor and keeps the floor cell ahead of it; true
   when that cell is the one under it. */
bool thrown_object_take_floor(struct object *object)
{
	if (object->z != object->floor_z)
		object->flags |= OBJECT_IN_AIR;
	else
		object->flags &= ~OBJECT_IN_AIR;
	game.thrown_cell_ahead = floor_ahead(object);
	if (game.thrown_cell_ahead == game.thrown_cell_here)
		return true;
	return false;
}

/* A thrown object that is higher than the floor ahead takes that floor's priority. True if it is so. */
bool thrown_object_over_next_floor(struct object *object)
{
	uint16_t height_ahead = FLOOR_HEIGHT(game.thrown_cell_ahead);
	uint16_t height = object->z;

	if (height_ahead < height)
	{
		object->attributes = (object->attributes & ~OBJECT_PRIORITY) | (game.thrown_cell_ahead & 0x30);
		return true;
	}
	return false;
}

/* Keeps a thrown object on the floor under it, or with who carries it. False, with its x speed stopped,
   where there is no floor under or ahead of it or the floor ahead is another cell that is not below it. */
bool thrown_object_stays_on_floor(struct object *object)
{
	if (thrown_object_carried(object))
		return true;
	game.thrown_cell_here = floor_at_offset(object, 0);
	if (!(game.thrown_cell_here & 0x80))
	{
		object->floor_z = FLOOR_HEIGHT(game.thrown_cell_here);
		if (thrown_object_take_floor(object))
			return true;
		if (!(game.thrown_cell_ahead & 0x80))
		{
			if (thrown_object_over_next_floor(object))
				return true;
		}
	}
	object->x_speed = 0;
	return false;
}

/* Keeps a throwable on its floor (or its carrier's priority while carried), ending it where there is no
   floor under or ahead of it, or the floor ahead is another cell that is not below it. */
void throwable_follow_floor(struct object *object)
{
	if (object->flags == OBJECT_FREE || object->blocked != 0)
		return;
	if (thrown_object_stays_on_floor(object))
		return;
	object->state = 0xFE;
}

/* Sets an obstacle up by its spawn's state and, once on screen, raises the floor under it by its height. */
void obstacle_start(struct object *object)
{
	if (object->action != 0)
	{
		if (X_BETWEEN(object->x, PAST_LEFT(64), PAST_RIGHT(0)))
		{
			object->y -= 2;
			object->animation_flags = ANIMATION_DRAW_NOW;
			if (!obstacle_raise_floor(object, object->obstacle.height))
				object->state++;
		}
	}
	else
	{
		start_object_from_setup(object, obstacle_setup);
		object->obstacle.height = obstacle_heights[object->parameter / 2];
		object->animation = object->parameter | ANIMATION_RESTART;
		object->parameter = object->animation + 1;
		if (object->carried)
		{
			object->state++;
			return;
		}
		object->action++;
		object->obstacle.floor_raised++;
	}
}

/* Runs the obstacle's smashing by its substep. */
void obstacle_smashed_steps(struct object *object)
{
	switch (object->action_step)
	{
	case OBSTACLE_SMASHED:
		obstacle_smashed(object);
		return;
	case OBSTACLE_SMASHED_END:
		obstacle_smashed_end(object);
		return;
	}
	unreachable();
}

/* Smashes the obstacle with its sound, giving the floor back, and starts its breaking animation. */
void obstacle_smashed(struct object *object)
{
	queue_sound(SOUND_BURST);
	object->x_speed = 0;
	object->y_speed = 0;
	object->z_speed = 0;
	if (object->obstacle.floor_raised)
		obstacle_restore_floor(object);
	object->animation = ANIMATION_RESTART;
	object->action_step++;
}

/* Takes the smashed obstacle away when its animation ends. */
void obstacle_smashed_end(struct object *object)
{
	if (object->animation_flags & ANIMATION_ENDED)
		object->flags = OBJECT_FREE;
}

/* Runs the knocked obstacle's knock and fall, hurting the enemies it touches. */
void obstacle_knocked_steps(struct object *object)
{
	switch (object->action)
	{
	case OBSTACLE_KNOCKED:
		obstacle_knocked(object);
		break;
	case OBSTACLE_KNOCKED_FALL:
		obstacle_knocked_fall(object);
		break;
	}
	check_hits_with_enemies(object);
}

/* Sends the obstacle sliding away from what hit it, with its hit box. */
void obstacle_knocked(struct object *object)
{
	if (object->obstacle.floor_raised)
		obstacle_restore_floor(object);
	object->flags = OBJECT_SHOWN;
	take_hit_box(object, obstacle_knocked_box);
	object->animation = object->parameter | ANIMATION_RESTART;
	object->x_speed = PIXELS(4);
	if (object->x <= object->hit_by->x)
		object->x_speed = -object->x_speed;
	object->action_step = 0;
	object->action++;
}

/* Falls while sliding, hurting the enemies it touches. */
void obstacle_knocked_fall(struct object *object)
{
	apply_gravity(object);
	check_hits_with_enemies(object);
}

/* Raises the 3 floor cells under the object by raise_steps; if they differ or would overflow, the object
   breaks instead. */
bool obstacle_raise_floor(struct object *object, uint8_t raise_steps)
{
	game.floor_raise_height = raise_steps;
	uint8_t row = floor_cell_under(object);
	object->obstacle.floor_cell = FLOOR_CELL_AT(game.floor_cell_column, row);
	object->obstacle.floor_column = game.floor_cell_column;
	object->obstacle.floor_row = row;
	object->obstacle.floor_taken = true;
	uint8_t floor_columns_left = 3;
	uint8_t column = object->obstacle.floor_column - 1;
	for (;;)
	{
		if (FLOOR_CELL_AT(column, row) != object->obstacle.floor_cell || FLOOR_CELL_AT(column, row + 1) != object->obstacle.floor_cell)
		{
			object->state = OBJECT_BEATEN;
			return true;
		}
		column++;
		floor_columns_left--;
		if (floor_columns_left != 0)
			continue;
		floor_columns_left = 3;
		column = object->obstacle.floor_column - 1;
		uint8_t raised_cell = (object->obstacle.floor_cell & 0xF) + game.floor_raise_height;
		if (raised_cell >= 0x10)
		{
			object->state = OBJECT_BEATEN;
			return true;
		}
		do
		{
			FLOOR_CELL_AT(column, row) = raised_cell;
			column++;
			floor_columns_left--;
		} while (floor_columns_left != 0);
		object->obstacle.floor_raised++;
		return false;
	}
}

/* Gives the 3 floor cells under the object their old value back, if it took them. */
void obstacle_restore_floor(struct object *object)
{
	uint8_t column = object->obstacle.floor_column - 1;
	uint8_t row = object->obstacle.floor_row;
	uint8_t old_cell = object->obstacle.floor_cell;

	if (object->obstacle.floor_taken)
		for (uint8_t floor_columns_left = 3; floor_columns_left != 0; floor_columns_left--)
		{
			FLOOR_CELL_AT(column, row) = old_cell;
			column++;
		}
	object->obstacle.floor_raised = 0;
}

/* Gives the obstacle its standing hit box, raising the floor first if needed. */
void obstacle_settle(struct object *object)
{
	if (object->carried || object->action != 0)
	{
		take_hit_box(object, obstacle_settle_box);
		object->state++;
		obstacle_lie();
		return;
	}
	if (!obstacle_raise_floor(object, 4))
	{
		take_hit_box(object, obstacle_settle_box);
		object->state++;
		obstacle_lie();
	}
}

/* Does nothing while the obstacle stands. */
void obstacle_lie(void)
{
}

/* Picked up: gives the floor under it back. */
void obstacle_pick_up(struct object *object)
{
	object->flags = OBJECT_SHOWN;
	obstacle_restore_floor(object);
	object->state--;
}

/* Thrown: puts out its hit box (or, already on the floor, smashes). */
void obstacle_throw(struct object *object)
{
	object->flags = OBJECT_SHOWN;
	if (object->z <= FLOOR_HEIGHT(floor_at_offset(object, 0)))
	{
		object->x_speed = 0;
		object->state = OBJECT_BEATEN;
		return;
	}
	take_hit_box(object, obstacle_knocked_box);
	object->carried = false;
	object->state++;
	check_hits_with_enemies(object);
}

/* Flies until it lands, then bounces once more. */
void obstacle_fly(struct object *object)
{
	if (apply_gravity(object))
	{
		object->z_speed = PIXELS(4);
		object->animation = object->parameter | ANIMATION_RESTART;
		object->state = OBJECT_HURT;
		object->action = 1;
	}
	check_hits_with_enemies(object);
}

/* Bounces the thrown obstacle up and back after it hits something. */
void obstacle_rebound(struct object *object)
{
	object->flags = OBJECT_SHOWN;
	object->carried = false;
	bounce_back_from_thrower(object);
	object->state++;
}

/* Rises after the rebound; when it starts falling, puts its hit box back out. */
void obstacle_rebound_rise(struct object *object)
{
	apply_gravity(object);
	if (object->z_speed >= 0)
		return;
	take_hit_box(object, obstacle_knocked_box);
	object->state++;
	check_hits_with_enemies(object);
}

/* Falls and, on landing, bounces on the way it was going. */
void obstacle_rebound_fall(struct object *object)
{
	if (!apply_gravity(object))
	{
		check_hits_with_enemies(object);
		return;
	}
	int8_t rebound_x_speed_high = object->x_speed >> 8;
	object->x_speed = PIXELS(4);
	if (rebound_x_speed_high < 0)
		object->x_speed = -object->x_speed;
	object->z_speed = PIXELS(4);
	object->animation = object->parameter | ANIMATION_RESTART;
	object->state = OBJECT_HURT;
	object->action = 1;
	check_hits_with_enemies(object);
}

/* Unused: marks the obstacle not carried and falls; goes to the next state once it lands. */
void unused_obstacle_fall(struct object *object)
{
	object->carried = false;
	if (apply_gravity(object))
		object->state++;
}

/* Unused: falls; the next state once it lands. */
void unused_obstacle_keep_falling(struct object *object)
{
	if (apply_gravity(object))
		object->state++;
}

/* Unused: takes its first animation and goes to the next state. */
void unused_obstacle_restart_animation(struct object *object)
{
	object->animation = ANIMATION_RESTART;
	object->state++;
}

/* Unused: removes the object when its animation ends. */
void unused_obstacle_vanish_at_animation_end(struct object *object)
{
	if (object->animation_flags & ANIMATION_ENDED)
		object->flags = OBJECT_FREE;
}

/* Sets up the throwable that bounces once. */
void bouncing_throwable_start(struct object *object)
{
	start_object_from_setup(object, bouncing_throwable_setup);
	object->bouncing_throwable.flight_count = 1;
	object->blocked++;
	object->state++;
	bouncing_throwable_lie();
}

/* Does nothing while it lies or is carried. */
void bouncing_throwable_lie(void)
{
}

/* Picked up: marks it carried (hidden for one kind of carrier). */
void bouncing_throwable_pick_up(struct object *object)
{
	object->blocked = 0;
	object->carried = true;
	object->flags = OBJECT_SHOWN;
	if (object->bouncing_throwable.carrier_kind == 2)
		object->flags = OBJECT_HIDDEN;
	object->state--;
}

/* Thrown: shows its flying animation with its hit box. */
void bouncing_throwable_throw(struct object *object)
{
	object->flags = OBJECT_SHOWN;
	object->carried = false;
	object->animation = (object->animation + 1) | ANIMATION_RESTART;
	take_hit_box(object, bouncing_throwable_throw_box);
	object->state++;
	face_movement(object);
	check_hits_with_enemies(object);
}

/* Flies, bouncing once on landing, hurting the enemies it touches. */
void bouncing_throwable_fly(struct object *object)
{
	if (apply_gravity(object) && object->bouncing_throwable.flight_count != 0)
	{
		object->bouncing_throwable.flight_count--;
		object->z_speed = PIXELS(2);
		object->flags = OBJECT_SHOWN | OBJECT_IN_AIR;
	}
	check_hits_with_enemies(object);
}

/* Sets up a hidden Dreamland obstacle: its animation, its wait and its x. */
void dreamland_obstacle_start(struct object *object)
{
	start_object_from_setup(object, dreamland_obstacle_setup);
	object->flags = OBJECT_HIDDEN;
	object->floor_z = 0;
	object->attributes = OBJECT_PRIORITY_1;
	const struct obstacle_drop *obstacle_drop = &dreamland_obstacle_drops[object->parameter];
	object->dreamland_obstacle.drop_animation = obstacle_drop->animation;
	object->animation = object->dreamland_obstacle.drop_animation;
	object->parameter = object->dreamland_obstacle.drop_animation;
	object->timer = obstacle_drop->wait;
	object->x = obstacle_drop->x;
	object->blocked++;
	object->state++;
	dreamland_obstacle_idle();
}

/* Does nothing while it lies. */
void dreamland_obstacle_idle(void)
{
}

/* Runs the obstacle's throw-in by its substep. */
void dreamland_obstacle_drop_steps(struct object *object)
{
	switch (object->action_step)
	{
	case DREAMLAND_OBSTACLE_THROW_IN:
		dreamland_obstacle_throw_in(object);
		return;
	case DREAMLAND_OBSTACLE_LAND:
		dreamland_obstacle_land(object);
		return;
	case DREAMLAND_OBSTACLE_SETTLE:
		dreamland_obstacle_settle(object);
		return;
	}
	unreachable();
}

/* After its wait, is thrown in with its sound. */
void dreamland_obstacle_throw_in(struct object *object)
{
	if (--object->timer != 0)
		return;
	queue_sound(SOUND_FALL);
	object->flags = OBJECT_SHOWN | OBJECT_HITTABLE | OBJECT_IN_AIR;
	object->x_speed = PIXELS(3);
	object->z_speed = -PIXELS(1);
	object->action_step++;
}

/* Lands with its sound and stops. */
void dreamland_obstacle_land(struct object *object)
{
	if (!apply_gravity(object))
		return;
	object->animation = object->dreamland_obstacle.drop_animation + 1;
	queue_sound(SOUND_THUD);
	object->x_speed = 0;
	object->action_step++;
}

/* When its landing animation ends, stands as an obstacle to pick up. */
void dreamland_obstacle_settle(struct object *object)
{
	object->flags = OBJECT_SHOWN;
	if (!(object->animation_flags & ANIMATION_ENDED))
		return;
	object->animation = object->dreamland_obstacle.drop_animation + 2;
	object->flags = OBJECT_SHOWN | OBJECT_HITTABLE;
	take_hit_box(object, obstacle_settle_box);
	object->action = 0;
	object->action_step = 0;
	object->state = DREAMLAND_OBSTACLE_IDLE;
}

/* Picked up: shows its first animation again. */
void dreamland_obstacle_pick_up(struct object *object)
{
	object->flags = OBJECT_SHOWN;
	object->animation = object->dreamland_obstacle.drop_animation;
	object->state--;
}

/* An obstacle that was dropped: it falls, breaks open and lets a food out. */
void tossed_obstacle_drop_and_open(struct object *object)
{
	switch (object->action)
	{
	case 0:
		obstacle_fall_and_break(object);
		return;
	case 1:
		object->x_speed = 0;
		object->z_speed = 0;
		object->animation = ANIMATION_RESTART;
		spawn_child_object(object, tossed_obstacle_food_child_object);
		object->action++;
		return;
	case 2:
		obstacle_break_end(object);
		return;
	}
}

/* As the burst is at its widest it hits all the enemies around. */
void obstacle_smash_hit(struct object *object)
{
	if (object->animation_flags & ANIMATION_MARK)
	{
		take_hit_box(object, obstacle_smash_box);
		object->action++;
		check_hits_with_enemies(object);
	}
	obstacle_smash_end(object);
}
