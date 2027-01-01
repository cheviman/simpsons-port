/**
 *    Name:        system/inputs.c
 *    Description: the coin slots, the credits and the players' controls, read at each frame
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    01-01-2027
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (Konami, 1991), decompiled into C by tools/decompile.py with the names of
 *    symbols.txt.
 */
#include "game.h"

/* Returns whether a coin went through the slot of coin_bit (released after being held); if so queues the
   coin's sound and counts it in coins_inserted. */
bool coin_inserted(uint8_t coin_bit)
{
	if (!(~(game.coin_inputs | game.coin_inputs_last) & game.coin_inputs_before & coin_bit))
		return false;
	queue_sound_always(SOUND_COIN);
	game.coins_inserted++;
	return true;
}

/* Counts a coin in the slot and, once enough are in, gives its credits, shared or the slot's own when
   slots are separate (where a slot's first credit may take more coins). */
void add_coin(struct coin_slot *slot)
{
	slot->coins++;
	if (!game_settings.separate_coin_slots)
	{
		slot->counter_pulses++;
		uint8_t coins = slot->coins;
		if (slot->coins_per_credit <= coins)
		{
			slot->coins = coins - slot->coins_per_credit;
			game.credits += slot->credits_per_coins;
		}
		return;
	}
	if (game_rules.choose_character)
		slot->counter_pulses++;
	else
		game.coin_slots[0].counter_pulses++;
	uint8_t coins_needed = game.coin_slots[0].coins_per_credit;
	if (!slot->credit_given)
		coins_needed += game_settings.first_credit_extra_coins;
	if (coins_needed <= slot->coins)
	{
		slot->coins -= coins_needed;
		slot->own_credits += game.coin_slots[0].credits_per_coins;
		slot->credit_given = true;
	}
}

/* Reads a player's controls (player 0 to 3) into their controls block, unless the attract runs. */
void read_controls(uint8_t player)
{
	if (game.in_attract)
		return;
	update_controls(&game.player_controls[player], player_switches(player));
}

/* Updates a player's controls from their switches: this frame's, last frame's, the ones newly pressed
   and the ones held. */
void update_controls(struct player_input *controls, uint8_t switches)
{
	controls->last = controls->now;
	controls->now = ~switches;
	controls->held = controls->last & controls->now;
	controls->pressed = ~controls->last & controls->now;
}

/* Updates a seat's controls from its switches, and those of the character it has. */
void update_seat_controls(uint8_t seat, uint8_t switches)
{
	struct seat_input *controls = &game.seats.inputs[seat];

	controls->last = controls->now;
	controls->now = ~switches;
	controls->pressed = ~controls->last & controls->now;
	if (game.seats.characters[seat] != NO_CHARACTER)
		update_controls(&game.player_controls[game.seats.characters[seat]], switches);
}

/* Reads a seat's controls, unless the attract runs. */
void read_seat_controls(uint8_t seat)
{
	if (!game.in_attract)
		update_seat_controls(seat, player_switches(seat));
}

/* A press of the service switch gives a credit, or one to each slot. */
void take_service_credit(void)
{
	if (!coin_inserted(0x10))
		return;
	if (!game_settings.separate_coin_slots)
	{
		game.credits++;
		return;
	}
	for (uint8_t slot = 0; slot < SEATS; slot++)
	{
		game.coin_slots[slot].credit_given = true;
		game.coin_slots[slot].own_credits++;
	}
}
