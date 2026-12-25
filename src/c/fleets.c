/* Fleets on the map, and their lists */
#include "game.h"

extern Point mouse_position;
extern char *fleet_names[7];
extern Fleet fleets[7];
extern Legion legions[13];
extern Point map_places[37];
extern Rect force_list_area;
extern char *force_status_names[3];
extern Menu force_menu;
extern WORD force_list_shown;
extern char *continue_text;
extern BYTE map_links[37][8];
extern WORD menu_color;
extern WORD text_color;
extern BYTE last_key;
extern BYTE chosen_area;
void sprite_draw(Sprite *sprite, int x, int y);
extern Font font;
void cursor_show(void);
void cursor_push(WORD change);
void cursor_pop(void);
void program_disk_wait(void);
BYTE fleets_in_zone(BYTE sea_zone);
void fleet_list_draw(BYTE sea_zone, char *title);
void fleet_draw_row(BYTE fleet, int y);
void draw_box(int left, int top, int right, int bottom, WORD color);
BYTE click_wait(void);
void click_end(void);
void confirm_wait(void);
void map_show(BYTE area);
int invaders_fight_at_sea(BYTE sea_zone, BYTE fleet);
WORD menu_choose(Menu *menu, WORD item);
void menu_enable(Menu *menu);
void menu_disable(Menu *menu);
void menu_draw(Menu *menu, int background);
void message_show(char *text);
char * roman_numeral(WORD number);
void screen_save_area(int left, int top, int right, int bottom);
void screen_show_area(int left, int top, int right, int bottom);
BYTE map_area_at(int x, int y);
void text_draw(char *text, int x, int y);
void text_draw_number_right(long value, int x, int y);
void text_draw_centered(char *text, int x, int y);
int foreign_fleets_fight(BYTE sea_zone, BYTE roman_fleet);

Sprite *roman_fleet_sprite;
Sprite *fleet_target_sprite;
Sprite *foreign_fleet_sprite;

static BYTE zone_fleets_ready;
static BYTE zone_fleets[3];
static BYTE roman_fleets;

/* 0:2af6 */
void map_draw_fleets(void)
{
    WORD number;
    BYTE area;
    Sprite *sprite;

    for (number = 0; number < 6; number++)
        if (fleets[number].status != 0xff) {
            area = fleets[number].sea_zone;
            sprite = roman_fleet_sprite;
            if (number >= 3)
                sprite = foreign_fleet_sprite;
            sprite_draw(sprite, map_places[area].x, map_places[area].y);
        }
}

/* 0:2b3e - Let the player choose a neighbouring sea zone, and send a fleet there. The map is shown
 * again at the end; the pointer goes to the chosen zone, even if the fleet did not get there. */
void fleet_sail(BYTE fleet)
{
    BYTE area, legion, from, shown = 0xff;
    int done = 0;
    WORD n;

    from = fleets[fleet].sea_zone;
    cursor_push(CURSOR_HIDE);
    for (n = 0; n < 8; n++) {
        area = map_links[from][n];
        if (area >= 27 && area != 0xff)
            sprite_draw(fleet_target_sprite, map_places[area].x, map_places[area].y);
    }
    cursor_show();
    while (!done) {
        click_end();
        if (click_wait() == 0) {
            if (last_key == 27)
                done = -1;
        } else {
            area = map_area_at(mouse_position.x, mouse_position.y);
            if (area == from)
                done = -1;
            if (area >= 27 && area != 0xff)
                for (n = 0; n < 8; n++)
                    if (map_links[from][n] == area) {
                        fleets[fleet].status = FORCE_MOVED;
                        program_disk_wait();
                        if (invaders_fight_at_sea(area, fleet) && foreign_fleets_fight(area, fleet) == 1) {
                            fleets[fleet].sea_zone = area;
                            legion = fleets[fleet].legion;
                            if (legion != 0xff)
                                legions[legion].province = area;
                        }
                        done = -1;
                        shown = area;
                        break;
                    }
        }
    }
    map_show(shown);
    cursor_pop();
}

char fleet_list_heading[51] = "Triremes  Quinqueremes  Galleons   Legion   Status";
char fleet_moved_text[34] = "Fleet has already\nacted this turn";
char all_fleets_here_have_text[37] = "All fleets here have\nacted this turn";
char select_fleet_text[13] = "Select Fleet";
BYTE fleet_unused = 0;

/* 0:2c6d - Let the player choose one of the Roman fleets in a sea zone that can still act this
 * turn. If it is the only fleet there, it is taken at once. Otherwise a list appears, which stays
 * on the screen until force_list_close. Returns NONE if no fleet can act, or if the player gives
 * up. */
BYTE fleet_choose(BYTE sea_zone)
{
    BYTE count, chosen = 3;
    WORD line = 0;

    count = fleets_in_zone(sea_zone);
    if (count == 0)
        return 0xff;
    if (count > 3)
        count = 3;
    force_menu.item_count = count;
    cursor_push(0);
    if (count > 1 || fleets[zone_fleets[0]].status != 0)
        fleet_list_draw(sea_zone, zone_fleets_ready ? select_fleet_text : 0);
    if (count > 1 && zone_fleets_ready) {
        menu_enable(&force_menu);
        while (chosen == 3) {
            line = menu_choose(&force_menu, line);
            if (line == 0xff)
                chosen = 0xff;
            else if (fleets[zone_fleets[line]].status == 0)
                chosen = zone_fleets[line];
            else
                message_show(fleet_moved_text);
        }
        menu_disable(&force_menu);
    } else {
        chosen = zone_fleets[0];
        if (fleets[chosen].status != 0) {
            if (count > 1)
                message_show(all_fleets_here_have_text);
            else
                message_show(fleet_moved_text);
            chosen = 0xff;
        }
    }
    cursor_pop();
    return chosen;
}

/* 0:2d5e - List the Roman fleets in a sea zone; returns how many there are. */
BYTE fleets_in_zone(BYTE sea_zone)
{
    BYTE count;
    WORD fleet;

    count = roman_fleets = zone_fleets_ready = 0;
    for (fleet = 0; fleet < 3; fleet++)
        if (fleets[fleet].status != 0xff) {
            roman_fleets++;
            if (fleets[fleet].sea_zone == sea_zone) {
                zone_fleets[count++] = fleet;
                if (fleets[fleet].status == 0)
                    zone_fleets_ready++;
            }
        }
    return count;
}

/* 0:2db0 - List the Roman fleets in a sea zone. If a list is shown already, only the title is
 * drawn. */
void fleet_list_draw(BYTE sea_zone, char *title)
{
    BYTE line, count;
    BYTE number;
    int y;

    cursor_push(0);
    count = fleets_in_zone(sea_zone);
    if (count) {
        if (force_list_shown == 0) {
            line = font.height + 2;
            y = 5;
            if (title)
                y = line + 5;
            if (count > 3)
                count = 3;
            force_menu.item_count = count;
            force_list_area.bottom = force_menu.area.bottom = (count + 1) * line + y + 7;
            screen_save_area(2, 0, 317, force_menu.area.bottom);
            menu_draw(&force_menu, 2);
            text_color = COLOR_BLACK;
            text_draw(fleet_list_heading, 80, y);
            y += line;
            for (number = 0; number < count; number++) {
                fleet_draw_row(zone_fleets[number], y);
                y += line;
            }
        }
        text_color = COLOR_WHITE;
        text_draw_centered(title, 160, 5);
        force_list_shown = -1;
    }
    cursor_pop();
}

/* 0:2e94 */
void fleet_draw_row(BYTE fleet, int y)
{
    BYTE legion;
    char text[10];

    text_color = COLOR_BLACK;
    text_draw(fleet_names[fleet], 25, y);
    text_draw_number_right(fleets[fleet].ships[0], 104, y);
    text_draw_number_right(fleets[fleet].ships[1], 162, y);
    text_draw_number_right(fleets[fleet].ships[2], 216, y);
    legion = fleets[fleet].legion;
    if (legion == 0xff)
        strcpy(text, "None");
    else
        strcpy(text, roman_numeral(legions[legion].number));
    text_draw_centered(text, 256, y);
    text_draw_centered(force_status_names[fleets[fleet].status], 295, y);
}

/* 0:2f58 */
void fleet_box_draw(BYTE fleet)
{
    force_list_area.bottom = (font.height + 6) * 2 + font.line_spacing;
    cursor_push(0);
    screen_save_area(2, 0, 317, force_list_area.bottom);
    draw_box(2, 0, 317, force_list_area.bottom, menu_color);
    text_color = COLOR_BLACK;
    text_draw(fleet_list_heading, 80, 5);
    fleet_draw_row(fleet, font.height + font.line_spacing + 5);
    cursor_pop();
}

/* 0:2fd4 - Show the list of all Roman fleets until the player clicks or presses a key. */
void fleet_list_show(void)
{
    BYTE number, height;
    int top, bottom, y;
    char title[60];

    cursor_push(0);
    fleets_in_zone(chosen_area);
    if (roman_fleets) {
        height = (roman_fleets + 3) * font.height + font.line_spacing + 12;
        top = (200 - height) / 2;
        bottom = height + top;
        y = font.line_spacing + top + 5;
        screen_save_area(2, top, 317, bottom);
        draw_box(2, top, 317, bottom, menu_color);
        strcpy(title, "Complete Fleet List -- ");
        strcat(title, continue_text);
        text_color = COLOR_WHITE;
        text_draw_centered(title, 160, top + 5);
        text_color = COLOR_BLACK;
        text_draw(fleet_list_heading, 80, (font.height + 3) * 2 + top);
        y += font.height * 2;
        for (number = 0; number < 3; number++)
            if (fleets[number].status != 0xff)
                fleet_draw_row(number, y += font.height);
        confirm_wait();
        screen_show_area(2, top, 317, bottom);
    }
    cursor_pop();
}
