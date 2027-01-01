/**
 *    Name:        bonus/results.c
 *    Description: what the bonuses show of who sits down while they run
 *    Version:     0.1.0
 *    Created:     31-12-2026
 *    Modified:    31-12-2026
 *    Author:      Sebastian Toyos
 *
 *    The 2 players versions' (simpsons2p, simpsons2pj), written from their decompiled C.
 */

/* The bonuses: shows that the seat which now has a character that was out has joined, in the seat's place. */
void bonus_show_joined_seat(uint8_t character)
{
	uint8_t seat = game.seats.of_characters[character];

	if (seat == NO_SEAT)
		return;
	struct object *portrait = &game.objects[14 + 2 * game.seats.bonus_characters[seat + 1]];
	portrait->bonus_results.look = 1;
	portrait->kind = KIND_SCREEN_PIECES;
	portrait->animation = ANIMATION_RESTART | 66;
	portrait->flags = OBJECT_SHOWN;
	portrait->x = (seat + 1) * 72 + game.bonus_draw_x;
	portrait->y = game.bonus_draw_y;
	portrait->z = 0;
}
