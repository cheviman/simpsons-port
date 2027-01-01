/**
 *    Name:        assets_source.h
 *    Description: what of the player's ROM set the assets are made from, for their loaders (assets_pack.c)
 *    Version:     0.1.0
 *    Created:     01-01-2027
 *    Modified:    01-01-2027
 *    Author:      Sebastian Toyos
 *
 *    license:BSD-3-Clause
 */
#ifndef ASSETS_SOURCE_H
#define ASSETS_SOURCE_H

#include "rom_data.h"

#include <stdbool.h>

/* The programs of a version of the game, by its number (game/rules.h): 0 the World one; 1 and 2, the later ones, the Japanese one, which has
   what the game takes from either. false: there is none */
bool assets_source_version(int version, rom_version *rom);

const uint8_t *assets_source_tiles(void);
const uint8_t *assets_source_sprites(void);
const uint8_t *assets_source_samples(void);

#endif
