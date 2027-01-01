/**
 *    Name:        scenes/scene_objects.c
 *    Description: the scripted scenes' placements and the blanked places of absent players
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    01-01-2027
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (Konami, 1991), decompiled into C by tools/decompile.py with the names of
 *    symbols.txt.
 */
#include "game.h"

/* A scripted scene: puts the given record of scene_placements and hands back its object. */
struct object *scene_put_placement(struct object *default_object, uint8_t record_number)
{
	const struct placement *placement_record = &scene_placements[record_number];
	struct object *object = placement_record->object == CALLERS_OBJECT ? default_object : &game.objects[placement_record->object];

	object->flags = OBJECT_SHOWN;
	return take_placement(object, placement_record, 128);
}

/* A scripted scene: covers a player's place with blank tiles (the given record of absent_player_blanks). */
void blank_absent_player(uint8_t player, uint8_t blank_number)
{
	const uint8_t *blank = absent_player_blanks[blank_number];
	uint8_t blank_width = *blank;
	uint8_t blank_rows_left = blank[1];
	uint8_t colour = blank[3];
	uint8_t tile = blank[2];
	uint16_t cell = data_word(blank + player * 2 + 4);
	uint8_t column = cell_column(cell);
	uint8_t row = cell_row(cell);

	do
	{
		uint8_t blank_columns_left = blank_width;

		do
		{
			draw_cell(LAYER_B, column, row, tile, colour);
			column++;
			blank_columns_left--;
		} while (blank_columns_left != 0);
		column -= blank_width;
		row++;
		blank_rows_left--;
	} while (blank_rows_left != 0);
}
