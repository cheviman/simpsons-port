/**
 *    Name:        players/reactions.c
 *    Description: food that is eaten with the attack button
 *    Version:     0.1.0
 *    Created:     31-12-2026
 *    Modified:    31-12-2026
 *    Author:      Sebastian Toyos
 *
 *    The Japan version's (simpsons2pj), written from its decompiled C: tools/core/decompiler/variants.py adds it to the
 *    program's file of this name.
 */

/* Whether the player, or the one it is teamed with, has just pressed attack. */
bool player_presses_attack(const struct object *player)
{
	uint8_t pressed = player->player.controls_pressed;

	if (player->player.teamed < 0)
		pressed |= player->player.partner->player.controls_pressed;
	return (pressed & BUTTON_ATTACK) != 0;
}
