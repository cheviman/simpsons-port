/**
 *    Name:        objects/beaten_enemy_effect.c
 *    Description: an effect of the goon dressed as a fireman: it shows its animation once
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    01-01-2027
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (Konami, 1991), decompiled into C by tools/decompile.py with the names of
 *    symbols.txt.
 */
#include "game.h"

/* Puts in a beaten_enemy_effect object at the object's place. */
void spawn_beaten_enemy_effect(struct object *object)
{
	spawn_child_object(object, beaten_enemy_effect_child);
}

/* The object that shows an effect animation of the firefighter goon once, by its state. */
void beaten_enemy_effect(struct object *object, uint8_t state)
{
	switch (state)
	{
	case BEATEN_ENEMY_EFFECT_START:
		beaten_enemy_effect_start(object);
		return;
	case BEATEN_ENEMY_EFFECT_WAIT:
		beaten_enemy_effect_wait(object);
		return;
	}
	unreachable();
}

/* Sets up the firefighter goon's effect and shows it. */
void beaten_enemy_effect_start(struct object *object)
{
	start_object_from_setup(object, beaten_enemy_effect_setup);
	object->flags = OBJECT_SHOWN;
	object->state++;
}

/* Removes it once its animation has run to its end. */
void beaten_enemy_effect_wait(struct object *object)
{
	if (object->animation_flags & ANIMATION_ENDED)
		object->flags = OBJECT_FREE;
}
