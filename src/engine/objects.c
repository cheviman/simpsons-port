/**
 *    Name:        engine/objects.c
 *    Description: clearing the objects' slots, all of them or a list's
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    01-01-2027
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (Konami, 1991), decompiled into C by tools/decompile.py with the names of
 *    symbols.txt.
 */
#include "game.h"

/* Clears the 6 objects of list 2, keeping their sprite slots, except those lending their sprites. */
void clear_child_objects(void)
{
	struct object *object_place = &game.objects[8];

	for (uint8_t cleared_objects_left = 6; cleared_objects_left != 0; cleared_objects_left--)
	{
		if (object_place->flags != OBJECT_LENDS_SPRITES)
		{
			struct sprite_entry *saved_sprites = object_place->sprites;

			clear_object(object_place);
			object_place->sprites = saved_sprites;
		}
		object_place = object_place + 1;
	}
}

/* Clears what an object has of its kind's own, and its hit box; the rest of what every kind has
   stays. */
void clear_object_kind_fields(struct object *object)
{
	const struct object was = *object;

	memset(object, 0, sizeof(*object));
	object->flags = was.flags;
	object->type = was.type;
	object->state = was.state;
	object->kind = was.kind;
	object->animation = was.animation;
	object->animation_flags = was.animation_flags;
	object->frame = was.frame;
	object->frame_time = was.frame_time;
	object->attributes = was.attributes;
	object->zoom_x = was.zoom_x;
	object->zoom_y = was.zoom_y;
	object->x = was.x;
	object->x_fraction = was.x_fraction;
	object->x_speed = was.x_speed;
	object->y = was.y;
	object->y_fraction = was.y_fraction;
	object->y_speed = was.y_speed;
	object->z = was.z;
	object->z_fraction = was.z_fraction;
	object->z_speed = was.z_speed;
	object->vitality = was.vitality;
	object->sprites = was.sprites;
	object->shadow_player = was.shadow_player;
	object->floor_z = was.floor_z;
	object->draw_next = was.draw_next;
	object->damage = was.damage;
	object->attack = was.attack;
	object->hit = was.hit;
	object->box_width = was.box_width;
	object->box_depth = was.box_depth;
	object->box_height = was.box_height;
	object->box_dx = was.box_dx;
	object->box_dy = was.box_dy;
	object->box_dz = was.box_dz;
	object->hit_by = was.hit_by;
	object->points = was.points;
	object->entrance_pending = was.entrance_pending;
}

/* Clears what an object does, and what it has of its kind's own: what it is, where it is and how it
   looks stay. */
void clear_object_doings(struct object *object)
{
	clear_object_kind_fields(object);
	object->damage = 0;
	object->attack = 0;
	object->hit = 0;
	object->box_width = 0;
	object->box_depth = 0;
	object->box_height = 0;
	object->box_dx = 0;
	object->box_dy = 0;
	object->box_dz = 0;
	object->hit_by = NULL;
	object->points = 0;
	object->entrance_pending = 0;
}

/* Clears all 33 objects, giving each its own place for its 8 sprites. */
void clear_objects(void)
{
	struct sprite_entry *sprites = &game.sprites[0];

	for (struct object *object = &game.objects[0]; object != game.objects + 33; object = object + 1)
	{
		clear_object(object);
		object->sprites = sprites;
		sprites = sprites + 8;
	}
}

/* Clears so many objects in a row, all but the ones lending their sprites, keeping their sprite slots. */
static void clear_so_many_objects(struct object *object, uint8_t count)
{
	for (uint8_t cleared_objects_left = count; cleared_objects_left != 0; cleared_objects_left--)
	{
		if (object->flags != OBJECT_LENDS_SPRITES)
		{
			struct sprite_entry *saved_sprites = object->sprites;

			clear_object(object);
			object->sprites = saved_sprites;
		}
		object = object + 1;
	}
}

/* Clears the 8 enemy objects, all but the ones lending their sprites, keeping their sprite slots. */
void clear_enemy_objects(void)
{
	clear_so_many_objects(&game.objects[14], 8);
}

/* Clears the 10 scenery, thing and animal objects, all but the ones lending their sprites, keeping their
   sprite slots. */
void clear_list_1_objects(void)
{
	clear_so_many_objects(&game.objects[22], 10);
}
