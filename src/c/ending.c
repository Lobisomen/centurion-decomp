/* The end of the game, with its summary */
#include "game.h"

extern char *continue_text;
extern WORD menu_color;
extern WORD text_color;
extern char file_buffer[1024];
extern CampaignTotals campaign_totals;
extern CampaignCounts campaign_counts;
extern Font font;
void cursor_hide(void);
void draw_box(int left, int top, int right, int bottom, WORD color);
void confirm_wait(void);
void sound_load(BYTE number);
void screen_save_area(int left, int top, int right, int bottom);
void screen_show_area(int left, int top, int right, int bottom);
void text_draw_centered(char *text, int x, int y);
Rect text_box(char *text, int min_width, WORD extra_lines, int x, int y);
void credits_show(void);
void ceremony_load(void);
void ceremony_play_victory(BYTE triumph);
void ceremony_free(void);
void ending_summary_show(void);

char *epilogue_text = "The known world lies at your feet.  Your deeds,\nlike those of Alexander, will be remembered for\ngenerations and recited by children whose parents\nare not yet born.  Remember, though, that empires\nrise and fall like tides, and nothing is forever.";

/* 4:df88 - The player has become Caesar: the summary, a triumph with the music of the title, and in
 * the end the names of those who made the game. */
void ending_show(void)
{
    sound_load(0);
    cursor_hide();
    ending_summary_show();
    ceremony_load();
    ceremony_play_victory(1);
    ceremony_free();
    credits_show();
}

/* 4:dfa4 - Sum up the whole campaign, and then say something about empires in a second window. What
 * has never happened is left out, or a word stands for the 0. */
void ending_summary_show(void)
{
    int middle, line_height;
    Rect box;
    char number[34];

    line_height = font.height + font.line_spacing;
    strcpy(file_buffer, "THE MAKING OF A CONQUEROR\nIn becoming Caesar, you ");
    if (campaign_counts.alliances) {
        strcat(file_buffer, "successfully negotiated ");
        strcat(file_buffer, ltoa(campaign_counts.alliances, number, 10));
        strcat(file_buffer, " alliance");
        if (campaign_counts.alliances != 1)
            strcat(file_buffer, "s");
        strcat(file_buffer, ",\n");
    }
    strcat(file_buffer, "won ");
    strcat(file_buffer, ltoa(campaign_counts.battles_won, number, 10));
    strcat(file_buffer, " battles and lost ");
    strcat(file_buffer, ltoa((long)campaign_counts.battles - (long)campaign_counts.battles_won, number, 10));
    strcat(file_buffer, " battles,\nin which ");
    strcat(file_buffer, ltoa(campaign_totals.legionaries_killed, number, 10));
    strcat(file_buffer, " legionnaires were killed and ");
    strcat(file_buffer, ltoa(campaign_totals.enemies_killed, number, 10));
    strcat(file_buffer, " enemy soldiers\nwere slain.  ");
    if (campaign_counts.sea_battles) {
        strcat(file_buffer, "You ");
        if (campaign_counts.sea_battles_won) {
            strcat(file_buffer, "won ");
            strcat(file_buffer, ltoa(campaign_counts.sea_battles_won, number, 10));
            strcat(file_buffer, " fleet battles\nand ");
        }
        strcat(file_buffer, "lost ");
        if (campaign_counts.sea_battles_won + 1 == campaign_counts.sea_battles)
            strcat(file_buffer, "one fleet battle");
        else {
            if (campaign_counts.sea_battles == campaign_counts.sea_battles_won)
                strcat(file_buffer, "no");
            else
                strcat(file_buffer, ltoa((long)campaign_counts.sea_battles - (long)campaign_counts.sea_battles_won, number, 10));
            strcat(file_buffer, " fleet battles");
        }
        strcat(file_buffer, ", in which ");
        strcat(file_buffer, ltoa(campaign_totals.roman_ships_sunk, number, 10));
        strcat(file_buffer, "\nof your ships were sunk and ");
        strcat(file_buffer, ltoa(campaign_totals.enemy_ships_sunk, number, 10));
        strcat(file_buffer, " enemy ships were sunk.\n\n");
    }
    if (campaign_counts.games_sponsored) {
        strcat(file_buffer, "You sponsored ");
        strcat(file_buffer, ltoa(campaign_counts.games_sponsored, number, 10));
        strcat(file_buffer, " games, entered ");
        if (campaign_counts.races == 0)
            strcat(file_buffer, "no");
        else
            strcat(file_buffer, ltoa(campaign_counts.races, number, 10));
        strcat(file_buffer, " races,\nwinning ");
        if (campaign_counts.races_won == 0)
            strcat(file_buffer, "none");
        else
            strcat(file_buffer, ltoa(campaign_counts.races_won, number, 10));
        strcat(file_buffer, ".\n\n");
    }
    strcat(file_buffer, "You collected ");
    strcat(file_buffer, ltoa(campaign_totals.tribute, number, 10));
    strcat(file_buffer, " talents in tribute, ");
    strcat(file_buffer, ltoa(campaign_totals.bets_won, number, 10));
    strcat(file_buffer, " talents in bets,\nand ");
    strcat(file_buffer, ltoa(campaign_totals.plunder, number, 10));
    strcat(file_buffer, " talents in plunder.");
    box = text_box(file_buffer, 0, 1, 159, 99);
    screen_save_area(box.left -= 7, box.top -= 7, box.right += 7, box.bottom += 7);
    draw_box(box.left, box.top, box.right, box.bottom, menu_color);
    middle = (box.right + box.left) / 2;
    text_color = COLOR_BLACK;
    text_draw_centered(file_buffer, middle, box.top + 7);
    text_color = COLOR_WHITE;
    text_draw_centered(continue_text, middle, box.bottom - line_height - 5);
    confirm_wait();
    screen_show_area(box.left, box.top, box.right, box.bottom);
    strcpy(file_buffer, epilogue_text);
    box = text_box(file_buffer, 0, 1, 159, 99);
    screen_save_area(box.left -= 7, box.top -= 7, box.right += 7, box.bottom += 7);
    draw_box(box.left, box.top, box.right, box.bottom, menu_color);
    middle = (box.right + box.left) / 2;
    text_color = COLOR_BLACK;
    text_draw_centered(file_buffer, middle, box.top + 7);
    text_color = COLOR_WHITE;
    text_draw_centered(continue_text, middle, box.bottom - line_height - 5);
    confirm_wait();
    screen_show_area(box.left, box.top, box.right, box.bottom);
}
