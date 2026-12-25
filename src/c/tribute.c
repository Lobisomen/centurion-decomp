/* The tribute */
#include "game.h"

extern int mouse_present;
extern char continue_word[9];
extern Province provinces[27];
extern WORD text_color;
void cursor_push(WORD change);
void cursor_pop(void);
void click_end(void);
WORD menu_choose(Menu *menu, WORD item);
void menu_draw(Menu *menu, int background);
void menu_draw_item(Menu *menu, WORD item, int selected);

BYTE usual_tribute = 1;
char tolerable_tribute_text[18] = "Tolerable Tribute";
char irritating_tribute_text[19] = "Irritating Tribute";
char oppressive_tribute_text[19] = "Oppressive Tribute";
char bleed_them_dry_text[15] = "Bleed Them Dry";
MenuItem tribute_menu_items[6] = {
    { "Exempt this province", 69, 0, { 6, 23, 138, 33 } },
    { tolerable_tribute_text, 84, 0, { 6, 33, 138, 43 } },
    { irritating_tribute_text, 73, 0, { 6, 43, 138, 53 } },
    { oppressive_tribute_text, 79, 0, { 6, 53, 138, 63 } },
    { bleed_them_dry_text, 66, 0, { 6, 63, 138, 73 } },
    { continue_word, 67, 0, { 6, 73, 138, 83 } }
};
Menu tribute_menu = { 6, 79, 156, 197, 0, tribute_menu_items, "What level of tribute?", 6, 255, 65535 };
MenuItem tribute_policy_menu_items[6] = {
    { "Exempt all provinces", 69, 0, { 6, 23, 138, 33 } },
    { tolerable_tribute_text, 84, 0, { 6, 33, 138, 43 } },
    { irritating_tribute_text, 73, 0, { 6, 43, 138, 53 } },
    { oppressive_tribute_text, 79, 0, { 6, 53, 138, 63 } },
    { bleed_them_dry_text, 66, 0, { 6, 63, 138, 73 } },
    { continue_word, 67, 0, { 6, 73, 138, 83 } }
};
Menu tribute_policy_menu = { 6, 79, 156, 197, 0, tribute_policy_menu_items, "What tribute policy?", 6, 255, 65535 };

/* 0:7d0c - Choose the tribute of one province. */
void tribute_choose(BYTE province)
{
    WORD level = provinces[province].tribute_level;

    click_end();
    cursor_push(0);
    menu_draw(&tribute_menu, 1);
    if (mouse_present)
        menu_draw_item(&tribute_menu, level, -1);
    level = menu_choose(&tribute_menu, level);
    if (level < 5)
        provinces[province].tribute_level = level;
    cursor_pop();
}

/* 0:7d6e - Choose the same tribute for all provinces, also for those that are won later. */
void tribute_policy_choose(void)
{
    WORD level, province;

    level = usual_tribute;
    click_end();
    cursor_push(0);
    menu_draw(&tribute_policy_menu, 1);
    text_color = COLOR_BLACK;
    if (mouse_present)
        menu_draw_item(&tribute_policy_menu, level, -1);
    level = menu_choose(&tribute_policy_menu, level);
    if (level < 5) {
        usual_tribute = level;
        for (province = 0; province < 27; province++)
            if (provinces[province].status)
                provinces[province].tribute_level = usual_tribute;
    }
    cursor_pop();
}
