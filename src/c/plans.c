/* Land battle: the plans for forming up */
#include "game.h"






Formation standard_formation[1] = {
    { "Standard", {
            { 10, 0 },
            { 13, 0 },
            { 8, 0 },
            { 15, 0 },
            { 5, 0 },
            { 18, 0 },
            { 3, 0 },
            { 20, 0 },
            { 11, 4 },
            { 13, 4 },
            { 8, 4 },
            { 16, 4 },
            { 6, 4 },
            { 18, 4 },
            { 0, 0 },
            { 23, 0 },
            { 12, 7 }
        }, { { 9, 28 }, { 34, 16 } }, { 14, 15, 8, 9 } }
};
Formation wedge_formation[1] = {
    { "Wedge", {
            { 10, 0 },
            { 8, 2 },
            { 12, 2 },
            { 4, 6 },
            { 16, 6 },
            { 2, 6 },
            { 18, 6 },
            { 4, 8 },
            { 16, 8 },
            { 6, 4 },
            { 14, 4 },
            { 2, 8 },
            { 18, 8 },
            { 0, 6 },
            { 20, 6 },
            { 10, 8 },
            { 11, 11 }
        }, { { 11, 24 }, { 32, 20 } }, { 13, 14, 11, 12 } }
};
Formation strong_right_formation[1] = {
    { "Strong Right", {
            { 10, 0 },
            { 12, 0 },
            { 8, 0 },
            { 14, 0 },
            { 6, 0 },
            { 17, 0 },
            { 3, 0 },
            { 19, 0 },
            { 17, 3 },
            { 19, 3 },
            { 14, 3 },
            { 12, 3 },
            { 0, 0 },
            { 19, 6 },
            { 17, 6 },
            { 10, 3 },
            { 16, 3 }
        }, { { 12, 28 }, { 31, 17 } }, { 6, 12, 13, 14 } }
};
Formation strong_left_formation[1] = {
    { "Strong Left", {
            { 9, 0 },
            { 7, 0 },
            { 11, 0 },
            { 5, 0 },
            { 13, 0 },
            { 2, 0 },
            { 16, 0 },
            { 0, 0 },
            { 2, 3 },
            { 5, 3 },
            { 7, 3 },
            { 9, 3 },
            { 19, 0 },
            { 5, 6 },
            { 7, 6 },
            { 9, 6 },
            { 4, 3 }
        }, { { 10, 28 }, { 32, 17 } }, { 6, 12, 14, 15 } }
};
Formation massed_army_formation[1] = {
    { "Massed Army", {
            { 6, 2 },
            { 8, 2 },
            { 4, 2 },
            { 10, 2 },
            { 2, 2 },
            { 12, 2 },
            { 0, 2 },
            { 14, 2 },
            { 6, 4 },
            { 8, 4 },
            { 4, 4 },
            { 10, 4 },
            { 2, 4 },
            { 12, 4 },
            { 0, 4 },
            { 14, 4 },
            { 7, -1 }
        }, { { 14, 26 }, { 29, 18 } }, { 6, 7, 14, 15 } }
};
char frontal_assault_text[16] = "Frontal Assault";
char scipio_s_defense_text[17] = "Scipio's Defense";
char drive_wedge_text[14] = "Drive a Wedge";
char outflank_text[9] = "Outflank";
char stand_fast_text[11] = "Stand Fast";
char form_line_text[12] = "Form a Line";
char mass_troops_text[12] = "Mass Troops";
char sweep_right_text[12] = "Sweep Right";
char sweep_left_text[11] = "Sweep Left";
char cannae_tactic_text[14] = "Cannae Tactic";
char encircle_text[9] = "Encircle";
BYTE *battle_plan_orders = 0;
Formation *formations[5] = {
    standard_formation, wedge_formation, strong_right_formation, strong_left_formation, massed_army_formation
};
BattlePlan battle_plans[5][5] = {
    {
        { frontal_assault_text, { 0, 65535, 65535 }, 1 },
        { scipio_s_defense_text, { 17, 65535, 65535 }, 0 },
        { drive_wedge_text, { 34, 51, 65535 }, 1 },
        { outflank_text, { 68, 85, 65535 }, 1 },
        { stand_fast_text, { 65535, 65535, 65535 }, 0 }
    },
    {
        { frontal_assault_text, { 102, 65535, 65535 }, 1 },
        { cannae_tactic_text, { 119, 136, 65535 }, 1 },
        { drive_wedge_text, { 153, 170, 65535 }, 1 },
        { form_line_text, { 187, 204, 65535 }, 0 },
        { stand_fast_text, { 65535, 65535, 65535 }, 0 }
    },
    {
        { frontal_assault_text, { 221, 65535, 65535 }, 1 },
        { sweep_right_text, { 238, 255, 65535 }, 1 },
        { sweep_left_text, { 272, 289, 65535 }, 1 },
        { mass_troops_text, { 306, 323, 65535 }, 1 },
        { stand_fast_text, { 65535, 65535, 65535 }, 0 }
    },
    {
        { frontal_assault_text, { 340, 65535, 65535 }, 1 },
        { sweep_right_text, { 357, 374, 65535 }, 1 },
        { sweep_left_text, { 391, 408, 65535 }, 1 },
        { mass_troops_text, { 425, 442, 65535 }, 1 },
        { stand_fast_text, { 65535, 65535, 65535 }, 0 }
    },
    {
        { frontal_assault_text, { 459, 65535, 65535 }, 1 },
        { sweep_right_text, { 476, 493, 510 }, 1 },
        { sweep_left_text, { 527, 544, 561 }, 1 },
        { encircle_text, { 578, 595, 612 }, 1 },
        { stand_fast_text, { 65535, 65535, 65535 }, 0 }
    }
};
BYTE formation_chances[6][4][5] = {
    { { 60, 30, 0, 0, 10 }, { 50, 40, 0, 0, 10 }, { 50, 30, 0, 0, 20 }, { 40, 20, 10, 10, 20 } },
    { { 0, 0, 10, 10, 80 }, { 0, 0, 20, 20, 60 }, { 0, 0, 15, 15, 70 }, { 0, 0, 10, 10, 80 } },
    { { 40, 10, 0, 0, 50 }, { 40, 20, 0, 0, 40 }, { 50, 30, 0, 0, 20 }, { 50, 50, 0, 0, 0 } },
    { { 40, 40, 10, 10, 0 }, { 25, 25, 5, 5, 40 }, { 35, 15, 5, 5, 40 }, { 45, 5, 10, 10, 30 } },
    { { 20, 20, 30, 30, 0 }, { 30, 30, 20, 20, 0 }, { 40, 40, 10, 10, 0 }, { 50, 50, 0, 0, 0 } },
    { { 20, 0, 40, 40, 0 }, { 50, 30, 10, 10, 0 }, { 30, 10, 30, 30, 0 }, { 20, 20, 20, 20, 20 } }
};
BYTE plan_chances_0[26] = { 50, 0, 20, 30, 0, 0, 0, 50, 50, 0, 30, 0, 70, 0, 0, 30, 0, 70, 0, 0, 30, 0, 0, 70, 0, 0 };
BYTE plan_chances_1[26] = { 40, 0, 60, 0, 0, 30, 0, 70, 0, 0, 50, 0, 50, 0, 0, 50, 0, 50, 0, 0, 70, 0, 30, 0, 0, 0 };
BYTE plan_chances_2[26] = { 30, 70, 0, 0, 0, 30, 70, 0, 0, 0, 60, 30, 10, 0, 0, 20, 10, 70, 0, 0, 20, 80, 0, 0, 0, 0 };
BYTE plan_chances_3[26] = { 30, 0, 70, 0, 0, 30, 0, 70, 0, 0, 20, 70, 10, 0, 0, 60, 10, 30, 0, 0, 20, 0, 80, 0, 0, 0 };
BYTE plan_chances_4[26] = { 40, 30, 30, 0, 0, 30, 30, 30, 10, 0, 40, 40, 20, 0, 0, 40, 20, 40, 0, 0, 20, 20, 20, 40, 0, 0 };
BYTE plan_chances_7[26] = { 50, 50, 0, 0, 0, 50, 50, 0, 0, 0, 0, 50, 50, 0, 0, 40, 30, 30, 0, 0, 50, 50, 0, 0, 0, 0 };
BYTE plan_chances_8[26] = { 50, 0, 50, 0, 0, 50, 0, 50, 0, 0, 40, 30, 30, 0, 0, 0, 50, 50, 0, 0, 50, 0, 50, 0, 0, 0 };
BYTE plan_chances_9[26] = { 100, 0, 0, 0, 0, 80, 0, 0, 20, 0, 0, 50, 50, 0, 0, 0, 50, 50, 0, 0, 80, 0, 0, 20, 0, 0 };
BYTE plan_chances_10[26] = { 20, 0, 20, 60, 0, 50, 0, 50, 0, 0, 60, 0, 0, 40, 0, 60, 0, 0, 40, 0, 30, 0, 0, 70, 0, 0 };
BYTE plan_chances_11[26] = { 30, 40, 30, 0, 0, 0, 60, 40, 0, 0, 80, 0, 20, 0, 0, 80, 0, 20, 0, 0, 10, 70, 20, 0, 0, 0 };
BYTE plan_chances_14[26] = { 40, 30, 30, 0, 0, 50, 20, 20, 10, 0, 30, 50, 20, 0, 0, 30, 20, 50, 0, 0, 70, 0, 0, 30, 0, 0 };
BYTE *enemy_plan_chances[6][5] = {
    { plan_chances_0, plan_chances_1, plan_chances_2, plan_chances_3, plan_chances_4 },
    { 0, 0, plan_chances_7, plan_chances_8, plan_chances_9 },
    { plan_chances_10, plan_chances_11, 0, 0, plan_chances_14 },
    { plan_chances_0, plan_chances_1, plan_chances_2, plan_chances_3, plan_chances_4 },
    { plan_chances_0, plan_chances_1, plan_chances_2, plan_chances_3, plan_chances_4 },
    { plan_chances_0, plan_chances_1, plan_chances_2, plan_chances_3, plan_chances_4 }
};
