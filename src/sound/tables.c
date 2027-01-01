/**
 *    Name:        tables.c
 *    Description: the tables of the sound: its effects', its drums', the songs' tempos, and the data it reads by name from the assets
 *    Version:     0.1.0
 *    Created:     06-11-2026
 *    Modified:    01-01-2027
 *    Author:      Sebastian Toyos
 *
 *    The Simpsons (Konami, 1991): its sound, decompiled into C by
 *    tools/decompile_sound.py with the names of sound_symbols.txt.
 */
#include "sound.h"

/* the program's state */
struct driver driver;

const channel_handler effect_handlers[56] =
{
	fm_effect_01, fm_effect_02, fm_effect_03, fm_effect_04, fm_effect_05, fm_effect_06, fm_effect_07, fm_effect_08,
	fm_effect_09, fm_effect_08, fm_effect_09, fm_effect_0c, fm_effect_0d, fm_effect_0e, fm_effect_0f, fm_effect_10,
	fm_effect_11, fm_effect_12, fm_effect_13, fm_effect_14, fm_effect_15, fm_effect_16, fm_effect_17, fm_effect_18,
	fm_effect_19, fm_effect_1a, fm_effect_1b, fm_effect_1c, fm_effect_1d, fm_effect_1e, fm_effect_1f, fm_effect_20,
	fm_effect_21, fm_effect_22, fm_effect_23, fm_effect_24, fm_effect_25, fm_effect_26, fm_effect_27, fm_effect_28,
	fm_effect_29, fm_effect_2a, fm_effect_2b, fm_effect_2c, fm_effect_2d, fm_effect_2e, fm_effect_2f, fm_effect_30,
	fm_effect_31, fm_effect_32, fm_effect_33, fm_effect_34, fm_effect_35, fm_effect_36, fm_effect_37, fm_effect_38,
};

const channel_handler effect_handlers_2[60] =
{
	pcm_effect_3f_00, pcm_effect_3f_01, pcm_effect_3f_02, pcm_effect_3f_03, pcm_effect_3f_04, pcm_effect_3f_05,
	pcm_effect_3f_06, pcm_effect_3f_07, pcm_effect_3f_08, pcm_effect_3f_09, pcm_effect_3f_0a, pcm_effect_3f_0b,
	pcm_effect_3f_0c, pcm_effect_3f_0d, pcm_effect_3f_0e, pcm_effect_3f_0f, pcm_effect_3f_10, pcm_effect_3f_11,
	pcm_effect_3f_12, pcm_effect_3f_13, pcm_effect_3f_14, pcm_effect_3f_15, pcm_effect_3f_16, pcm_effect_3f_17,
	pcm_effect_3f_18, pcm_effect_3f_19, pcm_effect_3f_1a, pcm_effect_3f_1b, pcm_effect_3f_1c, pcm_effect_3f_1d,
	pcm_effect_3f_1e, pcm_effect_3f_1f, pcm_effect_3f_20, pcm_effect_3f_21, pcm_effect_3f_22, pcm_effect_3f_23,
	pcm_effect_3f_24, pcm_effect_3f_25, pcm_effect_3f_26, pcm_effect_3f_27, pcm_effect_3f_28, pcm_effect_3f_29,
	pcm_effect_3f_2a, pcm_effect_3f_2b, pcm_effect_3f_2c, pcm_effect_3f_2d, pcm_effect_3f_2e, pcm_effect_3f_2f,
	pcm_effect_3f_30, pcm_effect_3f_31, pcm_effect_3f_32, pcm_effect_3f_33, pcm_effect_3f_34, pcm_effect_3f_35,
	pcm_effect_3f_36, pcm_effect_3f_37, pcm_effect_3f_38, pcm_effect_3f_39, pcm_effect_3f_3a, pcm_effect_3f_3b,
};

const channel_handler effect_handlers_40[64] =
{
	pcm_effect_40, pcm_effect_41, pcm_effect_42, pcm_effect_43, pcm_effect_44, pcm_effect_45, pcm_effect_46,
	pcm_effect_47, pcm_effect_48, pcm_effect_49, pcm_effect_4a, pcm_effect_4b, pcm_effect_4c, pcm_effect_4d,
	pcm_effect_4e, pcm_effect_4f, pcm_effect_50, pcm_effect_51, pcm_effect_52, pcm_effect_53, pcm_effect_54,
	pcm_effect_55, pcm_effect_56, pcm_effect_57, pcm_effect_58, pcm_effect_59, pcm_effect_5a, pcm_effect_5b,
	pcm_effect_5c, pcm_effect_5d, pcm_effect_5e, pcm_effect_5f, pcm_effect_60, pcm_effect_61, pcm_effect_62,
	pcm_effect_63, pcm_effect_64, pcm_effect_65, pcm_effect_66, pcm_effect_67, pcm_effect_68, pcm_effect_69,
	pcm_effect_6a, pcm_effect_6b, pcm_effect_6c, pcm_effect_6d, pcm_effect_6e, pcm_effect_6f, pcm_effect_70,
	pcm_effect_71, pcm_effect_72, pcm_effect_73, pcm_effect_74, pcm_effect_75, pcm_effect_76, pcm_effect_77,
	pcm_effect_78, pcm_effect_79, pcm_effect_7a, pcm_effect_7b, pcm_effect_7c, pcm_effect_7d, pcm_effect_7e,
	pcm_effect_7f,
};

const channel_handler fm_drum_kits[2][16] =
{
	{
		channel_idle, fm_drum_1_1, fm_drum_1_2, fm_drum_1_3, fm_drum_1_4, fm_drum_1_5, fm_drum_1_6, fm_drum_1_7,
		fm_drum_1_8, fm_drum_1_9, fm_drum_1_9, fm_drum_1_9, fm_drum_1_9, fm_drum_1_9, fm_drum_1_9, fm_drum_1_9,
	},
	{
		channel_idle, fm_drum_2_1, fm_drum_2_2, fm_drum_2_3, fm_drum_2_4, fm_drum_2_5, fm_drum_2_6, fm_drum_2_6,
		fm_drum_2_6, fm_drum_2_6, fm_drum_2_6, fm_drum_2_6, fm_drum_2_6, fm_drum_2_6, fm_drum_2_6, fm_drum_2_6,
	},
};

const channel_handler pcm_drum_kits[11][16] =
{
	{
		channel_idle, pcm_drum_1_1, pcm_drum_1_2, pcm_drum_1_3, pcm_drum_1_4, pcm_drum_1_5, pcm_drum_1_6,
		pcm_drum_1_7, pcm_drum_1_8, pcm_drum_1_9, pcm_drum_1_a, pcm_drum_1_b, pcm_drum_1_c, pcm_drum_1_d,
		pcm_drum_1_d, pcm_drum_1_f,
	},
	{
		channel_idle, pcm_drum_2_1, pcm_drum_2_2, pcm_drum_2_3, pcm_drum_2_4, pcm_drum_2_5, pcm_drum_2_6,
		pcm_drum_2_7, pcm_drum_2_8, pcm_drum_2_9, pcm_drum_2_a, pcm_drum_2_b, pcm_drum_2_c, pcm_drum_2_d,
		pcm_drum_2_e, pcm_drum_2_f,
	},
	{
		channel_idle, pcm_drum_3_1, pcm_drum_3_2, pcm_drum_3_3, pcm_drum_3_4, pcm_drum_3_5, pcm_drum_3_6,
		pcm_drum_3_7, pcm_drum_3_8, pcm_drum_3_9, pcm_drum_3_a, pcm_drum_3_b, pcm_drum_3_c, pcm_drum_3_d,
		pcm_drum_3_e, pcm_drum_3_f,
	},
	{
		channel_idle, pcm_drum_4_1, pcm_drum_4_2, pcm_drum_4_3, pcm_drum_4_4, pcm_drum_4_5, pcm_drum_4_6,
		pcm_drum_4_7, pcm_drum_4_8, pcm_drum_4_9, pcm_drum_4_a, pcm_drum_4_b, pcm_drum_4_c, pcm_drum_4_d,
		pcm_drum_4_e, pcm_drum_4_f,
	},
	{
		channel_idle, pcm_drum_5_1, pcm_drum_5_2, pcm_drum_5_3, pcm_drum_5_4, pcm_drum_5_5, pcm_drum_5_6,
		pcm_drum_5_7, pcm_drum_5_8, pcm_drum_5_9, pcm_drum_5_a, pcm_drum_5_b, pcm_drum_5_c, pcm_drum_5_d,
		pcm_drum_5_e, pcm_drum_5_f,
	},
	{
		channel_idle, pcm_drum_6_1, pcm_drum_6_2, pcm_drum_6_3, pcm_drum_6_4, pcm_drum_6_5, pcm_drum_6_6,
		pcm_drum_6_7, pcm_drum_6_8, pcm_drum_6_9, pcm_drum_6_a, pcm_drum_6_b, pcm_drum_6_c, pcm_drum_6_d,
		pcm_drum_6_e, pcm_drum_6_f,
	},
	{
		channel_idle, pcm_drum_7_1, pcm_drum_7_2, pcm_drum_7_3, pcm_drum_7_4, pcm_drum_7_5, pcm_drum_7_6,
		pcm_drum_7_7, pcm_drum_7_8, pcm_drum_7_9, pcm_drum_7_a, pcm_drum_7_b, pcm_drum_7_c, pcm_drum_7_d,
		pcm_drum_7_e, pcm_drum_7_f,
	},
	{
		channel_idle, pcm_drum_8_1, pcm_drum_8_2, pcm_drum_8_3, pcm_drum_8_4, pcm_drum_8_5, pcm_drum_8_6,
		pcm_drum_8_7, pcm_drum_8_8, pcm_drum_8_9, pcm_drum_8_a, pcm_drum_8_b, pcm_drum_8_c, pcm_drum_8_d,
		pcm_drum_8_e, pcm_drum_8_f,
	},
	{
		channel_idle, pcm_drum_9_1, pcm_drum_9_2, pcm_drum_9_3, pcm_drum_9_4, pcm_drum_9_5, pcm_drum_9_6,
		pcm_drum_9_7, pcm_drum_9_8, pcm_drum_9_9, pcm_drum_9_a, pcm_drum_9_b, pcm_drum_9_c, pcm_drum_9_d,
		pcm_drum_9_e, pcm_drum_9_e,
	},
	{
		channel_idle, pcm_drum_a_1, pcm_drum_a_2, pcm_drum_a_3, pcm_drum_a_4, pcm_drum_a_5, pcm_drum_a_6,
		pcm_drum_a_7, pcm_drum_a_8, pcm_drum_a_9, pcm_drum_a_a, pcm_drum_a_b, pcm_drum_a_c, pcm_drum_a_d,
		pcm_drum_a_e, pcm_drum_a_f,
	},
	{
		channel_idle, pcm_drum_b_1, pcm_drum_b_2, pcm_drum_b_3, pcm_drum_b_4, pcm_drum_b_5, pcm_drum_b_6,
		pcm_drum_b_7, pcm_drum_b_8, pcm_drum_b_9, pcm_drum_b_a, pcm_drum_b_b, pcm_drum_b_c, pcm_drum_b_d,
		pcm_drum_b_e, pcm_drum_b_f,
	},
};

/* (measured, each song from its start until all its tracks had come round: docs/native_sound.md) */
const uint8_t song_slowness[SONGS] =
{
	23, 31, 33, 0, 32, 25, 45, 31, 31, 38, 51, 29, 24, 33, 28, 27,
	38, 62, 33, 42, 53, 15, 15, 29, 11, 36, 27, 35, 37, 51, 48, 0,
	8, 46, 25, 42, 21, 43, 41, 19, 29, 37, 36, 34, 25, 13, 0, 30,
};

const void *effect_priorities_data;
const void *effect_priorities_2_data;
const void *effect_priorities_40_data;
const void *effect_levels_data;
const void *fm_effect_08_pitches_data;
const void *pcm_effect_40_notes_data;
const void *pcm_effect_41_notes_data;
const void *pcm_effect_42_notes_data;
const void *random_numbers_data;
const void *carrier_masks_data;
const void *note_codes_data;
const void *fm_pitches_data;
const void *pcm_pitches_data;
const void *note_lengths_data;
const void *music_fm_instruments_data;
const void *music_pcm_instruments_data;
const void *music_pcm_transpositions_data;
const void *fm_effect_01_patch_data;
const void *fm_effect_03_patch_data;
const void *fm_effect_05_patch_data;
const void *fm_effect_07_patch_data;
const void *fm_effect_08_patch_data;
const void *fm_effect_0c_patch_data;
const void *fm_effect_0e_patch_data;
const void *fm_effect_0f_patch_data;
const void *fm_effect_10_patch_data;
const void *fm_effect_11_patch_data;
const void *fm_effect_12_patch_data;
const void *fm_effect_13_patch_data;
const void *fm_effect_14_patch_data;
const void *fm_effect_15_patch_data;
const void *fm_effect_15_patch_2_data;
const void *fm_effect_16_patch_data;
const void *fm_effect_18_patch_data;
const void *fm_effect_19_patch_data;
const void *fm_effect_1a_patch_data;
const void *fm_effect_1b_patch_data;
const void *fm_effect_1c_patch_data;
const void *fm_effect_1d_patch_data;
const void *fm_effect_1e_patch_data;
const void *fm_effect_1f_patch_data;
const void *fm_effect_20_patch_data;
const void *fm_effect_21_patch_data;
const void *fm_effect_22_patch_data;
const void *fm_effect_23_patch_data;
const void *fm_effect_24_patch_data;
const void *fm_effect_25_patch_data;
const void *fm_effect_26_patch_data;
const void *fm_effect_27_patch_data;
const void *fm_effect_28_patch_data;
const void *fm_effect_29_patch_data;
const void *fm_effect_2a_patch_data;
const void *fm_effect_2c_patch_data;
const void *fm_effect_2d_patch_data;
const void *fm_effect_2e_patch_data;
const void *fm_effect_2f_patch_data;
const void *fm_effect_30_patch_data;
const void *fm_effect_33_patch_data;
const void *fm_effect_34_patch_data;
const void *fm_effect_35_patch_data;
const void *fm_effect_36_patch_data;
const void *fm_effect_37_patch_data;
const void *fm_effect_38_patch_data;
const void *fm_drum_1_1_patch_data;
const void *fm_drum_1_2_patch_data;
const void *fm_drum_1_3_patch_data;
const void *fm_drum_1_4_patch_data;
const void *fm_drum_1_5_patch_data;
const void *fm_drum_1_6_patch_data;
const void *fm_drum_1_7_patch_data;
const void *fm_drum_1_8_patch_data;
const void *fm_drum_2_1_patch_data;
const void *fm_drum_2_2_patch_data;
const void *fm_drum_2_3_patch_data;
const void *fm_drum_2_4_patch_data;
const void *fm_drum_2_5_patch_data;
const void *pcm_effect_3f_00_patch_data;
const void *pcm_effect_3f_01_patch_data;
const void *pcm_effect_3f_02_patch_data;
const void *pcm_effect_3f_03_patch_data;
const void *pcm_effect_3f_04_patch_data;
const void *pcm_effect_3f_05_patch_data;
const void *pcm_effect_3f_06_patch_data;
const void *pcm_effect_3f_07_patch_data;
const void *pcm_effect_3f_08_patch_data;
const void *pcm_effect_3f_09_patch_data;
const void *pcm_effect_3f_0a_patch_data;
const void *pcm_effect_3f_0b_patch_data;
const void *pcm_effect_3f_0c_patch_data;
const void *pcm_effect_3f_0d_patch_data;
const void *pcm_effect_3f_0e_patch_data;
const void *pcm_effect_3f_0f_patch_data;
const void *pcm_effect_3f_10_patch_data;
const void *pcm_effect_3f_11_patch_data;
const void *pcm_effect_3f_12_patch_data;
const void *pcm_effect_3f_13_patch_data;
const void *pcm_effect_3f_14_patch_data;
const void *pcm_effect_3f_15_patch_data;
const void *pcm_effect_3f_16_patch_data;
const void *pcm_effect_3f_17_patch_data;
const void *pcm_effect_3f_18_patch_data;
const void *pcm_effect_3f_19_patch_data;
const void *pcm_effect_3f_1a_patch_data;
const void *pcm_effect_3f_1b_patch_data;
const void *pcm_effect_3f_1c_patch_data;
const void *pcm_effect_3f_1d_patch_data;
const void *pcm_effect_3f_1e_patch_data;
const void *pcm_effect_3f_1f_patch_data;
const void *pcm_effect_3f_20_patch_data;
const void *pcm_effect_3f_21_patch_data;
const void *pcm_effect_3f_22_patch_data;
const void *pcm_effect_3f_23_patch_data;
const void *pcm_effect_3f_24_patch_data;
const void *pcm_effect_3f_25_patch_data;
const void *pcm_effect_3f_26_patch_data;
const void *pcm_effect_3f_27_patch_data;
const void *pcm_effect_3f_28_patch_data;
const void *pcm_effect_3f_29_patch_data;
const void *pcm_effect_3f_2a_patch_data;
const void *pcm_effect_3f_2b_patch_data;
const void *pcm_effect_3f_2c_patch_data;
const void *pcm_effect_3f_2d_patch_data;
const void *pcm_effect_3f_2e_patch_data;
const void *pcm_effect_3f_30_patch_data;
const void *pcm_effect_3f_31_patch_data;
const void *pcm_effect_3f_32_patch_data;
const void *pcm_effect_3f_33_patch_data;
const void *pcm_effect_3f_34_patch_data;
const void *pcm_effect_3f_35_patch_data;
const void *pcm_effect_3f_36_patch_data;
const void *pcm_effect_3f_37_patch_data;
const void *pcm_effect_3f_38_patch_data;
const void *pcm_effect_3f_39_patch_data;
const void *pcm_effect_3f_3a_patch_data;
const void *pcm_effect_3f_3b_patch_data;
const void *pcm_effect_42_patch_data;
const void *pcm_effect_41_patch_data;
const void *pcm_effect_40_patch_data;
const void *pcm_effect_43_patch_data;
const void *pcm_effect_44_patch_data;
const void *pcm_effect_45_patch_data;
const void *pcm_effect_46_patch_data;
const void *pcm_effect_47_patch_data;
const void *pcm_effect_48_patch_data;
const void *pcm_effect_49_patch_data;
const void *pcm_effect_4a_patch_data;
const void *pcm_effect_4b_patch_data;
const void *pcm_effect_4c_patch_data;
const void *pcm_effect_4d_patch_data;
const void *pcm_effect_4e_patch_data;
const void *pcm_effect_4f_patch_data;
const void *pcm_effect_50_patch_data;
const void *pcm_effect_51_patch_data;
const void *pcm_effect_52_patch_data;
const void *pcm_effect_53_patch_data;
const void *pcm_effect_54_patch_data;
const void *pcm_effect_55_patch_data;
const void *pcm_effect_56_patch_data;
const void *pcm_effect_57_patch_data;
const void *pcm_effect_57_patch_2_data;
const void *pcm_effect_58_patch_data;
const void *pcm_effect_59_patch_data;
const void *pcm_effect_5a_patch_data;
const void *pcm_effect_5b_patch_data;
const void *pcm_effect_5c_patch_data;
const void *pcm_effect_5d_patch_data;
const void *pcm_effect_5e_patch_data;
const void *pcm_effect_5f_patch_data;
const void *pcm_effect_60_patch_data;
const void *pcm_effect_61_patch_data;
const void *pcm_effect_62_patch_data;
const void *pcm_effect_63_patch_data;
const void *pcm_effect_64_patch_data;
const void *pcm_effect_65_patch_data;
const void *pcm_effect_66_patch_data;
const void *pcm_effect_67_patch_data;
const void *pcm_effect_68_patch_data;
const void *pcm_effect_69_patch_data;
const void *pcm_effect_6a_patch_data;
const void *pcm_effect_6b_patch_data;
const void *pcm_effect_6c_patch_data;
const void *pcm_effect_6d_patch_data;
const void *pcm_effect_6e_patch_data;
const void *pcm_effect_6f_patch_data;
const void *pcm_effect_70_patch_data;
const void *pcm_effect_71_patch_data;
const void *pcm_effect_72_patch_data;
const void *pcm_effect_73_patch_data;
const void *pcm_effect_74_patch_data;
const void *pcm_effect_75_patch_data;
const void *pcm_effect_76_patch_data;
const void *pcm_effect_77_patch_data;
const void *pcm_effect_79_patch_data;
const void *pcm_effect_7a_patch_data;
const void *pcm_effect_7b_patch_data;
const void *pcm_effect_7c_patch_data;
const void *pcm_effect_7d_patch_data;
const void *pcm_effect_7e_patch_data;
const void *pcm_effect_7f_patch_data;
const void *pcm_drum_1_1_patch_data;
const void *pcm_drum_1_2_patch_data;
const void *pcm_drum_1_3_patch_data;
const void *pcm_drum_1_4_patch_data;
const void *pcm_drum_1_5_patch_data;
const void *pcm_drum_1_6_patch_data;
const void *pcm_drum_1_7_patch_data;
const void *pcm_drum_1_8_patch_data;
const void *pcm_drum_1_9_patch_data;
const void *pcm_drum_1_a_patch_data;
const void *pcm_drum_1_b_patch_data;
const void *pcm_drum_1_b_patch_2_data;
const void *pcm_drum_1_b_patch_3_data;
const void *pcm_drum_1_c_patch_data;
const void *pcm_drum_1_c_patch_2_data;
const void *pcm_drum_1_c_patch_3_data;
const void *pcm_drum_1_f_patch_data;
const void *pcm_drum_2_1_patch_data;
const void *pcm_drum_2_2_patch_data;
const void *pcm_drum_2_3_patch_data;
const void *pcm_drum_2_4_patch_data;
const void *pcm_drum_2_5_patch_data;
const void *pcm_drum_2_6_patch_data;
const void *pcm_drum_2_7_patch_data;
const void *pcm_drum_2_8_patch_data;
const void *pcm_drum_2_9_patch_data;
const void *pcm_drum_2_a_patch_data;
const void *pcm_drum_2_b_patch_data;
const void *pcm_drum_2_c_patch_data;
const void *pcm_drum_2_d_patch_data;
const void *pcm_drum_2_e_patch_data;
const void *pcm_drum_2_f_patch_data;
const void *pcm_drum_3_1_patch_data;
const void *pcm_drum_3_2_patch_data;
const void *pcm_drum_3_3_patch_data;
const void *pcm_drum_3_4_patch_data;
const void *pcm_drum_3_5_patch_data;
const void *pcm_drum_3_6_patch_data;
const void *pcm_drum_3_7_patch_data;
const void *pcm_drum_3_8_patch_data;
const void *pcm_drum_3_9_patch_data;
const void *pcm_drum_3_a_patch_data;
const void *pcm_drum_3_b_patch_data;
const void *pcm_drum_3_c_patch_data;
const void *pcm_drum_3_d_patch_data;
const void *pcm_drum_3_e_patch_data;
const void *pcm_drum_3_f_patch_data;
const void *pcm_drum_4_1_patch_data;
const void *pcm_drum_4_2_patch_data;
const void *pcm_drum_4_3_patch_data;
const void *pcm_drum_4_4_patch_data;
const void *pcm_drum_4_5_patch_data;
const void *pcm_drum_4_6_patch_data;
const void *pcm_drum_4_7_patch_data;
const void *pcm_drum_4_8_patch_data;
const void *pcm_drum_4_9_patch_data;
const void *pcm_drum_4_a_patch_data;
const void *pcm_drum_4_b_patch_data;
const void *pcm_drum_4_c_patch_data;
const void *pcm_drum_4_d_patch_data;
const void *pcm_drum_4_e_patch_data;
const void *pcm_drum_4_f_patch_data;
const void *pcm_drum_5_1_patch_data;
const void *pcm_drum_5_2_patch_data;
const void *pcm_drum_5_3_patch_data;
const void *pcm_drum_5_4_patch_data;
const void *pcm_drum_5_5_patch_data;
const void *pcm_drum_5_6_patch_data;
const void *pcm_drum_5_7_patch_data;
const void *pcm_drum_5_8_patch_data;
const void *pcm_drum_5_9_patch_data;
const void *pcm_drum_5_a_patch_data;
const void *pcm_drum_5_b_patch_data;
const void *pcm_drum_5_c_patch_data;
const void *pcm_drum_5_d_patch_data;
const void *pcm_drum_5_e_patch_data;
const void *pcm_drum_5_f_patch_data;
const void *pcm_drum_6_1_patch_data;
const void *pcm_drum_6_2_patch_data;
const void *pcm_drum_6_3_patch_data;
const void *pcm_drum_6_4_patch_data;
const void *pcm_drum_6_5_patch_data;
const void *pcm_drum_6_6_patch_data;
const void *pcm_drum_6_7_patch_data;
const void *pcm_drum_6_8_patch_data;
const void *pcm_drum_6_9_patch_data;
const void *pcm_drum_6_a_patch_data;
const void *pcm_drum_6_b_patch_data;
const void *pcm_drum_6_c_patch_data;
const void *pcm_drum_6_d_patch_data;
const void *pcm_drum_6_e_patch_data;
const void *pcm_drum_6_f_patch_data;
const void *pcm_drum_7_1_patch_data;
const void *pcm_drum_7_2_patch_data;
const void *pcm_drum_7_3_patch_data;
const void *pcm_drum_7_4_patch_data;
const void *pcm_drum_7_5_patch_data;
const void *pcm_drum_7_6_patch_data;
const void *pcm_drum_7_7_patch_data;
const void *pcm_drum_7_8_patch_data;
const void *pcm_drum_7_9_patch_data;
const void *pcm_drum_7_a_patch_data;
const void *pcm_drum_7_b_patch_data;
const void *pcm_drum_7_c_patch_data;
const void *pcm_drum_7_d_patch_data;
const void *pcm_drum_7_e_patch_data;
const void *pcm_drum_7_f_patch_data;
const void *pcm_drum_8_1_patch_data;
const void *pcm_drum_8_2_patch_data;
const void *pcm_drum_8_3_patch_data;
const void *pcm_drum_8_4_patch_data;
const void *pcm_drum_8_5_patch_data;
const void *pcm_drum_8_6_patch_data;
const void *pcm_drum_8_7_patch_data;
const void *pcm_drum_8_8_patch_data;
const void *pcm_drum_8_9_patch_data;
const void *pcm_drum_8_a_patch_data;
const void *pcm_drum_8_b_patch_data;
const void *pcm_drum_8_c_patch_data;
const void *pcm_drum_8_d_patch_data;
const void *pcm_drum_8_e_patch_data;
const void *pcm_drum_8_f_patch_data;
const void *pcm_drum_9_1_patch_data;
const void *pcm_drum_9_2_patch_data;
const void *pcm_drum_9_3_patch_data;
const void *pcm_drum_9_4_patch_data;
const void *pcm_drum_9_5_patch_data;
const void *pcm_drum_9_6_patch_data;
const void *pcm_drum_9_7_patch_data;
const void *pcm_drum_9_8_patch_data;
const void *pcm_drum_9_9_patch_data;
const void *pcm_drum_9_a_patch_data;
const void *pcm_drum_9_b_patch_data;
const void *pcm_drum_9_c_patch_data;
const void *pcm_drum_9_d_patch_data;
const void *pcm_drum_a_1_patch_data;
const void *pcm_drum_a_2_patch_data;
const void *pcm_drum_a_3_patch_data;
const void *pcm_drum_a_4_patch_data;
const void *pcm_drum_a_5_patch_data;
const void *pcm_drum_a_6_patch_data;
const void *pcm_drum_a_7_patch_data;
const void *pcm_drum_a_8_patch_data;
const void *pcm_drum_a_9_patch_data;
const void *pcm_drum_a_a_patch_data;
const void *pcm_drum_a_b_patch_data;
const void *pcm_drum_a_c_patch_data;
const void *pcm_drum_a_d_patch_data;
const void *pcm_drum_a_e_patch_data;
const void *pcm_drum_a_f_patch_data;
const void *pcm_drum_b_1_patch_data;
const void *pcm_drum_b_2_patch_data;
const void *pcm_drum_b_3_patch_data;
const void *pcm_drum_b_4_patch_data;
const void *pcm_drum_b_5_patch_data;
const void *pcm_drum_b_6_patch_data;
const void *pcm_drum_b_7_patch_data;
const void *pcm_drum_b_8_patch_data;
const void *pcm_drum_b_9_patch_data;
const void *pcm_drum_b_a_patch_data;
const void *pcm_drum_b_b_patch_data;
const void *pcm_drum_b_c_patch_data;
const void *pcm_drum_b_d_patch_data;
const void *pcm_drum_b_e_patch_data;
const void *pcm_drum_b_f_patch_data;
const void *samples_data;
const void *songs_data;

/* what the data are made of (game/data_lists.h): the kinds of record, each with its fields by the names the files have for
   them, where the C has each and what it is */
enum
{
	DATA_U8,
	DATA_U16,
	DATA_S16,
	DATA_EFFECT_LEVEL,
	DATA_FM_PATCH,
	DATA_PCM_PATCH,
};

static const game_field data_u8_fields[] = { { "", 0, VALUE_U8, 1, 0 } };
static const game_field data_u16_fields[] = { { "", 0, VALUE_U16, 1, 0 } };
static const game_field data_s16_fields[] = { { "", 0, VALUE_S16, 1, 0 } };
static const game_field data_effect_level_fields[] =
{
	{ "pan", offsetof(struct effect_level, pan), VALUE_U8, 1, 0 },
	{ "attenuation", offsetof(struct effect_level, attenuation), VALUE_U8, 1, 0 },
};
static const game_field data_fm_patch_fields[] =
{
	{ "connection", offsetof(struct fm_patch, connection), VALUE_U8, 1, 0 },
	{ "m1_detune_multiple", offsetof(struct fm_patch, m1_detune_multiple), VALUE_U8, 1, 0 },
	{ "m1_total_level", offsetof(struct fm_patch, m1_total_level), VALUE_U8, 1, 0 },
	{ "m1_attack", offsetof(struct fm_patch, m1_attack), VALUE_U8, 1, 0 },
	{ "m1_decay_1", offsetof(struct fm_patch, m1_decay_1), VALUE_U8, 1, 0 },
	{ "m1_decay_2", offsetof(struct fm_patch, m1_decay_2), VALUE_U8, 1, 0 },
	{ "m1_release", offsetof(struct fm_patch, m1_release), VALUE_U8, 1, 0 },
	{ "c1_detune_multiple", offsetof(struct fm_patch, c1_detune_multiple), VALUE_U8, 1, 0 },
	{ "c1_total_level", offsetof(struct fm_patch, c1_total_level), VALUE_U8, 1, 0 },
	{ "c1_attack", offsetof(struct fm_patch, c1_attack), VALUE_U8, 1, 0 },
	{ "c1_decay_1", offsetof(struct fm_patch, c1_decay_1), VALUE_U8, 1, 0 },
	{ "c1_decay_2", offsetof(struct fm_patch, c1_decay_2), VALUE_U8, 1, 0 },
	{ "c1_release", offsetof(struct fm_patch, c1_release), VALUE_U8, 1, 0 },
	{ "m2_detune_multiple", offsetof(struct fm_patch, m2_detune_multiple), VALUE_U8, 1, 0 },
	{ "m2_total_level", offsetof(struct fm_patch, m2_total_level), VALUE_U8, 1, 0 },
	{ "m2_attack", offsetof(struct fm_patch, m2_attack), VALUE_U8, 1, 0 },
	{ "m2_decay_1", offsetof(struct fm_patch, m2_decay_1), VALUE_U8, 1, 0 },
	{ "m2_decay_2", offsetof(struct fm_patch, m2_decay_2), VALUE_U8, 1, 0 },
	{ "m2_release", offsetof(struct fm_patch, m2_release), VALUE_U8, 1, 0 },
	{ "c2_detune_multiple", offsetof(struct fm_patch, c2_detune_multiple), VALUE_U8, 1, 0 },
	{ "c2_total_level", offsetof(struct fm_patch, c2_total_level), VALUE_U8, 1, 0 },
	{ "c2_attack", offsetof(struct fm_patch, c2_attack), VALUE_U8, 1, 0 },
	{ "c2_decay_1", offsetof(struct fm_patch, c2_decay_1), VALUE_U8, 1, 0 },
	{ "c2_decay_2", offsetof(struct fm_patch, c2_decay_2), VALUE_U8, 1, 0 },
	{ "c2_release", offsetof(struct fm_patch, c2_release), VALUE_U8, 1, 0 },
};
static const game_field data_pcm_patch_fields[] =
{
	{ "sample", offsetof(struct pcm_patch, sample), VALUE_U8, 1, 0 },
	{ "level", offsetof(struct pcm_patch, level), VALUE_U8, 1, 0 },
	{ "decay_step", offsetof(struct pcm_patch, decay_step), VALUE_U8, 1, 0 },
};

const game_record sound_records[] =
{
	{ "u8", sizeof(uint8_t), data_u8_fields, 1 },
	{ "u16", sizeof(uint16_t), data_u16_fields, 1 },
	{ "s16", sizeof(int16_t), data_s16_fields, 1 },
	{ "effect_level", sizeof(struct effect_level), data_effect_level_fields, 2 },
	{ "fm_patch", sizeof(struct fm_patch), data_fm_patch_fields, 25 },
	{ "pcm_patch", sizeof(struct pcm_patch), data_pcm_patch_fields, 3 },
};

const size_t sound_record_count = 6;

/* the data by its names in the assets, each with where its pointer is and what it is made of */
const sound_table sound_tables[] =
{
	{ "effect_priorities", &effect_priorities_data, 256, DATA_U8 },
	{ "effect_priorities_2", &effect_priorities_2_data, 256, DATA_U8 },
	{ "effect_priorities_40", &effect_priorities_40_data, 256, DATA_U8 },
	{ "effect_levels", &effect_levels_data, 256, DATA_EFFECT_LEVEL },
	{ "fm_effect_08_pitches", &fm_effect_08_pitches_data, 256, DATA_U16 },
	{ "pcm_effect_40_notes", &pcm_effect_40_notes_data, 256, DATA_U16 },
	{ "pcm_effect_41_notes", &pcm_effect_41_notes_data, 256, DATA_U16 },
	{ "pcm_effect_42_notes", &pcm_effect_42_notes_data, 256, DATA_U16 },
	{ "random_numbers", &random_numbers_data, 256, DATA_U8 },
	{ "carrier_masks", &carrier_masks_data, 256, DATA_U8 },
	{ "note_codes", &note_codes_data, 256, DATA_U8 },
	{ "fm_pitches", &fm_pitches_data, 256, DATA_U16 },
	{ "pcm_pitches", &pcm_pitches_data, 256, DATA_U16 },
	{ "note_lengths", &note_lengths_data, 256, DATA_U16 },
	{ "music_fm_instruments", &music_fm_instruments_data, 256, DATA_FM_PATCH },
	{ "music_pcm_instruments", &music_pcm_instruments_data, 256, DATA_PCM_PATCH },
	{ "music_pcm_transpositions", &music_pcm_transpositions_data, 256, DATA_S16 },
	{ "fm_effect_01_patch", &fm_effect_01_patch_data, 1, DATA_FM_PATCH },
	{ "fm_effect_03_patch", &fm_effect_03_patch_data, 1, DATA_FM_PATCH },
	{ "fm_effect_05_patch", &fm_effect_05_patch_data, 1, DATA_FM_PATCH },
	{ "fm_effect_07_patch", &fm_effect_07_patch_data, 1, DATA_FM_PATCH },
	{ "fm_effect_08_patch", &fm_effect_08_patch_data, 1, DATA_FM_PATCH },
	{ "fm_effect_0c_patch", &fm_effect_0c_patch_data, 1, DATA_FM_PATCH },
	{ "fm_effect_0e_patch", &fm_effect_0e_patch_data, 1, DATA_FM_PATCH },
	{ "fm_effect_0f_patch", &fm_effect_0f_patch_data, 1, DATA_FM_PATCH },
	{ "fm_effect_10_patch", &fm_effect_10_patch_data, 1, DATA_FM_PATCH },
	{ "fm_effect_11_patch", &fm_effect_11_patch_data, 1, DATA_FM_PATCH },
	{ "fm_effect_12_patch", &fm_effect_12_patch_data, 1, DATA_FM_PATCH },
	{ "fm_effect_13_patch", &fm_effect_13_patch_data, 1, DATA_FM_PATCH },
	{ "fm_effect_14_patch", &fm_effect_14_patch_data, 1, DATA_FM_PATCH },
	{ "fm_effect_15_patch", &fm_effect_15_patch_data, 1, DATA_FM_PATCH },
	{ "fm_effect_15_patch_2", &fm_effect_15_patch_2_data, 1, DATA_FM_PATCH },
	{ "fm_effect_16_patch", &fm_effect_16_patch_data, 1, DATA_FM_PATCH },
	{ "fm_effect_18_patch", &fm_effect_18_patch_data, 1, DATA_FM_PATCH },
	{ "fm_effect_19_patch", &fm_effect_19_patch_data, 1, DATA_FM_PATCH },
	{ "fm_effect_1a_patch", &fm_effect_1a_patch_data, 1, DATA_FM_PATCH },
	{ "fm_effect_1b_patch", &fm_effect_1b_patch_data, 1, DATA_FM_PATCH },
	{ "fm_effect_1c_patch", &fm_effect_1c_patch_data, 1, DATA_FM_PATCH },
	{ "fm_effect_1d_patch", &fm_effect_1d_patch_data, 1, DATA_FM_PATCH },
	{ "fm_effect_1e_patch", &fm_effect_1e_patch_data, 1, DATA_FM_PATCH },
	{ "fm_effect_1f_patch", &fm_effect_1f_patch_data, 1, DATA_FM_PATCH },
	{ "fm_effect_20_patch", &fm_effect_20_patch_data, 1, DATA_FM_PATCH },
	{ "fm_effect_21_patch", &fm_effect_21_patch_data, 1, DATA_FM_PATCH },
	{ "fm_effect_22_patch", &fm_effect_22_patch_data, 1, DATA_FM_PATCH },
	{ "fm_effect_23_patch", &fm_effect_23_patch_data, 1, DATA_FM_PATCH },
	{ "fm_effect_24_patch", &fm_effect_24_patch_data, 1, DATA_FM_PATCH },
	{ "fm_effect_25_patch", &fm_effect_25_patch_data, 1, DATA_FM_PATCH },
	{ "fm_effect_26_patch", &fm_effect_26_patch_data, 1, DATA_FM_PATCH },
	{ "fm_effect_27_patch", &fm_effect_27_patch_data, 1, DATA_FM_PATCH },
	{ "fm_effect_28_patch", &fm_effect_28_patch_data, 1, DATA_FM_PATCH },
	{ "fm_effect_29_patch", &fm_effect_29_patch_data, 1, DATA_FM_PATCH },
	{ "fm_effect_2a_patch", &fm_effect_2a_patch_data, 1, DATA_FM_PATCH },
	{ "fm_effect_2c_patch", &fm_effect_2c_patch_data, 1, DATA_FM_PATCH },
	{ "fm_effect_2d_patch", &fm_effect_2d_patch_data, 1, DATA_FM_PATCH },
	{ "fm_effect_2e_patch", &fm_effect_2e_patch_data, 1, DATA_FM_PATCH },
	{ "fm_effect_2f_patch", &fm_effect_2f_patch_data, 1, DATA_FM_PATCH },
	{ "fm_effect_30_patch", &fm_effect_30_patch_data, 1, DATA_FM_PATCH },
	{ "fm_effect_33_patch", &fm_effect_33_patch_data, 1, DATA_FM_PATCH },
	{ "fm_effect_34_patch", &fm_effect_34_patch_data, 1, DATA_FM_PATCH },
	{ "fm_effect_35_patch", &fm_effect_35_patch_data, 1, DATA_FM_PATCH },
	{ "fm_effect_36_patch", &fm_effect_36_patch_data, 1, DATA_FM_PATCH },
	{ "fm_effect_37_patch", &fm_effect_37_patch_data, 1, DATA_FM_PATCH },
	{ "fm_effect_38_patch", &fm_effect_38_patch_data, 1, DATA_FM_PATCH },
	{ "fm_drum_1_1_patch", &fm_drum_1_1_patch_data, 1, DATA_FM_PATCH },
	{ "fm_drum_1_2_patch", &fm_drum_1_2_patch_data, 1, DATA_FM_PATCH },
	{ "fm_drum_1_3_patch", &fm_drum_1_3_patch_data, 1, DATA_FM_PATCH },
	{ "fm_drum_1_4_patch", &fm_drum_1_4_patch_data, 1, DATA_FM_PATCH },
	{ "fm_drum_1_5_patch", &fm_drum_1_5_patch_data, 1, DATA_FM_PATCH },
	{ "fm_drum_1_6_patch", &fm_drum_1_6_patch_data, 1, DATA_FM_PATCH },
	{ "fm_drum_1_7_patch", &fm_drum_1_7_patch_data, 1, DATA_FM_PATCH },
	{ "fm_drum_1_8_patch", &fm_drum_1_8_patch_data, 1, DATA_FM_PATCH },
	{ "fm_drum_2_1_patch", &fm_drum_2_1_patch_data, 1, DATA_FM_PATCH },
	{ "fm_drum_2_2_patch", &fm_drum_2_2_patch_data, 1, DATA_FM_PATCH },
	{ "fm_drum_2_3_patch", &fm_drum_2_3_patch_data, 1, DATA_FM_PATCH },
	{ "fm_drum_2_4_patch", &fm_drum_2_4_patch_data, 1, DATA_FM_PATCH },
	{ "fm_drum_2_5_patch", &fm_drum_2_5_patch_data, 1, DATA_FM_PATCH },
	{ "pcm_effect_3f_00_patch", &pcm_effect_3f_00_patch_data, 1, DATA_PCM_PATCH },
	{ "pcm_effect_3f_01_patch", &pcm_effect_3f_01_patch_data, 1, DATA_PCM_PATCH },
	{ "pcm_effect_3f_02_patch", &pcm_effect_3f_02_patch_data, 1, DATA_PCM_PATCH },
	{ "pcm_effect_3f_03_patch", &pcm_effect_3f_03_patch_data, 1, DATA_PCM_PATCH },
	{ "pcm_effect_3f_04_patch", &pcm_effect_3f_04_patch_data, 1, DATA_PCM_PATCH },
	{ "pcm_effect_3f_05_patch", &pcm_effect_3f_05_patch_data, 1, DATA_PCM_PATCH },
	{ "pcm_effect_3f_06_patch", &pcm_effect_3f_06_patch_data, 1, DATA_PCM_PATCH },
	{ "pcm_effect_3f_07_patch", &pcm_effect_3f_07_patch_data, 1, DATA_PCM_PATCH },
	{ "pcm_effect_3f_08_patch", &pcm_effect_3f_08_patch_data, 1, DATA_PCM_PATCH },
	{ "pcm_effect_3f_09_patch", &pcm_effect_3f_09_patch_data, 1, DATA_PCM_PATCH },
	{ "pcm_effect_3f_0a_patch", &pcm_effect_3f_0a_patch_data, 1, DATA_PCM_PATCH },
	{ "pcm_effect_3f_0b_patch", &pcm_effect_3f_0b_patch_data, 1, DATA_PCM_PATCH },
	{ "pcm_effect_3f_0c_patch", &pcm_effect_3f_0c_patch_data, 1, DATA_PCM_PATCH },
	{ "pcm_effect_3f_0d_patch", &pcm_effect_3f_0d_patch_data, 1, DATA_PCM_PATCH },
	{ "pcm_effect_3f_0e_patch", &pcm_effect_3f_0e_patch_data, 1, DATA_PCM_PATCH },
	{ "pcm_effect_3f_0f_patch", &pcm_effect_3f_0f_patch_data, 1, DATA_PCM_PATCH },
	{ "pcm_effect_3f_10_patch", &pcm_effect_3f_10_patch_data, 1, DATA_PCM_PATCH },
	{ "pcm_effect_3f_11_patch", &pcm_effect_3f_11_patch_data, 1, DATA_PCM_PATCH },
	{ "pcm_effect_3f_12_patch", &pcm_effect_3f_12_patch_data, 1, DATA_PCM_PATCH },
	{ "pcm_effect_3f_13_patch", &pcm_effect_3f_13_patch_data, 1, DATA_PCM_PATCH },
	{ "pcm_effect_3f_14_patch", &pcm_effect_3f_14_patch_data, 1, DATA_PCM_PATCH },
	{ "pcm_effect_3f_15_patch", &pcm_effect_3f_15_patch_data, 1, DATA_PCM_PATCH },
	{ "pcm_effect_3f_16_patch", &pcm_effect_3f_16_patch_data, 1, DATA_PCM_PATCH },
	{ "pcm_effect_3f_17_patch", &pcm_effect_3f_17_patch_data, 1, DATA_PCM_PATCH },
	{ "pcm_effect_3f_18_patch", &pcm_effect_3f_18_patch_data, 1, DATA_PCM_PATCH },
	{ "pcm_effect_3f_19_patch", &pcm_effect_3f_19_patch_data, 1, DATA_PCM_PATCH },
	{ "pcm_effect_3f_1a_patch", &pcm_effect_3f_1a_patch_data, 1, DATA_PCM_PATCH },
	{ "pcm_effect_3f_1b_patch", &pcm_effect_3f_1b_patch_data, 1, DATA_PCM_PATCH },
	{ "pcm_effect_3f_1c_patch", &pcm_effect_3f_1c_patch_data, 1, DATA_PCM_PATCH },
	{ "pcm_effect_3f_1d_patch", &pcm_effect_3f_1d_patch_data, 1, DATA_PCM_PATCH },
	{ "pcm_effect_3f_1e_patch", &pcm_effect_3f_1e_patch_data, 1, DATA_PCM_PATCH },
	{ "pcm_effect_3f_1f_patch", &pcm_effect_3f_1f_patch_data, 1, DATA_PCM_PATCH },
	{ "pcm_effect_3f_20_patch", &pcm_effect_3f_20_patch_data, 1, DATA_PCM_PATCH },
	{ "pcm_effect_3f_21_patch", &pcm_effect_3f_21_patch_data, 1, DATA_PCM_PATCH },
	{ "pcm_effect_3f_22_patch", &pcm_effect_3f_22_patch_data, 1, DATA_PCM_PATCH },
	{ "pcm_effect_3f_23_patch", &pcm_effect_3f_23_patch_data, 1, DATA_PCM_PATCH },
	{ "pcm_effect_3f_24_patch", &pcm_effect_3f_24_patch_data, 1, DATA_PCM_PATCH },
	{ "pcm_effect_3f_25_patch", &pcm_effect_3f_25_patch_data, 1, DATA_PCM_PATCH },
	{ "pcm_effect_3f_26_patch", &pcm_effect_3f_26_patch_data, 1, DATA_PCM_PATCH },
	{ "pcm_effect_3f_27_patch", &pcm_effect_3f_27_patch_data, 1, DATA_PCM_PATCH },
	{ "pcm_effect_3f_28_patch", &pcm_effect_3f_28_patch_data, 1, DATA_PCM_PATCH },
	{ "pcm_effect_3f_29_patch", &pcm_effect_3f_29_patch_data, 1, DATA_PCM_PATCH },
	{ "pcm_effect_3f_2a_patch", &pcm_effect_3f_2a_patch_data, 1, DATA_PCM_PATCH },
	{ "pcm_effect_3f_2b_patch", &pcm_effect_3f_2b_patch_data, 1, DATA_PCM_PATCH },
	{ "pcm_effect_3f_2c_patch", &pcm_effect_3f_2c_patch_data, 1, DATA_PCM_PATCH },
	{ "pcm_effect_3f_2d_patch", &pcm_effect_3f_2d_patch_data, 1, DATA_PCM_PATCH },
	{ "pcm_effect_3f_2e_patch", &pcm_effect_3f_2e_patch_data, 1, DATA_PCM_PATCH },
	{ "pcm_effect_3f_30_patch", &pcm_effect_3f_30_patch_data, 1, DATA_PCM_PATCH },
	{ "pcm_effect_3f_31_patch", &pcm_effect_3f_31_patch_data, 1, DATA_PCM_PATCH },
	{ "pcm_effect_3f_32_patch", &pcm_effect_3f_32_patch_data, 1, DATA_PCM_PATCH },
	{ "pcm_effect_3f_33_patch", &pcm_effect_3f_33_patch_data, 1, DATA_PCM_PATCH },
	{ "pcm_effect_3f_34_patch", &pcm_effect_3f_34_patch_data, 1, DATA_PCM_PATCH },
	{ "pcm_effect_3f_35_patch", &pcm_effect_3f_35_patch_data, 1, DATA_PCM_PATCH },
	{ "pcm_effect_3f_36_patch", &pcm_effect_3f_36_patch_data, 1, DATA_PCM_PATCH },
	{ "pcm_effect_3f_37_patch", &pcm_effect_3f_37_patch_data, 1, DATA_PCM_PATCH },
	{ "pcm_effect_3f_38_patch", &pcm_effect_3f_38_patch_data, 1, DATA_PCM_PATCH },
	{ "pcm_effect_3f_39_patch", &pcm_effect_3f_39_patch_data, 1, DATA_PCM_PATCH },
	{ "pcm_effect_3f_3a_patch", &pcm_effect_3f_3a_patch_data, 1, DATA_PCM_PATCH },
	{ "pcm_effect_3f_3b_patch", &pcm_effect_3f_3b_patch_data, 1, DATA_PCM_PATCH },
	{ "pcm_effect_42_patch", &pcm_effect_42_patch_data, 1, DATA_PCM_PATCH },
	{ "pcm_effect_41_patch", &pcm_effect_41_patch_data, 1, DATA_PCM_PATCH },
	{ "pcm_effect_40_patch", &pcm_effect_40_patch_data, 1, DATA_PCM_PATCH },
	{ "pcm_effect_43_patch", &pcm_effect_43_patch_data, 1, DATA_PCM_PATCH },
	{ "pcm_effect_44_patch", &pcm_effect_44_patch_data, 1, DATA_PCM_PATCH },
	{ "pcm_effect_45_patch", &pcm_effect_45_patch_data, 1, DATA_PCM_PATCH },
	{ "pcm_effect_46_patch", &pcm_effect_46_patch_data, 1, DATA_PCM_PATCH },
	{ "pcm_effect_47_patch", &pcm_effect_47_patch_data, 1, DATA_PCM_PATCH },
	{ "pcm_effect_48_patch", &pcm_effect_48_patch_data, 1, DATA_PCM_PATCH },
	{ "pcm_effect_49_patch", &pcm_effect_49_patch_data, 1, DATA_PCM_PATCH },
	{ "pcm_effect_4a_patch", &pcm_effect_4a_patch_data, 1, DATA_PCM_PATCH },
	{ "pcm_effect_4b_patch", &pcm_effect_4b_patch_data, 1, DATA_PCM_PATCH },
	{ "pcm_effect_4c_patch", &pcm_effect_4c_patch_data, 1, DATA_PCM_PATCH },
	{ "pcm_effect_4d_patch", &pcm_effect_4d_patch_data, 1, DATA_PCM_PATCH },
	{ "pcm_effect_4e_patch", &pcm_effect_4e_patch_data, 1, DATA_PCM_PATCH },
	{ "pcm_effect_4f_patch", &pcm_effect_4f_patch_data, 1, DATA_PCM_PATCH },
	{ "pcm_effect_50_patch", &pcm_effect_50_patch_data, 1, DATA_PCM_PATCH },
	{ "pcm_effect_51_patch", &pcm_effect_51_patch_data, 1, DATA_PCM_PATCH },
	{ "pcm_effect_52_patch", &pcm_effect_52_patch_data, 1, DATA_PCM_PATCH },
	{ "pcm_effect_53_patch", &pcm_effect_53_patch_data, 1, DATA_PCM_PATCH },
	{ "pcm_effect_54_patch", &pcm_effect_54_patch_data, 1, DATA_PCM_PATCH },
	{ "pcm_effect_55_patch", &pcm_effect_55_patch_data, 1, DATA_PCM_PATCH },
	{ "pcm_effect_56_patch", &pcm_effect_56_patch_data, 1, DATA_PCM_PATCH },
	{ "pcm_effect_57_patch", &pcm_effect_57_patch_data, 1, DATA_PCM_PATCH },
	{ "pcm_effect_57_patch_2", &pcm_effect_57_patch_2_data, 1, DATA_PCM_PATCH },
	{ "pcm_effect_58_patch", &pcm_effect_58_patch_data, 1, DATA_PCM_PATCH },
	{ "pcm_effect_59_patch", &pcm_effect_59_patch_data, 1, DATA_PCM_PATCH },
	{ "pcm_effect_5a_patch", &pcm_effect_5a_patch_data, 1, DATA_PCM_PATCH },
	{ "pcm_effect_5b_patch", &pcm_effect_5b_patch_data, 1, DATA_PCM_PATCH },
	{ "pcm_effect_5c_patch", &pcm_effect_5c_patch_data, 1, DATA_PCM_PATCH },
	{ "pcm_effect_5d_patch", &pcm_effect_5d_patch_data, 1, DATA_PCM_PATCH },
	{ "pcm_effect_5e_patch", &pcm_effect_5e_patch_data, 1, DATA_PCM_PATCH },
	{ "pcm_effect_5f_patch", &pcm_effect_5f_patch_data, 1, DATA_PCM_PATCH },
	{ "pcm_effect_60_patch", &pcm_effect_60_patch_data, 1, DATA_PCM_PATCH },
	{ "pcm_effect_61_patch", &pcm_effect_61_patch_data, 1, DATA_PCM_PATCH },
	{ "pcm_effect_62_patch", &pcm_effect_62_patch_data, 1, DATA_PCM_PATCH },
	{ "pcm_effect_63_patch", &pcm_effect_63_patch_data, 1, DATA_PCM_PATCH },
	{ "pcm_effect_64_patch", &pcm_effect_64_patch_data, 1, DATA_PCM_PATCH },
	{ "pcm_effect_65_patch", &pcm_effect_65_patch_data, 1, DATA_PCM_PATCH },
	{ "pcm_effect_66_patch", &pcm_effect_66_patch_data, 1, DATA_PCM_PATCH },
	{ "pcm_effect_67_patch", &pcm_effect_67_patch_data, 1, DATA_PCM_PATCH },
	{ "pcm_effect_68_patch", &pcm_effect_68_patch_data, 1, DATA_PCM_PATCH },
	{ "pcm_effect_69_patch", &pcm_effect_69_patch_data, 1, DATA_PCM_PATCH },
	{ "pcm_effect_6a_patch", &pcm_effect_6a_patch_data, 1, DATA_PCM_PATCH },
	{ "pcm_effect_6b_patch", &pcm_effect_6b_patch_data, 1, DATA_PCM_PATCH },
	{ "pcm_effect_6c_patch", &pcm_effect_6c_patch_data, 1, DATA_PCM_PATCH },
	{ "pcm_effect_6d_patch", &pcm_effect_6d_patch_data, 1, DATA_PCM_PATCH },
	{ "pcm_effect_6e_patch", &pcm_effect_6e_patch_data, 1, DATA_PCM_PATCH },
	{ "pcm_effect_6f_patch", &pcm_effect_6f_patch_data, 1, DATA_PCM_PATCH },
	{ "pcm_effect_70_patch", &pcm_effect_70_patch_data, 1, DATA_PCM_PATCH },
	{ "pcm_effect_71_patch", &pcm_effect_71_patch_data, 1, DATA_PCM_PATCH },
	{ "pcm_effect_72_patch", &pcm_effect_72_patch_data, 1, DATA_PCM_PATCH },
	{ "pcm_effect_73_patch", &pcm_effect_73_patch_data, 1, DATA_PCM_PATCH },
	{ "pcm_effect_74_patch", &pcm_effect_74_patch_data, 1, DATA_PCM_PATCH },
	{ "pcm_effect_75_patch", &pcm_effect_75_patch_data, 1, DATA_PCM_PATCH },
	{ "pcm_effect_76_patch", &pcm_effect_76_patch_data, 1, DATA_PCM_PATCH },
	{ "pcm_effect_77_patch", &pcm_effect_77_patch_data, 1, DATA_PCM_PATCH },
	{ "pcm_effect_79_patch", &pcm_effect_79_patch_data, 1, DATA_PCM_PATCH },
	{ "pcm_effect_7a_patch", &pcm_effect_7a_patch_data, 1, DATA_PCM_PATCH },
	{ "pcm_effect_7b_patch", &pcm_effect_7b_patch_data, 1, DATA_PCM_PATCH },
	{ "pcm_effect_7c_patch", &pcm_effect_7c_patch_data, 1, DATA_PCM_PATCH },
	{ "pcm_effect_7d_patch", &pcm_effect_7d_patch_data, 1, DATA_PCM_PATCH },
	{ "pcm_effect_7e_patch", &pcm_effect_7e_patch_data, 1, DATA_PCM_PATCH },
	{ "pcm_effect_7f_patch", &pcm_effect_7f_patch_data, 1, DATA_PCM_PATCH },
	{ "pcm_drum_1_1_patch", &pcm_drum_1_1_patch_data, 1, DATA_PCM_PATCH },
	{ "pcm_drum_1_2_patch", &pcm_drum_1_2_patch_data, 1, DATA_PCM_PATCH },
	{ "pcm_drum_1_3_patch", &pcm_drum_1_3_patch_data, 1, DATA_PCM_PATCH },
	{ "pcm_drum_1_4_patch", &pcm_drum_1_4_patch_data, 1, DATA_PCM_PATCH },
	{ "pcm_drum_1_5_patch", &pcm_drum_1_5_patch_data, 1, DATA_PCM_PATCH },
	{ "pcm_drum_1_6_patch", &pcm_drum_1_6_patch_data, 1, DATA_PCM_PATCH },
	{ "pcm_drum_1_7_patch", &pcm_drum_1_7_patch_data, 1, DATA_PCM_PATCH },
	{ "pcm_drum_1_8_patch", &pcm_drum_1_8_patch_data, 1, DATA_PCM_PATCH },
	{ "pcm_drum_1_9_patch", &pcm_drum_1_9_patch_data, 1, DATA_PCM_PATCH },
	{ "pcm_drum_1_a_patch", &pcm_drum_1_a_patch_data, 1, DATA_PCM_PATCH },
	{ "pcm_drum_1_b_patch", &pcm_drum_1_b_patch_data, 1, DATA_PCM_PATCH },
	{ "pcm_drum_1_b_patch_2", &pcm_drum_1_b_patch_2_data, 1, DATA_PCM_PATCH },
	{ "pcm_drum_1_b_patch_3", &pcm_drum_1_b_patch_3_data, 1, DATA_PCM_PATCH },
	{ "pcm_drum_1_c_patch", &pcm_drum_1_c_patch_data, 1, DATA_PCM_PATCH },
	{ "pcm_drum_1_c_patch_2", &pcm_drum_1_c_patch_2_data, 1, DATA_PCM_PATCH },
	{ "pcm_drum_1_c_patch_3", &pcm_drum_1_c_patch_3_data, 1, DATA_PCM_PATCH },
	{ "pcm_drum_1_f_patch", &pcm_drum_1_f_patch_data, 1, DATA_PCM_PATCH },
	{ "pcm_drum_2_1_patch", &pcm_drum_2_1_patch_data, 1, DATA_PCM_PATCH },
	{ "pcm_drum_2_2_patch", &pcm_drum_2_2_patch_data, 1, DATA_PCM_PATCH },
	{ "pcm_drum_2_3_patch", &pcm_drum_2_3_patch_data, 1, DATA_PCM_PATCH },
	{ "pcm_drum_2_4_patch", &pcm_drum_2_4_patch_data, 1, DATA_PCM_PATCH },
	{ "pcm_drum_2_5_patch", &pcm_drum_2_5_patch_data, 1, DATA_PCM_PATCH },
	{ "pcm_drum_2_6_patch", &pcm_drum_2_6_patch_data, 1, DATA_PCM_PATCH },
	{ "pcm_drum_2_7_patch", &pcm_drum_2_7_patch_data, 1, DATA_PCM_PATCH },
	{ "pcm_drum_2_8_patch", &pcm_drum_2_8_patch_data, 1, DATA_PCM_PATCH },
	{ "pcm_drum_2_9_patch", &pcm_drum_2_9_patch_data, 1, DATA_PCM_PATCH },
	{ "pcm_drum_2_a_patch", &pcm_drum_2_a_patch_data, 1, DATA_PCM_PATCH },
	{ "pcm_drum_2_b_patch", &pcm_drum_2_b_patch_data, 1, DATA_PCM_PATCH },
	{ "pcm_drum_2_c_patch", &pcm_drum_2_c_patch_data, 1, DATA_PCM_PATCH },
	{ "pcm_drum_2_d_patch", &pcm_drum_2_d_patch_data, 1, DATA_PCM_PATCH },
	{ "pcm_drum_2_e_patch", &pcm_drum_2_e_patch_data, 1, DATA_PCM_PATCH },
	{ "pcm_drum_2_f_patch", &pcm_drum_2_f_patch_data, 1, DATA_PCM_PATCH },
	{ "pcm_drum_3_1_patch", &pcm_drum_3_1_patch_data, 1, DATA_PCM_PATCH },
	{ "pcm_drum_3_2_patch", &pcm_drum_3_2_patch_data, 1, DATA_PCM_PATCH },
	{ "pcm_drum_3_3_patch", &pcm_drum_3_3_patch_data, 1, DATA_PCM_PATCH },
	{ "pcm_drum_3_4_patch", &pcm_drum_3_4_patch_data, 1, DATA_PCM_PATCH },
	{ "pcm_drum_3_5_patch", &pcm_drum_3_5_patch_data, 1, DATA_PCM_PATCH },
	{ "pcm_drum_3_6_patch", &pcm_drum_3_6_patch_data, 1, DATA_PCM_PATCH },
	{ "pcm_drum_3_7_patch", &pcm_drum_3_7_patch_data, 1, DATA_PCM_PATCH },
	{ "pcm_drum_3_8_patch", &pcm_drum_3_8_patch_data, 1, DATA_PCM_PATCH },
	{ "pcm_drum_3_9_patch", &pcm_drum_3_9_patch_data, 1, DATA_PCM_PATCH },
	{ "pcm_drum_3_a_patch", &pcm_drum_3_a_patch_data, 1, DATA_PCM_PATCH },
	{ "pcm_drum_3_b_patch", &pcm_drum_3_b_patch_data, 1, DATA_PCM_PATCH },
	{ "pcm_drum_3_c_patch", &pcm_drum_3_c_patch_data, 1, DATA_PCM_PATCH },
	{ "pcm_drum_3_d_patch", &pcm_drum_3_d_patch_data, 1, DATA_PCM_PATCH },
	{ "pcm_drum_3_e_patch", &pcm_drum_3_e_patch_data, 1, DATA_PCM_PATCH },
	{ "pcm_drum_3_f_patch", &pcm_drum_3_f_patch_data, 1, DATA_PCM_PATCH },
	{ "pcm_drum_4_1_patch", &pcm_drum_4_1_patch_data, 1, DATA_PCM_PATCH },
	{ "pcm_drum_4_2_patch", &pcm_drum_4_2_patch_data, 1, DATA_PCM_PATCH },
	{ "pcm_drum_4_3_patch", &pcm_drum_4_3_patch_data, 1, DATA_PCM_PATCH },
	{ "pcm_drum_4_4_patch", &pcm_drum_4_4_patch_data, 1, DATA_PCM_PATCH },
	{ "pcm_drum_4_5_patch", &pcm_drum_4_5_patch_data, 1, DATA_PCM_PATCH },
	{ "pcm_drum_4_6_patch", &pcm_drum_4_6_patch_data, 1, DATA_PCM_PATCH },
	{ "pcm_drum_4_7_patch", &pcm_drum_4_7_patch_data, 1, DATA_PCM_PATCH },
	{ "pcm_drum_4_8_patch", &pcm_drum_4_8_patch_data, 1, DATA_PCM_PATCH },
	{ "pcm_drum_4_9_patch", &pcm_drum_4_9_patch_data, 1, DATA_PCM_PATCH },
	{ "pcm_drum_4_a_patch", &pcm_drum_4_a_patch_data, 1, DATA_PCM_PATCH },
	{ "pcm_drum_4_b_patch", &pcm_drum_4_b_patch_data, 1, DATA_PCM_PATCH },
	{ "pcm_drum_4_c_patch", &pcm_drum_4_c_patch_data, 1, DATA_PCM_PATCH },
	{ "pcm_drum_4_d_patch", &pcm_drum_4_d_patch_data, 1, DATA_PCM_PATCH },
	{ "pcm_drum_4_e_patch", &pcm_drum_4_e_patch_data, 1, DATA_PCM_PATCH },
	{ "pcm_drum_4_f_patch", &pcm_drum_4_f_patch_data, 1, DATA_PCM_PATCH },
	{ "pcm_drum_5_1_patch", &pcm_drum_5_1_patch_data, 1, DATA_PCM_PATCH },
	{ "pcm_drum_5_2_patch", &pcm_drum_5_2_patch_data, 1, DATA_PCM_PATCH },
	{ "pcm_drum_5_3_patch", &pcm_drum_5_3_patch_data, 1, DATA_PCM_PATCH },
	{ "pcm_drum_5_4_patch", &pcm_drum_5_4_patch_data, 1, DATA_PCM_PATCH },
	{ "pcm_drum_5_5_patch", &pcm_drum_5_5_patch_data, 1, DATA_PCM_PATCH },
	{ "pcm_drum_5_6_patch", &pcm_drum_5_6_patch_data, 1, DATA_PCM_PATCH },
	{ "pcm_drum_5_7_patch", &pcm_drum_5_7_patch_data, 1, DATA_PCM_PATCH },
	{ "pcm_drum_5_8_patch", &pcm_drum_5_8_patch_data, 1, DATA_PCM_PATCH },
	{ "pcm_drum_5_9_patch", &pcm_drum_5_9_patch_data, 1, DATA_PCM_PATCH },
	{ "pcm_drum_5_a_patch", &pcm_drum_5_a_patch_data, 1, DATA_PCM_PATCH },
	{ "pcm_drum_5_b_patch", &pcm_drum_5_b_patch_data, 1, DATA_PCM_PATCH },
	{ "pcm_drum_5_c_patch", &pcm_drum_5_c_patch_data, 1, DATA_PCM_PATCH },
	{ "pcm_drum_5_d_patch", &pcm_drum_5_d_patch_data, 1, DATA_PCM_PATCH },
	{ "pcm_drum_5_e_patch", &pcm_drum_5_e_patch_data, 1, DATA_PCM_PATCH },
	{ "pcm_drum_5_f_patch", &pcm_drum_5_f_patch_data, 1, DATA_PCM_PATCH },
	{ "pcm_drum_6_1_patch", &pcm_drum_6_1_patch_data, 1, DATA_PCM_PATCH },
	{ "pcm_drum_6_2_patch", &pcm_drum_6_2_patch_data, 1, DATA_PCM_PATCH },
	{ "pcm_drum_6_3_patch", &pcm_drum_6_3_patch_data, 1, DATA_PCM_PATCH },
	{ "pcm_drum_6_4_patch", &pcm_drum_6_4_patch_data, 1, DATA_PCM_PATCH },
	{ "pcm_drum_6_5_patch", &pcm_drum_6_5_patch_data, 1, DATA_PCM_PATCH },
	{ "pcm_drum_6_6_patch", &pcm_drum_6_6_patch_data, 1, DATA_PCM_PATCH },
	{ "pcm_drum_6_7_patch", &pcm_drum_6_7_patch_data, 1, DATA_PCM_PATCH },
	{ "pcm_drum_6_8_patch", &pcm_drum_6_8_patch_data, 1, DATA_PCM_PATCH },
	{ "pcm_drum_6_9_patch", &pcm_drum_6_9_patch_data, 1, DATA_PCM_PATCH },
	{ "pcm_drum_6_a_patch", &pcm_drum_6_a_patch_data, 1, DATA_PCM_PATCH },
	{ "pcm_drum_6_b_patch", &pcm_drum_6_b_patch_data, 1, DATA_PCM_PATCH },
	{ "pcm_drum_6_c_patch", &pcm_drum_6_c_patch_data, 1, DATA_PCM_PATCH },
	{ "pcm_drum_6_d_patch", &pcm_drum_6_d_patch_data, 1, DATA_PCM_PATCH },
	{ "pcm_drum_6_e_patch", &pcm_drum_6_e_patch_data, 1, DATA_PCM_PATCH },
	{ "pcm_drum_6_f_patch", &pcm_drum_6_f_patch_data, 1, DATA_PCM_PATCH },
	{ "pcm_drum_7_1_patch", &pcm_drum_7_1_patch_data, 1, DATA_PCM_PATCH },
	{ "pcm_drum_7_2_patch", &pcm_drum_7_2_patch_data, 1, DATA_PCM_PATCH },
	{ "pcm_drum_7_3_patch", &pcm_drum_7_3_patch_data, 1, DATA_PCM_PATCH },
	{ "pcm_drum_7_4_patch", &pcm_drum_7_4_patch_data, 1, DATA_PCM_PATCH },
	{ "pcm_drum_7_5_patch", &pcm_drum_7_5_patch_data, 1, DATA_PCM_PATCH },
	{ "pcm_drum_7_6_patch", &pcm_drum_7_6_patch_data, 1, DATA_PCM_PATCH },
	{ "pcm_drum_7_7_patch", &pcm_drum_7_7_patch_data, 1, DATA_PCM_PATCH },
	{ "pcm_drum_7_8_patch", &pcm_drum_7_8_patch_data, 1, DATA_PCM_PATCH },
	{ "pcm_drum_7_9_patch", &pcm_drum_7_9_patch_data, 1, DATA_PCM_PATCH },
	{ "pcm_drum_7_a_patch", &pcm_drum_7_a_patch_data, 1, DATA_PCM_PATCH },
	{ "pcm_drum_7_b_patch", &pcm_drum_7_b_patch_data, 1, DATA_PCM_PATCH },
	{ "pcm_drum_7_c_patch", &pcm_drum_7_c_patch_data, 1, DATA_PCM_PATCH },
	{ "pcm_drum_7_d_patch", &pcm_drum_7_d_patch_data, 1, DATA_PCM_PATCH },
	{ "pcm_drum_7_e_patch", &pcm_drum_7_e_patch_data, 1, DATA_PCM_PATCH },
	{ "pcm_drum_7_f_patch", &pcm_drum_7_f_patch_data, 1, DATA_PCM_PATCH },
	{ "pcm_drum_8_1_patch", &pcm_drum_8_1_patch_data, 1, DATA_PCM_PATCH },
	{ "pcm_drum_8_2_patch", &pcm_drum_8_2_patch_data, 1, DATA_PCM_PATCH },
	{ "pcm_drum_8_3_patch", &pcm_drum_8_3_patch_data, 1, DATA_PCM_PATCH },
	{ "pcm_drum_8_4_patch", &pcm_drum_8_4_patch_data, 1, DATA_PCM_PATCH },
	{ "pcm_drum_8_5_patch", &pcm_drum_8_5_patch_data, 1, DATA_PCM_PATCH },
	{ "pcm_drum_8_6_patch", &pcm_drum_8_6_patch_data, 1, DATA_PCM_PATCH },
	{ "pcm_drum_8_7_patch", &pcm_drum_8_7_patch_data, 1, DATA_PCM_PATCH },
	{ "pcm_drum_8_8_patch", &pcm_drum_8_8_patch_data, 1, DATA_PCM_PATCH },
	{ "pcm_drum_8_9_patch", &pcm_drum_8_9_patch_data, 1, DATA_PCM_PATCH },
	{ "pcm_drum_8_a_patch", &pcm_drum_8_a_patch_data, 1, DATA_PCM_PATCH },
	{ "pcm_drum_8_b_patch", &pcm_drum_8_b_patch_data, 1, DATA_PCM_PATCH },
	{ "pcm_drum_8_c_patch", &pcm_drum_8_c_patch_data, 1, DATA_PCM_PATCH },
	{ "pcm_drum_8_d_patch", &pcm_drum_8_d_patch_data, 1, DATA_PCM_PATCH },
	{ "pcm_drum_8_e_patch", &pcm_drum_8_e_patch_data, 1, DATA_PCM_PATCH },
	{ "pcm_drum_8_f_patch", &pcm_drum_8_f_patch_data, 1, DATA_PCM_PATCH },
	{ "pcm_drum_9_1_patch", &pcm_drum_9_1_patch_data, 1, DATA_PCM_PATCH },
	{ "pcm_drum_9_2_patch", &pcm_drum_9_2_patch_data, 1, DATA_PCM_PATCH },
	{ "pcm_drum_9_3_patch", &pcm_drum_9_3_patch_data, 1, DATA_PCM_PATCH },
	{ "pcm_drum_9_4_patch", &pcm_drum_9_4_patch_data, 1, DATA_PCM_PATCH },
	{ "pcm_drum_9_5_patch", &pcm_drum_9_5_patch_data, 1, DATA_PCM_PATCH },
	{ "pcm_drum_9_6_patch", &pcm_drum_9_6_patch_data, 1, DATA_PCM_PATCH },
	{ "pcm_drum_9_7_patch", &pcm_drum_9_7_patch_data, 1, DATA_PCM_PATCH },
	{ "pcm_drum_9_8_patch", &pcm_drum_9_8_patch_data, 1, DATA_PCM_PATCH },
	{ "pcm_drum_9_9_patch", &pcm_drum_9_9_patch_data, 1, DATA_PCM_PATCH },
	{ "pcm_drum_9_a_patch", &pcm_drum_9_a_patch_data, 1, DATA_PCM_PATCH },
	{ "pcm_drum_9_b_patch", &pcm_drum_9_b_patch_data, 1, DATA_PCM_PATCH },
	{ "pcm_drum_9_c_patch", &pcm_drum_9_c_patch_data, 1, DATA_PCM_PATCH },
	{ "pcm_drum_9_d_patch", &pcm_drum_9_d_patch_data, 1, DATA_PCM_PATCH },
	{ "pcm_drum_a_1_patch", &pcm_drum_a_1_patch_data, 1, DATA_PCM_PATCH },
	{ "pcm_drum_a_2_patch", &pcm_drum_a_2_patch_data, 1, DATA_PCM_PATCH },
	{ "pcm_drum_a_3_patch", &pcm_drum_a_3_patch_data, 1, DATA_PCM_PATCH },
	{ "pcm_drum_a_4_patch", &pcm_drum_a_4_patch_data, 1, DATA_PCM_PATCH },
	{ "pcm_drum_a_5_patch", &pcm_drum_a_5_patch_data, 1, DATA_PCM_PATCH },
	{ "pcm_drum_a_6_patch", &pcm_drum_a_6_patch_data, 1, DATA_PCM_PATCH },
	{ "pcm_drum_a_7_patch", &pcm_drum_a_7_patch_data, 1, DATA_PCM_PATCH },
	{ "pcm_drum_a_8_patch", &pcm_drum_a_8_patch_data, 1, DATA_PCM_PATCH },
	{ "pcm_drum_a_9_patch", &pcm_drum_a_9_patch_data, 1, DATA_PCM_PATCH },
	{ "pcm_drum_a_a_patch", &pcm_drum_a_a_patch_data, 1, DATA_PCM_PATCH },
	{ "pcm_drum_a_b_patch", &pcm_drum_a_b_patch_data, 1, DATA_PCM_PATCH },
	{ "pcm_drum_a_c_patch", &pcm_drum_a_c_patch_data, 1, DATA_PCM_PATCH },
	{ "pcm_drum_a_d_patch", &pcm_drum_a_d_patch_data, 1, DATA_PCM_PATCH },
	{ "pcm_drum_a_e_patch", &pcm_drum_a_e_patch_data, 1, DATA_PCM_PATCH },
	{ "pcm_drum_a_f_patch", &pcm_drum_a_f_patch_data, 1, DATA_PCM_PATCH },
	{ "pcm_drum_b_1_patch", &pcm_drum_b_1_patch_data, 1, DATA_PCM_PATCH },
	{ "pcm_drum_b_2_patch", &pcm_drum_b_2_patch_data, 1, DATA_PCM_PATCH },
	{ "pcm_drum_b_3_patch", &pcm_drum_b_3_patch_data, 1, DATA_PCM_PATCH },
	{ "pcm_drum_b_4_patch", &pcm_drum_b_4_patch_data, 1, DATA_PCM_PATCH },
	{ "pcm_drum_b_5_patch", &pcm_drum_b_5_patch_data, 1, DATA_PCM_PATCH },
	{ "pcm_drum_b_6_patch", &pcm_drum_b_6_patch_data, 1, DATA_PCM_PATCH },
	{ "pcm_drum_b_7_patch", &pcm_drum_b_7_patch_data, 1, DATA_PCM_PATCH },
	{ "pcm_drum_b_8_patch", &pcm_drum_b_8_patch_data, 1, DATA_PCM_PATCH },
	{ "pcm_drum_b_9_patch", &pcm_drum_b_9_patch_data, 1, DATA_PCM_PATCH },
	{ "pcm_drum_b_a_patch", &pcm_drum_b_a_patch_data, 1, DATA_PCM_PATCH },
	{ "pcm_drum_b_b_patch", &pcm_drum_b_b_patch_data, 1, DATA_PCM_PATCH },
	{ "pcm_drum_b_c_patch", &pcm_drum_b_c_patch_data, 1, DATA_PCM_PATCH },
	{ "pcm_drum_b_d_patch", &pcm_drum_b_d_patch_data, 1, DATA_PCM_PATCH },
	{ "pcm_drum_b_e_patch", &pcm_drum_b_e_patch_data, 1, DATA_PCM_PATCH },
	{ "pcm_drum_b_f_patch", &pcm_drum_b_f_patch_data, 1, DATA_PCM_PATCH },
};

const size_t sound_table_count = sizeof(sound_tables) / sizeof(sound_tables[0]);

const channel_handler later_effect_handlers[4] =
{
	fm_effect_39, fm_effect_3a, fm_effect_3b, fm_effect_3c,
};

const void *fm_effect_39_patch_data;
const void *fm_effect_3b_patch_data;
const void *fm_effect_3c_patch_data;

/* the later version's own, by their names in its assets */
const sound_table later_sound_tables[] =
{
	{ "fm_effect_39_patch", &fm_effect_39_patch_data, 1, DATA_FM_PATCH },
	{ "fm_effect_3b_patch", &fm_effect_3b_patch_data, 1, DATA_FM_PATCH },
	{ "fm_effect_3c_patch", &fm_effect_3c_patch_data, 1, DATA_FM_PATCH },
};

const size_t later_sound_table_count = sizeof(later_sound_tables) / sizeof(later_sound_tables[0]);
