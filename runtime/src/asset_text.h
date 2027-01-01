/**
 *    Name:        asset_text.h
 *    Description: what reads the assets' files of text: a file whole, its lines, its words and its numbers
 *    Version:     0.1.0
 *    Created:     01-01-2027
 *    Modified:    01-01-2027
 *    Author:      Sebastian Toyos
 *
 *    license:BSD-3-Clause
 */
#ifndef ASSET_TEXT_H
#define ASSET_TEXT_H

#include <stddef.h>
#include <stdint.h>

/* A file's bytes, with a 0 after them, to be freed; NULL: it cannot be read. 'size' may be NULL */
char *read_file(const char *path, size_t *size);

/* The next line of a text read whole, from '*cursor', ended in place (without its '\r'); NULL at its end */
char *next_line(char **cursor);

/* The next word of a line from '*cursor', ended in place; NULL when there is none */
char *next_token(char **cursor);

int space_char(char c);
int hex_char(char c);
int blank(const char *line);

/* The number a whole word is: 0, it is none */
int hex_number(const char *text, uint32_t *value);
int decimal_number(const char *text, int32_t *value);

#endif
