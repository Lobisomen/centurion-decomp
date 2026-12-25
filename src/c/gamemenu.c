/* The game menu and the levels of difficulty */
#include "game.h"

extern int mouse_present;
extern char continue_word[9];
extern WORD text_color;
extern char file_buffer[1024];
void difficulty_levels_draw(void);
void cursor_show(void);
void cursor_push(WORD change);
void cursor_pop(void);
WORD menu_choose(Menu *menu, WORD item);
void menu_draw(Menu *menu, int background);
void menu_draw_item(Menu *menu, WORD item, int selected);
void message_show(char *text);
int question_ask(char *text);
void screen_save_area(int left, int top, int right, int bottom);
void screen_show_area(int left, int top, int right, int bottom);
void game_start_over(void);
void game_save(void);
void game_load(void);
void text_draw(char *text, int x, int y);

static char fight_level_title[40];

char difficulty_menu_text[17] = " Difficulty Menu";
char galley_slave_text[13] = "Galley Slave";
char legionnaire_text[12] = "Legionnaire";
char senator_text[8] = "Senator";
char emperor_text[8] = "Emperor";
char fine_tuning_text[12] = "Fine Tuning";
char version_1_00b_5_text[22] = "Version 1.00B 5/29/90";
char *difficulty_names[5] = { galley_slave_text, legionnaire_text, senator_text, emperor_text, fine_tuning_text };
BYTE difficulty[4] = { 0, 0, 0, 0 };
MenuItem game_menu_items[7] = {
    { "Save Game...", 83, 0, { 6, 23, 138, 33 } },
    { "Load Game...", 76, 0, { 6, 33, 138, 43 } },
    { "New Game", 78, 0, { 6, 43, 138, 53 } },
    { "About Centurion...", 65, 0, { 6, 53, 138, 63 } },
    { "Difficulty Levels...", 68, 0, { 6, 63, 138, 73 } },
    { "Quit to DOS", 81, 0, { 6, 73, 138, 83 } },
    { "Continue Playing", 67, 0, { 6, 83, 138, 93 } }
};
MenuItem difficulty_menu_items[6] = {
    { galley_slave_text, 71, 0, { 6, 23, 138, 33 } },
    { legionnaire_text, 76, 0, { 6, 33, 138, 43 } },
    { senator_text, 83, 0, { 6, 43, 138, 53 } },
    { emperor_text, 69, 0, { 6, 53, 138, 63 } },
    { fine_tuning_text, 70, 0, { 6, 63, 138, 73 } },
    { continue_word, 67, 0, { 6, 73, 138, 83 } }
};
MenuItem fight_menu_items[5] = {
    { "Land Battle", 76, 0, { 6, 23, 138, 33 } },
    { "Racing Chariots", 82, 0, { 6, 33, 138, 43 } },
    { "Gladiatorial Combat", 71, 0, { 6, 43, 138, 53 } },
    { "Naval Battle", 78, 0, { 6, 53, 138, 63 } },
    { continue_word, 67, 0, { 6, 63, 138, 73 } }
};
MenuItem fight_level_menu_items[5] = {
    { galley_slave_text, 71, 0, { 6, 23, 138, 33 } },
    { legionnaire_text, 76, 0, { 6, 33, 138, 43 } },
    { senator_text, 83, 0, { 6, 43, 138, 53 } },
    { emperor_text, 69, 0, { 6, 53, 138, 63 } },
    { continue_word, 67, 0, { 6, 63, 138, 73 } }
};
Menu game_menu = { 81, 79, 251, 197, 0, game_menu_items, "Game Control Menu", 7, 255, 65535 };
Menu difficulty_menu = { 81, 79, 251, 197, 0, difficulty_menu_items, "Difficulty Level Menu", 6, 255, 65535 };
Menu fight_menu = { 81, 79, 251, 197, 0, fight_menu_items, "Fine Tuning Menu", 5, 255, 65535 };
Menu fight_level_menu = { 81, 79, 251, 197, 0, fight_level_menu_items, fight_level_title, 5, 255, 65535 };

/* 0:19ba - Let the player set the difficulty of one kind of fight after the other, until the menu
 * is left. */
void difficulty_tune(void)
{
    WORD fight, level, kind;
    int done;

    done = fight = 0;
    menu_draw(&fight_menu, 2);
    difficulty_levels_draw();
    while (done == 0) {
        fight = menu_choose(&fight_menu, fight);
        switch (fight) {
        case 4:
        case 255:
            done = -1;
            break;
        default:
            kind = fight;
            strcpy(fight_level_title, fight_menu.items[fight].text);
            strcat(fight_level_title, difficulty_menu_text);
            menu_draw(&fight_level_menu, 2);
            level = difficulty[fight];
            menu_draw_item(&fight_level_menu, level, -1);
            level = menu_choose(&fight_level_menu, level);
            if (level < 4)
                difficulty[kind] = level;
            menu_draw(&fight_menu, 2);
            difficulty_levels_draw();
            break;
        }
    }
}

/* 0:1a5c - The level for each kind of fight, next to its menu item. */
void difficulty_levels_draw(void)
{
    WORD x, question;

    text_color = COLOR_WHITE;
    for (x = 102, question = 0; question < 4; x += 10, question++)
        text_draw(difficulty_names[difficulty[question]], 195, x);
}

/* 0:1a89 - Show the menu, and do what the player chooses. Returns true if the player wants to stop
 * playing. Whatever is drawn here stays on the screen; the caller has to show the map again. */
int game_menu_choose(void)
{
    int quit, done;
    WORD level, fight;

    cursor_push(0);
    done = quit = 0;
    screen_save_area(0, 0, 319, 199);
    menu_draw(&game_menu, 2);
    if (mouse_present)
        cursor_show();
    switch (menu_choose(&game_menu, 0)) {
    case 0:
        game_save();
        break;
    case 1:
        game_load();
        break;
    case 2:
        game_start_over();
        break;
    case 3:
        screen_show_area(game_menu.area.left, game_menu.area.top, game_menu.area.right, game_menu.area.bottom);
        strcpy(file_buffer, "CENTURION\nDefender of Rome\nby Kellyn Beck and Bits of Magic\n\nCopyright @ 1990, Kellyn Beck and\nBits of Magic. All Rights Reserved.\n");
        strcat(file_buffer, version_1_00b_5_text);
        message_show(file_buffer);
        break;
    case 4:
        menu_draw(&difficulty_menu, 2);
        level = difficulty[0];
        for (fight = 1; fight < 4; fight++)
            if (difficulty[fight] != difficulty[0])
                level = 4;
        menu_draw_item(&difficulty_menu, level, -1);
        while (done == 0) {
            level = menu_choose(&difficulty_menu, level);
            switch (level) {
            default:
                for (fight = 0; fight < 4; fight++)
                    difficulty[fight] = level;
                done = -1;
                break;
            case 5:
            case 0xff:
                done = -1;
                break;
            case 4:
                difficulty_tune();
                menu_draw(&difficulty_menu, 2);
                level = difficulty[0];
                for (fight = 1; fight < 4; fight++)
                    if (difficulty[fight] != difficulty[0])
                        level = 4;
                menu_draw_item(&difficulty_menu, level, -1);
                break;
            }
        }
        break;
    case 5:
        if (question_ask("Really Quit?"))
            quit = -1;
        break;
    }
    cursor_pop();
    return quit;
}
