The Simpsons testing: the next release's changes, for the players to try before it comes out. It is not a release:
it is made again at each change, and something in it may not work yet. Tell what you find in the issues
(github.com/cheviman/simpsons-port/issues), with the version The Simpsons Mr. Plow Edition's OPTIONS shows at the bottom right
(V...-TEST...). As in a release, nothing of the game comes in these packages: keep your own `simpsons.zip` (MAME's
ROM set, 4 Players World) beside the game, and it makes its assets out of it the first time it starts.

What this one has is 2.0.0's:

**A new engine.** Both games now run on the finished C of simpsons-decomp, with no model of the arcade board under it.
On the PC used to measure, a frame of stage 1 with its picture takes 0.26 ms of processor where 1.0.6 took 1.72, and one
with four players 0.20 where it took 1.52: six to seven times less. The slower the device, the more it should show.

**OPTIONS > VERSION: WORLD or JAPAN** (issue 20). JAPAN plays by the Japanese version's rules: the strength of its enemies and
bosses, a score for each enemy, points for the health left, hidden items and bombs, its bonus rounds and a longer
ending, still for four players and with the character choice. It needs your own `simpsons2pj.zip` (2 Players Japan) beside
`simpsons.zip`, or dropped on the game's window. Its high scores and its saved state are kept apart. In MULTIPLAYER the
host's VERSION is everyone's, and each device needs that set for JAPAN.

**OPTIONS > VIBRATION** (issue 52): the game controllers vibrate when your blows land, when you are hurt and when the
screen shakes. ON from the start; `vibration=0` in simpsons.ini, or OFF there, stops it.

**MULTIPLAYER on a busy Wi-Fi** (issue 28): a frame whose controls came a moment late cost every device a whole frame.
It now runs as soon as they come, and the host passes them on at once. In a simulated busy Wi-Fi the game went from 49 to 57
frames a second, and its late frames from 19 in 100 to 2. **MULTIPLAYER > CREDITS**: the host picks ON, OPTIONS' CONTINUES, or
FREE PLAY, a START a continue as often as you like. Update every device: 2.0.0 and the earlier versions do not find
each other's rooms.

**Fixed**
- WIDE: a bomb's shake at a stage's very start drew the play with another place's columns.
- The menu after the attract mode's demo kept its top line, and with WIDE black sides (issue 50).
- BOSS RUSH's Krusty balloon never came if the player stood still as stage 2 came up (issue 51).
- Generic USB joysticks the game did not see join in at their first button.

**Coming from 1.0.x**: your settings, controls and high scores stay, and `simpsons.assets` still works for WORLD. A state saved by
1.0.x does not load: finish that game before you update. The Simpsons Arcade Game's settings move from simpsons.nv to
simpsons-arcade.ini by themselves.

Checked on the PC: the 61 plays of the decompilation and its 244 saved states are the same frame by frame, and Windows and
Linux give the same frames. The Switch's, Android's and the Anbernic's games were built. A device that falls silent in a
MULTIPLAYER game, one cut off and a host that leaves were tried with two games on one PC. Not tried on a device: the speed
there, the vibration with a real controller, MULTIPLAYER over a real Wi-Fi and the generic joysticks. Tell how they go.
