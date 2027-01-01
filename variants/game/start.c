/**
 *    Name:        game/start.c
 *    Description: a frame of the screen where the two seats choose their characters
 *    Version:     0.1.0
 *    Created:     31-12-2026
 *    Modified:    31-12-2026
 *    Author:      Sebastian Toyos
 *
 *    The 2 players versions' (simpsons2p, simpsons2pj), written from their decompiled C.
 */

/* A frame of the choice of the characters; once both seats have theirs 64 frames more follow. */
void portraits_run_choice(void)
{
	game_start_choose_characters();
	if (game.scene_running)
	{
		game.step_wait = 64;
		game.step_phase++;
	}
	update_players();
}

/* The last 64 frames, after the characters are chosen. */
void portraits_wait_choice(void)
{
	game_start_choose_characters();
	if (--game.step_wait != 0)
	{
		update_players();
		return;
	}
	portraits_end();
}
