/* Building fleets and buying ships */
#include "game.h"

extern int mouse_present;
extern BYTE rank;
extern BYTE arrow_last;
extern WORD menu_color;
extern BYTE arrows_held;
extern WORD treasury;
extern char file_buffer[1024];
BYTE province_sea_zone(BYTE province);
extern BYTE rank_fleets[9];
extern Point mouse_position;
void timer0_start(void);
extern WORD mouse_button;
extern WORD text_color;
extern WORD draw_color;
extern BYTE arrow_repeats;
void text_draw_number_right(long value, int x, int y);
WORD menu_item_for_key(Menu *menu, BYTE key);
void menu_disable(Menu *menu);
void mouse_poll(void);
void screen_show_area(int left, int top, int right, int bottom);
extern BYTE map_links[37][8];
WORD menu_item_at(Menu *menu, Point *point);
void draw_filled(int x1, int y1, int x2, int y2);
void screen_save_area(int left, int top, int right, int bottom);
void fleet_panel_draw(WORD type);
void fleet_order_ships(WORD fleet, WORD type, WORD ships_before);
void click_end(void);
void sprite_draw(Sprite *, int, int);
int foreign_fleet_off_coast(BYTE province);
BYTE key_poll(void);
void text_draw_number(long, int, int);
void menu_draw_item(Menu *menu, WORD item, int selected);
void cursor_pop(void);
WORD fleet_panel_key(Menu *);
void text_draw(char *, int, int);
void fleet_ships_draw(int fleet);
void menu_enable(Menu *);
void text_draw_centered(char *text, int x, int y);
void cursor_move(int x, int y);
void message_show(char *text);
void cursor_push(WORD);
void menu_draw(Menu *menu, int background);
WORD fleet_panel_choose(Menu *menu);
WORD timer0_elapsed(void);
WORD menu_choose(Menu *menu, WORD item);
void player_talents_draw(WORD);

Sprite *ship_type_sprites[3];
Sprite *fleet_more_sprite;
Sprite *fleet_less_sprite;

char *fleet_names[7] = {
    "Fleet I", "Fleet II", "Fleet III", "Carthaginian Fleet", "Aegyptian Fleet", "Macedonian Fleet", "Marauding Fleet"
};
Fleet fleets[7] = {
    { { 0, 0, 0 }, 255, 0, 255, 255, 0, 0 },
    { { 0, 0, 0 }, 255, 0, 255, 255, 0, 0 },
    { { 0, 0, 0 }, 255, 0, 255, 255, 0, 0 },
    { { 0, 50, 0 }, 30, 1, 0, 255, 0, 0 },
    { { 0, 0, 100 }, 27, 2, 0, 255, 0, 0 },
    { { 0, 30, 0 }, 28, 3, 0, 255, 0, 0 },
    { { 0, 0, 0 }, 255, 255, 255, 255, 0, 0 }
};
char ships_text[7] = " ships";
MenuItem ship_type_items[4] = {
    { "Triremes:\n              ", 84, 0, { 6, 20, 138, 40 } },
    { "Quinqueremes:\n 999 ships", 81, 0, { 6, 48, 138, 68 } },
    { "Galleons:\n              ", 71, 0, { 6, 76, 138, 96 } },
    { "Continue", 67, 0, { 6, 102, 138, 112 } }
};
MenuItem fleet_menu_items[4] = {
    { "OK", 79, 0, { 40, 28, 72, 37 } },
    { "Cancel", 67, 0, { 76, 28, 119, 37 } },
    { "", 43, 0, { 7, 7, 13, 11 } },
    { "", 45, 0, { 7, 17, 13, 21 } }
};
Menu fleet_menu = { 84, 75, 234, 131, 0, fleet_menu_items, "", 2, 0, 65535 };
Menu ship_type_menu = { 6, 79, 156, 197, 0, ship_type_items, "What type of ships?", 4, 255, 65535 };
ShipOffer ship_offers[3] = { { "Triremes", 5 }, { "Quinquiremes", 10 }, { "Galleons", 20 } };
char you_cannot_command_any_text[43] = "You cannot command any\nfleets at this rank";
char you_cannot_command_any_text_2[48] = "You cannot command any more\nfleets at this rank";
char there_is_no_ocean_text[23] = "There is no ocean here";
char enemy_fleet_prevents_any_text[42] = "The enemy fleet\nprevents any shipbuilding";
char all_fleets_have_been_text[27] = "All fleets have been built";
WORD fleet_button_was_up = 0;
int ships_ordered[3] = { 0, 0, 0 };

/* 0:2456 - Let the player buy ships in a province, for the first Roman fleet off its coast or else
 * for a new one. A fleet that gets ships cannot act before the next turn. A fleet that was lost
 * because it had nowhere to retreat still has its ships in its record. The next new fleet in its
 * place gets them without paying, even if the player buys nothing. */
void fleet_build(BYTE province)
{
    BYTE number, found = 0xff, count, fleet;
    WORD galleys, quinqueremes, third;
    WORD total, item;
    int done;

    done = item = total = 0;
    click_end();
    for (number = count = 0; number < 3; number++)
        if (fleets[number].status != 0xff)
            count++;
    for (fleet = 0; fleet < 3; fleet++)
        if (map_links[province][0] == fleets[fleet].sea_zone && fleets[fleet].status != 0xff) {
            found = fleet;
            break;
        }
    if (found == 0xff)
        for (fleet = 0; fleet < 3; fleet++)
            if (fleets[fleet].status == 0xff)
                break;
    if (province_sea_zone(province) == 0xff)
        message_show(there_is_no_ocean_text);
    else if (rank_fleets[rank] == 0)
        message_show(you_cannot_command_any_text);
    else if (foreign_fleet_off_coast(province))
        message_show(enemy_fleet_prevents_any_text);
    else if (count == 3 && found == 0xff)
        message_show(all_fleets_have_been_text);
    else if (rank_fleets[rank] <= count && found == 0xff)
        message_show(you_cannot_command_any_text_2);
    else {
        cursor_push(0);
        fleet_ships_draw(fleet);
        galleys = fleets[fleet].ships[0];
        quinqueremes = fleets[fleet].ships[1];
        third = fleets[fleet].ships[2];
        number = 0;
        do {
            ships_ordered[number] = 0;
            number++;
        } while (number < 3);
        while (done == 0) {
            item = menu_choose(&ship_type_menu, item);
            menu_disable(&ship_type_menu);
            switch (item) {
            case 0:
                fleet_order_ships(fleet, item, galleys);
                break;
            case 1:
                fleet_order_ships(fleet, item, quinqueremes);
                break;
            case 2:
                fleet_order_ships(fleet, item, third);
                break;
            case 3:
            case 0xff:
                done = -1;
                break;
            }
            menu_draw_item(&ship_type_menu, item, 0);
            menu_enable(&ship_type_menu);
        }
        for (number = 0; number < 3; number++)
            total += fleets[fleet].ships[number];
        if (found == 0xff) {
            if (total) {
                fleets[fleet].status = 2;
                fleets[fleet].legion = 0xff;
                fleets[fleet].home_province = province;
                fleets[fleet].sea_zone = province_sea_zone(province);
            }
        } else if (third + quinqueremes + galleys < total)
            fleets[fleet].status = 2;
        cursor_pop();
    }
}

/* 0:2685 - Is a foreign fleet in the sea next to this province? */
int foreign_fleet_off_coast(BYTE province)
{
    int found = 0;
    BYTE fleet;

    for (fleet = 3; fleet < 6; fleet++)
        if (map_links[province][0] == fleets[fleet].sea_zone && fleets[fleet].status != 0xff)
            found = -1;
    return found;
}

/* 0:26ce - Let the player change the order for one type of ship. Ships from this visit can be given
 * back at the full price, but not the ones that the fleet had before it. Nothing is paid until the
 * player buys. */
void fleet_order_ships(WORD fleet, WORD type, WORD ships_before)
{
    WORD talents, ships;
    int done, change;

    done = change = 0;
    screen_save_area(84, 75, 234, 131);
    fleet_panel_draw(type);
    ships = fleets[fleet].ships[type];
    talents = treasury;
    click_end();
    while (done == 0) {
        draw_color = COLOR_WHITE;
        draw_filled(101, 84, 119, 95);
        text_color = COLOR_BLACK;
        text_draw_number_right(ships_ordered[type] + change, 119, 85);
        draw_color = menu_color;
        draw_filled(194, 116, 229, 126);
        text_color = COLOR_BLACK;
        text_draw_number(talents, 194, 116);
        switch (fleet_panel_choose(&fleet_menu)) {
        case 0:
            if (change > 0) {
                ships_ordered[type] += change;
                fleets[fleet].ships[type] += change;
            } else if (change < 0) {
                change = abs(change);
                ships_ordered[type] -= change;
                fleets[fleet].ships[type] -= change;
            }
            treasury = talents;
            /* falls through */
        case 1:
        case 0xff:
            done = -1;
            break;
        case 2:
            if (ships < 999 && ship_offers[type].price <= talents) {
                ships++;
                change++;
                talents -= ship_offers[type].price;
            }
            break;
        case 3:
            if (ships > ships_before) {
                ships--;
                change--;
                talents += ship_offers[type].price;
            }
            break;
        }
    }
    screen_show_area(84, 75, 234, 131);
    player_talents_draw(treasury);
    fleet_ships_draw(fleet);
}

/* 0:2850 - Without a mouse, the keys are explained instead of showing the menu items. */
void fleet_panel_draw(WORD type)
{
    fleet_menu.item_count = mouse_present ? 2 : 0;
    menu_draw(&fleet_menu, 2);
    fleet_menu.item_count = 4;
    sprite_draw(fleet_more_sprite, 90, 81);
    sprite_draw(fleet_less_sprite, 90, 91);
    text_color = COLOR_BLACK;
    text_draw(ship_offers[type].name, 124, 85);
    text_draw("Cost:", 190, 85);
    text_draw_number(ship_offers[type].price, 214, 85);
    text_draw("Available talents:", 114, 116);
    if (mouse_present == 0)
        text_draw("Enter to Buy      ESC to Cancel", 90, 105);
}

/* 0:28fe - Let the player choose an item of the window. A click counts at once. While the button
 * stays down, the item below the pointer is chosen again about seven times a second, so that the
 * number of ships goes on changing. Returns the number of the item, or MENU_CANCELLED. */
WORD fleet_panel_choose(Menu *menu)
{
    WORD item = 0x100;

    if (mouse_present) {
        cursor_push(1);
        while (item == 0x100) {
            mouse_poll();
            cursor_move(mouse_position.x, mouse_position.y);
            if (mouse_button == 0)
                fleet_button_was_up = -1;
            if (fleet_button_was_up || timer0_elapsed() >= 10) {
                if (mouse_button) {
                    fleet_button_was_up = 0;
                    item = menu_item_at(menu, &mouse_position);
                } else
                    item = menu_item_for_key(menu, key_poll());
                timer0_start();
            }
        }
        cursor_pop();
        return item;
    }
    return fleet_panel_key(menu);
}

/* 0:2981 - Wait until a key chooses an item of the panel: the arrow keys more or fewer ships, Enter
 * and similar keys the purchase. */
WORD fleet_panel_key(Menu *menu)
{
    WORD item = 0x100;
    BYTE key;

    do {
        if (arrows_held && timer0_elapsed() >= 4) {
            timer0_start();
            if (arrows_held & 8)
                item = 2;
            else if (arrows_held & 4)
                item = 3;
            if (arrow_repeats == 0)
                arrows_held ^= arrow_last;
        }
        if (item == 0x100) {
            key = key_poll();
            switch (key) {
            case 0:
                break;
            default:
                item = menu_item_for_key(menu, key);
                break;
            case 13:
            case 16:
            case ' ':
            case '+':
                item = 0;
                break;
            }
        }
    } while (item == 0x100);
    return item;
}

/* 0:2a05 - Sea zone next to a province, or NO_AREA if it has no coast. */
BYTE province_sea_zone(BYTE province)
{
    BYTE zone = 0xff;

    if (map_links[province][0] >= 27 && map_links[province][0] != 0xff)
        zone = map_links[province][0];
    return zone;
}

/* 0:2a30 - Show the menu with the types of ships, how many of each a fleet has, and its name. */
void fleet_ships_draw(int fleet)
{
    WORD type;
    char *space;

    cursor_push(0);
    click_end();
    for (type = 0; type < 3; type++) {
        itoa(fleets[fleet].ships[type], file_buffer, 10);
        space = strchr(ship_type_items[type].text, ' ');
        if (space) {
            space[1] = 0;
            strcat(ship_type_items[type].text, file_buffer);
            strcat(ship_type_items[type].text, ships_text);
        }
    }
    menu_draw(&ship_type_menu, 1);
    sprite_draw(ship_type_sprites[0], 90, 96);
    sprite_draw(ship_type_sprites[1], 82, 121);
    sprite_draw(ship_type_sprites[2], 65, 150);
    text_color = COLOR_BLACK;
    text_draw_centered(fleet_names[fleet], 109, 183);
    cursor_pop();
}
