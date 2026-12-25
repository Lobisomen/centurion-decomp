/* Provinces: their list, orders and report */
#include "game.h"

extern CampaignTotals campaign_totals;
WORD province_mood(WORD province);
extern Invader invaders[14];
int picture_load(char *name, Archive *archive, Sprite *sprite);
extern char *difficulty_names[5];
extern char file_buffer[1024];
void sprite_draw(Sprite *sprite, int x, int y);
WORD menu_choose(Menu *menu, WORD item);
void fleet_build(BYTE province);
void draw_to_visible_screen(void);
int subtract_floored(int value, int amount, int minimum);
extern BYTE difficulty[4];
void draw_to_hidden_screen(void);
extern WORD view_color;
extern BYTE *map_rows[200];
extern Legion legions[13];
void menu_draw(Menu *menu, int background);
int add_capped(int value, int amount, int maximum);
void menu_disable(Menu *menu);
void confirm_wait(void);
void landscape_show(BYTE province);
extern char *area_names[37];
void cursor_pop(void);
int archive_open(WORD number, Archive *archive);
void archive_close(Archive *archive);
void cursor_push(WORD change);
void province_games_choose(BYTE province);
void province_draw_row(WORD province, int y);
void picture_free(Sprite *sprite);
extern WORD text_color;
void draw_pixel(int x, int y);
void draw_box(int left, int top, int right, int bottom, WORD color);
extern Fleet fleets[7];
void text_draw_number_right(long value, int x, int y);
extern BYTE reputation;
extern char *continue_text;
extern WORD menu_color;
void province_status_draw(WORD province);
void click_end(void);
extern char mood_text[16];
BYTE province_sea_zone(BYTE province);
extern WORD treasury;
int question_ask(char *text);
extern char *fleet_names[7];
void text_draw(char *text, int x, int y);
WORD random_below(WORD limit);
void tribute_choose(BYTE province);
extern char *courage_names[4];
extern Province provinces[27];
void draw_horizontal(int x1, int y, int x2);
extern WORD draw_color;
extern WORD graphics_display;
void menu_draw_item(Menu *menu, WORD item, int selected);
void view_draw_edge(void);
void menu_enable(Menu *menu);
void draw_filled(int x1, int y1, int x2, int y2);
void landscape_draw(BYTE province, Archive *archive);
extern Font font;
void screen_show_area(int left, int top, int right, int bottom);
void screen_save_area(int left, int top, int right, int bottom);
int legion_orders_give(void);
void text_draw_centered(char *text, int x, int y);
void player_status_draw(void);
void message_show(char *text);
void map_show(BYTE area);

Sprite *mood_sprites;

Point battle_place = { 0, 0 };
char what_is_your_command_text[22] = "What is your command?";
BYTE province_list_order[27] = {
    2, 11, 18, 20, 9, 23, 1, 10, 17, 14, 13, 4, 12, 15, 0, 3, 16, 19, 24, 5, 8, 22, 26, 25, 21, 6, 7
};
char *mood_names[4] = { "Rebellious", "Angry", "Restless", "Content" };
MenuItem province_items[7] = {
    { "Legions", 76, 0, { 6, 23, 138, 33 } },
    { "Plunder", 80, 0, { 6, 33, 138, 43 } },
    { "Tribute", 84, 0, { 6, 43, 138, 53 } },
    { "Hold Games", 72, 0, { 6, 53, 138, 63 } },
    { "Build Fleet", 66, 0, { 6, 63, 138, 73 } },
    { "See Province List", 83, 0, { 6, 73, 138, 83 } },
    { "Continue", 67, 0, { 6, 83, 138, 93 } }
};
Menu province_menu = { 6, 79, 156, 197, 0, province_items, what_is_your_command_text, 7, 255, 65535 };
ColumnHeading province_list_headings[4] = { { "Status", 96 }, { "Morale", 142 }, { "Manpower", 196 }, { "Last Tax", 251 } };
char *province_status_names[5] = { 0, "Occupied", "Ally", "Colony", "Citizens" };
char *hidden_village_text = "Gaul was divided into three parts...\nNo, four parts.  One indomitable village\nstill held out against the Roman invaders.";
char are_you_sure_text[14] = "Are you sure?";
char you_must_have_legion_text[40] = "You must have a legion\nthere to plunder";
char you_plunder_province_for_text[30] = "You plunder the province for ";
char talents_natives_are_upset_text[34] = "\ntalents.  The natives are upset.";
char there_s_nothing_plunder_text[27] = "There's nothing\nto plunder";

/* 0:69f0 - Show the list. If it is too long for one page, the rest follows on a second one. */
void province_list_show(void)
{
    BYTE number = 0, lines;
    WORD place, drawn, next;
    int line_height, height, top, bottom, y, more;

    line_height = font.height + font.line_spacing;
    more = 0;
    for (place = 0; place < 27; place++)
        if (provinces[place].status >= 1)
            number++;
    if (number) {
        lines = number;
        if (lines > 14) {
            lines = 14;
            more = -1;
        }
        height = lines * font.height + (line_height + 4) * 3;
        top = 90 - height / 2;
        bottom = height + top;
        cursor_push(0);
        screen_save_area(24, top, 295, bottom);
        draw_box(24, top, 295, bottom, menu_color);
        text_color = COLOR_WHITE;
        text_draw_centered("Province List", 160, top + 6);
        text_draw_centered(continue_text, 160, bottom -= line_height + 2);
        text_color = COLOR_BLACK;
        for (place = 0; place < 4; place++)
            text_draw(province_list_headings[place].text, province_list_headings[place].x, line_height + top + 6);
        y = (line_height + 3) * 2 + top;
        for (place = drawn = 0; place < 27; place++) {
            number = province_list_order[place];
            if (provinces[number].status >= 1) {
                province_draw_row(number, y);
                y += font.height;
                if (lines <= ++drawn)
                    break;
            }
        }
        confirm_wait();
        next = ++place;
        y = (line_height + 3) * 2 + top;
        if (more) {
            draw_color = menu_color;
            draw_filled(30, y, 289, bottom);
            for (place = next; place < 27; place++) {
                number = province_list_order[place];
                if (provinces[number].status >= 1) {
                    province_draw_row(number, y);
                    y += font.height;
                }
            }
            confirm_wait();
        }
        screen_show_area(24, top, 295, bottom + line_height + 2);
        cursor_pop();
    }
}

/* 0:6bc6 - A line in the list of all provinces. */
void province_draw_row(WORD province, int y)
{
    WORD mood;

    mood = province_mood(province);
    text_draw(area_names[province], 30, y);
    text_draw(province_status_names[provinces[province].status], 96, y);
    text_draw(mood_names[mood], 142, y);
    text_draw_number_right(provinces[province].manpower, 226, y);
    text_draw_number_right(provinces[province].tribute, 281, y);
}

/* 0:6c4a - MOOD_REBELLIOUS to MOOD_CONTENT, one step for every 25 points. */
WORD province_mood(WORD province)
{
    int mood;

    mood = (provinces[province].loyalty + (provinces[province].favor - provinces[province].unrest)) / 25;
    if (mood < 0)
        return 0;
    return mood > 3 ? 3 : mood;
}

/* 0:6c8b - The province or sea zone at a point of the map, or NO_AREA. */
BYTE map_area_at(int x, int y)
{
    int end, next;
    BYTE *row, area;

    next = end = 0;
    row = map_rows[y];
    while (end < 319) {
        area = row[next];
        next++;
        end += row[next];
        next++;
        if (x < end)
            break;
    }
    if (area == 0xfe) {
        message_show(hidden_village_text);
        area = 0xff;
    }
    return area;
}

/* 0:6cdc - The same as rome_orders_give for another province. */
void province_orders_give(BYTE province)
{
    BYTE talents;
    WORD item, legion;
    int covered = -1, done, found;
    char number[6];

    click_end();
    item = 0;
    cursor_push(0);
    landscape_show(province);
    draw_color = view_color;
    found = done = 0;
    draw_filled(0, 65, 319, 199);
    text_color = COLOR_BLACK;
    text_draw_centered(area_names[province], 160, 65);
    player_status_draw();
    province_status_draw(province);
    draw_to_visible_screen();
    screen_show_area(0, 0, 319, 199);
    while (done == 0) {
        if (covered) {
            province_menu.items[4].disabled = province_sea_zone(province) == 0xff ? 0xff : 0;
            menu_draw(&province_menu, 1);
            covered = 0;
        }
        item = menu_choose(&province_menu, item);
        switch (item) {
        case 0:
            done = legion_orders_give();
            covered = -1;
            break;
        case 1:
            for (legion = 0; legion < 12; legion++)
                if (legions[legion].type != 0xff && legions[legion].province == province) {
                    menu_disable(&province_menu);
                    if (question_ask(are_you_sure_text)) {
                        if (provinces[province].status == 1) {
                            reputation >>= 1;
                            provinces[province].unrest = provinces[province].unrest > 50 ? 50 : provinces[province].unrest;
                            provinces[province].unrest <<= 1;
                        } else {
                            reputation >>= 2;
                            provinces[province].unrest = provinces[province].unrest > 25 ? 25 : provinces[province].unrest;
                            provinces[province].unrest <<= 2;
                        }
                        talents = provinces[province].wealth;
                        treasury += talents;
                        campaign_totals.plunder += talents;
                        if (talents == 0)
                            message_show(there_s_nothing_plunder_text);
                        else {
                            provinces[province].income >>= 1;
                            provinces[province].wealth = 0;
                            strcpy(file_buffer, you_plunder_province_for_text);
                            strcat(file_buffer, itoa(talents, number, 10));
                            strcat(file_buffer, talents_natives_are_upset_text);
                            message_show(file_buffer);
                        }
                        player_status_draw();
                        province_status_draw(province);
                    }
                    menu_enable(&province_menu);
                    found = -1;
                    break;
                }
            if (found == 0)
                message_show(you_must_have_legion_text);
            menu_draw_item(&province_menu, 1, 0);
            break;
        case 2:
            tribute_choose(province);
            covered = -1;
            break;
        case 3:
            province_games_choose(province);
            covered = -1;
            break;
        case 4:
            fleet_build(province);
            covered = -1;
            break;
        case 5:
            province_list_show();
            menu_draw_item(&province_menu, 5, 0);
            break;
        case 6:
        case 0xff:
            done = -1;
            break;
        }
    }
    map_show(province);
    cursor_pop();
}

/* 0:6f30 - What goes into the panel for a province: its people, status, tribute, manpower and
 * courage, and the difficulty of the game. */
void province_status_draw(WORD province)
{
    char number[34];
    WORD mood;
    int kind;

    mood = province_mood(province);
    strcpy(file_buffer, mood_text);
    strcat(file_buffer, mood_names[mood]);
    text_color = COLOR_BLACK;
    text_draw_centered(file_buffer, 239, 86);
    strcpy(file_buffer, "Status: ");
    strcat(file_buffer, province_status_names[provinces[province].status]);
    strcat(file_buffer, "\nTribute: ");
    strcat(file_buffer, ltoa(provinces[province].tribute, number, 10));
    strcat(file_buffer, "\nManpower: ");
    strcat(file_buffer, ltoa(provinces[province].manpower, number, 10));
    strcat(file_buffer, "\nCourage: ");
    strcat(file_buffer, courage_names[(BYTE)(provinces[province].morale / 25)]);
    text_draw(file_buffer, 171, 106);
    sprite_draw(mood_sprites + mood, 280, 131);
    strcpy(file_buffer, difficulty_names[difficulty[0]]);
    for (kind = 1; kind < 4; kind++)
        if (difficulty[kind] != difficulty[0])
            strcpy(file_buffer, difficulty_names[4]);
    strcat(file_buffer, " level");
    text_draw_centered(file_buffer, 239, 180);
}

/* 0:70ae - Begin a view of a province on the hidden screen. */
void landscape_show(BYTE province)
{
    Archive archive;

    if (archive_open(7, &archive)) {
        draw_to_hidden_screen();
        landscape_draw(province, &archive);
        archive_close(&archive);
    }
}

BYTE landscape_horizon[27] = { 255, 8, 10, 3, 1, 8, 7, 9, 6, 2, 2, 0, 1, 6, 6, 8, 7, 4, 4, 2, 9, 3, 3, 1, 0, 9, 5 };
BYTE clear_sky_chance[27] = {
    0, 85, 90, 70, 40, 80, 90, 50, 50, 50, 70, 60, 40, 40, 50, 70, 70, 80, 90, 60, 50, 50, 50, 35, 30, 30, 30
};
char land_file[11] = "negfgA.cbm";
char horizon_file[11] = "negbgA.cbm";
char sky_file[9] = "sky0.cbm";

/* 0:70de - Draw a province, or Rome instead of Italy. */
void landscape_draw(BYTE province, Archive *archive)
{
    WORD weather;
    Sprite picture;

    if (province == 0) {
        if (picture_load("rome.cbm", archive, &picture)) {
            sprite_draw(&picture, 0, 0);
            picture_free(&picture);
        }
    } else {
        weather = random_below(100);
        draw_color = 11;
        if (graphics_display == 2)
            draw_color = 23;
        draw_filled(0, 0, 319, 31);
        if (clear_sky_chance[province] <= weather) {
            sky_file[3] = random_below(4) + '0';
            if (picture_load(sky_file, archive, &picture)) {
                sprite_draw(&picture, 0, 0);
                picture_free(&picture);
            }
        }
        horizon_file[5] = landscape_horizon[province] + 'A';
        if (picture_load(horizon_file, archive, &picture)) {
            sprite_draw(&picture, 0, 0);
            picture_free(&picture);
        }
        land_file[5] = province + '@';
        if (picture_load(land_file, archive, &picture)) {
            sprite_draw(&picture, 0, 31);
            picture_free(&picture);
        }
    }
    view_draw_edge();
}

/* 0:71df - The shadow of the picture at the top of a province view. */
void view_draw_edge(void)
{
    draw_color = COLOR_BLACK;
    draw_horizontal(1, 63, 319);
    draw_color = COLOR_GRAY;
    draw_horizontal(2, 64, 319);
    draw_color = view_color;
    draw_pixel(0, 63);
    draw_pixel(0, 64);
    draw_pixel(1, 64);
}

/* 0:722f - Show the name of an area that is not Roman, and whose army or fleet is there. */
void foreign_area_show(BYTE area)
{
    int number;
    int found;

    file_buffer[0] = 0;
    for (found = number = 0; number < 11; number++)
        if (invaders[number].army.active && invaders[number].area == area) {
            strcpy(file_buffer, "Marauding Army\nof ");
            strcat(file_buffer, area_names[invaders[number].army.nation]);
            strcat(file_buffer, "\nin ");
            found = -1;
            break;
        }
    if (found == 0 && area > 26)
        for (number = 3; number < 6; number++)
            if (fleets[number].status != 0xff && fleets[number].sea_zone == area) {
                strcpy(file_buffer, fleet_names[number]);
                strcat(file_buffer, "\nin ");
                break;
            }
    strcat(file_buffer, area_names[area]);
    message_show(file_buffer);
}

int prestige = 1;
int prestige_unused = 1;
int rank_prestige[8] = { 10, 30, 60, 90, 120, 150, 190, 255 };
BYTE rank_legions[9] = { 1, 2, 3, 4, 6, 8, 10, 12, 12 };
BYTE rank_fleets[9] = { 0, 0, 1, 1, 2, 2, 3, 3, 3 };
BYTE rank = 0;
char *rank_names[9] = {
    "Officer", "Centurion", "Tribune", "Legatus", "General", "Praetor", "Consul", "Proconsul", "Caesar"
};

/* 0:7302 - Promote the player if there is enough prestige. A rank is never lost, except that the
 * highest one is out of reach while any province is still free. */
void rank_update(void)
{
    BYTE earned;
    WORD province;

    for (earned = 0; earned != 8; earned++)
        if (rank_prestige[earned] >= prestige)
            break;
    if (rank < earned)
        rank = earned;
    if (rank == 8)
        for (province = 0; province < 27; province++)
            if (provinces[province].status == 0) {
                rank = 7;
                break;
            }
}

/* 0:7354 - Prestige stays between 0 and 256. */
void prestige_change(int change)
{
    if (change >= 0)
        prestige = add_capped(prestige, change, 256);
    else
        prestige = subtract_floored(prestige, abs(change), 0);
}
