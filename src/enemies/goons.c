/**
 *    Name:        enemies/goons.c
 *    Description: the goons: their set-ups and their entrances by type
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    01-01-2027
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (Konami, 1991), decompiled into C by tools/decompile.py with the names of
 *    symbols.txt.
 */
#include "game.h"

/* A goon that throws bombs (stages 2, 3 and 4): set up, then the enemies' states. */
void bomb_goon(struct object *object, uint8_t state)
{
	switch (state)
	{
	case BOMB_GOON_START:
		bomb_goon_start(object);
		break;
	case ENEMY_THINK:
		enemy_think(object);
		break;
	case ENEMY_ACT:
		enemy_attack(object);
		break;
	case ENEMY_REACT:
		enemy_hit_reaction(object);
		break;
	case ENEMY_CLIMB:
		enemy_climb(object);
		break;
	}
	enemy_check_hit(object);
	enemy_remove_off_screen(object);
}

/* A goon that runs in, throws one bomb and then fights (the forest of stage 3). */
void goon_bomb_run_in(struct object *object, uint8_t state)
{
	switch (state)
	{
	case GOON_BOMB_RUN_IN_SET_UP:
		goon_bomb_run_in_set_up(object);
		break;
	case GOON_BOMB_RUN_IN_STEP:
		goon_bomb_run_in_step(object);
		break;
	case ENEMY_THINK:
		enemy_think(object);
		break;
	case ENEMY_ACT:
		enemy_attack(object);
		break;
	case ENEMY_REACT:
		enemy_hit_reaction(object);
		break;
	case ENEMY_CLIMB:
		enemy_climb(object);
		break;
	}
	enemy_check_hit(object);
	enemy_remove_off_screen(object);
}

/* A goon that grabs at close range most of the time (stages 1 to 3 and 5). */
void goon_close_grabber(struct object *object, uint8_t state)
{
	switch (state)
	{
	case GOON_CLOSE_GRABBER_START:
		goon_close_grabber_start(object);
		break;
	case ENEMY_THINK:
		enemy_think(object);
		break;
	case ENEMY_ACT:
		enemy_attack(object);
		break;
	case ENEMY_REACT:
		enemy_hit_reaction(object);
		break;
	case ENEMY_CLIMB:
		enemy_climb(object);
		break;
	}
	enemy_check_hit(object);
	enemy_remove_off_screen(object);
}

/* A goon that never grabs: strikes close, jumps or walks up to strike from afar (most stages, and the
   timed spawn lists). */
void goon_striker(struct object *object, uint8_t state)
{
	switch (state)
	{
	case GOON_STRIKER_START:
		goon_striker_start(object);
		break;
	case ENEMY_THINK:
		enemy_think(object);
		break;
	case ENEMY_ACT:
		enemy_attack(object);
		break;
	case ENEMY_REACT:
		enemy_hit_reaction(object);
		break;
	case ENEMY_CLIMB:
		enemy_climb(object);
		break;
	}
	enemy_check_hit(object);
	enemy_remove_off_screen(object);
}

/* A plain goon with its own hit reaction, which only the timed spawn lists put in. */
void goon_from_timed_list(struct object *object, uint8_t state)
{
	switch (state)
	{
	case GOON_START:
		enemy_goon_enter(object);
		break;
	case ENEMY_THINK:
		enemy_think(object);
		break;
	case ENEMY_ACT:
		enemy_attack(object);
		break;
	case ENEMY_REACT:
		enemy_react_with_walls(object);
		break;
	case ENEMY_CLIMB:
		enemy_climb(object);
		break;
	}
	enemy_take_special_hit_or_fall(object);
	enemy_remove_off_screen(object);
}

/* A goon that comes down hanging from a balloon (stage 2, and the timed spawn lists): set up, comes
   down, then fights. */
void goon_descent(struct object *object, uint8_t state)
{
	switch (state)
	{
	case GOON_DESCENT_SET_UP:
		goon_descent_set_up(object);
		break;
	case GOON_DESCENT_STEP:
		goon_descent_step(object);
		break;
	case ENEMY_THINK:
		enemy_think(object);
		break;
	case ENEMY_ACT:
		enemy_attack(object);
		break;
	case ENEMY_REACT:
		enemy_hit_reaction(object);
		break;
	case ENEMY_CLIMB:
		enemy_climb(object);
		break;
	}
	enemy_check_hit(object);
	enemy_remove_off_screen(object);
}

/* A goon that runs in toward its target for the frames its spawn gives, then fights. */
void goon_rush_in(struct object *object, uint8_t state)
{
	switch (state)
	{
	case GOON_RUSH_IN_SET_UP:
		goon_rush_in_set_up(object);
		break;
	case GOON_RUSH_IN_STEP:
		goon_rush_in_step(object);
		break;
	case ENEMY_THINK:
		enemy_think(object);
		break;
	case ENEMY_ACT:
		enemy_attack(object);
		break;
	case ENEMY_REACT:
		enemy_hit_reaction(object);
		break;
	case ENEMY_CLIMB:
		enemy_climb(object);
		break;
	}
	enemy_check_hit(object);
	enemy_remove_off_screen(object);
}

/* A goon that comes from the front of the screen and walks back onto the floor. */
void goon_from_front(struct object *object, uint8_t state)
{
	switch (state)
	{
	case GOON_FROM_FRONT_SET_UP:
		goon_from_front_set_up(object);
		break;
	case GOON_FROM_FRONT_STEP:
		goon_from_front_step(object);
		break;
	case ENEMY_THINK:
		enemy_think(object);
		break;
	case ENEMY_ACT:
		enemy_attack(object);
		break;
	case ENEMY_REACT:
		enemy_hit_reaction(object);
		break;
	case ENEMY_CLIMB:
		enemy_climb(object);
		break;
	}
	enemy_check_hit(object);
	enemy_remove_off_screen(object);
}

/* A goon with a hat that strikes its entrance pose when its spawn says so and walks toward the front
   onto the floor. */
void hat_goon_step_out(struct object *object, uint8_t state)
{
	switch (state)
	{
	case HAT_GOON_STEP_OUT_SET_UP:
		hat_goon_step_out_set_up(object);
		break;
	case GOON_STEP_OUT_STEP:
		goon_step_out_step(object);
		break;
	case ENEMY_THINK:
		enemy_think(object);
		break;
	case ENEMY_ACT:
		enemy_attack(object);
		break;
	case ENEMY_REACT:
		enemy_hit_reaction(object);
		break;
	case ENEMY_CLIMB:
		enemy_climb(object);
		break;
	}
	enemy_check_hit(object);
	enemy_remove_off_screen(object);
}

/* A goon that runs in from a side of the cemetery's moving ground and jumps up (the cemetery of stage
   3). */
void goon_jump_in(struct object *object, uint8_t state)
{
	switch (state)
	{
	case GOON_JUMP_IN_SET_UP:
		goon_jump_in_set_up(object);
		break;
	case GOON_JUMP_IN_STEP:
		goon_jump_in_step(object);
		break;
	case ENEMY_THINK:
		enemy_think(object);
		break;
	case ENEMY_ACT:
		enemy_attack(object);
		break;
	case ENEMY_REACT:
		enemy_react_with_pits(object);
		break;
	case ENEMY_CLIMB:
		enemy_climb(object);
		break;
	}
	enemy_check_hit(object);
	enemy_remove_off_screen(object);
}

/* A goon that comes up from below the cemetery's floor and jumps out (the cemetery of stage 3). */
void goon_from_below(struct object *object, uint8_t state)
{
	switch (state)
	{
	case GOON_FROM_BELOW_SET_UP:
		goon_from_below_set_up(object);
		break;
	case GOON_FROM_BELOW_STEP:
		goon_from_below_step(object);
		break;
	case ENEMY_THINK:
		enemy_think(object);
		break;
	case ENEMY_ACT:
		enemy_attack(object);
		break;
	case ENEMY_REACT:
		enemy_react_with_pits(object);
		break;
	case ENEMY_CLIMB:
		enemy_climb(object);
		break;
	}
	enemy_check_hit(object);
	enemy_remove_off_screen(object);
}

/* A goon that never grabs, which runs in from a side of the cemetery's moving ground and jumps up. */
void goon_striker_jump_in(struct object *object, uint8_t state)
{
	switch (state)
	{
	case GOON_STRIKER_JUMP_IN_SET_UP:
		goon_striker_jump_in_set_up(object);
		break;
	case GOON_JUMP_IN_STEP:
		goon_jump_in_step(object);
		break;
	case ENEMY_THINK:
		enemy_think(object);
		break;
	case ENEMY_ACT:
		enemy_attack(object);
		break;
	case ENEMY_REACT:
		enemy_react_with_pits(object);
		break;
	case ENEMY_CLIMB:
		enemy_climb(object);
		break;
	}
	enemy_check_hit(object);
	enemy_remove_off_screen(object);
}

/* A goon that walks toward the front onto the floor. */
void goon_walk_forward(struct object *object, uint8_t state)
{
	switch (state)
	{
	case GOON_STEP_OUT_SET_UP:
		goon_step_out_set_up(object);
		break;
	case GOON_WALK_FORWARD_STEP:
		goon_walk_forward_step(object);
		break;
	case ENEMY_THINK:
		enemy_think(object);
		break;
	case ENEMY_ACT:
		enemy_attack(object);
		break;
	case ENEMY_REACT:
		enemy_hit_reaction(object);
		break;
	case ENEMY_CLIMB:
		enemy_climb(object);
		break;
	}
	enemy_check_hit(object);
	enemy_remove_off_screen(object);
}

/* A goon that shows when the scroll brings it in, then walks in at a slant onto the floor. */
void goon_walk_in(struct object *object, uint8_t state)
{
	switch (state)
	{
	case GOON_WALK_IN_SET_UP:
		goon_walk_in_set_up(object);
		break;
	case GOON_WALK_IN_STEP:
		goon_walk_in_step(object);
		break;
	case ENEMY_THINK:
		enemy_think(object);
		break;
	case ENEMY_ACT:
		enemy_attack(object);
		break;
	case ENEMY_REACT:
		enemy_hit_reaction(object);
		break;
	case ENEMY_CLIMB:
		enemy_climb(object);
		break;
	}
	enemy_check_hit(object);
	enemy_remove_off_screen(object);
}

/* A goon that strikes its entrance pose (getting out of the police car) when its spawn says so, and
   walks toward the front onto the floor. */
void goon_step_out(struct object *object, uint8_t state)
{
	switch (state)
	{
	case GOON_STEP_OUT_SET_UP:
		goon_step_out_set_up(object);
		break;
	case GOON_STEP_OUT_STEP:
		goon_step_out_step(object);
		break;
	case ENEMY_THINK:
		enemy_think(object);
		break;
	case ENEMY_ACT:
		enemy_attack(object);
		break;
	case ENEMY_REACT:
		enemy_hit_reaction(object);
		break;
	case ENEMY_CLIMB:
		enemy_climb(object);
		break;
	}
	enemy_check_hit(object);
	enemy_remove_off_screen(object);
}

/* The balloon a descending goon hangs from: runs its state (setting up, carried, let go, rising). */
void goon_balloon(struct object *object, uint8_t state)
{
	switch (state)
	{
	case GOON_BALLOON_SET_UP:
		goon_balloon_set_up(object);
		return;
	case GOON_BALLOON_CARRIED:
		goon_balloon_carried(object);
		return;
	case GOON_BALLOON_LET_GO:
		goon_balloon_let_go(object);
		return;
	case GOON_BALLOON_RISE:
		goon_balloon_rise(object);
		return;
	}
	unreachable();
}

/* A goon hidden until the scroll brings it in, that then runs in onto the floor (stage 4). */
void goon_run_in(struct object *object, uint8_t state)
{
	switch (state)
	{
	case GOON_RUN_IN_SET_UP:
		goon_run_in_set_up(object);
		break;
	case GOON_RUN_IN_STEP:
		goon_run_in_step(object);
		break;
	case ENEMY_THINK:
		enemy_think(object);
		break;
	case ENEMY_ACT:
		enemy_attack(object);
		break;
	case ENEMY_REACT:
		enemy_hit_reaction(object);
		break;
	case ENEMY_CLIMB:
		enemy_climb(object);
		break;
	}
	enemy_check_hit(object);
	enemy_remove_off_screen(object);
}

/* A goon with a hat that waits for the scroll and jumps in (stage 4). */
void hat_goon_jump_in(struct object *object, uint8_t state)
{
	switch (state)
	{
	case HAT_GOON_JUMP_IN_SET_UP:
		hat_goon_jump_in_set_up(object);
		break;
	case HAT_GOON_JUMP_IN_STEP:
		hat_goon_jump_in_step(object);
		break;
	case ENEMY_THINK:
		enemy_think(object);
		break;
	case ENEMY_ACT:
		enemy_attack(object);
		break;
	case ENEMY_REACT:
		enemy_hit_reaction(object);
		break;
	case ENEMY_CLIMB:
		enemy_climb(object);
		break;
	}
	enemy_check_hit(object);
	enemy_remove_off_screen(object);
}

/* A goon with a hat waiting where the scroll brings it in, that then steps forward (stage 4). */
void hat_goon_waiting(struct object *object, uint8_t state)
{
	switch (state)
	{
	case HAT_GOON_WAITING_SET_UP:
		hat_goon_waiting_set_up(object);
		break;
	case HAT_GOON_WAITING_STEP:
		hat_goon_waiting_step(object);
		break;
	case ENEMY_THINK:
		enemy_think(object);
		break;
	case ENEMY_ACT:
		enemy_attack(object);
		break;
	case ENEMY_REACT:
		enemy_hit_reaction(object);
		break;
	case ENEMY_CLIMB:
		enemy_climb(object);
		break;
	}
	enemy_check_hit(object);
	enemy_remove_off_screen(object);
}

/* A goon hidden for a while that then comes in by a direction and a speed onto the floor. */
void goon_delayed(struct object *object, uint8_t state)
{
	switch (state)
	{
	case GOON_DELAYED_SET_UP:
		goon_delayed_set_up(object);
		break;
	case GOON_DELAYED_STEP:
		goon_delayed_step(object);
		break;
	case ENEMY_THINK:
		enemy_think(object);
		break;
	case ENEMY_ACT:
		enemy_attack(object);
		break;
	case ENEMY_REACT:
		enemy_hit_reaction(object);
		break;
	case ENEMY_CLIMB:
		enemy_climb(object);
		break;
	}
	enemy_check_hit(object);
	enemy_remove_off_screen(object);
}

/* A goon that waits for the scroll and drops down. */
void goon_drop(struct object *object, uint8_t state)
{
	switch (state)
	{
	case GOON_DROP_SET_UP:
		goon_drop_set_up(object);
		break;
	case GOON_DROP_STEP:
		goon_drop_step(object);
		break;
	case ENEMY_THINK:
		enemy_think(object);
		break;
	case ENEMY_ACT:
		enemy_attack(object);
		break;
	case ENEMY_REACT:
		enemy_hit_reaction(object);
		break;
	case ENEMY_CLIMB:
		enemy_climb(object);
		break;
	}
	enemy_check_hit(object);
	enemy_remove_off_screen(object);
}

/* A goon with an umbrella floating down into the cemetery (the cemetery of stage 3). */
void cemetery_umbrella_goon(struct object *object, uint8_t state)
{
	switch (state)
	{
	case CEMETERY_UMBRELLA_GOON_SET_UP:
		cemetery_umbrella_goon_set_up(object);
		break;
	case CEMETERY_UMBRELLA_GOON_FLOAT_DOWN:
		cemetery_umbrella_goon_float_down(object);
		break;
	case ENEMY_THINK:
		enemy_think(object);
		break;
	case ENEMY_ACT:
		enemy_attack(object);
		break;
	case ENEMY_REACT:
		enemy_react_with_pits(object);
		break;
	case ENEMY_CLIMB:
		enemy_climb(object);
		break;
	}
	enemy_check_hit(object);
	enemy_remove_off_screen(object);
}

/* A goon that grabs close but mostly keeps its distance further off (most stages). */
void goon_keeps_away(struct object *object, uint8_t state)
{
	switch (state)
	{
	case GOON_KEEPS_AWAY_START:
		goon_keeps_away_start(object);
		break;
	case ENEMY_THINK:
		enemy_think(object);
		break;
	case ENEMY_ACT:
		enemy_attack(object);
		break;
	case ENEMY_REACT:
		enemy_hit_reaction(object);
		break;
	case ENEMY_CLIMB:
		enemy_climb(object);
		break;
	}
	enemy_check_hit(object);
	enemy_remove_off_screen(object);
}

/* A goon with an umbrella floating down from above. */
void umbrella_goon_float_down(struct object *object, uint8_t state)
{
	switch (state)
	{
	case UMBRELLA_GOON_FLOAT_DOWN_SET_UP:
		umbrella_goon_float_down_set_up(object);
		break;
	case UMBRELLA_GOON_FLOAT_DOWN_STEP:
		umbrella_goon_float_down_step(object);
		break;
	case ENEMY_THINK:
		enemy_think(object);
		break;
	case ENEMY_ACT:
		enemy_attack(object);
		break;
	case ENEMY_REACT:
		enemy_hit_reaction(object);
		break;
	case ENEMY_CLIMB:
		enemy_climb(object);
		break;
	}
	enemy_check_hit(object);
	enemy_remove_off_screen(object);
}

/* A goon with a hat that runs across the screen once the scroll brings it in. */
void hat_goon_run_across(struct object *object, uint8_t state)
{
	switch (state)
	{
	case HAT_GOON_RUN_ACROSS_SET_UP:
		hat_goon_run_across_set_up(object);
		break;
	case HAT_GOON_RUN_ACROSS_STEP:
		hat_goon_run_across_step(object);
		break;
	case ENEMY_THINK:
		enemy_think(object);
		break;
	case ENEMY_ACT:
		enemy_attack(object);
		break;
	case ENEMY_REACT:
		enemy_hit_reaction(object);
		break;
	case ENEMY_CLIMB:
		enemy_climb(object);
		break;
	}
	enemy_check_hit(object);
	enemy_remove_off_screen(object);
}

/* A goon that strikes its entrance pose, steps onto the floor and takes up a shovel. */
void shovel_goon_step_out(struct object *object, uint8_t state)
{
	switch (state)
	{
	case SHOVEL_GOON_STEP_OUT_SET_UP:
		shovel_goon_step_out_set_up(object);
		break;
	case SHOVEL_GOON_STEP_OUT_STEP:
		shovel_goon_step_out_step(object);
		break;
	case ENEMY_THINK:
		enemy_think(object);
		break;
	case ENEMY_ACT:
		enemy_attack(object);
		break;
	case ENEMY_REACT:
		enemy_hit_reaction(object);
		break;
	case ENEMY_CLIMB:
		enemy_climb(object);
		break;
	}
	enemy_check_hit(object);
	enemy_remove_off_screen(object);
}

/* A goon that never grabs, which runs in toward its target for the frames its spawn gives, then fights. */
void goon_striker_rush_in(struct object *object, uint8_t state)
{
	switch (state)
	{
	case GOON_STRIKER_RUSH_IN_SET_UP:
		goon_striker_rush_in_set_up(object);
		break;
	case GOON_RUSH_IN_STEP:
		goon_rush_in_step(object);
		break;
	case ENEMY_THINK:
		enemy_think(object);
		break;
	case ENEMY_ACT:
		enemy_attack(object);
		break;
	case ENEMY_REACT:
		enemy_hit_reaction(object);
		break;
	case ENEMY_CLIMB:
		enemy_climb(object);
		break;
	}
	enemy_check_hit(object);
	enemy_remove_off_screen(object);
}

/* A goon with a hat: set up, then the enemies' states. */
void hat_goon(struct object *object, uint8_t state)
{
	switch (state)
	{
	case HAT_GOON_START:
		hat_goon_start(object);
		break;
	case ENEMY_THINK:
		enemy_think(object);
		break;
	case ENEMY_ACT:
		enemy_attack(object);
		break;
	case ENEMY_REACT:
		enemy_hit_reaction(object);
		break;
	case ENEMY_CLIMB:
		enemy_climb(object);
		break;
	}
	enemy_check_hit(object);
	enemy_remove_off_screen(object);
}

/* A goon with an umbrella: set up, then the enemies' states. */
void umbrella_goon(struct object *object, uint8_t state)
{
	switch (state)
	{
	case UMBRELLA_GOON_START:
		umbrella_goon_start(object);
		break;
	case ENEMY_THINK:
		enemy_think(object);
		break;
	case ENEMY_ACT:
		enemy_attack(object);
		break;
	case ENEMY_REACT:
		enemy_hit_reaction(object);
		break;
	case ENEMY_CLIMB:
		enemy_climb(object);
		break;
	}
	enemy_check_hit(object);
	enemy_remove_off_screen(object);
}

/* A goon with a shovel: set up, then the enemies' states. */
void shovel_goon(struct object *object, uint8_t state)
{
	switch (state)
	{
	case SHOVEL_GOON_START:
		shovel_goon_start(object);
		break;
	case ENEMY_THINK:
		enemy_think(object);
		break;
	case ENEMY_ACT:
		enemy_attack(object);
		break;
	case ENEMY_REACT:
		enemy_hit_reaction(object);
		break;
	case ENEMY_CLIMB:
		enemy_climb(object);
		break;
	}
	enemy_check_hit(object);
	enemy_remove_off_screen(object);
}

/* A goon with a hat that never throws it: backs off at mid range and walks up to strike from afar
   (stages 3 and 7). */
void hat_goon_brawler(struct object *object, uint8_t state)
{
	switch (state)
	{
	case HAT_GOON_BRAWLER_START:
		hat_goon_brawler_start(object);
		break;
	case ENEMY_THINK:
		enemy_think(object);
		break;
	case ENEMY_ACT:
		enemy_attack(object);
		break;
	case ENEMY_REACT:
		enemy_hit_reaction(object);
		break;
	case ENEMY_CLIMB:
		enemy_climb(object);
		break;
	}
	enemy_check_hit(object);
	enemy_remove_off_screen(object);
}

/* A goon that walks in from the left onto the floor and waits there. */
void goon_from_side(struct object *object, uint8_t state)
{
	switch (state)
	{
	case GOON_FROM_SIDE_SET_UP:
		goon_from_side_set_up(object);
		break;
	case GOON_FROM_SIDE_STEP:
		goon_from_side_step(object);
		break;
	case ENEMY_THINK:
		enemy_think(object);
		break;
	case ENEMY_ACT:
		enemy_attack(object);
		break;
	case ENEMY_REACT:
		enemy_hit_reaction(object);
		break;
	case ENEMY_CLIMB:
		enemy_climb(object);
		break;
	}
	enemy_check_hit(object);
	enemy_remove_off_screen(object);
}

/* A goon with a shovel that charges in swinging it for the frames its spawn gives, then fights. */
void shovel_goon_rush_in(struct object *object, uint8_t state)
{
	switch (state)
	{
	case SHOVEL_GOON_RUSH_IN_SET_UP:
		shovel_goon_rush_in_set_up(object);
		break;
	case SHOVEL_GOON_RUSH_IN_STEP:
		shovel_goon_rush_in_step(object);
		break;
	case ENEMY_THINK:
		enemy_think(object);
		break;
	case ENEMY_ACT:
		enemy_attack(object);
		break;
	case ENEMY_REACT:
		enemy_hit_reaction(object);
		break;
	case ENEMY_CLIMB:
		enemy_climb(object);
		break;
	}
	enemy_check_hit(object);
	enemy_remove_off_screen(object);
}

/* A goon with an umbrella that runs in toward its target for the frames its spawn gives, then fights. */
void umbrella_goon_rush_in(struct object *object, uint8_t state)
{
	switch (state)
	{
	case UMBRELLA_GOON_RUSH_IN_SET_UP:
		umbrella_goon_rush_in_set_up(object);
		break;
	case GOON_RUSH_IN_STEP:
		goon_rush_in_step(object);
		break;
	case ENEMY_THINK:
		enemy_think(object);
		break;
	case ENEMY_ACT:
		enemy_attack(object);
		break;
	case ENEMY_REACT:
		enemy_hit_reaction(object);
		break;
	case ENEMY_CLIMB:
		enemy_climb(object);
		break;
	}
	enemy_check_hit(object);
	enemy_remove_off_screen(object);
}

/* A goon that never grabs, which walks in from the left onto the floor. */
void goon_striker_from_side(struct object *object, uint8_t state)
{
	switch (state)
	{
	case GOON_STRIKER_FROM_SIDE_SET_UP:
		goon_striker_from_side_set_up(object);
		break;
	case GOON_FROM_SIDE_STEP:
		goon_from_side_step(object);
		break;
	case ENEMY_THINK:
		enemy_think(object);
		break;
	case ENEMY_ACT:
		enemy_attack(object);
		break;
	case ENEMY_REACT:
		enemy_hit_reaction(object);
		break;
	case ENEMY_CLIMB:
		enemy_climb(object);
		break;
	}
	enemy_check_hit(object);
	enemy_remove_off_screen(object);
}

/* Sets up a goon that looks like the hat goon, with the behaviour of the brawler. */
void hat_goon_brawler_set_up(struct object *object)
{
	goon_base_set_up(object);
	object->kind = KIND_GOON_WITH_HAT;
	object->behaviour = hat_goon_brawler_set_up_enemy_behaviour;
	object->attributes = (object->attributes & ~OBJECT_COLOUR) | OBJECT_OWN_COLOUR | 6;
}

/* Its set-up: weakened when its spawn says so, straight to choosing. */
void hat_goon_brawler_start(struct object *object)
{
	hat_goon_brawler_set_up(object);
	goon_weaken_if_marked(object);
	object->parameter = 0;
	object->state = ENEMY_THINK;
}

/* Sets up a plain goon: its retarget time and facing, counted among the stage's enemies (enemy_class),
   its nearest player and the distances to it. */
void goon_base_set_up(struct object *object)
{
	start_object_from_setup(object, goon_base_object_setup);
	object->retarget_time = 16;
	object->attributes |= OBJECT_FACES_LEFT;
	object->enemy_class = ENEMY_CLASS_GOON;
	enemy_look_at_target(object, enemy_target_nearest_player(object));
}

/* Sets up a goon that keeps its distance, standing. */
void goon_keeps_away_set_up(struct object *object)
{
	goon_base_set_up(object);
	object->behaviour = goon_keeps_away_set_up_enemy_behaviour;
	object->animation = ANIMATION_RESTART | 6;
}

/* Its set-up: weakened when its spawn says so, straight to choosing. */
void goon_keeps_away_start(struct object *object)
{
	goon_keeps_away_set_up(object);
	goon_weaken_if_marked(object);
	object->parameter = 0;
	object->state = ENEMY_THINK;
}

/* Sets up a goon that never grabs. */
void goon_striker_set_up(struct object *object)
{
	goon_base_set_up(object);
	object->behaviour = goon_striker_set_up_enemy_behaviour;
	object->attributes = (object->attributes & ~OBJECT_COLOUR) | OBJECT_OWN_COLOUR | 6;
}

/* Its set-up: weakened when its spawn says so, straight to choosing. */
void goon_striker_start(struct object *object)
{
	goon_striker_set_up(object);
	goon_weaken_if_marked(object);
	object->parameter = 0;
	object->state = ENEMY_THINK;
}

/* A goon whose spawn gave it a parameter other than 0 has 1 health. */
void goon_weaken_if_marked(struct object *object)
{
	if (object->parameter != 0)
		object->vitality = 1;
}

/* Sets up a goon that grabs at close range. */
void goon_close_grabber_set_up(struct object *object)
{
	goon_base_set_up(object);
	object->behaviour = goon_close_grabber_set_up_enemy_behaviour;
}

/* Its set-up: weakened when its spawn says so, straight to choosing. */
void goon_close_grabber_start(struct object *object)
{
	goon_close_grabber_set_up(object);
	goon_weaken_if_marked(object);
	object->parameter = 0;
	object->state = ENEMY_THINK;
}

/* Shows the balloon 60 pixels above its goon, moving with it. */
void goon_balloon_set_up(struct object *object)
{
	start_object_from_setup(object, goon_balloon_setup);
	object->flags = OBJECT_SHOWN;
	struct object *goon = object->parent;
	object->attributes = (object->attributes & ~OBJECT_PRIORITY) | (goon->attributes & OBJECT_PRIORITY);
	object->x_speed = goon->x_speed;
	object->z_speed = goon->z_speed;
	object->x = goon->x;
	object->y = goon->y;
	object->z = goon->z + 60;
	object->state++;
}

/* Carried: lets go when its goon is hurt; the goon also lets go of it on its own. */
void goon_balloon_carried(struct object *object)
{
	if (object->parent->state == ENEMY_REACT || (game_rules.later_fixes && object->parent->flags == OBJECT_FREE))
		object->state++;
}

/* Let go: starts rising. */
void goon_balloon_let_go(struct object *object)
{
	object->z_speed = PIXELS(1);
	object->state++;
}

/* The balloon rises faster and faster, until it is gone at 240 pixels high. */
void goon_balloon_rise(struct object *object)
{
	object->z_speed += PIXELS(1) / 64;
	if (object->z < 0 || object->z >= 240)
		object->flags = OBJECT_FREE;
}

/* Sets a goon coming down with its balloon for 104 frames, at the x and x speed goon_descent_starts
   gives; with no room for a balloon it goes straight to thinking. */
void goon_descent_set_up(struct object *object)
{
	enemy_goon_set_up(object);
	struct object *balloon = spawn_child_object(object, goon_descent_child);
	if (balloon == NULL)
	{
		object->timer = 0;
		object->parameter = 0;
		object->state = ENEMY_THINK;
		return;
	}
	object->goon_descent.balloon = balloon;
	object->animation = ANIMATION_RESTART | 48;
	object->timer = 104;
	const struct descent_start *descent_start = &goon_descent_starts[object->parameter];
	object->x = descent_start->x;
	object->x_speed = descent_start->x_speed;
	object->parameter = 0;
	object->flags = OBJECT_SHOWN | OBJECT_HITTABLE | OBJECT_IN_AIR;
	object->z_speed = -PIXELS(2);
	object->floor_z = 0;
	object->state++;
}

/* Its entrance: runs its step (action_step) and faces its target. */
void goon_descent_step(struct object *object)
{
	switch (object->action_step)
	{
	case GOON_DESCENT_FLOAT:
		goon_descent_float(object);
		break;
	case GOON_DESCENT_LAND:
		goon_descent_land(object);
		break;
	}
	enemy_face_target(object);
}

/* Comes down keeping the height of the floor under it; when its time is up it lets go of the balloon. */
void goon_descent_float(struct object *object)
{
	uint8_t cell = floor_at_offset(object, 0);

	object->floor_z = FLOOR_HEIGHT(cell);
	if (--object->timer == 0)
	{
		object->goon_descent.balloon->state = DESCENT_BALLOON_RELEASE;
		object->animation = ANIMATION_RESTART | 40;
		object->action_step++;
	}
	land_if_falling(object);
}

/* Falls with gravity; landing, takes its nearest player and goes to choosing. */
void goon_descent_land(struct object *object)
{
	if (!apply_gravity(object))
		return;
	goon_walk_at_nearest_player(object);
}

/* Sets up the goon with a hat that will run across, with its entrance hit box. */
void hat_goon_run_across_set_up(struct object *object)
{
	hat_goon_set_up(object);
	object->parameter = 0;
	object->state++;
	take_hit_box(object, hat_goon_entrance_box);
}

/* Its entrance: runs its step and takes the floor's priority and height under it. */
void hat_goon_run_across_step(struct object *object)
{
	switch (object->action_step)
	{
	case HAT_GOON_RUN_ACROSS_POSE:
		hat_goon_run_across_pose(object);
		break;
	case HAT_GOON_RUN_ACROSS_WAIT:
		hat_goon_run_across_wait(object);
		break;
	case HAT_GOON_RUN_ACROSS_RUN:
		hat_goon_run_across_run(object);
		break;
	case HAT_GOON_RUN_ACROSS_RUNNING:
		hat_goon_run_across_running();
		break;
	}
	goon_follow_floor(object);
}

/* Takes its entrance pose. */
void hat_goon_run_across_pose(struct object *object)
{
	object->animation = ANIMATION_RESTART | 34;
	object->action_step++;
}

/* Keeps its pose going until it is left of x 256. */
void hat_goon_run_across_wait(struct object *object)
{
	object->animation |= ANIMATION_RESTART;
	if (object->x < 256)
		object->action_step++;
}

/* At the end of the pose's animation, starts running right. */
void hat_goon_run_across_run(struct object *object)
{
	if (!(object->animation_flags & ANIMATION_ENDED))
	{
		hat_goon_run_across_running();
		return;
	}
	object->x_speed = PIXELS(2);
	object->animation = ANIMATION_RESTART | 16;
	object->action_step++;
	face_movement(object);
}

/* Step 3: keeps running until it leaves the screen. */
void hat_goon_run_across_running(void)
{
}

/* Its set-up: a goon with an umbrella that will run the frames its spawn gives. */
void umbrella_goon_rush_in_set_up(struct object *object)
{
	umbrella_goon_set_up(object);
	object->timer = object->parameter;
	object->parameter = 0;
	object->state++;
}

/* Sets up a goon with a shovel that will charge for the frames its spawn gives. */
void shovel_goon_rush_in_set_up(struct object *object)
{
	shovel_goon_set_up(object);
	object->animation = ANIMATION_RESTART | 36;
	object->timer = object->parameter;
	object->parameter = 0;
	object->state++;
}

/* Its entrance: runs its step and takes the floor's priority and height under it. */
void shovel_goon_rush_in_step(struct object *object)
{
	switch (object->action_step)
	{
	case SHOVEL_GOON_RUSH_IN_START:
		shovel_goon_rush_in_start(object);
		break;
	case SHOVEL_GOON_RUSH_IN_SWING:
		shovel_goon_rush_in_swing(object);
		break;
	}
	goon_follow_floor(object);
}

/* Step 0: runs toward its target. */
void shovel_goon_rush_in_start(struct object *object)
{
	object->x_speed = PIXELS(2);
	if (object->target_direction >= TURN / 4 && object->target_direction < (TURN * 3) / 4)
		object->x_speed = -object->x_speed;
	object->action_step++;
	enemy_face_target(object);
}

/* Runs with its shovel's hit box on one frame in four; when its time is up takes the hit box of its body
   and goes to thinking. */
void shovel_goon_rush_in_swing(struct object *object)
{
	if (--object->timer != 0)
	{
		if (object->timer & 3)
		{
			take_hit_box(object, goon_entrance_body_box);
			return;
		}
		take_hit_box(object, shovel_goon_rush_in_swing_box);
		return;
	}
	take_hit_box(object, goon_entrance_body_box);
	object->state = ENEMY_THINK;
	object->timer = 0;
}

/* Its set-up: a striker goon that will run the frames its spawn gives. */
void goon_striker_rush_in_set_up(struct object *object)
{
	goon_striker_set_up(object);
	object->timer = object->parameter;
	object->parameter = 0;
	object->state++;
}

/* Its set-up: a goon that will run the frames its spawn gives. */
void goon_rush_in_set_up(struct object *object)
{
	enemy_goon_set_up(object);
	object->timer = object->parameter;
	object->parameter = 0;
	object->state++;
}

/* The rush in: runs its step and takes the floor's priority and height under it. */
void goon_rush_in_step(struct object *object)
{
	switch (object->action_step)
	{
	case GOON_RUSH_IN_START:
		goon_rush_in_start(object);
		break;
	case GOON_RUSH_IN_RUN:
		goon_rush_in_run(object);
		break;
	}
	goon_follow_floor(object);
}

/* Starts running toward its target. */
void goon_rush_in_start(struct object *object)
{
	object->animation = ANIMATION_RESTART | 16;
	shovel_goon_rush_in_start(object);
}

/* Takes its nearest player for its target, walks at it and goes to choosing. */
void goon_walk_at_nearest_player(struct object *object)
{
	enemy_look_at_target(object, enemy_target_nearest_player(object));
	set_walk_speeds_from_direction(object, object->target_direction);
	enemy_face_target(object);
	object->state = ENEMY_THINK;
	object->timer = 0;
}

/* Step 1: after its time takes its nearest player and goes to choosing. */
void goon_rush_in_run(struct object *object)
{
	if (--object->timer != 0)
		return;
	goon_walk_at_nearest_player(object);
}

/* Shows a goon behind the layers' front, not to be hit yet, facing its nearest player. */
void goon_show_at_front(struct object *object)
{
	object->state++;
	object->animation = ANIMATION_RESTART | 3;
	object->flags = OBJECT_SHOWN;
	object->attributes = (object->attributes & ~OBJECT_PRIORITY) | OBJECT_PRIORITY_1;
	enemy_look_at_target(object, enemy_target_nearest_player(object));
	enemy_face_target(object);
}

/* A new goon: shown but not to be hit, drawn behind the layers' front, facing its nearest player. */
void goon_from_front_set_up(struct object *object)
{
	enemy_goon_set_up(object);
	goon_show_at_front(object);
}

/* Its entrance: runs its step. */
void goon_from_front_step(struct object *object)
{
	switch (object->action_step)
	{
	case GOON_FROM_FRONT_PLACE:
		goon_from_front_place(object);
		return;
	case GOON_FROM_FRONT_REACH_FLOOR:
		goon_from_front_reach_floor(object);
		return;
	case GOON_FROM_FRONT_WAIT:
		goon_from_front_wait(object);
		return;
	}
}

/* At the x goon_from_front_xs gives, in front of the floor (y 80), going toward the back at 1 pixel a
   frame. */
void goon_from_front_place(struct object *object)
{
	object->x = goon_from_front_xs[object->parameter];
	object->y = 80;
	object->y_speed = PIXELS(1);
	object->parameter = 0;
	object->action_step++;
}

/* Turns to its target every 8 frames. */
void goon_face_target_now_and_then(struct object *object)
{
	if (game.frame_count & 7)
		return;
	enemy_look_at_target(object, object->target);
	enemy_face_target(object);
}

/* Once there is floor under it, takes its height and can be hit, and walks on for 64 frames more. */
void goon_from_front_reach_floor(struct object *object)
{
	uint8_t cell = floor_at_offset(object, 0);

	if (!(cell & 0x80))
	{
		object->next_floor_cell = cell;
		object->floor_z = FLOOR_HEIGHT(cell);
		object->flags = OBJECT_SHOWN | OBJECT_HITTABLE;
		object->timer = 64;
		object->action_step++;
	}
	goon_face_target_now_and_then(object);
}

/* Walks on toward the back for those 64 frames, facing its target (checked every 8 frames), then goes to
   choosing. */
void goon_from_front_wait(struct object *object)
{
	if (--object->timer != 0)
	{
		goon_face_target_now_and_then(object);
		return;
	}
	object->state++;
}

/* A goon with a hat that waits, with the x the scroll must bring it in at, its attributes and its flags
   from waiting_hat_goon_starts. */
void hat_goon_waiting_set_up(struct object *object)
{
	hat_goon_set_up(object);
	object->animation = ANIMATION_RESTART | 55;
	const struct waiting_hat_goon_start *waiting_hat_goon_start = &waiting_hat_goon_starts[object->parameter & 0x7F];
	object->hat_goon_waiting.trigger_x = waiting_hat_goon_start->trigger_x;
	object->attributes = waiting_hat_goon_start->attributes;
	object->hat_goon_waiting.start_flags = (object->parameter & 0x80) | waiting_hat_goon_start->flags;
	object->parameter = 0;
	object->state++;
}

/* Its entrance: runs its step. */
void hat_goon_waiting_step(struct object *object)
{
	switch (object->action_step)
	{
	case HAT_GOON_WAITING_SHOW:
		hat_goon_waiting_show(object);
		return;
	case HAT_GOON_WAITING_FOR_SCROLL:
		hat_goon_waiting_for_scroll(object);
		return;
	case HAT_GOON_WAITING_STEP_FORWARD:
		hat_goon_waiting_step_forward(object);
		return;
	case HAT_GOON_WAITING_GOON_REACH_FLOOR_LEVEL:
		goon_reach_floor_level(object);
		return;
	case HAT_GOON_WAITING_GOON_ENTRANCE_END:
		goon_entrance_end(object);
		return;
	}
}

/* Shown at once when its start flags say so; unless they say otherwise, takes its entrance pose and hit
   box. */
void hat_goon_waiting_show(struct object *object)
{
	uint8_t start_flags = object->hat_goon_waiting.start_flags;

	if (start_flags & 0x80)
		object->flags = OBJECT_SHOWN;
	if (!(start_flags & 1))
	{
		take_hit_box(object, hat_goon_entrance_box);
		object->animation = ANIMATION_RESTART | 34;
	}
	object->action_step++;
}

/* Waits until the scroll brings it left of its x; if hit meanwhile, steps forward at once. */
void hat_goon_waiting_for_scroll(struct object *object)
{
	if (!(object->hat_goon_waiting.start_flags & 1))
		object->animation |= ANIMATION_RESTART;
	if (object->x < object->hat_goon_waiting.trigger_x)
		object->action_step++;
	if (object->flags & OBJECT_WAS_HIT)
	{
		object->animation = ANIMATION_RESTART | 32;
		object->action_step = HAT_GOON_WAITING_STEP_FORWARD;
	}
}

/* At the animation's end takes the hit box of its body and walks right and toward the front, onto the
   floor. */
void hat_goon_waiting_step_forward(struct object *object)
{
	if (!(object->animation_flags & ANIMATION_ENDED))
		return;
	take_hit_box(object, goon_entrance_body_box);
	object->animation = ANIMATION_RESTART | 17;
	object->x_speed = PIXELS(1);
	object->y_speed = -PIXELS(1);
	object->timer = 8;
	object->action_step++;
}

/* A hidden goon with its priority, the way it will walk, the x the scroll must bring it in at and its
   two waits from goon_walk_in_starts. */
void goon_walk_in_set_up(struct object *object)
{
	start_object_from_setup(object, goon_walk_in_setup);
	object->flags = OBJECT_IN_AIR;
	object->enemy_class = ENEMY_CLASS_GOON;
	const struct goon_walk_in_start *goon_walk_in_start = &goon_walk_in_starts[object->parameter & 0x7F];
	object->attributes = (object->attributes & ~OBJECT_PRIORITY) | (goon_walk_in_start->flags & OBJECT_PRIORITY);
	object->retarget_time = goon_walk_in_start->flags & 0x80;
	object->goon.trigger_x = goon_walk_in_start->trigger_x * 16;
	if (object->goon.trigger_x >= 256)
		object->attributes |= OBJECT_FACES_LEFT;
	else
		object->attributes &= ~OBJECT_FACES_LEFT;
	object->goon.entrance_wait = goon_walk_in_start->wait;
	object->timer = goon_walk_in_start->floor_wait;
	object->parameter = 0;
	object->state++;
}

/* Its entrance: runs its step. */
void goon_walk_in_step(struct object *object)
{
	switch (object->action_step)
	{
	case GOON_WALK_IN_WAIT_FOR_SCROLL:
		goon_walk_in_wait_for_scroll(object);
		return;
	case GOON_WALK_IN_GO:
		goon_walk_in_go(object);
		return;
	case GOON_REACH_FLOOR_LEVEL:
		goon_reach_floor_level(object);
		return;
	case GOON_ENTRANCE_END:
		goon_entrance_end(object);
		return;
	}
}

/* Step 0: shown once the scroll brings it left of its x. */
void goon_walk_in_wait_for_scroll(struct object *object)
{
	if (object->x < object->goon.trigger_x)
	{
		object->flags = OBJECT_SHOWN;
		object->action_step++;
	}
}

/* After its wait takes its nearest player and walks in at a slant, the way its start says. */
void goon_walk_in_go(struct object *object)
{
	if (--object->goon.entrance_wait != 0)
		return;
	enemy_look_at_target(object, enemy_target_nearest_player(object));
	uint8_t angle;
	if (!(object->retarget_time & 0x80))
		angle = TURN / 8;
	else
		angle = (TURN * 7) / 8;
	set_speeds_from_direction(object, angle, WALK_HALF_PIXELS(4));
	object->action_step++;
}

/* Takes the cell, the priority and the height of the floor it has reached and goes on. */
void goon_take_floor(struct object *object, uint8_t floor_value)
{
	object->next_floor_cell = floor_value;
	object->attributes = (object->attributes & ~OBJECT_PRIORITY) | (floor_value & OBJECT_PRIORITY);
	object->floor_z = FLOOR_HEIGHT(floor_value);
	object->action_step++;
}

/* An entrance's step: once over floor at height 0, takes its floor cell, priority and height and goes
   on. */
void goon_reach_floor_level(struct object *object)
{
	uint8_t cell = floor_at_offset(object, 0);

	if (!(cell & 0x80) && !(cell & 0xF))
		goon_take_floor(object, cell);
}

/* An entrance's last step: after its wait can be hit, stops and goes to choosing. */
void goon_entrance_end(struct object *object)
{
	if (--object->timer == 0)
	{
		object->flags = OBJECT_SHOWN | OBJECT_HITTABLE;
		object->x_speed = 0;
		object->y_speed = 0;
		object->state++;
	}
}

/* A hidden goon with its wait, its wait on the floor, and the direction and speed it will come in by
   from delayed_goon_starts. */
void goon_delayed_set_up(struct object *object)
{
	enemy_goon_set_up(object);
	object->state++;
	object->animation = ANIMATION_RESTART | 2;
	object->attributes = (object->attributes & ~OBJECT_PRIORITY) | OBJECT_PRIORITY_2;
	object->flags = OBJECT_IN_AIR;
	const struct delayed_start *delayed_start = &delayed_goon_starts[object->parameter];
	object->goon_delayed.entrance_wait = delayed_start->wait;
	object->timer = delayed_start->floor_wait;
	object->goon_delayed.direction = delayed_start->direction;
	object->goon_delayed.speed = delayed_start->speed;
	object->parameter = 0;
}

/* Its entrance: runs its step. */
void goon_delayed_step(struct object *object)
{
	switch (object->action_step)
	{
	case GOON_DELAYED_START:
		goon_delayed_start(object);
		return;
	case GOON_DELAYED_REACH_FLOOR_LEVEL:
		goon_reach_floor_level(object);
		return;
	case GOON_DELAYED_ENTRANCE_END:
		goon_entrance_end(object);
		return;
	}
}

/* Step 0: after its wait shown, moving by its direction and speed. */
void goon_delayed_start(struct object *object)
{
	if (--object->goon_delayed.entrance_wait != 0)
		return;
	object->flags = OBJECT_SHOWN;
	set_speeds_from_direction(object, object->goon_delayed.direction, object->goon_delayed.speed);
	object->action_step++;
}

/* Sets up a shovel goon that still looks like the plain goon, hidden, with its entrance pose's wait and
   attributes from goon_entrances. */
void shovel_goon_step_out_set_up(struct object *object)
{
	shovel_goon_set_up(object);
	object->kind = KIND_GOON;
	object->animation = ANIMATION_RESTART | 34;
	object->flags = OBJECT_IN_AIR;
	object->enemy_class++;
	object->shovel_goon.entrance_wait = goon_entrances[object->parameter].wait;
	object->attributes = goon_entrances[object->parameter].attributes;
	object->timer = 8;
	object->parameter = 0;
	object->state++;
}

/* Its entrance: runs its step. */
void shovel_goon_step_out_step(struct object *object)
{
	switch (object->action_step)
	{
	case SHOVEL_GOON_STEP_OUT_SHOW:
		shovel_goon_step_out_show(object);
		return;
	case SHOVEL_GOON_STEP_OUT_WALK:
		shovel_goon_step_out_walk(object);
		return;
	case GOON_REACH_FLOOR_LEVEL:
		goon_reach_floor_level(object);
		return;
	case SHOVEL_GOON_STEP_OUT_PAUSE:
		shovel_goon_step_out_pause(object);
		return;
	case SHOVEL_GOON_STEP_OUT_ARM:
		shovel_goon_step_out_arm(object);
		return;
	}
}

/* Step 0: takes its nearest player and is shown, its animation started again. */
void shovel_goon_step_out_show(struct object *object)
{
	enemy_target_nearest_player(object);
	object->flags = OBJECT_SHOWN;
	object->animation |= ANIMATION_RESTART;
	object->action_step++;
}

/* After its wait walks right and toward the front. */
void shovel_goon_step_out_walk(struct object *object)
{
	if (--object->shovel_goon.entrance_wait == 0)
	{
		object->x_speed = PIXELS(1) / 2;
		object->y_speed = -PIXELS(1) / 2;
		object->action_step++;
	}
}

/* Step 3: a wait of 4 frames once on the floor. */
void shovel_goon_step_out_pause(struct object *object)
{
	object->timer = 4;
	object->action_step++;
}

/* After its wait takes up the shovel, can be hit, stops and goes on to its next state. */
void shovel_goon_step_out_arm(struct object *object)
{
	if (--object->timer == 0)
	{
		object->kind = KIND_GOON_WITH_SHOVEL;
		object->flags = OBJECT_SHOWN | OBJECT_HITTABLE;
		object->x_speed = 0;
		object->y_speed = 0;
		object->state++;
	}
}

/* Its set-up: a goon with a hat in its entrance pose. */
void hat_goon_step_out_set_up(struct object *object)
{
	hat_goon_set_up(object);
	goon_take_entrance_pose(object);
}

/* Its set-up: a goon in its entrance pose. */
void goon_step_out_set_up(struct object *object)
{
	enemy_goon_set_up(object);
	goon_take_entrance_pose(object);
}

/* Shown with the wait and sprite attributes goon_entrances gives by its parameter, then goes on to its
   entrance. */
void goon_take_entrance_pose(struct object *object)
{
	object->flags = OBJECT_SHOWN;
	object->animation = ANIMATION_RESTART | 17;
	object->goon.entrance_wait = goon_entrances[object->parameter & 0x7F].wait;
	object->attributes = goon_entrances[object->parameter & 0x7F].attributes;
	object->timer = 8;
	object->state++;
}

/* Takes the priority and the height of the floor under it, where there is floor. */
void goon_follow_floor(struct object *object)
{
	uint8_t cell = floor_at_offset(object, 0);

	if (!(cell & 0x80))
	{
		object->attributes = (object->attributes & ~OBJECT_PRIORITY) | (cell & OBJECT_PRIORITY);
		object->floor_z = FLOOR_HEIGHT(cell);
	}
}

/* Its entrance: runs its step. */
void goon_step_out_step(struct object *object)
{
	switch (object->action_step)
	{
	case GOON_STEP_OUT_CHECK:
		goon_step_out_check(object);
		return;
	case GOON_STEP_OUT_POSE:
		goon_step_out_pose(object);
		return;
	case GOON_STEP_OUT_POSE_END:
		goon_step_out_pose_end(object);
		return;
	case GOON_STEP_OUT_WALK_FORWARD_START:
		goon_walk_forward_start(object);
		return;
	case GOON_STEP_OUT_REACH_FLOOR_LEVEL:
		goon_reach_floor_level(object);
		return;
	case GOON_STEP_OUT_ENTRANCE_END:
		goon_entrance_end(object);
		return;
	}
}

/* First step: with 128 added to its parameter (the police car's doors) it strikes the pose, else it goes
   straight to walking toward the front. */
void goon_step_out_check(struct object *object)
{
	if (!(object->parameter & 0x80))
	{
		object->action_step = GOON_STEP_OUT_WALK_FORWARD_START;
		return;
	}
	object->action_step++;
}

/* After its wait, strikes its entrance pose. */
void goon_step_out_pose(struct object *object)
{
	if (--object->goon.entrance_wait == 0)
	{
		object->animation = ANIMATION_RESTART | 49;
		object->action_step++;
	}
}

/* At the end of the pose's animation, goes back to how it stood before. */
void goon_step_out_pose_end(struct object *object)
{
	if (object->animation_flags & ANIMATION_ENDED)
	{
		object->goon.entrance_wait = 1;
		object->animation = ANIMATION_RESTART | 17;
		object->action_step++;
	}
}

/* After its wait walks toward the front, down the screen. */
void goon_walk_forward_start(struct object *object)
{
	if (--object->goon.entrance_wait == 0)
	{
		object->parameter = 0;
		object->y_speed = -PIXELS(1);
		object->action_step++;
	}
}

/* Its entrance: runs its step. */
void goon_walk_forward_step(struct object *object)
{
	switch (object->action_step)
	{
	case GOON_WALK_FORWARD_SHOW:
		goon_walk_forward_show(object);
		return;
	case GOON_WALK_FORWARD_START:
		goon_walk_forward_start(object);
		return;
	case GOON_WALK_FORWARD_REACH_FLOOR:
		goon_walk_forward_reach_floor(object);
		return;
	case GOON_ENTRANCE_END:
		goon_entrance_end(object);
		return;
	}
}

/* Shown, behind the layers' front. */
void goon_walk_forward_show(struct object *object)
{
	object->flags = OBJECT_SHOWN;
	object->attributes = OBJECT_PRIORITY_1;
	object->action_step++;
}

/* Step 2: once over floor, takes its floor cell, priority and height and goes on. */
void goon_walk_forward_reach_floor(struct object *object)
{
	uint8_t cell = floor_at_offset(object, 0);

	if (!(cell & 0x80))
		goon_take_floor(object, cell);
}

/* Its set-up: a striker goon entering from the side. */
void goon_striker_from_side_set_up(struct object *object)
{
	goon_striker_set_up(object);
	goon_from_side_place(object);
}

/* Its set-up: a goon entering from the side. */
void goon_from_side_set_up(struct object *object)
{
	enemy_goon_set_up(object);
	goon_from_side_place(object);
}

/* Shown with the sprite attributes and the wait on the floor goon_side_entries gives, 1 health with 128
   added to its parameter, its nearest player as its target; then its entrance. */
void goon_from_side_place(struct object *object)
{
	object->flags = OBJECT_SHOWN;
	object->floor_z = 0;
	const struct goon_side_entry *goon_side_entry = &goon_side_entries[object->parameter & 0x7F];
	object->attributes = (object->attributes & ~(OBJECT_FACES_LEFT | OBJECT_PRIORITY)) | goon_side_entry->attributes;
	object->timer = goon_side_entry->floor_wait;
	if (object->parameter & 0x80)
		object->vitality = 1;
	enemy_target_nearest_player(object);
	object->parameter = 0;
	object->state++;
}

/* Its entrance: runs its step. */
void goon_from_side_step(struct object *object)
{
	switch (object->action_step)
	{
	case GOON_FROM_SIDE_WALK:
		goon_from_side_walk(object);
		return;
	case GOON_REACH_FLOOR:
		goon_reach_floor(object);
		return;
	case GOON_WAIT_ON_FLOOR:
		goon_wait_on_floor(object);
		return;
	}
}

/* Starts walking right. */
void goon_from_side_walk(struct object *object)
{
	enemy_target_nearest_player(object);
	object->x_speed = PIXELS(1);
	object->animation = ANIMATION_RESTART | 1;
	object->action_step++;
}

/* Its set-up: a hidden goon, not counted among the stage's enemies yet, with the x the scroll must bring
   it in at and its wait on the floor from goon_run_in_starts; 1 health when its parameter is even. */
void goon_run_in_set_up(struct object *object)
{
	enemy_goon_set_up(object);
	object->flags = OBJECT_HIDDEN;
	object->floor_z = 0;
	if (!(object->parameter & 1))
		object->vitality = 1;
	const struct goon_run_in_start *goon_run_in_start = &goon_run_in_starts[object->parameter];
	object->goon.trigger_x = goon_run_in_start->trigger_x * 16;
	object->timer = goon_run_in_start->floor_wait;
	object->attributes = (object->attributes & ~(OBJECT_FACES_LEFT | OBJECT_PRIORITY)) | OBJECT_PRIORITY_2;
	object->enemy_class = -1;
	object->entrance_pending = 0xFF;
	object->parameter = 0;
	object->state++;
}

/* Its entrance: runs its step. */
void goon_run_in_step(struct object *object)
{
	switch (object->action_step)
	{
	case GOON_RUN_IN_GO:
		goon_run_in_go(object);
		return;
	case GOON_REACH_FLOOR:
		goon_reach_floor(object);
		return;
	case GOON_WAIT_ON_FLOOR:
		goon_wait_on_floor(object);
		return;
	}
}

/* Once the scroll brings it left of its x, it is counted among the enemies, shown and starts running
   right. */
void goon_run_in_go(struct object *object)
{
	if (object->goon.trigger_x <= object->x)
		return;
	object->enemy_class = ENEMY_CLASS_GOON;
	object->entrance_pending = 0;
	object->flags = OBJECT_SHOWN;
	enemy_target_nearest_player(object);
	object->x_speed = PIXELS(2);
	object->animation = ANIMATION_RESTART | 2;
	object->action_step++;
}

/* An entrance's step: once over floor, can be hit, behind the layers' front, and goes on. */
void goon_reach_floor(struct object *object)
{
	if (!(floor_at_offset(object, 0) & 0x80))
	{
		object->flags = OBJECT_SHOWN | OBJECT_HITTABLE;
		object->attributes = (object->attributes & ~OBJECT_PRIORITY) | OBJECT_PRIORITY_1;
		object->action_step++;
	}
}

/* An entrance's last step: stops after its wait on the floor and goes to choosing. */
void goon_wait_on_floor(struct object *object)
{
	if (--object->timer == 0)
	{
		object->x_speed = 0;
		object->state++;
	}
}

/* A hidden goon with a hat, with the x the scroll must bring it in at and its wait from
   hat_goon_jump_in_starts. */
void hat_goon_jump_in_set_up(struct object *object)
{
	hat_goon_set_up(object);
	object->animation = ANIMATION_RESTART | 34;
	object->attributes = (object->attributes & ~OBJECT_PRIORITY) | OBJECT_PRIORITY_2;
	object->flags = OBJECT_IN_AIR;
	object->entrance_pending++;
	object->enemy_class++;
	const struct hat_goon_jump_in_start *hat_goon_jump_in_start = &hat_goon_jump_in_starts[object->parameter];
	object->hat_goon.trigger_x = hat_goon_jump_in_start->trigger_x;
	object->hat_goon.entrance_wait = hat_goon_jump_in_start->wait;
	object->parameter = 0;
	object->state++;
}

/* Its entrance: runs its step. */
void hat_goon_jump_in_step(struct object *object)
{
	switch (object->action_step)
	{
	case GOON_WAIT_FOR_SCROLL:
		goon_wait_for_scroll(object);
		return;
	case HAT_GOON_JUMP_IN_SHOW:
		hat_goon_jump_in_show(object);
		return;
	case HAT_GOON_JUMP_IN_LEAP:
		hat_goon_jump_in_leap(object);
		return;
	case HAT_GOON_JUMP_IN_FLY:
		hat_goon_jump_in_fly(object);
		return;
	case HAT_GOON_JUMP_IN_GOON_STOP_AND_FALL:
		goon_stop_and_fall(object);
		return;
	case HAT_GOON_JUMP_IN_GOON_FALL_TO_FLOOR:
		goon_fall_to_floor(object);
		return;
	}
}

/* An entrance's step: waits until the scroll brings it left of its x. */
void goon_wait_for_scroll(struct object *object)
{
	if (object->x < object->goon.trigger_x)
		object->action_step++;
}

/* After its wait it is shown. */
void hat_goon_jump_in_show(struct object *object)
{
	if (--object->hat_goon.entrance_wait == 0)
	{
		object->entrance_pending = 0;
		object->animation = ANIMATION_RESTART | 34;
		object->flags = OBJECT_SHOWN | OBJECT_IN_AIR;
		object->action_step++;
	}
}

/* At the animation's end leaps high, its target the nearest player. */
void hat_goon_jump_in_leap(struct object *object)
{
	if (!(object->animation_flags & ANIMATION_ENDED))
		return;
	object->z_speed = PIXELS(9);
	object->animation = ANIMATION_RESTART | 4;
	enemy_look_at_target(object, enemy_target_nearest_player(object));
	object->action_step++;
}

/* Flies toward the front until it is over floor lower than itself, then takes that floor's height and
   priority. */
void hat_goon_jump_in_fly(struct object *object)
{
	object->y_speed = -PIXELS(2);
	uint8_t priority_bits = floor_ahead(object);
	if (priority_bits & 0x80)
	{
		goon_fall_to_floor(object);
		return;
	}
	uint8_t z = FLOOR_HEIGHT(priority_bits);
	uint16_t height = object->z;
	if (height <= z)
	{
		goon_stop_and_fall(object);
		return;
	}
	object->floor_z = z;
	priority_bits &= OBJECT_PRIORITY;
	object->attributes = (object->attributes & ~OBJECT_PRIORITY) | priority_bits;
	object->action_step++;
}

/* Stops moving up or down the screen and falls (goon_fall_to_floor). */
void goon_stop_and_fall(struct object *object)
{
	object->y_speed = 0;
	goon_fall_to_floor(object);
}

/* Falls with gravity; landing, stops, can be hit and goes to choosing. */
void goon_fall_to_floor(struct object *object)
{
	if (apply_gravity(object))
	{
		object->x_speed = 0;
		object->flags = OBJECT_SHOWN | OBJECT_HITTABLE;
		object->state++;
	}
}

/* Its set-up: a goon with the floor's height under it and the x the scroll must bring it in at from
   goon_drop_xs. */
void goon_drop_set_up(struct object *object)
{
	enemy_goon_set_up(object);
	object->floor_z = FLOOR_HEIGHT(floor_at_offset(object, 0));
	object->flags = OBJECT_SHOWN;
	object->enemy_class++;
	object->goon.trigger_x = goon_drop_xs[object->parameter & 0x7F];
	object->parameter = 0;
	object->state++;
}

/* Its entrance: runs its step. */
void goon_drop_step(struct object *object)
{
	switch (object->action_step)
	{
	case GOON_WAIT_FOR_SCROLL:
		goon_wait_for_scroll(object);
		return;
	case GOON_DROP_SHOW:
		goon_drop_show(object);
		return;
	case GOON_DROP_STOP_AND_FALL:
		goon_stop_and_fall(object);
		return;
	case GOON_DROP_FALL_TO_FLOOR:
		goon_fall_to_floor(object);
		return;
	}
}

/* Shown, takes its nearest player and the distances to it, then falls. */
void goon_drop_show(struct object *object)
{
	object->flags = OBJECT_SHOWN | OBJECT_HITTABLE | OBJECT_IN_AIR;
	enemy_look_at_target(object, enemy_target_nearest_player(object));
	object->action_step++;
}

/* A goon with an umbrella at the x umbrella_goon_xs gives, with the floor's height and priority under
   it. */
void umbrella_goon_float_down_set_up(struct object *object)
{
	umbrella_goon_set_up(object);
	object->animation = ANIMATION_RESTART | 33;
	object->flags = OBJECT_SHOWN | OBJECT_HITTABLE | OBJECT_IN_AIR;
	object->enemy_class = ENEMY_CLASS_GOON;
	object->x = umbrella_goon_xs[object->parameter];
	uint8_t cell = floor_at_offset(object, 0);
	object->floor_z = FLOOR_HEIGHT(cell);
	object->attributes = (object->attributes & ~OBJECT_PRIORITY) | (cell & OBJECT_PRIORITY);
	object->timer = 1;
	object->parameter = 0;
	object->state++;
}

/* Its entrance: runs its step. */
void umbrella_goon_float_down_step(struct object *object)
{
	switch (object->action_step)
	{
	case UMBRELLA_GOON_FLOAT_DOWN_FACE:
		umbrella_goon_float_down_face(object);
		return;
	case UMBRELLA_GOON_FLOAT_DOWN_FALL:
		umbrella_goon_float_down_fall(object);
		return;
	case UMBRELLA_GOON_FLOAT_DOWN_LAND:
		umbrella_goon_float_down_land(object);
		return;
	}
}

/* Step 0: after a frame faces its nearest player. */
void umbrella_goon_float_down_face(struct object *object)
{
	if (--object->timer != 0)
		return;
	object->action_step++;
	enemy_look_at_target(object, enemy_target_nearest_player(object));
	enemy_face_target(object);
}

/* Floats down under a sixth of the gravity; on landing plays its next animation. */
void umbrella_goon_float_down_fall(struct object *object)
{
	object->z_speed -= PIXELS(1) / 16;
	if (land_if_falling(object))
	{
		object->animation = ANIMATION_RESTART | 34;
		object->action_step++;
	}
}

/* Step 2: goes to choosing. */
void umbrella_goon_float_down_land(struct object *object)
{
	object->state++;
}

/* Sets up a goon that throws bombs, with its behaviour, its nearest player and the distances to it. */
void bomb_goon_set_up(struct object *object)
{
	start_object_from_setup(object, bomb_goon_setup);
	object->attributes |= OBJECT_FACES_LEFT;
	object->enemy_class = ENEMY_CLASS_GOON;
	enemy_look_at_target(object, enemy_target_nearest_player(object));
	object->behaviour = bomb_goon_set_up_enemy_behaviour;
	object->retarget_time = 16;
}

/* Its set-up: weakened when its spawn says so, straight to choosing. */
void bomb_goon_start(struct object *object)
{
	bomb_goon_set_up(object);
	if (object->parameter != 0)
		object->vitality = 1;
	object->parameter = 0;
	object->state = ENEMY_THINK;
}

/* Sets up a goon with a hat, which throws it from afar. */
void hat_goon_set_up(struct object *object)
{
	start_object_from_setup(object, hat_goon_setup);
	object->attributes |= OBJECT_FACES_LEFT;
	object->enemy_class = ENEMY_CLASS_GOON;
	enemy_look_at_target(object, enemy_target_nearest_player(object));
	object->behaviour = hat_goon_set_up_enemy_behaviour;
	object->retarget_time = 16;
}

/* Its set-up: weakened when its spawn says so, straight to choosing. */
void hat_goon_start(struct object *object)
{
	hat_goon_set_up(object);
	if (object->parameter != 0)
		object->vitality = 1;
	object->parameter = 0;
	object->state = ENEMY_THINK;
}

/* Sets the sprite attributes of the goons with an umbrella or a shovel: their own colour, number 6,
   their priority and facing kept. */
void goon_set_armed_attributes(struct object *object)
{
	object->attributes = (object->attributes & (OBJECT_FACES_LEFT | OBJECT_PRIORITY)) | OBJECT_OWN_COLOUR | 6;
}

/* Sets up what the goons with something in their hands share: their look, facing left, and their nearest
   player. */
static void goon_set_up_armed(struct object *object)
{
	goon_set_armed_attributes(object);
	object->attributes |= OBJECT_FACES_LEFT;
	object->enemy_class = ENEMY_CLASS_GOON;
	enemy_look_at_target(object, enemy_target_nearest_player(object));
}

/* Sets up a goon with an umbrella, with its behaviour and its nearest player. */
void umbrella_goon_set_up(struct object *object)
{
	start_object_from_setup(object, umbrella_goon_setup);
	goon_set_up_armed(object);
	object->behaviour = umbrella_goon_set_up_enemy_behaviour;
	object->retarget_time = 16;
}

/* Its set-up: weakened when its spawn says so, straight to choosing. */
void umbrella_goon_start(struct object *object)
{
	umbrella_goon_set_up(object);
	if (object->parameter != 0)
		object->vitality = 1;
	object->parameter = 0;
	object->state = ENEMY_THINK;
}

/* Sets up a goon with a shovel, with its behaviour and its nearest player. */
void shovel_goon_set_up(struct object *object)
{
	start_object_from_setup(object, shovel_goon_setup);
	goon_set_up_armed(object);
	object->behaviour = shovel_goon_set_up_enemy_behaviour;
	object->retarget_time = 16;
}

/* Its set-up: weakened when its spawn says so, straight to choosing. */
void shovel_goon_start(struct object *object)
{
	shovel_goon_set_up(object);
	if (object->parameter != 0)
		object->vitality = 1;
	object->parameter = 0;
	object->state = ENEMY_THINK;
}

/* A goon with 1 health that runs in toward the middle for the frames its spawn gives. */
void goon_bomb_run_in_set_up(struct object *object)
{
	enemy_goon_set_up(object);
	object->vitality = 1;
	object->animation = ANIMATION_RESTART | 51;
	object->timer = object->parameter;
	object->retarget_time = 16;
	object->parameter = 0;
	object->state++;
	object->x_speed = PIXELS(2);
	if (object->x >= 224)
		object->x_speed = -object->x_speed;
	face_movement(object);
}

/* Its entrance: runs its step. */
void goon_bomb_run_in_step(struct object *object)
{
	switch (object->action_step)
	{
	case GOON_BOMB_RUN_IN_STOP:
		goon_bomb_run_in_stop(object);
		return;
	case GOON_BOMB_RUN_IN_THROW:
		goon_bomb_run_in_throw(object);
		return;
	case GOON_BOMB_RUN_IN_END:
		goon_bomb_run_in_end(object);
		return;
	}
}

/* Once the goon's run time is up, it stops, turns to face its nearest player and goes to its next step. */
void goon_bomb_run_in_stop(struct object *object)
{
	if (--object->timer != 0)
		return;
	object->x_speed = 0;
	object->animation = ANIMATION_RESTART | 41;
	object->action_step++;
	enemy_look_at_target(object, enemy_target_nearest_player(object));
	face_target(object);
}

/* Step 1: at the animation's event throws a bomb. */
void goon_bomb_run_in_throw(struct object *object)
{
	if (!(object->animation_flags & ANIMATION_MARK))
		return;
	spawn_list_2_child(object, goon_bomb_run_in_throw_child);
	object->action_step++;
}

/* Step 2: at the animation's end goes to choosing. */
void goon_bomb_run_in_end(struct object *object)
{
	if (object->animation_flags & ANIMATION_ENDED)
		object->state++;
}

/* Its set-up: a striker goon at its place, running in. */
void goon_striker_jump_in_set_up(struct object *object)
{
	goon_jump_in_place(object);
	goon_striker_set_up(object);
	goon_jump_in_run(object);
}

/* Puts it at the x goon_jump_in_xs gives by its parameter, with 1 health when the parameter has 128
   added. */
void goon_jump_in_place(struct object *object)
{
	object->x = goon_jump_in_xs[object->parameter & 0x7F];
	if (object->parameter & 0x80)
		object->vitality = 1;
	object->parameter = 0;
}

/* Its set-up: a goon at its place, running in. */
void goon_jump_in_set_up(struct object *object)
{
	goon_jump_in_place(object);
	enemy_goon_set_up(object);
	goon_jump_in_run(object);
}

/* Shows a goon running toward the middle, riding the cemetery's ground. */
void goon_run_over_cemetery(struct object *object)
{
	object->animation = ANIMATION_RESTART | 16;
	object->x_speed = PIXELS(2);
	if (object->x >= 224)
		object->x_speed = -object->x_speed;
	object->state++;
	face_movement(object);
	object->z_speed = game.cemetery_scroll_speed;
}

/* The goon is shown running toward the middle at 2 pixels a frame, riding the cemetery's scrolling
   ground, and goes on to its entrance. */
void goon_jump_in_run(struct object *object)
{
	object->flags = OBJECT_SHOWN;
	object->attributes = (object->attributes & ~OBJECT_PRIORITY) | OBJECT_PRIORITY_2;
	goon_run_over_cemetery(object);
}

/* Its entrance: runs its step. */
void goon_jump_in_step(struct object *object)
{
	switch (object->action_step)
	{
	case GOON_JUMP_IN_LEAP:
		goon_jump_in_leap(object);
		return;
	case GOON_JUMP_IN_LAND:
		goon_jump_in_land(object);
		return;
	}
}

/* Leaps up at 4 pixels a frame with the jump animation and goes on to its next step. */
void goon_start_leap(struct object *object)
{
	object->z_speed = PIXELS(4);
	object->flags = OBJECT_SHOWN | OBJECT_IN_AIR;
	object->animation = ANIMATION_RESTART | 4;
	object->action_step++;
}

/* First step of the goon's entrance: it rides the ground until there is floor in front of it, then leaps
   up onto it. */
void goon_jump_in_leap(struct object *object)
{
	object->floor_cell = floor_ahead_x(object);
	if (object->floor_cell & 0x80)
	{
		object->z_speed = game.cemetery_scroll_speed;
		return;
	}
	object->floor_z = FLOOR_HEIGHT(object->floor_cell);
	object->attributes = (object->attributes & ~OBJECT_PRIORITY) | OBJECT_PRIORITY_1;
	goon_start_leap(object);
}

/* Step 1: falls with gravity; landing, can be hit, takes its nearest player and goes to choosing. */
void goon_jump_in_land(struct object *object)
{
	if (!apply_gravity(object))
		return;
	object->flags = OBJECT_SHOWN | OBJECT_HITTABLE;
	enemy_target_nearest_player(object);
	object->state = ENEMY_THINK;
}

/* Starts a goon under the cemetery's floor, facing the middle, riding its ground. */
void goon_start_under_cemetery(struct object *object)
{
	object->attributes = OBJECT_PRIORITY_2;
	object->animation = ANIMATION_RESTART | 6;
	object->floor_z = 0;
	if (object->x >= 224)
		object->attributes |= OBJECT_FACES_LEFT;
	object->z_speed = game.cemetery_scroll_speed;
	object->state++;
}

/* Sets up a goon that comes from below: at its x from goon_from_below_xs, 128 pixels under the floor,
   with its entrance hit box, riding the cemetery's ground. */
void goon_from_below_set_up(struct object *object)
{
	object->x = goon_from_below_xs[object->parameter];
	object->parameter = 0;
	object->z = -128;
	enemy_goon_set_up(object);
	take_hit_box(object, goon_from_below_entrance_box);
	goon_start_under_cemetery(object);
}

/* Its entrance: runs its step. */
void goon_from_below_step(struct object *object)
{
	switch (object->action_step)
	{
	case GOON_FROM_BELOW_LEAP:
		goon_from_below_leap(object);
		return;
	case GOON_FROM_BELOW_LAND:
		goon_from_below_land(object);
		return;
	}
}

/* Rides the ground until the goon is up through the floor, then it leaps out forwards. */
void goon_from_below_leap(struct object *object)
{
	if (object->z < 0)
	{
		object->z_speed = game.cemetery_scroll_speed;
		return;
	}
	object->attributes = (object->attributes & ~OBJECT_PRIORITY) | OBJECT_PRIORITY_1;
	object->z_speed = PIXELS(4);
	object->x_speed = PIXELS(2);
	if (object->attributes & OBJECT_FACES_LEFT)
		object->x_speed = -object->x_speed;
	object->flags = OBJECT_SHOWN | OBJECT_IN_AIR;
	object->animation = ANIMATION_RESTART | 4;
	object->action_step++;
}

/* Step 1: falls with gravity; landing, can be hit with its body's hit box, takes its nearest player and
   goes to choosing. */
void goon_from_below_land(struct object *object)
{
	if (!apply_gravity(object))
		return;
	object->flags = OBJECT_SHOWN | OBJECT_HITTABLE;
	take_hit_box(object, goon_from_below_body_box);
	enemy_target_nearest_player(object);
	object->state = ENEMY_THINK;
}

/* Sets up an umbrella goon at its x from cemetery_umbrella_goon_xs, facing its target; a parameter with
   the top bit set gives it only 1 point of vitality. */
void cemetery_umbrella_goon_set_up(struct object *object)
{
	object->x = cemetery_umbrella_goon_xs[object->parameter & 0x7F];
	umbrella_goon_set_up(object);
	object->flags = OBJECT_SHOWN | OBJECT_IN_AIR;
	if (game_rules.enemy_balance)
		object->flags |= OBJECT_HITTABLE;
	object->floor_z = 0;
	object->animation = ANIMATION_RESTART | 33;
	object->timer = 1;
	if (object->parameter & 0x80)
		object->vitality = 1;
	object->parameter = 0;
	object->state++;
	enemy_look_at_target(object, object->target);
	enemy_face_target(object);
}

/* The umbrella goon's entrance: it floats down under a gentle fall; on landing it can be hit and goes on
   to choosing what to do. */
void cemetery_umbrella_goon_float_down(struct object *object)
{
	object->z_speed -= game_rules.enemy_balance ? PIXELS(3) / 8 : PIXELS(1) / 16;
	if (game_rules.enemy_balance && object->z_speed < -PIXELS(4))
		object->z_speed = -PIXELS(4) + PART_OF_PIXEL(object->z_speed);
	if (land_if_falling(object))
	{
		object->flags = OBJECT_SHOWN | OBJECT_HITTABLE;
		object->animation = ANIMATION_RESTART | 34;
		object->state++;
	}
}

/* Unused: would run a goon, set up as usual, through the steps of the one-eared rabbit; nothing puts one
   in. */
void unused_goon_update(struct object *object, uint8_t state)
{
	switch (state)
	{
	case GOON_START:
		enemy_goon_enter(object);
		break;
	case ENEMY_THINK:
		enemy_think(object);
		break;
	case ENEMY_ACT:
		enemy_attack(object);
		break;
	case ENEMY_HURT:
		enemy_hurt(object);
		break;
	case ENEMY_CLIMB:
		enemy_climb(object);
		break;
	}
	enemy_check_hit(object);
	enemy_remove_off_screen(object);
}
