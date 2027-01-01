/**
 *    Name:        bosses/stage_8_boss.c
 *    Description: stage 8's first boss: its states and phases, the bombs it throws, its speech balloon
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    01-01-2027
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (Konami, 1991), decompiled into C by tools/decompile.py with the names of
 *    symbols.txt.
 */
#include "game.h"

/* Stage 8's first boss: steps its random number, starts its next phase with 128 health when its health
   falls to 72, and runs its current state. */
void stage_8_boss_run(struct object *boss)
{
	boss->stage_8_boss.random = stage_8_boss_next_random(boss->stage_8_boss.random);
	uint8_t countdown_value = boss->stage_8_boss.random;

	if (boss->stage_8_boss.phases_left != STAGE_8_BOSS_PHASE_3)
	{
		countdown_value = boss->vitality;
		if (countdown_value <= 72)
		{
			boss->stage_8_boss.phases_left--;
			boss->vitality = 128;
		}
	}
	switch (boss->stage_8_boss.phase)
	{
	case STAGE_8_BOSS_START:
		stage_8_boss_start(boss);
		return;
	case STAGE_8_BOSS_WAIT_TO_ENTER:
		stage_8_boss_wait_to_enter(boss);
		return;
	case STAGE_8_BOSS_TIMED_STATE:
	case STAGE_8_BOSS_TIMED_STATE_2:
	case STAGE_8_BOSS_TIMED_STATE_3:
	case STAGE_8_BOSS_TIMED_STATE_4:
	case STAGE_8_BOSS_TIMED_STATE_5:
		stage_8_boss_timed_state(boss);
		return;
	case STAGE_8_BOSS_SPEAK:
	case STAGE_8_BOSS_SPEAK_2:
		stage_8_boss_speak(boss);
		return;
	case STAGE_8_BOSS_START_MUSIC:
		stage_8_boss_start_music(boss);
		return;
	case STAGE_8_BOSS_OPENING_THROW:
		stage_8_boss_opening_throw(boss);
		return;
	case STAGE_8_BOSS_FIGHT:
		stage_8_boss_fight(boss);
		return;
	case STAGE_8_BOSS_IDLE:
		stage_8_boss_idle();
		return;
	case STAGE_8_BOSS_THROW:
	case STAGE_8_BOSS_THROW_2:
		stage_8_boss_throw(boss);
		return;
	case STAGE_8_BOSS_RUN_AROUND:
		stage_8_boss_run_around(boss);
		return;
	case STAGE_8_BOSS_WALK_AND_BOMB:
		stage_8_boss_walk_and_bomb(boss);
		return;
	case STAGE_8_BOSS_KEEP_AWAY:
		stage_8_boss_keep_away(boss);
		return;
	case STAGE_8_BOSS_JUMP:
		stage_8_boss_jump(boss);
		return;
	case STAGE_8_BOSS_ATTACK:
		stage_8_boss_attack(boss);
		return;
	case STAGE_8_BOSS_ATTACK_2:
		stage_8_boss_attack_2(boss);
		return;
	case STAGE_8_BOSS_LAUGH:
		stage_8_boss_laugh(boss);
		return;
	case STAGE_8_BOSS_DASH:
		stage_8_boss_dash(boss);
		return;
	case STAGE_8_BOSS_REEL:
	case STAGE_8_BOSS_REEL_2:
		stage_8_boss_reel(boss);
		return;
	case STAGE_8_BOSS_FALL_DOWN:
		stage_8_boss_fall_down(boss);
		return;
	case STAGE_8_BOSS_DEFEAT_BLAST:
	case STAGE_8_BOSS_DEFEAT_BLAST_2:
		stage_8_boss_defeat_blast(boss);
		return;
	case STAGE_8_BOSS_DEFEAT_WAIT:
		stage_8_boss_defeat_wait(boss);
		return;
	case STAGE_8_BOSS_VANISH:
		stage_8_boss_vanish(boss, countdown_value);
		return;
	case STAGE_8_BOSS_ATTACK_WIND_UP:
		stage_8_boss_attack_wind_up(boss);
		return;
	}
}

/* The speech balloon stage 3's and stage 8's bosses put above themselves when they speak: shows its
   animation for 96 frames (another one, recoloured, in the cemetery), then goes. */
void boss_speech_balloon_run(struct object *balloon)
{
	if (balloon->flags == OBJECT_HIDDEN)
	{
		balloon->attributes = 0;
		balloon->flags = OBJECT_SHOWN;
		balloon->animation = ANIMATION_RESTART | 4;
		if (game.scene == SCENE_CEMETERY)
		{
			balloon->animation = ANIMATION_RESTART | 2;
			balloon->attributes = OBJECT_OWN_COLOUR;
		}
		balloon->kind = KIND_SPEECH_BALLOONS;
		balloon->boss_speech_balloon.frames_left = 96;
	}
	if (--balloon->boss_speech_balloon.frames_left == 0)
		balloon->flags = OBJECT_FREE;
}

/* A bomb the stage 8 boss throws: runs its state (thrown, flying, blast, bouncing). */
void stage_8_boss_bomb_run(struct object *bomb)
{
	switch (bomb->stage_8_boss_bomb.phase)
	{
	case STAGE_8_BOSS_BOMB_THROW:
		stage_8_boss_bomb_throw(bomb);
		return;
	case STAGE_8_BOSS_BOMB_FLY:
		stage_8_boss_bomb_fly(bomb);
		return;
	case STAGE_8_BOSS_BOMB_BLAST:
		stage_8_boss_bomb_blast(bomb);
		return;
	case STAGE_8_BOSS_BOMB_BOUNCE:
		stage_8_boss_bomb_bounce(bomb);
		return;
	}
	unreachable();
}

/* Stops the bomb and sets its animation, state and timer. */
void stage_8_boss_bomb_set_state(struct object *bomb, uint8_t phase, uint8_t timer, uint8_t animation_number)
{
	bomb->animation = animation_number;
	bomb->x_speed = 0;
	bomb->y_speed = 0;
	bomb->stage_8_boss_bomb.phase = phase;
	bomb->stage_8_boss_bomb.state_timer = timer;
}

/* Marks the object in the air. */
void stage_8_boss_set_in_air(struct object *self)
{
	self->flags |= OBJECT_IN_AIR;
}

/* Marks the object on the floor. */
void stage_8_boss_set_on_floor(struct object *self)
{
	self->flags &= ~OBJECT_IN_AIR;
}

/* Pulls the boss down to its floor; on landing stops its fall. Not zero once it is on the floor. */
static bool stage_8_boss_settle(struct object *boss, int16_t floor_height)
{
	if (floor_height < boss->z)
	{
		boss->z_speed -= PIXELS(3) / 8;
		return false;
	}
	boss->z = floor_height;
	if (boss->z_speed != 0)
	{
		boss->z_speed = 0;
		stage_8_boss_set_on_floor(boss);
	}
	return true;
}

/* Stops the object's x or y speed at walls, takes the floor under it, and lets it fall: true once it is
   on the floor. */
bool stage_8_boss_move(struct object *boss)
{
	uint8_t cell = floor_ahead(boss);

	if (cell & 0x80)
	{
		cell = floor_ahead_x(boss);
		if (!(cell & 0x80))
			boss->y_speed = 0;
		else
		{
			boss->x_speed = 0;
			cell = floor_ahead_y(boss);
			bool no_floor = (cell & 0x80) != 0;
			if (no_floor)
			{
				if (no_floor)
				{
					boss->y_speed = 0;
					boss->x_speed = 0;
					return stage_8_boss_settle(boss, boss->floor_z);
				}
				boss->y_speed = 0;
			}
		}
	}
	boss->attributes = (boss->attributes & ~OBJECT_PRIORITY) | (cell & OBJECT_PRIORITY);
	int16_t floor_height = FLOOR_HEIGHT(cell);
	if (boss->z < floor_height)
	{
		boss->y_speed = 0;
		boss->x_speed = 0;
		floor_height = boss->floor_z;
	}
	else
		boss->floor_z = floor_height;
	return stage_8_boss_settle(boss, floor_height);
}

/* Gives a random player that is in play. */
struct object *stage_8_boss_pick_player(void)
{
	struct object *player = stage_boss_next_player_slot(&game.objects[(random_byte() & 3) * 2]);

	if (player->flags == OBJECT_FREE)
	{
		player = stage_boss_next_player_slot(player);
		if (player->flags == OBJECT_FREE)
		{
			player = stage_boss_next_player_slot(player);
			if (player->flags == OBJECT_FREE)
				player = stage_boss_next_player_slot(player);
		}
	}
	return player;
}

/* Notes which player hit it, for the score. */
void stage_8_boss_credit_hitter(struct object *boss)
{
	boss->points = boss->hit_by->shadow_player & ~SHADOW;
}

/* Marks its score for the player who beat it. */
void stage_8_boss_give_score(struct object *boss)
{
	boss->points |= POINTS_DUE | points_of_its_own(POINTS_100);
}

/* Looks for a player in the game close to the boss, within reach_x across and reach_y in depth; says
   whether there is one. */
bool stage_8_boss_find_close_player(struct object *boss)
{
	uint8_t playing_bits = game.players_playing;
	bool player_close = stage_boss_player_is_near(boss, &game.objects[0], playing_bits);

	playing_bits >>= 1;
	if (!player_close)
	{
		player_close = stage_boss_player_is_near(boss, &game.objects[2], playing_bits);
		playing_bits >>= 1;
		if (!player_close)
		{
			player_close = stage_boss_player_is_near(boss, &game.objects[4], playing_bits);
			playing_bits >>= 1;
			if (!player_close)
				player_close = stage_boss_player_is_near(boss, &game.objects[6], playing_bits);
		}
	}
	return player_close;
}

/* The boss can not be hurt. */
bool stage_8_boss_make_invulnerable(struct object *boss)
{
	boss->flags |= OBJECT_INVULNERABLE;
	return boss->flags == OBJECT_FREE;
}

/* The boss can be hurt again. */
void stage_8_boss_make_vulnerable(struct object *boss)
{
	boss->flags &= ~OBJECT_INVULNERABLE;
}

/* Takes a player's blow of strength 17 or more: sounds and marks its spark on the player; beaten when
   its health is at or below the limit for the players in the game, noting the hitter. Returns false when
   no such blow landed. */
bool stage_8_boss_take_hit(struct object *boss, const uint8_t *limits)
{
	if (!(boss->flags & OBJECT_WAS_HIT))
		return false;
	int8_t hit = boss->hit;
	if (hit < 0x11)
		return false;
	stage_boss_take_blow(boss, hit);
	uint8_t health = boss->vitality;
	uint8_t players = game.player_count;
	if (health <= limits[players])
		health = boss->vitality;
	if (health <= limits[players])
	{
		boss->vitality = 0;
		stage_8_boss_credit_hitter(boss);
	}
	queue_sound(SOUND_BOSS_HIT);
	return true;
}

/* Blinks, safe, until its timer runs out, then is gone with its score given (true). */
bool stage_8_boss_blink_out(struct object *boss)
{
	boss->flags = (boss->flags ^ OBJECT_SHOWN) | OBJECT_INVULNERABLE;
	if (--boss->stage_8_boss.state_timer != 0)
		return false;
	boss->flags = OBJECT_FREE;
	stage_8_boss_give_score(boss);
	return true;
}

/* At its animation's marked frames hits with a blow that knocks up and can be hurt, else no hit; true
   when the animation has ended. */
bool stage_8_boss_hit_on_frame(struct object *boss)
{
	uint8_t attack = HIT_KNOCK_UP;
	uint8_t damage = 4;

	if (boss->animation_flags & ANIMATION_MARK)
		stage_8_boss_make_vulnerable(boss);
	else
	{
		damage = 0;
		attack = HIT_NONE;
	}
	boss->damage = damage;
	boss->attack = attack;
	return (boss->animation_flags & ANIMATION_ENDED) != 0;
}

/* Faces the way it moves, starting its animation again when it turns. */
void stage_8_boss_face_motion(struct object *boss)
{
	uint8_t facing = 0;

	if (boss->x_speed < 0)
		facing = 0x40;
	if ((facing ^ boss->attributes) & 0x40)
	{
		boss->attributes ^= OBJECT_FACES_LEFT;
		boss->animation |= ANIMATION_RESTART;
	}
}

/* What the boss's random numbers go on from, by the player it goes for. */
static uint16_t stage_8_boss_random_from(const struct object *target_player)
{
	static const uint16_t starts[4] = { 0x4A40, 0x4B00, 0x4BC0, 0x4C80 };

	return target_player != NULL ? starts[object_number(target_player) / 2] : 0;
}

/* Faces the nearest player. */
void stage_8_boss_face_nearest_player(struct object *boss)
{
	struct object *target_player = enemy_target_nearest_player(boss);

	boss->stage_8_boss.random = stage_8_boss_random_from(target_player);
	boss->attributes &= ~OBJECT_FACES_LEFT;
	if (is_left_of(target_player, boss))
		boss->attributes |= OBJECT_FACES_LEFT;
}

/* Unused: sets its speeds from a direction and the speed a table gives for the rank. */
void unused_stage_8_boss_set_speed_by_rank(struct object *object, const uint8_t *speeds_by_rank, uint8_t direction)
{
	set_speeds_from_direction(object, direction, speeds_by_rank[game.rank / 2]);
}

/* True when it has no x or y speed. */
bool stage_8_boss_is_still(struct object *boss)
{
	return boss->x_speed == 0 && boss->y_speed == 0;
}

/* Unused: shades the boss by its vitality, in steps a table gives for the players in the game. */
void unused_stage_8_boss_shade_by_players(struct object *object, const uint8_t *piece_health_by_players, uint8_t gauge_number)
{
	boss_shade_by_vitality(object, piece_health_by_players[game.player_count], gauge_number);
}

/* Stops it and starts the state given. */
void stage_8_boss_stop_and_start_state(struct object *boss, uint8_t new_phase)
{
	boss->x_speed = 0;
	boss->y_speed = 0;
	stage_8_boss_start_state(boss, new_phase);
}

/* Starts the state given with its timer and animation from stage_8_boss_state_starts. */
void stage_8_boss_start_state(struct object *boss, uint8_t new_phase)
{
	const struct state_start *state_start_table = stage_8_boss_state_starts;

	boss->stage_8_boss.phase = new_phase;
	boss->stage_8_boss.state_timer = state_start_table[new_phase].wait;
	boss->animation = state_start_table[new_phase].animation;
}

/* Unused: sets its random number to a fixed value and puts it on the floor. */
void unused_stage_8_boss_mark_on_floor(struct object *boss)
{
	boss->stage_8_boss.random = 0x1234;
	stage_8_boss_set_on_floor(boss);
}

/* Sets the boss up: its kind, 128 health with two more phases to go, at x 416, the bombs' random number
   taken from the game's. */
void stage_8_boss_start(struct object *boss)
{
	boss->kind = KIND_SMITHERS;
	boss->vitality = 128;
	boss->stage_8_boss.health_mark = 128;
	boss->stage_8_boss.phase = STAGE_8_BOSS_WAIT_TO_ENTER;
	boss->stage_8_boss.run_speed = 2;
	game.stage_kept_object = NULL;
	game.stage_8_boss_bomb_random = game.random_state;
	boss->stage_8_boss.phases_left = 2;
	boss->x = 416;
}

/* Waits while the stage still scrolls, then shows itself and walks in from the right. */
void stage_8_boss_wait_to_enter(struct object *boss)
{
	if (!game.stage_scrolls_on)
	{
		boss->x_speed = -PIXELS(2);
		boss->flags = OBJECT_SHOWN;
		boss->attributes |= OBJECT_FACES_LEFT;
		stage_8_boss_start_state(boss, STAGE_8_BOSS_TIMED_STATE);
	}
}

/* A timed state (walking in, poses before and after the fight, its defeat): holds the scroll, moves, and
   at the end of its time goes to the next state. */
void stage_8_boss_timed_state(struct object *boss)
{
	game.camera_x_held = 1;
	game.camera_y_held = true;
	stage_8_boss_move(boss);
	if (--boss->stage_8_boss.state_timer == 0)
		stage_8_boss_next_state(boss);
}

/* Starts its next state, with a sound when it leaves the first state of its defeat. */
void stage_8_boss_next_state(struct object *boss)
{
	if (boss->stage_8_boss.phase == STAGE_8_BOSS_TIMED_STATE_4)
		queue_sound(SOUND_STAGE_8_BOSS_MOVES);
	stage_8_boss_stop_and_start_state(boss, boss->stage_8_boss.phase + 1);
}

/* After its pose, asks for the scene's next music (the boss's) and goes on. */
void stage_8_boss_start_music(struct object *boss)
{
	if (--boss->stage_8_boss.state_timer == 0)
	{
		game.boss_arrived = 1;
		stage_8_boss_stop_and_start_state(boss, boss->stage_8_boss.phase + 1);
	}
}

/* In the second of its two speaking states puts its speech balloon above it and plays its voice; in both
   it then goes to the next state. */
void stage_8_boss_speak(struct object *boss)
{
	if (--boss->stage_8_boss.state_timer != 0 || boss->stage_8_boss.phase == STAGE_8_BOSS_SPEAK_2)
	{
		spawn_list_2_child(boss, stage_8_boss_speak_child);
		queue_sound(VOICE_STAGE_8_BOSS_SPEAKS);
	}
	stage_8_boss_next_state(boss);
}

/* Unused: does nothing. */
void unused_stage_8_boss_no_op(void)
{
}

/* Its first throw: two bombs for each player in the game; when the animation ends it can be hit and the
   fight goes on. */
void stage_8_boss_opening_throw(struct object *boss)
{
	if (boss->animation_flags & ANIMATION_MARK)
		stage_8_boss_throw_bombs(boss, game.player_count * 2);
	if (!(boss->animation_flags & ANIMATION_ENDED))
		return;
	boss->flags = OBJECT_SHOWN | OBJECT_HITTABLE;
	boss->damage = 0;
	boss->attack = HIT_NONE;
	stage_boss_set_hit_box(boss, stage_8_boss_box);
	boss->stage_8_boss.count_down = 86;
	stage_8_boss_next_state(boss);
}

/* The fight: frees the scroll and runs its phase (first, second or third by its phases to go). */
void stage_8_boss_fight(struct object *boss)
{
	game.camera_x_held = 0;
	game.camera_y_held = false;
	switch (boss->stage_8_boss.phases_left)
	{
	case STAGE_8_BOSS_PHASE_3:
		stage_8_boss_phase_3(boss);
		return;
	case STAGE_8_BOSS_PHASE_2:
		stage_8_boss_phase_2(boss);
		return;
	case STAGE_8_BOSS_PHASE_1:
		stage_8_boss_phase_1(boss);
		return;
	}
}

/* Its first phase: walks toward the nearest player or a random way, laughs now and then or when a player
   is down, and stops to throw bombs, again and again by chance. */
void stage_8_boss_phase_1(struct object *boss)
{
	if (boss->stage_8_boss.count_down == 0 || --boss->stage_8_boss.count_down == 0)
	{
		stage_8_boss_choose_throw(boss);
		return;
	}
	if (boss->x_speed == 0)
	{
		boss->animation = ANIMATION_RESTART | 16;
		stage_8_boss_choose_way(boss);
		return;
	}
	if (stage_8_boss_speed(boss) <= PIXELS(3) / 4 || !(random_byte() & 0x3F))
	{
		stage_8_boss_choose_way(boss);
		return;
	}
	stage_8_boss_walk_on(boss);
}

/* Walks a new way, to the nearest player or at random, faster with more players. */
void stage_8_boss_choose_way(struct object *boss)
{
	uint8_t angle = boss->stage_8_boss.random >> 8;

	if (!(angle & 1))
		angle &= ~3;
	else
	{
		struct object *target_player = enemy_target_nearest_player(boss);

		boss->stage_8_boss.random = stage_8_boss_random_from(target_player);
		angle = direction_to(boss, target_player);
	}
	set_speeds_from_direction(boss, angle, stage_8_boss_walk_speeds_by_players[game.player_count]);
	stage_8_boss_turn_to_motion(boss);
	boss->x_speed *= 2;
	stage_8_boss_walk_on(boss);
}

/* Goes on walking: laughs when its time is up, or, every 120 frames, when a player is down. */
void stage_8_boss_walk_on(struct object *boss)
{
	if (--boss->stage_8_boss.state_timer == 0)
	{
		queue_sound(SOUND_BOSS_LAUGHS);
		stage_8_boss_stop_and_start_state(boss, STAGE_8_BOSS_LAUGH);
		stage_8_boss_move_and_take_hits(boss);
		return;
	}
	if (++boss->stage_8_boss.laugh_frames > 120)
	{
		boss->stage_8_boss.laugh_frames = 0;
		if (stage_boss_any_player_down())
		{
			queue_sound(SOUND_BOSS_LAUGHS);
			stage_8_boss_stop_and_start_state(boss, STAGE_8_BOSS_LAUGH);
		}
	}
	stage_8_boss_move_and_take_hits(boss);
}

/* Throws its bombs: running when it goes fast, 3 times in 4, else standing, turned to the nearest
   player. */
void stage_8_boss_choose_throw(struct object *boss)
{
	if (random_byte() > 0xC0 || stage_8_boss_speed(boss) <= PIXELS(3) / 4)
	{
		stage_8_boss_stop_and_start_state(boss, STAGE_8_BOSS_THROW);
		stage_8_boss_face_nearest_player(boss);
	}
	else
		stage_8_boss_start_state(boss, STAGE_8_BOSS_THROW_2);
	stage_8_boss_wait_to_throw(boss);
}

/* After a throw is started: 86 frames until the next one, or it throws again at once by chance, four in
   a row at most. */
void stage_8_boss_wait_to_throw(struct object *boss)
{
	boss->stage_8_boss.count_down = 86;
	int8_t roll = random_byte();
	if (roll <= stage_8_boss_stop_throwing_chances_by_players[game.player_count])
	{
		stage_8_boss_check_close_player(boss);
		return;
	}
	if (++boss->stage_8_boss.count > 3)
		boss->stage_8_boss.count = 0;
	else
		boss->stage_8_boss.count_down = 1;
	stage_8_boss_move_and_take_hits(boss);
}

/* Throws its bombs (as many as stage_8_boss_bombs_by_players gives) at the throw frame, and goes back to
   fighting when the animation ends. */
void stage_8_boss_throw(struct object *boss)
{
	uint8_t animation_bits = boss->animation_flags;

	if (!(animation_bits & ANIMATION_MARK))
	{
		if (!(animation_bits & ANIMATION_ENDED))
		{
			stage_8_boss_check_close_player(boss);
			return;
		}
		stage_8_boss_resume(boss);
		return;
	}
	stage_8_boss_throw_bombs(boss, stage_8_boss_bombs_by_players[game.player_count]);
	stage_8_boss_check_close_player(boss);
}

/* Starts its second phase: runs a random way at its run speed for 128 steps. */
void stage_8_boss_phase_2(struct object *boss)
{
	stage_8_boss_start_state(boss, STAGE_8_BOSS_RUN_AROUND);
	boss->y_speed = 0;
	uint8_t chosen_speed = stage_8_boss_run_speeds_by_players[game.player_count];
	if (random_byte() & 0x80)
		chosen_speed = -chosen_speed;
	game.floor_offset_x = boss->x_speed;
	game.floor_offset_y = boss->y_speed;
	uint8_t row = floor_cell_at(boss);
	uint8_t cell_ahead = FLOOR_CELL_AT(game.floor_cell_column, row);
	boss->stage_8_boss.run_speed = chosen_speed;
	if (cell_ahead & 0x80)
		boss->stage_8_boss.run_speed = -boss->stage_8_boss.run_speed;
	boss->x_speed = PIXELS(boss->stage_8_boss.run_speed) + PART_OF_PIXEL(row * 64 + game.floor_cell_column);
	boss->stage_8_boss.steps_left = 128;
	stage_8_boss_run_around(boss);
}

/* Its run: turns back at walls, drops bombs as it goes, and after 128 steps walks at a random player
   dropping bombs. */
void stage_8_boss_run_around(struct object *boss)
{
	if (boss->stage_8_boss.count_down == 0 || --boss->stage_8_boss.count_down == 0)
		stage_8_boss_make_vulnerable(boss);
	if (floor_ahead(boss) & 0x80)
	{
		boss->stage_8_boss.run_speed = -boss->stage_8_boss.run_speed;
		boss->x_speed = PIXELS(boss->stage_8_boss.run_speed);
	}
	if (boss->animation_flags & ANIMATION_MARK)
	{
		if (++boss->stage_8_boss.steps & 6)
			stage_8_boss_throw_bombs(boss, game_rules.boss_balance ? game.player_count : game.player_count * 2);
	}
	stage_8_boss_turn_to_motion(boss);
	if (--boss->stage_8_boss.steps_left != 0)
	{
		if (random_byte() < stage_8_boss_run_skip_attack_chances_by_players[game.player_count])
		{
			stage_8_boss_take_hits(boss);
			return;
		}
		stage_8_boss_check_close_player(boss);
		return;
	}
	struct object *target_player = stage_8_boss_pick_player();
	uint8_t angle = direction_to_beside(boss, target_player, 64 - 64 * (random_byte() & 3));
	set_speeds_from_direction(boss, angle, stage_8_boss_walk_speeds_by_players[game.player_count]);
	stage_8_boss_start_state(boss, STAGE_8_BOSS_WALK_AND_BOMB);
	stage_8_boss_face_motion(boss);
	stage_8_boss_take_hits(boss);
}

/* Walks at its player until its timer runs out, then fights on; it drops a bomb every 4 frames only when
   the count of its run's marked frames is a multiple of 4. */
void stage_8_boss_walk_and_bomb(struct object *boss)
{
	if (!(boss->stage_8_boss.steps & 3) && !(game.frame_count & 3))
		stage_8_boss_throw_bombs(boss, 1);
	if (--boss->stage_8_boss.state_timer != 0)
	{
		stage_8_boss_check_close_player(boss);
		return;
	}
	stage_8_boss_resume(boss);
}

/* Starts its third phase: picks a random player to keep away from. */
void stage_8_boss_phase_3(struct object *boss)
{
	boss->stage_8_boss.marked_player = stage_8_boss_pick_player();
	stage_8_boss_start_state(boss, STAGE_8_BOSS_KEEP_AWAY);
	boss->x_speed = 1;
	boss->stage_8_boss.count++;
	boss->stage_8_boss.steps_left = 1;
	stage_8_boss_set_on_floor(boss);
	stage_8_boss_keep_away(boss);
}

/* Its third phase: backs away from its player, jumps at a player when it stops or every sixth time, and
   dashes at one every 64 frames when its count runs out. */
void stage_8_boss_keep_away(struct object *boss)
{
	if (!(game.frame_count & 0x3F))
	{
		if (--boss->stage_8_boss.steps_left == 0)
		{
			uint8_t angle = direction_to_beside(boss, stage_8_boss_pick_player(), 20);

			set_speeds_from_direction(boss, angle, stage_8_boss_dash_speeds_by_players[game.player_count]);
			stage_8_boss_face_motion(boss);
			stage_8_boss_start_state(boss, STAGE_8_BOSS_DASH);
			boss->stage_8_boss.steps_left = 3;
			stage_8_boss_move_and_take_hits(boss);
			return;
		}
		boss->stage_8_boss.marked_player = stage_8_boss_pick_player();
	}
	if (stage_8_boss_is_still(boss) || boss->stage_8_boss.count > 5)
	{
		stage_8_boss_start_state(boss, STAGE_8_BOSS_JUMP);
		boss->z_speed = PIXELS(9);
		boss->z++;
		uint8_t angle = direction_to(boss, stage_8_boss_pick_player());
		set_speeds_from_direction(boss, angle, stage_8_boss_jump_speeds_by_players[game.player_count]);
		stage_8_boss_set_in_air(boss);
		stage_8_boss_face_motion(boss);
		boss->stage_8_boss.count_down = 0;
		boss->stage_8_boss.count = 0;
		stage_8_boss_move_and_take_hits(boss);
		return;
	}
	uint8_t angle = direction_to(boss, boss->stage_8_boss.marked_player);
	set_speeds_from_direction(boss, angle - TURN / 2, stage_8_boss_retreat_speeds_by_players[game.player_count]);
	stage_8_boss_face_motion(boss);
	stage_8_boss_move_and_take_hits(boss);
}

/* In its jump: drops bombs (every frame with 2 or more players), and fights on when it lands. */
void stage_8_boss_jump(struct object *boss)
{
	if (stage_8_boss_move(boss))
	{
		stage_8_boss_resume(boss);
		return;
	}
	boss->stage_8_boss.count_down++;
	if (game.player_count > stage_8_boss_jump_bomb_player_limits[boss->stage_8_boss.count_down])
	{
		boss->stage_8_boss.count_down = 0;
		stage_8_boss_throw_bombs(boss, 1);
	}
	stage_8_boss_take_hits(boss);
}

/* Its dash: goes on while it is fast and its timer lasts, then fights on. */
void stage_8_boss_dash(struct object *boss)
{
	stage_8_boss_set_in_air(boss);
	if (stage_8_boss_speed(boss) > PIXELS(3) / 4)
	{
		if (--boss->stage_8_boss.state_timer != 0)
		{
			stage_8_boss_check_close_player(boss);
			return;
		}
	}
	stage_8_boss_resume(boss);
}

/* Goes back to fighting with its usual box. */
void stage_8_boss_resume(struct object *boss)
{
	stage_8_boss_stop_and_start_state(boss, STAGE_8_BOSS_FIGHT);
	stage_boss_set_hit_box(boss, stage_8_boss_box);
	stage_8_boss_take_hits(boss);
}

/* A player is close: winds up, then turns to the nearest player and attacks, safe from the end of the
   wind-up except on the attack's hit frames. */
void stage_8_boss_attack_wind_up(struct object *boss)
{
	stage_8_boss_make_vulnerable(boss);
	if (--boss->stage_8_boss.state_timer == 0)
	{
		stage_boss_set_hit_box(boss, stage_8_boss_wind_up_box);
		stage_8_boss_face_nearest_player(boss);
		stage_8_boss_make_invulnerable(boss);
		stage_8_boss_stop_and_start_state(boss, STAGE_8_BOSS_ATTACK);
	}
	stage_8_boss_move_and_take_hits(boss);
}

/* Its close attack, hitting at its frames, then goes on to the attack's second part. */
void stage_8_boss_attack(struct object *boss)
{
	if (stage_8_boss_hit_on_frame(boss))
	{
		stage_8_boss_make_invulnerable(boss);
		stage_8_boss_stop_and_start_state(boss, STAGE_8_BOSS_ATTACK_2);
	}
	stage_8_boss_move_and_take_hits(boss);
}

/* The close attack's second part, hitting at its frames, then fights on. */
void stage_8_boss_attack_2(struct object *boss)
{
	if (!stage_8_boss_hit_on_frame(boss))
	{
		stage_8_boss_move_and_take_hits(boss);
		return;
	}
	stage_8_boss_resume(boss);
}

/* Laughs until its timer runs out, then fights on. */
void stage_8_boss_laugh(struct object *boss)
{
	if (--boss->stage_8_boss.state_timer != 0)
	{
		stage_8_boss_move_and_take_hits(boss);
		return;
	}
	stage_8_boss_resume(boss);
}

/* Unused (nothing puts the boss in its idle state): does nothing. */
void stage_8_boss_idle(void)
{
}

/* With a player within 48 across and 16 in depth, starts its close attack (at once when it lost more
   than 16 health since the last such time, else after 20 frames), then moves and takes hits. */
void stage_8_boss_check_close_player(struct object *boss)
{
	game.reach_x = 48;
	game.reach_y = 16;
	if (stage_8_boss_find_close_player(boss))
	{
		stage_8_boss_stop_and_start_state(boss, STAGE_8_BOSS_ATTACK_WIND_UP);
		uint8_t health_lost = boss->stage_8_boss.health_mark - boss->vitality;
		if (health_lost > 16)
			boss->stage_8_boss.health_mark = boss->vitality;
		else
			boss->stage_8_boss.state_timer = 20;
	}
	stage_8_boss_move_and_take_hits(boss);
}

/* Unused: stops it and starts its attack's wind-up, then moves it and takes its hits. */
void unused_stage_8_boss_start_wind_up(struct object *boss)
{
	stage_8_boss_stop_and_start_state(boss, STAGE_8_BOSS_ATTACK_WIND_UP);
	stage_8_boss_move_and_take_hits(boss);
}

/* Moves it, then takes the players' blows. */
void stage_8_boss_move_and_take_hits(struct object *boss)
{
	stage_8_boss_move(boss);
	stage_8_boss_take_hits(boss);
}

/* Takes a player's blow: flashes, turns to the hitter and reels, or falls if the blow is strong or it is
   in the air; beaten, it laughs and starts its defeat. */
void stage_8_boss_take_hits(struct object *boss)
{
	if (!stage_8_boss_take_hit(boss, stage_8_boss_beaten_healths_by_players))
		return;
	if (boss->vitality == 0)
	{
		queue_sound(SOUND_BOSS_LAUGHS);
		stage_8_boss_stop_and_start_state(boss, STAGE_8_BOSS_TIMED_STATE_4);
		return;
	}
	if (boss->stage_8_boss.phases_left == STAGE_8_BOSS_PHASE_3)
		request_palette_effect(65);
	else
		request_palette_effect(64);
	if (!((boss->hit_by->attributes ^ boss->attributes) & 0x40))
		boss->attributes ^= OBJECT_FACES_LEFT;
	int8_t hit = boss->hit;
	if (hit >= HIT_SEND_FLYING)
	{
		stage_8_boss_stop_and_start_state(boss, STAGE_8_BOSS_FALL_DOWN);
		return;
	}
	if (boss->z_speed > PIXELS(4))
		boss->z_speed = PIXELS(4);
	if (boss->z != 0)
	{
		stage_8_boss_stop_and_start_state(boss, STAGE_8_BOSS_FALL_DOWN);
		return;
	}
	stage_8_boss_stop_and_start_state(boss, STAGE_8_BOSS_REEL);
}

/* Reeling or getting up: when the animation ends fights on; in its second phase it can not be hurt for a
   while. */
void stage_8_boss_reel(struct object *boss)
{
	stage_8_boss_move(boss);
	if (!(boss->animation_flags & ANIMATION_ENDED))
		return;
	boss->flags = OBJECT_SHOWN | OBJECT_HITTABLE;
	if (boss->stage_8_boss.phases_left != 1)
	{
		stage_8_boss_resume(boss);
		return;
	}
	boss->stage_8_boss.count = 0;
	boss->stage_8_boss.count_down = stage_8_boss_invulnerable_times_by_players[game.player_count];
	if (!stage_8_boss_make_invulnerable(boss))
		stage_8_boss_resume(boss);
}

/* Knocked down: when the animation ends, gets up. */
void stage_8_boss_fall_down(struct object *boss)
{
	stage_8_boss_move(boss);
	if (!(boss->animation_flags & ANIMATION_ENDED))
		return;
	stage_8_boss_stop_and_start_state(boss, STAGE_8_BOSS_REEL_2);
}

/* Its defeat: holds the scroll; at the animation's frame a blast with a sound hits around it, and at the
   animation's end comes the next state. */
void stage_8_boss_defeat_blast(struct object *boss)
{
	game.camera_x_held = 1;
	game.camera_y_held = true;
	boss->damage = 0;
	boss->attack = HIT_NONE;
	boss->flags = OBJECT_SHOWN;
	uint8_t animation_bits = boss->animation_flags;
	if (animation_bits & ANIMATION_ENDED)
	{
		stage_8_boss_next_state(boss);
		return;
	}
	if (game_rules.hidden_items)
		spawn_child_object(boss, random_byte() & 0x80 ? stage_8_boss_defeat_blast_child_object_2 : stage_8_boss_defeat_blast_child_object);
	if (!(animation_bits & ANIMATION_MARK))
		return;
	queue_sound(SOUND_EXPLOSION);
	boss->damage = 0;
	boss->attack = HIT_STUN_2;
	boss->flags = OBJECT_SHOWN | OBJECT_HITTABLE;
}

/* Lies beaten, holding the scroll, until its timer runs out, then fades the sound out and goes on. */
void stage_8_boss_defeat_wait(struct object *boss)
{
	game.camera_x_held = 1;
	game.camera_y_held = true;
	stage_8_boss_move(boss);
	if (--boss->stage_8_boss.state_timer != 0)
		return;
	queue_sound(SOUND_FADE_OUT);
	stage_8_boss_next_state(boss);
}

/* Blinks out; then frees the scroll, marks the boss beaten and moves the stage step on, and the story
   before the robot follows. */
void stage_8_boss_vanish(struct object *boss, uint8_t countdown_value)
{
	if (stage_8_boss_blink_out(boss))
	{
		game.camera_x_held = 0;
		game.camera_y_held = false;
		game.boss_beaten = true;
		game.step_phase++;
		game.step_subphase = 1;
		game.step_countdown = countdown_value;
	}
}

/* Throws the bomb at a random player, spread and sped by the bombs' random number, high enough for the
   distance; a bomb dropped while the boss walks just bounces about. */
void stage_8_boss_bomb_throw(struct object *bomb)
{
	bomb->flags = OBJECT_SHOWN;
	bomb->kind = KIND_SMITHERS;
	bomb->animation = ANIMATION_RESTART | 9;
	stage_8_boss_set_in_air(bomb);
	bomb->shadow_player = 2;
	int8_t bomb_spread = ((game.stage_8_boss_bomb_random >> 8) & 7) - 3;
	struct object *target_player = stage_8_boss_pick_player();
	uint8_t angle;
	if (!(target_player->state & 0x80))
		angle = direction_to(bomb, target_player);
	else
		angle = random_byte();
	set_speeds_from_direction(bomb, angle + bomb_spread, (((game.stage_8_boss_bomb_random >> 8) & 0x78) >> 2) + WALK_HALF_PIXELS(13) / 8);
	bomb->x_speed *= 2;
	if (bomb->stage_8_boss_bomb.thrower->stage_8_boss.phase == 0xE)
	{
		bomb->stage_8_boss_bomb.phase = STAGE_8_BOSS_BOMB_BOUNCE;
		bomb->stage_8_boss_bomb.state_timer = 160;
		return;
	}
	int16_t x_difference = bomb->x - target_player->x;
	int16_t bomb_distance = x_difference < 0 ? -x_difference : x_difference;
	int16_t y_difference = bomb->y - target_player->y;
	uint16_t y_distance = y_difference < 0 ? -y_difference : y_difference;
	bomb->z_speed = y_distance + bomb_distance * 2;
	bomb->z_speed += bomb->z_speed;
	if (bomb->z_speed < 0x2C0)
	{
		if (bomb->z < 0 || bomb->z > 64)
			queue_sound(SOUND_FALL);
	}
	else
		queue_sound(SOUND_FALL);
	bomb->stage_8_boss_bomb.phase++;
	game.stage_8_boss_bomb_random = stage_8_boss_next_random(game.stage_8_boss_bomb_random);
}

/* A dropped bomb bouncing until its timer runs out, then it blows up. */
void stage_8_boss_bomb_bounce(struct object *bomb)
{
	if (--bomb->stage_8_boss_bomb.state_timer == 0)
	{
		stage_8_boss_bomb_explode(bomb);
		return;
	}
	stage_8_boss_bomb_fly(bomb);
}

/* A flying bomb: falls, stopped by walls; on the floor it blows up (at once when a player is down or the
   boss beaten), or bounces on when the boss is bombing on the run, and by chance in its second phase. */
void stage_8_boss_bomb_fly(struct object *bomb)
{
	if (bomb->z >= 0)
	{
		bomb->z_speed -= PIXELS(3) / 32;
		if (floor_ahead(bomb) == 0xFF)
		{
			bomb->x_speed = 0;
			bomb->y_speed = 0;
		}
		return;
	}
	if (stage_boss_any_player_down())
	{
		stage_8_boss_bomb_explode(bomb);
		return;
	}
	struct object *thrower = bomb->stage_8_boss_bomb.thrower;
	if (thrower->vitality == 0)
	{
		stage_8_boss_bomb_explode(bomb);
		return;
	}
	if (thrower->stage_8_boss.phase != 0xE)
	{
		if (thrower->stage_8_boss.phases_left != 1)
		{
			stage_8_boss_bomb_explode(bomb);
			return;
		}
		game.stage_8_boss_bomb_random = stage_8_boss_next_random(game.stage_8_boss_bomb_random);
		if (game.stage_8_boss_bomb_random >= 0)
		{
			stage_8_boss_bomb_explode(bomb);
			return;
		}
	}
	bomb->x_speed = (bomb->x_speed * 3) >> 2;
	bomb->y_speed = (bomb->y_speed * 3) >> 2;
	bomb->z_speed = -(bomb->z_speed >> 1);
	bomb->z = 0;
}

/* Blows the bomb up: stopped on the floor, with a sound and its blast animation, hitting inside the
   blast's box. */
void stage_8_boss_bomb_explode(struct object *bomb)
{
	bomb->x_speed = 0;
	bomb->y_speed = 0;
	bomb->z_speed = 0;
	bomb->z = 0;
	bomb->flags = OBJECT_SHOWN | OBJECT_HITTABLE;
	queue_sound(SOUND_EXPLOSION);
	stage_8_boss_set_on_floor(bomb);
	stage_8_boss_bomb_set_state(bomb, STAGE_8_BOSS_BOMB_BLAST, 0, ANIMATION_RESTART | 10);
	bomb->damage = 4;
	bomb->attack = HIT_STUN_2;
	stage_boss_set_hit_box(bomb, stage_8_boss_bomb_blast_box);
}

/* The blast: harms only until its hit frame, gone when the animation ends. */
void stage_8_boss_bomb_blast(struct object *bomb)
{
	uint8_t animation_bits = bomb->animation_flags;

	if (animation_bits & ANIMATION_MARK)
		bomb->flags = OBJECT_SHOWN;
	if (animation_bits & ANIMATION_ENDED)
		bomb->flags = OBJECT_FREE;
}

/* Puts in bomb_count bombs, the last one in the other list when the first is full; with the boss on the
   floor inside the play area, also puts in an object under it. */
void stage_8_boss_throw_bombs(struct object *boss, uint8_t bomb_count)
{
	uint8_t bombs_left = bomb_count;

	do
	{
		if (spawn_list_2_child(boss, stage_8_boss_throw_child_1) == NULL)
		{
			spawn_child_object(boss, stage_8_boss_throw_child_2);
			return;
		}
		bombs_left--;
	} while (bombs_left != 0);
	if (boss->z == 0)
	{
		int16_t x_place = boss->x;

		if (x_place > 48 && x_place < 416 && boss->y > 144)
			spawn_child_object(boss, stage_8_boss_throw_child_3);
	}
}

/* The random number that comes after seed: five times it plus a fixed amount. */
uint16_t stage_8_boss_next_random(uint16_t seed)
{
	return seed * 5 + 0x3711;
}

/* Turns it to the way it moves, starting its animation again (as stage_8_boss_face_motion). */
void stage_8_boss_turn_to_motion(struct object *boss)
{
	if (boss->x_speed < 0)
	{
		uint8_t old_attributes = boss->attributes;

		if (!(old_attributes & OBJECT_FACES_LEFT))
		{
			boss->attributes = old_attributes ^ OBJECT_FACES_LEFT;
			boss->animation |= ANIMATION_RESTART;
		}
		return;
	}
	uint8_t old_attributes = boss->attributes;
	if (!(old_attributes & OBJECT_FACES_LEFT))
		return;
	boss->attributes = old_attributes ^ OBJECT_FACES_LEFT;
	boss->animation |= ANIMATION_RESTART;
}

/* Its speed: its x and y speeds' sizes added. */
int16_t stage_8_boss_speed(struct object *boss)
{
	int16_t x_speed = boss->x_speed;
	uint16_t x_speed_size = x_speed < 0 ? -x_speed : x_speed;
	int16_t speed = boss->y_speed;

	return (speed < 0 ? -speed : speed) + x_speed_size;
}
