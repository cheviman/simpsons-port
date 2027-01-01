/**
 *    Name:        attract/high_scores.c
 *    Description: the scores shown a hundred times what they are
 *    Version:     0.1.0
 *    Created:     31-12-2026
 *    Modified:    31-12-2026
 *    Author:      Sebastian Toyos
 *
 *    The Japan version's (simpsons2pj), written from its decompiled C: tools/core/decompiler/variants.py adds it to the
 *    program's file of this name.
 */

/* The two zeros after a score's digits, where the scores are shown a hundred times what they are. */
struct sprite_entry *print_sprite_hundreds(struct sprite_entry *sprite)
{
	for (uint8_t zero = 0; zero < 2; zero++)
	{
		sprite = print_sprite_letter(sprite, '0', 0);
		game.sprite_text_x += 16;
	}
	return sprite;
}
