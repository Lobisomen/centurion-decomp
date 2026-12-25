/* The beginning of the program, and the turns */
#include "game.h"

void disk_errors_restore(void);
void rome_orders_give(void);
void click_end(void);
void legion_march(BYTE legion);
WORD province_mood(WORD province);
void cursor_pop(void);
void province_check_rebellion(WORD province);
void foreign_area_show(BYTE area);
void legion_destroy(WORD legion);
char * roman_numeral(WORD number);
void province_list_show(void);
void graphics_start(void);
extern WORD legion_infantry_full[3];
extern WORD games_wanted[2];
extern Rect end_turn_button;
BYTE click_wait(void);
extern Point mouse_position;
void drives_detect(void);
void timer_restore(void);
BYTE map_area_at(int x, int y);
void map_show(BYTE area);
void fleet_sail(BYTE fleet);
void cursor_hide(void);
void fleet_box_draw(BYTE fleet);
extern Legion legions[13];
extern Province provinces[27];
extern Rect year_box;
extern char *area_names[37];
extern char file_buffer[1024];
void province_orders_give(BYTE province);
extern char games_province;
int game_menu_choose(void);
int game_prepare(void);
void display_detect(void);
extern Fleet fleets[7];
BYTE legion_choose(BYTE area, int moved_too);
int subtract_floored(int value, int amount, int minimum);
void rank_update(void);
void draw_filled(int x1, int y1, int x2, int y2);
void cursor_push(WORD change);
void foreign_forces_act(void);
void text_mode_show(void);
void message_show(char *text);
extern WORD draw_color;
extern WORD legion_cavalry_full[3];
int add_capped(int value, int amount, int maximum);
extern BYTE reputation;
extern BYTE rank;
void clock_read(void);
extern WORD treasury;
void prestige_change(int amount);
extern int prestige;
extern BYTE tandy_more_pages;
int rect_contains(int x, int y, Rect *rect);
BYTE fleet_choose(BYTE sea_zone);
void turn_end(void);
void fleet_list_show(void);
void fleets_rebuild_foreign(WORD home_province);
void cursor_show(void);
int question_ask(char *text);
void legion_box_draw(BYTE legion);
void program_disk_wait(void);
void ending_show(void);
void keyboard_restore(void);
void game_quit(int code);
extern WORD turn_number;
void sound_stop(void);
int land_battle_run(WORD province, WORD legion, WORD invader);
void options_read(int count, char *words[]);
extern BYTE sound_on;
void legion_list_show(void);
void event_happen(WORD tribute);
void force_list_close(void);

char unused_text[18];
char roman_text[13];
BYTE last_key;
BYTE chosen_area;
CampaignTotals campaign_totals;

char *rebellion_words[6] = { "A Rebellion in ", 0, "!!\n", roman_text, 0, " meets the rebel army\non the field of battle." };
char *rebels_words[3] = { "Rebellious citizens in ", 0, "\nthrow off the Roman yoke!\nYou have lost a province." };
char *revolt_words[3] = { "The Revolt in\n", 0, " Fails!" };

/* 0:079e - Play until the player leaves the game, has won it or has lost the last province. */
void cdecl main(int count, char *words[])
{
    int over = 0, exists;
    BYTE button, area, fleet, legion;
    WORD number;

    clock_read();
    display_detect();
    options_read(count, words);
    tandy_more_pages = 0xff;
    graphics_start();
    drives_detect();
    if (game_prepare() == 0)
        game_quit(1);
    draw_color = COLOR_BLACK;
    draw_filled(0, 0, 319, 199);
    map_show(0);
    cursor_show();
    while (over == 0) {
        button = click_wait();
        if (button) {
            if (rect_contains(mouse_position.x, mouse_position.y, &end_turn_button))
                turn_end();
            else if (rect_contains(mouse_position.x, mouse_position.y, &year_box)) {
                sound_stop();
                over = game_menu_choose();
                map_show(0xff);
            } else {
                area = map_area_at(mouse_position.x, mouse_position.y);
                if (area < 27) {
                    if (provinces[area].status) {
                        chosen_area = area;
                        if (button == 1) {
                            sound_stop();
                            if (area == 0)
                                rome_orders_give();
                            else
                                province_orders_give(area);
                        } else if (button == 2) {
                            legion = legion_choose(area, 0);
                            force_list_close();
                            if (legion < 12) {
                                legion_box_draw(legion);
                                legion_march(legion);
                            }
                        }
                    } else
                        foreign_area_show(area);
                } else if (area != 0xff) {
                    fleet = 0xff;
                    for (number = 0; number < 6; number++)
                        if (fleets[number].sea_zone == area && fleets[number].status != 0xff)
                            fleet = number;
                    if (fleet == 0xff)
                        foreign_area_show(area);
                    else if (button == 1) {
                        if (fleet < 3) {
                            fleet = fleet_choose(area);
                            force_list_close();
                            if (fleet < 3) {
                                fleet_box_draw(fleet);
                                fleet_sail(fleet);
                            }
                        } else
                            foreign_area_show(area);
                    } else if (button == 2) {
                        legion = legion_choose(area, 0);
                        force_list_close();
                        if (legion < 12) {
                            legion_box_draw(legion);
                            legion_march(legion);
                        }
                    }
                }
            }
        } else
            switch ((BYTE)toupper(last_key)) {
            case 27:
                sound_stop();
                over = game_menu_choose();
                map_show(0xff);
                break;
            case 'E':
                turn_end();
                break;
            case 'F':
                fleet_list_show();
                break;
            case 'L':
                legion_list_show();
                break;
            case 'M':
                map_show(0xff);
                break;
            case 'P':
                province_list_show();
                break;
            case 'Q':
                if (question_ask("Really Quit?"))
                    over = -1;
                break;
            }
        exists = 0;
        for (number = 0; number < 27; number++)
            if (provinces[number].status)
                exists = -1;
        if (exists == 0) {
            message_show("Sic Transit Gloria Mundi\nThe Roman Empire Has Fallen");
            over = -1;
        }
        click_end();
        if (rank == 8) {
            over = -1;
            program_disk_wait();
            ending_show();
        }
    }
    game_quit(0);
}

/* 0:09ba - The player's turn is over: all forces rest, the provinces pay and may rebel, the other
 * nations act, and something unexpected may happen. The tribute for the report at the end of the
 * campaign is not what the provinces have paid. The original adds what a 28th province would have
 * paid, likely because that line should be in the loop. A letter of some text is in that place, so
 * every turn counts for the same number of talents. */
void turn_end(void)
{
    WORD talents = 0;
    WORD n, growth, kept;
    int full, favor;
    char unrest;

    cursor_push(CURSOR_KEEP);
    reputation = add_capped(reputation, 5, 100);
    if (games_wanted[0])
        provinces[0].unrest = add_capped(provinces[0].unrest, 15, 100);
    else if (games_wanted[1])
        provinces[games_province].unrest = add_capped(provinces[games_province].unrest, 15, 100);
    for (n = 0; n < 12; n++)
        if (legions[n].type != 0xff) {
            legions[n].status = FORCE_READY;
            legions[n].morale = add_capped(legions[n].morale, 2, 99);
            if (legions[n].fleet == 0xff) {
                legions[n].infantry = add_capped(legions[n].infantry, 100, legion_infantry_full[legions[n].type]);
                if (legions[n].type)
                    legions[n].cavalry = add_capped(legions[n].cavalry, 10, legion_cavalry_full[legions[n].type]);
            }
        }
    for (n = 0; n < 3; n++)
        if (fleets[n].status != 0xff)
            fleets[n].status = FORCE_READY;
    for (n = 0; n < 27; n++) {
        provinces[n].status_turns++;
        if (provinces[n].status == 0 || n == 0) {
            provinces[n].infantry = add_capped(provinces[n].infantry, 100, provinces[n].infantry_full);
            provinces[n].cavalry = add_capped(provinces[n].cavalry, 25, provinces[n].cavalry_full);
        }
        if (provinces[n].status) {
            growth = provinces[n].manpower_full / 40;
            if (growth < 50)
                growth = 50;
            provinces[n].manpower = add_capped(provinces[n].manpower, growth, provinces[n].manpower_full);
            full = provinces[n].income * provinces[n].status / 4;
            unrest = provinces[n].unrest;
            switch (provinces[n].tribute_level) {
            case 0:
                provinces[n].tribute = 0;
                unrest = subtract_floored(unrest, 10, 0);
                break;
            case 1:
                provinces[n].tribute = full / 4;
                unrest = subtract_floored(unrest, 5, 0);
                break;
            case 2:
                provinces[n].tribute = full / 2;
                unrest = add_capped(unrest, 5, 100);
                break;
            case 3:
                provinces[n].tribute = full * 3 / 4;
                unrest = add_capped(unrest, 10, 100);
                break;
            case 4:
                provinces[n].tribute = full;
                unrest = add_capped(unrest, 20, 100);
                break;
            }
            if (provinces[n].agreed_level < provinces[n].tribute_level) {
                if (reputation < 15)
                    reputation = 0;
                else
                    reputation -= 15;
                provinces[n].unrest = add_capped(provinces[n].unrest, 30, 100);
            }
            provinces[(WORD)n].unrest = unrest < 1 ? 1 : unrest;
            provinces[n].full_tribute = full;
            /* the compiler turns the - 50 * x / y into + x * -50 / y */
            kept = 50 * provinces[n].manpower / provinces[n].manpower_full + 50 - provinces[n].tribute * 50 / (full + 1);
            if (n == 0)
                favor = (long)reputation * kept * prestige / 25500;
            else
                favor = reputation * provinces[n].status * kept / 400;
            favor = favor < 1 ? 1 : favor;
            favor = favor > 99 ? 99 : favor;
            provinces[n].favor = favor;
            province_check_rebellion(n);
            if (provinces[n].status && provinces[0].status) {
                talents += provinces[n].tribute;
                if ((BYTE)(25 * provinces[n].status) < reputation && provinces[n].status_turns > 5 && province_mood(n) >= 2) {
                    provinces[n].status_turns = 0;
                    provinces[n].status++;
                    if (provinces[n].status > 4)
                        provinces[n].status = 4;
                    else
                        prestige_change(1);
                }
            }
        }
    }
    foreign_forces_act();
    if (reputation > 75)
        prestige_change(1);
    rank_update();
    turn_number++;
    cursor_pop();
    map_show(0xff);
    treasury += talents;
    campaign_totals.tribute += provinces[n].tribute;
    if (turn_number > 4)
        event_happen(talents);
}

/* 0:0d13 - The people of a province rebel if their unrest is stronger than loyalty and favor
 * together. Rome loses the province, unless a legion there beats them. That brings back the
 * prestige but not the reputation, and the province is only an occupied one after it. */
void province_check_rebellion(WORD province)
{
    WORD part;
    int n;

    if ((char)(provinces[province].unrest - provinces[province].loyalty) > provinces[province].favor) {
        reputation = reputation * (5 - provinces[province].status) / 4;
        if (province > 5)
            prestige_change(-5);
        else if (province == 2)
            prestige_change(-30);
        else
            prestige_change(-15);
        provinces[province].status = 0;
        provinces[province].was_lost = 0xff;
        provinces[province].infantry = 20 * provinces[province].unrest + provinces[province].manpower;
        provinces[province].cavalry = 0;
        for (n = 0; n < 12; n++)
            if (legions[n].province == province) {
                rebellion_words[1] = area_names[province];
                roman_numeral(legions[n].number);
                rebellion_words[4] = legions[n].name;
                strcpy(file_buffer, rebellion_words[0]);
                for (part = 1; part < 6; part++)
                    strcat(file_buffer, rebellion_words[part]);
                message_show(file_buffer);
                cursor_hide();
                program_disk_wait();
                if (land_battle_run(province, n, 0xff)) {
                    provinces[province].status = 1;
                    provinces[province].was_lost = 0;
                    if (province > 5)
                        prestige_change(5);
                    else if (province == 2)
                        prestige_change(30);
                    else
                        prestige_change(15);
                    break;
                }
                legion_destroy(n);
                map_show(province);
            }
        if (provinces[province].was_lost == 0) {
            revolt_words[1] = area_names[province];
            strcpy(file_buffer, revolt_words[0]);
            for (part = 1; part < 3; part++)
                strcat(file_buffer, revolt_words[part]);
            message_show(file_buffer);
        } else {
            fleets_rebuild_foreign(province);
            rebels_words[1] = area_names[province];
            strcpy(file_buffer, rebels_words[0]);
            for (part = 1; part < 3; part++)
                strcat(file_buffer, rebels_words[part]);
            message_show(file_buffer);
        }
    }
}

/* 0:0ee6 */
void game_quit(int code)
{
    sound_on = 0;
    sound_stop();
    timer_restore();
    keyboard_restore();
    text_mode_show();
    disk_errors_restore();
    exit(code);
}
