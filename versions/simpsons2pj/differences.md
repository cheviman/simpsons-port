# The 2 players Japan version against the 2 players World one

What MAME's `simpsons2pj` (program 072-s02/t01/213/212, sound 072-g03) changes from `simpsons2p` (g02/p01/013/012, the
same g03). Both have the same graphics, samples, select screen, seats and test mode; the Japan version is the World
one's program rebuilt with its own texts, balance and fixes. Each point says where it shows: the places are the Japan
version's, the World version's in parentheses, from `build/versions/simpsons2p|simpsons2pj/listing/simpsons.s` and
`symbols.txt` (`tools/match_version.py rom/simpsons2pj.zip --from simpsons2p`).

All of it is in the game's C, each thing behind a rule (`runtime/include/game/rules.h`; the C and its data by
`tools/plain_rules/variants_japan.py` and `variants/`); `--rules simpsons2pj` turns them all on, and by its name each alone:

| Rule | The points below that it is |
|---|---|
| `enemy_balance` | the enemies' waits, lives and waves; the umbrella goon's fall; the knight who falls for good; the flying saxophone's count |
| `boss_balance` | the bosses' speeds, chances, hits, healths and reach; the robot knocked back; stage 7's ninjas, eleven at the most |
| `open_bosses` | bosses that can be hurt as they wind up, and do not strike back for it |
| `player_balance` | the team's move, the box put back, the weapons' blows, turning in a throw |
| `knock_far` | the fifth kind of blow and its two reactions |
| `score_by_enemy` | the points by enemy and by boss, the score shown in hundreds |
| `vital_bonus` | the VITAL BONUS, the health full at a stage's start, food past full |
| `hidden_items` | the hidden items, the bomb, the scenery dropper, the food rock, the stage 8 boss' food |
| `object_details` | food that jumps out to any side and lies longer, the throws' falls, Maggie's fewer bounces, the setups and animations changed |
| `straight_hats` | the hat that does not come back |
| `no_wandering_zombie` | the stage 3 zombie that is out |
| `bonus_details` | the bonus rounds |
| `longer_ending` | the reunion's seven more, the name entry's Maggies, the game over after the ending |
| `four_demos` | the attract mode's four demos and its warning |

With all of them on, and two seats that choose their characters (`choose_character`, `later_fixes`: the two versions' both), the 20
scripts of this version are the same as its ROM frame by frame, in state and picture (01-01-2027).

## Texts

- The export warning only: "THIS GAME IS FOR USE IN JAPAN ONLY. IF THIS PRODUCT IS SOLD, EXPORTED OUTSIDE JAPAN, WE,
  KONAMI INDUSTRY CO., LTD. WILL NOT WARRANT..." (`game_texts` entry 14), where the World version says "IN ASIA EXCL.
  JAPAN". The program's other texts are the same; the speech balloons are sprites, the same in every set, and the
  Japan version shows the English ones ("Hey, no fair!", "Ha, ha, made you look!").

## Fixes and behaviour

- **The hat goon's hat no longer comes back.** In the World version the thrown hat is a boomerang: the hat's states
  (`goon_hat_burst_states`, 8 there: 02BF2F) go on from `goon_hat_throw_start` to `goon_hat_turn_back` (after 32 frames it
  turns back towards its thrower) and `goon_hat_return`, and the goon keeps the hat's object in its field 40
  (`hat_goon_throw_release` 0292BC "STU #$40,X"), then in `hat_goon_throw_wait` (0292C8) ends its throw as soon as that
  object's slot is free or, 48 frames later, catches it (animation AC). In the Japan version the hat's states are 6
  (02BEE6): after `goon_hat_throw_start` it is `goon_hat_done`, so it flies straight on; the goon keeps no pointer to it
  and, 16 frames after the throw (0292BC "LDA #$10"), takes the catch pose (0292C5) whatever the hat does.
  `goon_hat_turn_back` and `goon_hat_return` are still in the program, with no way to them.
- **The stage 3 wandering zombie is out**: its slot in bank 18's jump table (030021) jumps to a bare RTS (030057) and its
  runner's place holds a new routine's slot (030054); its hit routine and tables are left with nothing reaching them.
- **The ending goes to the game over**: the ending's phases are two (`step_ending`, table 07E763); the second
  (`ending_run`, 07AEEE) runs the ending scene and then clears the layers, queues the GAME OVER music (9200) and puts the
  game in its game over phase (mode_phase 3), where the World version's `ending_end` cleared the objects and ended the
  game itself.
- **Score by enemy**: `score_additions` (07E3CD, `add_score`) has 11 entries, BCD 0 1 2 3 5 10 20 30 50 100 200; the World
  version's only 0 and 1. The goons' setups give 2 points' entry where the World version's give 1 (`bomb_goon_setup`,
  `hat_goon_setup`, `umbrella_goon_setup`, `shovel_goon_setup`, `fat_goon_object_setup`, `fat_goon_base_object_setup`:
  their `points` byte 01 -> 02).
- **A new hit kind and two new reactions for enemies**: the hit kinds (`enemy_hit_kind_reactions`, 07F0F0) are 5, the
  World version's 4; the fifth (07CD26) puts the enemy in reaction 0D or 0E (by its facing), which the reactions' table
  (07F647, by field 28) has of its own: 15 entries, 13 there.
- **Objects moved between banks** (their code the same, their slots in the jump tables changed): the kid in sunglasses
  (5280 type 2A) from bank 1B to bank 14 (bank 1B's slot 036021 there, bank 14's 02807E here), the rabbit and the rising scenery from bank 16 to bank
  19, the woman in apron's device from bank 16 to bank 1B (a new type 26). The car whose doors let enemies out (type 12)
  keeps bank 1B's slot with its code rewritten.
- **New objects** (list 1, 5280, types D5-DC; in the slots the World version had spare and after the last of banks 14,
  16, 17, 18, 19 and 1A):
  - **Hidden items** (D9 `hidden_item_update`, 034003): invisible hit boxes the stages' spawn lists put in every stage
    (3 or 4 each), their spawn state the item's number. Hit, one lets out a **released item** (D8 `released_item_update`,
    034000) that hops and turns, by its record in `released_item_records` (035F34, 17 of 4 bytes), into a food, the
    broom, hammer or slingshot, a bouncing throwable or an obstacle.
  - **A bomb** (DA `bomb_update`, 02C030; kind 05, animation 38) placed in stages 1, 3 and 4: picked up and thrown like
    an obstacle, on landing it slides with a 32-frame fuse and blows up (screen shake, white flash, sound 4C00, a large
    hit box). Seen in the stage 1 scenario: picked up at frame 2630, thrown at 2660, blown up at 2700.
  - **A scenery dropper** (D5, 034021) in stages 2, 5 and 6 that drops foods (D6 `popped_food_update`, 034024) or an
    obstacle when hit, and **a food rock** (D7 `food_rock_update`, 030054) in stage 5's gorge that raises the floor under
    it, can be carried and thrown, and lets out a food when it breaks.
  - **Food from the defeated stage 8 boss** (DC `stage_8_boss_food_update`, 02E075), and an unused one (DB, 02E078) that
    would drop it every 16 frames.
- **VITAL BONUS after stages 1 to 7**: a new story operation (03E7C8) makes the story actor at 5640 (`story_actor_run`,
  03E18C on) draw a box spelling VITAL BONUS (tiles copied from 03F000) and turn each player's vitality left into
  points, 2 of vitality a point every 4 frames (`story_add_to_score` 03E98B, sound 3B01), then erase the box.
- **The score is shown x100**: `gauge_print_score` (04095C) prints the score word and two more zeros after it.
- **Bosses give their own scores** (a World bug): there `stage_boss_award_score` (03C1D3 "LDA #$27,X; ORA #$81") and
  `stage_boss_blink_out` overwrite the score step their callers load in A, so every boss gives the first one. The Japan
  version keeps A (`PUSHS A` ... `PULLS A` in both blink outs, 03A1DE and 03C2B5; `ORA #$27,X`) and the callers give theirs:
  the football player and the bear 7 (30, shown 3000), the stage 3 boss 5, the stage 8 boss 9, Mr. Burns' robot 10;
  the wrestler 6, the stage 7 boss 8 and the Krusty balloon 6 (their `blink_out`'s ORA #$81 -> #$86/#$88/#$86).
- **Bosses can be hurt while they wind up an attack** and no longer strike back at once after losing health: the World
  version's wrestler, stage 7 boss, Krusty balloon, Mr. Burns' robot, football player and bear set the no-damage flag
  (field 00 bit 2) at the start of an attack, and the first four attack at once when they lost 0C (0x14 for stage 7)
  since their last decision; the Japan version has neither (stage 7's boss gets a random guard instead, 023119).
- **The two players' team move hits only while it moves** (`player_team_move` 038292: the World version's hits every 16
  frames even standing still); `player_reset_box` (039C16) puts the box's height and depth back (0x18), which the World
  version set only once at the entry.
- **Bonus rounds**: the first place no longer gets 20 of vitality (`bonus_reward_winners` 020A0F is a bare RTS); the
  points counted on the results are added to the scores (`bonus_results_add_to_score` 0213BE); the timer (`bonus_draw_timer`)
  and bonus 2's sign are drawn (the World version's routines return at once), and the winner's time left shows in the
  results.
- **Name entry**: the seven Maggies stop, jump with sound 4800, pose and walk on at each letter chosen
  (`name_entry_maggie_run` 02223B). **The stage 8 ending** has seven more characters at the reunion (two girls with food,
  Nelson, Milhouse, Skinner, two dogs: `stage_8_end_crowd` 0252F5). **The attract** has four demos (07E641), the fourth
  of two players; the ending clears the credits and lives before the game over.
- **A stage start refills the vitality** (`title_card_refill_health` 026E5B, to 0x28), and food heals up to 0x78 (the
  World version's 0x28: `player_eat_food`), which the VITAL BONUS then pays.
- **Stage 3's umbrella goon** falls fast (z speed down 0x60 a frame, there 0x10) and can be hit on the way down
  (flags C8, there 88). **Enemies** hit in the air are told by field 31 bit 6 (the World version's test of a z speed not
  0 took an enemy at the top of a jump for one on the floor), and a hit clears their z speed.

## Balance

- Enemies hurt more: in the scenarios a character can lose two lives in 300 frames (the World version's scripts keep
  them up every 300 frames; the Japan version's need every 40).
- The bosses last longer: Mr. Burns falls about frame 39100 of the stage 8 scenario, the World version's about 30000;
  stage 4's man in pink (the pool room) waits with his arms crossed until a player walks down the room, where the World
  version's players' wander is enough.
- The Krusty balloon takes 3 hits a round (`krusty_balloon_hit_limits_by_players` 03 03 03 03; there 05 05 05 05), and
  attacks from further (`krusty_balloon_check_over_target` CMPD #$0050, there #$0040; `krusty_balloon_aim` B0/50, there
  C0/40).
- The goons wait longer between strikes with three players or more (`goon_strike_waits_by_players` and
  `fat_goon_strike_waits_by_players` 04 04 03 03 02, there 04 04 02 01 01; `shovel_goon_close_strike_waits_by_players`
  04 04 03 02 02, there 04 04 02 01 01; the far ones 08 08 06 04 04, there 08 08 04 02 02).
- The wrestler (stage 1's boss) speeds up with the rank (`wrestler_speeds_by_rank` 20 ... 36, there 20 all along).
- The Dreamland boss changes form at a higher vitality (`object_1a_levels`, 4 rows of 5 by players: CF CF BF AF 9F ...,
  there BF BF 9F 7F 5F ...).
- An enemy wave more (bank 15's enemy waves: 14 spawns, there 13) and other spawn lists (`object_15_spawn_lists_5` to
  `_11`).
- The football player (stage 4's boss): 03C619 "LDD #$003C; BRA" over the World version's "LDD #$0040", and
  `football_player_run` CMPA #$08 (there #$0C).
- The bear (stage 5's boss): `bear_walk` CMPD #$8000 (there #$3000) and `bear_knocked_down` 11/0D/15 (there 0F/0C/14).

- Mr. Burns' robot: turns at most 8/256 of a circle a frame in its first form (there it faces its aim at once), is
  knocked back away from its target when hit, cannot walk up past 0x79 below the camera's top, and its bombs come every
  1152 frames (there 640). The stage 8 boss throws as many bombs as there are players (there twice as many) and blows up
  in explosions when beaten.
- Weapons 6 and 7 hit for 0C (there 08). The Dreamland boss is knocked high every 4th hit in its first form (there 8th).

Every function whose code changed was read (192, by name); some changed constants are object types renumbered by the
new ones (the players' 0D -> 0F, 0B -> 0D, 0C -> 0E), not balance. What is not here was found to be code moved or
reorganised with the same effect. The unused DB object and the
unused obstacle's states are not in the C.
