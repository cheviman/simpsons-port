/**
 *    Name:        game/continue.c
 *    Description: what follows the continue screen while the player who came back chooses a character
 *    Version:     0.1.0
 *    Created:     31-12-2026
 *    Modified:    31-12-2026
 *    Author:      Sebastian Toyos
 *
 *    The 2 players versions' (simpsons2p, simpsons2pj), written from their decompiled C.
 */

/* Once one of the seats plays again the objects move and the stage goes on. */
void check_seat_choosing(void)
{
	if (game.play_statuses[0] != PLAY_STATUS_PLAYING && game.play_statuses[1] != PLAY_STATUS_PLAYING)
		return;
	game.objects_frozen = false;
	game.mode_phase = GAME_RUN_STEP;
}
