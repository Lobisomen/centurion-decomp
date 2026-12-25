/* The orders for Rome */
#include "game.h"

extern char continue_word[9];
extern char what_is_your_command_text[22];
extern WORD view_color;
extern WORD draw_color;
extern WORD text_color;
void draw_filled(int x1, int y1, int x2, int y2);
void cursor_push(WORD change);
void cursor_pop(void);
void fleet_build(BYTE province);
int rome_games_choose(void);
void player_status_draw(void);
void click_end(void);
int legion_orders_give(void);
void map_show(BYTE area);
WORD menu_choose(Menu *menu, WORD item);
void menu_draw(Menu *menu, int background);
void draw_to_visible_screen(void);
void screen_show_area(int left, int top, int right, int bottom);
void province_list_show(void);
void province_status_draw(WORD province);
void landscape_show(BYTE province);
void view_draw_edge(void);
void rome_draw(void);
void tribute_choose(BYTE province);
void tribute_policy_choose(void);
void text_draw_centered(char *text, int x, int y);

char mood_text[16] = "The people are ";
MenuItem rome_menu_items[7] = {
    { "Legions", 76, 0, { 6, 23, 138, 33 } },
    { "Tribute", 84, 0, { 6, 33, 138, 43 } },
    { "Hold Games", 72, 0, { 6, 43, 138, 53 } },
    { "Build Fleet", 66, 0, { 6, 53, 138, 63 } },
    { "Tribute Policy", 80, 0, { 6, 63, 138, 73 } },
    { "See Province List", 83, 0, { 6, 73, 138, 83 } },
    { continue_word, 67, 0, { 6, 83, 138, 93 } }
};
Menu rome_menu = { 6, 79, 156, 197, 0, rome_menu_items, what_is_your_command_text, 7, 255, 65535 };

/* 0:738a - Show Rome, and let the player give orders there. That ends when the player goes back to
 * the map or marches away with a legion. */
void rome_orders_give(void)
{
    int done = 0, covered = -1;
    WORD item;

    item = 0;
    cursor_push(0);
    click_end();
    rome_draw();
    while (done == 0) {
        if (covered)
            menu_draw(&rome_menu, 1);
        covered = -1;
        item = menu_choose(&rome_menu, item);
        switch (item) {
        case 0:
            done = legion_orders_give();
            break;
        case 1:
            tribute_choose(0);
            break;
        case 2:
            if (rome_games_choose())
                rome_draw();
            break;
        case 3:
            fleet_build(0);
            break;
        case 4:
            tribute_policy_choose();
            break;
        case 5:
            province_list_show();
            break;
        case 6:
        case 0xff:
            done = -1;
            covered = 0;
            break;
        }
    }
    map_show(0);
    cursor_pop();
}

/* 0:7435 - The view of Rome, without its menu. */
void rome_draw(void)
{
    landscape_show(0);
    draw_color = view_color;
    draw_filled(0, 65, 319, 199);
    view_draw_edge();
    text_color = COLOR_BLACK;
    text_draw_centered("ROME", 160, 65);
    player_status_draw();
    province_status_draw(0);
    draw_to_visible_screen();
    screen_show_area(0, 0, 319, 199);
}
