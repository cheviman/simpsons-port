/**
 *    Name:        players/states.c
 *    Description: the blow of two players who fall together
 *    Version:     0.1.0
 *    Created:     31-12-2026
 *    Modified:    31-12-2026
 *    Author:      Sebastian Toyos
 *
 *    The later versions' (simpsons2p, simpsons2pj), written from their decompiled C: tools/core/decompiler/variants.py
 *    adds it to the program's file of this name.
 */

/* A team in the air without an attack of its own hits what it touches: a hit spark when it does. */
void player_team_hit_in_air(struct object *player)
{
	if (player->player.attack_started || player->player.team_move_number >= 2)
		return;
	if (player->player.blow_landed)
		player_show_hit_spark(hit_spark_height, player);
	player->damage = 4;
	player->attack = HIT_FLINCH;
}

/* While it throws, the joystick turns it. */
void player_face_joystick(struct object *player)
{
	if (player->player.controls & JOYSTICK_LEFT)
		player->attributes |= OBJECT_FACES_LEFT;
	if (player->player.controls & JOYSTICK_RIGHT)
		player->attributes &= ~OBJECT_FACES_LEFT;
}

/* A player who works at a heavy object with its blows done: after many more it lifts it alone, as with a kind of them. */
void player_work_on(struct object *player)
{
	if (player->player.heavy_object_presses == 192)
	{
		game.heavy_object_workers = 2;
		return;
	}
	if (player->player.controls_pressed & BUTTON_ATTACK)
		player->player.heavy_object_presses++;
	game.heavy_object_workers++;
	if (player->player.held->kind == 5)
		game.heavy_object_workers++;
}
