/**
 *    Name:        objects/obstacles.c
 *    Description: obstacles that let food out as they break, and the wide blow of one that bursts
 *    Version:     0.1.0
 *    Created:     01-01-2027
 *    Modified:    01-01-2027
 *    Author:      Sebastian Toyos
 *
 *    The Japan version's (simpsons2pj), written from its decompiled C: tools/core/decompiler/variants.py adds it to the
 *    program's file of this name.
 */

/* An obstacle that was dropped: it falls, breaks open and lets a food out. */
void tossed_obstacle_drop_and_open(struct object *object)
{
	switch (object->action)
	{
	case 0:
		obstacle_fall_and_break(object);
		return;
	case 1:
		object->x_speed = 0;
		object->z_speed = 0;
		object->animation = ANIMATION_RESTART;
		spawn_child_object(object, tossed_obstacle_food_child_object);
		object->action++;
		return;
	case 2:
		obstacle_break_end(object);
		return;
	}
}

/* As the burst is at its widest it hits all the enemies around. */
void obstacle_smash_hit(struct object *object)
{
	if (object->animation_flags & ANIMATION_MARK)
	{
		take_hit_box(object, obstacle_smash_box);
		object->action++;
		check_hits_with_enemies(object);
	}
	obstacle_smash_end(object);
}
