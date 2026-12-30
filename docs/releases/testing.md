The Simpsons testing: the next release's changes, for the players to try before it comes out. It is not a release:
it is made again at each change, and something in it may not work yet. Tell what you find in the issues
(github.com/cheviman/simpsons-port/issues), with the version The Simpsons Mr. Plow Edition's OPTIONS shows at the bottom right
(V...-TEST...). As in a release, nothing of the game comes in these packages: keep your own `simpsons.zip` (MAME's
ROM set, 4 Players World) beside the game, and it makes its assets out of it the first time it starts.

**The menu after the attract mode's demo** (issue 50): skipping the gameplay the attract mode shows (any button
while it plays) left its top line (the players' boxes, PRESS START) over the menu, and with WIDE the menu's sides
black, until a new game started. The menu comes back clean now, as it does from the attract mode's other screens.

**MULTIPLAYER > CREDITS**: the host picks how a LAN game is played. ON, as before: OPTIONS' CONTINUES (the host's);
or FREE PLAY: every player continues with START as often as they like, whatever the host's CONTINUES say. The host's
START gives it to every device with the rest of its settings, and the game keeps it in `simpsons.ini`
(`lan_free_play=`). A device of an earlier version no longer finds the rooms of this one, nor this one theirs: update
every device.

**BOSS RUSH's Krusty balloon** (issue 51): the boss of stage 2 never came, whoever was playing, if the player stood
still for some seconds as the stage came up: the HURRY UP took the balloon's place. He comes in now, however long one
waits.

**Generic USB joysticks** (the "Generic USB Joystick" of many arcade sticks), which the game did not see: one joins in at
its first button, as any other controller. Buttons 1 to 4 are A, B, X and Y, 5 and 6 the shoulders, 7 and 8 the
triggers, 9 Back, 10 Start, and OPTIONS > CONTROLS changes them. Not tried yet with a real one: tell how yours does,
with the game's log.
