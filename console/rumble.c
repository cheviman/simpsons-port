/**
 *    Name:        rumble.c
 *    Description: the vibration of the players' game controllers: what each one is to feel at a frame of the game
 *    Version:     0.1.0
 *    Created:     01-01-2027
 *    Modified:    01-01-2027
 *    Author:      Sebastian Toyos
 *
 *    license:BSD-3-Clause
 *    The players' issue 52. The cabinet has none, so it is read from what the game does and changes nothing of it: a
 *    player's vitality that goes down (he is hurt, more as it reaches 0), his blow that lands (player_show_hit_spark,
 *    which every one of them goes through) and the screen's shake, every player's (bombs, what falls). The port's
 *    window makes the motors run (ports/sdl2/main.c, rumble_frame), for this device's players alone.
 */
#include "console_internal.h"

#include "game.h"

/* The two motors of a game controller, the slow and heavy one and the fast and light one (of 65535), and how long */
static const console_rumble rumbles[] = {
	[RUMBLE_BLOW]  = { 0x0000, 0x5000, 60 },
	[RUMBLE_SHAKE] = { 0x6000, 0x2000, 80 },    /* (asked for again while the screen shakes) */
	[RUMBLE_HURT]  = { 0x9000, 0x6000, 180 },
	[RUMBLE_DOWN]  = { 0xFFFF, 0x9000, 450 },
};

static uint8_t vitality_last[CONSOLE_PLAYERS];
static bool blow_landed[CONSOLE_PLAYERS];

/* A player's blow that lands shows its spark: the slot's, told for console_rumble_frame */
void player_show_hit_spark(const uint8_t *spark_height, struct object *player)
{
	for (int slot = 0; slot < CONSOLE_PLAYERS; slot++)
		if (player == &game.objects[slot * 2])
			blow_landed[slot] = true;
	original_player_show_hit_spark(spark_height, player);
}

/* What slot 'slot' feels at this frame: the strongest of them */
static int slot_rumble(int slot, bool plays)
{
	const uint8_t vitality = game.objects[slot * 2].vitality, before = vitality_last[slot];
	int rumble = RUMBLE_NONE;

	if (plays && blow_landed[slot])
		rumble = RUMBLE_BLOW;
	if (plays && game.screen_shake_on != 0u)
		rumble = RUMBLE_SHAKE;
	if (plays && vitality < before)
		rumble = vitality == 0u ? RUMBLE_DOWN : RUMBLE_HURT;
	blow_landed[slot] = false;
	vitality_last[slot] = plays ? vitality : 0u;    /* (one that comes in starts from nothing: no blow) */
	return rumble;
}

void console_rumble_frame(const console_rumble *felt[CONSOLE_PLAYERS])
{
	const int lan_slot = console_lan_playing() ? console_lan_first_slot() : -1;
	int of_slot[CONSOLE_PLAYERS];

	for (int slot = 0; slot < CONSOLE_PLAYERS; slot++)
		/* (an object in use, its flags not 0: a scene's end clears them all, which is no blow) */
		of_slot[slot] = slot_rumble(slot, console.page == PAGE_GAME && console_slot_plays(slot)
			&& game.objects[slot * 2].flags != 0u);
	for (int player = 0; player < CONSOLE_PLAYERS; player++)
	{
		/* (MULTIPLAYER: this device's player is its first game controller's, whatever his place in the room) */
		const int place = lan_slot < 0 ? player : (player == 0 ? lan_slot : -1);
		const int slot = place >= 0 && place < CONSOLE_PLAYERS ? console_slot_of[place] : -1;
		const int rumble = slot >= 0 ? of_slot[slot] : RUMBLE_NONE;

		felt[player] = console_settings.vibration && rumble != RUMBLE_NONE ? &rumbles[rumble] : NULL;
	}
}
