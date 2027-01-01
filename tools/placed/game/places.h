/**
 *    Name:        places.h
 *    Description: what the C said of the game's memory by its places (memory.h, beside this) before the state was struct game
 *    Version:     0.1.0
 *    Created:     31-12-2026
 *    Modified:    31-12-2026
 *    Author:      Sebastian Toyos
 *
 *    license:BSD-3-Clause
 *    Nothing of the game is built with this. The generator's passes before decompiler/native.py still have the C with the
 *    memory by places, and read here what each of these macros and functions takes and gives (HEADERS in
 *    plain_rules/casts.py, bytes.py and units.py); native.py leaves none of them.
 */
#ifndef GAME_PLACES_H
#define GAME_PLACES_H

/* ---- the memory ---- */

/* The structure of 'size' bytes at a place: ram.h declares its fields in both byte orders */
#define ram_at(place, size) memory_at((uint16_t)(place), (uint32_t)(size))

/* The place of the record or variable 'pointer' points at */
#define ADDRESS(pointer) memory_place((pointer), (uint32_t)sizeof(*(pointer)))

/* The record 'n' places after the one 'record' points at (n negative: before it). It goes by the place, so that it
   may leave the variables */
#define AFTER(record, n) \
	((__typeof__(record))memory_at((uint16_t)(memory_place((record), (uint32_t)sizeof(*(record))) \
		+ (uint32_t)(n) * (uint32_t)sizeof(*(record))), (uint32_t)sizeof(*(record))))

/* Element 'i' of an array field of struct work_ram, as an lvalue. 'i' is a 16-bit distance with its sign, which may
   leave the array for its neighbours in the memory: the place is worked out as a number, so that the compiler
   takes it for no element of the array. A little-endian computer has the elements from the last */
#if GAME_BIG_ENDIAN
#define GAME_ELEMENT_AT(array, i) ((intptr_t)(int16_t)(i))
#else
#define GAME_ELEMENT_AT(array, i) ((intptr_t)(sizeof(array) / sizeof((array)[0])) - 1 - (intptr_t)(int16_t)(i))
#endif
#define GAME_ELEMENT_PLACE(array, i) \
	((uintptr_t)&(array) + (uintptr_t)(GAME_ELEMENT_AT(array, i) * (intptr_t)sizeof((array)[0])))
#if defined(__GNUC__)
/* (the structure is packed: an element may be at any address, which the type says for a processor that minds) */
#define ELEMENT(array, i) \
	(*__extension__({ \
		typedef __typeof__((array)[0]) game_element __attribute__((__aligned__(1))); \
		(game_element *)GAME_ELEMENT_PLACE(array, i); \
	}))
#else
#define ELEMENT(array, i) (*(__typeof__(&(array)[0]))GAME_ELEMENT_PLACE(array, i))
#endif

/* The 16 bits that start 'b' bytes into 'variable' in the order of the places (b may be negative, or run past its
   end), as an lvalue. Through a packed structure: the place may be odd */
#pragma pack(push, 1)
struct game_across16
{
	uint16_t value;
};
#pragma pack(pop)
#if GAME_BIG_ENDIAN
#define GAME_ACROSS16_AT(variable, b) ((intptr_t)(b))
#else
#define GAME_ACROSS16_AT(variable, b) ((intptr_t)sizeof(variable) - (intptr_t)(b) - 2)
#endif
#define ACROSS16(variable, b) \
	(((struct game_across16 *)((uintptr_t)&(variable) + (uintptr_t)GAME_ACROSS16_AT(variable, b)))->value)

/* Does not compile where 'field' of struct work_ram (ram.h: the memory from MEMORY_RAM_START to 5FFF, in the order of
   the places) is not at its place on this computer */
#if GAME_BIG_ENDIAN
#define GAME_WORK_RAM_OFFSET(field, place) ((size_t)((place) - MEMORY_RAM_START))
#else
#define GAME_WORK_RAM_OFFSET(field, place) \
	((size_t)(MEMORY_DATA - (place)) - sizeof(((struct work_ram *)0)->field))
#endif
#define WORK_RAM_PLACE(field, place) \
	_Static_assert(offsetof(struct work_ram, field) == GAME_WORK_RAM_OFFSET(field, place), \
		#field " is not at its place in the memory")

/* One after another, up: a copy over itself, one place on, spreads the first byte */
static inline void copy_bytes(uint32_t to, uint32_t from, uint32_t count)
{
	for (; count != 0u; count--)
		put_byte(to++, byte_at(from++));
}

static inline void fill_bytes(uint32_t place, uint32_t value, uint32_t count)
{
	for (; count != 0u; count--)
		put_byte(place++, value);
}

static inline void fill_words(uint32_t place, uint32_t value, uint32_t count)
{
	for (; count != 0u; count--, place += 2u)
		put_word(place, value);
}

/* The bytes from one field to another, both of them included, wherever the computer has the first one */
static inline void clear_between(void *first, size_t first_size, void *last, size_t last_size)
{
	uint8_t *one = (uint8_t *)first, *other = (uint8_t *)last;

	if (one < other)
		memset(one, 0, (size_t)(other - one) + last_size);
	else
		memset(other, 0, (size_t)(one - other) + first_size);
}

/* A record's fields cleared, from one to another in the order of their places */
#define CLEAR_FIELDS(record, first, last) \
	clear_between(&(record)->first, sizeof((record)->first), &(record)->last, sizeof((record)->last))

/* The same fields of a record, given to another of its kind */
static inline void copy_between(void *to_first, void *to_last, const void *first, size_t first_size, const void *last,
	size_t last_size)
{
	const uint8_t *one = (const uint8_t *)first, *other = (const uint8_t *)last;

	if (one < other)
		memmove(to_first, one, (size_t)(other - one) + last_size);
	else
		memmove(to_last, other, (size_t)(one - other) + first_size);
}

#define COPY_FIELDS(to, from, first, last) \
	copy_between(&(to)->first, &(to)->last, &(from)->first, sizeof((from)->first), &(from)->last, sizeof((from)->last))

/* a word of the sprites' list, by its place (MEMORY_SPRITES on) */
static inline void put_sprite_word(uint32_t place, uint32_t word)
{
	put_word(place, word);
}

/* Bytes of the program's data, by the pointer to them, written from a place on */
static inline void put_bytes(uint32_t place, const uint8_t *bytes, uint32_t count)
{
	for (; count != 0u; count--)
		put_byte(place++, *bytes++);
}

/* ---- what the game does no more ---- */

/* The arcade's program's own functions for the sound board's latch and for its settings' chip (runtime/replaced.txt): the C has calls
   of them until its last step (tools/plain_rules/complete), and these say the types of what they are called with */
void send_sound_command(uint32_t command);
void eeprom_write(uint16_t cell);
uint16_t eeprom_read(uint8_t cell);

#endif
