/**
 *    Name:        stages/stage_6.c
 *    Description: the scene that counts the health left, before stage 6's closing one
 *    Version:     0.1.0
 *    Created:     01-01-2027
 *    Modified:    01-01-2027
 *    Author:      Sebastian Toyos
 *
 *    The Japan version's (simpsons2pj), written from its decompiled C.
 */

/* Runs the story with the count until it ends, then moves to the next phase. */
void stage_6_vital_scene(void)
{
	game.scene_running = 1;
	unused_events_actor_80();
	update_players();
	if (!game.scene_running)
	{
		game.step_phase++;
		return;
	}
	stage_scroll();
}
