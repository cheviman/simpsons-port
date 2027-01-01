/**
 *    Name:        bosses/stage_7_boss.c
 *    Description: stage 7's boss with a guard and a warning of its charge
 *    Version:     0.1.0
 *    Created:     31-12-2026
 *    Modified:    31-12-2026
 *    Author:      Sebastian Toyos
 *
 *    The Japan version's (simpsons2pj), written from its decompiled C: tools/core/decompiler/variants.py adds it to the
 *    program's file of this name.
 */

/* As it attacks at once, it may be that it can not be hurt. */
void stage_7_boss_guard(struct object *object)
{
	uint8_t guard_roll = random_byte() + game.frame_count;

	if (guard_roll < stage_7_boss_guard_chances_by_players[game.player_count - 1])
		object->flags |= OBJECT_INVULNERABLE;
}

/* Stage 7's boss, before it charges: it stands for 64 frames with the charge's sound. */
void stage_7_boss_charge_warning(struct object *object)
{
	stage_7_boss_set_hit_box(object, 0);
	if (!(game.frame_count & 0x3F))
		queue_sound(SOUND_CHARGE);
	if (object->animation_flags & ANIMATION_MARK)
		stage_7_boss_set_hit_box(object, 2);
	if (--object->action_step == 0)
		object->action++;
}

/* Stage 7's boss charges, after a warning. */
void stage_7_boss_charge_warned(struct object *object)
{
	switch (object->action)
	{
	case STAGE_7_BOSS_WIND_UP:
		stage_7_boss_charge_warning(object);
		return;
	case STAGE_7_BOSS_CHARGING + 1:
		stage_7_boss_charging(object);
		return;
	case STAGE_7_BOSS_CHARGE_END + 1:
		stage_7_boss_recover(object);
		return;
	}
}
