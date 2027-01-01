# The game's sound

The game's music and effects are C (`src/sound/`: the arcade's own sound program, decompiled, and then made the game's) over a sound
layer (`runtime/include/sound/layer.h`): a synthesizer, and a sampler that plays the extracted WAV files. It asks no processor, no chip
and no board for anything, and nothing in it waits for one.

**State (01-01-2027): compiled, and compared with what it was. Nobody has heard it yet.** What was compared, and what only a pair of ears
can tell, is in the last two sections.

## From a sound to the speakers

| | File | |
|---|---|---|
| The game | `runtime/src/game_sound.c` | `play_sound(number)`, which the game's C calls; and the samples of each frame |
| **The sound** | **`src/sound/*.c`** | **the priorities, the songs' tracks, the effects, the drums, the fades** |
| Its data | `runtime/src/sound_program.c` | the tables, the instruments, the songs and the samples, out of the assets |
| The layer | `runtime/src/sound_synth.c`, `sound_sampler.c` | eight synthesizer voices, four sampler voices |
| The mix | `runtime/src/native_sound.c` | the passes, and blocks of 16 samples at the output's rate |

The port sees `runtime/include/game/native_sound.h` only: load, reset at a rate, play, and the next samples.

### The sounds

A sound is a number, and some take an argument (`ask_sound`, `src/sound/main.c`):

| Number | |
|---|---|
| `00` | everything stops, but the effects of the highest priorities (the coin's three) |
| `01`-`38`, `39`-`3C` | the synthesizer's effects; the last four are the 2 players versions', where the assets have them |
| `3F` | the sampled effect its argument picks, 60 |
| `40`-`7E` | the sampled effects |
| `7F` | one that moves: its argument says where |
| `80`-`AF` | the songs |
| `C0`-`EF` | the same songs, once the one that plays has faded out |
| `FD` | the music fades out |

An argument asks the others for as many sounds more, the ones after it: `40:02` is the coin, `40`, `41` and `42`. A sound starts where
the frame that asks for it does; the game keeps the ones it asks for in a queue, and plays one a frame.

### The program

`tools/decompile_sound.py` writes it from the player's ROM set. What it does to the sound is a call of the layer, by name:
`synth_instrument(voice, patch)`, `synth_pitch`, `synth_key_on`, `sample_choose(voice, sample)`, `sample_start`... `sound_symbols.txt` says
which stretches of the original are which call (its `event` lines; `tools/core/z80/events.py`), and the generator stops if anything else
is left. `tools/core/z80/native.py` turns the original's memory into the structures and pointers below, and `tools/core/z80/plain.py` runs
the passes the game's own C takes last, both by the rules of `tools/plain_rules/sound_native.py`.

The last step (`tools/plain_rules/complete/sound.py`, with `sound/main.c` and `sound/voices.c` whole) makes it the game's. What it takes out:

- the self test, its sums and its answers, and the sounds `F0` to `FF` that asked for them or started the program again: all but the fade;
- what a track could ask for and none does, to start the program again (`runtime/src/music.c` refuses a song that does);
- a group of four effects that nothing asked for, with the noise they made in the synthesizer, and the noise's off in every other effect;
- what nothing set, or nothing read: a command held, a count of one of them, a second kind of fade, an instrument's releases back, 256 bytes
  of the original's code read as numbers;
- the copies of what the chips were told: the sampler's keys, modes and pans, several voices in a byte. A channel knows whether it is keyed,
  and the sampler whether a voice still plays (`sample_playing`).

### What it knows

One structure, `struct driver` (`src/sound/sound.h`): its variables by name, and `channels`, an array of 12 `struct channel`, the
synthesizer's eight (`FM_0` to `FM_7`) and the sampler's four (`PCM_0` to `PCM_3`). A function is given a pointer to a channel.

What moves a channel's sound on is a function, `channel->handler`, which each pass calls: an effect is a chain of them, each
saying which comes next.

### Its data

Each table and each instrument is a pointer with a name, `fm_effect_08_patch`, `note_lengths`, `samples`; `src/sound/tables.c`
lists them, each with the kind of record it is of, and `sound_program_load` sets each to the list of the same name in the assets'
`sound_data/instruments.txt` or `tables.txt`. What starts each effect and what plays each drum are tables of functions there too.

A sample is `struct sample`: its pitch, its levels and how many. An instrument says its sample by its number: `sounds/samples.txt` has them
in that order, each with the name of its WAV and its pitch.

A song is `struct song`: its data, and where each of its 12 tracks starts in it. When a track jumps, repeats a part or loops, where it
goes on is a position in its song's data. `runtime/src/music.c` makes them so from the MIDI files. It looks at every command a track can come
to, and refuses a song (with its file and what is wrong) that jumps out of itself, ends a loop or a part that did not begin, or asks for a
drum kit or an instrument there is not: the program takes a song as it is. The tempo events of a song's MIDI file are for whoever plays the
file: the game does not read them.

## The time

A frame of the game has a number and lasts `GAME_FRAME_TIME`, 16,896 microseconds: 59.19 a second (`runtime/include/game/cabinet.h`). Nothing
else in the game takes time. The sound of a frame is the samples from the last one's end to its own.

The sound goes in passes: `sound_pass` moves every channel on, and the next is `sound_pass_time` later: 2.0024 ms (`PASS_TIME`). Passes are
run when a block of the mix starts, so they come to the block (a third of a millisecond at 48000 Hz); one run late does not move the next.

**The songs' tempo.** On the arcade a pass with many notes to play lasted more than that, and the next began late: every song was slower
than its numbers say, each by its own. Here each has that as a number of its own, `song_slowness` (`src/sound/tables.c`), how many
thousandths longer a pass is while it plays. The three effects of stage 4's card, which slide the pitch of three voices at each pass, had the
same when they played together: `STAGE_4_CARD_SLOWNESS`.

Each was measured on 01-01-2027 with the build before (which added up what each thing the program did had taken on the arcade): how long the
song takes from its start until its end, or until all its tracks have come round. "At most apart" is how far a note of the song is from
where it was, the farthest: within a song the arcade's tempo went up and down with how much there was to play, and here it does not.

| Song | Before | Now | | At most apart |
|---|---|---|---|---|
| `80` | 42.08 s | 42.08 s | +0.02% | 144 ms |
| `81` | 53.10 s | 53.11 s | +0.02% | 99 ms |
| `82` | 66.31 s | 66.34 s | +0.04% | 185 ms |
| `83` | 5.82 s | 5.81 s | -0.03% | 2 ms |
| `84` | 56.03 s | 56.03 s | -0.01% | 154 ms |
| `85` | 54.20 s | 54.21 s | +0.03% | 111 ms |
| `86` | 40.94 s | 40.92 s | -0.04% | 146 ms |
| `87` | 4.18 s | 4.18 s | -0.01% | 43 ms |
| `88` | 2.83 s | 2.83 s | -0.05% | 1 ms |
| `89` | 61.16 s | 61.17 s | +0.02% | 34 ms |
| `8A` | 50.14 s | 50.13 s | -0.03% | 39 ms |
| `8B` | 68.33 s | 68.33 s | -0.01% | 105 ms |
| `8C` | 41.27 s | 41.27 s | -0.01% | 80 ms |
| `8D` | 320.14 s | 320.04 s | -0.03% | 392 ms |
| `8E` | 37.66 s | 37.68 s | +0.03% | 132 ms |
| `8F` | 37.78 s | 37.79 s | +0.02% | 36 ms |
| `90` | 9.22 s | 9.22 s | +0.01% | 36 ms |
| `91` | 12.91 s | 12.91 s | +0.00% | 48 ms |
| `92` | 6.04 s | 6.05 s | +0.04% | 70 ms |
| `93` | 38.21 s | 38.22 s | +0.03% | 154 ms |
| `94` | 8.61 s | 8.61 s | -0.01% | 46 ms |
| `95` | 16.43 s | 16.44 s | +0.04% | 110 ms |
| `96` | 3.58 s | 3.58 s | +0.04% | 1 ms |
| `97` | 7.44 s | 7.44 s | +0.04% | 47 ms |
| `98` | 13.98 s | 13.98 s | +0.02% | 77 ms |
| `99` | 32.87 s | 32.85 s | -0.05% | 84 ms |
| `9A` | 14.50 s | 14.50 s | +0.01% | 124 ms |
| `9B` | 34.95 s | 34.96 s | +0.04% | 35 ms |
| `9C` | 169.87 s | 169.86 s | -0.00% | 421 ms |
| `9D` | 25.69 s | 25.68 s | -0.05% | 86 ms |
| `9E` | 13.07 s | 13.08 s | +0.02% | 201 ms |
| `A0` | 6.63 s | 6.63 s | +0.02% | 1 ms |
| `A1` | 52.12 s | 52.12 s | +0.00% | 81 ms |
| `A2` | 31.51 s | 31.51 s | -0.00% | 88 ms |
| `A3` | 138.43 s | 138.40 s | -0.02% | 112 ms |
| `A4` | 40.99 s | 40.99 s | -0.01% | 122 ms |
| `A5` | 346.51 s | 346.45 s | -0.02% | 215 ms |
| `A6` | 335.08 s | 335.11 s | +0.01% | 361 ms |
| `A7` | 41.87 s | 41.87 s | -0.02% | 78 ms |
| `A8` | 47.56 s | 47.56 s | -0.00% | 90 ms |
| `A9` | 207.91 s | 207.95 s | +0.02% | 199 ms |
| `AA` | 144.41 s | 144.44 s | +0.02% | 96 ms |
| `AB` | 15.82 s | 15.82 s | -0.02% | 71 ms |
| `AC` | 46.91 s | 46.89 s | -0.05% | 66 ms |
| `AD` | 2.38 s | 2.38 s | +0.03% | 1 ms |
| `AF` | 26.24 s | 26.24 s | -0.03% | 42 ms |

(`9F` and `AE` have no notes.) Stage 4's card lasted 3.07 s and lasts 3.04.

Two samples that start together are heard 0.345 ms one after the other (`APART`, `runtime/src/sound_sampler.c`), as the arcade's were: together
the coin's three were 2 to 3 dB louder around 1 kHz.

## The synthesizer

The instruments are frequency modulation: four sines with an envelope each that bend each other's phase in one of eight ways.
Recordings of them were the other way. Synthesis was kept because the songs bend, detune and let the instruments ring over
eight octaves, and the assets have the instruments, not recordings.

It has instruments, pitches, levels and keys; it runs at the output's rate with 32-bit phases; its envelopes and its vibrato move once a
block, the gain in a straight line in between. What no song or effect asks for is not made: a tremolo, a shared wave of noise.

## The sampler

A voice plays its WAV's levels once, each held until the next (nothing smooths them), at 3579545 / (4096 - pitch) levels a second, with a
volume and seven places from left to right. The program does the rest: which sample, the decay once its key is off, the effect that moves.

The output is half the synthesizer, the same on both sides, plus half the samples in stereo, cut at 16 bits: the arcade's own
proportions. Nothing goes round: the sums have 32 bits.

## Small and big-endian machines

- Integers only: 32 bits in the loops that run for each sample; 64-bit products when a pitch, a rate or an instrument changes.
- `native_sound_reset` takes the rate: 22050 or 32000 Hz cost in proportion. The high frequencies a synthesizer folds back,
  and its loudest feedback, change with the rate, so the timbre does a little too.
- A console with a sampler of its own can put it in the place of `sound_sampler.c`: a voice is a sample, a pitch, a volume and a
  pan. Nothing of that is done.

## What it does that looks odd, and is meant

- 24 songs play notes past the synthesizer's table of pitches: they have those of the sampler's (`pitch_of`, in `src/sound/music.c`).
- A pan of 4 to 6 on a synthesizer track (songs `80`, `84`, `91`) also changes how the instrument's operators are joined, until
  the next instrument.
- Sound `00` leaves the effects of the highest priorities playing.

## What was compared

`tools/check_sounds.py` plays every song and every effect by itself and compares what the sound tells its voices with a recording the game
made (`tests/recordings/sounds.txt`): the same calls of the layer, in the same order, each sound as long as it was (within 1%). There are
512: the 48 songs, each until all its tracks have come round or ended; the 56 effects of the synthesizer, the 60 of `3F`, the 63 from `40`
to `7E`, the 8 places of `7F` and the 13 groups the game asks for; six scenes of several sounds (a fade, a song after another, everything
stopped, effects over a song, a sound that moves); and all of them again with the later version's sound, with its four effects more. It
needs the assets and nothing else:

```bash
ninja -C build/gcc simpsons_sound_calls
python tools/check_sounds.py
```

With the build before (the one whose plays were the arcade's picture for picture), on 01-01-2027, `--with` its recording:

- **The songs**: the same calls in the same order in 47 of the 48, and in the other, `80`, in each of its 12 voices by itself (two drums
  notice that a sample has ended a pass sooner, 2 ms). Each is as long as it was within 0.05%. The same with the later version's sound.
- **The effects**: the same calls in the same order in all but `7C`, which once starts its sample again a pass before a step of its fade,
  and not after it. Three, `3F:06`, `63` and `73`, have their last call, a volume of nothing once their sample is over, 32 ms sooner; the
  others are as long as they were within 1.2%, and 52 ms at most.
- **The scenes**: in the one of effects over a song a note of a drum is not heard, as the coin's sound ends: the coin still has the voice
  when it comes, since there the song is some 37 ms ahead of where it was. The two that leave a song in the middle are 1.1% and 2.5%
  shorter: the song's beginning went slower than the rest (158 ms at the most, in `82`).
- **What is heard**, each sound's first 8 seconds (25 of a song) rendered by both builds: the loudness is within 0.3 dB in all 241. By
  thirds of an octave, 222 are within 1.5 dB and the farthest is 4.9 dB off. Of the other 19, 13 are effects: asked for those 13 a moment
  later, the build before is up to 8.3 dB from itself.
- **What the game asks for**: in the 108 plays (the 60 scripts and 48 at random, 1,625,340 frames) the game asks both builds for the same 124,800
  sounds, each in the same frame.

Until then the sound's C was compared with the original's program, run beside it pass by pass in Python, each call as the registers it
stood for: on 31-12-2026 the 48 songs, the effects, the drums and scenes at random were the same. The synthesizer was compared then with a
model of the arcade's: of the 117 instruments, 103 are loud enough to compare; 99 of them within 1.5 dB and 99 with a wave 0.9 alike. Those
off: `01F50` 4.7 dB, `02780` 2.6, `05F5D` 2.4, `0603E` 2.0; and by the wave `020CB` 0.34, `04A71` 0.74, `01FDE` 0.86, `049FF` 0.89.

## What only listening can tell

- That it sounds right. The checks say that each voice is told the same as it was, not that an ear takes one for the other:
  begin with the instruments above, and with the samples' steps, which are not smoothed.
- That the tempo's difference is not heard, over a scene that waits for its music.
- The sound of a whole play.
- That the sound's queue does not run dry in a window at 48000 Hz.
