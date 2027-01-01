/**
 *    Name:        objects/running_animal.c
 *    Description: an animal that is thrown into a pit
 *    Version:     0.1.0
 *    Created:     01-01-2027
 *    Modified:    01-01-2027
 *    Author:      Sebastian Toyos
 *
 *    The Japan version's (simpsons2pj), written from its decompiled C: tools/core/decompiler/variants.py adds it to the
 *    program's file of this name.
 */

/* Thrown where there is no floor, the animal falls out of sight. */
void running_animal_fall(struct object *object)
{
	object->state = RUNNING_ANIMAL_FALLING;
	object->action = 0;
	object->action_step = 0;
	object->attributes &= ~OBJECT_OWN_COLOUR;
	object->x_speed = 0;
	object->kind = KIND_HIT_SPARKS;
	object->animation = ANIMATION_RESTART;
}
