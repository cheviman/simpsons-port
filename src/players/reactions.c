/**
 *    Name:        players/reactions.c
 *    Description: what touches a player each frame: pickups, weapons, blows by their strength, another player's team-up
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    01-01-2027
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (Konami, 1991), decompiled into C by tools/decompile.py with the names of
 *    symbols.txt.
 */
#include "game.h"

/* Another player's offer of a team move: if it is for this one and neither is in a team, teams the two up
   with the move of their characters, its sound and its sign. */
static void player_take_team_offer(struct object *player, int8_t hit)
{
	int16_t member_x = 0;
	const struct team_move *move_record = NULL;
	struct object *other = NULL, *partner = NULL, *team_member = NULL;
	struct object *saved_team_member = NULL;
	int16_t second_x = 0;

	if (hit > -0x7D)
	{
		player_check_motion(player);
		return;
	}
	other = player->hit_by;
	if (other->player.blink_frames != 0 || player->player.teamed < 0 || other->player.teamed < 0)
	{
		player_check_motion(player);
		return;
	}
	player->player.heavy_object_presses = 0;
	if (other->hit != 0x80 + player->kind)
	{
		player_check_motion(player);
		return;
	}
	player->box_width = team_move_box_widths[player->player.team_move_number];
	other->box_width = player->box_width;
	player_stop(player);
	other->x_speed = 0;
	other->y_speed = 0;
	other->z_speed = 0;
	player->damage = 0;
	player->attack = HIT_NONE;
	other->damage = 0;
	other->attack = HIT_NONE;
	player->player.partner = other;
	other->player.partner = player;
	move_record = &team_moves[((player->kind * 4 + other->kind) & 0x1F) - 1];
	player->player.team_move_number = move_record->move;
	other->player.team_move_number = player->player.team_move_number;
	player->player.teamed = -1;
	other->player.teamed = -1;
	player->player.hold_presses = 255;
	other->player.hold_presses = 255;
	queue_sound(move_record->sound);
	team_member = &game.objects[move_record->first_object];
	team_member->player.team_lead = move_record->lead;
	team_member->animation = player->player.team_move_number - 0x20;
	team_member->player.player_state = PLAYER_TEAM_READY;
	saved_team_member = team_member;
	team_member = &game.objects[move_record->second_object];
	team_member->player.team_lead = move_record->lead - 1;
	team_member->flags = OBJECT_HIDDEN;
	team_member->player.player_state = PLAYER_KEEP_LIFE_2;
	player_show_balloon(player, 3);
	second_x = team_member->x;
	member_x = saved_team_member->x;
	saved_team_member->attributes = (saved_team_member->attributes & ~OBJECT_FACES_LEFT) | (second_x < member_x ? move_record->facing_second_left : move_record->facing_second_right);
	partner = player->player.partner;
	player_team_follow(partner, player);
	player_check_motion(player);
}

/* Every state's end: counts the blinking down after joining, takes what touched the player by its
   strength (a pickup, a weapon, a blow, or another player's offer of a team move, which teams the two up
   by their characters), and moves it. */
void player_take_touches(struct object *player)
{
	if (player->player.blink_frames != 0)
	{
		if (--player->player.blink_frames == 0)
		{
			player->flags = OBJECT_SHOWN | OBJECT_HITTABLE;
			game.running_player_values->entry_status = 2;
			player_start_effect(KIND_SPEECH_BALLOONS_2, ANIMATION_RESTART, player, 13);
			player_check_motion(player);
			return;
		}
		player_blink(player);
		player_check_motion(player);
		return;
	}
	if (!(player->flags & OBJECT_WAS_HIT))
	{
		player_check_motion(player);
		return;
	}
	int8_t hit = player->hit;
	if (hit == HIT_NONE)
	{
		player_check_motion(player);
		return;
	}
	if (hit < -0x10)
	{
		player_take_team_offer(player, hit);
		return;
	}
	if (hit >= 0x10)
	{
		player_check_motion(player);
		return;
	}
	switch (hit)
	{
	case HIT_NONE:
	case 0xB:
	case 0xC:
	case 0xF:
	case -0x10:
	case -0xF:
	case -0xE:
	case -0xD:
	case -3:
	case -2:
	case -1:
		player_check_motion(player);
		return;
	case HIT_BLOW:
		player_take_blow(player);
		return;
	case HIT_HEAVY_BLOW:
		player_take_heavy_blow(player);
		return;
	case HIT_GRAB:
		player_get_grabbed(player);
		return;
	case HIT_STUN:
		player_take_stun_blow(player);
		return;
	case HIT_STUN_2:
		player_take_stun_blow_2(player);
		return;
	case HIT_KNOCK_AWAY:
		player_take_knockaway_blow(player);
		return;
	case HIT_SQUASH:
		player_squash(player);
		return;
	case HIT_FLING:
		player_take_fling_blow(player);
		return;
	case HIT_KNOCK_DOWN:
		player_take_knockdown_blow(player);
		return;
	case HIT_KNOCK_UP:
		player_knock_up(player);
		return;
	case HIT_POSE:
		player_take_pose_blow(player);
		return;
	case HIT_BOUNCE_AWAY:
		player_bounce_away(player);
		return;
	case TOUCH_ITEM:
	case TOUCH_ITEM_2:
		player_pick_up_item(player);
		return;
	case TOUCH_WEAPON:
	case TOUCH_WEAPON_2:
	case TOUCH_WEAPON_3:
		player_pick_up_weapon(player);
		return;
	case TOUCH_FOOD:
	case TOUCH_FOOD_2:
	case TOUCH_FOOD_3:
	case TOUCH_FOOD_4:
		if (game_rules.vital_bonus && !player_presses_attack(player))
			player_check_motion(player);
		else
			player_eat_food(player);
		return;
	}
}

/* A blow on the floor that makes the player hold the pose its hitter left for it for 32 frames. */
void player_take_pose_blow(struct object *player)
{
	if (player->floor_z < player->z)
	{
		player_check_motion(player);
		return;
	}
	uint8_t pose_animation = player->player.pose_animation;
	if (pose_animation == 0)
	{
		player_check_motion(player);
		return;
	}
	player->animation = pose_animation;
	if (pose_animation == (ANIMATION_RESTART | 23))
		player_play_voice(player, VOICE_STUNNED);
	player->player.player_state = PLAYER_HOLD_POSE;
	player->player.state_timer = 32;
	player->x_speed = 0;
	player->y_speed = 0;
	player_hurt_end(player);
}

/* The player bends down to pick something up, unless teamed with another one; the thing is taken and can
   not be hit any more. */
static void player_bend_to_pick_up(struct object *player, struct object *picked_up)
{
	player->player.status &= ~1;
	if (player->player.teamed >= 0)
	{
		player->flags = OBJECT_SHOWN;
		player->player.player_state = PLAYER_PICKS_UP;
		player->animation = ANIMATION_RESTART | 62;
	}
	picked_up->state = 2;
	picked_up->carried = true;
	picked_up->flags &= ~OBJECT_HITTABLE;
	player_stop(player);
}

/* What the player holds stays still in the hands: its speeds are cleared. */
static void player_stop_held(struct object *player)
{
	struct object *held = player->player.held;

	if (holds_object(player))
	{
		held->x_speed = 0;
		held->y_speed = 0;
		held->z_speed = 0;
	}
}

/* Attack pressed on an item to carry: the player picks it up. */
void player_pick_up_item(struct object *player)
{
	if ((player->player.controls_pressed & BUTTON_ATTACK) && holds_nothing(player) && player->player.teamed >= 0)
	{
		struct object *picked_up = player->hit_by;

		if (picked_up->state != 2)
		{
			player_bend_to_pick_up(player, picked_up);
			player_stop_held(player);
		}
	}
	player_check_motion(player);
}

/* Attack pressed on a broom, hammer or slingshot: takes it as its weapon, with 20 uses. */
void player_pick_up_weapon(struct object *player)
{
	if ((player->player.controls_pressed & BUTTON_ATTACK) && holds_nothing(player) && player->player.teamed >= 0)
	{
		struct object *picked_up = player->hit_by;

		if (picked_up->state != 2)
		{
			player[1].second_sprite.weapon_uses = 20;
			player->player.weapon = player->hit - 0xF0;
			player_bend_to_pick_up(player, picked_up);
			player_stop_held(player);
		}
	}
	player_check_motion(player);
}

/* Food: life goes up by pickup_vitality, at most to 40, for the partner with less life when teamed, with
   voice and balloon, and it is picked up. */
void player_eat_food(struct object *player)
{
	struct object *picked_up = player->hit_by;

	if (picked_up->state == 2)
	{
		player_check_motion(player);
		return;
	}
	struct object *saved_player = player;
	uint8_t food_kind = player->hit;
	if (player->player.teamed < 0)
	{
		struct object *partner = player->player.partner;

		partner->x_speed = 0;
		partner->y_speed = 0;
		partner->z_speed = 0;
		uint8_t vitality = player->vitality;
		if (partner->vitality <= vitality && (partner->vitality < vitality || (random_byte() & 0x80)))
			player = partner;
	}
	player_play_voice(player, VOICE_EATS);
	player_show_balloon(player, 1);
	player->vitality += pickup_vitality[food_kind - 249];
	uint8_t most = game_rules.vital_bonus ? 120 : 40;
	if (player->vitality > most)
		player->vitality = most;
	player_bend_to_pick_up(player, picked_up);
	player_stop_held(saved_player);
	player_check_motion(saved_player);
}

/* A blow that flings the player toward the front of the screen. */
void player_take_fling_blow(struct object *player)
{
	player_set_in_air(player);
	player_hurt(PLAYER_FLUNG_AT_SCREEN, 64, player, ANIMATION_RESTART | 91);
}

/* A normal blow: reels from front or behind, falls at the third in a row, is squashed by a third stomp;
   knocked up in the air, knocked away with no life. */
void player_take_blow(struct object *player)
{
	int16_t player_z = player->z;

	if (player->floor_z < player_z)
	{
		player_knock_up(player);
		return;
	}
	player->z_speed = 0;
	if (player->vitality == 0)
	{
		player_take_knockaway_blow(player);
		return;
	}
	struct object *object = player->hit_by;
	player->player.blows_taken++;
	int16_t z_above = player_z + 16;
	if (z_above < object->z && object->z_speed < 0)
	{
		player->z = player->floor_z;
		if (player->player.blows_taken < 3)
		{
			player_hurt_stop(PLAYER_LYING_DOWN, player, ANIMATION_RESTART | 85);
			return;
		}
		player->player.blows_taken = 0;
		player_squash(player);
		return;
	}
	if ((object->attributes ^ player->attributes) & 0x40)
	{
		if (player->player.blows_taken < 3)
		{
			player_hurt_stop(PLAYER_WAIT_FOR_ANIMATION_4, player, ANIMATION_RESTART | 81);
			return;
		}
		player->player.blows_taken = 0;
		player_hurt_stop(PLAYER_KNOCKED_DOWN, player, ANIMATION_RESTART | 84);
		return;
	}
	if (player->player.blows_taken >= 3)
	{
		player_take_knockdown_blow(player);
		return;
	}
	if (player->x & 2)
	{
		player_hurt_stop(PLAYER_WAIT_FOR_ANIMATION_4, player, ANIMATION_RESTART | 82);
		return;
	}
	player_hurt_stop(PLAYER_LYING_DOWN, player, ANIMATION_RESTART | 85);
}

/* A squashing blow, or a third stomp from above: the player is squashed flat, with its voice. */
void player_squash(struct object *player)
{
	player_play_voice(player, VOICE_FLUNG);
	player->z_speed = -PIXELS(6);
	player_hurt_stop(PLAYER_SQUASHED, player, ANIMATION_RESTART | 80);
}

/* Knocked up into the air the way its hitter faces, turned to it; with no life left it is bounced away
   instead. */
void player_knock_up(struct object *player)
{
	if (player->vitality == 0)
	{
		player_bounce_away(player);
		return;
	}
	player->y_speed = 0;
	player_set_in_air(player);
	uint8_t attributes = player->hit_by->attributes;
	player->z_speed = PIXELS(13) / 2;
	int16_t x_speed = PIXELS(7) / 4;
	player->attributes = OBJECT_FACES_LEFT;
	if (attributes & OBJECT_FACES_LEFT)
	{
		x_speed = -PIXELS(7) / 4;
		player->attributes = 0;
	}
	player->x_speed = x_speed;
	player_hurt(PLAYER_KNOCKED_UP, 0, player, ANIMATION_RESTART | 87);
}

/* A knockdown blow: knocked flying a short way (8 frames), or far with no life left. */
void player_take_knockdown_blow(struct object *player)
{
	if (player->vitality != 0)
	{
		player->player.blows_taken = 0;
		player_knock_flying(8, player);
		return;
	}
	player_take_knockaway_blow(player);
}

/* A knockaway blow: knocked flying for 32 frames. */
void player_take_knockaway_blow(struct object *player)
{
	player_knock_flying(32, player);
}

/* Knocks the player flying at 4 pixels a frame the way its hitter faces, facing that way too, for the
   time given. */
void player_knock_flying(int8_t time, struct object *player)
{
	player->player.status |= 0x80;
	int16_t x_speed = PIXELS(4);
	uint8_t attributes = 0;
	if (player->hit_by->attributes & OBJECT_FACES_LEFT)
	{
		x_speed = -PIXELS(4);
		attributes = OBJECT_FACES_LEFT;
	}
	player->x_speed = x_speed;
	player->attributes = attributes;
	player->z_fraction = 0;
	player->z_speed = 0;
	player_hurt_stop_y(PLAYER_KNOCKED_FLYING, time, player, ANIMATION_RESTART | 83);
}

/* A heavy blow: in the air the player is knocked up; on the floor knocked flying or bounced away, by
   chance. */
void player_take_heavy_blow(struct object *player)
{
	if (player->floor_z < player->z)
	{
		player_knock_up(player);
		return;
	}
	player->z_speed = 0;
	if (player->x & 2)
	{
		player_take_knockaway_blow(player);
		return;
	}
	player_bounce_away(player);
}

/* Bounced away up and back the way its hitter faces, to turn round after. */
void player_bounce_away(struct object *player)
{
	player_set_in_air(player);
	int16_t speed;
	if (player->hit_by->attributes & OBJECT_FACES_LEFT)
	{
		player->attributes = OBJECT_FACES_LEFT;
		player->x_speed = -PIXELS(4) + PART_OF_PIXEL(player->x_speed);
		speed = PIXELS(4);
	}
	else
	{
		player->attributes = 0;
		speed = PIXELS(4);
		player->x_speed = PIXELS(4);
	}
	player->z_speed = speed;
	player->y_speed = 0;
	player->player.status |= 0x80;
	player_hurt(PLAYER_KNOCKED_UP_2, 0, player, ANIMATION_RESTART | 82);
}

/* Grabbed by an enemy: held, losing 4 of its life at once (only after 60 frames when it has just 4),
   with a blinking balloon the first 5 times in its record. */
void player_get_grabbed(struct object *player)
{
	player->player.holder->grabber.squeeze_step = 1;
	struct player_values *player_vars = game.running_player_values;
	if (player_vars->grab_hints < 5)
	{
		player_vars->grab_hints++;
		player_start_effect(0x49, 0xD0 + 8 * (player_vars - game.player_variables), player, 5);
	}
	if (player->vitality != 4)
	{
		player_set_hurt_stopped(PLAYER_HELD, 1, player, ANIMATION_RESTART | 63);
		return;
	}
	player_set_hurt_stopped(PLAYER_HELD, 60, player, ANIMATION_RESTART | 63);
}

/* A stunning blow: a sound, its voice, and stunned for 60 frames. */
void player_take_stun_blow(struct object *player)
{
	queue_sound(SOUND_PLAYER_STUNNED);
	player_play_voice(player, VOICE_STUNNED);
	player_set_hurt_state(PLAYER_STUNNED_2, player, ANIMATION_RESTART | 89);
}

/* The other stunning blow: a sound, a speech balloon, its voice, and stunned for 60 frames. */
void player_take_stun_blow_2(struct object *player)
{
	queue_sound(SOUND_PLAYER_STUNNED);
	player_show_balloon(player, 0);
	player_play_voice(player, VOICE_STUNNED_HARD);
	player_set_hurt_state(PLAYER_STUNNED, player, ANIMATION_RESTART | 88);
}

/* Keeps only the player's visible and in-air flags, then sets the reaction with it stopped. */
void player_set_hurt_state(uint8_t state, struct object *player, uint8_t animation)
{
	player->flags &= OBJECT_SHOWN | OBJECT_IN_AIR;
	player_set_hurt_stopped(state, 60, player, animation);
}

/* Sets the reaction's state, timer and animation, stops the player, then flashes its palette and drops
   what it holds. */
void player_set_hurt_stopped(uint8_t state, int8_t time, struct object *player, uint8_t animation)
{
	player->player.player_state = state;
	player->player.state_timer = time;
	player->animation = animation;
	player_stop(player);
	player_hurt_flash(player);
}

/* Stops the player's x and y speeds and sets the reaction. */
void player_hurt_stop(uint8_t state, struct object *player, uint8_t animation)
{
	player->x_speed = 0;
	player_hurt_stop_y(state, 0, player, animation);
}

/* Stops the player's y speed and sets the reaction. */
void player_hurt_stop_y(uint8_t state, int8_t time, struct object *player, uint8_t animation)
{
	player->y_speed = 0;
	player_hurt(state, time, player, animation);
}

/* Sets the reaction's state, timer and animation, with its hurt voice and a spark, the palette flash,
   and drops what it holds. */
void player_hurt(uint8_t state, int8_t time, struct object *player, uint8_t animation)
{
	player->flags &= OBJECT_SHOWN | OBJECT_IN_AIR;
	player->player.player_state = state;
	player->player.state_timer = time;
	player->animation = animation;
	player_hurt_voice(player);
	player_hurt_flash(player);
}

/* Flashes the player's palette, then finishes the hurt: drops what it holds. */
void player_hurt_flash(struct object *player)
{
	player_flash_palette(player);
	player_hurt_end(player);
}

/* Its hit off, drops what it holds and undoes a team-up it is in. */
void player_hurt_end(struct object *player)
{
	player->damage = 0;
	player->attack = HIT_NONE;
	player->player.state_frames = 1;
	player->player.heavy_object_presses = 0;
	struct object *held = player->player.held;
	if (holds_nothing(player))
	{
		player_break_team(player);
		return;
	}
	player_drop_held(held, player);
}

/* The player holds nothing any more; what it held drops, unless it is a heavy object. */
void player_let_go(struct object *held, struct object *player)
{
	player->player.held = NULL;
	if (held->attack != 0xFE)
	{
		held->x_speed = 0;
		held->y_speed = 0;
		held->state = 6;
	}
}

/* Drops the object it carries, unless it is a heavy one, and puts its box back to its body's; with
   nothing in hand it breaks the team. */
void player_drop_held(struct object *held, struct object *player)
{
	if (!holds_object(player))
	{
		player_break_team(player);
		return;
	}
	player_let_go(held, player);
	player_reset_box(player);
	player_check_motion(player);
}

/* A teamed player hit: the team-up is undone, the partner takes the same reaction (or stands, when this
   one was grabbed) and loses as much life. */
void player_break_team(struct object *player)
{
	int8_t teamed = player->player.teamed;

	player->player.teamed = 0;
	if (teamed >= 0)
	{
		player_check_motion(player);
		return;
	}
	struct object *partner = player->player.partner;
	player_team_release(partner, player);
	if (player->player.player_state != PLAYER_HELD)
	{
		partner->player.player_state = player->player.player_state;
		partner->player.state_timer = player->player.state_timer;
		partner->animation = player->animation;
	}
	else
	{
		partner->animation = ANIMATION_RESTART;
		partner->player.player_state = PLAYER_STAND;
		partner->player.state_timer = player->player.state_timer;
	}
	partner->flags = player->flags;
	player_team_follow(partner, player);
	player_check_screen_edges(partner);
	uint8_t last_life = player->player.last_life;
	uint8_t life_now = player->vitality;
	uint8_t life_lost = life_now - last_life;
	if (life_now != last_life)
	{
		uint8_t vitality = partner->vitality;

		partner->vitality = life_lost + vitality;
		if (life_lost + vitality <= 0xFF)
			partner->vitality = 0;
	}
	player_check_motion(player);
}

/* Whether the player, or the one it is teamed with, has just pressed attack. */
bool player_presses_attack(const struct object *player)
{
	uint8_t pressed = player->player.controls_pressed;

	if (player->player.teamed < 0)
		pressed |= player->player.partner->player.controls_pressed;
	return (pressed & BUTTON_ATTACK) != 0;
}
