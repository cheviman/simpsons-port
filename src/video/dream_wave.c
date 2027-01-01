/**
 *    Name:        video/dream_wave.c
 *    Description: the dream's wave over layer A's line scroll (stage 5's end, stage 6's start and end)
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    01-01-2027
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (Konami, 1991), decompiled into C by tools/decompile.py with the names of
 *    symbols.txt.
 */
#include "game.h"

/* The dream's wave: sets every line's x scroll back to straight. */
void dream_wave_straighten(void)
{
	for (uint16_t line = 0; line < 256; line++)
		set_line_scroll(line, game_rules.later_fixes ? 0x1A6 : 0x196);
}

/* The dream's wave: straight lines, line scroll on, the wave's size 0. */
void dream_wave_start(void)
{
	dream_wave_straighten();
	game.bonus_title_frames = 0;
	game.dream_wave_size = 0;
	game.dream_wave_phase = 0;
	scroll_layer_a_by_lines(true);
	game.dream_wave_step++;
}

/* Draws the dream's wave growing by 8 a frame up to 192, then moves to its next step. */
void dream_wave_grow(void)
{
	dream_wave_draw_lines(game.dream_wave_size);
	game.dream_wave_size += 8;
	if (game.dream_wave_size >= 192)
		game.dream_wave_step++;
}

/* The dream's wave: draws it at its size. */
void dream_wave_keep(void)
{
	dream_wave_draw_lines(game.dream_wave_size);
}

/* The dream's wave going away, by its step: full, held, shrinking, done. */
void dream_wave_fade_out(void)
{
	switch (game.dream_wave_step)
	{
	case DREAM_WAVE_START_FULL:
		dream_wave_start_full();
		return;
	case DREAM_WAVE_HOLD:
		dream_wave_hold();
		return;
	case DREAM_WAVE_SHRINK:
		dream_wave_shrink();
		return;
	case DREAM_WAVE_DONE:
		dream_wave_done();
		return;
	}
}

/* The dream's wave: starts it at full size, line scroll on. */
void dream_wave_start_full(void)
{
	game.dream_wave_phase = 0;
	game.dream_wave_size = 192;
	scroll_layer_a_by_lines(true);
	game.dream_wave_hold_frames = 64;
	game.dream_wave_step++;
}

/* The dream's wave: draws it at full size for 64 frames. */
void dream_wave_hold(void)
{
	dream_wave_draw_lines(game.dream_wave_size);
	if (--game.dream_wave_hold_frames == 0)
		game.dream_wave_step++;
}

/* The dream's wave: draws it 2 smaller each frame; at nothing, line scroll off. */
void dream_wave_shrink(void)
{
	dream_wave_draw_lines(game.dream_wave_size);
	game.dream_wave_size -= 2;
	if (game.dream_wave_size == 0)
	{
		scroll_layer_a_by_lines(false);
		game.dream_wave_step++;
	}
	dream_wave_done();
}

/* The dream's wave: gone (nothing more to do). */
void dream_wave_done(void)
{
}

/* The dream's wave: sets each line's x scroll to straight plus the sine of its line and the phase, of
   the given size; the wave moves 2 a frame. */
void dream_wave_draw_lines(uint8_t size)
{
	game.dream_wave_line_size = size;
	game.dream_wave_line = 0;
	uint16_t line = 0;
	do
	{
		uint16_t line_wave_offset = wave_sine((game.dream_wave_line + game.dream_wave_phase) * 2, game.dream_wave_line_size);

		set_line_scroll(line, line_wave_offset + (game_rules.later_fixes ? 0x1A6 : 0x196));
		line++;
	} while (--game.dream_wave_line != 0);
	game.dream_wave_phase -= 2;
}

/* The sine of an angle (256 to a turn) scaled so that it peaks at half the size given (wave_cosines). */
uint16_t wave_sine(uint8_t angle, uint8_t size)
{
	uint8_t wave_sine_quarter = angle & 0x3F;
	const uint8_t *cosines = wave_cosines;
	int16_t wave_sine_value;

	if (!(angle & 0x40))
		wave_sine_value = (cosines[63 - wave_sine_quarter] * size) >> 8;
	else
		wave_sine_value = (cosines[wave_sine_quarter] * size) >> 8;
	if (angle & 0x80)
		wave_sine_value = -wave_sine_value;
	return wave_sine_value;
}
