/* Legions: marching, embarking, their lists and orders */
#include "game.h"

extern BYTE ship_capacity[3];
extern BYTE rank_legions[9];
extern Province provinces[27];
extern BYTE rank;
extern BYTE chosen_area;
extern WORD draw_color;
extern BYTE last_key;
void sprite_draw(Sprite *sprite, int x, int y);
extern char *courage_names[4];
extern WORD menu_color;
extern char continue_word[9];
extern Font font;
extern char *fleet_names[7];
void text_draw(char *text, int x, int y);
extern char what_is_your_command_text[22];
BYTE click_wait(void);
extern WORD treasury;
extern char *area_names[37];
void text_draw_right(char *text, int x, int y);
extern char *continue_text;
extern char file_buffer[1024];
void draw_box(int left, int top, int right, int bottom, WORD color);
extern Point mouse_position;
WORD menu_choose(Menu *menu, WORD item);
extern Fleet fleets[7];
int question_ask(char *text);
extern WORD text_color;
WORD random_below(WORD limit);
extern BYTE map_links[37][8];
void message_show(char *);
void click_end(void);
void text_draw_centered(char *text, int x, int y);
void legion_list_show(void);
void screen_save_area(int left, int top, int right, int bottom);
void screen_show_area(int left, int top, int right, int bottom);
void draw_filled(int x1, int y1, int x2, int y2);
int add_capped(int, int, int);
void cursor_pop(void);
void legion_reinforce(BYTE province, BYTE legion);
char * roman_numeral(WORD);
void cursor_push(WORD change);
void sound_stop(void);
void menu_draw(Menu *menu, int background);
void prestige_change(int amount);
void legion_list_draw(BYTE, char *);
BYTE legions_in_province(BYTE province);
void legion_appoint_commander(WORD legion);
BYTE map_area_at(int x, int y);
void legion_orders_draw(void);
void menu_enable(Menu *menu);
void confirm_wait(void);
void menu_draw_item(Menu *menu, WORD item, int selected);
void text_draw_number_on_field(long value, int x, int y, int width);
void player_talents_draw(WORD talents);
int invaders_fight_on_land(WORD, WORD);
void legion_draw_row(BYTE legion, int y, int in_list);
void map_show(BYTE area);
void cursor_show(void);
void province_manpower_draw(WORD manpower);
int legion_embark(BYTE, BYTE, BYTE);
int talks_hold(BYTE province, BYTE legion);
void menu_disable(Menu *menu);
int legion_raise(BYTE, WORD);
void text_draw_number_right(long value, int x, int y);

Sprite *legion_sprite;
Sprite *legion_at_sea_sprite;
Sprite *legion_target_sprite;

static BYTE province_legions[12];
static BYTE legions_found;
static BYTE legions_known;

Legion legions[13] = {
    { " Ital", 4200, 0, 1, 75, 0, 0, 0, 0, 0, 255, 0, 0 },
    { { 0, 0, 0, 0, 0, 0 }, 0, 0, 0, 0, 255, 255, 0, 0, 255, 255, 255, 0 },
    { { 0, 0, 0, 0, 0, 0 }, 0, 0, 0, 0, 255, 255, 0, 0, 255, 255, 255, 0 },
    { { 0, 0, 0, 0, 0, 0 }, 0, 0, 0, 0, 255, 255, 0, 0, 255, 255, 255, 0 },
    { { 0, 0, 0, 0, 0, 0 }, 0, 0, 0, 0, 255, 255, 0, 0, 255, 255, 255, 0 },
    { { 0, 0, 0, 0, 0, 0 }, 0, 0, 0, 0, 255, 255, 0, 0, 255, 255, 255, 0 },
    { { 0, 0, 0, 0, 0, 0 }, 0, 0, 0, 0, 255, 255, 0, 0, 255, 255, 255, 0 },
    { { 0, 0, 0, 0, 0, 0 }, 0, 0, 0, 0, 255, 255, 0, 0, 255, 255, 255, 0 },
    { { 0, 0, 0, 0, 0, 0 }, 0, 0, 0, 0, 255, 255, 0, 0, 255, 255, 255, 0 },
    { { 0, 0, 0, 0, 0, 0 }, 0, 0, 0, 0, 255, 255, 0, 0, 255, 255, 255, 0 },
    { { 0, 0, 0, 0, 0, 0 }, 0, 0, 0, 0, 255, 255, 0, 0, 255, 255, 255, 0 },
    { { 0, 0, 0, 0, 0, 0 }, 0, 0, 0, 0, 255, 255, 0, 0, 255, 255, 255, 0 },
    { "Rome", 0, 0, 1, 0, 255, 255, 0, 0, 255, 255, 255, 0 }
};
Commander commanders[24] = {
    { "Scipio Africanus", 10, 18, 0, 0 },
    { "Mark Antony", 8, 10, 1, 0 },
    { "Pompey the Great", 8, 14, 1, 0 },
    { "Cornelius Scipio", 7, 15, 1, 0 },
    { "Agrippa", 6, 10, 1, 0 },
    { "Sulla", 5, 10, 1, 0 },
    { "Marius", 5, 16, 1, 0 },
    { "Crassus", 4, 9, 1, 0 },
    { "Lucullus", 3, 12, 1, 0 },
    { "Flaminius", 2, 11, 1, 0 },
    { "Fabius the Delayer", 2, 13, 1, 0 },
    { "Marcus the Meek", 1, 8, 1, 0 },
    { "Fabius Hirrus", 6, 10, 1, 0 },
    { "Rebilus", 5, 10, 1, 0 },
    { "Decimus Curio", 5, 10, 1, 0 },
    { "Labienus", 5, 11, 1, 0 },
    { "Marcus Pedius", 5, 12, 1, 0 },
    { "Lentulus", 4, 8, 1, 0 },
    { "Trebonius", 4, 9, 1, 0 },
    { "Nasidius", 4, 10, 1, 0 },
    { "Lucius Cotta", 3, 12, 1, 0 },
    { "Sabinus", 3, 13, 1, 0 },
    { "Albertus Discreditus", 2, 11, 1, 0 },
    { "Publius Rufus", 1, 8, 1, 0 }
};
WORD legion_infantry_full[3] = { 4200, 4200, 6000 };
WORD legion_cavalry_full[3] = { 0, 300, 600 };
Point map_places[37] = {
    { 125, 114 },
    { 121, 176 },
    { 265, 171 },
    { 191, 134 },
    { 66, 96 },
    { 310, 86 },
    { 280, 119 },
    { 193, 105 },
    { 234, 90 },
    { 225, 126 },
    { 260, 115 },
    { 101, 81 },
    { 97, 60 },
    { 140, 93 },
    { 176, 79 },
    { 48, 142 },
    { 33, 191 },
    { 199, 194 },
    { 304, 131 },
    { 307, 105 },
    { 275, 87 },
    { 142, 147 },
    { 109, 134 },
    { 50, 57 },
    { 83, 109 },
    { 250, 48 },
    { 155, 53 },
    { 254, 144 },
    { 220, 138 },
    { 194, 159 },
    { 144, 166 },
    { 171, 144 },
    { 125, 130 },
    { 91, 147 },
    { 8, 172 },
    { 15, 78 },
    { 218, 81 }
};
Rect force_list_area = { 2, 0, 317, 0 };
char *force_status_names[3] = { "Ready", "Moved", "Forming" };
MenuItem force_menu_items[3] = {
    { "", 49, 0, { 6, 24, 309, 34 } },
    { "", 50, 0, { 6, 34, 309, 44 } },
    { "", 51, 0, { 6, 44, 309, 54 } }
};
Menu force_menu = { 2, 0, 317, 60, 0, force_menu_items, "", 3, 255, 0 };
WORD force_list_shown = 0;
MenuItem legion_menu_items[6] = {
    { "Raise Legion", 82, 0, { 6, 23, 138, 33 } },
    { "Strengthen Legion", 83, 0, { 6, 33, 138, 43 } },
    { "Move Legion", 77, 0, { 6, 43, 138, 53 } },
    { "Upgrade Legion", 85, 0, { 6, 53, 138, 63 } },
    { "Legion List", 76, 0, { 6, 63, 138, 73 } },
    { continue_word, 67, 0, { 6, 73, 138, 83 } }
};
MenuItem legion_type_menu_items[4] = {
    { "Infantry Legion: 20", 73, 0, { 6, 23, 138, 33 } },
    { "Cavalry Legion: 30", 67, 0, { 6, 33, 138, 43 } },
    { "Consular Army: 60", 65, 0, { 6, 43, 138, 53 } },
    { "None", 78, 0, { 6, 53, 138, 63 } }
};
Menu legion_menu = { 6, 79, 156, 197, 0, legion_menu_items, what_is_your_command_text, 6, 255, 65535 };
Menu legion_type_menu = { 6, 79, 156, 197, 0, legion_type_menu_items, "What type of Legion?", 4, 255, 65535 };
char *province_short_names[27] = {
    " Ital", " Car", " Aeg", " Mac", " Gaul", " Par", " Syr", " Thr", " Pont", " Asia", " Cil", " Alp", " Germ", " Dalm",
    " Dac", " Hisp", " Maur", " Cyrn", " Arab", " Mes", " Arm", " Sic", " Sard", " Brit", " Narb", " Scy", " Sar"
};
char *legion_type_names[3] = { "Inf", "Cav", "Army" };
char rank_too_low_text[50] = "Your rank is not high enough\nto wield that power";
char all_legions_raised_text[30] = "All legions have been raised";
char legions_too_many_text[49] = "You cannot command any more\nlegions at this rank";
char no_legion_here_text[34] = "There is no\navailable legion here";
char legion_moved_text[35] = "Legion has already\nacted this turn";
char legions_moved_text[38] = "All legions here have\nacted this turn";
char legion_list_text[18] = "Local Legion List";
char legion_too_dear_text[52] = "You do not have enough\ntalents to raise that legion";
char cavalry_rank_text[49] = "You cannot command a\nCavalry Legion at this rank";
char consular_rank_text[49] = "You cannot command a \nConsular Army at this rank";
char army_complete_text[36] = "Consular Armies\nmay not be upgraded";
char now_army_text[38] = " has been upgraded\nto a Consular Army";
char now_cavalry_text[39] = " has been upgraded\nto a Cavalry Legion";
char legion_full_text[35] = "Legion is already\nat full strength";
char no_recruits_text[48] = "There are not enough\nrecruits to raise a legion";
BYTE legion_prices[3] = { 20, 30, 60 };
char legion_list_heading[46] = "Infantry   Cavalry     Location      Status";
char force_list_heading[46] = "Infantry   Cavalry     Courage      Status";
char legionnaires_must_be_left_text[53] = " Legionnaires must be left behind.\nBoard the Legion?";
char select_legion_text[18] = "  Select Legion  ";

/* 0:3828 - Let the player choose where a legion goes: to a neighbouring province, or on board of a
 * fleet off the coast. It has then acted in this turn, even if it did not get there. The map is
 * shown again at the end. */
void legion_march(BYTE legion)
{
    BYTE area, next, fleet, from, shown = 0xff;
    int done = 0;
    WORD n, number;
    BYTE fleets_there[8];

    from = legions[legion].province;
    cursor_push(CURSOR_HIDE);
    for (n = 0; n < 8; n++) {
        fleets_there[n] = 0xff;
        next = map_links[from][n];
        if (next < 27)
            sprite_draw(legion_target_sprite, map_places[next].x, map_places[next].y);
        if (from < 27)
            for (number = 0; number < 3; number++)
                if (next == fleets[number].sea_zone && fleets[number].status != 0xff && fleets[number].legion == 0xff) {
                    fleets_there[n] = number;
                    sprite_draw(legion_target_sprite, map_places[next].x - 3, map_places[next].y - 4);
                    break;
                }
    }
    cursor_show();
    while (!done) {
        click_end();
        if (click_wait() == 0) {
            if (last_key == 27)
                break;
        } else {
            area = map_area_at(mouse_position.x, mouse_position.y);
            if (area == from)
                done = -1;
            for (n = 0; n < 8; n++)
                if (map_links[from][n] == area) {
                    fleet = fleets_there[n];
                    if (fleet != 0xff && legion_embark(fleet, legion, from)) {
                        fleets[fleet].legion = legion;
                        legions[legion].fleet = fleet;
                        legions[legion].status = FORCE_MOVED;
                        legions[legion].province = area;
                        done = -1;
                    }
                    if (area < 27) {
                        legions[legion].status = FORCE_MOVED;
                        sound_stop();
                        if (invaders_fight_on_land(area, legion)) {
                            if (provinces[area].status == 0) {
                                done = talks_hold(area, legion);
                                if (done) {
                                    if (area > 5)
                                        prestige_change(5);
                                    else if (area == 2)
                                        prestige_change(30);
                                    else
                                        prestige_change(15);
                                }
                            } else
                                done = -1;
                            if (done) {
                                shown = legions[legion].province = area;
                                if (from >= 27)
                                    legions[legion].fleet = fleets[legions[legion].fleet].legion = 0xff;
                            }
                        } else
                            shown = from;
                        done = -1;
                    }
                }
        }
    }
    map_show(shown);
    cursor_pop();
}

/* 0:3a30 - How much of a legion a fleet can take on board. Horses go first, and each needs as much
 * room as 4 men. Returns how many men and horses stay behind. */
WORD legion_fit_aboard(int fleet, int legion, WORD *cavalry, WORD *infantry)
{
    WORD type, room, left;
    WORD ships = 0;     /* matches with workaround: nobody uses this sum, see docs/rebuild.md */
    DWORD capacity = 0;

    for (left = type = 0; type < 3; type++) {
        ships += fleets[fleet].ships[type];
        capacity += (DWORD)fleets[fleet].ships[type] * ship_capacity[type];
    }
    if (capacity >= 10000)
        capacity = 10000;
    *cavalry = legions[legion].cavalry;
    *infantry = legions[legion].infantry;
    room = capacity;
    if (*cavalry * 4 >= room) {
        left = *cavalry - room / 4;
        *cavalry = room / 4;
        room = 0;
    } else
        room -= *cavalry * 4;
    if (*infantry >= room) {
        left += *infantry - room;
        *infantry = room;
    }
    return left;
}

/* 0:3ae2 - Take a legion on board of a fleet, as far as there is room. The others become recruits
 * of the province again, up to the most that it can have. Returns false if the player does not want
 * to leave them behind; then nothing changes. The caller notes which fleet has the legion. A fleet
 * always has ships. Without any, the original would divide by zero and crash. */
int legion_embark(BYTE fleet, BYTE legion, BYTE province)
{
    WORD ships = 0, left, cavalry, infantry;
    int type;

    left = legion_fit_aboard(fleet, legion, &cavalry, &infantry);
    if (left) {
        itoa(left, file_buffer, 10);
        strcat(file_buffer, legionnaires_must_be_left_text);
        if (question_ask(file_buffer) == 0)
            return 0;
    }
    legions[legion].cavalry = cavalry;
    legions[legion].infantry = infantry;
    for (type = 0; type < 3; type++)
        ships += fleets[fleet].ships[type];
    fleets[fleet].men_per_ship = (cavalry * 4 + infantry) / ships;
    provinces[province].manpower = add_capped(provinces[province].manpower, left, provinces[province].manpower_full);
    return -1;
}

/* 0:3bad - Let the player choose one of the legions in an area, which can also be a sea zone. Those
 * that have acted in this turn can only be chosen with `moved_too`. A single legion is taken
 * without asking. The list stays on the screen until force_list_close. Returns NONE if no legion
 * can be chosen, or if the player gives up. The list has only the first three legions. If all of
 * them have acted and another one has not, the player can only give up. */
BYTE legion_choose(BYTE area, int moved_too)
{
    BYTE count, chosen = 12;
    WORD line = 0;

    count = legions_in_province(area);
    if (count == 0)
        return 0xff;
    if (count > 3)
        count = 3;
    force_menu.item_count = count;
    cursor_push(0);
    if (count > 1 || legions[province_legions[0]].status)
        legion_list_draw(area, legions_known ? select_legion_text : 0);
    if (count > 1 && (legions_known || moved_too)) {
        menu_enable(&force_menu);
        while (chosen == 12) {
            line = menu_choose(&force_menu, line);
            if (line == 0xff)
                chosen = 0xff;
            else if (legions[province_legions[line]].status && moved_too == 0)
                message_show(legion_moved_text);
            else
                chosen = province_legions[line];
        }
        menu_disable(&force_menu);
    } else {
        chosen = province_legions[0];
        if (legions[chosen].status && moved_too == 0) {
            if (count > 1)
                message_show(legions_moved_text);
            else
                message_show(legion_moved_text);
            chosen = 0xff;
        }
    }
    cursor_pop();
    return chosen;
}

/* 0:3cae - List the legions in a province. If a list is shown already, only its title is replaced.
 * */
void legion_list_draw(BYTE province, char *title)
{
    BYTE line, count;
    BYTE number;
    int y;

    cursor_push(0);
    count = legions_in_province(province);
    if (count) {
        if (force_list_shown == 0) {
            line = font.height + 2;
            y = 5;
            y = title ? line + 5 : y;
            if (count > 3)
                count = 3;
            force_menu.item_count = count;
            force_list_area.bottom = force_menu.area.bottom = (count + 1) * line + y + 7;
            screen_save_area(2, 0, 317, force_menu.area.bottom);
            menu_draw(&force_menu, 2);
            text_color = COLOR_BLACK;
            text_draw(force_list_heading, 115, y);
            y += line;
            for (number = 0; number < count; number++) {
                legion_draw_row(province_legions[number], y, -1);
                y = line + y;
            }
        }
        if (title) {
            draw_color = menu_color;
            draw_filled(7, 5, 312, 15);
            text_color = COLOR_WHITE;
            text_draw_centered(title, 160, 5);
        }
        force_list_shown = -1;
    }
    cursor_pop();
}

/* 0:3db5 - The number and name, the type, the men and the status. In a list the courage is shown as
 * well, otherwise the province or the fleet where the legion is. */
void legion_draw_row(BYTE legion, int y, int in_list)
{
    int x;

    text_color = COLOR_BLACK;
    if (in_list)
        x = 35;
    else
        x = 25;
    text_draw_right(roman_numeral(legions[legion].number), x, y);
    x += 2;
    text_draw(legions[legion].name, x, y);
    text_draw(legion_type_names[legions[legion].type], 77, y);
    text_draw_number_right(legions[legion].infantry, 144, y);
    text_draw_number_right(legions[legion].cavalry, 188, y);
    if (in_list == 0)
        if (legions[legion].fleet == 0xff)
            text_draw_centered(area_names[legions[legion].province], 236, y);
        else
            text_draw_centered(fleet_names[legions[legion].fleet], 236, y);
    else
        text_draw_centered(courage_names[legions[legion].morale / 25], 236, y);
    text_draw_centered(force_status_names[legions[legion].status], 292, y);
}

/* 0:3ea1 */
void legion_box_draw(BYTE legion)
{
    force_list_area.bottom = (font.height + 6) * 2 + font.line_spacing;
    cursor_push(0);
    screen_save_area(2, 0, 317, force_list_area.bottom);
    draw_box(2, 0, 317, force_list_area.bottom, menu_color);
    text_color = COLOR_BLACK;
    text_draw(force_list_heading, 115, 5);
    legion_draw_row(legion, font.height + font.line_spacing + 5, -1);
    cursor_pop();
}

/* 0:3f21 */
void force_list_close(void)
{
    if (force_list_shown)
        screen_show_area(force_list_area.left, force_list_area.top, force_list_area.right, force_list_area.bottom);
    force_list_shown = 0;
}

/* 0:3f42 - List the legions in a province; returns how many there are. */
BYTE legions_in_province(BYTE province)
{
    BYTE count;
    WORD legion;

    count = legions_found = legions_known = 0;
    for (legion = 0; legion < 12; legion++)
        if (legions[legion].type != 0xff) {
            legions_found++;
            if (legions[legion].province == province) {
                province_legions[count++] = legion;
                if (legions[legion].status == 0)
                    legions_known++;
            }
        }
    return count;
}

/* 0:3f95 - Turn a legion into one of the next better type. It gets no more men, so it is not
 * complete then. */
void legion_upgrade(BYTE legion)
{
    char text[80];

    text[0] = 0;
    strcpy(text, legions[legion].name);
    switch (legions[legion].type) {
    case 0:
        if (rank < 2)
            message_show(cavalry_rank_text);
        else if (legion_prices[1] - legion_prices[0] <= (WORD)treasury) {
            treasury += legion_prices[0] - legion_prices[1];
            legions[legion].type = 1;
            message_show(strcat(text, now_cavalry_text));
        } else
            message_show(legion_too_dear_text);
        break;
    case 1:
        if (rank < 6)
            message_show(consular_rank_text);
        else if (legion_prices[2] - legion_prices[1] <= (WORD)treasury) {
            treasury += legion_prices[1] - legion_prices[2];
            legions[legion].type = 2;
            message_show(strcat(text, now_army_text));
        } else
            message_show(legion_too_dear_text);
        break;
    case 2:
        message_show(army_complete_text);
        break;
    }
    player_talents_draw(treasury);
}

/* 0:4063 - Let the player give orders to the legions in the chosen province. Returns true if the
 * player has gone to the map with one of them, which ends the visit to the province. */
int legion_orders_give(void)
{
    int done = 0;
    WORD item, type;

    type = item = 0;
    cursor_push(0);
    legion_orders_draw();
    while (done == 0) {
        item = menu_choose(&legion_menu, item);
        switch (item) {
        case 0:
            click_end();
            if (legions_found == 12)
                message_show(all_legions_raised_text);
            else if (rank_legions[rank] <= legions_found)
                message_show(legions_too_many_text);
            else {
                int raised;

                menu_draw(&legion_type_menu, 1);
                raised = 0;
                while (raised == 0) {
                    type = menu_choose(&legion_type_menu, type);
                    switch (type) {
                    case 2:
                        if (rank < 6) {
                            message_show(consular_rank_text);
                            break;
                        }
                    case 1:
                        if (rank < 2) {
                            message_show(cavalry_rank_text);
                            break;
                        }
                    case 0:
                        if (legion_raise(chosen_area, type) == 0)
                            break;
                    default:
                        raised = -1;
                        break;
                    }
                    menu_draw_item(&legion_type_menu, type, 0);
                }
                force_list_close();
                legion_orders_draw();
            }
            break;
        case 1: {
            BYTE legion;

            menu_disable(&legion_menu);
            legion = legion_choose(chosen_area, 0);
            if (legion < 12) {
                legion_reinforce(chosen_area, legion);
                force_list_close();
            }
            legion_list_draw(chosen_area, legion_list_text);
            menu_enable(&legion_menu);
            break;
        }
        case 2: {
            BYTE legion;

            menu_disable(&legion_menu);
            legion = legion_choose(chosen_area, 0);
            menu_enable(&legion_menu);
            if (legion < 12) {
                force_list_close();
                map_show(chosen_area);
                legion_box_draw(legion);
                cursor_show();
                legion_march(legion);
                cursor_pop();
                return -1;
            }
            legion_list_draw(chosen_area, legion_list_text);
            break;
        }
        case 3: {
            BYTE legion;

            menu_disable(&legion_menu);
            legion = legion_choose(chosen_area, -1);
            if (legion < 12) {
                legion_upgrade(legion);
                force_list_close();
            }
            legion_list_draw(chosen_area, legion_list_text);
            menu_enable(&legion_menu);
            break;
        }
        case 4:
            force_list_close();
            legion_list_show();
            legion_list_draw(chosen_area, legion_list_text);
            break;
        case 5:
        case 0xff:
            force_list_close();
            done = -1;
            break;
        }
        menu_draw_item(&legion_menu, item, 0);
    }
    cursor_pop();
    return 0;
}

/* 0:4238 */
void map_draw_legions(void)
{
    WORD number;
    BYTE area;
    Sprite *sprite;

    for (number = 0; number < 12; number++)
        if (legions[number].type != 0xff) {
            sprite = legion_at_sea_sprite;
            area = legions[number].province;
            if (area < 27)
                sprite = legion_sprite;
            sprite_draw(sprite, map_places[area].x, map_places[area].y);
        }
}

/* 0:427e - Show the list of all legions until the player clicks or presses a key. */
void legion_list_show(void)
{
    BYTE legion;
    int height, top, bottom, y;
    char text[60];

    cursor_push(0);
    legions_in_province(chosen_area);
    if (legions_found) {
        height = (BYTE)((legions_found + 3) * font.height + font.line_spacing + 12);
        top = (200 - height) / 2;
        bottom = height + top;
        y = font.line_spacing + top + 5;
        screen_save_area(2, top, 317, bottom);
        draw_box(2, top, 317, bottom, menu_color);
        strcpy(text, "Complete Legion List -- ");
        strcat(text, continue_text);
        text_color = COLOR_WHITE;
        text_draw_centered(text, 160, top + 5);
        text_color = COLOR_BLACK;
        text_draw(legion_list_heading, 115, (font.height + 3) * 2 + top);
        y += font.height * 2;
        for (legion = 0; legion < 12; legion++)
            if (legions[legion].type != 0xff)
                legion_draw_row(legion, y += font.height, 0);
        confirm_wait();
        screen_show_area(2, top, 317, bottom);
    }
    cursor_pop();
}

/* 0:4390 - Raise a legion in a province. It is smaller than usual if there are not enough recruits.
 * Returns false if there are hardly any, or if the player cannot pay for it. The price is the same
 * for a small one, and it would even be paid with 12 legions already. The caller has to look at
 * that first. */
int legion_raise(BYTE province, WORD type)
{
    int raised = 0, men, cavalry, infantry, slot;

    men = provinces[province].manpower;
    if (men < 100) {
        message_show(no_recruits_text);
        return 0;
    }
    if (legion_prices[type] <= (WORD)treasury) {
        slot = legion_infantry_full[type];
        cavalry = legion_cavalry_full[type];
        infantry = slot;
        if (infantry + cavalry > men)
            if (cavalry > men) {
                cavalry = men;
                infantry = 0;
            } else
                infantry = men - cavalry;
        for (slot = 0; slot < 12; slot++)
            if (legions[slot].type == 0xff) {
                legions[slot].type = type;
                legions[slot].infantry = infantry;
                legions[slot].cavalry = cavalry;
                legions[slot].morale = provinces[province].morale;
                legions[slot].province = province;
                legions[slot].status = 2;
                legions[slot].met_elephants = 0;
                legions[slot].home_province = province;
                legions[slot].fleet = 0xff;
                strcpy(legions[slot].name, province_short_names[province]);
                provinces[province].legions_raised++;
                if (provinces[province].legions_raised > 50)
                    provinces[province].legions_raised = 1;
                legions[slot].number = provinces[province].legions_raised;
                provinces[province].manpower -= infantry + cavalry;
                legion_appoint_commander(slot);
                break;
            }
        treasury -= legion_prices[type];
        raised = -1;
    } else
        message_show(legion_too_dear_text);
    player_talents_draw(treasury);
    province_manpower_draw(provinces[province].manpower);
    return raised;
}

/* 0:44e3 - The money changes while the panel of the player is shown. */
void player_talents_draw(WORD talents)
{
    draw_color = menu_color;
    text_color = COLOR_BLACK;
    text_draw_number_on_field((long)talents, 211, 167, 55);
}

/* 0:450e - The same for the manpower on the panel of a province. */
void province_manpower_draw(WORD manpower)
{
    draw_color = menu_color;
    text_color = COLOR_BLACK;
    text_draw_number_on_field((long)manpower, 225, 128, 24);
}

/* 0:4539 - Fill a legion up with recruits of a province. The player pays the share of a whole
 * legion's price that belongs to the new men; if there is not enough money, fewer of them join. At
 * most a quarter of the province's recruits can ride. The morale becomes the average of the old and
 * the new men, and the legion cannot do anything else in this turn. If a legion without any men
 * gets none, the original divides by zero and crashes. Here nothing happens then. */
void legion_reinforce(BYTE province, BYTE legion)
{
    BYTE type;
    WORD old, full, cavalry, infantry, affordable, recruits, added;

    infantry = cavalry = 0;
    type = legions[legion].type;
    full = legion_cavalry_full[type] + legion_infantry_full[type];
    if (legion_infantry_full[type] == legions[legion].infantry && legions[legion].cavalry == legion_cavalry_full[type]) {
        message_show(legion_full_text);
        return;
    }
    old = legions[legion].infantry + legions[legion].cavalry;
    if (legion_prices[type] > treasury)
        affordable = (DWORD)treasury * full / legion_prices[type];
    else
        affordable = provinces[province].manpower;
    recruits = provinces[province].manpower;
    recruits = recruits > affordable ? affordable : recruits;
    if (legions[legion].cavalry < legion_cavalry_full[type])
        if (legion_cavalry_full[type] - legions[legion].cavalry < (cavalry = min(provinces[province].manpower / 4, recruits)))
            cavalry = legion_cavalry_full[type] - legions[legion].cavalry;
    recruits -= cavalry;
    if (legions[legion].infantry < legion_infantry_full[type])
        if (legion_infantry_full[type] - legions[legion].infantry < (infantry = recruits))
            infantry = legion_infantry_full[type] - legions[legion].infantry;
    legions[legion].cavalry += cavalry;
    legions[legion].infantry += infantry;
    added = infantry + cavalry;
    provinces[province].manpower -= added;
    legions[legion].morale = (provinces[province].morale * (DWORD)added + (DWORD)legions[legion].morale * old) / (added + old);
    treasury -= legion_prices[type] * (DWORD)added / full;
    if (added)
        legions[legion].status = 2;
    player_talents_draw(treasury);
    province_manpower_draw(provinces[province].manpower);
}

/* 0:470e - Show the menu for the legions in the chosen province, and a list of them. */
void legion_orders_draw(void)
{
    cursor_push(0);
    click_end();
    menu_draw(&legion_menu, 1);
    legion_list_draw(chosen_area, legion_list_text);
    cursor_pop();
}

/* 0:4731 - Give a legion a commander at random and say who it is. If nobody is left, those who have
 * died are available again. There are more commanders than legions, so there is always one.
 * Otherwise the original would use whatever number is left in memory; here it would be the first
 * commander. */
void legion_appoint_commander(WORD legion)
{
    BYTE number, available[24];
    WORD count = 0, commander;

    if (legions[legion].type != 0xff) {
        number = 0;
        do {
            if (commanders[number].status == 1)
                available[count++] = number;
            number++;
        } while (number < 24);
        if (count == 0)
            for (number = 0; number < 24; number++)
                if (commanders[number].status) {
                    commanders[number].status = 1;
                    available[count++] = number;
                }
        commander = available[random_below(count)];
        legions[legion].commander = commander;
        commanders[commander].status = 0;
        strcpy(file_buffer, commanders[commander].name);
        strcat(file_buffer, " is assigned\nto command ");
        strcat(file_buffer, roman_numeral(legions[legion].number));
        strcat(file_buffer, legions[legion].name);
        message_show(file_buffer);
    }
}

/* 0:4814 - Remove a legion. Its commander becomes available again unless he is dead, and the fleet
 * that carried it is empty. The original does not check for a legion without a commander and would
 * then change unrelated memory. */
void legion_destroy(WORD legion)
{
    legions[legion].type = 0xff;
    if (commanders[legions[legion].commander].status != 2)
        commanders[legions[legion].commander].status = 1;
    legions[legion].province = 0xff;
    if (legions[legion].fleet != 0xff)
        legions[legion].fleet = fleets[legions[legion].fleet].legion = 0xff;
}
