/**
 *    Name:        data_by_place.h
 *    Description: how the C reads the program's data between the passes, before by_name.py: by their places
 *    Version:     0.1.0
 *    Created:     31-12-2026
 *    Modified:    31-12-2026
 *    Author:      Sebastian Toyos
 *
 *    license:BSD-3-Clause
 *    Nothing of the game has these: by_name.py leaves none of them in the C, and fails where one is left. The passes before
 *    it work out numbers' ranges and types, and those of what these give are here (plain_rules/casts.py: HEADERS).
 */

/* ---- the program's data ---- */

/* The data at a place the program holds: the assets' byte there, or the memory's where the place is one of the memory's.
   The places of 6000-7FFF are of many data, those of each of the program's banks: a read of them says whose (DATA_OF,
   LIST_OF), and what reads one without saying it stops the program, as where the assets have none (the program's code) */
const uint8_t *data_at(uint32_t place);

/* The same for a place from MEMORY_DATA on, NULL where the assets have none and at 6000-7FFF */
const uint8_t *program_data(uint32_t place);

static inline uint32_t data8(uint32_t place)
{
	return *data_at(place);
}

static inline uint32_t data16(uint32_t place)
{
	return (uint32_t)*data_at(place) << 8 | *data_at((place + 1u) & 0xFFFFu);
}

/* A record of the program's data that is always there (8000-FFFF), at a place the program holds: its 'size' bytes in the
   computer's order, as the memory's structures. The pointer lasts, but to a word of the memory's */
const void *data_record(uint32_t place, uint32_t size);

/* The same where the C goes on from it to the ones after it, or before it: the program's data only */
const void *data_list(uint32_t place, uint32_t size);
#define DATA_LIST(type, place) ((const type *)data_list((place), (uint32_t)sizeof(type)))

/* The same of a place that can be one of 6000-7FFF: 'data' says which of the program's data that has there, by its number
   (ram.h names them), DATA_ALWAYS_THERE that it is of 8000-FFFF */
#define DATA_ALWAYS_THERE 0xFFFFFFFFu
const void *data_record_of(uint32_t data, uint32_t place, uint32_t size);
const void *data_list_of(uint32_t data, uint32_t place, uint32_t size);
#define DATA_OF(data, type, place) ((const type *)data_record_of((data), (place), (uint32_t)sizeof(type)))
#define LIST_OF(data, type, place) ((const type *)data_list_of((data), (place), (uint32_t)sizeof(type)))

/* 'count' bytes of those data, one after another, from a place that can be any: a map read past its end takes the numbers of
   its blocks from the text's tile colours, and the original looks for each where it says */
const uint8_t *data_bytes_of(uint32_t data, uint32_t place, uint32_t count);

/* ... from the byte 'first' of one of the program's lists on, which can be past the last of them all */
const uint8_t *data_bytes_from(const uint8_t *list, uint32_t first, uint32_t count);

/* ... of the same data a pointer the C has is into: a record that holds the place of another */
const void *data_record_beside(const void *pointer, uint32_t place, uint32_t size);
#define DATA_BESIDE(pointer, type, place) \
	((const type *)data_record_beside((pointer), (place), (uint32_t)sizeof(type)))

/* The place the program holds for the byte of its data a pointer is at, one data_list gave or one gone on from it: what
   the game's state keeps of where it is in the data, as a story's script */
uint16_t data_place(const void *pointer);

/* A record where such a pointer is: a child's record in a story's script */
const void *data_record_at(const void *pointer, uint32_t size);
#define DATA_AT(type, pointer) ((const type *)data_record_at((pointer), (uint32_t)sizeof(type)))

/* A word of the program's data in a list of bytes: its high byte is the first */
static inline uint32_t data_word(const uint8_t *bytes)
{
	return (uint32_t)bytes[0] << 8 | bytes[1];
}

#define DATA8(place)   data8(place)
#define DATA16(place)  data16(place)
#define DATA8S(place)  ((int8_t)data8(place))
#define DATA16S(place) ((int16_t)data16(place))

/* A table the C reads by name (the registry, src/table.c): its name, its place in the program (the assets'), the
   pointer the loader sets to its data, the bytes of its elements, which that has in the computer's order, and how many
   bytes the C reads of it (0: it goes by an index, or on from it, to where the data ends) */
typedef struct
{
	const char *name;
	uint32_t place;
	const void **data;
	uint32_t element;
	uint32_t length;
} game_table;

extern const game_table game_tables[];
extern const size_t game_table_count;

/* A table of the program's whose entries are places of its data, which the C has as pointers: its name, its place, the
   pointer the loader sets to them, which data those of 6000-7FFF are of, the bytes of what each is at, and whether others
   follow it there (data_list) */
typedef struct
{
	const char *name;
	uint32_t place;
	const void **data;
	uint32_t of;
	uint32_t element;
	bool list;
} game_pointer_table;

extern const game_pointer_table game_pointer_tables[];
extern const size_t game_pointer_table_count;

/* A table read with another width than its elements': 'offset' bytes into it, as the program has it */
#define TABLE8(table, offset)  DATA8(table##_ADDRESS + (offset))
#define TABLE16(table, offset) DATA16(table##_ADDRESS + (offset))

/* The start of the banks' window (6000-7FFF): where it reads data each bank holds at the same place (an animation bank's
   set index), of the bank a table gives */
#define BANK_WINDOW 0x6000u

/* A place in the 256-byte page 'base' points into, 'low' bytes from its start */
#define IN_PAGE(base, low) (((base) & ~0xFFu) | (low))
