/**
 *    Name:        tv.c
 *    Description: the menu's screen: the TV the attract mode's last screen and the score ranking show, with the
 *                 title's logo on its screen, and the menus' song
 *    Version:     0.1.0
 *    Created:     13-11-2026
 *    Modified:    13-11-2026
 *    Author:      Sebastian Toyos
 *
 *    license:BSD-3-Clause
 *    The TV is layer B's map of scene 2, area 0 (the stage cards' TV and the score ranking's: the family watches it
 *    on the couch and then the Konami logo shows on it, attract_last_screen_start), drawn by the game itself with
 *    palette set 1's colours for layer B, as the last screen draws it. Its screen is the background colour, black here
 *    as the stage cards have it, and on it the title's logo (the title's object, kind 0E, animation 9F, with set 7's
 *    sprite colours: attract_title_draw) at a little more than half its size by the K053247's zoom (the attract's
 *    opening zooms it the same way). The menus write their lines on the screen under it (menu.c). The menus' song is
 *    the attract mode's (song 80, `attract` in tools/sound_music.py), asked for again when it ends.
 */
#include "console_internal.h"

#include "game.h"
#include "game/native_sound.h"

#define LAYER_B_LOAD        4u         /* request_palette_sets: a set's load 2, layer B's colours, */
#define SPRITES_LOAD        8u         /* and its load 3, the sprites': */
#define TV_PALETTES         1u         /* the TV's set (the last screen's), */
#define LOGO_PALETTES       7u         /* and the title's, its logo's */
#define TV_AREA             0u         /* (of MAP_HIGH_SCORES: the stage cards' TV and the score ranking's, in layer B) */
#define LAYERS_SCROLL_X     (-16)      /* the layers' x scroll the last screen draws them with */
#define LOGO_OBJECT         14         /* the title's own */
#define LOGO_KIND           0x0Eu
#define LOGO_ANIMATION      0x9Fu      /* (bit 7: from its first frame) */
#define LOGO_X              0xD0u      /* the title's x for it, */
#define LOGO_Y              0x138u     /* a little higher than the title's 128 (the TV's screen's top: a sprite's y goes up), */
#define LOGO_ZOOM           0x70u      /* and its size: 40 is the title's own, more is smaller (0.57 of it) */
#define LOGO_SHOWN          (OBJECT_SHOWN | OBJECT_ZOOMED)     /* (bit 4: drawn again each frame, at its zoom: the opening's) */
#define OVER_LAYERS         0x10u      /* attributes: its sprites' priority over the layers (the title's) */
#define MENU_SONG           0x8000u    /* song 80, the attract mode's: the menus' */
#define SONG_START_FRAMES   30         /* the song's start, its channels taken */

static int state;                  /* 0 to set up, 1 the layers clearing, 2 shown */
static int song_frames = -1;       /* frames since the song was asked for (-1: not asked) */

void tv_forget(void)
{
	state = 0;
	song_frames = -1;
}

bool tv_shown(void)
{
	return state == 2;
}

/* The title's logo on the TV's screen, smaller */
static void put_logo(void)
{
	struct object *object = &game.objects[LOGO_OBJECT];

	object->kind = LOGO_KIND;
	object->animation = LOGO_ANIMATION;
	object->animation_flags = 0x80u;
	object->x = LOGO_X;
	object->y = LOGO_Y;
	object->zoom_x = LOGO_ZOOM;
	object->zoom_y = LOGO_ZOOM;
	object->attributes = OVER_LAYERS;
	object->flags = LOGO_SHOWN;
}

void tv_frame(void)
{
	switch (state)
	{
		case 0:
			/* (as the attract's screens start: the objects cleared, the layers' clear queued, the TV's colours and
			   the logo's, its screen black) */
			clear_objects();
			clear_sprites();
			queue_job(JOB_CLEAR_SCREEN, 0u);
			request_background_colour(0u);
			request_palette_sets(LAYER_B_LOAD, TV_PALETTES);
			request_palette_sets(SPRITES_LOAD, LOGO_PALETTES);
			state = 1;
			break;
		case 1:
			if (game.layer_clear_pending != 0u)
				break;
			/* (the TV drawn into layer B as the last screen draws it: the tile banks of the attract's maps, the
			   layers' scroll) */
			game.map_scene = MAP_ATTRACT;
			game.map_area = 0u;
			set_area_tile_banks();
			attract_reset_layers();
			game.layer_a_scroll_x = LAYERS_SCROLL_X;
			game.layer_b_scroll_x = LAYERS_SCROLL_X;
			game.map_scene = MAP_HIGH_SCORES;
			game.map_area = TV_AREA;
			attract_draw_layer_b();
			put_logo();
			state = 2;
			break;
		default:
			/* (the title's logo on the menu's page alone: the other pages write over the TV's screen) */
			game.objects[LOGO_OBJECT].flags = console.page == PAGE_MENU ? LOGO_SHOWN : 0u;
			break;
	}
	if (song_frames < 0 || (++song_frames > SONG_START_FRAMES && !native_sound_song_playing()))
	{
		song_frames = 0;
		queue_sound_always(MENU_SONG);
	}
}
