# license:BSD-3-Clause
# copyright-holders:Sebastian Toyos
"""
Name:        fixes.py
Description: where the arcade's game stops for good, the game goes on
Version:     0.1.0
Created:     01-01-2027
Modified:    01-01-2027
Author:      Sebastian Toyos

A player that comes in falling looks for some floor to the left and then to the right, all in one row of the floor's map. In Dreamland, while the
camera goes up, a row comes with none: the arcade's program goes round it for ever, and so did this C (the play of
tests/controls/simpsons2p/drop_in_no_floor.txt: both stop at frame 10267). Now it looks in the next row, nearer, where there is.
"""
EDITS = {
    "player_start_drop_in": [
        ("/* Has the player come in falling from above, over the first place with a floor. */",
         "/* Has the player come in falling from above, over the first place with a floor: to the left of where it comes in, then to the right as\n"
         "   far as the floor's map goes round, and then the same in the next row, nearer. (The arcade never came out of a row with none.) */"),
        ("""	player->x = drop_offset + 208;
	game.player_drop_x = player->x;
	player->y = 192;
	player->z = 208;
	for (uint8_t entry_tries_left = 8; entry_tries_left != 0; entry_tries_left--)
	{
		if (floor_ahead(player) != 0xFF)
		{
			player_drop_in_here(player);
			return;
		}
		player->x -= 16;
	}
	player->x = game.player_drop_x;
	uint8_t cell;
	do
	{
		player->x += 16;
		cell = floor_ahead(player);
	} while (cell == 0xFF);
	player_drop_in_here(player);
""", """	game.player_drop_x = drop_offset + 208;
	player->z = 208;
	for (uint8_t row = 0; row < LAYER_ROWS; row++)
	{
		player->x = game.player_drop_x;
		player->y = 192 - 8 * row;
		for (uint8_t entry_tries_left = 8; entry_tries_left != 0; entry_tries_left--)
		{
			if (floor_ahead(player) != 0xFF)
			{
				player_drop_in_here(player);
				return;
			}
			player->x -= 16;
		}
		player->x = game.player_drop_x;
		for (uint8_t entry_tries_left = LAYER_COLUMNS / 2; entry_tries_left != 0; entry_tries_left--)
		{
			player->x += 16;
			if (floor_ahead(player) != 0xFF)
			{
				player_drop_in_here(player);
				return;
			}
		}
	}
	player_drop_in_here(player);
""")],
}
