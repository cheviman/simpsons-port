/**
 *    Name:        video/text.c
 *    Description: the text printers: the game's texts, any other text, hex digits
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    01-01-2027
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (Konami, 1991), decompiled into C by tools/decompile.py with the names of
 *    symbols.txt.
 */
#include "game.h"

/* Prints a digit of the text layer, a blank for a 0. */
static void print_digit_or_blank(uint8_t column, uint8_t row, uint8_t digit)
{
	if (digit == 0)
		digit = BLANK_TILE;
	draw_cell(LAYER_TEXT, column, row, digit, 0);
}

/* Prints a number up to 99 as two tiles of the text layer, with a blank for a
   leading zero. */
void print_two_digits(uint8_t column, uint8_t row, uint8_t number)
{
	print_digit_or_blank(column, row, number / 10);
	draw_cell(LAYER_TEXT, column + 1, row, number % 10, 0);
}

/* Prints a number up to 9999 as four tiles of the text layer, with blanks for the leading zeros (a 0 in
   the hundreds is blank even after a thousands digit). */
void print_four_digits(uint8_t column, uint8_t row, uint16_t number)
{
	print_digit_or_blank(column, row, number / 1000);
	print_digit_or_blank(column + 1, row, number / 100 % 10);
	uint8_t digit = number / 10 % 10;
	if (number < 10)
		digit = BLANK_TILE;
	draw_cell(LAYER_TEXT, column + 2, row, digit, 0);
	draw_cell(LAYER_TEXT, column + 3, row, number % 10, 0);
}

/* Prints text in characters of 2 by 2 tiles, in colour plus 2: the text gives its cell, '/' starts a new cell and
   a hash ends it. */
void print_big_text(const uint8_t *text, uint8_t colour)
{
	colour += 2;
	for (;;)
	{
		uint8_t column = cell_column(data_word(text));
		uint8_t row = cell_row(data_word(text));

		text += 2;
		for (;;)
		{
			uint8_t character = *text;

			text++;
			if (character == '#')
				return;
			if (character == '/')
				break;
			character = (character - 0x30) * 4;
			draw_cell(LAYER_TEXT, column, row, character, colour);
			draw_cell(LAYER_TEXT, column + 1, row, character + 1, colour);
			draw_cell(LAYER_TEXT, column, row + 1, character + 2, colour);
			draw_cell(LAYER_TEXT, column + 1, row + 1, character + 3, colour);
			column += 2;
		}
	}
}

/* Blanks a text that print_big_text printed, 2 x 2 tiles a character. */
void erase_big_text(const uint8_t *text)
{
	for (;;)
	{
		uint8_t column = cell_column(data_word(text));
		uint8_t row = cell_row(data_word(text));

		text += 2;
		for (;;)
		{
			uint8_t character = *text;

			text++;
			if (character == '#')
				return;
			if (character == '/')
				break;
			erase_cells(LAYER_TEXT, column, row, 2, 2);
			column += 2;
		}
	}
}

/* Prints one of the game's texts (INSERT COIN, the copyright, the RAM ROM CHECK's...) in the given
   colour, or erases it when the text number's high flag is set. */
void print_game_text(uint8_t colour, uint8_t text_number)
{
	const uint8_t *text = game_texts[text_number & 0x3F];

	if (text_number & 0x80)
	{
		erase_text(text);
		return;
	}
	print_text(text, colour);
}

/* Prints text in the given colour: a cell, then characters, one tile each; '/' starts a new cell and a hash
   ends it. */
void print_text(const uint8_t *text, uint8_t colour)
{
	for (;;)
	{
		uint8_t column = cell_column(data_word(text));
		uint8_t row = cell_row(data_word(text));

		text += 2;
		for (;;)
		{
			uint8_t character = *text;

			text++;
			if (character == '#')
				return;
			if (character == '/')
				break;
			draw_cell(LAYER_TEXT, column, row, character - '0', colour);
			column++;
		}
	}
	unreachable();
}

/* Blanks the tiles of a text where print_text put it. */
void erase_text(const uint8_t *text)
{
	for (;;)
	{
		uint8_t column = cell_column(data_word(text));
		uint8_t row = cell_row(data_word(text));

		text += 2;
		for (;;)
		{
			uint8_t character = *text;

			text++;
			if (character == '#')
				return;
			if (character == '/')
				break;
			erase_cell(LAYER_TEXT, column, row);
			column++;
		}
	}
	unreachable();
}

/* Prints the byte given as two hex digits at the column and row given, in the colour given. */
void print_hex_byte(uint8_t column, uint8_t row, uint8_t printed_byte, uint8_t colour)
{
	draw_cell(LAYER_TEXT, column, row, hex_digit_tiles[printed_byte >> 4], colour);
	draw_cell(LAYER_TEXT, column + 1, row, hex_digit_tiles[printed_byte & 0xF], colour);
}
