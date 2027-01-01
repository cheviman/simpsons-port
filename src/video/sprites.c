/**
 *    Name:        video/sprites.c
 *    Description: the sprite engine: the objects' animations, their moves, the depth sort and their sprites
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    01-01-2027
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (Konami, 1991), decompiled into C by tools/decompile.py with the names of
 *    symbols.txt.
 */
#include "game.h"

/* Takes as many objects as given, from the one given on, out of the game (their sprites lent) and gives
   their sprites fixed orders from 255 down, so a screen can draw with them. */
void reserve_objects_for_sprites(struct object *object, uint8_t object_count)
{
	uint8_t objects_left = object_count;
	uint8_t order = 0xFF;

	do
	{
		struct sprite_entry *sprite_place = object->sprites;

		for (uint8_t sprites_left = 8; sprites_left != 0; sprites_left--)
		{
			object->flags = OBJECT_LENDS_SPRITES;
			set_sprite_order(sprite_place, order);
			sprite_place = sprite_place + 1;
			order--;
		}
		object = object + 1;
		objects_left--;
	} while (objects_left != 0);
}

/* At each frame, unless the sprites are frozen: sets the step's sprite priority, then animates every
   object, moves them and their sprites and orders their sprites by depth. */
void update_sprites(void)
{
	if (game.objects_frozen)
		return;
	set_step_sprite_priority();
	animate_objects();
	move_objects();
	sort_objects_by_depth();
}

/* Runs the animation of each object that is on and clears the sprites of those that are off. */
void animate_objects(void)
{
	for (struct object *object = &game.objects[0]; object != &game.objects[32]; object = object + 1)
	{
		uint8_t flags = object->flags;

		if (flags == OBJECT_FREE)
			clear_object_sprites(object);
		else if (flags != OBJECT_LENDS_SPRITES)
			object = animate_object(object);
	}
}

/* Clears the object's sprites, and those of the objects that lent it more. */
void clear_object_sprites(struct object *object)
{
	struct sprite_entry *sprite = object->sprites;
	uint8_t clear_slots_left = 8;

	while (sprite_is_on(sprite))
	{
		take_sprite_off(sprite);
		sprite = sprite + 1;
		clear_slots_left--;
		if (clear_slots_left != 0)
			continue;
		struct object *next_lender = sprite[-1].borrowed_object;
		if (next_lender == NULL)
			break;
		clear_slots_left = 8;
		sprite[-1].borrowed_object = NULL;
		next_lender->flags = OBJECT_FREE;
		sprite = next_lender->sprites;
	}
}

/* Draws the object and counts its frame's time down. */
static struct object *draw_object_and_count(struct object *object)
{
	struct sprite_entry *sprites = object->sprites;

	if (object->frame_time == 0)
		return draw_object(object, sprites);
	object = draw_object(object, sprites);
	object->frame_time--;
	return object;
}

/* Draws the object's animation when its frame changes, a new animation starts, it is zoomed or asked to;
   otherwise counts its frame's time down, unless the animation is held, which does neither. */
struct object *animate_object(struct object *object)
{
	if (object->animation & 0x80)
		return draw_object(object, object->sprites);
	uint8_t animation_flags = object->animation_flags;
	if (animation_flags & 0x80)
		return draw_object_and_count(object);
	if (animation_flags & ANIMATION_HELD)
	{
		object->animation_flags = 0;
		return object;
	}
	if (object->flags & OBJECT_ZOOMED)
		return draw_object_and_count(object);
	if (object->frame_time != 0)
	{
		object->frame_time--;
		object->animation_flags = 0;
		return object;
	}
	return draw_object(object, object->sprites);
}

/* Moves all of an object's sprites to the side, the borrowed ones too. */
static void shift_sprites_across(struct object *object)
{
	uint8_t move_slots_left = 8;
	struct sprite_entry *sprite = object->sprites;

	while (sprite_is_on(sprite))
	{
		move_sprite(sprite, game.sprite_move, 0);
		sprite = sprite + 1;
		move_slots_left--;
		if (move_slots_left != 0)
			continue;
		struct object *x_lender_found = sprite[-1].borrowed_object;
		if (x_lender_found == NULL)
			break;
		sprite = x_lender_found->sprites;
		move_slots_left = 8;
	}
}

/* Moves all of an object's sprites up or down, the borrowed ones too; its shadow only with the floor. */
static void shift_sprites_along_y(struct object *object)
{
	uint8_t move_slots_left = 8;
	struct sprite_entry *sprite = object->sprites;

	while (sprite_is_on(sprite))
	{
		int16_t sprite_step = game.sprite_move;

		if (sprite_is_shadow(sprite))
			sprite_step = game.shadow_move_y;
		move_sprite(sprite, 0, sprite_step);
		sprite = sprite + 1;
		move_slots_left--;
		if (move_slots_left != 0)
			continue;
		struct object *y_lender_found = sprite[-1].borrowed_object;
		if (y_lender_found == NULL)
			break;
		sprite = y_lender_found->sprites;
		move_slots_left = 8;
	}
}

/* Moves every object that is on by its x, y and z speeds and by the camera's move, and moves its sprites
   with it without drawing them again. */
void move_objects(void)
{
	int8_t camera_step_x = game.last_stage_scroll_x - game.camera_x;
	int16_t camera_move_x = camera_step_x;
	int8_t camera_step_y = game.camera_y - game.last_stage_scroll_y;
	int16_t camera_move_y = camera_step_y;

	for (struct object *object = &game.objects[0]; object != &game.objects[32]; object = object + 1)
		if (object->flags > OBJECT_LENDS_SPRITES)
		{
			uint16_t screen_step_x = PIXELS(camera_move_x) + object->x_speed;

			if (screen_step_x != 0)
			{
				int8_t sprite_shift_x = ((screen_step_x + (PIXELS(object->x) + object->x_fraction)) >> 8) - object->x;

				game.sprite_move = sprite_shift_x;
				shift_sprites_across(object);
			}
			uint32_t moved_object_x = PIXELS(object->x) + object->x_fraction + object->x_speed;
			object->x = moved_object_x >> 8;
			object->x_fraction = moved_object_x;
			object->x = camera_move_x + (moved_object_x >> 8);
			uint16_t screen_step_y = PIXELS(camera_move_y) + object->y_speed;
			int8_t floor_shift_y = ((screen_step_y + (PIXELS(object->y) + object->y_fraction)) >> 8) - object->y;
			game.shadow_move_y = floor_shift_y;
			int8_t height_shift = ((object->z_speed + (PIXELS(object->z) + object->z_fraction)) >> 8) - object->z;
			game.sprite_move = height_shift + game.shadow_move_y;
			if (game.sprite_move != 0 || (object->flags & OBJECT_IN_AIR))
				shift_sprites_along_y(object);
			uint32_t moved_object_y = PIXELS(object->y) + object->y_fraction + object->y_speed;
			object->y = moved_object_y >> 8;
			object->y_fraction = moved_object_y;
			object->y = camera_move_y + (moved_object_y >> 8);
			int16_t object_z_speed = object->z_speed;
			if (object_z_speed != 0)
			{
				uint32_t moved_object_z = object_z_speed + (PIXELS(object->z) + object->z_fraction);

				object->z = moved_object_z >> 8;
				object->z_fraction = moved_object_z;
			}
		}
}

/* Puts each object that is on in the row of its y, after those already there. */
static void put_objects_in_depth_rows(void)
{
	for (struct object *object = &game.objects[0]; object != &game.objects[32]; object = object + 1)
		if (object->flags > OBJECT_LENDS_SPRITES)
		{
			int16_t object_y = object->y;
			uint16_t object_row;

			if (object_y >= 0)
			{
				if (object_y <= 383)
					object_row = object->y;
				else
					object_row = 383;
			}
			else
				object_row = 0;
			object_row &= ~1;
			struct depth_row *row_place = &game.depth_rows[object_row / 2];
			if (row_place->first == NULL)
				row_place->first = object;
			else
			{
				struct object *last_in_row = row_place->first;

				while (last_in_row->draw_next != NULL)
					last_in_row = last_in_row->draw_next;
				last_in_row->draw_next = object;
			}
		}
}

/* Numbers the objects' sprites row by row, and empties the rows. */
static void number_sprites_by_depth(void)
{
	struct depth_row *row_place = &game.depth_rows[0];
	uint8_t next_sprite_number = 1;

	for (uint8_t depth_rows_left = 192; depth_rows_left != 0; depth_rows_left--)
	{
		struct object *row_object = row_place->first;

		row_place = row_place + 1;
		if (row_object != NULL)
		{
			row_place[-1].first = NULL;
			for (;;)
			{
				struct sprite_entry *sprite = row_object->sprites;
				uint8_t sort_slots_left = 8;

				while (sprite_is_on(sprite))
				{
					uint8_t sprite_order = next_sprite_number;

					if (!(row_object->flags & 0x80))
						sprite_order = 0;
					set_sprite_order(sprite, sprite_order);
					next_sprite_number++;
					sprite = sprite + 1;
					sort_slots_left--;
					if (sort_slots_left != 0)
						continue;
					struct object *sort_lender = sprite[-1].borrowed_object;
					if (sort_lender == NULL)
						break;
					sprite = sort_lender->sprites;
					sort_slots_left = 8;
				}
				struct object *next_drawn_read = row_object->draw_next;
				if (next_drawn_read == NULL)
					break;
				row_object->draw_next = NULL;
				row_object = next_drawn_read;
			}
		}
	}
}

/* Orders the shown objects by their y, a row of the depth table for every 2 lines, and numbers their
   sprites in that order for the screen. */
void sort_objects_by_depth(void)
{
	put_objects_in_depth_rows();
	number_sprites_by_depth();
}

/* Sets the sprites' default priority for the story's step. */
void set_step_sprite_priority(void)
{
	game.step_sprite_priority = step_sprite_priorities[game.game_step];
}

/* Writes the sprites of the object's frame; when they are more than 8 it borrows another object's slots,
   and with none free it draws nothing. */
static struct object *write_frame_sprites(struct object *object, struct sprite_entry *sprites, const struct listed_sprite *list)
{
	if (game.frame_sprites_left + game.draw_shadow_sprite < 8)
		return write_object_sprites(object, sprites, list);
	struct object *lender = sprites[7].borrowed_object;
	if (lender != NULL)
	{
		sprites[7].borrowed_object = lender;
		return write_object_sprites(object, sprites, list);
	}
	lender = borrow_object_for_sprites();
	if (lender != NULL)
	{
		sprites[7].borrowed_object = lender;
		return write_object_sprites(object, sprites, list);
	}
	clear_object_sprites(object);
	return object;
}

/* Steps the object's animation and writes its frame's sprites, and its shadow while it is in the air,
   into its slots, borrowing another object's sprites when the 8 are not enough. */
struct object *CONSOLE_ORIGINAL(draw_object)(struct object *object, struct sprite_entry *sprites)
{
	game.draw_shadow_sprite = 0;
	game.sprite_slot = 0;
	if (object->flags & OBJECT_IN_AIR)
		game.draw_shadow_sprite++;
	object->animation_flags = 0;
	uint8_t kind = object->kind;
	const struct animation_frame **animations = kind & 0x80 ? animation_sets_high[kind & 0x7F] : animation_sets[kind];
	if (object->frame_time == 0)
		object->frame++;
	game.frame_attributes = SPRITE_SHOWN | SPRITE_ONE_SIZE;
	if (object->attributes & OBJECT_FACES_LEFT)
		game.frame_attributes |= SPRITE_TURNED;
	uint8_t animation = object->animation;
	if (animation & 0x80)
	{
		object->frame_time = 0;
		object->frame = 0;
		animation &= ~ANIMATION_RESTART;
		object->animation = animation;
	}
	const struct animation_frame *frame_record = animations[animation] + object->frame;
	uint8_t frame_head = frame_record->sprites;
	uint8_t frame_marked;
	if (frame_head & 0x80)
	{
		object->animation_flags |= ANIMATION_ENDED;
		if (frame_head & 1)
			object->frame = frame_record->time;
		else
		{
			object->frame = 0;
			object->animation = frame_record->time;
		}
		frame_record = frame_record->next;
		uint8_t frame_flags = frame_record->sprites;
		frame_marked = frame_flags & 0x10;
		game.frame_sprites_left = frame_flags & 0xF;
		object->frame_time = frame_record->time;
	}
	else
	{
		frame_marked = frame_head & 0x10;
		game.frame_sprites_left = frame_head & 0xF;
		if (object->frame_time == 0)
			object->frame_time = frame_record->time;
	}
	if (frame_marked)
		object->animation_flags |= ANIMATION_MARK;
	set_object_priority(object);
	game.sprite_slot = 0;
	return write_frame_sprites(object, sprites, frame_record->list);
}

/* Scales a sprite's offset by its object's zoom. */
static struct object *sprite_zoom_offset(struct object *object, bool negative_offset, uint8_t offset_size_x, uint8_t zoom_x)
{
	if (negative_offset)
	{
		offset_size_x = -offset_size_x;
		game.zoom_offset_negative--;
	}
	game.zoomed_offset = (zoom_steps[zoom_x] * offset_size_x) >> 8;
	return object;
}

/* Clears the slots a frame left over, and frees the objects whose slots it had borrowed. */
static void clear_sprites_left_over(struct sprite_entry *sprite)
{
	for (;;)
	{
		if (game.sprite_slot == 8)
		{
			struct object *spare_block_object = sprite[-1].borrowed_object;

			if (spare_block_object == NULL)
				break;
			sprite[-1].borrowed_object = NULL;
			spare_block_object->flags = OBJECT_FREE;
			sprite = spare_block_object->sprites;
			game.sprite_slot = 0;
		}
		if (!sprite_is_on(sprite))
			break;
		take_sprite_off(sprite);
		sprite = sprite + 1;
		game.sprite_slot++;
	}
}

/* The zoom and the place of a zoomed object's sprite: how far it is from the object is zoomed too. Gives
   the object. */
static struct object *write_zoomed_sprite(struct object *object, struct sprite_entry *sprite, const struct listed_sprite *list)
{
	uint8_t zoom_x = object->zoom_x;
	if (zoom_x < NORMAL_SIZE / 4)
		zoom_x = NORMAL_SIZE / 4;
	uint8_t width = zoom_x;
	zoom_x -= NORMAL_SIZE / 4;
	game.zoom_offset_negative = 0;
	uint8_t offset_size_x = list->x;
	int16_t new_x;
	if (offset_size_x == 0)
		new_x = object->x;
	else
	{
		object = sprite_zoom_offset(object, (offset_size_x & 0x80) != 0, offset_size_x, zoom_x);
		if ((game.frame_attributes ^ game.zoom_offset_negative) & SPRITE_TURNED)
			new_x = object->x - game.zoomed_offset;
		else
			new_x = object->x + game.zoomed_offset;
	}
	uint8_t zoom_y = object->zoom_y;
	if (zoom_y < NORMAL_SIZE / 4)
		zoom_y = NORMAL_SIZE / 4;
	set_sprite_sizes(sprite, width, zoom_y);
	zoom_y -= NORMAL_SIZE / 4;
	game.zoom_offset_negative = 0;
	uint8_t offset_size_y = list->y;
	int16_t new_y;
	if (offset_size_y == 0)
		new_y = object->y;
	else
	{
		object = sprite_zoom_offset(object, (offset_size_y & 0x80) != 0, offset_size_y, zoom_y);
		if (game.zoom_offset_negative != 0)
			new_y = object->y - game.zoomed_offset;
		else
			new_y = object->y + game.zoomed_offset;
	}
	place_sprite(sprite, new_x, new_y + object->z);
	return object;
}

/* Writes the frame's listed sprites into the object's slots (code, colour, attributes and place, zoomed
   if flagged), then its shadow, and clears the slots left over. */
struct object *write_object_sprites(struct object *object, struct sprite_entry *sprite, const struct listed_sprite *list)
{
	do
	{
		uint8_t sprite_flipped = 0;
		uint16_t picture = list->code;

		if (picture & 0x8000)
		{
			picture &= 0x7FFF;
			sprite_flipped = SPRITE_TURNED;
		}
		uint8_t colour_bits = object->attributes;
		if (colour_bits & 0x80)
			colour_bits &= 0xF;
		else
			colour_bits = list->colour;
		set_sprite_colours(sprite, colour_bits, game.object_sprite_priority);
		set_sprite_picture(sprite, picture, (game.frame_attributes ^ sprite_flipped) | list->attributes);
		if (object->flags & OBJECT_ZOOMED)
			object = write_zoomed_sprite(object, sprite, list);
		else
		{
			int8_t plain_offset = list->x;

			if (game.frame_attributes & SPRITE_TURNED)
				plain_offset = -plain_offset;
			place_sprite(sprite, plain_offset + object->x, list->y + object->y + object->z);
			set_sprite_size(sprite, NORMAL_SIZE);
		}
		sprite = sprite + 1;
		if (++game.sprite_slot == 8)
		{
			sprite = sprite[-1].borrowed_object != NULL ? sprite[-1].borrowed_object->sprites : NULL;
			game.sprite_slot = 0;
		}
		list++;
	} while (--game.frame_sprites_left >= 0);
	object->flags &= ~OBJECT_ZOOMED;
	/* (a frame that has filled the slots of the last who lends any has none left for its shadow) */
	if (sprite == NULL)
		return object;
	if (game.draw_shadow_sprite != 0)
	{
		sprite = write_shadow_sprite(object, sprite);
		game.sprite_slot++;
	}
	clear_sprites_left_over(sprite);
	return object;
}

/* Takes the last free object, from the 32nd down to the 10th, to lend its sprites; NULL when none of
   those is free. */
struct object *borrow_object_for_sprites(void)
{
	struct object *object = &game.objects[31];

	for (;;)
	{
		if (object->flags == OBJECT_FREE)
		{
			object->flags = OBJECT_LENDS_SPRITES;
			return object;
		}
		object = object - 1;
		if (object == &game.objects[8])
			return NULL;
	}
}

/* Sets the priority the object's sprites get against the layers: the one in its attributes, or, with
   none, the step's default. */
void set_object_priority(struct object *object)
{
	uint8_t priority = object->attributes & OBJECT_PRIORITY;

	if (priority == 0)
	{
		game.object_sprite_priority = game.step_sprite_priority;
		return;
	}
	priority >>= 2;
	game.object_sprite_priority = priority;
	game.object_sprite_priority |= priority >> 2;
}

/* Writes the object's shadow as a sprite on the floor under it, using the shadow_sprites entry that
   shadow_player names. */
struct sprite_entry *write_shadow_sprite(struct object *object, struct sprite_entry *sprite)
{
	const struct shadow_sprite *shadow_record = &shadow_sprites[object->shadow_player & SHADOW];

	set_object_priority(object);
	set_sprite_picture(sprite, shadow_record->code, shadow_record->attributes);
	set_sprite_colours(sprite, 0, game.object_sprite_priority | SPRITE_SHADOW);
	place_sprite(sprite, object->x, object->floor_z + object->y);
	set_sprite_size(sprite, NORMAL_SIZE);
	return sprite + 1;
}
