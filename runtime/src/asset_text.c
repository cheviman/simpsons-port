/**
 *    Name:        asset_text.c
 *    Description: what reads the assets' files of text (asset_text.h)
 *    Version:     0.1.0
 *    Created:     01-01-2027
 *    Modified:    01-01-2027
 *    Author:      Sebastian Toyos
 *
 *    license:BSD-3-Clause
 */
#include "asset_text.h"

#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

char *read_file(const char *path, size_t *size)
{
	FILE *file = fopen(path, "rb");
	char *data;
	long length;

	if (!file)
		return NULL;
	fseek(file, 0, SEEK_END);
	length = ftell(file);
	fseek(file, 0, SEEK_SET);
	if (length < 0)
		length = 0;
	data = malloc((size_t)length + 1);
	if (data && length && fread(data, 1, (size_t)length, file) != (size_t)length)
	{
		free(data);
		data = NULL;
	}
	fclose(file);
	if (data)
	{
		data[length] = 0;
		if (size)
			*size = (size_t)length;
	}
	return data;
}

char *next_line(char **cursor)
{
	char *line = *cursor, *end;
	size_t length;

	if (!*line)
		return NULL;
	end = strchr(line, '\n');
	if (end)
	{
		*end = 0;
		*cursor = end + 1;
	}
	else
		*cursor = line + strlen(line);
	length = strlen(line);
	if (length && line[length - 1] == '\r')
		line[length - 1] = 0;
	return line;
}

int space_char(char c)
{
	return c == ' ' || c == '\t' || c == '\n' || c == '\r' || c == '\f' || c == '\v';
}

int hex_char(char c)
{
	return isxdigit((unsigned char)c) != 0;
}

char *next_token(char **cursor)
{
	char *at = *cursor, *start;

	while (space_char(*at))
		at++;
	if (!*at)
	{
		*cursor = at;
		return NULL;
	}
	start = at;
	while (*at && !space_char(*at))
		at++;
	if (*at)
		*at++ = 0;
	*cursor = at;
	return start;
}

int blank(const char *line)
{
	while (space_char(*line))
		line++;
	return !*line;
}

int hex_number(const char *text, uint32_t *value)
{
	char *end;
	unsigned long parsed;

	if (!text || !*text)
		return 0;
	parsed = strtoul(text, &end, 16);
	if (*end)
		return 0;
	*value = (uint32_t)parsed;
	return 1;
}

int decimal_number(const char *text, int32_t *value)
{
	char *end;
	long parsed;

	if (!text || !*text)
		return 0;
	parsed = strtol(text, &end, 10);
	if (*end)
		return 0;
	*value = (int32_t)parsed;
	return 1;
}
