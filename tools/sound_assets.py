"""
Name:        sound_assets.py
Description: The Simpsons' samples as WAV files, and the list of them by number
Version:     0.3.0
Created:     06-11-2026
Modified:    01-01-2027
Author:      Sebastian Toyos

For tools/extract_assets.py, which writes them into assets/sounds: sample_NNN.wav, the levels of each in 8 bits, and samples.txt, a
line for each number an instrument says its sample by, in their order: the sample's WAV and the pitch it starts at (3579545 / (4096 -
pitch) levels a second). Two numbers may be the same WAV, at their own pitch.

Where they come from: the sound program has a record of 8 bytes for each (sound_symbols.txt's samples), what it gives the K053260 chip's
channel in registers 0-6 and a byte whose bit 0 is ADPCM (0D3B-0D56): its pitch (registers 0-1, 12 bits), its length (2-3) and its start
(4-6, 21 bits). The chip plays the bytes after the start, the length of them (MAME's k053260.cpp: the position is incremented before it
is read), each one as a signed 8-bit level (PCM) or as two 4-bit steps (KADPCM: the low nibble first, each adding kadpcm_table's step to
the level, from 0).
"""
import asset_formats  # noqa: E402  (the core's WAV reader and writer)
import game_profile  # noqa: E402  (the version's sound_symbols.txt: where its sample table is)

CLOCK = 3579545
RECORD = 8
SAMPLES = "samples"             # the driver's sample table, by its sound_symbols.txt data line (28E9, 163 of them)
KADPCM_STEPS = (0, 1, 2, 4, 8, 16, 32, 64, -128, -64, -32, -16, -8, -4, -2, -1)


def sample_table():
    """(address, count) of the driver's sample table: sound_symbols.txt's 'ADDRESS data samples sample[COUNT]'"""
    for line in game_profile.SOUND_SYMBOLS.read_text(encoding="utf-8").splitlines():
        parts = line.split("#", 1)[0].split()
        if len(parts) >= 4 and parts[1] == "data" and parts[2] == SAMPLES and parts[3].startswith("sample["):
            return int(parts[0], 16), int(parts[3][len("sample["):-1])
    raise SystemExit(f"sound_assets: sound_symbols.txt has no data line for {SAMPLES}")


def table(sound):
    """[(start, length, pitch, kadpcm)] of the driver's sample records"""
    found = []
    place, count = sample_table()
    for index in range(count):
        record = sound[place + RECORD * index:place + RECORD * (index + 1)]
        found.append((record[4] | record[5] << 8 | (record[6] & 0x1F) << 16, record[2] | record[3] << 8,
                      record[0] | (record[1] & 0x0F) << 8, bool(record[7] & 1)))
    return found


def decode_kadpcm(data):
    level, levels = 0, bytearray()
    for byte in data:
        for nibble in (byte & 0x0F, byte >> 4):
            level = (level + KADPCM_STEPS[nibble]) & 0xFF
            levels.append(level ^ 0x80)
    return bytes(levels)


def write(sound, region, folder):
    """The samples as WAVs in 'folder', and samples.txt: how many WAVs, and how many numbers"""
    folder.mkdir(parents=True, exist_ok=True)
    names, lines = {}, ["# the samples by their numbers, from 0: each one's WAV and the pitch it starts at"]
    for number, (start, length, pitch, kadpcm) in enumerate(table(sound)):
        data = region[start + 1:start + 1 + length]
        if len(data) < length:
            lines.append("-")           # (one that is not there)
            continue
        if (start, length, kadpcm) not in names:
            name = names[start, length, kadpcm] = f"sample_{number:03d}"
            levels = decode_kadpcm(data) if kadpcm else bytes(byte ^ 0x80 for byte in data)
            asset_formats.write_wav(folder / f"{name}.wav", levels, CLOCK // max(1, 0x1000 - pitch), bits=8)
        lines.append(f"{names[start, length, kadpcm]} {pitch}")
    for old in folder.glob("*.wav"):
        if old.stem not in names.values():
            old.unlink()
    (folder / "samples.txt").write_text("\n".join(lines) + "\n", encoding="ascii")
    return len(names), len(lines) - 1
