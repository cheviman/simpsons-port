/**
 *    Name:        bosses/burns_robot.c
 *    Description: Mr. Burns' robot thrown back, and turning little by little
 *    Version:     0.1.0
 *    Created:     31-12-2026
 *    Modified:    31-12-2026
 *    Author:      Sebastian Toyos
 *
 *    The Japan version's (simpsons2pj), written from its decompiled C: tools/core/decompiler/variants.py adds it to the
 *    program's file of this name.
 */

/* Hit, it is thrown back from its target; where there is no floor, the other way. */
void burns_robot_knock_back(struct object *robot)
{
	robot->burns_robot.target_heading = direction_to(robot, robot->burns_robot.target_player);
	robot->burns_robot.walk_direction = robot->burns_robot.target_heading - TURN / 2;
	burns_robot_walk(robot);
	if (floor_ahead(robot) & 0x80)
	{
		robot->x_speed = -robot->x_speed;
		robot->y_speed = -robot->y_speed;
	}
}

/* Turns to where it aims, 8 in 256 of a turn a frame. */
void burns_robot_turn_to_aim(struct object *robot)
{
	int8_t left = robot->burns_robot.aim - robot->burns_robot.walk_direction;

	if (left != 0)
		robot->burns_robot.walk_direction += left < 0 ? -8 : 8;
}

/* It turns back before it is too near the top of the screen. */
void burns_robot_keep_from_top(struct object *robot)
{
	int16_t next_y = ((robot->y * 256 + robot->y_fraction + robot->y_speed) >> 8) - game.camera_y;

	if (next_y >= 121)
		return;
	robot->y_speed = -robot->y_speed;
	robot->burns_robot.walk_direction = -robot->burns_robot.walk_direction;
}
