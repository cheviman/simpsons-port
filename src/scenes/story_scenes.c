/**
 *    Name:        scenes/story_scenes.c
 *    Description: the stages' story scenes and events, the story actors' types
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    01-01-2027
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (Konami, 1991), decompiled into C by tools/decompile.py with the names of
 *    symbols.txt.
 */
#include "game.h"

/* Runs stage 1's closing story on the story's main actor. */
void story_stage_1_end(void)
{
	game.stage_kept_object = &game.objects[32];
	game.objects[32].story_actor.script_number = 16;
	story_actor_run(&game.objects[32]);
}

/* Stage 2's events while it plays: runs the story actor on its script and keeps three of its child
   actors from sinking below the ground. */
void stage_2_events(void)
{
	struct object *actor = &game.objects[32];

	game.objects[32].story_actor.script_number = 20;
	story_actor_run(actor);
	struct object *child = actor->story_actor.children[2];
	child->shadow_player = 1;
	if (child->z < 0)
	{
		child->z = 0;
		uint8_t animation_flags = child->animation_flags | ANIMATION_DRAW_NOW;
		child->animation_flags = animation_flags;
		child = actor->story_actor.children[0];
		child->z = 0;
		child->animation_flags = animation_flags;
		child = actor->story_actor.children[1];
		child->z = 0;
		child->animation_flags = animation_flags;
	}
}

/* A story actor that takes its parent's kind and starts 64 higher than its own place */
void story_follower(struct object *object)
{
	if (object->flags == OBJECT_HIDDEN)
	{
		object->kind = object->parent->kind;
		object->z += 64;
	}
	story_actor_run(object);
}

/* Runs stage 2's closing story on the story's main actor. */
void story_stage_2_end(void)
{
	game.objects[32].story_actor.script_number = 44;
	story_actor_run(&game.objects[32]);
}

/* Stage 3's forest events: runs the story actor on its script. */
void stage_3_forest_events(void)
{
	game.objects[32].parameter = 28;
	story_actor_run(&game.objects[32]);
}

/* Runs the stage's event object as a story actor on its script. */
void stage_event_actor(struct object *object)
{
	game.stage_kept_object = object;
	object->parameter = 32;
	story_actor_run(object);
}

/* Notes down an object for the stories and runs it as a story actor. */
void story_noted_actor(struct object *actor)
{
	game.stage_kept_object_2 = actor;
	story_actor_run(actor);
}

/* Stage 4's events: runs the story actor on its script. */
void stage_4_events(void)
{
	game.objects[32].parameter = 48;
	story_actor_run(&game.objects[32]);
}

/* Runs stage 4's closing story on the story's main actor. */
void story_stage_4_end(void)
{
	game.stage_kept_object_2 = &game.objects[32];
	game.objects[32].story_actor.script_number = 12;
	(&game.objects[32])->story_actor.children[1] = game.stage_kept_object;
	story_actor_run(&game.objects[32]);
}

/* Does nothing: an object the stories keep noted to refer to. */
void story_marker(void)
{
}

/* Stage 5's events: runs the story actor, with Marge's partner object noted for the stories. */
void stage_5_events(void)
{
	game.stage_kept_object = &game.objects[1];
	story_actor_run(&game.objects[32]);
}

/* Stage 1's events: runs the story actor on its script. */
void stage_1_events(void)
{
	game.objects[32].parameter = 56;
	story_actor_run(&game.objects[32]);
}

/* Unused: would run the stage's events object as a story actor on a story script, noting it for the
   stories. */
void unused_events_actor_36(void)
{
	game.stage_kept_object_2 = &game.objects[32];
	game.objects[32].parameter = 36;
	story_actor_run(&game.objects[32]);
}

/* Runs stage 5's closing story on the story's main actor. */
void story_stage_5_end(void)
{
	game.stage_kept_object_2 = &game.objects[32];
	game.objects[32].story_actor.script_number = 36;
	story_actor_run(&game.objects[32]);
}

/* Stage 7's events: runs the story actor on stage 4's script. */
void stage_7_events(void)
{
	game.objects[32].parameter = 48;
	story_actor_run(&game.objects[32]);
}

/* Runs stage 7's closing story on the story's main actor. */
void story_stage_7_end(void)
{
	game.stage_kept_object = &game.objects[32];
	game.objects[32].story_actor.script_number = 52;
	story_actor_run(&game.objects[32]);
}

/* Stage 6's events: runs the story actor on its script. */
void stage_6_events(void)
{
	game.objects[32].parameter = 76;
	story_actor_run(&game.objects[32]);
}

/* Unused: runs the stage's events object (list 3's) as a story actor on story script 80. */
void unused_events_actor_80(void)
{
	game.objects[32].parameter = 80;
	story_actor_run(&game.objects[32]);
}

/* Stage 3's cemetery events: runs the story actor on its script. */
void stage_3_cemetery_events(void)
{
	game.objects[32].parameter = 84;
	story_actor_run(&game.objects[32]);
}

/* Runs stage 3's closing story on the story's main actor. */
void story_stage_3_end(void)
{
	game.objects[32].story_actor.script_number = 88;
	story_actor_run(&game.objects[32]);
}

/* Stage 8's events: runs the story actor on its script, first opening or closing the noted door when the
   script has asked for it. */
void stage_8_events(void)
{
	game.objects[32].story_actor.script_number = 92;
	uint8_t noted_wait = game.stage_8_door_order;
	if (noted_wait)
	{
		game.stage_kept_object->boss_door.open = noted_wait - 1;
		game.stage_8_door_order = 0;
	}
	story_actor_run(&game.objects[32]);
}

/* Runs the story after Mr. Burns' robot, with the players' second sprites lined up by the noted object. */
void story_stage_8_end(void)
{
	struct object *actor = &game.objects[32];

	game.objects[32].story_actor.acceleration_x = 0;
	int16_t noted_x = game.stage_kept_object->x;
	if (noted_x < 175)
	{
		actor->story_actor.acceleration_x = -PIXELS(2);
		actor->story_actor.acceleration_y = -PIXELS(1);
	}
	else if (noted_x > 177)
	{
		actor->story_actor.acceleration_x = PIXELS(2);
		actor->story_actor.acceleration_y = -PIXELS(1);
	}
	struct object *player = story_first_player();
	do
	{
		uint8_t flags = player->flags;

		if (flags != OBJECT_FREE)
		{
			player->flags = flags | OBJECT_HITTABLE;
			int8_t kind_offset = player->kind * 32;
			struct object *noted_actor = game.stage_kept_object;
			player[1].x = kind_offset + noted_actor->x;
			player[1].y = noted_actor->y + 16;
		}
		player = story_next_player(player);
	} while (game.story_players_left != 0);
	actor->story_actor.script_number = 96;
	story_actor_run(actor);
}

/* Runs the story before Mr. Burns' robot, each player's second sprite put at its character's place on
   the screen */
void story_burns_robot_entrance(void)
{
	struct object *actor = &game.objects[32];

	game.objects[32].story_actor.script_number = 100;
	game.objects[32].story_actor.acceleration_x = 0;
	int16_t camera_place = game.camera_x;
	if (camera_place < 828)
		actor->story_actor.acceleration_x = PIXELS(2);
	else if (camera_place > 830)
		actor->story_actor.acceleration_x = -PIXELS(2);
	struct object *player = story_first_player();
	do
	{
		uint8_t flags = player->flags;

		if (flags != OBJECT_FREE)
		{
			player->flags = flags | OBJECT_HITTABLE;
			int8_t kind_offset = player->kind * 32;
			player[1].x = kind_offset + 1005 - game.camera_x;
			player[1].y = 176 + game.camera_y;
		}
		player = story_next_player(player);
	} while (game.story_players_left != 0);
	actor->story_actor.acceleration_y = PIXELS(1);
	story_actor_run(actor);
}

/* Copies the scene's 8 bytes of story settings and clears the stories' flags. */
void scene_load_story_settings(void)
{
	const uint8_t *settings = &story_scene_settings[game.scene * 8];
	game.back_scroll_line_y = data_word(settings);
	game.front_scroll_line_y = data_word(settings + 2);
	game.front_others_line_y = data_word(settings + 4);
	game.back_others_line_y = data_word(settings + 6);
	game.players_stop_request = 0;
	game.players_all_idle = 0;
	game.player_balloons_off = false;
}
