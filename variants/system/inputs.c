/**
 *    Name:        system/inputs.c
 *    Description: the controls of the two seats, which are those of the characters they have
 *    Version:     0.1.0
 *    Created:     31-12-2026
 *    Modified:    31-12-2026
 *    Author:      Sebastian Toyos
 *
 *    The 2 players versions' (simpsons2p, simpsons2pj), written from their decompiled C.
 */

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
	if (!game.separate_coin_slots)
	{
		game.credits++;
		return;
	}
	for (uint8_t slot = 0; slot < SEATS; slot++)
	{
		game.coin_slots[slot].credit_given = true;
		game.coin_slots[slot].own_credits = (game.coin_slots[slot].own_credits & 0xFF00) | (uint8_t)(game.coin_slots[slot].own_credits + 1);
	}
}
