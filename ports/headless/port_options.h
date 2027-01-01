/**
 *    Name:        port_options.h
 *    Description: what the port adds to the game with no screen: its options, the console version's front end, pictures
 *    Version:     0.1.0
 *    Created:     01-01-2027
 *    Modified:    01-01-2027
 *    Author:      Sebastian Toyos
 *
 *    license:BSD-3-Clause
 *    main.c is simpsons-decomp's too, with its own options; the port's are here (port_options.c says which), and it calls
 *    these at each step.
 */
#ifndef HEADLESS_PORT_OPTIONS_H
#define HEADLESS_PORT_OPTIONS_H

#include "game/cabinet.h"
#include "simpsons/state.h"

#include <stdbool.h>
#include <stdint.h>

extern const char port_usage[];

/* Whether argv[*index] is an option of the port's: taken, '*index' on its last word. A wrong one ends the program */
bool port_option(int argc, char **argv, int *index);

/* Whether one of them needs every frame drawn */
bool port_draws(void);

/* After game_reset: the console's front end set up ('program', argv[0]: its letters are beside the executable) */
void port_start(const char *program);

/* Where the script puts its controls: the game's, or the players' that the console takes them from */
struct controls *port_script_controls(void);

/* At each frame's end, the script applied: the console's turn; and then, its sound made, what is written of the frame */
void port_frame(uint64_t frame);
void port_frame_written(uint64_t frame);

void port_finish(void);

/* The port's part of a save state (NULL: none) */
extern void (*const port_state)(simpsons_state *state);

#endif
