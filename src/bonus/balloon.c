/**
 *    Name:        bonus/balloon.c
 *    Description: bonus 1: blow up the balloon (the step after stage 1)
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    01-01-2027
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (Konami, 1991), decompiled into C by tools/decompile.py with the names of
 *    symbols.txt.
 */
#include "game.h"

/* Runs bonus 1's contest by the scene's state: the players' portraits along the bottom, then the start,
   the blowing, the result and the flight of the balloons. */
void bonus_1_contest(void)
{
	game.bonus_draw_x = 124;
	game.bonus_draw_y = 152;
	game.portrait_animation = 16;
	bonus_show_player_portraits();
	uint8_t players_left = bonus_1_zoom_players();
	switch (game.scene_state)
	{
	case BONUS_1_CONTEST_START:
		bonus_1_contest_start();
		return;
	case BONUS_1_CONTEST_PLAY:
		bonus_1_contest_play();
		return;
	case BONUS_1_FINISH:
		bonus_1_finish(players_left);
		return;
	}
}

/* Runs bonus 2's contest by its state (from 3 on): the players' set up, the countdown, the yelling, the
   results and the end. */
void bonus_2_contest(void)
{
	uint8_t state_number = game.bonus_2_state;

	if (state_number < BONUS_2_SET_UP)
	{
		state_number = BONUS_2_SET_UP;
		game.bonus_2_state = BONUS_2_SET_UP;
	}
	switch (state_number)
	{
	case BONUS_2_START_MUSIC:
		bonus_2_start_music();
		return;
	case BONUS_2_INTRO_SET_UP:
		bonus_2_intro_set_up();
		return;
	case BONUS_2_INTRO_TRY:
		bonus_2_intro_try();
		return;
	case BONUS_2_SET_UP:
		bonus_2_set_up();
		return;
	case BONUS_2_COUNTDOWN:
		bonus_2_countdown();
		return;
	case BONUS_2_YELL:
		bonus_2_yell();
		return;
	case BONUS_2_RESULTS:
		bonus_2_results();
		return;
	case BONUS_2_END:
		bonus_2_end();
		return;
	}
}

/* Runs stage 1's boss, the wrestler, each frame: reacts to a hit, runs its state, keeps it inside its
   fighting area and turns its colours by the vitality it has left. */
void wrestler_update(struct object *object, uint8_t state)
{
	state = wrestler_check_hit(object, state);
	switch (object->state)
	{
	case WRESTLER_ENTRANCE:
		wrestler_entrance(object);
		break;
	case WRESTLER_WALK:
		wrestler_walk(object);
		break;
	case WRESTLER_PUNCH:
		wrestler_punch(object);
		break;
	case WRESTLER_GUARD:
		wrestler_guard(object);
		break;
	case WRESTLER_JUMP:
	case WRESTLER_JUMP_2:
		wrestler_jump(object);
		break;
	case WRESTLER_IDLE:
		wrestler_idle(object);
		break;
	case WRESTLER_WAIT_TARGET_UP:
		wrestler_wait_target_up(object);
		break;
	case WRESTLER_BEATEN:
		wrestler_beaten(object, state);
		break;
	case WRESTLER_KNOCKED_DOWN:
		wrestler_knocked_down(object);
		break;
	case WRESTLER_FLINCH:
		wrestler_flinch(object);
		break;
	}
	wrestler_keep_in_area(object);
	boss_shade_by_vitality(object, wrestler_shade_step_by_players[game.player_count - 1], 0);
}

/* Runs bonus 1's introduction: the title, the camera's pan and a character showing how to blow up the
   balloon. */
void bonus_1_intro(void)
{
	bonus_title(0);
	switch (game.scene_state)
	{
	case BONUS_1_INTRO_PAN:
		bonus_1_intro_pan();
		return;
	case BONUS_1_INTRO_SET_UP:
		bonus_1_intro_set_up();
		return;
	case BONUS_1_INTRO_SHOW_HOW:
		bonus_1_intro_show_how();
		return;
	}
}

/* Runs bonus 2's introduction by its state (0 to 2): the music, the title and the camera's pan, then the
   first player in the game trying it out. */
void bonus_2_intro(void)
{
	switch (game.bonus_2_state)
	{
	case BONUS_2_START_MUSIC:
		bonus_2_start_music();
		return;
	case BONUS_2_INTRO_SET_UP:
		bonus_2_intro_set_up();
		return;
	case BONUS_2_INTRO_TRY:
		bonus_2_intro_try();
		return;
	case BONUS_2_SET_UP:
		bonus_2_set_up();
		return;
	case BONUS_2_COUNTDOWN:
		bonus_2_countdown();
		return;
	case BONUS_2_YELL:
		bonus_2_yell();
		return;
	case BONUS_2_RESULTS:
		bonus_2_results();
		return;
	case BONUS_2_END:
		bonus_2_end();
		return;
	}
}

/* Runs a speech balloon by its state: put above its speaker, then carried along with it until its time
   runs out. */
void speech_balloon_update(struct object *object)
{
	switch (object->state)
	{
	case SPEECH_BALLOON_START:
		speech_balloon_start(object);
		return;
	case SPEECH_BALLOON_FOLLOW:
		speech_balloon_follow(object);
		return;
	}
	unreachable();
}

/* Bonus 1's introduction, first state: waits for the camera's pan to end. */
void bonus_1_intro_pan(void)
{
	if (bonus_pan())
		game.scene_state++;
}

/* Bonus 1's introduction: puts the players' bonus objects and shows the first player in the game alone
   in the middle, the others hidden. */
void bonus_1_intro_set_up(void)
{
	bonus_keep_backdrop();
	bonus_mark_players_in_game();
	bonus_1_put_players();
	struct object *balloon = &game.objects[0];
	uint8_t intro_player_shown = 0;
	for (uint8_t intro_player_number = 0; intro_player_number < 4; intro_player_number++)
	{
		if (!balloon_is_played(balloon) || intro_player_shown)
		{
			balloon->flags = OBJECT_FREE;
			balloon->bonus_1.flyer->flags = OBJECT_FREE;
			balloon->bonus_1.middle_part->flags = OBJECT_FREE;
			balloon->bonus_1.blower->flags = OBJECT_FREE;
		}
		else
		{
			balloon->attributes = OBJECT_PRIORITY_3;
			game.bonus_1_intro_player = intro_player_number;
			intro_player_shown++;
			balloon->x = 156;
			balloon->y = 232;
			balloon->z = 40;
			struct object *placed_part = balloon->bonus_1.blower;
			placed_part->x = 174;
			placed_part->y = 232;
			placed_part->z = 0;
			balloon->bonus_1.flyer->flags = OBJECT_FREE;
			placed_part = balloon->bonus_1.middle_part;
			placed_part->x = 174;
			placed_part->y = 232;
			placed_part->z = 0;
		}
		balloon = balloon + 2;
	}
	game.scene_state++;
}

/* Bonus 1's introduction: the shown player blows its balloon by itself, a press every 4 frames, while
   the button hints blink. */
void bonus_1_intro_show_how(void)
{
	bonus_blink_hints();
	const struct bonus_player *bonus_player = bonus_1_player_records[game.bonus_1_intro_player];
	struct object *player_balloon = bonus_player_object_of(bonus_player);
	player_balloon->flags |= OBJECT_ZOOMED;
	*bonus_player_presses_of(bonus_player) = 0;
	if (!(game.frame_count & 3))
		*bonus_player_presses_of(bonus_player) = 0x10;
	bonus_1_press_sound();
	bonus_1_blow(player_balloon, bonus_player, game.bonus_1_intro_player);
}

/* Bonus 1's contest, first state: runs its start by the sub-state. */
void bonus_1_contest_start(void)
{
	game.portrait_animation = 16;
	switch (game.scene_substate)
	{
	case BONUS_1_CONTEST_SET_UP:
		bonus_1_contest_set_up();
		return;
	case BONUS_1_CONTEST_READY:
		bonus_1_contest_ready();
		return;
	}
}

/* Bonus 1's contest: sets the timer to 10 seconds, marks the players in the game, gives the absent
   players their press rates and puts everyone's balloon and its parts. */
void bonus_1_contest_set_up(void)
{
	game.bonus_1_presses[0] = 0;
	game.bonus_1_presses[1] = 0;
	game.bonus_1_presses[2] = 0;
	game.bonus_1_presses[3] = 0;
	game.bonus_seconds = 10;
	bonus_mark_players_in_game();
	bonus_1_set_absent_rates();
	bonus_1_put_players();
	game.scene_countdown = 96;
	game.scene_substate++;
}

/* Draws the contest's sign and the time beside it. */
static void bonus_1_draw_sign_and_time(void)
{
	game.bonus_draw_x = 184;
	game.bonus_draw_y = 184;
	bonus_1_draw_sign();
	game.bonus_draw_x += 40;
	bonus_draw_timer();
}

/* Bonus 1's contest: shows the READY sign for 96 frames while the balloons stay as they are. */
void bonus_1_contest_ready(void)
{
	bonus_show_ready();
	bonus_1_blow_all();
	bonus_1_draw_sign_and_time();
	if (--game.scene_countdown == 0)
	{
		game.scene_state++;
		game.scene_substate = BONUS_1_START_MUSIC;
	}
}

/* Bonus 1's contest, while it lasts: takes everyone's presses (the absent players' by their rates),
   blows the balloons and runs the sub-state. */
void bonus_1_contest_play(void)
{
	bonus_1_take_presses();
	bonus_1_absent_presses();
	bonus_1_blow_all();
	switch (game.scene_substate)
	{
	case BONUS_1_START_MUSIC:
		bonus_1_start_music();
		return;
	case BONUS_1_BLOW_UNTIL_DONE:
		bonus_1_blow_until_done();
		return;
	}
}

/* The first bonus's contest: starts its music. */
void bonus_1_start_music(void)
{
	queue_sound_unless_attract(SONG_BONUS_1);
	game.scene_substate++;
}

/* Stops the one who blows a balloon up, and the balloon's middle, at rest. */
static void balloon_stop_blowing(struct object *balloon)
{
	struct object *blower = balloon->bonus_1.blower;

	blower->animation = ANIMATION_RESTART | 1;
	if (!balloon_is_played(balloon))
		blower->animation = ANIMATION_RESTART | 41;
	balloon->bonus_1.middle_part->animation = ANIMATION_RESTART | 1;
}

/* Bonus 1's contest: shows GO and counts the time down; when a balloon is full or the time is up, stops
   the balloons and keeps each player's result (from its balloon's size) for the ranking. */
void bonus_1_blow_until_done(void)
{
	bonus_show_go();
	if (!bonus_1_any_balloon_full())
	{
		if (!bonus_timer_tick())
		{
			bonus_1_draw_sign_and_time();
			return;
		}
	}
	struct object *balloon = &game.objects[0];
	for (uint8_t balloon_count = 0; balloon_count < 4; balloon_count++)
	{
		balloon_stop_blowing(balloon);
		uint16_t size_over_minimum = balloon->bonus_1.size - 160;
		game.objects[2 * bonus_character_of(balloon_count)].bonus_player.result = size_over_minimum / 4 * 256;
		balloon = balloon + 2;
	}
	game.scene_state++;
	game.scene_substate = BONUS_1_FINISH_MUSIC;
}

/* Bonus 1's end: runs it by the sub-state: the music, the results, the small balloons topped up and the
   flight. */
void bonus_1_finish(uint8_t countdown_value)
{
	switch (game.scene_substate)
	{
	case BONUS_1_FINISH_MUSIC:
		bonus_1_finish_music();
		return;
	case BONUS_1_RESULTS:
		bonus_1_results();
		return;
	case BONUS_1_TOP_UP_BALLOONS:
		bonus_1_top_up_balloons();
		return;
	case BONUS_1_FLY_AWAY:
		bonus_1_fly_away();
		return;
	case BONUS_1_END:
		bonus_1_end(game.scene_substate * 2, countdown_value);
		return;
	}
}

/* The first bonus's end: starts the results' music. */
void bonus_1_finish_music(void)
{
	queue_sound_unless_attract(SONG_BONUS_END);
	game.scene_substate++;
}

/* Bonus 1's end: shows the results; when they are done, marks the players whose balloon is too small and
   gives each a wait before its flight by its place. */
void bonus_1_results(void)
{
	if (!bonus_results())
		return;
	struct object *balloon = &game.objects[0];
	for (uint8_t player_counter = 0; player_counter < 4; player_counter++)
	{
		balloon->bonus_1.flight = 0;
		balloon->bonus_1.flight_step = 0;
		balloon->bonus_1.too_small = 0;
		if (balloon->bonus_1.size <= 352)
		{
			balloon->bonus_1.too_small++;
			struct object *blower = balloon->bonus_1.blower;
			blower->animation = ANIMATION_RESTART | 2;
			if (!balloon_is_played(balloon))
				blower->animation = ANIMATION_RESTART | 42;
			balloon->bonus_1.middle_part->animation = ANIMATION_RESTART | 1;
		}
		game.bonus_1_flight_waits[player_counter] = 15 * game.results_places[bonus_character_of(player_counter)];
		balloon = balloon + 2;
	}
	game.scene_substate++;
}

/* The first bonus's end: the balloons still too small blow up by themselves until big enough to fly,
   then the music that follows the bonus plays. */
void bonus_1_top_up_balloons(void)
{
	uint8_t balloons_growing = 0;
	struct object *balloon = &game.objects[0];

	for (uint8_t player_counter = 0; player_counter < 4; player_counter++)
	{
		if (balloon->bonus_1.too_small != 0)
		{
			if (balloon->bonus_1.size > 352)
			{
				balloon->bonus_1.too_small = 0;
				balloon_stop_blowing(balloon);
			}
			else
			{
				const struct bonus_player *bonus_player = bonus_1_player_records[player_counter];

				*bonus_player_presses_of(bonus_player) = 0;
				if (!(game.frame_count & 1))
					*bonus_player_presses_of(bonus_player) = 0x10;
				bonus_1_blow(balloon, bonus_player, player_counter);
			}
		}
		balloons_growing |= balloon->bonus_1.too_small;
		balloon = balloon + 2;
	}
	if (!balloons_growing)
	{
		queue_sound(SONG_AFTER_BONUS_1);
		game.scene_substate++;
	}
	bonus_1_press_sound();
}

/* Bonus 1's end: after each player's wait, runs its balloon's flight; goes on when all four are gone. */
void bonus_1_fly_away(void)
{
	game.bonus_1_balloons_gone = 0;
	struct object *player_object = &game.objects[0];
	for (uint8_t player_counter = 0; player_counter < 4; player_counter++)
	{
		if (game.bonus_1_flight_waits[player_counter] != 0)
			game.bonus_1_flight_waits[player_counter]--;
		else
			bonus_1_flight(player_object);
		player_object = player_object + 2;
	}
	if (game.bonus_1_balloons_gone == 4)
		game.scene_substate++;
}

/* Bonus 1's last state: gives each player in first place with points 20 health, up to 40, and goes on to
   the step's next part. */
void bonus_1_end(uint8_t step_offset, uint8_t step_countdown)
{
	bonus_reward_winners();
	game.step_phase++;
	game.step_subphase = step_offset;
	game.step_countdown = step_countdown;
}

/* Bonus 1: blows each player's balloon by its presses. */
void bonus_1_blow_all(void)
{
	bonus_1_press_sound();
	struct object *player_object = &game.objects[0];
	for (uint8_t blowing_player_number = 0; blowing_player_number < 4; blowing_player_number++)
	{
		bonus_1_blow(player_object, bonus_1_player_records[blowing_player_number], blowing_player_number);
		player_object = player_object + 2;
	}
}

/* What a press does: the player blows and the balloon grows that frame and does not shrink for the next 16;
   after them, without a press, it shrinks. */
static void bonus_1_take_press(struct object *object, const struct bonus_player *record)
{
	if (!(*bonus_player_presses_of(record) & 0x30))
	{
		if (object->bonus_1.growing == 0)
		{
			struct object *blower = object->bonus_1.blower;

			if (blower->animation_flags & ANIMATION_ENDED)
				object->timer = 1;
			if (object->timer != 0)
			{
				blower->animation_flags |= ANIMATION_HELD;
				object->bonus_1.middle_part->animation = ANIMATION_RESTART | 1;
			}
			object->bonus_1.growth = -0x1800;
		}
		else
			object->bonus_1.growing--;
	}
	else
	{
		object->timer = 0;
		struct object *blower = object->bonus_1.blower;
		blower->animation = 2;
		if (!balloon_is_played(object))
			blower->animation = 42;
		blower->animation_flags &= ~ANIMATION_HELD;
		struct object *middle_part = object->bonus_1.middle_part;
		if (middle_part->animation != 2)
			middle_part->animation = ANIMATION_RESTART | 2;
		object->bonus_1.growth = game_rules.bonus_details ? 0x1800 : 0x1C00;
		object->bonus_1.growing = 16;
	}
}

/* Stretches the balloon by its growth, or shrinks it: at random its height first or its width. */
static void bonus_1_stretch(struct object *object)
{
	game.balloon_shrinking = 0;
	if (object->bonus_1.growth >= 0)
	{
		if ((object->flags & OBJECT_WAS_HIT) || (random_byte() & 3))
		{
			if (bonus_1_stretch_height(object))
				bonus_1_stretch_width(object);
		}
		else if (bonus_1_stretch_width(object))
			bonus_1_stretch_height(object);
	}
	else
	{
		object->bonus_1.growth = -object->bonus_1.growth;
		game.balloon_shrinking++;
		if (random_byte() & 3)
		{
			if (bonus_1_stretch_height(object))
				bonus_1_stretch_width(object);
		}
		else if (bonus_1_stretch_width(object))
			bonus_1_stretch_height(object);
	}
}

/* Bonus 1: one player's balloon: a press makes it grow and keeps it from shrinking for 16 frames, else
   it shrinks; its zoom follows its size, and at the smallest it shows empty. */
void bonus_1_blow(struct object *object, const struct bonus_player *record, uint8_t player_number)
{
	if (game.scene_state == 0)
	{
		object->bonus_1.blower->animation_flags |= ANIMATION_HELD;
		return;
	}
	object->animation_flags &= ~ANIMATION_HELD;
	object->bonus_1.growth = 0;
	bonus_1_take_press(object, record);
	bonus_1_stretch(object);
	object->zoom_x = object->bonus_1.width_zoom >> 8;
	object->zoom_y = object->bonus_1.height_zoom >> 8;
	uint8_t negated_width = -(object->bonus_1.width_zoom >> 8);
	uint8_t negated_height = -(object->bonus_1.height_zoom >> 8);
	object->bonus_1.size = negated_height + negated_width;
	uint16_t scaled_box_size = (0x4000 / object->zoom_x) * 32;
	object->box_width = scaled_box_size >> 8;
	object->box_depth = 64;
	object->box_dx = 0;
	object->box_dy = 32;
	object->box_height = 1;
	if (balloon_is_played(object))
	{
		object->animation = ANIMATION_RESTART | 6;
		if ((object->bonus_1.width_zoom >> 8) == (NORMAL_SIZE * 11) / 4 && (object->bonus_1.height_zoom >> 8) == (NORMAL_SIZE * 11) / 4)
		{
			object->animation = ANIMATION_RESTART | 5;
			object->zoom_x = NORMAL_SIZE;
			object->zoom_y = NORMAL_SIZE;
		}
	}
}

/* In the first bonus, grows or shrinks the balloon's width by its growth, held between two limits;
   returns true at a limit. */
bool bonus_1_stretch_width(struct object *object)
{
	uint16_t scaled_growth = object->bonus_1.growth;
	uint16_t width_zoom = object->bonus_1.width_zoom;
	uint16_t change = ((((uint32_t)width_zoom * width_zoom) >> 16) * scaled_growth) >> 16;

	if (!game.balloon_shrinking)
		change = -change;
	change += object->bonus_1.width_zoom;
	if (change > (((NORMAL_SIZE * 11) / 4) << 8))
	{
		object->bonus_1.width_zoom = ((NORMAL_SIZE * 11) / 4) << 8;
		return true;
	}
	if (change >= (NORMAL_SIZE << 8))
	{
		object->bonus_1.width_zoom = change;
		return false;
	}
	object->bonus_1.width_zoom = NORMAL_SIZE << 8;
	return true;
}

/* In the first bonus, grows or shrinks the balloon's height by its growth, held between two limits;
   returns true at a limit. */
bool bonus_1_stretch_height(struct object *object)
{
	uint16_t scaled_growth = object->bonus_1.growth;
	uint16_t height_zoom = object->bonus_1.height_zoom;
	uint16_t change = ((((uint32_t)height_zoom * height_zoom) >> 16) * scaled_growth) >> 16;

	if (!game.balloon_shrinking)
		change = -change;
	change += object->bonus_1.height_zoom;
	if (change > (((NORMAL_SIZE * 11) / 4) << 8))
	{
		object->bonus_1.height_zoom = ((NORMAL_SIZE * 11) / 4) << 8;
		return true;
	}
	if (change >= ((NORMAL_SIZE / 2) << 8))
	{
		object->bonus_1.height_zoom = change;
		return false;
	}
	object->bonus_1.height_zoom = (NORMAL_SIZE / 2) << 8;
	return true;
}

/* The first bonus: runs a player's balloon by its flight: flying off, or popped. */
void bonus_1_flight(struct object *object)
{
	switch (object->bonus_1.flight)
	{
	case BONUS_1_FLY:
		bonus_1_fly(object);
		return;
	case BONUS_1_POPPED:
		bonus_1_popped(object);
		return;
	}
}

/* The first bonus: runs a flying balloon by its flight step: take off, lift off, speed up, rise. */
void bonus_1_fly(struct object *object)
{
	switch (object->bonus_1.flight_step)
	{
	case BONUS_1_TAKE_OFF:
		bonus_1_take_off(object);
		return;
	case BONUS_1_LIFT_OFF:
		bonus_1_lift_off(object);
		return;
	case BONUS_1_SPEED_UP:
		bonus_1_speed_up(object);
		return;
	case BONUS_1_RISE:
		bonus_1_rise(object);
		return;
	}
}

/* Bonus 1: a balloon's flight starts: the player holds on to it. */
void bonus_1_take_off(struct object *object)
{
	struct object *flyer = object->bonus_1.flyer;

	flyer->flags = OBJECT_SHOWN;
	flyer->animation = ANIMATION_RESTART | 3;
	if (!balloon_is_played(object))
		flyer->animation = ANIMATION_RESTART | 43;
	object->bonus_1.middle_part->animation = ANIMATION_RESTART | 3;
	struct object *blower = object->bonus_1.blower;
	blower->kind = KIND_MARGE_PORTRAIT;
	blower->animation = ANIMATION_RESTART | 15;
	object->bonus_1.lift_time = 32;
	object->bonus_1.flight_step++;
}

/* Bonus 1: the player and its balloon start rising. */
void bonus_1_lift_off(struct object *object)
{
	object->z_speed = PIXELS(5) / 8;
	if (--object->bonus_1.lift_time == 0)
	{
		object->bonus_1.flyer->z_speed = object->z_speed;
		object->bonus_1.flight_step++;
	}
}

/* Bonus 1: the flying player and balloon rise faster. */
void bonus_1_speed_up(struct object *object)
{
	object->z_speed += PIXELS(1) / 32;
	object->bonus_1.flyer->z_speed += PIXELS(1) / 32;
	object->bonus_1.flight_step++;
}

/* Bonus 1: the flying player and balloon rise faster; an absent player's balloon pops on the way up, and
   one past the top is gone. */
void bonus_1_rise(struct object *object)
{
	object->z_speed += PIXELS(1) / 32;
	object->bonus_1.flyer->z_speed += PIXELS(1) / 32;
	if (!balloon_is_played(object) && (object->z < 0 || object->z > 128))
	{
		object->bonus_1.flight = BONUS_1_POPPED;
		object->bonus_1.flight_step = 0;
	}
	if (object->z < 0 || object->z > 384)
	{
		object->flags = OBJECT_FREE;
		object->bonus_1.flyer->flags = OBJECT_FREE;
		game.bonus_1_balloons_gone++;
	}
}

/* The first bonus: runs a popped balloon by its step: pop, fall, lie, done. */
void bonus_1_popped(struct object *object)
{
	switch (object->bonus_1.flight_step)
	{
	case BONUS_1_POP:
		bonus_1_pop(object);
		break;
	case BONUS_1_FALL:
		bonus_1_fall(object);
		break;
	case BONUS_1_LIE:
		bonus_1_lie(object);
		break;
	case BONUS_1_FALL_DONE:
		bonus_1_fall_done();
		break;
	}
	if (object->animation_flags & ANIMATION_ENDED)
		object->flags = OBJECT_FREE;
}

/* The first bonus: the balloon pops with its sound and the player falls. */
void bonus_1_pop(struct object *object)
{
	queue_sound(SOUND_BURST);
	object->kind = KIND_FIREMAN_GOON;
	object->animation = ANIMATION_RESTART | 19;
	object->z_speed = 0;
	struct object *flyer = object->bonus_1.flyer;
	flyer->kind = KIND_GOON;
	flyer->attributes |= OBJECT_FACES_LEFT;
	flyer->animation = ANIMATION_RESTART | 13;
	object->bonus_1.flight_step++;
}

/* Bonus 1: the popped balloon's player falls to the floor and lands. */
void bonus_1_fall(struct object *object)
{
	if (apply_gravity(object->bonus_1.flyer))
	{
		object->bonus_1.flyer->animation = ANIMATION_RESTART | 14;
		object->bonus_1.lie_time = 96;
		object->bonus_1.flight_step++;
	}
}

/* Bonus 1: the fallen player lies for 96 frames. */
void bonus_1_lie(struct object *object)
{
	if (--object->bonus_1.lie_time == 0)
		object->bonus_1.flight_step++;
}

/* Bonus 1: counts the fallen player as gone. */
void bonus_1_fall_done(void)
{
	game.bonus_1_balloons_gone++;
}

/* Bonus 1: whether a player's balloon has grown past its limit. */
bool bonus_1_any_balloon_full(void)
{
	struct object *balloon = &game.objects[0];

	for (uint8_t balloon_count = 0; balloon_count < 4; balloon_count++)
	{
		if (balloon->bonus_1.size >= 416)
			return true;
		balloon = balloon + 2;
	}
	return false;
}

/* The bonuses' timer: counts a frame down (true when the time is up). */
bool bonus_timer_tick(void)
{
	if (game.bonus_frames > 2)
	{
		game.bonus_frames -= 2;
		return false;
	}
	game.bonus_frames = 0;
	if (game.bonus_seconds != 0)
	{
		game.bonus_seconds--;
		game.bonus_frames = 98;
		return false;
	}
	game.bonus_draw_x = 224;
	game.bonus_draw_y = 184;
	bonus_draw_timer();
	return true;
}

/* Does nothing: the bonuses' timer is not drawn (the drawing after it, unused_bonus_draw_timer_digits,
   nothing calls). */
void bonus_draw_timer(void)
{
	if (game_rules.bonus_details)
		bonus_print_time();
}

/* Unused: would draw the bonus timer's 4 digits, seconds and frames, as sprites. */
void unused_bonus_draw_timer_digits(void)
{
	struct object *object = &game.objects[9];

	for (uint8_t digit_count = 4; digit_count != 0; digit_count--)
	{
		object->flags = OBJECT_SHOWN;
		object->kind = KIND_SCREEN_PIECES;
		object->x = game.bonus_draw_x;
		game.bonus_draw_x += 16;
		object->y = 160;
		object->z = game.bonus_draw_y;
		if (digit_count == 3)
			game.bonus_draw_x += 8;
		object = object + 1;
	}
	object = &game.objects[9];
	uint8_t seconds_tens = game.bonus_seconds / 10;
	if (seconds_tens == 0)
		object->flags = OBJECT_FREE;
	object->animation = seconds_tens - 0x50;
	object = object + 1;
	object->animation = game.bonus_seconds % 10 - 0x50;
	object = object + 1;
	object->animation = game.bonus_frames / 10 - 0x50;
	object[1].animation = game.bonus_frames % 10 - 0x50;
}

/* Does nothing: the sign that would go with bonus 1 (unused_bonus_1_put_sign, right after it) is not
   put. */
void bonus_1_draw_sign(void)
{
	if (game_rules.bonus_details)
		print_big_text(bonus_time_text, 0);
}

/* Unused: would put a sign at the bonus screen's drawing position. */
void unused_bonus_1_put_sign(void)
{
	game.objects[8].flags = OBJECT_SHOWN;
	game.objects[8].kind = KIND_SCREEN_PIECES;
	game.objects[8].animation = ANIMATION_RESTART | 15;
	game.objects[8].x = game.bonus_draw_x;
	game.objects[8].y = 160;
	game.objects[8].z = game.bonus_draw_y;
}

/* Bonus 1: puts each player's balloon and its three parts (the character blowing, the part between and
   the one that flies with it), the absent players' in their own look. */
void bonus_1_put_players(void)
{
	struct object *balloon = &game.objects[0];

	for (uint8_t player_number = 0; player_number < 4; player_number++)
	{
		if (game_rules.choose_character)
			bonus_1_put_with_look(player_number, balloon_is_played(balloon) ? balloon->bonus_1.in_game : 16);
		else
		{
			bonus_put_placement(balloon, player_number);
			if (!balloon->bonus_1.in_game)
				bonus_put_placement(balloon, 16);
		}
		balloon->timer = 1;
		balloon->zoom_x = NORMAL_SIZE;
		if (!balloon_is_played(balloon))
			balloon->zoom_x = (NORMAL_SIZE * 11) / 4;
		balloon->bonus_1.width_zoom = 0xB000;
		balloon->zoom_y = NORMAL_SIZE;
		if (!balloon_is_played(balloon))
			balloon->zoom_y = (NORMAL_SIZE * 11) / 4;
		balloon->bonus_1.height_zoom = 0xB000;
		balloon = balloon + 2;
	}
	struct object *player_object = &game.objects[0];
	for (uint8_t balloon_player_number = 0; balloon_player_number != 4; balloon_player_number++)
	{
		for (uint8_t balloon_part = 0; balloon_part != 3; balloon_part++)
		{
			struct object *placed_part;

			if (game_rules.choose_character)
				placed_part = bonus_1_put_with_look(balloon_part * 4 + balloon_player_number + 4,
					balloon_is_played(player_object) ? balloon_part * 4 + player_object->bonus_1.in_game + 4 : 17 + balloon_part);
			else
			{
				placed_part = bonus_put_placement(player_object, balloon_part * 4 + balloon_player_number + 4);
				if (!player_object->bonus_1.in_game)
					placed_part = bonus_put_placement(placed_part, 17 + balloon_part);
			}
			if (balloon_part == 0)
				player_object->bonus_1.flyer = placed_part;
			else if (balloon_part == 1)
				player_object->bonus_1.middle_part = placed_part;
			else
				player_object->bonus_1.blower = placed_part;
		}
		player_object->bonus_1.flyer->flags = OBJECT_FREE;
		player_object = player_object + 2;
	}
}

/* Gives an object what its placement says: what it is, its animation, its x and its height, but for the
   ones the placement leaves as they are (FFFF). */
struct object *take_placement(struct object *object, const struct placement *placement_record, int16_t place_y)
{
	object->kind = placement_record->kind;
	object->animation = placement_record->animation | ANIMATION_RESTART;
	uint16_t placement_x = placement_record->x;
	if (placement_x != 0xFFFF)
		object->x = placement_x;
	object->y = place_y;
	int16_t z = placement_record->z;
	if (z != -1)
		object->z = z;
	return object;
}

/* The bonuses: puts the given record of bonus_placements (its object, or the caller's where it says
   FFFF; its kind, animation, x and height, FFFF keeping the old one) and hands back the object. */
struct object *bonus_put_placement(struct object *default_object, uint8_t record_number)
{
	const struct placement *placement_record = bonus_placements[record_number];
	struct object *placed = placement_record->object == CALLERS_OBJECT ? default_object : &game.objects[placement_record->object];

	placed->flags |= OBJECT_SHOWN;
	return take_placement(placed, placement_record, 176);
}

/* Bonus 1: copies each player in the game's newly pressed controls into its bonus record. */
void bonus_1_take_presses(void)
{
	if (game_rules.choose_character)
	{
		bonus_1_take_seat_presses();
		return;
	}
	struct object *balloon = &game.objects[0];

	for (uint8_t player_counter = 0; player_counter < 4; player_counter++)
	{
		if (balloon->bonus_1.in_game)
		{
			const struct bonus_player *bonus_player = bonus_1_player_records[player_counter];

			*bonus_player_presses_of(bonus_player) = *bonus_player_controls_pressed_of(bonus_player);
		}
		balloon = balloon + 2;
	}
}

/* Bonus 1: gives each absent player a press rate (frames between presses) for its balloon to blow by
   itself. */
void bonus_1_set_absent_rates(void)
{
	uint8_t absent_player_seen = 0;
	uint8_t record_index = random_byte() & 3;

	for (uint8_t player_counter = 0; player_counter < 4; player_counter++)
	{
		struct object *player_object = bonus_player_object_of(bonus_1_player_records[record_index]);

		if (!balloon_is_played(player_object))
		{
			if (!absent_player_seen)
			{
				absent_player_seen++;
				player_object->bonus_1.press_rate = 0;
			}
			else
				player_object->bonus_1.press_rate = player_counter + record_index;
		}
		player_object->bonus_1.press_rate += game_rules.bonus_details ? 4 : 5;
		record_index = (record_index + 1) & 3;
	}
}

/* Bonus 1: the absent players press by themselves, one press each so many frames. */
void bonus_1_absent_presses(void)
{
	struct object *balloon = &game.objects[0];

	for (uint8_t player_counter = 0; player_counter < 4; player_counter++)
	{
		if (!balloon_is_played(balloon))
		{
			const struct bonus_player *bonus_player = bonus_1_player_records[player_counter];

			if (balloon->bonus_1.press_wait != 0)
			{
				*bonus_player_presses_of(bonus_player) = 0;
				balloon->bonus_1.press_wait--;
			}
			else
			{
				*bonus_player_presses_of(bonus_player) = 0x10;
				balloon->bonus_1.press_wait = balloon->bonus_1.press_rate;
			}
		}
		balloon = balloon + 2;
	}
}

/* The first bonus: plays the press sound when a player presses, at most once each 32 frames. */
void bonus_1_press_sound(void)
{
	if (!(game.bonus_1_press_sound_frames & 0x80))
		game.bonus_1_press_sound_frames++;
	uint8_t presses = 0;
	for (uint8_t player_counter = 0; player_counter < 4; player_counter++)
	{
		presses |= *bonus_player_presses_of(bonus_1_player_records[player_counter]);
	}
	if ((presses & 0x3F) && game.bonus_1_press_sound_frames > 32)
	{
		game.bonus_1_press_sound_frames = 0;
		queue_sound(SOUND_BONUS_1_BLOW);
	}
}

/* Bonus 1: marks each player's object with whether the player is in the game. */
void bonus_mark_players_in_game(void)
{
	if (game_rules.choose_character)
	{
		bonus_mark_seats_in_game();
		return;
	}
	struct object *balloon = &game.objects[0];
	uint8_t player_bit = 1;

	for (uint8_t players_left = 4; players_left != 0; players_left--)
	{
		balloon->bonus_1.in_game = 0;
		if (player_bit & game.players_playing)
			balloon->bonus_1.in_game++;
		player_bit <<= 1;
		balloon = balloon + 2;
	}
}

/* Bonus 1: has the 4 players' objects drawn zoomed (by their balloon's size). */
uint8_t bonus_1_zoom_players(void)
{
	struct object *object = &game.objects[0];
	uint8_t players_left;

	for (players_left = 4; players_left != 0; players_left--)
	{
		object->flags |= OBJECT_ZOOMED;
		object = object + 2;
	}
	return players_left;
}

/* The bonuses' introduction: runs the camera's pan by its step; true when it is over. */
bool bonus_pan(void)
{
	switch (game.step_subphase)
	{
	case BONUS_PAN_START:
		return bonus_pan_start(gauge_player_counters_of(gauge_player_records[3]));
	case BONUS_PAN_UP:
		return bonus_pan_up();
	}
	unreachable();
}

/* The bonuses' introduction: goes on to the camera's pan; it shows nothing. The fourth player's
   count to go on starts again from 80 in it, or its GAME OVER has 64 frames left. */
bool bonus_pan_start(struct player_counters *player_counters)
{
	if (game_rules.choose_character)
	{
		bonus_number_characters();
		game.step_subphase++;
		return false;
	}
	if (game.player_variables[3].state == PLAYER_GAME_OVER)
		player_counters->game_over_frames = 128;
	else
		player_counters->seconds = 80;
	game.step_subphase++;
	return false;
}

/* The bonuses' introduction: pans the view down 3 a frame, the backdrop rising on the screen with the
   picture, until the scroll is back at 0 (true). */
bool bonus_pan_up(void)
{
	game.objects[8].z_speed = PIXELS(3);
	uint16_t scroll_y_read = game.layer_a_scroll_y;
	game.layer_a_scroll_y = scroll_y_read + 3;
	if (scroll_y_read + 3 <= 0xFFFF)
		return false;
	game.layer_a_scroll_y = 0;
	game.objects[8].z_speed = 0;
	game.objects[8].z = 207;
	game.objects[8].animation_flags = ANIMATION_DRAW_NOW;
	game.step_subphase = BONUS_PAN_START;
	return true;
}

/* The bonuses' introduction: shows the press hints in turn, one pair after the other with a gap between. */
void bonus_blink_hints(void)
{
	switch ((game.frame_count & 0x60) >> 5)
	{
	case BONUS_HIDE_HINTS:
	case BONUS_HIDE_HINTS_2:
		bonus_hide_hints();
		return;
	case BONUS_SHOW_HINTS_1:
		bonus_show_hints_1();
		return;
	case BONUS_SHOW_HINTS_2:
		bonus_show_hints_2();
		return;
	}
}

/* The bonuses' introduction: hides the press hints. */
void bonus_hide_hints(void)
{
	game.objects[9].flags = OBJECT_FREE;
	game.objects[10].flags = OBJECT_FREE;
}

/* Shows two of the bonus stage's objects by their placements, the second one behind. */
static void bonus_show_two_hints(uint8_t first, uint8_t second)
{
	struct object *object = bonus_put_placement(NULL, first);

	object->flags = OBJECT_SHOWN;
	object = bonus_put_placement(NULL, second);
	object->flags = OBJECT_SHOWN;
	object->attributes = OBJECT_PRIORITY_2;
}

/* The bonuses' introduction: shows the first pair of press hints. */
void bonus_show_hints_1(void)
{
	bonus_show_two_hints(21, 22);
}

/* The bonuses' introduction: shows the second pair of press hints. */
void bonus_show_hints_2(void)
{
	bonus_show_two_hints(23, 24);
}

/* The bonuses: puts the backdrop from the bonus placements back when its object is off. */
void bonus_keep_backdrop(void)
{
	struct object *backdrop = &game.objects[bonus_placements[25]->object];

	if (backdrop->flags != OBJECT_FREE)
		return;
	struct object *object = bonus_put_placement(backdrop, 25);
	object->flags = OBJECT_SHOWN;
}

/* The bonuses' introduction: shows the bonus' title by its step: a wait, then the title and its sound. */
void bonus_title(uint8_t bonus_number)
{
	switch (game.bonus_title_step)
	{
	case BONUS_TITLE_WAIT:
		bonus_title_wait();
		return;
	case BONUS_TITLE_SHOW:
		bonus_title_show(bonus_number);
		return;
	case BONUS_TITLE_DONE:
		bonus_title_done();
		return;
	}
}

/* The bonuses' introduction: waits 192 frames before the title. */
void bonus_title_wait(void)
{
	game.bonus_title_frames = 192;
	game.bonus_title_step++;
}

/* The bonuses' introduction: puts the given bonus' title and plays its voice. */
void bonus_title_show(uint8_t bonus_number)
{
	if (--game.bonus_title_frames != 0)
		return;
	uint8_t bonus_index = bonus_number;
	bonus_number += 26;
	struct object *title = bonus_put_placement(NULL, bonus_number);
	title->flags = OBJECT_SHOWN;
	queue_sound(bonus_intro_sounds[bonus_index]);
	game.bonus_title_step++;
}

/* The bonuses' introduction: the title is up (nothing more to do). */
void bonus_title_done(void)
{
}

/* The bonuses' end: each player in first place with points gets 20 health, up to the full 40. */
void bonus_reward_winners(void)
{
	if (game_rules.bonus_details)
		return;
	struct object *box = &game.objects[14];
	struct player_values *values = &game.player_variables[0];

	for (uint8_t boxes_to_check = 0; boxes_to_check < 4; boxes_to_check++)
	{
		if (box->bonus_results.look == 3 && box->bonus_results.place == 1 && !box->bonus_results.no_points)
		{
			values->kept_life += 20;
			if (values->kept_life > 40)
				values->kept_life = 40;
		}
		box = box + 2;
		values = values + 1;
	}
}

/* The place from the left that a character has in the bonuses: its own, or, with two seats, what bonus_number_characters gave it. */
uint8_t bonus_place_of(uint8_t character)
{
	return game_rules.choose_character ? game.seats.bonus_places[character] : character;
}

/* The character that has a place in the bonuses. */
uint8_t bonus_character_of(uint8_t place)
{
	return game_rules.choose_character ? game.seats.bonus_characters[place] : place;
}

/* Gives each character its place in the bonuses: the seats' have the second and the third, and the others those that are left. */
void bonus_number_characters(void)
{
	bool taken[4] = { false, false, false, false };

	memset(game.seats.bonus_places, 0xFF, sizeof(game.seats.bonus_places));
	for (uint8_t seat = 0; seat < SEATS; seat++)
	{
		if (!(game.seats.playing & 1 << seat))
			continue;
		game.seats.bonus_places[game.seats.characters[seat]] = seat + 1;
		game.seats.bonus_characters[seat + 1] = game.seats.characters[seat];
		taken[seat + 1] = true;
	}
	for (uint8_t place = 0; place < 4; place++)
	{
		if (taken[place])
			continue;
		uint8_t character = 0;
		while (game.seats.bonus_places[character] != 0xFF)
			character++;
		game.seats.bonus_places[character] = place;
		game.seats.bonus_characters[place] = character;
	}
}

/* Whether somebody blows a balloon (with two seats, it says which character). */
bool balloon_is_played(const struct object *balloon)
{
	return game_rules.choose_character ? balloon->bonus_1.in_game != NO_CHARACTER : balloon->bonus_1.in_game != 0;
}

/* Bonus 1: gives the seats that play their balloons, the second and the third. */
void bonus_mark_seats_in_game(void)
{
	for (uint8_t place = 0; place < 4; place++)
		game.objects[2 * place].bonus_1.in_game = NO_CHARACTER;
	for (uint8_t seat = 0; seat < SEATS; seat++)
		if (game.seats.playing & 1 << seat)
			game.objects[2 * (seat + 1)].bonus_1.in_game = game.seats.characters[seat];
}

/* Bonus 1: puts what one of the placements puts, in its place, with the look of another one. */
struct object *bonus_1_put_with_look(uint8_t place_record, uint8_t look_record)
{
	const struct placement *place = bonus_placements[place_record];
	struct object *object = &game.objects[place->object];

	object->flags |= OBJECT_SHOWN;
	take_placement(object, place, 176);
	object->kind = bonus_placements[look_record]->kind;
	object->animation = bonus_placements[look_record]->animation | ANIMATION_RESTART;
	return object;
}

/* Bonus 1: copies what the characters of the two seats newly press into the records of their balloons. */
void bonus_1_take_seat_presses(void)
{
	for (uint8_t seat = 0; seat < SEATS; seat++)
	{
		uint8_t character = game.objects[2 * (seat + 1)].bonus_1.in_game;

		if (character != NO_CHARACTER)
			game.bonus_1_presses[seat + 1] = game.player_controls[character].pressed;
	}
}
