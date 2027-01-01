/**
 *    Name:        bosses/krusty_balloon.c
 *    Description: the krusty balloon (stage 2's boss) and what it throws
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    01-01-2027
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (Konami, 1991), decompiled into C by tools/decompile.py with the names of
 *    symbols.txt.
 */
#include "game.h"

/* Stage 2's boss: checks its hits, runs its state (coming in, chasing, attacking, throwing, stomping,
   waiting, flinching, knocked up, beaten), stays in the arena and changes colour as its health drops. */
void krusty_balloon(struct object *object)
{
	object->flags |= OBJECT_ZOOMED;
	krusty_balloon_check_hit(object);
	switch (object->state)
	{
	case KRUSTY_BALLOON_COME_IN:
		krusty_balloon_come_in(object);
		break;
	case KRUSTY_BALLOON_CHASE:
		krusty_balloon_chase(object);
		break;
	case KRUSTY_BALLOON_ATTACK:
		krusty_balloon_attack(object);
		break;
	case KRUSTY_BALLOON_VOLLEY:
		krusty_balloon_volley(object);
		break;
	case KRUSTY_BALLOON_STOMPING:
		krusty_balloon_stomping(object);
		break;
	case KRUSTY_BALLOON_WAIT_FOR_TARGET:
		krusty_balloon_wait_for_target(object);
		break;
	case KRUSTY_BALLOON_BEATEN:
		krusty_balloon_beaten(object);
		break;
	case KRUSTY_BALLOON_KNOCKED_UP:
		krusty_balloon_knocked_up(object);
		break;
	case KRUSTY_BALLOON_FLINCH:
		krusty_balloon_flinch(object);
		break;
	}
	krusty_balloon_keep_in_arena_x(object);
	krusty_balloon_keep_in_arena_y(object);
	boss_shade_by_vitality(object, krusty_balloon_gauge_piece_health_by_players[game.player_count - 1], 1);
}

/* What the krusty balloon throws: when hit it stops and bursts; runs its state (flying, drifting,
   opening, falling, vanishing). */
void krusty_balloon_shot(struct object *object)
{
	if (object->flags & OBJECT_WAS_HIT)
	{
		object->x_speed = 0;
		object->y_speed = 0;
		object->z_speed = 0;
		krusty_balloon_shot_burst(object);
	}
	switch (object->state)
	{
	case KRUSTY_BALLOON_SHOT_FLY:
		krusty_balloon_shot_fly(object);
		return;
	case KRUSTY_BALLOON_SHOT_DRIFT:
		krusty_balloon_shot_drift(object);
		return;
	case KRUSTY_BALLOON_SHOT_OPEN:
		krusty_balloon_shot_open(object);
		return;
	case KRUSTY_BALLOON_SHOT_FALL:
		krusty_balloon_shot_fall(object);
		return;
	case KRUSTY_BALLOON_SHOT_VANISH:
		krusty_balloon_shot_vanish(object);
		return;
	}
	unreachable();
}

/* Beaten: runs its step while it drifts toward the middle of the screen at 4 pixels a frame. */
void krusty_balloon_beaten(struct object *object)
{
	switch (object->krusty_balloon.step)
	{
	case KRUSTY_BALLOON_SWELL:
		krusty_balloon_swell(object);
		break;
	case KRUSTY_BALLOON_BEATEN_WAIT:
		krusty_balloon_beaten_wait(object);
		break;
	case KRUSTY_BALLOON_WAIT_FOR_PLAYERS:
		krusty_balloon_wait_for_players(object);
		break;
	case KRUSTY_BALLOON_FALL_AND_LAND:
		krusty_balloon_fall_and_land(object);
		break;
	}
	object->x_speed = PIXELS(4);
	int16_t object_x = object->x;
	if (object_x > 208)
		object->x_speed = -object->x_speed;
}

/* Beaten, first step: swells a step a frame until its zoom is below 32 (twice its size), then waits 32
   frames. */
void krusty_balloon_swell(struct object *object)
{
	if (object->zoom_x < NORMAL_SIZE / 2)
	{
		object->krusty_balloon.balloon_timer = 32;
		object->krusty_balloon.step++;
		return;
	}
	object->zoom_x--;
	object->zoom_y--;
}

/* Beaten, second step: after its wait asks the players to stop and goes on. */
void krusty_balloon_beaten_wait(struct object *object)
{
	if (--object->krusty_balloon.balloon_timer == 0)
	{
		game.players_stop_request = 1;
		object->krusty_balloon.step++;
	}
}

/* Beaten: waits until every player stands idle, then notes the players in the game and goes on. */
void krusty_balloon_wait_for_players(struct object *object)
{
	if (game.players_all_idle)
	{
		game.players_present = game.players_playing;
		object->krusty_balloon.step++;
	}
}

/* Beaten, last step: falls with gravity; landing, stops the music, sounds, shakes the screen, is kept
   for the stage and marks the boss beaten, so the stage step goes on. */
void krusty_balloon_fall_and_land(struct object *object)
{
	if (!apply_gravity(object))
		return;
	object->points |= POINTS_DUE | points_of_its_own(POINTS_20);
	queue_sound(SOUND_STOP);
	queue_sound(SOUND_BURST);
	game.screen_shake_on = 1;
	game.screen_shake_kind = 0;
	game.stage_kept_object = object;
	stage_boss_is_beaten();
}

/* Knocked up: runs its step, flying up and then stomping. */
void krusty_balloon_knocked_up(struct object *object)
{
	switch (object->krusty_balloon.step)
	{
	case KRUSTY_BALLOON_FLY_UP:
		krusty_balloon_fly_up(object);
		return;
	case KRUSTY_BALLOON_KNOCKED_UP_STOMP:
		krusty_balloon_knocked_up_stomp(object);
		return;
	}
}

/* Knocked up, first step: bounces off the screen's sides until it is 128 high; there it stops and is
   beaten when its health is at krusty_balloon_beaten_health_by_players or below, else goes on. */
void CONSOLE_ORIGINAL(krusty_balloon_fly_up)(struct object *object)
{
	if (object->z < 128)
	{
		int16_t balloon_x = object->x;

		if (balloon_x < 64 || balloon_x > 383)
			object->x_speed = -object->x_speed;
		return;
	}
	object->x_speed = 0;
	object->z_speed = 0;
	if (krusty_balloon_beaten_health_by_players[game.player_count - 1] < object->vitality)
	{
		object->krusty_balloon.step++;
		int16_t balloon_x = object->x;
		if (balloon_x < 64 || balloon_x > 383)
			object->x_speed = -object->x_speed;
		return;
	}
	object->x_speed = 0;
	object->y_speed = 0;
	object->z_speed = 0;
	object->points = object->hit_by->shadow_player & ~SHADOW;
	object->vitality = 0;
	object->state = KRUSTY_BALLOON_BEATEN;
	object->krusty_balloon.step = 0;
	object->krusty_balloon.squash_step = 0;
}

/* Knocked up, second step: drops onto its target (krusty_balloon_stomp). */
void krusty_balloon_knocked_up_stomp(struct object *object)
{
	/* where it goes with no player standing: far off, to the right and to the back */
	static const struct place far_off = { 26370, 23143, 0 };

	krusty_balloon_stomp(object, &far_off);
}

/* Flinching (state -1): wobbles through its four squash steps, then goes back to chasing. */
void krusty_balloon_flinch(struct object *balloon)
{
	if (krusty_balloon_wobble(balloon))
		krusty_balloon_start_chase(balloon);
}

/* Coming in: runs its step. */
void krusty_balloon_come_in(struct object *object)
{
	switch (object->krusty_balloon.step)
	{
	case KRUSTY_BALLOON_APPEAR:
		krusty_balloon_appear(object);
		return;
	case KRUSTY_BALLOON_RISE:
		krusty_balloon_rise(object);
		return;
	case KRUSTY_BALLOON_DRIFT_AWAY:
		krusty_balloon_drift_away(object);
		return;
	case KRUSTY_BALLOON_DRIFT_BACK:
		krusty_balloon_drift_back(object);
		return;
	case KRUSTY_BALLOON_LAND:
		krusty_balloon_land(object);
		return;
	case KRUSTY_BALLOON_BOUNCE_UP:
		krusty_balloon_bounce_up(object);
		return;
	}
}

/* Coming in, first step: once the stage stops scrolling, appears below the floor at x 192 rising,
   zoomed, with 160 health, starts its palette effects and marks the boss as arrived. */
void krusty_balloon_appear(struct object *object)
{
	object->entrance_pending = 1;
	if (game.stage_scrolls_on)
		return;
	object->flags = OBJECT_SHOWN | OBJECT_ZOOMED | OBJECT_IN_AIR;
	object->shadow_player = 1;
	krusty_balloon_set_animation(object, 0);
	krusty_balloon_set_hit_box(object, 0);
	object->x = 192;
	object->y = 256 + game.camera_y;
	object->z = -64;
	object->z_speed = PIXELS(1);
	object->zoom_x = (NORMAL_SIZE * 3) / 2;
	object->zoom_y = (NORMAL_SIZE * 3) / 2;
	object->attributes = OBJECT_PRIORITY_2;
	object->krusty_balloon.balloon_timer = 128;
	object->shadow_player = 1;
	object->vitality = 160;
	if (!game_rules.open_bosses)
		object->krusty_balloon.last_attack_health = 160;
	object->entrance_pending = 0;
	request_palette_effect(24);
	request_palette_effect(25);
	request_palette_effect(26);
	game.boss_arrived++;
	object->krusty_balloon.step++;
}

/* Coming in, second step: after rising for 128 frames it stops rising, plays a sound and starts drifting
   forward for 192 frames. */
void krusty_balloon_rise(struct object *object)
{
	if (--object->krusty_balloon.balloon_timer != 0)
		return;
	queue_sound_unless_attract(SOUND_BOSS_LAUGHS);
	object->y_speed = -PIXELS(1) / 2;
	object->krusty_balloon.balloon_timer = 192;
	object->attributes = 0;
	object->z_speed = 0;
	object->krusty_balloon.step++;
}

/* Coming in, third step: grows a step every 4 frames as it comes forward; then goes back at half a pixel
   a frame for 80 frames. */
void krusty_balloon_drift_away(struct object *object)
{
	if (--object->krusty_balloon.balloon_timer == 0)
	{
		object->y_speed = PIXELS(1) / 2;
		object->krusty_balloon.balloon_timer = 80;
		object->krusty_balloon.step++;
		return;
	}
	if (!(game.frame_count & 3))
	{
		object->zoom_x--;
		object->zoom_y = object->zoom_x;
	}
}

/* Coming in, fourth step: shrinks a step every 4 frames as it goes back; then stops at its normal size. */
void krusty_balloon_drift_back(struct object *object)
{
	if (--object->krusty_balloon.balloon_timer == 0)
	{
		object->zoom_x = NORMAL_SIZE;
		object->zoom_y = NORMAL_SIZE;
		object->y_speed = 0;
		object->krusty_balloon.step++;
		return;
	}
	if (!(game.frame_count & 3))
	{
		object->zoom_x++;
		object->zoom_y = object->zoom_x;
	}
}

/* Coming in, fifth step: falls with gravity; landing, plays a sound, shakes the screen and takes a hit
   box that hurts, out in front of it. */
void krusty_balloon_land(struct object *object)
{
	if (!apply_gravity(object))
		return;
	queue_sound(SOUND_CRASH);
	game.screen_shake_on = 1;
	object->flags |= OBJECT_HITTABLE | OBJECT_IN_AIR;
	krusty_balloon_set_hit_box(object, 1);
	object->krusty_balloon.step++;
}

/* Bounces the balloon up off the floor, step by step. */
static void krusty_balloon_run_rebound(struct object *object)
{
	switch (object->krusty_balloon.squash_step)
	{
	case KRUSTY_BALLOON_REBOUND:
		krusty_balloon_rebound(object);
		return;
	case KRUSTY_BALLOON_REBOUND_END:
		krusty_balloon_rebound_end(object);
		return;
	}
}

/* Coming in, sixth step: bounces up off the floor (krusty_balloon_rebound), and from there chases. */
void krusty_balloon_bounce_up(struct object *object)
{
	object->flags &= ~OBJECT_HITTABLE;
	krusty_balloon_run_rebound(object);
}

/* Chasing: attacks when over its target, else keeps its target, faces it and flies toward it at the
   speed the game's rank gives. */
void krusty_balloon_chase(struct object *object)
{
	if (krusty_balloon_check_attack_reach(object))
		return;
	krusty_balloon_keep_target(object);
	if (object->animation != 1)
		krusty_balloon_set_animation(object, 1);
	krusty_balloon_aim(object);
	set_speeds_from_direction(object, object->krusty_balloon.direction, krusty_balloon_speeds_by_rank[game.rank / 2]);
}

/* Attacking: runs its step. */
void krusty_balloon_attack(struct object *object)
{
	switch (object->krusty_balloon.step)
	{
	case KRUSTY_BALLOON_ATTACK_START:
		krusty_balloon_attack_start(object);
		return;
	case KRUSTY_BALLOON_ATTACK_HIT:
		krusty_balloon_attack_hit(object);
		return;
	case KRUSTY_BALLOON_ATTACK_END:
		krusty_balloon_attack_end(object);
		return;
	}
}

/* Attacking, first step: after its wait shows its attack animation and can not be hurt. */
void krusty_balloon_attack_start(struct object *object)
{
	if (object->krusty_balloon.balloon_timer != 0)
	{
		object->krusty_balloon.balloon_timer--;
		return;
	}
	krusty_balloon_set_animation(object, 2);
	if (!game_rules.open_bosses)
		object->flags |= OBJECT_INVULNERABLE;
	object->krusty_balloon.step++;
}

/* Attacking, second step: at the animation's event gives its attack object a hit box; at its end takes
   back its body's hit box and waits 32 frames. */
void krusty_balloon_attack_hit(struct object *object)
{
	struct object *attack = object->krusty_balloon.attack_object;

	attack->flags &= ~OBJECT_HITTABLE;
	uint8_t own_box = 0;
	if (object->animation_flags & ANIMATION_MARK)
	{
		attack->flags |= OBJECT_HITTABLE;
		krusty_balloon_set_hit_box(attack, 4);
		own_box = 1;
	}
	krusty_balloon_set_hit_box(object, own_box);
	if (!(object->animation_flags & ANIMATION_ENDED))
		return;
	krusty_balloon_set_hit_box(object, 0);
	object->action_step = 32;
	object->action++;
}

/* Attacking, third step: after its wait removes the attack object and goes back to chasing. */
void krusty_balloon_attack_end(struct object *object)
{
	if (--object->krusty_balloon.balloon_timer != 0)
		return;
	object->krusty_balloon.attack_object->flags = OBJECT_FREE;
	object->krusty_balloon.attack_object = NULL;
	krusty_balloon_start_chase(object);
	krusty_balloon_keep_target(object);
}

/* Throwing: runs its step. */
void krusty_balloon_volley(struct object *object)
{
	switch (object->krusty_balloon.step)
	{
	case KRUSTY_BALLOON_VOLLEY_TAKE_POSITION:
		krusty_balloon_volley_take_position(object);
		return;
	case KRUSTY_BALLOON_VOLLEY_THROW:
		krusty_balloon_volley_throw(object);
		return;
	case KRUSTY_BALLOON_VOLLEY_PAUSE:
		krusty_balloon_volley_pause(object);
		return;
	case KRUSTY_BALLOON_VOLLEY_WAIT:
		krusty_balloon_volley_wait(object);
		return;
	case KRUSTY_BALLOON_VOLLEY_SHRINK:
		krusty_balloon_volley_shrink(object);
		return;
	}
}

/* Throwing, first step: flies to 256 from the camera in y and 56 high, shrinking as it goes, and stops
   its sideways flight whenever it is more than 16 from x 224; once stopped it plays a sound and readies
   its throws. */
void krusty_balloon_volley_take_position(struct object *object)
{
	int16_t x_difference = object->x - 224;
	int16_t x_distance = x_difference < 0 ? -x_difference : x_difference;
	if (x_distance > 16)
		object->x_speed = 0;
	int16_t row = 256 + game.camera_y;
	if (row <= object->y)
		object->y_speed = 0;
	if (object->z >= 56)
		object->z_speed = 0;
	uint8_t zoom = object->zoom_x;
	if (zoom <= (NORMAL_SIZE * 3) / 2)
	{
		zoom++;
		object->zoom_x = zoom;
		object->zoom_y = zoom;
	}
	if (object->x_speed != 0 || object->y_speed != 0 || object->z_speed != 0 || object->zoom_x <= (NORMAL_SIZE * 3) / 2)
		return;
	queue_sound(SOUND_BOSS_LAUGHS);
	object->flags &= ~OBJECT_IN_AIR;
	object->krusty_balloon.throws = 0;
	object->krusty_balloon.balloon_timer = 4;
	object->krusty_balloon.throw_side = 0;
	object->krusty_balloon.step++;
}

/* Throwing, second step: every 4 to 11 frames throws a shot, right, at random and left in turn; on the
   twelfth count, or when there is no room for a shot, goes on. */
void krusty_balloon_volley_throw(struct object *object)
{
	if (--object->krusty_balloon.balloon_timer != 0)
		return;
	if (++object->krusty_balloon.throws == 12 || krusty_balloon_throw(object, object->krusty_balloon.throw_side))
	{
		krusty_balloon_set_animation(object, 0);
		object->krusty_balloon.balloon_timer = 1;
		object->krusty_balloon.step++;
		return;
	}
	krusty_balloon_set_animation(object, 4 + object->krusty_balloon.throw_side);
	if (++object->krusty_balloon.throw_side == 3)
		object->krusty_balloon.throw_side = KRUSTY_BALLOON_THROW_RIGHT;
	object->krusty_balloon.balloon_timer = (random_byte() & 7) + 4;
}

/* Throwing, third step: after a frame waits 64 more. */
void krusty_balloon_volley_pause(struct object *object)
{
	if (--object->krusty_balloon.balloon_timer == 0)
	{
		object->krusty_balloon.balloon_timer = 64;
		object->krusty_balloon.step++;
	}
}

/* Throwing, fourth step: waits. */
void krusty_balloon_volley_wait(struct object *object)
{
	if (--object->krusty_balloon.balloon_timer == 0)
		object->krusty_balloon.step++;
}

/* Throwing, fifth step: grows a step a frame back to its normal size, then drops onto its target. */
void krusty_balloon_volley_shrink(struct object *object)
{
	/* where it goes with no player standing: far off, to the right and to the back */
	static const struct place far_off = { 26869, 21866, 0 };
	uint8_t zoom = object->zoom_x - 1;

	if (zoom > NORMAL_SIZE)
	{
		object->zoom_x = zoom;
		object->zoom_y = zoom;
		return;
	}
	object->y = 255 - game.camera_y;
	object->zoom_x = NORMAL_SIZE;
	object->zoom_y = NORMAL_SIZE;
	krusty_balloon_stomp(object, &far_off);
}

/* Stomping: runs its step. */
void krusty_balloon_stomping(struct object *object)
{
	switch (object->krusty_balloon.step)
	{
	case KRUSTY_BALLOON_STOMP_LAND:
		krusty_balloon_stomp_land(object);
		return;
	case KRUSTY_BALLOON_STOMP_BOUNCE:
		krusty_balloon_run_rebound(object);
		return;
	}
}

/* Stomping, first step: falls with gravity, not nearer the front than y 144; landing, plays a sound,
   shakes the screen and takes a hit box that hurts, out in front of it. */
void krusty_balloon_stomp_land(struct object *object)
{
	if (apply_gravity(object))
	{
		queue_sound(SOUND_CRASH);
		object->x_speed = 0;
		object->y_speed = 0;
		game.screen_shake_on = 1;
		object->flags |= OBJECT_HITTABLE | OBJECT_IN_AIR;
		krusty_balloon_set_hit_box(object, 1);
		object->krusty_balloon.step++;
	}
	if (object->y < 144)
		object->y = 144;
}

/* Without a target: waits while the target it had is in play and down; else goes back to the stomp it
   was in or to chasing. */
void krusty_balloon_wait_for_target(struct object *object)
{
	struct object *target_player = object->krusty_balloon.target;

	if (target_player != NULL && target_player->flags != OBJECT_FREE && (target_player->state & 0x80))
		return;
	uint8_t saved_state = object->krusty_balloon.saved_state;
	if (saved_state != 4)
	{
		krusty_balloon_start_chase(object);
		krusty_balloon_keep_target(object);
		return;
	}
	object->state = saved_state;
	object->krusty_balloon.step = object->krusty_balloon.saved_step;
}

/* When a player's strike hits it, removes its attack object and reacts to the hit. */
void krusty_balloon_check_hit(struct object *object)
{
	if (!(object->flags & OBJECT_WAS_HIT) || object->hit == HIT_NONE || (object->hit & 0x80))
		return;
	if (object->krusty_balloon.attack_object != NULL)
	{
		object->krusty_balloon.attack_object->flags = OBJECT_FREE;
		object->krusty_balloon.attack_object = NULL;
	}
	krusty_balloon_hit(object);
}

/* Starts an attack when its target is level with it or just in front of it (up to 16 in y) and 16 to 64
   away in x; without a target in play waits for one. */
bool krusty_balloon_check_attack_reach(struct object *object)
{
	struct object *other_object = object->krusty_balloon.target;

	if (other_object == NULL || other_object->flags == OBJECT_FREE || (other_object->state & 0x80))
		return krusty_balloon_lose_target(object);
	int16_t y_difference = object->y - other_object->y;
	if (y_difference < 0 || y_difference > 16)
		return false;
	int16_t x_difference = object->x - other_object->x;
	int16_t distance = x_difference < 0 ? -x_difference : x_difference;
	if (distance > (game_rules.boss_balance ? 80 : 64) || distance < 16)
		return false;
	object->x_speed = 0;
	object->y_speed = 0;
	if (!take_free_object(&other_object, 0))
		return false;
	other_object->type = 4;
	other_object->x = object->x;
	other_object->y = object->y;
	other_object->z = object->z;
	object->krusty_balloon.attack_object = other_object;
	object->krusty_balloon.balloon_timer = 0;
	object->state = KRUSTY_BALLOON_ATTACK;
	object->krusty_balloon.step = 0;
	object->krusty_balloon.squash_step = 0;
	krusty_balloon_set_animation(object, 0);
	uint8_t health_lost = game_rules.open_bosses ? 0 : object->krusty_balloon.last_attack_health - object->vitality;
	if (random_byte() < krusty_balloon_quick_attack_chances_by_players[game.player_count - 1] || health_lost >= 12)
	{
		if (!game_rules.open_bosses)
			object->krusty_balloon.last_attack_health = object->vitality;
	}
	else
		object->krusty_balloon.balloon_timer = 32;
	return true;
}

/* Starts one of krusty_balloon_animations, kind and animation, on the object. */
void krusty_balloon_set_animation(struct object *object, uint8_t animation_number)
{
	object->kind = krusty_balloon_animations[animation_number].kind;
	object->animation = krusty_balloon_animations[animation_number].animation | ANIMATION_RESTART;
}

/* Gives the object one of krusty_balloon_hit_boxes. */
void krusty_balloon_set_hit_box(struct object *object, uint8_t box_number)
{
	const struct hit_box *box_record = &krusty_balloon_hit_boxes[box_number];

	take_hit_box(object, box_record);
}

/* Takes the direction toward the side of its target. */
void krusty_balloon_aim(struct object *object)
{
	struct object *target_player = object->krusty_balloon.target;
	uint8_t side_offset;

	if (is_left_of(target_player, object))
		side_offset = game_rules.boss_balance ? 80 : 64;
	else
		side_offset = game_rules.boss_balance ? -80 : -64;
	object->krusty_balloon.direction = direction_to_beside(object, target_player, side_offset);
}

/* Keeps its target for 64 frames, or until it is gone or down, then takes the nearest player; with no
   player found, waits for one. */
void krusty_balloon_keep_target(struct object *object)
{
	if (!find_nearest_player(object, NULL))
	{
		krusty_balloon_lose_target(object);
		return;
	}
	struct object *target = game.nearest_player_found;
	struct object *target_player = object->krusty_balloon.target;
	if (target_player == NULL || target_player->flags == OBJECT_FREE || (target_player->state & 0x80) || object->krusty_balloon.target_time == 0)
	{
		object->krusty_balloon.target_time = 64;
		object->krusty_balloon.target = target;
		return;
	}
	object->krusty_balloon.target_time--;
}

/* Throws a rising shot from its place, sideways right, at random or left by the side parameter, with a
   sound; returns 1 when there was no room for it. */
bool krusty_balloon_throw(struct object *object, uint8_t side)
{
	struct object *shot;
	int8_t type;

	if (take_free_object(&shot, 1))
		type = 49;
	else
	{
		if (!take_free_object(&shot, 2))
			return true;
		type = 16;
	}
	shot->type = type;
	shot->flags = OBJECT_SHOWN | OBJECT_HITTABLE | OBJECT_IN_AIR;
	shot->x = object->x;
	shot->y = object->y;
	shot->z = object->z;
	shot->shadow_player = 2;
	krusty_balloon_set_animation(shot, 8);
	krusty_balloon_set_hit_box(shot, 2);
	shot->x_speed = 0;
	shot->z_speed = PIXELS(5) / 2;
	switch (side)
	{
	case KRUSTY_BALLOON_THROW_RIGHT:
		krusty_balloon_throw_right(shot);
		break;
	case KRUSTY_BALLOON_THROW_SPREAD:
		krusty_balloon_throw_spread(shot);
		break;
	case KRUSTY_BALLOON_THROW_LEFT:
		krusty_balloon_throw_left(shot);
		break;
	}
	queue_sound_unless_attract(SOUND_DONUT_THROWN);
	return false;
}

/* Gives the shot an x speed of 2.5 pixels a frame to the right, plus a random part and its y speed. */
void krusty_balloon_throw_right(struct object *object)
{
	object->x_speed = PIXELS(5) / 2;
	krusty_balloon_throw_spread(object);
}

/* Gives the shot an x speed of 2.5 pixels a frame to the left, plus a random part and its y speed. */
void krusty_balloon_throw_left(struct object *object)
{
	object->x_speed = -PIXELS(5) / 2;
	krusty_balloon_throw_spread(object);
}

/* Adds a random part to the shot's x speed and gives it a random y speed toward the front, from
   krusty_balloon_throw_y_speeds. */
void krusty_balloon_throw_spread(struct object *object)
{
	object->x_speed = (random_byte() & 0x7F) * 2 - ((random_byte() & 0x80) ? PIXELS(2) : 0) + object->x_speed;
	object->y_speed = 0 - (krusty_balloon_throw_y_speeds[random_byte() & 7] + random_byte());
}

/* Runs the step of the balloon's squash; returns 1 once the four steps are done. */
bool krusty_balloon_wobble(struct object *balloon)
{
	switch (balloon->krusty_balloon.squash_step)
	{
	case KRUSTY_BALLOON_WOBBLE_NARROW:
		krusty_balloon_wobble_narrow(balloon);
		break;
	case KRUSTY_BALLOON_WOBBLE_WIDEN_BACK:
		krusty_balloon_wobble_widen_back(balloon);
		break;
	case KRUSTY_BALLOON_WOBBLE_WIDEN:
		krusty_balloon_wobble_widen(balloon);
		break;
	case KRUSTY_BALLOON_WOBBLE_NARROW_BACK:
		krusty_balloon_wobble_narrow_back(balloon);
		break;
	}
	bool squash_done;
	if (balloon->krusty_balloon.squash_step != 4)
		squash_done = false;
	else
	{
		balloon->krusty_balloon.squash_step = KRUSTY_BALLOON_WOBBLE_NARROW;
		squash_done = true;
	}
	return squash_done;
}

/* First squash step: narrows the balloon by 4 a frame up to a zoom of 96. */
void krusty_balloon_wobble_narrow(struct object *object)
{
	if (object->zoom_x >= (NORMAL_SIZE * 3) / 2)
	{
		object->krusty_balloon.squash_step++;
		return;
	}
	object->zoom_x += 4;
}

/* Squash, second step: widens back by 4 a frame to its normal width. */
void krusty_balloon_wobble_widen_back(struct object *object)
{
	if (object->zoom_x <= NORMAL_SIZE)
	{
		object->krusty_balloon.squash_step++;
		return;
	}
	object->zoom_x -= 4;
}

/* Third squash step: widens the balloon by 4 a frame to a zoom of 32 while it gets shorter. */
void krusty_balloon_wobble_widen(struct object *object)
{
	if (object->zoom_x <= NORMAL_SIZE / 2)
	{
		object->krusty_balloon.squash_step++;
		return;
	}
	object->zoom_x -= 4;
	object->zoom_y += 4;
}

/* Squash, fourth step: narrows back by 4 a frame as it gets taller, then takes its normal size. */
void krusty_balloon_wobble_narrow_back(struct object *object)
{
	if (object->zoom_x >= NORMAL_SIZE)
	{
		object->zoom_x = NORMAL_SIZE;
		object->zoom_y = NORMAL_SIZE;
		object->krusty_balloon.squash_step++;
		return;
	}
	object->zoom_x += 4;
	object->zoom_y -= 4;
}

/* Rebound, first step: stops being invulnerable but can not be hit until the rebound ends; takes its
   body's hit box and rises. */
void krusty_balloon_rebound(struct object *object)
{
	object->flags &= ~(OBJECT_HITTABLE | OBJECT_INVULNERABLE);
	krusty_balloon_set_hit_box(object, 0);
	object->z_speed = PIXELS(1) / 2;
	object->krusty_balloon.squash_step++;
}

/* Rebound, second step: at 32 high stops, can be hit again, keeps its target and goes back to chasing. */
void krusty_balloon_rebound_end(struct object *object)
{
	if (object->z < 32)
		return;
	object->z_speed = 0;
	object->z = 32;
	object->flags |= OBJECT_HITTABLE;
	krusty_balloon_keep_target(object);
	krusty_balloon_start_chase(object);
}

/* Goes back to chasing, with its chasing animation and its body's hit box. */
void krusty_balloon_start_chase(struct object *object)
{
	krusty_balloon_set_animation(object, 1);
	krusty_balloon_set_hit_box(object, 0);
	object->flags = (object->flags | OBJECT_HITTABLE) & ~OBJECT_INVULNERABLE;
	object->state = KRUSTY_BALLOON_CHASE;
	object->krusty_balloon.step = 0;
	object->krusty_balloon.squash_step = 0;
	object->krusty_balloon.balloon_timer = 0;
}

/* Knocks the balloon up and away from the one who struck it. */
static void krusty_balloon_fly_from_striker(struct object *object)
{
	object->z_speed = PIXELS(3);
	if (is_left_of(object->hit_by, object))
		object->x_speed = PIXELS(6);
	else
		object->x_speed = -PIXELS(6);
	object->state = KRUSTY_BALLOON_KNOCKED_UP;
}

/* Reacts to a strike: tells the striker, sounds; at low health it is knocked up, else it flashes and
   flinches until it has taken enough hits (or one strong kind of hit), then flies off to throw or is
   knocked up, by chance. */
void krusty_balloon_hit(struct object *object)
{
	struct object *striker = object->hit_by;

	striker->player.blow_landed = 1;
	striker->player.object_hit = object;
	queue_sound(SOUND_KRUSTY_BALLOON_HIT);
	object->flags &= ~(OBJECT_HITTABLE | OBJECT_INVULNERABLE);
	krusty_balloon_set_animation(object, 7);
	krusty_balloon_set_hit_box(object, 0);
	if (object->vitality <= krusty_balloon_beaten_health_by_players[game.player_count - 1])
	{
		krusty_balloon_fly_from_striker(object);
		object->krusty_balloon.step = KRUSTY_BALLOON_FLY_UP;
		object->krusty_balloon.squash_step = 0;
		return;
	}
	request_palette_effect(13);
	if (object->hit != HIT_SEND_FLYING)
	{
		if (++object->krusty_balloon.hits < krusty_balloon_hit_limits_by_players[game.player_count - 1])
		{
			object->x_speed = 0;
			object->y_speed = 0;
			object->state = KRUSTY_BALLOON_FLINCH;
			object->krusty_balloon.step = KRUSTY_BALLOON_FLY_UP;
			object->krusty_balloon.squash_step = 0;
			return;
		}
	}
	object->krusty_balloon.hits = 0;
	if (random_byte() <= krusty_balloon_fly_off_chances_by_rank[game.rank / 2])
	{
		krusty_balloon_set_animation(object, 0);
		object->x_speed = PIXELS(6);
		int16_t object_x = object->x;
		if (object_x > 224)
			object->x_speed = -object->x_speed;
		object->y_speed = PIXELS(6);
		object->z_speed = PIXELS(6);
		object->state = KRUSTY_BALLOON_VOLLEY;
		object->krusty_balloon.step = KRUSTY_BALLOON_FLY_UP;
		object->krusty_balloon.squash_step = 0;
		return;
	}
	krusty_balloon_fly_from_striker(object);
	object->krusty_balloon.step = 0;
	object->krusty_balloon.squash_step = 0;
}

/* Drops onto its target: can not be hurt, takes its stomping hit box and flies toward the nearest
   player or, with none standing, far off, falling fast. */
void krusty_balloon_stomp(struct object *object, const struct place *far_off)
{
	object->flags |= OBJECT_HITTABLE | OBJECT_IN_AIR | OBJECT_INVULNERABLE;
	krusty_balloon_set_hit_box(object, 5);
	find_nearest_player(object, NULL);
	uint8_t direction = game.stage_player_count != 0 ? direction_to(object, game.nearest_player_found) : direction_to_place(object, far_off);
	set_speeds_from_direction(object, direction, WALK_HALF_PIXELS(12));
	object->z_speed = -PIXELS(4);
	object->state = KRUSTY_BALLOON_STOMPING;
	object->krusty_balloon.step = 0;
	object->krusty_balloon.squash_step = 0;
	krusty_balloon_set_animation(object, 1);
}

/* Saves its state and step, stops and waits for a target; returns 1. */
bool krusty_balloon_lose_target(struct object *object)
{
	object->krusty_balloon.saved_state = object->state;
	object->krusty_balloon.saved_step = object->krusty_balloon.step;
	object->x_speed = 0;
	object->y_speed = 0;
	object->state = KRUSTY_BALLOON_WAIT_FOR_TARGET;
	object->krusty_balloon.step = 0;
	object->krusty_balloon.squash_step = 0;
	if (object->animation != 0)
		krusty_balloon_set_animation(object, 0);
	return true;
}

/* Stops its x speed when its next place in the stage would leave the boss's arena at either end. */
void krusty_balloon_keep_in_arena_x(struct object *object)
{
	int16_t next_stage_x = stage_boss_next_x(object);

	if (next_stage_x <= 1903 || next_stage_x >= 2272)
		object->x_speed = 0;
}

/* Except while coming in or throwing, stops its y speed when its next place on the screen would leave
   the band from y 96 to 256. */
void krusty_balloon_keep_in_arena_y(struct object *object)
{
	uint8_t state = object->state;

	if (state != KRUSTY_BALLOON_COME_IN && state != KRUSTY_BALLOON_VOLLEY)
	{
		uint32_t moved_y = PIXELS(object->y) + object->y_fraction + object->y_speed;
		uint32_t moved_screen_y = moved_y - (PIXELS(game.camera_y) + game.camera_y_fraction);
		int16_t next_screen_y = moved_screen_y >> 8;

		if (next_screen_y <= 96 || next_screen_y >= 256)
			object->y_speed = 0;
	}
}

/* Bursts: plays a sound and the burst's animation, a different one once it has fallen, and turns to
   vanishing. */
void krusty_balloon_shot_burst(struct object *object)
{
	queue_sound(SOUND_EXPLOSION);
	uint8_t burst_animation = 11;
	if (object->state >= KRUSTY_BALLOON_SHOT_FALL)
		burst_animation++;
	krusty_balloon_set_animation(object, burst_animation);
	object->state = KRUSTY_BALLOON_SHOT_VANISH;
}

/* Burst (state -1): gone at its animation's end. */
void krusty_balloon_shot_vanish(struct object *object)
{
	object->flags &= ~OBJECT_HITTABLE;
	if (object->animation_flags & ANIMATION_ENDED)
		object->flags = OBJECT_FREE;
}

/* The shot flying: at its animation's end stops, takes its drifting animation and drifts for 32 frames. */
void krusty_balloon_shot_fly(struct object *object)
{
	if (!(object->animation_flags & ANIMATION_ENDED))
		return;
	krusty_balloon_set_animation(object, 9);
	object->x_speed = 0;
	object->y_speed = 0;
	object->krusty_balloon_shot.shot_timer = 32;
	object->state++;
	krusty_balloon_shot_drift(object);
}

/* Drifting: sways sideways, turning every 32 frames, as it sinks; after its time bursts open. */
void krusty_balloon_shot_drift(struct object *object)
{
	object->x_speed = PIXELS(1) / 2;
	if (!((32 * object_number(object) + game.frame_count) & 0x20))
		object->x_speed = -object->x_speed;
	object->z_speed = -PIXELS(1) / 4;
	if (--object->krusty_balloon_shot.shot_timer != 0)
		return;
	krusty_balloon_shot_burst(object);
	object->state = KRUSTY_BALLOON_SHOT_OPEN;
}

/* The shot opening: at its animation's end stops, takes its falling hit box and animation, and falls. */
void krusty_balloon_shot_open(struct object *object)
{
	if (!(object->animation_flags & ANIMATION_ENDED))
		return;
	object->x_speed = 0;
	object->z_speed = 0;
	krusty_balloon_set_hit_box(object, 3);
	krusty_balloon_set_animation(object, 10);
	object->state++;
}

/* Falling: falls with gravity and bursts on landing. */
void krusty_balloon_shot_fall(struct object *object)
{
	if (apply_gravity(object))
		krusty_balloon_shot_burst(object);
}
