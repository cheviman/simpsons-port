"""
Name:        check_noise_report.py
Description: shows each kind of tools/noise_report.py counting, on made-up C with exact counts
Version:     0.1.0
Created:     30-12-2026
Modified:    01-01-2027
Author:      Sebastian Toyos

A count of 0 says something only if the kind can be seen to count. Three made-up trees of C, in the two ways this
game's C has been written (main's verified version: variables and structures at addresses; now: struct work_ram and
helpers) and one with none of any of it, each kind with the number it must give and, for every kind with places,
the same number of lines from --list. Every kind of the meter has to be in one of them.

Usage: python tools/check_noise_report.py [--meter FILE]
  --meter   another copy of tools/core/plain_noise_report.py (to see a fault put into the meter caught)
"""
import contextlib
import importlib.util
import io
import re
import sys
import tempfile
from pathlib import Path

TOOLS = Path(__file__).resolve().parent
sys.path[:0] = [str(TOOLS / "core"), str(TOOLS)]

# ---- the C as it is written now: the work RAM as one structure, helpers in ram.h, the sound program's

NOW = {
    "ram.h": """/* made up */
/* a record, and a comment that still names unk_4A10 */
struct object
{
	uint16_t owner;
	uint8_t flags;    /* 4A42 */
	/* what it does */
	uint8_t kind;    /* 4A43 */
	uint16_t unk_30;    /* kept */
	uint16_t unk_32;    /* kept */
};

struct work_ram
{
#if GAME_BIG_ENDIAN
	uint8_t first;    /* 1840 */
	uint8_t pad_1[0x1];
	struct object objects[2];
#else
	struct object objects[2];
	uint8_t pad_1[0x1];
	uint8_t first;    /* 1840 */
#endif
};
#define ram (*(struct work_ram *)memory_at(MEMORY_RAM_START, MEMORY_RAM_SIZE))

#define table_ADDRESS 0x7C7Cu
#define names_ADDRESS 0x8000u
#define names ((const uint16_t *)rom(names_ADDRESS))
#define FIRST_ADDRESS(n) (0x1840 + (n))
#define OBJECT(address) ((struct object *)ram_at((address), sizeof(struct object)))
#define SPAWN(address) ((const struct spawn *)data_record((address), sizeof(struct spawn)))
#define OBJECT_NUMBER(n) (&ELEMENT(ram.objects, (n)))

static inline struct object *object_in_colours(void)
{
	static struct object nobody;

	nobody.flags = nobody_byte(2);
	return &nobody;
}

static inline uint16_t *layer_of(const struct layer_map *map)
{
	return map->tiles == cell_number(0, 0, 0) ? &ram.first : &ram.first;
}

static inline uint16_t held_place(const struct object *object)
{
	return object_place(object);
}

static inline struct object *owner_of(const struct object *object)
{
	return OBJECT(object->owner);
}

static inline const struct path_step *path_of(const struct object *object)
{
	return kept_link(&object->owner, 1);
}

static inline void set_owner(struct object *object, const struct object *to)
{
	object->owner = ADDRESS(to);
}
""",
    "game.h": """/* made up */
extern uint16_t leftover_y;
#define handler_ADDRESS 0x9000u
""",
    "code.c": """/* made up */

/* the memory's model */
static void model(struct object *object, uint16_t where)
{
	OBJECT(where)->flags = 1;
	owner_of(object)->flags = 2;
	set_owner(object, OBJECT_NUMBER(1));
	object = AFTER(object, 1);
	use(path_of(object));
	ram.first = ADDRESS(object);
	SPAWN(where);
	use(table_ADDRESS);
	use(MEMORY_SPRITES);
	use(FIRST_ADDRESS(0));
	use(IN_PAGE(where, 4));
	fill_bytes(where, 0, 4);
	use(handler_ADDRESS);
}

/* the original's places, as numbers, records found by them and memory reached at them */
static void original_places(struct object *object, uint16_t place)
{
	use(held_place(object));
	use(nobody_byte(0x59u));
	use(object_in_colours());
	use(layer_of(map));
	use(FLOOR_AT(1, 2));
	use(data_list(table, place));
	CLEAR_FIELDS(object, flags, kind);
	switch (place)
	{
	case 0x1852:
		break;
	case 0x05:
		break;
	}
}

/* a second name of another: informative */
static void second_name(int value)
{
	original(value);
}

/* a chain of shifts, and a negated shift that is none */
static void shifts(uint16_t value)
{
	value = (value >> 8) >> 1;
	value = -(value >> 8) >> 1;
}

/* by a line's number: a coordinate */
static void line_by_line(void)
{
	set_line_scroll(4, 0);
}

/* a number moved by a row */
static void a_row_on(uint16_t tile)
{
	tile += LAYER_COLUMNS;
}

/* as many columns as there are: not counted */
static void all_columns(uint16_t column)
{
	use(column % LAYER_COLUMNS);
	tile_cells(LAYER_TEXT, 0, 0, LAYER_COLUMNS - 12, 1, 0);
}

/* the object that lends sprites is no part of the picture: not counted */
static void lender(struct sprite_entry *sprite)
{
	sprite[-1].borrowed_object = NULL;
}

/* a tile by its cell's number */
static void by_number(uint16_t where)
{
	put_tile(where, 1);
}

/* a cell's number worked out */
static void worked_out(void)
{
	use(TEXT_AT(3, 4));
}

/* sprite words written in the memory */
static void sprite_writer(struct sprite_entry *sprite)
{
	AFTER(sprite, 1)->zoom_y = 1;
	sprite->x = 2;
}

/* and only through the memory's order */
static void sprite_after(struct sprite_entry *sprite)
{
	AFTER(sprite, -1)->zoom_x = 1;
}

/* a pointer to a sprite, kept and put back: not counted */
static void sprite_kept(struct object *object)
{
	struct sprite_entry *sprites = object->sprites;
	object->sprites = sprites;
}

/* a sprite only read: not counted */
static void sprite_reader(const struct sprite_entry *sprite)
{
	use(sprite->x);
}

/* a video chip's register */
static void video(void)
{
	io_write8(tile_chip_banks_0_1, 0x10u);
}

/* the CPU's arithmetic, and a flag */
static void arithmetic(void)
{
	use(konami_divx(1, 2));
	use(konami_carry_add16(1, 2));
}

/* the ROM's data by its place and by its table's name */
static void rom_data(uint16_t where)
{
	use(DATA8(where));
	use(names[0]);
}

/* the older leftovers */
static void sub_012345(uint16_t x)
{
	uint16_t t1 = x + 1;
	uint16_t stack_4 = 0;
	uint8_t carry = x > 1;
	uint16_t jump_target = 1;
	goto out;
	sub_012345(rom_012345[0] + unk_4A10 + object->unk_30 + var_1A + carry);
	use(x + 1);
	lost_stack();
	invalid_jump(leftover_y);
	unknown_code(1);
	use(mem_read8(where) + ACROSS16(ram.first, 0));
}

static void without_a_comment(void)
{
	use(1);
}

/* a result written back before an early return */
static void early(uint16_t *p_value)
{
	uint16_t value = *p_value;
	if (value)
	{
		*p_value = value;
		return;
	}
	*p_value = value;
}

/* a register and a flag that only pass along */
static void passes(uint16_t d)
{
	uint8_t overflow = made();
	keep(d);
	keep(overflow);
}

/* a bool that steers: counted where the profile's passes do not write flags as bools */
static void steers(void)
{
	bool again = false;
}

/* the board's own reset in its place */
void BOARD_ORIGINAL(reset)(void)
{
	use(1);
}
""",
    "sound/sound.h": """/* made up */
#define command_ADDRESS 0xF000u
#define command SOUND_RAM8(command_ADDRESS)
#define patch_ADDRESS 0x6000u
#define BANK_FE00 0xFE00u
#define CHANNEL(address) ((struct channel *)sound_ram_at(address))
#define SAMPLE(address) ((const struct sample *)sound_data_at(address))
#pragma pack(push, 1)
struct patch
{
#if !GAME_BIG_ENDIAN
	uint8_t level;
#else
	uint8_t level;
#endif
};
#pragma pack(pop)
_Static_assert(sizeof(struct patch) == 1, "made up");

/* the instruments: one comment for the two, and none for the numbers under them nor for what is set apart */
extern const void *first_patch_data;
#define first_patch ((const struct patch *)first_patch_data)
extern const void *second_patch_data;
#define second_patch ((const struct patch *)second_patch_data)
extern const void *patch_numbers_data;
#define patch_numbers ((const uint8_t *)patch_numbers_data)

extern const void *third_patch_data;
#define third_patch ((const struct patch *)third_patch_data)
typedef void (*tick_handler)(uint16_t channel);
""",
    "state_places.c": """/* made up */

/* the comparisons' own: in no kind of the model */
static void project(void)
{
	use(held_place(0));
}
""",
    "sound/self_test.c": """/* made up */

/* the program's own self test, which the game does not build: not counted */
void BOARD_ORIGINAL(check_samples)(void)
{
	z80_write8(0xF001u, 1);
}
""",
    "sound/code.c": """/* made up */

/* the sound program's model */
static void tick(uint16_t channel)
{
	z80_block(4);
	z80_write8(0xF001u, 1);
	CHANNEL(channel)->volume = 1;
	use(command_ADDRESS);
	SAMPLE(channel);
	use(patch_ADDRESS);
	use(IN_PAGE(channel, 1));
	use(address_of(channel));
	fm_write = 0xF000u | release;
	select_song_bank(1);
	use(SOUND_ROM8(channel));
	use((const uint8_t *)channel);
	use((tick_handler)(channel + 1));
	use(patch_data);
	use((uint8_t)(channel * 2));
	use(BANK_FE00);
}
""",
    "sound/tables.c": """/* made up */
const sound_table sound_tables[] =
{
	{ "patch", 0x6000u, &patch_data, 1 },
	{ "level", &level_data, sizeof(uint8_t), "1" },
};
""",
}

# kind -> what it counts there (a number, or the names --list says for those with one place a name)
NOW_COUNTS = {
    "goto": 1, "control_variables": 1, "sub_functions": 1, "unk_names": 1, "rom_names": 1, "unk_fields": 1,
    "register_names": 1, "temp_names": 1, "stack_names": 1, "flag_variables": 1, "flag_helpers": 1, "lost_stack": 1,
    "code_switches": 1, "context_registers": 1, "var_fields": 1, "mem_access": 3, "wide_access": 1, "copy_backs": 1,
    "invalid_jump": 1, "unknown_code": 1, "raw_rom_addresses": 2, "uncommented": 1, "rom_reads": 2,
    "rom_table_reads": 1, "board_replaced": 1, "address_names": 2, "passed_registers": 1, "passed_flags": 1,
    "made_up_names": 2,          # (unk_4A10 in a comment; unk_32 declared and read by no code, unk_30 is read)
    "ram_structures": 2,         # OBJECT(where), owner_of
    "ram_variables": 2,          # first, objects
    "ram_addresses": 4,          # MEMORY_SPRITES, FIRST_ADDRESS, FLOOR_AT, case 0x1852 (not case 0x05)
    "code_addresses": 1,         # handler_ADDRESS
    "table_addresses": 3,        # SPAWN, table_ADDRESS, data_list
    "page_links": 1,
    "place_steps": 5,            # OBJECT_NUMBER, AFTER (three times), ACROSS16
    "ram_blocks": 2,             # fill_bytes, CLEAR_FIELDS
    "board_places": 1,           # put_tile (not set_line_scroll)
    "pointer_conversions": 5,    # set_owner, ADDRESS, path_of (kept_link), held_place (once), layer_of
    "rom_functions": 3,          # model, rom_data, original_places
    "tile_functions": 6,         # by_number, worked_out, a_row_on, sprite_writer, sprite_after, video
    "cpu_helpers": 1,            # konami_divx (the carry is flag_helpers')
    "sound_bus": 3, "sound_structures": 1, "sound_variables": 1, "sound_ram_addresses": 2,
    "sound_table_addresses": 3, "sound_page_links": 1, "sound_pointer_conversions": 1, "sound_time": 1,
    "sound_places": 4,           # two casts, patch_data, patch's address in tables.c
    "sound_layouts": 3,
    "uncommented_data": ["object.owner", "object.flags", "work_ram", "work_ram.first", "work_ram.pad_1",
                         "work_ram.objects", "patch", "patch.level", "patch_numbers_data", "third_patch_data"],
    "shift_chains": 1, "only_calls": 1,    # (informative: not the negated shift)
}

# ---- as main's verified version wrote it: variables and structures at addresses

VERIFIED = {
    "ram.h": """/* made up */
#define coins_ADDRESS 0x4817u
#define coins RAM8(coins_ADDRESS)
#define score_ADDRESS 0x4819u
#define score RAM16S(score_ADDRESS)
#define queue_ADDRESS 0x4900u
#define queue(index) RAM16(queue_ADDRESS + (index) * 2u)
#define OBJECT(address) ((struct object *)ram((address), sizeof(struct object)))
#define OBJECT_ADDRESS(n) (0x4A40 + (n) * 0x60)
""",
    "code.c": """/* made up */

/* the memory's model, by numbers */
static void model(uint16_t object)
{
	OBJECT(object)->flags = 0;
	OBJECT((uint16_t)(object + 0x60u))->flags = 1;
	object = OBJECT_ADDRESS(8);
	use(coins_ADDRESS);
	player_fields = 0x4CA8u;
	if (object < 0x56A0u)
		mem_write8(0x4815u, 1);
	command = 0x4500u;
	wait = 0x4000u;
}
""",
}

VERIFIED_COUNTS = {
    "ram_structures": 2, "ram_variables": 3, "mem_access": 1,
    "ram_addresses": 5,          # OBJECT_ADDRESS, coins_ADDRESS, 0x4CA8, 0x56A0, 0x4815 (not the command, the wait)
}

# ---- none of it: every kind 0

CLEAN = {
    "ram.h": "/* made up */\n",
    "code.c": """/* made up */

/* plain C */
static int sum(struct object *object, int count)
{
	int total = 0x4500;
	for (int index = 0; index < count; index++)
		total += object[index].value;
	return total;
}
""",
}


def load(path):
    spec = importlib.util.spec_from_file_location("meter", path)
    meter = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(meter)
    return meter


def run(meter, source, *arguments):
    sys.argv = ["noise_report.py", "--src", str(source), *arguments]
    printed = io.StringIO()
    with contextlib.redirect_stdout(printed):
        meter.main()
    return printed.getvalue()


looked = {"counts": 0, "lists": 0}


def check(meter, folder, name, tree, expected):
    """The problems of the counts and lists of 'tree'."""
    source = folder / name
    for file, text in tree.items():
        (source / file).parent.mkdir(parents=True, exist_ok=True)
        (source / file).write_text(text, encoding="ascii")
    printed = run(meter, source)
    counts = {kind: int(value) for kind, value in re.findall(r"^([a-z_]+) +(\d+)", printed, re.M)}
    wrong = []
    for kind in list(meter.KINDS) + [kind for kind in expected if kind not in meter.KINDS]:
        want = expected.get(kind, 0)
        names = want if isinstance(want, list) else None
        number = len(names) if names is not None else want
        if name != "now" and kind == "raw_rom_addresses":
            continue    # (a file of the build's, the same for any C)
        if name != "now" and kind == "uncommented_data":
            continue    # (the made-up headers there are not about comments)
        looked["counts"] += 1
        if counts.get(kind) != number:
            wrong.append(f"{name}: {kind} counts {counts.get(kind)}, not {number}")
        if number:
            looked["lists"] += 1
            listed = run(meter, source, "--list", kind)
            lines = [line for line in listed.split("\n") if re.match(r"^[\w/]+\.(?:[ch]|txt):\d+: ", line)]
            if len(lines) != counts.get(kind):
                wrong.append(f"{name}: --list {kind} gives {len(lines)} lines for {counts.get(kind)}")
            if names is not None and sorted(line.split(": ")[-1] for line in lines) != sorted(names):
                wrong.append(f"{name}: --list {kind} names {sorted(line.split(': ')[-1] for line in lines)}")
    return wrong


def main():
    arguments = sys.argv[1:]
    path = Path(arguments[arguments.index("--meter") + 1]) if "--meter" in arguments \
        else TOOLS / "core" / "plain_noise_report.py"
    meter = load(path.resolve())
    meter.CONTROL = "\tbool "    # (off for this game, whose passes write flags as bools: shown with it on)
    with tempfile.TemporaryDirectory() as temporary:
        folder = Path(temporary)
        meter.BASELINE = folder / "no_baseline.txt"
        meter.UNNAMED_ADDRESSES = folder / "unnamed_addresses.txt"
        meter.UNNAMED_ADDRESSES.write_text("# made up\n012345\n023456\n", encoding="ascii")
        wrong = check(meter, folder, "now", NOW, NOW_COUNTS)
        wrong += check(meter, folder, "verified", VERIFIED, VERIFIED_COUNTS)
        meter.UNNAMED_ADDRESSES = folder / "none.txt"
        wrong += check(meter, folder, "clean", CLEAN, {})
    shown = set(NOW_COUNTS) | set(VERIFIED_COUNTS)
    wrong += [f"no made-up C shows {kind} counting" for kind in meter.KINDS if kind not in shown]
    for line in wrong:
        print(line)
    print(f"{len(meter.KINDS)} kinds in 3 made-up trees: {looked['counts']} counts and {looked['lists']} lists compared, "
          f"{len(wrong)} wrong")
    return 1 if wrong else 0


if __name__ == "__main__":
    sys.exit(main())
