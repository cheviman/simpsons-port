/**
 *    Name:        bonus/balloon.c
 *    Description: the first bonus with two seats: who blows each balloon, and the places of the characters in the bonuses
 *    Version:     0.1.0
 *    Created:     31-12-2026
 *    Modified:    31-12-2026
 *    Author:      Sebastian Toyos
 *
 *    The 2 players versions' (simpsons2p, simpsons2pj), written from their decompiled C.
 */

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
