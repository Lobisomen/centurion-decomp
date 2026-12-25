/* Land battle: drawing the units and the field */
#include "game.h"

extern WORD battle_unit_count;
extern WORD graphics_display;
void sprites_free(Sprite *sprites);
void picture_free(Sprite *sprite);
extern DrawTarget hidden_screen;
void draw_to_hidden_screen(void);
extern Surface backgrounds[5];
int picture_load(char *name, Archive *archive, Sprite *sprite);
extern BackgroundFile background_files[5];
void surface_draw(DrawTarget *to, Point *position, Surface *surface);
int background_load(WORD number, Archive *archive);
extern Point battle_place;
void archive_close(Archive *archive);
int archive_open(WORD number, Archive *archive);
void battle_cell_to_screen(BattleCell *cell, Point *screen);
void battle_unit_lift(WORD unit);
Sprite * sprites_load(char *name, Archive *archive, BYTE colors[16]);
void battle_draw_sort(WORD *numbers, int first, int last);
extern BattleUnit *battle_units;
extern DrawTarget draw_target;
void sprite_draw(Sprite *sprite, int x, int y);
extern EnemyArmy enemy_army;
void surface_grab(DrawTarget *from, Point *position, Surface *surface);
extern int background_memory;
void draw_to_visible_screen(void);
extern Province provinces[27];

BYTE battle_start_sound;
BYTE battle_sound;
BYTE unused_byte;

static BYTE battle_terrain;
static WORD battle_draw_count;
static BattleDraw battle_draw_list[36];
static WORD drawing_order[36];

WORD battle_first_picture[84] = {
    0, 6, 12, 18, 0, 6, 12, 18, 24, 28, 32, 36, 40, 40, 40, 40, 45, 50, 55, 60, 45, 50, 55, 60, 65, 69, 73, 77, 81, 91,
    91, 81, 45, 45, 45, 45, 45, 45, 45, 45, 117, 122, 127, 132, 117, 122, 127, 132, 137, 140, 143, 146, 165, 165, 165,
    165, 117, 117, 117, 117, 117, 117, 117, 117, 191, 199, 207, 215, 191, 199, 207, 215, 223, 230, 237, 244, 191, 191,
    191, 191, 191, 191, 191, 191
};
BYTE battle_animation_steps[84] = {
    1, 1, 1, 1, 12, 12, 12, 12, 4, 4, 4, 4, 5, 5, 5, 5, 1, 1, 1, 1, 5, 5, 5, 5, 4, 4, 4, 4, 10, 10, 10, 10, 6, 6, 6, 6,
    6, 6, 6, 6, 1, 1, 1, 1, 5, 5, 5, 5, 3, 3, 3, 3, 26, 26, 26, 26, 5, 5, 5, 5, 5, 5, 5, 5, 3, 3, 3, 3, 8, 8, 8, 8, 10,
    10, 10, 10, 7, 7, 7, 7, 7, 7, 7, 7
};
BYTE unit_animations[5][4][4] = {
    { { 16, 17, 18, 19 }, { 64, 65, 66, 67 }, { 0, 1, 2, 3 }, { 40, 41, 42, 43 } },
    { { 20, 21, 22, 23 }, { 68, 69, 70, 71 }, { 4, 5, 6, 7 }, { 44, 45, 46, 47 } },
    { { 34, 36, 38, 32 }, { 78, 80, 82, 76 }, { 0, 1, 2, 3 }, { 58, 60, 62, 56 } },
    { { 24, 25, 26, 27 }, { 64, 65, 66, 67 }, { 8, 9, 10, 11 }, { 48, 49, 50, 51 } },
    { { 28, 29, 30, 31 }, { 72, 73, 74, 75 }, { 12, 13, 14, 15 }, { 54, 54, 54, 54 } }
};
BYTE battle_frames_0[1] = { 255 };
BYTE battle_frames_1[1] = { 255 };
BYTE battle_frames_2[1] = { 255 };
BYTE battle_frames_3[1] = { 255 };
BYTE battle_frames_4[12] = { 0, 1, 2, 3, 4, 5, 0, 1, 2, 3, 4, 5 };
BYTE battle_frames_5[12] = { 0, 1, 2, 3, 4, 5, 0, 1, 2, 3, 4, 5 };
BYTE battle_frames_6[12] = { 0, 1, 2, 3, 4, 5, 0, 1, 2, 3, 4, 5 };
BYTE battle_frames_7[12] = { 0, 1, 2, 3, 4, 5, 0, 1, 2, 3, 4, 5 };
BYTE battle_frames_8[1] = { 255 };
BYTE battle_frames_9[1] = { 255 };
BYTE battle_frames_10[1] = { 255 };
BYTE battle_frames_11[1] = { 255 };
BYTE battle_frames_12[1] = { 255 };
BYTE battle_frames_16[1] = { 255 };
BYTE battle_frames_17[1] = { 255 };
BYTE battle_frames_18[1] = { 255 };
BYTE battle_frames_19[1] = { 255 };
BYTE battle_frames_20[1] = { 255 };
BYTE battle_frames_21[1] = { 255 };
BYTE battle_frames_22[1] = { 255 };
BYTE battle_frames_23[1] = { 255 };
BYTE battle_frames_24[1] = { 255 };
BYTE battle_frames_25[1] = { 255 };
BYTE battle_frames_26[1] = { 255 };
BYTE battle_frames_27[1] = { 255 };
BYTE battle_frames_28[1] = { 255 };
BYTE battle_frames_29[2] = { 255, 0 };
BYTE battle_frames_32[6] = { 15, 56, 57, 58, 59, 0 };
BYTE battle_frames_33[6] = { 15, 60, 61, 62, 63, 10 };
BYTE battle_frames_34[6] = { 0, 59, 58, 57, 56, 15 };
BYTE battle_frames_35[6] = { 0, 71, 70, 69, 68, 5 };
BYTE battle_frames_36[6] = { 5, 68, 69, 70, 71, 0 };
BYTE battle_frames_37[6] = { 5, 64, 65, 66, 67, 10 };
BYTE battle_frames_38[6] = { 10, 63, 62, 61, 60, 15 };
BYTE battle_frames_39[6] = { 10, 67, 66, 65, 64, 5 };
BYTE battle_frames_40[1] = { 255 };
BYTE battle_frames_41[1] = { 255 };
BYTE battle_frames_42[1] = { 255 };
BYTE battle_frames_43[1] = { 255 };
BYTE battle_frames_44[1] = { 255 };
BYTE battle_frames_45[1] = { 255 };
BYTE battle_frames_46[1] = { 255 };
BYTE battle_frames_47[1] = { 255 };
BYTE battle_frames_48[1] = { 255 };
BYTE battle_frames_49[1] = { 255 };
BYTE battle_frames_50[1] = { 255 };
BYTE battle_frames_51[1] = { 255 };
BYTE battle_frames_52[2] = { 255, 0 };
BYTE battle_frames_56[6] = { 39, 38, 37, 36, 0, 0 };
BYTE battle_frames_57[6] = { 35, 34, 33, 32, 10, 0 };
BYTE battle_frames_58[6] = { 36, 37, 38, 39, 15, 0 };
BYTE battle_frames_59[6] = { 43, 42, 41, 40, 5, 0 };
BYTE battle_frames_60[6] = { 40, 41, 42, 43, 0, 0 };
BYTE battle_frames_61[6] = { 44, 45, 46, 47, 10, 0 };
BYTE battle_frames_62[6] = { 32, 33, 34, 35, 15, 0 };
BYTE battle_frames_63[6] = { 47, 46, 45, 44, 5, 0 };
BYTE battle_frames_64[4] = { 0, 0, 0, 0 };
BYTE battle_frames_65[4] = { 0, 0, 0, 0 };
BYTE battle_frames_66[4] = { 0, 0, 0, 0 };
BYTE battle_frames_67[3] = { 0, 0, 0 };
BYTE battle_frames_68[1] = { 255 };
BYTE battle_frames_69[1] = { 255 };
BYTE battle_frames_70[1] = { 255 };
BYTE battle_frames_71[2] = { 255, 0 };
BYTE battle_frames_72[10] = { 0, 1, 2, 3, 4, 5, 6, 6, 6, 6 };
BYTE battle_frames_73[10] = { 0, 1, 2, 3, 4, 5, 6, 6, 6, 6 };
BYTE battle_frames_74[10] = { 0, 1, 2, 3, 4, 5, 6, 6, 6, 6 };
BYTE battle_frames_75[10] = { 0, 1, 2, 3, 4, 5, 6, 6, 6, 6 };
BYTE battle_frames_76[8] = { 24, 65, 66, 67, 68, 69, 0, 0 };
BYTE battle_frames_77[8] = { 24, 60, 61, 62, 63, 64, 16, 0 };
BYTE battle_frames_78[8] = { 0, 69, 68, 67, 66, 65, 24, 0 };
BYTE battle_frames_79[8] = { 0, 79, 78, 77, 76, 75, 8, 0 };
BYTE battle_frames_80[8] = { 8, 75, 76, 77, 78, 79, 0, 0 };
BYTE battle_frames_81[8] = { 8, 70, 71, 72, 73, 74, 16, 0 };
BYTE battle_frames_82[8] = { 16, 64, 63, 62, 61, 60, 24, 0 };
BYTE battle_frames_83[8] = { 16, 74, 73, 72, 71, 70, 8, 0 };
BYTE *battle_frames[84] = {
    battle_frames_0, battle_frames_1, battle_frames_2, battle_frames_3, battle_frames_4, battle_frames_5,
    battle_frames_6, battle_frames_7, battle_frames_8, battle_frames_9, battle_frames_10, battle_frames_11,
    battle_frames_12, battle_frames_12, battle_frames_12, battle_frames_12, battle_frames_16, battle_frames_17,
    battle_frames_18, battle_frames_19, battle_frames_20, battle_frames_21, battle_frames_22, battle_frames_23,
    battle_frames_24, battle_frames_25, battle_frames_26, battle_frames_27, battle_frames_28, battle_frames_29,
    battle_frames_29, battle_frames_28, battle_frames_32, battle_frames_33, battle_frames_34, battle_frames_35,
    battle_frames_36, battle_frames_37, battle_frames_38, battle_frames_39, battle_frames_40, battle_frames_41,
    battle_frames_42, battle_frames_43, battle_frames_44, battle_frames_45, battle_frames_46, battle_frames_47,
    battle_frames_48, battle_frames_49, battle_frames_50, battle_frames_51, battle_frames_52, battle_frames_52,
    battle_frames_52, battle_frames_52, battle_frames_56, battle_frames_57, battle_frames_58, battle_frames_59,
    battle_frames_60, battle_frames_61, battle_frames_62, battle_frames_63, battle_frames_64, battle_frames_65,
    battle_frames_66, battle_frames_67, battle_frames_68, battle_frames_69, battle_frames_70, battle_frames_71,
    battle_frames_72, battle_frames_73, battle_frames_74, battle_frames_75, battle_frames_76, battle_frames_77,
    battle_frames_78, battle_frames_79, battle_frames_80, battle_frames_81, battle_frames_82, battle_frames_83
};
FrameOffset battle_offsets_73[10] = {
    { -11, -9 },
    { -13, -8 },
    { -13, -7 },
    { -14, -7 },
    { -15, -4 },
    { -16, -1 },
    { -17, -3 },
    { -17, -3 },
    { -17, -3 },
    { -17, -3 }
};
FrameOffset battle_offsets_74[10] = {
    { -3, -7 },
    { -2, -8 },
    { -3, -5 },
    { -4, -3 },
    { -4, -1 },
    { -9, 3 },
    { -10, 4 },
    { -10, 4 },
    { -10, 4 },
    { -10, 4 }
};
FrameOffset battle_offsets_72[10] = {
    { -10, -9 },
    { -10, -8 },
    { -10, -8 },
    { -9, -8 },
    { -10, -5 },
    { -9, -2 },
    { -10, -4 },
    { -10, -4 },
    { -10, -4 },
    { -10, -4 }
};
FrameOffset battle_offsets_75[10] = {
    { -8, -11 },
    { -10, -11 },
    { -11, -8 },
    { -10, -6 },
    { -10, -3 },
    { -11, 1 },
    { -15, 2 },
    { -15, 2 },
    { -15, 2 },
    { -15, 2 }
};
FrameOffset battle_offsets_69[8] = {
    { -3, -13 },
    { -5, -12 },
    { -5, -12 },
    { -6, -10 },
    { -7, -12 },
    { -8, -10 },
    { -9, -10 },
    { -11, -9 }
};
FrameOffset battle_offsets_70[8] = { { 1, -2 }, { 1, -2 }, { 1, -3 }, { -1, -3 }, { -3, -4 }, { -5, -5 }, { -6, -5 }, { -5, -6 } };
FrameOffset battle_offsets_68[8] = {
    { -17, -13 },
    { -16, -12 },
    { -14, -11 },
    { -14, -10 },
    { -14, -11 },
    { -13, -10 },
    { -11, -9 },
    { -10, -9 }
};
FrameOffset battle_offsets_71[8] = {
    { -14, -7 },
    { -13, -7 },
    { -12, -8 },
    { -11, -8 },
    { -11, -9 },
    { -11, -9 },
    { -8, -10 },
    { -7, -10 }
};
FrameOffset battle_offsets_65[3] = { { -11, -9 }, { -11, -9 }, { -11, -9 } };
FrameOffset battle_offsets_66[3] = { { -7, -6 }, { -7, -6 }, { -7, -6 } };
FrameOffset battle_offsets_64[3] = { { -9, -9 }, { -9, -9 }, { -9, -9 } };
FrameOffset battle_offsets_67[3] = { { -6, -11 }, { -6, -11 }, { -6, -11 } };
FrameOffset battle_offsets_81[7] = { { -2, -5 }, { -4, -4 }, { -7, -6 }, { -9, -6 }, { -5, -6 }, { -6, -8 }, { -7, -6 } };
FrameOffset battle_offsets_80[7] = { { -12, -9 }, { -10, -9 }, { -6, -9 }, { -3, -8 }, { -6, -8 }, { -9, -8 }, { -9, -9 } };
FrameOffset battle_offsets_83[7] = { { -15, -10 }, { -15, -9 }, { -14, -8 }, { -14, -8 }, { -13, -10 }, { -12, -10 }, { -11, -9 } };
FrameOffset battle_offsets_82[7] = { { -23, -6 }, { -20, -7 }, { -13, -7 }, { -9, -7 }, { -10, -8 }, { -8, -10 }, { -6, -11 } };
FrameOffset battle_offsets_79[7] = { { -9, -9 }, { -10, -7 }, { -7, -7 }, { -7, -8 }, { -9, -8 }, { -11, -8 }, { -11, -9 } };
FrameOffset battle_offsets_78[7] = { { -17, -5 }, { -17, -3 }, { -14, -4 }, { -14, -8 }, { -11, -9 }, { -7, -10 }, { -6, -11 } };
FrameOffset battle_offsets_77[7] = { { 11, -11 }, { 9, -9 }, { 9, -9 }, { 7, -8 }, { 3, -7 }, { -5, -7 }, { -7, -6 } };
FrameOffset battle_offsets_76[7] = { { -6, -11 }, { -7, -11 }, { -9, -10 }, { -12, -10 }, { -10, -9 }, { -10, -8 }, { -9, -9 } };
FrameOffset battle_offsets_29[10] = {
    { -10, -8 },
    { -13, -9 },
    { -14, -8 },
    { -17, -6 },
    { -20, -5 },
    { -21, -3 },
    { -21, -1 },
    { -21, 3 },
    { -21, 3 },
    { -21, 3 }
};
FrameOffset battle_offsets_28[10] = {
    { -11, -8 },
    { -12, -9 },
    { -9, -8 },
    { -10, -6 },
    { -11, -5 },
    { -10, -3 },
    { -12, -1 },
    { -12, 3 },
    { -16, 3 },
    { -15, 3 }
};
FrameOffset battle_offsets_25[4] = { { -12, -8 }, { -14, -5 }, { -14, -5 }, { -11, -6 } };
FrameOffset battle_offsets_26[4] = { { -13, -9 }, { -14, -6 }, { -15, -6 }, { -15, -6 } };
FrameOffset battle_offsets_24[4] = { { -8, -7 }, { -8, -4 }, { -7, -4 }, { -7, -5 } };
FrameOffset battle_offsets_27[4] = { { -12, -9 }, { -14, -6 }, { -14, -6 }, { -15, -6 } };
FrameOffset battle_offsets_21[5] = { { -7, -9 }, { -9, -9 }, { -11, -9 }, { -11, -8 }, { -14, -6 } };
FrameOffset battle_offsets_22[5] = { { -4, -3 }, { -5, -4 }, { -5, -5 }, { -6, -6 }, { -10, -7 } };
FrameOffset battle_offsets_20[5] = { { -18, -9 }, { -17, -9 }, { -15, -8 }, { -14, -5 }, { -12, -5 } };
FrameOffset battle_offsets_23[5] = { { -21, -3 }, { -20, -4 }, { -19, -5 }, { -17, -6 }, { -16, -6 } };
FrameOffset battle_offsets_17[1] = { { -15, -5 } };
FrameOffset battle_offsets_18[1] = { { -12, -7 } };
FrameOffset battle_offsets_16[1] = { { -10, -5 } };
FrameOffset battle_offsets_19[1] = { { -13, -7 } };
FrameOffset battle_offsets_37[6] = { { -15, -5 }, { -12, -5 }, { -12, -5 }, { -11, -6 }, { -11, -4 }, { -12, -7 } };
FrameOffset battle_offsets_36[6] = { { -15, -5 }, { -11, -3 }, { -10, -2 }, { -10, -2 }, { -9, -3 }, { -10, -5 } };
FrameOffset battle_offsets_39[6] = { { -12, -7 }, { -11, -4 }, { -11, -6 }, { -12, -5 }, { -12, -5 }, { -15, -5 } };
FrameOffset battle_offsets_38[6] = { { -12, -7 }, { -10, -8 }, { -10, -6 }, { -13, -6 }, { -10, -7 }, { -13, -7 } };
FrameOffset battle_offsets_35[6] = { { -10, -5 }, { -9, -3 }, { -10, -2 }, { -10, -2 }, { -11, -3 }, { -15, -5 } };
FrameOffset battle_offsets_34[6] = { { -10, -5 }, { -10, -6 }, { -11, -6 }, { -9, -8 }, { -12, -6 }, { -13, -7 } };
FrameOffset battle_offsets_33[6] = { { -13, -7 }, { -10, -7 }, { -13, -6 }, { -10, -6 }, { -10, -8 }, { -12, -7 } };
FrameOffset battle_offsets_32[6] = { { -13, -7 }, { -12, -6 }, { -9, -8 }, { -11, -6 }, { -10, -6 }, { -10, -5 } };
FrameOffset battle_offsets_52[26] = {
    { -6, -10 },
    { -7, -12 },
    { -4, -11 },
    { -1, -9 },
    { -2, -8 },
    { -4, -5 },
    { -8, -4 },
    { -9, 1 },
    { -10, 0 },
    { -11, 1 },
    { -10, -2 },
    { -10, -5 },
    { -10, -6 },
    { -10, -7 },
    { -11, -9 },
    { -10, -7 },
    { -10, -6 },
    { -10, -7 },
    { -10, -9 },
    { -10, -7 },
    { -10, -6 },
    { -10, -6 },
    { -10, -7 },
    { -10, -2 },
    { -10, -1 },
    { -10, 1 }
};
FrameOffset battle_offsets_49[3] = { { -11, -6 }, { -12, -6 }, { -11, -7 } };
FrameOffset battle_offsets_50[3] = { { -5, -7 }, { -8, -5 }, { -6, -6 } };
FrameOffset battle_offsets_48[3] = { { -2, -7 }, { -2, -7 }, { -1, -8 } };
FrameOffset battle_offsets_51[3] = { { -12, -8 }, { -11, -6 }, { -13, -7 } };
FrameOffset battle_offsets_45[5] = { { -7, -10 }, { -8, -10 }, { -10, -10 }, { -11, -8 }, { -14, -7 } };
FrameOffset battle_offsets_46[5] = { { 5, -3 }, { 4, -4 }, { 4, -5 }, { 1, -6 }, { -1, -7 } };
FrameOffset battle_offsets_44[5] = { { -12, -11 }, { -11, -11 }, { -9, -10 }, { -9, -8 }, { -6, -8 } };
FrameOffset battle_offsets_47[5] = { { -21, -3 }, { -20, -4 }, { -19, -5 }, { -18, -5 }, { -16, -6 } };
FrameOffset battle_offsets_41[1] = { { -15, -6 } };
FrameOffset battle_offsets_42[1] = { { -3, -7 } };
FrameOffset battle_offsets_40[1] = { { -4, -7 } };
FrameOffset battle_offsets_43[1] = { { -13, -7 } };
FrameOffset battle_offsets_61[5] = { { -7, -3 }, { -7, -4 }, { -5, -6 }, { -4, -6 }, { -3, -7 } };
FrameOffset battle_offsets_60[5] = { { -4, -3 }, { -1, -5 }, { -5, -4 }, { -2, -4 }, { -4, -7 } };
FrameOffset battle_offsets_63[5] = { { -13, -11 }, { -14, -10 }, { -14, -9 }, { -13, -8 }, { -15, -6 } };
FrameOffset battle_offsets_62[5] = { { -19, -7 }, { -15, -5 }, { -17, -5 }, { -12, -6 }, { -13, -7 } };
FrameOffset battle_offsets_59[5] = { { -4, -7 }, { -6, -7 }, { -5, -8 }, { -9, -6 }, { -15, -6 } };
FrameOffset battle_offsets_58[5] = { { -11, -4 }, { -13, -5 }, { -12, -6 }, { -14, -7 }, { -13, -7 } };
FrameOffset battle_offsets_57[5] = { { 3, -6 }, { 2, -6 }, { 2, -6 }, { 0, -7 }, { -3, -7 } };
FrameOffset battle_offsets_56[5] = { { -6, -11 }, { -4, -10 }, { -5, -9 }, { -3, -8 }, { -4, -7 } };
FrameOffset battle_offsets_12[5] = { { -14, -7 }, { -16, -5 }, { -13, -5 }, { -12, -2 }, { -14, 3 } };
FrameOffset battle_offsets_9[4] = { { -11, -5 }, { -14, -5 }, { -14, -5 }, { -13, -5 } };
FrameOffset battle_offsets_10[4] = { { -11, -7 }, { -11, -5 }, { -15, -4 }, { -14, -5 } };
FrameOffset battle_offsets_8[4] = { { -9, -5 }, { -9, -5 }, { -9, -5 }, { -9, -5 } };
FrameOffset battle_offsets_11[4] = { { -11, -6 }, { -11, -9 }, { -11, -6 }, { -11, -6 } };
FrameOffset battle_offsets_5[12] = {
    { -5, -9 },
    { -5, -8 },
    { -4, -8 },
    { -5, -7 },
    { -7, -7 },
    { -8, -7 },
    { -9, -7 },
    { -10, -6 },
    { -9, -6 },
    { -10, -5 },
    { -11, -5 },
    { -12, -5 }
};
FrameOffset battle_offsets_6[12] = {
    { -3, -1 },
    { -3, -2 },
    { -3, -2 },
    { -3, -2 },
    { -4, -2 },
    { -6, -3 },
    { -7, -3 },
    { -8, -4 },
    { -8, -4 },
    { -8, -4 },
    { -8, -5 },
    { -9, -5 }
};
FrameOffset battle_offsets_4[12] = {
    { -18, -9 },
    { -18, -8 },
    { -18, -8 },
    { -17, -7 },
    { -16, -6 },
    { -15, -6 },
    { -15, -6 },
    { -14, -5 },
    { -13, -5 },
    { -12, -4 },
    { -12, -4 },
    { -10, -5 }
};
FrameOffset battle_offsets_7[12] = {
    { -19, -2 },
    { -18, -3 },
    { -18, -3 },
    { -17, -3 },
    { -17, -3 },
    { -16, -3 },
    { -15, -3 },
    { -14, -4 },
    { -14, -5 },
    { -13, -5 },
    { -13, -6 },
    { -12, -6 }
};
FrameOffset battle_offsets_1[1] = { { -13, -5 } };
FrameOffset battle_offsets_2[1] = { { -11, -5 } };
FrameOffset battle_offsets_0[1] = { { -10, -5 } };
FrameOffset battle_offsets_3[1] = { { -11, -6 } };
FrameOffset *battle_frame_offsets[84] = {
    battle_offsets_0, battle_offsets_1, battle_offsets_2, battle_offsets_3, battle_offsets_4, battle_offsets_5,
    battle_offsets_6, battle_offsets_7, battle_offsets_8, battle_offsets_9, battle_offsets_10, battle_offsets_11,
    battle_offsets_12, battle_offsets_12, battle_offsets_12, battle_offsets_12, battle_offsets_16, battle_offsets_17,
    battle_offsets_18, battle_offsets_19, battle_offsets_20, battle_offsets_21, battle_offsets_22, battle_offsets_23,
    battle_offsets_24, battle_offsets_25, battle_offsets_26, battle_offsets_27, battle_offsets_28, battle_offsets_29,
    battle_offsets_29, battle_offsets_28, battle_offsets_32, battle_offsets_33, battle_offsets_34, battle_offsets_35,
    battle_offsets_36, battle_offsets_37, battle_offsets_38, battle_offsets_39, battle_offsets_40, battle_offsets_41,
    battle_offsets_42, battle_offsets_43, battle_offsets_44, battle_offsets_45, battle_offsets_46, battle_offsets_47,
    battle_offsets_48, battle_offsets_49, battle_offsets_50, battle_offsets_51, battle_offsets_52, battle_offsets_52,
    battle_offsets_52, battle_offsets_52, battle_offsets_56, battle_offsets_57, battle_offsets_58, battle_offsets_59,
    battle_offsets_60, battle_offsets_61, battle_offsets_62, battle_offsets_63, battle_offsets_64, battle_offsets_65,
    battle_offsets_66, battle_offsets_67, battle_offsets_68, battle_offsets_69, battle_offsets_70, battle_offsets_71,
    battle_offsets_72, battle_offsets_73, battle_offsets_74, battle_offsets_75, battle_offsets_76, battle_offsets_77,
    battle_offsets_78, battle_offsets_79, battle_offsets_80, battle_offsets_81, battle_offsets_82, battle_offsets_83
};
BYTE unit_first_animation[4][2] = { { 19, 17 }, { 67, 65 }, { 3, 1 }, { 43, 41 } };
BYTE battle_action_after[5] = { 0, 0, 0, 0, 4 };
BYTE enemy_colors[16] = { 0, 1, 2, 3, 1, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15 };
BYTE uniform_colors[27] = { 1, 1, 8, 5, 8, 5, 5, 1, 3, 1, 8, 8, 8, 8, 8, 1, 5, 8, 8, 1, 3, 1, 1, 8, 8, 8, 8 };
BattlePictures battle_pictures[7] = {
    { 382, 0, "ee", 0 },
    { 308, 0, "rg", enemy_colors },
    { 236, 0, "rc", enemy_colors },
    { 191, 0, "ri", enemy_colors },
    { 117, 0, "rg", 0 },
    { 45, 0, "rc", 0 },
    { 0, 0, "ri", 0 }
};
char desert_file[11] = "desert.cbm";

/* 2:b878 - The next action of a unit begins: select its pictures. A unit that has fallen is taken
 * off the map. */
void battle_unit_animate(WORD unit)
{
    BYTE animation, facing;

    if (battle_units[unit].action == 4) {
        battle_units[unit].condition = 4;
        battle_unit_lift(unit);
    } else {
        if ((battle_units[unit].next_action & 15) == 2) {
            animation = unit_animations[battle_units[unit].next_action & 15][battle_units[unit].kind][(battle_units[unit].next_action & 48) >> 4];
            facing = battle_units[unit].facing;
            if (facing == 2 || facing == 1)
                animation++;
        } else
            animation = unit_animations[battle_units[unit].next_action & 15][battle_units[unit].kind][battle_units[unit].facing];
        battle_units[unit].animation = animation;
        battle_units[unit].action = battle_units[unit].next_action;
        battle_units[unit].next_action = battle_action_after[battle_units[unit].next_action & 15];
    }
}

/* 2:b955 - Nothing stops a unit from falling. */
void battle_unit_set_action(WORD unit, BYTE action)
{
    if (battle_units[unit].next_action != 4)
        battle_units[unit].next_action = action;
}

/* 2:b97d - Add a unit to the list. With `advance` its animation moves on by one step. */
void battle_draw_add(WORD unit, WORD advance)
{
    BYTE frame;
    WORD picture;

    if (battle_units[unit].condition != 4) {
        if (battle_frames[battle_units[unit].animation][0] == 255)
            frame = battle_units[unit].step;
        else
            frame = battle_frames[battle_units[unit].animation][battle_units[unit].step];
        picture = frame + battle_first_picture[battle_units[unit].animation];
        battle_draw_list[battle_draw_count].place = battle_units[unit].cell.column << 8 | battle_units[unit].cell.row;
        battle_draw_list[battle_draw_count].picture = picture;
        if (battle_units[unit].side == 1)
            battle_draw_list[battle_draw_count].picture += 191;
        battle_draw_list[battle_draw_count].step = battle_units[unit].step;
        battle_draw_list[battle_draw_count].animation = battle_units[unit].animation;
        battle_draw_count++;
        if (advance) {
            battle_units[unit].step++;
            if (battle_units[unit].step >= battle_animation_steps[battle_units[unit].animation])
                battle_units[unit].step = 0;
        }
    }
}

/* 2:ba5c */
void battle_draw_clear(void)
{
    BattleDraw *draw;

    battle_draw_count = 0;
    for (draw = battle_draw_list; draw < &battle_draw_list[36]; draw++) {
        draw->place = 0;
        draw->animation = draw->step = 0;
    }
}

/* 2:ba7f - Find the order in which the units are drawn. */
void battle_draw_arrange(void)
{
    WORD *order;
    WORD number;

    for (number = 0, order = drawing_order; number < battle_draw_count; number++)
        *order++ = number;
    battle_draw_sort(drawing_order, 0, battle_draw_count - 1);
}

/* 2:baa2 */
void battle_draw_units(void)
{
    Point screen;
    Sprite *sprites;
    BattleCell cell;
    FrameOffset *offsets;
    WORD picture, file;
    int number;
    BYTE step;

    for (number = 0; number < battle_draw_count; number++) {
        cell.row = battle_draw_list[drawing_order[number]].place;
        cell.column = battle_draw_list[drawing_order[number]].place >> 8;
        battle_cell_to_screen(&cell, &screen);
        step = battle_draw_list[drawing_order[number]].step;
        offsets = battle_frame_offsets[battle_draw_list[drawing_order[number]].animation];
        picture = battle_draw_list[drawing_order[number]].picture;
        for (file = 0; file < 7; file++)
            if (battle_pictures[file].first_picture <= picture) {
                sprites = battle_pictures[file].sprites;
                picture -= battle_pictures[file].first_picture;
                break;
            }
        sprite_draw(sprites + picture, offsets[step].x + screen.x, offsets[step].y + screen.y - 4);
    }
}

/* 2:bb7d - Draw all units that are still there. */
void battle_draw(void)
{
    WORD unit;

    battle_draw_clear();
    for (unit = 1; unit < battle_unit_count; unit++)
        if (battle_units[unit].condition != 4)
            battle_draw_add(unit, 0);
    battle_draw_arrange();
    battle_draw_units();
}

/* 2:bbae */
void battle_draw_background(void)
{
    surface_draw(&draw_target, &battle_place, &backgrounds[BACKGROUND_BATTLEFIELD + battle_terrain]);
}

/* 2:bbc7 - Load all pictures for a battle in a province. For EGA and Tandy, or if the battlefield
 * cannot be put together, a background that is ready-made takes its place. False if something is
 * missing. */
int battle_pictures_load(WORD province)
{
    Sprite picture;
    Archive archive;
    int loaded, missing;
    WORD file, background;
    Sprite *sprites;

    battle_terrain = provinces[province].terrain;
    if (graphics_display == 2) {
        missing = 0;
        if (archive_open(2, &archive)) {
            draw_to_hidden_screen();
            if (battle_terrain == 1) {
                if (picture_load(desert_file, &archive, &picture)) {
                    sprite_draw(&picture, 0, 0);
                    picture_free(&picture);
                } else
                    missing = -1;
            } else {
                if (picture_load("battlenw.cbm", &archive, &picture)) {
                    sprite_draw(&picture, 0, 0);
                    picture_free(&picture);
                    if (picture_load("water.cbm", &archive, &picture)) {
                        sprite_draw(&picture, 0, 0);
                        picture_free(&picture);
                    } else
                        missing = -1;
                } else
                    missing = -1;
            }
            archive_close(&archive);
            draw_to_visible_screen();
            FP_SEG(backgrounds[battle_terrain + 1].pixels) = background_memory;
            FP_OFF(backgrounds[battle_terrain + 1].pixels) = 0;
            backgrounds[battle_terrain + 1].row_bytes = 320;
            backgrounds[battle_terrain + 1].height = 200;
            surface_grab(&hidden_screen, &battle_place, &backgrounds[battle_terrain + 1]);
            background_files[0].loaded = 0;
        } else
            missing = -1;
    }
    loaded = archive_open(2, &archive);
    if (loaded) {
        if (enemy_army.nation >= 11 && enemy_army.nation <= 14 || enemy_army.nation >= 23 && enemy_army.nation <= 26) {
            battle_pictures[3].name[0] = battle_pictures[1].name[0] = 'b';
            battle_sound = 10;
            battle_start_sound = 9;
        } else {
            battle_sound = 12;
            battle_start_sound = 11;
        }
        for (file = 0; file < 7; file++) {
            enemy_colors[4] = uniform_colors[enemy_army.nation];
            battle_pictures[file].sprites = sprites = sprites_load(battle_pictures[file].name, &archive, battle_pictures[file].colors);
            if (sprites == 0)
                loaded = 0;
        }
        if (missing || graphics_display != 2) {
            background = 1;
            if (battle_terrain)
                background = 2;
            loaded &= background_load(background, &archive);
        }
        archive_close(&archive);
        battle_pictures[3].name[0] = battle_pictures[1].name[0] = 'r';
    }
    return loaded;
}

/* 2:bd78 - Free the pictures of the units. */
void battle_pictures_free(void)
{
    WORD number;
    Sprite *sprites;

    for (number = 0; number < 7; number++)
        if (sprites = battle_pictures[number].sprites) {
            sprites_free(sprites);
            battle_pictures[number].sprites = 0;
        }
}

/* 2:bd97 - Sort numbers of list entries by place (quicksort). */
void battle_draw_sort(WORD *numbers, int first, int last)
{
    int low, high, middle;
    WORD number;

    low = first;
    high = last;
    middle = battle_draw_list[numbers[(low + high) >> 1]].place;
    do {
        while (battle_draw_list[numbers[low]].place < middle && low < last)
            low++;
        while (battle_draw_list[numbers[high]].place > middle && first < high)
            high--;
        if (high >= low) {
            number = numbers[low];
            numbers[low] = numbers[high];
            numbers[high] = number;
            low++;
            high--;
        }
    } while (high >= low);
    if (first < high)
        battle_draw_sort(numbers, first, high);
    if (last > low)
        battle_draw_sort(numbers, low, last);
}
