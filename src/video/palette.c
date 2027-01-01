/**
 *    Name:        video/palette.c
 *    Description: the palette requests and the palette jobs that run them a frame at a time
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    01-01-2027
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (Konami, 1991), decompiled into C by tools/decompile.py with the names of
 *    symbols.txt.
 */
#include "game.h"

/* Unused: does nothing. */
void unused_palette_no_op(void)
{
}

/* Takes a free palette job for a load of palette sets: which of the set's loads and the set */
void request_palette_sets(uint8_t loads, uint8_t set)
{
	game.palette_request_kind = PALETTE_REQUEST_SETS;
	struct palette_job *palette_job = find_free_palette_job();
	if (game.palette_jobs_left != 0)
	{
		start_palette_job(palette_job, PALETTE_JOB_LOAD_SETS);
		palette_job->sets.loads = loads;
		palette_job->sets.set = set;
	}
}

/* Starts in a palette job the effect that was asked for: its colours a step, its delay and its first step. */
static void start_palette_effect(struct palette_job *palette_job)
{
	start_palette_job(palette_job, PALETTE_JOB_EFFECT);
	palette_job->effect.direction = 0;
	palette_job->effect.repeats = 0;
	const struct palette_effect *effect = palette_effects[game.palette_request_word];
	palette_job->effect.extra_colours = effect->extra_colours;
	palette_job->effect.frames_waited = effect->delay;
	palette_job->effect.delay = palette_job->effect.frames_waited;
	palette_job->effect.step = effect->steps;
}

/* Starts a palette effect again in the caller's job when that job runs one, else in a new job */
void request_palette_effect_in_slot(struct palette_job *palette_job, uint16_t request)
{
	game.palette_request_word = request;
	uint8_t job_kind = palette_job->kind;
	if (job_kind != 2)
	{
		game.palette_request_word = (job_kind << 8) | (request & 0xFF);
		palette_job = find_free_palette_job();
		if (game.palette_jobs_left != 0)
			start_palette_effect(palette_job);
		return;
	}
	start_palette_effect(palette_job);
}

/* Takes a free palette job for a palette effect, setting its colours a step, its delay and its first
   step. */
struct palette_job *request_palette_effect(uint16_t request)
{
	game.palette_request_kind = PALETTE_REQUEST_EFFECT;
	game.palette_request_word = request;
	struct palette_job *palette_job = find_free_palette_job();
	if (game.palette_jobs_left != 0)
		start_palette_effect(palette_job);
	return palette_job;
}

/* Takes a free palette job to set the background colour */
void request_background_colour(uint16_t request)
{
	game.palette_request_kind = PALETTE_REQUEST_BACKGROUND_COLOUR;
	struct palette_job *palette_job = find_free_palette_job();
	if (game.palette_jobs_left != 0)
	{
		start_palette_job(palette_job, PALETTE_JOB_BACKGROUND_COLOUR);
		palette_job->background.colour = request;
	}
}

/* Takes a free palette job to darken or brighten the palette ranges that the request's bits name. */
struct palette_job *request_palette_fade(uint8_t kind, uint8_t ranges, uint8_t frames)
{
	game.palette_request_kind = kind;
	struct palette_job *palette_job = find_free_palette_job();
	if (game.palette_jobs_left == 0)
		return palette_job;
	start_palette_job(palette_job, game.palette_request_kind);
	palette_job->fade.frames_left = frames;
	uint16_t palette_fade_ranges = 0;
	if (ranges & 0x10)
		palette_fade_ranges = 0x4000;
	if (ranges & 8)
		palette_fade_ranges |= 0x3FC0;
	if (ranges & 4)
		palette_fade_ranges |= 0x30;
	if (ranges & 2)
		palette_fade_ranges |= 0xC;
	if (ranges & 1)
		palette_fade_ranges |= 3;
	palette_job->fade.ranges = palette_fade_ranges;
	palette_job->fade.ranges_left = palette_job->fade.ranges;
	return palette_job;
}

/* Takes a free palette job for a white flash: a palette bank turned white and the choice of palettes
   that shows it on the layers the request's bits name */
void request_white_flash(uint8_t flash_layers, uint8_t frames)
{
	game.palette_request_kind = PALETTE_REQUEST_WHITE_FLASH;
	struct palette_job *palette_job = find_free_palette_job();
	if (game.palette_jobs_left == 0)
		return;
	start_palette_job(palette_job, PALETTE_JOB_WHITE_FLASH);
	fill_palettes(96, 16, 0xFFFF);
	uint8_t white_flash_priorities_high = 0x10;
	if (flash_layers & 1)
		white_flash_priorities_high = 0x30;
	uint8_t priority = 0;
	if (flash_layers & 8)
		priority = 0xC;
	white_flash_priorities_high |= priority;
	palette_job->flash.layers_a_b = 0x28;
	if (flash_layers & 4)
		palette_job->flash.layers_a_b = 0x30;
	priority = 4;
	if (flash_layers & 2)
		priority = 6;
	palette_job->flash.layers_a_b |= priority;
	palette_job->flash.frames_left = frames;
	palette_job->flash.background_sprites_text = white_flash_priorities_high;
}

/* Takes a free palette job to clear the palette ranges the request's bits name */
void request_palette_clear(uint8_t request)
{
	game.palette_request_kind = PALETTE_REQUEST_CLEAR;
	struct palette_job *palette_job = find_free_palette_job();
	if (game.palette_jobs_left != 0)
	{
		start_palette_job(palette_job, PALETTE_JOB_CLEAR);
		palette_job->clearing.ranges = request;
	}
}

/* Runs each of the 64 palette jobs that is in use, by its kind */
void run_palette_jobs(void)
{
	struct palette_job *palette_job = &game.palette_job_slots[0];

	for (game.palette_jobs_left = 64; game.palette_jobs_left != 0; game.palette_jobs_left--)
	{
		uint8_t slot_kind = palette_job->kind;

		if (slot_kind != PALETTE_JOB_NONE)
		{
			switch (slot_kind)
			{
			case PALETTE_JOB_NONE:
			case PALETTE_JOB_LOAD_SETS:
				palette_job_load_sets(palette_job);
				break;
			case PALETTE_JOB_EFFECT:
				palette_job_effect(palette_job);
				break;
			case PALETTE_JOB_BACKGROUND_COLOUR:
				palette_job_background_colour(palette_job);
				break;
			case PALETTE_JOB_DARKEN:
				palette_job_darken(palette_job);
				break;
			case PALETTE_JOB_BRIGHTEN:
				palette_job_brighten(palette_job);
				break;
			case PALETTE_JOB_WHITE_FLASH:
				palette_job_white_flash(palette_job);
				break;
			case PALETTE_JOB_CLEAR:
				palette_job_clear(palette_job);
				break;
			}
		}
		palette_job = palette_job + 1;
	}
}

/* Palette job 1: loads the set's palettes whose bits the job holds, and frees the job */
void palette_job_load_sets(struct palette_job *palette_job)
{
	palette_job->kind = PALETTE_JOB_NONE;
	uint8_t palette_loads_wanted = palette_job->sets.loads;
	const struct palette_load **set_table = palette_sets;
	uint8_t set_number = palette_job->sets.set;
	if (set_number & 0x80)
	{
		set_table = palette_sets_high;
		set_number &= 0x7F;
	}
	const struct palette_load *palette_load = set_table[set_number];
	for (uint8_t palette_loads_left = 4; palette_loads_left != 0; palette_loads_left--)
	{
		if (palette_loads_wanted & 1)
			load_palettes(palette_load->palette, palette_load->colours, palette_load->palettes);
		palette_load++;
		palette_loads_wanted >>= 1;
	}
}

/* Runs a step of a palette effect, forward or backward. */
static void palette_effect_step(struct palette_job *palette_job, const struct palette_effect_step *step)
{
	switch (palette_job->effect.direction)
	{
	case PALETTE_EFFECT_FORWARD:
		palette_effect_forward(step, palette_job);
		break;
	case PALETTE_EFFECT_BACKWARD:
		palette_effect_backward(step, palette_job);
		break;
	}
}

/* Palette job 2: after the effect's delay runs its next step, forward or backward, or the command the
   step holds */
void palette_job_effect(struct palette_job *palette_job)
{
	if (palette_job->effect.frames_waited != palette_job->effect.delay)
	{
		palette_job->effect.frames_waited++;
		return;
	}
	palette_job->effect.frames_waited = 0;
	const struct palette_effect_step *step = palette_job->effect.step;
	if (step->does == PALETTE_EFFECT_SET)
		palette_effect_step(palette_job, step);
	else if (!palette_effect_command(palette_job, step))
		palette_effect_step(palette_job, palette_job->effect.step);
}

/* Sets the colours of the effect's step and moves to the next step */
void palette_effect_forward(const struct palette_effect_step *step, struct palette_job *palette_job)
{
	uint8_t palette_effect_colours_left = palette_job->effect.extra_colours;

	palette_job->effect.step = step;
	for (;;)
	{
		const struct palette_effect_step *set = palette_job->effect.step;

		palette_job->effect.step = palette_job->effect.step + 1;
		set_colour(set->palette, set->number, set->colour);
		if (palette_effect_colours_left == 0)
			break;
		palette_effect_colours_left--;
	}
}

/* Sets the colours of the effect's step and moves to the one before; at its first step the effect runs
   forward again */
void palette_effect_backward(const struct palette_effect_step *step, struct palette_job *palette_job)
{
	uint8_t palette_effect_colours_left = palette_job->effect.extra_colours;

	palette_job->effect.step = step;
	for (;;)
	{
		const struct palette_effect_step *set = palette_job->effect.step;

		palette_job->effect.step = palette_job->effect.step + 1;
		set_colour(set->palette, set->number, set->colour);
		if (palette_effect_colours_left == 0)
			break;
		palette_job->effect.step = palette_job->effect.step - 2;
		palette_effect_colours_left--;
	}
	palette_job->effect.step = palette_job->effect.step - 2;
	if (palette_job->effect.step->does != PALETTE_EFFECT_SET)
	{
		palette_job->effect.direction = PALETTE_EFFECT_FORWARD;
		palette_job->effect.step = palette_job->effect.step + 1;
	}
}

/* Runs the command of an effect's step: stop, reverse or repeat */
bool palette_effect_command(struct palette_job *palette_job, const struct palette_effect_step *step)
{
	bool effect_ended = false;

	switch (step->does)
	{
	case PALETTE_EFFECT_STOP:
		effect_ended = palette_effect_stop(palette_job);
		break;
	case PALETTE_EFFECT_REVERSE:
		palette_effect_reverse(palette_job, step);
		effect_ended = false;
		break;
	case PALETTE_EFFECT_REPEAT:
		palette_effect_repeat(palette_job, step);
		effect_ended = false;
		break;
	}
	return effect_ended;
}

/* An effect's stop command: the effect ends and its job is freed */
bool palette_effect_stop(struct palette_job *palette_job)
{
	palette_job->kind = PALETTE_JOB_NONE;
	return true;
}

/* An effect's reverse command: the effect runs backward from its last step */
void palette_effect_reverse(struct palette_job *palette_job, const struct palette_effect_step *step)
{
	palette_job->effect.direction = PALETTE_EFFECT_BACKWARD;
	palette_job->effect.step = step - 1;
}

/* An effect's repeat command: goes back to the step it names, the number of times it says (FF for ever),
   then on */
void palette_effect_repeat(struct palette_job *palette_job, const struct palette_effect_step *step)
{
	uint8_t repeat_count = step->repeats;

	if (repeat_count == 0xFF)
		palette_job->effect.step = step->again + 1;
	else if (repeat_count == palette_job->effect.repeats)
	{
		palette_job->effect.repeats = 0;
		palette_job->effect.step = step + 1;
	}
	else
	{
		palette_job->effect.repeats++;
		palette_job->effect.step = step->again + 1;
	}
}

/* Palette job 3: sets the background colour and frees the job */
void palette_job_background_colour(struct palette_job *palette_job)
{
	set_colour(96, 0, palette_job->background.colour);
	palette_job->kind = PALETTE_JOB_NONE;
}

/* Palette job 4: a step of a fade to dark; the job is freed when its frames have run out */
void palette_job_darken(struct palette_job *palette_job)
{
	game.palette_fade_brightens = DARKEN_COLOUR;
	if (palette_job->fade.frames_left == 0)
	{
		palette_job->kind = PALETTE_JOB_NONE;
		return;
	}
	palette_job_fade(palette_job);
}

/* Palette job 5: a step of a fade to bright; it does not look at its frames, so the job goes on until
   another frees it */
void palette_job_brighten(struct palette_job *palette_job)
{
	game.palette_fade_brightens = BRIGHTEN_COLOUR;
	palette_job_fade(palette_job);
}

/* A step of a fade: each colour of the step's palette range darkened or brightened by one when the job's
   mask names it, and one frame taken off the job's count */
void palette_job_fade(struct palette_job *palette_job)
{
	palette_job->fade.frames_left--;
	if (palette_job->fade.range == 0x10)
	{
		palette_job->fade.ranges_left = palette_job->fade.ranges;
		palette_job->fade.range = 0;
	}
	if (palette_job->fade.ranges_left & 1)
	{
		const struct fade_range *range_record = &fade_ranges[palette_job->fade.range];
		uint8_t palette_fade_colours_left = range_record->colours;
		uint8_t palette = range_record->palette;
		uint8_t number = range_record->number;

		do
		{
			switch (game.palette_fade_brightens)
			{
			case DARKEN_COLOUR:
				darken_colour(palette, number);
				break;
			case BRIGHTEN_COLOUR:
				brighten_colour(palette, number);
				break;
			}
			number++;
			palette_fade_colours_left--;
		} while (palette_fade_colours_left != 0);
	}
	palette_job->fade.ranges_left >>= 1;
	palette_job->fade.range++;
}

/* Palette job 6: the white flash every other frame for its frames, then the white palette bank cleared
   and the job freed */
void palette_job_white_flash(struct palette_job *palette_job)
{
	if (--palette_job->flash.frames_left != 0)
	{
		if (!(game.frame_count & 1))
			set_screen_colours(palette_job->flash.background_sprites_text, palette_job->flash.layers_a_b);
		else
			show_screen();
		return;
	}
	fill_palettes(96, 16, 0);
	palette_job->kind = PALETTE_JOB_NONE;
	show_screen();
}

/* Palette job 7: clears the palette ranges whose bits the job holds, and frees the job */
void palette_job_clear(struct palette_job *palette_job)
{
	palette_job->kind = PALETTE_JOB_NONE;
	uint8_t palette_clear_bits = palette_job->clearing.ranges;
	for (uint8_t palette_clear_range = 0; palette_clear_range < 4; palette_clear_range++)
	{
		if (palette_clear_bits & 1)
		{
			const struct palette_clear *clear_record = &palette_clears[palette_clear_range];

			fill_palettes(clear_record->palette, clear_record->palettes, 0);
		}
		palette_clear_bits >>= 1;
	}
}

/* Gives the first free palette job of the 64, or what is after the last when there is none. */
struct palette_job *find_free_palette_job(void)
{
	struct palette_job *palette_job = &game.palette_job_slots[0];

	game.palette_jobs_left = 64;
	for (;;)
	{
		if (palette_job->kind == 0)
			break;
		palette_job = palette_job + 1;
		if (--game.palette_jobs_left == 0)
			break;
	}
	return palette_job;
}

/* Copies palette_count palettes of 16 colours from the palette data into the screen's palettes. */
void load_palettes(uint8_t palette, const uint16_t *source, uint8_t palette_count)
{
	uint8_t palettes_to_load = palette_count;

	do
	{
		uint8_t number = 0;

		for (uint8_t palette_colours_left = 16; palette_colours_left != 0; palette_colours_left--)
		{
			set_colour(palette, number, *source);
			source++;
			number++;
		}
		palette++;
		palettes_to_load--;
	} while (palettes_to_load != 0);
}

/* Takes one step off each component of a colour that is not at 0 */
void darken_colour(uint8_t palette, uint8_t number)
{
	uint16_t fade_steps = 0;
	uint16_t fade_colour = colour_of(palette, number);

	if (fade_colour & 0xF800)
		fade_steps = 0x800;
	if (fade_colour & 0x3C0)
		fade_steps |= 0x40;
	if (fade_colour & 0x1E)
		fade_steps |= 2;
	uint16_t darker_colour = fade_colour - fade_steps;
	set_colour(palette, number, darker_colour);
}

/* Adds one step to each component of a colour that is not at its top */
void brighten_colour(uint8_t palette, uint8_t number)
{
	uint16_t fade_steps = 0;
	uint16_t fade_colour = colour_of(palette, number);

	if ((fade_colour & 0x7800) != 0x7800)
		fade_steps = 0x400;
	if ((fade_colour & 0x3C0) != 0x3C0)
		fade_steps |= 0x20;
	if ((fade_colour & 0x1E) != 0x1E)
		fade_steps |= 1;
	uint16_t brighter_colour = fade_colour + fade_steps;
	set_colour(palette, number, brighter_colour);
}
