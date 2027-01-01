/**
 *    Name:        objects/marge_cloud.c
 *    Description: stage 6's clouds with Marge's face
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    01-01-2027
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (Konami, 1991), decompiled into C by tools/decompile.py with the names of
 *    symbols.txt.
 */
#include "game.h"

/* Runs Marge's cloud one phase at a time, removing it once it is off the left of the screen. */
void marge_cloud(struct object *object)
{
	int16_t object_x = object->x;

	if (object_x < PAST_LEFT(0))
	{
		object->flags = OBJECT_FREE;
		return;
	}
	switch (object->marge_cloud.phase)
	{
	case MARGE_CLOUD_START:
		marge_cloud_start(object);
		return;
	case MARGE_CLOUD_WAIT_FOR_PLAYER:
		marge_cloud_wait_for_player(object);
		return;
	case MARGE_CLOUD_WANDER:
	case MARGE_CLOUD_WANDER_2:
		marge_cloud_wander(object);
		return;
	case MARGE_CLOUD_APPEAR:
		marge_cloud_appear(object);
		return;
	case MARGE_CLOUD_WAIT:
	case MARGE_CLOUD_WAIT_2:
		marge_cloud_wait(object);
		return;
	case MARGE_CLOUD_LOOK:
		marge_cloud_look(object);
		return;
	case MARGE_CLOUD_WINDUP:
		marge_cloud_windup(object);
		return;
	case MARGE_CLOUD_ATTACK:
		marge_cloud_attack(object);
		return;
	case MARGE_CLOUD_IDLE:
		marge_cloud_idle(object);
		return;
	case MARGE_CLOUD_ACT:
		marge_cloud_act(object);
		return;
	case MARGE_CLOUD_LEAVE:
		marge_cloud_leave(object);
		return;
	case MARGE_CLOUD_FLINCH:
		marge_cloud_flinch(object);
		return;
	case MARGE_CLOUD_VANISH:
		marge_cloud_vanish(object);
		return;
	}
}

/* Takes the state given, with that state's wait and animation. */
void marge_cloud_set_state(struct object *object, uint8_t new_phase)
{
	const struct state_start *state_start = marge_cloud_state_starts;

	object->marge_cloud.phase = new_phase;
	object->marge_cloud.wait = state_start[new_phase].wait;
	object->animation = state_start[new_phase].animation;
}

/* Sets it up: kind, health, where it wanders to */
void marge_cloud_start(struct object *object)
{
	object->kind = KIND_MARGE_CLOUD;
	object->enemy_class = -1;
	object->entrance_pending = 0xFF;
	object->vitality = 8;
	object->marge_cloud.wander_x = game.camera_x + 96 + object->x;
	object->marge_cloud.phase = MARGE_CLOUD_WAIT_FOR_PLAYER;
}

/* Waits hidden for a player to come near, then shows itself */
void marge_cloud_wait_for_player(struct object *object)
{
	game.reach_x = 48;
	game.reach_y = 16;
	if (stage_boss_find_near_player(object))
	{
		object->flags = OBJECT_SHOWN;
		marge_cloud_set_state(object, MARGE_CLOUD_WANDER);
	}
}

/* Moves about, then with a sound starts its appearance */
void marge_cloud_wander(struct object *object)
{
	int16_t stage_x = game.camera_x + object->x;

	if (object->marge_cloud.wander_x < stage_x)
		object->x_speed = 0;
	if (floor_ahead(object) == 0xFF)
	{
		object->x_speed = 0;
		object->y_speed = 0;
	}
	if (--object->marge_cloud.wait != 0)
		return;
	object->flags = OBJECT_SHOWN;
	queue_sound(SOUND_MARGE_CLOUD_WANDERS);
	object->marge_cloud.actions = 0;
	object->x_speed = 0;
	object->y_speed = 0;
	marge_cloud_set_state(object, MARGE_CLOUD_APPEAR);
}

/* At its animation's end takes its hit box */
void marge_cloud_appear(struct object *object)
{
	if (!(object->animation_flags & ANIMATION_ENDED))
		return;
	object->flags |= OBJECT_HITTABLE;
	marge_cloud_set_state(object, MARGE_CLOUD_WAIT);
	stage_boss_set_hit_box(object, marge_cloud_box);
}

/* Waits for its turn (by its x and the frame count), then acts with a sound */
void marge_cloud_idle(struct object *object)
{
	uint8_t frame_phase = (game.frame_count << 3) & 0x78;

	if (((object->x - 64) & 0x78) == frame_phase)
	{
		object->attributes &= ~OBJECT_FACES_LEFT;
		marge_cloud_set_state(object, MARGE_CLOUD_ACT);
		queue_sound(SOUND_MARGE_CLOUD_IDLE);
		object->marge_cloud.actions++;
	}
	marge_cloud_check_hit(object);
}

/* Its action's animation, then it looks for a player */
void marge_cloud_act(struct object *object)
{
	if (object->animation_flags & ANIMATION_ENDED)
	{
		marge_cloud_start_look(object);
		return;
	}
	marge_cloud_check_hit(object);
}

/* Waits, then looks for a player */
void marge_cloud_wait(struct object *object)
{
	if (--object->marge_cloud.wait != 0)
	{
		marge_cloud_check_hit(object);
		return;
	}
	marge_cloud_start_look(object);
}

/* Takes the looking state */
void marge_cloud_start_look(struct object *object)
{
	marge_cloud_set_state(object, MARGE_CLOUD_LOOK);
	object->flags |= OBJECT_HITTABLE;
	marge_cloud_check_leave(object);
}

/* Looks for a player in reach to attack, else idles */
void marge_cloud_look(struct object *object)
{
	game.reach_x = 64;
	game.reach_y = 16;
	if (stage_boss_find_near_player(object))
	{
		marge_cloud_set_state(object, MARGE_CLOUD_WINDUP);
		if (!(random_byte() & 3))
			object->marge_cloud.wait = 1;
		marge_cloud_check_leave(object);
		return;
	}
	if (--object->marge_cloud.wait != 0)
	{
		marge_cloud_check_leave(object);
		return;
	}
	marge_cloud_start_idle(object);
}

/* Takes the idle state */
void marge_cloud_start_idle(struct object *object)
{
	marge_cloud_set_state(object, MARGE_CLOUD_IDLE);
	marge_cloud_check_hit(object);
}

/* Winds up its attack at the nearest player */
void marge_cloud_windup(struct object *object)
{
	if (--object->marge_cloud.wait == 0)
	{
		queue_sound(SOUND_DROP);
		stage_boss_shield(object);
		marge_cloud_set_state(object, MARGE_CLOUD_ATTACK);
		stage_boss_set_hit_box(object, marge_cloud_attack_box);
		stage_boss_face_nearest_player(object);
		object->marge_cloud.actions++;
	}
	marge_cloud_check_hit(object);
}

/* Its attack's damage on the attack frames */
void marge_cloud_attack(struct object *object)
{
	if (!stage_boss_attack_frame(object, 4, HIT_BLOW))
	{
		marge_cloud_check_hit(object);
		return;
	}
	object->damage = 0;
	object->attack = HIT_NONE;
	marge_cloud_set_state(object, MARGE_CLOUD_WAIT_2);
	stage_boss_set_hit_box(object, marge_cloud_box);
}

/* Idles when a player is down; leaves after more than 3 actions. */
void marge_cloud_check_leave(struct object *object)
{
	if (stage_boss_any_player_down())
	{
		marge_cloud_start_idle(object);
		return;
	}
	if (object->marge_cloud.actions > 3)
	{
		queue_sound(SOUND_THROW);
		marge_cloud_set_state(object, MARGE_CLOUD_LEAVE);
		stage_boss_shield(object);
	}
	marge_cloud_check_hit(object);
}

/* Its hits: a flinch, or beaten */
void marge_cloud_check_hit(struct object *object)
{
	if (!stage_boss_check_hit(object, marge_cloud_beaten_vitality))
		return;
	if (object->vitality != 0)
	{
		marge_cloud_set_state(object, MARGE_CLOUD_FLINCH);
		return;
	}
	queue_sound(SOUND_MARGE_CLOUD_HIT);
	marge_cloud_set_state(object, MARGE_CLOUD_VANISH);
}

/* Flinches, then looks for a player */
void marge_cloud_flinch(struct object *object)
{
	if (object->animation_flags & ANIMATION_ENDED)
		marge_cloud_start_look(object);
}

/* Beaten: gone at its animation's end, its score awarded */
void marge_cloud_vanish(struct object *object)
{
	if (!(object->animation_flags & ANIMATION_ENDED))
		return;
	object->flags = OBJECT_FREE;
	stage_boss_award_score(object, POINTS_3);
}

/* Leaves toward a random player, unhurtable */
void marge_cloud_leave(struct object *object)
{
	if (!(object->animation_flags & ANIMATION_ENDED))
		return;
	set_speeds_from_direction(object, direction_to(object, stage_boss_pick_random_player()), WALK_HALF_PIXELS(6));
	object->flags = OBJECT_HIDDEN;
	marge_cloud_set_state(object, MARGE_CLOUD_WANDER_2);
}
