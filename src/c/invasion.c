/* The armies of the other nations; also messages, questions and menus */
#include "game.h"

extern Fleet fleets[7];
extern WORD turn_number;
extern WORD menu_color;
extern Font font;
extern BYTE arrows_held;
extern Sprite *foreign_fleet_sprite;
extern Legion legions[13];
extern WORD text_color;
extern WORD draw_color;
extern Point map_places[37];
extern char *area_names[37];
extern Commander commanders[24];
void menu_draw_item(Menu *menu, WORD item, int selected);
extern DrawTarget draw_target;
void draw_filled(int x1, int y1, int x2, int y2);
extern Point mouse_position;
extern BYTE map_links[37][8];
void text_draw_centered(char *, int, int);
extern Province provinces[27];
extern char *fleet_names[7];
int rect_contains(int x, int y, Rect *rect);
extern BYTE last_key;
void screen_show_area(int, int, int, int);
extern BYTE reputation;
Rect text_box(char *text, int min_width, WORD extra_lines, int x, int y);
extern char roman_text[13];
void invader_advance(WORD invader);
extern BYTE arrow_repeats;
void screen_copy_area(DrawTarget *from, DrawTarget *to, Rect *area, int x, int y);
extern BYTE arrow_last;
void draw_line(int x1, int y1, int x2, int y2);
extern int mouse_present;
void screen_save_area(int left, int top, int right, int bottom);
extern BYTE ship_capacity[3];
char * roman_numeral(WORD number);
WORD naval_battle_run(BYTE roman_fleet, BYTE enemy_fleet);
void invader_create_random(void);
BYTE key_poll(void);
WORD menu_item_for_key(Menu *menu, BYTE key);
void draw_box(int left, int top, int right, int bottom, WORD color);
extern char file_buffer[1024];
void fleet_retreat(BYTE fleet);
void prestige_change(int amount);
void cursor_pop(void);
void timer0_start(void);
void program_disk_wait(void);
void menu_draw_handles(Menu *menu);
void draw_panel(int x, int y);
void great_nation_invade(void);
void invasion_announce(WORD invader, WORD area, WORD number, char *name);
int add_capped(int value, int amount, int maximum);
void message_show(char *text);
void invader_embark(WORD slot);
void cursor_push(WORD change);
void fleets_rebuild_foreign(WORD home_province);
int text_width(char *text);
WORD timer0_elapsed(void);
void legion_destroy(WORD legion);
WORD random_below(WORD limit);
int land_battle_run(WORD province, WORD legion, WORD invader);
BYTE click_wait(void);
WORD menu_choose_by_key(Menu *menu, WORD item);
void story_print(char *text, WORD color, char quote);
void text_draw(char *text, int x, int y);
void confirm_wait(void);
void click_end(void);
void menu_erase_handles(Menu *menu);
void legion_appoint_commander(WORD legion);
WORD menu_item_at(Menu *menu, Point *point);
void invader_create(WORD slot, WORD province, WORD nation);
void sprite_draw(Sprite *sprite, int x, int y);

Sprite *invader_sprite;
Invader invaders[14];
Sprite *menu_button_sprite;
int story_y;

/* 0:4afa - A Roman fleet that wants to enter a sea zone fights the armies that are crossing it, one
 * after the other, until it does not win. If both sides lose all their ships, that counts as a
 * victory. */
int invaders_fight_at_sea(BYTE sea_zone, BYTE fleet)
{
    int won = -1;
    WORD invader;

    for (invader = 0; invader < 11; invader++)
        if (invaders[invader].army.active && invaders[invader].area == sea_zone) {
            invasion_announce(invader, sea_zone, 0, fleet_names[fleet]);
            program_disk_wait();
            invader_embark(invader);
            if (!(naval_battle_run(fleet, 6) & 2)) {
                won = 0;
                break;
            }
        }
    return won;
}

/* 0:4b5f - A legion that wants to enter a province fights all the armies there, one after the
 * other. It does so even after a defeat. */
int invaders_fight_on_land(WORD province, WORD legion)
{
    int won = -1;
    WORD invader;

    for (invader = 0; invader < 11; invader++)
        if (invaders[invader].army.active && invaders[invader].area == province) {
            invasion_announce(invader, province, legions[legion].number, legions[legion].name);
            program_disk_wait();
            if (land_battle_run(province, legion, invader))
                invaders[invader].army.active = 0;
            else
                won = 0;
        }
    return won;
}

BYTE invasion_chance[5][7] = {
    { 30, 40, 0, 0, 0, 0, 30 },
    { 13, 25, 5, 5, 35, 5, 12 },
    { 5, 10, 70, 5, 5, 0, 5 },
    { 12, 10, 20, 30, 10, 5, 13 },
    { 15, 0, 0, 30, 30, 10, 15 }
};
BYTE random_invasion_chance[6] = { 10, 20, 40, 60, 80, 0 };
BYTE great_nation_area[7] = { 1, 3, 10, 4, 12, 2, 15 };
BYTE great_nation_province[7] = { 1, 3, 10, 4, 12, 2, 1 };
BYTE nations_unused[8] = { 0, 1, 1, 0, 0, 1, 1, 0 };
BYTE sea_zone_distance[10] = { 3, 2, 2, 2, 1, 1, 2, 3, 3, 3 };
char *invasion_words[11] = {
    "An army from ", 0, "\ninvades ", 0, "\n", roman_text, 0, " meets the enemy on\nthe ", 0, "field of battle.",
    "rolling waves of destiny."
};
WORD foreign_fleet_type[3] = { 1, 2, 1 };
WORD foreign_fleet_size[3] = { 50, 100, 30 };
BYTE great_invasion_chance = 10;

/* 0:4bcc - Tell the player that an army has arrived in an area, and which legion or fleet is there
 * to fight it. Fleets have no number (0). */
void invasion_announce(WORD invader, WORD area, WORD number, char *name)
{
    WORD part;

    invasion_words[1] = area_names[invaders[invader].army.nation];
    invasion_words[3] = area_names[area];
    roman_numeral(number);
    invasion_words[6] = name;
    invasion_words[8] = area >= 27 ? invasion_words[10] : invasion_words[9];
    strcpy(file_buffer, invasion_words[0]);
    for (part = 1; part < 9; part++)
        strcat(file_buffer, invasion_words[part]);
    message_show(file_buffer);
}

/* 0:4c44 - What the other nations do in a turn: their armies move on, a new one may come, and they
 * get more men. */
void foreign_forces_act(void)
{
    WORD n, men, invader, type, count, nation;

    if (turn_number >= 5) {
        for (n = 0; n < 11; n++)
            if (invaders[n].army.active)
                invader_advance(n);
        great_invasion_chance = add_capped(great_invasion_chance, 10, 50);
        if ((BYTE)random_below(100) < great_invasion_chance) {
            great_nation_invade();
            great_invasion_chance = 10;
        } else {
            count = 0;
            for (n = 0; n < 27; n++)
                if (provinces[n].status)
                    count++;
            if ((BYTE)random_below(100) < random_invasion_chance[count / 5])
                invader_create_random();
        }
        for (n = 0; n < 11; n++)
            if (invaders[n].army.active) {
                nation = invaders[n].army.nation;
                invaders[n].army.infantry = provinces[nation].infantry_full > invaders[n].army.infantry + 100 ?
                    invaders[n].army.infantry + 100 : provinces[nation].infantry_full;
                invaders[n].army.cavalry = provinces[nation].cavalry_full > invaders[n].army.cavalry + 20 ?
                    invaders[n].army.cavalry + 20 : provinces[nation].cavalry_full;
            }
        for (n = 3; n < 6; n++)
            if (fleets[n].status != 0xff) {
                invader = n + 8;
                type = foreign_fleet_type[n - 3];
                men = invaders[invader].army.infantry + 100 > 8000 ? 8000 : invaders[invader].army.infantry + 100;
                if (fleets[n].ships[type] < foreign_fleet_size[n - 3])
                    fleets[n].ships[type]++;
                men = ship_capacity[type] * fleets[n].ships[type] > men ? men : ship_capacity[type] * fleets[n].ships[type];
                invaders[invader].army.infantry = men;
                fleets[n].men_per_ship = men / fleets[n].ships[type];
            }
    }
}

/* 0:4dd5 - One of the great nations attacks, from turn 5 on. If its army is still in the field, any
 * other province does. */
void great_nation_invade(void)
{
    WORD period, chance, nation, total;

    period = min((WORD)(turn_number - 5) >> 3, 4);
    chance = random_below(100);
    for (nation = total = 0; nation < 7; nation++) {
        total += invasion_chance[period][nation];
        if (total > chance)
            break;
    }
    if (invaders[nation].army.active)
        invader_create_random();
    else {
        invaders[nation].wandering = 0;
        invader_create(nation, great_nation_area[nation], great_nation_province[nation]);
    }
}

/* 0:4e4d - Raise an army in a random free province; half of them wander around. If four such armies
 * are active already, the original forgets to choose a slot and uses whatever number is left in
 * memory. Here nothing happens then. */
void invader_create_random(void)
{
    WORD number, slot, province;
    int any_free = 0;

    for (number = 7; number < 11; number++)
        if (invaders[number].army.active == 0) {
            slot = number;
            break;
        }
    if (slot < 11) {
        for (number = 1; number < 27; number++)
            if (provinces[number].status == 0)
                any_free = -1;
        if (any_free) {
            do
                province = random_below(26) + 1;
            while (provinces[province].status != 0);
            if (random_below(10) > 4)
                invaders[slot].wandering = 0;
            else
                invaders[slot].wandering = 1;
            invader_create(slot, province, province);
        }
    }
}

/* 0:4ee1 - Raise an invading army in a free province. It copies the province's army at full
 * strength. `nation` can differ: Carthage also attacks from Spain. */
void invader_create(WORD slot, WORD province, WORD nation)
{
    if (provinces[province].status == 0) {
        invaders[slot].area = province;
        invaders[slot].army.nation = nation;
        invaders[slot].army.infantry = provinces[province].infantry_full;
        invaders[slot].army.cavalry = provinces[province].cavalry_full;
        invaders[slot].army.elephants = provinces[province].elephants;
        invaders[slot].army.discipline = provinces[province].discipline;
        invaders[slot].army.morale = provinces[province].morale;
        invaders[slot].army.active = -1;
    }
}

/* 0:4f47 - The turn of an invading army: it moves by one area, if the Romans there do not stop it.
 * An army that has been in Italy since its last turn goes home, unless it wanders around. The
 * original then sends it on all the same, to whatever area is left in memory, so that a Roman fleet
 * there may have to fight an army that is gone. Here nothing more happens. */
void invader_advance(WORD invader)
{
    BYTE other, next_distance, distance;
    WORD from, area, link;
    WORD count;
    BYTE choices[8];
    char text[80];

    from = invaders[invader].area;
    if (invaders[invader].wandering == 1) {
        for (count = link = 0; link < 8; link++) {
            other = map_links[from][link];
            if (other != 0xff)
                choices[count++] = other;
        }
        area = choices[random_below(count)];
    } else if (from) {
        if (from < 27)
            distance = provinces[from].distance;
        else
            distance = sea_zone_distance[from - 27];
        count = 0;
        for (link = 0; link < 8; link++) {
            other = map_links[from][link];
            if (other != 0xff) {
                if (other < 27)
                    next_distance = provinces[other].distance;
                else
                    next_distance = sea_zone_distance[other - 27];
                if (distance > next_distance)
                    choices[count++] = other;
            }
        }
        area = choices[random_below(count)];
    } else
        invaders[invader].army.active = 0;
    if (area < 27) {
        if (area == 0) {
            legions[12].morale = provinces[0].morale;
            legions[12].type = 2;
            legions[12].fleet = 0xff;
            legions[12].home_province = legions[12].met_elephants = legions[12].status = legions[12].province = legions[12].number = 0;
        }
        for (link = 0; link < 12; link++)
            if (legions[link].type != 0xff && legions[link].province == area) {
                invasion_announce(invader, area, legions[link].number, legions[link].name);
                program_disk_wait();
                if (land_battle_run(area, link, invader)) {
                    invaders[invader].army.active = 0;
                    break;
                }
            }
        if (area == 0 && invaders[invader].army.active && provinces[area].status != 0) {
            strcpy(text, "The Marauding Army of ");
            strcat(text, area_names[invaders[invader].army.nation]);
            strcat(text, "\nMeets the Roman Garrison");
            message_show(text);
            other = legions[12].commander;
            if (other == 0xff || commanders[other].status != 0)
                legion_appoint_commander(12);
            legions[12].infantry = provinces[0].infantry;
            legions[12].cavalry = provinces[0].cavalry;
            program_disk_wait();
            if (land_battle_run(0, 12, invader)) {
                provinces[0].infantry = legions[12].infantry;
                provinces[0].cavalry = legions[12].cavalry;
                invaders[invader].army.active = 0;
            }
        }
        if (invaders[invader].army.active) {
            for (link = 0; link < 12; link++)
                if (legions[link].province == area)
                    legion_destroy(link);
            invaders[invader].area = area;
            if (area < 27 && provinces[area].status != 0) {
                reputation = reputation * (5 - provinces[area].status) / 4;
                provinces[area].was_lost = 0xff;
                provinces[area].status = 0;
                fleets_rebuild_foreign(area);
                if (area > 5)
                    prestige_change(-5);
                else if (area == 2)
                    prestige_change(-30);
                else
                    prestige_change(-15);
            }
        }
    } else {
        invaders[invader].area = area;
        for (other = 0; other < 3; other++)
            if (fleets[other].status != 0xff && fleets[other].sea_zone == area) {
                invasion_announce(invader, area, 0, fleet_names[other]);
                program_disk_wait();
                invader_embark(invader);
                link = naval_battle_run(other, 6);
                if (link & 2)
                    break;
                if (link & 4)
                    fleet_retreat(other);
            }
    }
}

char empty_text[1] = { 0 };
char continue_word[9] = "Continue";
char yes_text[4] = "Yes";
char no_text[3] = "No";
char hit_any_key_continue_text[24] = "Hit any key to continue";
char click_text[18] = "Click to continue";
char *continue_text = hit_any_key_continue_text;
MenuItem yes_no_items[2] = { { yes_text, 89, 0, { 0, 0, 0, 0 } }, { no_text, 78, 0, { 0, 0, 0, 0 } } };
Menu yes_no_menu = { 0, 0, 0, 0, 0, yes_no_items, empty_text, 2, 0, 65535 };

/* 0:5264 - A beaten Roman fleet leaves its sea zone for a neighbouring one that is not further away
 * from Rome and has no foreign fleet. If there is none, the fleet is lost. */
void fleet_retreat(BYTE fleet)
{
    BYTE area, target, zone, distance;
    WORD link, other;
    int found = 0;

    zone = fleets[fleet].sea_zone;
    distance = sea_zone_distance[zone - 27];
    for (link = 0; link < 8; link++) {
        area = map_links[zone][link];
        if (area != 0xff && area >= 27 && sea_zone_distance[area - 27] <= distance) {
            target = area;
            for (other = 3; other < 6; other++)
                if (area == fleets[other].sea_zone && fleets[other].status != 0xff)
                    target = 0xff;
            if (target != 0xff) {
                fleets[fleet].sea_zone = target;
                fleets[fleet].status = 1;
                area = fleets[fleet].legion;
                if (area != 0xff)
                    legions[area].province = target;
                found = -1;
                break;
            }
        }
    }
    if (found == 0) {
        message_show("Your fleet has\nnowhere to retreat\nand is destroyed!");
        fleets[fleet].status = 0xff;
        if (fleets[fleet].legion != 0xff)
            legion_destroy(fleets[fleet].legion);
    }
}

/* 0:5344 - Put an invading army on ships of one random type, with one ship in eight to spare. An
 * army too small for a single ship makes the original divide by zero and crash. Here it gets one
 * ship. */
void invader_embark(WORD slot)
{
    WORD type, load, ships, number;

    type = random_below(3);
    load = (invaders[slot].army.elephants * 2 + invaders[slot].army.cavalry) * 4 + invaders[slot].army.infantry;
    ships = load / ship_capacity[type];
    ships += ships / 8;
    for (number = 0; number < 3; number++)
        if (type == number)
            fleets[6].ships[number] = ships;
        else
            fleets[6].ships[number] = 0;
    fleets[6].sea_zone = invaders[slot].area;
    fleets[6].status = 0;
    fleets[6].legion = slot;
    fleets[6].men_per_ship = load / ships;
}

/* 0:53e1 - An invader at sea looks like a fleet. The crews of the foreign fleets are left out,
 * because the fleets have their own markers. */
void map_draw_invaders(void)
{
    WORD number, area;
    Sprite *sprite;

    for (number = 0; number < 11; number++)
        if (invaders[number].army.active) {
            area = invaders[number].area;
            if (area < 27)
                sprite = invader_sprite;
            else
                sprite = foreign_fleet_sprite;
            sprite_draw(sprite, map_places[area].x, map_places[area].y);
        }
}

/* 0:541d - Remove the foreign fleet based in a province. Used when the province becomes Roman. */
void fleets_disband_foreign(WORD home_province)
{
    WORD fleet;

    for (fleet = 3; fleet < 6; fleet++)
        if (fleets[fleet].home_province == home_province)
            fleets[fleet].status = 0xff;
}

/* 0:5444 - Give a province that is no longer Roman its own fleet back. If nothing is left of it,
 * the new one has only a fifth of the size. */
void fleets_rebuild_foreign(WORD home_province)
{
    WORD fleet, type, left;

    for (fleet = 3; fleet < 6; fleet++) {
        if (fleets[fleet].home_province == home_province) {
            for (type = left = 0; type < 3; type++) {
                left += fleets[fleet].ships[type];
                fleets[fleet].ships[type] = 0;
            }
            type = foreign_fleet_type[fleet - 3];
            fleets[fleet].ships[type] = foreign_fleet_size[fleet - 3];
            if (left == 0)
                fleets[fleet].ships[type] /= 5;
            fleets[fleet].status = 0;
        }
    }
}

/* 0:54ec - Let the player choose an item with the mouse or by key. Returns its number, or
 * MENU_CANCELLED. Without a mouse, `item` is the one selected at first. */
WORD menu_choose(Menu *menu, WORD item)
{
    WORD chosen = 0x100;

    if (mouse_present) {
        cursor_push(1);
        click_end();
        while (chosen == 0x100)
            if (click_wait() == 1)
                chosen = menu_item_at(menu, &mouse_position);
            else
                chosen = menu_item_for_key(menu, last_key);
        menu_draw_item(menu, chosen, -1);
        click_end();
        cursor_pop();
        return chosen;
    }
    return menu_choose_by_key(menu, item);
}

/* 0:554f - Number of the menu item under a point, or NO_MENU_ITEM. */
WORD menu_item_at(Menu *menu, Point *point)
{
    Point place;
    BYTE item;

    place = *point;
    if (rect_contains(place.x, place.y, (Rect *)menu)) {
        place.x -= menu->area.left;
        place.y -= menu->area.top;
        for (item = 0; item < menu->item_count; item++)
            if (rect_contains(place.x, place.y, &menu->items[item].area))
                return item;
    }
    return 0x100;
}

/* 0:55b7 - Number of the menu item that a key selects, MENU_CANCELLED for Escape, or NO_MENU_ITEM. */
WORD menu_item_for_key(Menu *menu, BYTE key)
{
    WORD item;

    key = toupper(key);
    for (item = 0; item < menu->item_count; item++)
        if (menu->items[item].hotkey == key)
            return item;
    if (key == 27)
        return 0xff;
    return 0x100;
}

/* 0:560e */
void menu_enable(Menu *menu)
{
    menu->active = -1;
    menu_draw_handles(menu);
}

/* 0:5623 */
void menu_disable(Menu *menu)
{
    menu->active = 0;
    menu_erase_handles(menu);
}

/* 0:5638 - Draw a whole menu on one of the MENU_... backgrounds. */
void menu_draw(Menu *menu, WORD background)
{
    BYTE item;

    cursor_push(0);
    if (background == 2)
        draw_box(menu->area.left, menu->area.top, menu->area.right, menu->area.bottom, menu_color);
    else if (background == 1)
        draw_panel(menu->area.left, menu->area.top);
    for (item = 0; item < menu->item_count; item++) {
        if (menu->items[item].disabled)
            text_color = 6;
        else
            text_color = menu->text_color;
        text_draw(menu->items[item].text, menu->items[item].area.left + menu->area.left + 11,
                  menu->items[item].area.top + menu->area.top);
    }
    if (menu->active)
        menu_draw_handles(menu);
    cursor_pop();
}

/* 0:56da - Draw the title and what is in front of the items. */
void menu_draw_handles(Menu *menu)
{
    BYTE item, line;
    int x, top, bottom;

    draw_color = COLOR_GRAY;
    for (item = 0; item < menu->item_count; item++) {
        x = menu->items[item].area.left + menu->area.left;
        top = menu->items[item].area.top + menu->area.top;
        bottom = menu->items[item].area.bottom + menu->area.top - 1;
        if (mouse_present == 0)
            sprite_draw(menu_button_sprite, x, top + 1);
        else if (menu->one_handle == 0) {
            for (line = 1; line < 4; line++)
                draw_line(line * 2 + x, top, line * 2 + x, bottom);
            draw_line(x + 1, top, x + 7, top);
            draw_line(x + 1, bottom, x + 7, bottom);
        }
    }
    if (menu->one_handle && mouse_present) {
        x = menu->items->area.left + menu->area.left;
        top = menu->items->area.top + menu->area.top;
        bottom = menu->items[(BYTE)(menu->item_count - 1)].area.bottom + menu->area.top - 1;
        for (line = 0; line < 3; line++) {
            x += 2;
            draw_line(x, top, x, bottom);
        }
        draw_line(x - 5, top, x + 1, top);
        draw_line(x - 5, bottom, x + 1, bottom);
    }
    text_color = menu->text_color ^ 15;
    text_draw_centered(menu->title, (menu->area.right + menu->area.left) / 2, menu->area.top + 6);
}

/* 0:581b - Show that the menu cannot be used now. Single handles stay. */
void menu_erase_handles(Menu *menu)
{
    draw_color = menu_color;
    if (menu->one_handle)
        draw_filled(menu->items->area.left + menu->area.left, menu->items->area.top + menu->area.top,
                    menu->items->area.left + menu->area.left + 8,
                    menu->items[(BYTE)(menu->item_count - 1)].area.bottom + menu->area.top - 1);
    text_color = 6;
    text_draw_centered(menu->title, (menu->area.right + menu->area.left) / 2, menu->area.top + 6);
}

/* 0:587f - Draw the text of an item again, for example when another one is selected. */
void menu_draw_item(Menu *menu, WORD item, int selected)
{
    int x, y;

    if (item != 0xff) {
        cursor_push(0);
        draw_color = menu_color;
        if (menu->items[item].disabled)
            text_color = 6;
        else
            text_color = menu->text_color;
        if (selected) {
            draw_color = COLOR_GRAY;
            text_color = COLOR_WHITE;
        }
        x = menu->items[item].area.left + menu->area.left;
        y = menu->items[item].area.top + menu->area.top;
        text_draw(menu->items[item].text, x + 11, y);
        if (mouse_present == 0)
            draw_filled(x + 2, y + 3, x + 6, y + 5);
        cursor_pop();
    }
}

/* 0:5925 - Let the player move the selection with the arrow keys, starting at an item, until a key
 * chooses one. Returns its number, or MENU_CANCELLED. If no item is selected at first, the arrow
 * keys go to the last one or to the first one. */
WORD menu_choose_by_key(Menu *menu, WORD item)
{
    BYTE key;
    WORD found;

    menu_draw_item(menu, item, -1);
    for (;;) {
        if (arrows_held && timer0_elapsed() >= 10) {
            timer0_start();
            menu_draw_item(menu, item, 0);
            if (arrows_held == 8 || arrows_held == 2) {
                if (item == 0)
                    item = menu->item_count;
                item--;
            }
            if (arrows_held == 4 || arrows_held == 1)
                if (menu->item_count == ++item)
                    item = 0;
            menu_draw_item(menu, item, -1);
            if (arrow_repeats == 0)
                arrows_held ^= arrow_last;
        }
        key = key_poll();
        switch (key) {
        case 0:
            break;
        default:
            found = menu_item_for_key(menu, key);
            if (found != 0x100) {
                menu_draw_item(menu, item, 0);
                menu_draw_item(menu, found, -1);
                return found;
            }
            break;
        case 13:
        case 16:
        case ' ':
        case '+':
            return item;
        }
    }
}

/* 0:59f8 - Show a message until the player clicks or presses a key. */
void message_show(char *text)
{
    Rect window;

    if (text) {
        cursor_push(0);
        window = text_box(text, text_width(continue_text), 1, 159, 99);
        screen_save_area(window.left -= 7, window.top -= 7, window.right += 7, window.bottom += 7);
        draw_box(window.left, window.top, window.right, window.bottom, menu_color);
        text_color = COLOR_BLACK;
        text_draw_centered(text, (window.right + window.left) / 2, window.top + 7);
        text_color = COLOR_WHITE;
        text_draw_centered(continue_text, 159, window.bottom - 15);
        confirm_wait();
        screen_show_area(window.left, window.top, window.right, window.bottom);
        cursor_pop();
    }
}

/* 0:5abe - Show a message that starts with a name, for example of a file. */
void message_show_about(char *text, char *about)
{
    strcpy(file_buffer, text);
    strcat(file_buffer, about);
    message_show(file_buffer);
}

/* 0:5ae6 - Print empty lines. */
void story_skip_lines(WORD count)
{
    WORD line;

    for (line = 0; line < count; line++)
        story_print(empty_text, 0, 0);
}

char story_quote[2] = " ";
Rect story_rest = { 120, 86, 305, 190 };

/* 0:5b08 - Print a text of up to 254 characters below the last one, in as many lines as it needs.
 * `quote` is put before and after it, 0 = nothing. */
void story_print(char *text, WORD color, char quote)
{
    char words[258], line[62];
    char *word;
    WORD line_height, width;
    int done;

    done = 0;
    width = 0;
    line_height = font.height + font.line_spacing - 1;
    text_color = color;
    story_rest.top = line_height + 86;
    if (quote) {
        story_quote[0] = words[0] = quote;
        strncpy(words + 1, text, 254);
        strcat(words, story_quote);
    } else
        strncpy(words, text, 256);
    word = strtok(words, " ");
    line[0] = 0;
    while (done == 0) {
        if (text_width(word) + width > 186 || word == 0) {
            if (story_y + line_height > 190) {
                screen_copy_area(&draw_target, &draw_target, &story_rest, 120, 86);
                story_y -= line_height;
                draw_color = menu_color;
                draw_filled(120, story_y, 305, story_y + line_height);
            }
            text_draw(line, 120, story_y);
            story_y += line_height;
            line[0] = 0;
        }
        if (word == 0)
            done = -1;
        else {
            strcat(line, word);
            strcat(line, " ");
            width = text_width(line);
            word = strtok(0, " ");
        }
    }
}

/* 0:5c44 - Ask a question; true for yes. "No" is selected at first. */
int question_ask(char *text)
{
    WORD answer;
    int middle, height;

    cursor_push(0);
    yes_no_menu.area = text_box(text, 74, 1, 159, 99);
    middle = ((yes_no_menu.area.right += 7) - (yes_no_menu.area.left -= 7)) / 2;
    yes_no_items[0].area.left = middle - 30;
    yes_no_items[0].area.right = middle - 2;
    yes_no_items[1].area.left = middle + 6;
    yes_no_items[1].area.right = middle + 30;
    height = (yes_no_menu.area.bottom += 7) - (yes_no_menu.area.top -= 7);
    yes_no_items[0].area.top = yes_no_items[1].area.top = height - 16;
    yes_no_items[0].area.bottom = yes_no_items[1].area.bottom = height - 6;
    screen_save_area(yes_no_menu.area.left, yes_no_menu.area.top, yes_no_menu.area.right, yes_no_menu.area.bottom);
    menu_draw(&yes_no_menu, 2);
    text_color = COLOR_WHITE;
    text_draw_centered(text, (yes_no_menu.area.right + yes_no_menu.area.left) / 2, yes_no_menu.area.top + 7);
    answer = menu_choose(&yes_no_menu, 1);
    screen_show_area(yes_no_menu.area.left, yes_no_menu.area.top, yes_no_menu.area.right, yes_no_menu.area.bottom);
    cursor_pop();
    return answer == 0;
}
