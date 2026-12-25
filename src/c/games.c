/* Choosing the games for the people */
#include "game.h"

void cursor_push(WORD change);
extern WORD treasury;
extern char continue_word[9];
void province_status_draw(WORD province);
extern char games_chance[2];
void menu_draw(Menu *menu, int background);
void player_status_draw(void);
void chariot_race_run(void);
void arena_run(void);
void menu_disable(Menu *menu);
extern char games_province;
extern WORD turn_number;
extern Province provinces[27];
void menu_draw_item(Menu *menu, WORD item, int selected);
WORD menu_choose(Menu *menu, WORD item);
void message_show(char *text);
extern WORD games_wanted[2];
void program_disk_wait(void);
int question_ask(char *text);
void menu_enable(Menu *menu);
void cursor_pop(void);

CampaignCounts campaign_counts;

WORD amphitheatre_built = 0;
int last_show_turn = -1;
int last_race_turn = -1;
MenuItem province_games_menu_items[5] = {
    { "Bestiarii (15 Talents)", 66, 0, { 6, 23, 138, 33 } },
    { "Gladiator Show (30 Talents)", 71, 0, { 6, 33, 138, 43 } },
    { "Racing Chariots (40 Talents)", 82, 0, { 6, 43, 138, 53 } },
    { "Extravaganza (50 Talents)", 69, 0, { 6, 53, 138, 63 } },
    { continue_word, 67, 0, { 6, 63, 138, 73 } }
};
MenuItem rome_games_menu_items[3] = {
    { "Racing Chariots", 82, 0, { 6, 23, 138, 33 } },
    { "Gladiator Show", 71, 0, { 6, 33, 138, 43 } },
    { continue_word, 67, 0, { 6, 43, 138, 53 } }
};
Menu province_games_menu = { 6, 79, 156, 197, 0, province_games_menu_items, "Provincal Games", 5, 255, 65535 };
Menu rome_games_menu = { 6, 79, 156, 197, 0, rome_games_menu_items, "What Kind of Games?", 3, 255, 65535 };
BYTE province_games_prices[4] = { 15, 30, 40, 50 };
char *games_too_dear_text = "You don't have enough Talents\nfor such a spectacle";
char *games_held_text = "The Roman governor stages a spectacle of\nexceeding grandeur, thrilling the populace\nwith games of every description.  Morale\nin the province rises in the weeks that\nfollow.";

/* 0:3340 - The player pays for games in a province. The dearer they are, the more they calm the
 * people. */
void province_games_choose(BYTE province)
{
    int done;
    WORD item;
    int unrest;

    done = item = 0;
    if (province_games_prices[0] <= treasury) {
        unrest = provinces[province].unrest;
        while (done == 0) {
            menu_draw(&province_games_menu, 1);
            item = menu_choose(&province_games_menu, item);
            if (item > 3)
                break;
            menu_draw_item(&province_games_menu, item, 0);
            if (province_games_prices[item] > treasury) {
                message_show(games_too_dear_text);
                break;
            }
            switch (item) {
            case 0:
                unrest -= 10;
                done = -1;
                break;
            case 1:
                unrest *= 3;
                unrest /= 4;
                done = -1;
                break;
            case 2:
                unrest /= 2;
                done = -1;
                break;
            case 3:
                unrest /= 4;
                done = -1;
                break;
            case 4:
            case 0xff:
                done = -1;
                break;
            }
            if (item < 4) {
                treasury -= province_games_prices[item];
                message_show(games_held_text);
                provinces[province].unrest = max(unrest, 1);
                campaign_counts.games_sponsored++;
                if (games_chance[1] > 10)
                    games_chance[1] = 10;
                if (province == (BYTE)games_province) {
                    games_wanted[1] = 0;
                    games_province = 0;
                }
            }
            player_status_draw();
            province_status_draw(province);
        }
    } else
        message_show(games_too_dear_text);
}

/* 0:3455 - The player chooses games for the people of Rome. There can be one race and one gladiator
 * show in a turn. Returns whether there was one: then the view of Rome has to be drawn again. */
int rome_games_choose(void)
{
    int held = 0;
    WORD item;

    cursor_push(0);
    menu_draw(&rome_games_menu, 1);
    item = menu_choose(&rome_games_menu, 0);
    switch (item) {
    case 0:
        if (last_race_turn == turn_number)
            message_show("Only One Race Per Turn");
        else if (treasury >= 5) {
            program_disk_wait();
            chariot_race_run();
            held = -1;
        } else
            message_show("You cannot afford to\nenter a chariot race.");
        break;
    case 1:
        if (amphitheatre_built == 0) {
            if (treasury < 50)
                message_show("You need an amphitheatre\nand cannot afford one.");
            else {
                menu_disable(&rome_games_menu);
                if (question_ask("You need an amphitheatre.\nSpend 50 Talents?")) {
                    treasury -= 50;
                    amphitheatre_built = rome_games_menu.active = -1;
                    program_disk_wait();
                    arena_run();
                    held = -1;
                } else
                    menu_enable(&rome_games_menu);
            }
        } else if (last_show_turn == turn_number)
            message_show("Only One Show Per Turn");
        else {
            program_disk_wait();
            arena_run();
            held = -1;
        }
        break;
    }
    if (held == 0)
        menu_draw_item(&rome_games_menu, item, 0);
    cursor_pop();
    return held;
}
