/* The ceremony before and after a race, and the bets */
#include "game.h"

extern Province provinces[27];
extern Surface backgrounds[5];
extern Font normal_font;
extern WORD graphics_display;
extern WORD turn_number;
extern char empty_text[1];
extern Sprite *chariot_sprites;
extern CampaignTotals campaign_totals;
void timer0_start(void);
extern DrawTarget draw_target;
void mouse_move_to(WORD x, int y);
extern char *area_names[37];
extern TrackPosition track_positions[4];
extern BYTE player_steering;
extern WORD race_clock;
extern Point mouse_position;
extern WORD draw_color;
extern WORD menu_color;
extern char laps_driven;
extern Font font;
extern Point *track_map;
extern BYTE difficulty[4];
extern WORD text_color;
void race_cheat(void);
extern int mouse_present;
void draw_filled(int x1, int y1, int x2, int y2);
extern Chariot chariots[4];
extern WORD treasury;
void draw_to_visible_screen(void);
extern Font small_font;
void menu_draw(Menu *menu, int background);
extern BYTE reputation;
void race_sprites_free(void);
extern Point chariot_positions[4];
void screen_save_area(int left, int top, int right, int bottom);
extern WORD finish_times[4];
void sound_stop(void);
extern char file_buffer[1024];
void draw_frame(int left, int top, int right, int bottom, WORD color);
extern char rival_level;
void draw_box(int left, int top, int right, int bottom, WORD color);
extern CampaignCounts campaign_counts;
WORD random_below(WORD limit);
extern WORD mouse_button;
void click_end(void);
void race_draw_stamina(void);
int background_load(WORD number, Archive *archive);
void ceremony_draw_flame(void);
void track_map_make(void);
void keys_clear(void);
void text_draw_centered(char *text, int x, int y);
extern BYTE arrows_held;
extern WORD stamina_changed_at[4];
void driver_create(WORD);
void race_draw_driver(WORD chariot);
int question_ask(char *);
void race_draw_speed(void);
int race_sprites_load(void);
int archive_open(WORD number, Archive *archive);
void surface_draw(DrawTarget *to, Point *position, Surface *surface);
void race_draw_laps(void);
void archive_close(Archive *archive);
void * heap_reserve_cleared(WORD count, WORD size);
int picture_load(char *name, Archive *archive, Sprite *sprite);
void prestige_change(int amount);
void sound_load(BYTE);
void race_cancel(Sprite *circus);
Sprite * sprites_load(char *name, Archive *archive, BYTE colors[16]);
void race_bet_choose(void);
void sprites_free(Sprite *);
void message_show(char *);
void picture_free(Sprite *sprite);
void menu_draw_item(Menu *menu, WORD item, int selected);
BYTE key_poll(void);
void sound_free(BYTE number);
void sprite_draw(Sprite *sprite, int x, int y);
void player_status_draw(void);
int subtract_floored(int value, int amount, int minimum);
BYTE screen_flip_end(void);
WORD timer0_elapsed(void);
void player_talents_draw(WORD);
void ceremony_draw_chariot(int picture, int x, int step);
void draw_to_hidden_screen(void);
void text_draw(char *text, int x, int y);
WORD menu_choose(Menu *menu, WORD item);
void chariot_set_type(BYTE, WORD);
void mouse_poll(void);
int add_capped(int value, int amount, int maximum);
BYTE screen_flip(void);
void sound_play(BYTE number);
void province_status_draw(WORD province);
void race_draw_wheels(void);

Sprite *ceremony_sprites;
Sprite ceremony_picture;
int ceremony_loaded;
int race_bet;
BYTE driver_temper[4];

static WORD physician_hired;
static int gods_invoked;
static BYTE opponents_bribed;
static WORD money_now;

Point ceremony_ground = { 0, 130 };
char ceremony_wave_times[5] = { 0, 1, 32, 33, 34 };
int ceremony_flame_step = 0;

/* 4:bdd4 - Load the pictures of the ceremonies. If something is missing, the game goes on without
 * the ceremonies. */
void ceremony_load(void)
{
    Archive archive;

    if (ceremony_loaded = archive_open(0, &archive)) {
        if (ceremony_loaded = background_load(3, &archive))
            if (ceremony_loaded = picture_load("gallery1.cbm", &archive, &ceremony_picture)) {
                ceremony_sprites = sprites_load("race2", &archive, 0);
                if (ceremony_sprites == 0) {
                    picture_free(&ceremony_picture);
                    ceremony_loaded = 0;
                }
            }
        archive_close(&archive);
    }
}

/* 4:be40 - Before the race: the player's chariot comes, stops, and waits for a click or a key. It
 * looks like a light one here, whatever the player drives. */
void ceremony_play_arrival(void)
{
    int step, x, done;

    done = step = 0;
    x = 331;
    if (ceremony_loaded) {
        sound_play(SOUND_CEREMONY);
        keys_clear();
        draw_color = COLOR_BLACK;
        draw_filled(0, 0, 319, 199);
        sprite_draw(&ceremony_picture, 0, 0);
        surface_draw(&draw_target, &ceremony_ground, &backgrounds[3]);
        screen_save_area(0, 0, 319, 199);
        screen_flip();
        click_end();
        while (!done) {
            timer0_start();
            mouse_poll();
            surface_draw(&draw_target, &ceremony_ground, &backgrounds[3]);
            ceremony_draw_flame();
            ceremony_draw_chariot(0, x -= 6, step);
            if (x <= 56)
                break;
            step++;
            if (step >= 4)
                step = 0;
            while (timer0_elapsed() < 7)
                ;
            screen_flip();
            if (key_poll() || mouse_button)
                done = -1;
        }
        x = 62;
        step = 0;
        while (!done) {
            timer0_start();
            mouse_poll();
            surface_draw(&draw_target, &ceremony_ground, &backgrounds[3]);
            ceremony_draw_flame();
            ceremony_draw_chariot(0, x - 8, step + 4);
            while (timer0_elapsed() < 7)
                ;
            screen_flip();
            if (random_below(25) == 0) {
                step = (step + 1) & 1;  /* original: sub al, 0xff */
                if (x <= 62)
                    x++;
                else
                    x--;
            }
            if (key_poll() || mouse_button)
                done = -1;
        }
        screen_flip_end();
    }
    sound_stop();
    sound_free(SOUND_CEREMONY);
    keys_clear();
    if (mouse_button)
        click_end();
}

/* 4:bf9a - All chariots drive by, and the winner stops and waves. This is shown when the player has
 * won a race, and as the triumph at the end of the game. A click or a key ends it. The music of the
 * triumph goes on. Without the pictures nothing is drawn here, but in the end the hidden screen is
 * shown all the same. */
void ceremony_play_victory(BYTE triumph)
{
    char wave, shown, last;
    int n, count, done;
    char pictures[10];
    int x[10], driving[10], step[10];

    done = 0;
    last = 3;
    count = 4;
    if (ceremony_loaded) {
        draw_color = COLOR_BLACK;
        draw_filled(0, 0, 319, 199);
        if (triumph == 1) {
            count = 10;
            last = 9;
            sound_play(SOUND_TITLE);
            for (n = 0; n < 10; n++)
                pictures[n] = random_below(3);
        } else {
            sound_play(SOUND_CEREMONY);
            for (n = 0; n < 4U; n++)
                pictures[n] = chariots[n].type;
        }
        for (n = 0; n < count; n++) {
            x[n] = n * 90 + 331;
            driving[n] = -1;
            step[n] = 0;
        }
        x[last] += 45;
        pictures[last] = 0;
        keys_clear();
        sprite_draw(&ceremony_picture, 0, 0);
        surface_draw(&draw_target, &ceremony_ground, &backgrounds[3]);
        screen_save_area(0, 0, 319, 199);
        screen_flip();
        click_end();
        while (!done) {
            timer0_start();
            mouse_poll();
            surface_draw(&draw_target, &ceremony_ground, &backgrounds[3]);
            ceremony_draw_flame();
            for (n = 0; n < count; n++)
                if (driving[n]) {
                    ceremony_draw_chariot(pictures[n], x[n] -= 6, step[n]);
                    if (triumph == 1 && last == n)
                        sprite_draw(ceremony_sprites + 20, x[n] + 50, 142);
                    if (x[n] <= -90)
                        driving[n] = 0;
                    step[n]++;
                    if (step[n] >= 4)
                        step[n] = 0;
                }
            while (timer0_elapsed() < 7)
                ;
            screen_flip();
            if (key_poll() || mouse_button)
                done = -1;
            if (x[last] <= 56)
                break;
        }
        wave = shown = 0;
        step[last] = 0;
        while (!done) {
            timer0_start();
            mouse_poll();
            surface_draw(&draw_target, &ceremony_ground, &backgrounds[3]);
            ceremony_draw_flame();
            if (wave < 4) {
                ceremony_draw_chariot(wave + 11, x[last], step[last] + 4);
                if (triumph == 1)
                    sprite_draw(ceremony_sprites + wave + 21, x[last] + 50, 142);
            } else {
                ceremony_draw_chariot(0, x[last], step[last] + 4);
                if (triumph == 1)
                    sprite_draw(ceremony_sprites + 20, x[last] + 50, 142);
            }
            while (timer0_elapsed() < 7)
                ;
            screen_flip();
            if (ceremony_wave_times[wave] < ++shown)
                wave++;
            if (wave <= 4 && random_below(15) == 0) {
                step[last] = (step[last] + 1) & 1;  /* original: sub al, 0xff */
                if (x[last] <= 56)
                    x[last]++;
                else
                    x[last]--;
            }
            if (key_poll() || mouse_button || shown > 75)
                done = -1;
        }
    }
    if (triumph != 1) {
        sound_stop();
        sound_free(SOUND_CEREMONY);
    }
    keys_clear();
    if (mouse_button)
        click_end();
    screen_flip_end();
}

/* 4:c26d - A chariot seen from the side, at a slow pace. The pictures are the three types of
 * chariot and, from 11 on, the winner who waves. The horses run in steps 0 to 3 and stand in 4 and
 * 5. */
void ceremony_draw_chariot(int picture, int x, int step)
{
    sprite_draw(ceremony_sprites + picture + 5, x + 50, 142);
    sprite_draw(ceremony_sprites + step + 8, x, 130);
    sprite_draw(ceremony_sprites + (BYTE)(step & 1) + 14, x + 67, 158);
}

/* 4:c2c9 - The moving part of the background (a flame, likely). */
void ceremony_draw_flame(void)
{
    sprite_draw(ceremony_sprites + ceremony_flame_step, 292, 35);
    if (++ceremony_flame_step >= 5)
        ceremony_flame_step = 0;
}

/* 4:c2f2 */
void ceremony_free(void)
{
    if (ceremony_loaded) {
        picture_free(&ceremony_picture);
        sprites_free(ceremony_sprites);
        ceremony_loaded = 0;
    }
}

WORD driver_box_colors[4] = { 4, 10, 1, 15 };
BYTE chariot_full_stamina[3] = { 40, 30, 20 };
BYTE ram_chance[3] = { 20, 33, 50 };
BYTE race_odds[3] = { 1, 2, 3 };
BYTE chariot_prices[3] = { 5, 10, 20 };
BYTE driver_box_sprite[3] = { 28, 24, 20 };
BYTE chariot_full_wheels[3] = { 10, 15, 20 };
char *chariot_type_names[3] = { "Light Chariot", "Medium Chariot", "Heavy Chariot" };
char *driver_temper_names[3] = { "Aggressive", "Steady", "Cautious" };
char *race_too_dear_text = "You don't have enough Talents";
char *race_place_texts[4] = { "You Win The Race!", "A Creditable Second", "A Poor Showing", "Utter, Ignominious Failure" };
char *race_leave_text = "Are You Sure\nYou Don't Want To Race?";
char *race_not_finished_text = "You Failed To Finish";
char *driver_color_names[3] = { "Red", "Green", "Blue" };
char *driver_bribed_text = " driver has been paid\n10 talents to let you win.";
char *physician_text = "A physician from the far East supplies\nexotic herbs 'guaranteed' to make your\nhorses win.  You doubt that this will\nwork but pay the 30 talents he asks.";
char *gods_text = "You send an emissary to the Temple of\nthe Vestal Virgins where a squinty-eyed\nattendant promises the gods' favor in\nreturn for a small donation of 50 talents.";
char *only_once_text = "You can only do that once";
MenuItem chariot_menu_items[4] = {
    { "Light Chariot: 5", 76, 0, { 6, 23, 138, 33 } },
    { "Medium Chariot: 10", 77, 0, { 6, 33, 138, 43 } },
    { "Heavy Chariot: 20", 72, 0, { 6, 43, 138, 53 } },
    { "Exit", 69, 0, { 6, 53, 138, 63 } }
};
MenuItem race_menu_items[4] = {
    { "Race Now", 82, 0, { 6, 23, 138, 33 } },
    { "Skulduggery", 83, 0, { 6, 33, 138, 43 } },
    { "Bet", 66, 0, { 6, 43, 138, 53 } },
    { "Exit", 69, 0, { 6, 53, 138, 63 } }
};
MenuItem bet_menu_items[4] = {
    { "Bet 10 More", 43, 0, { 6, 23, 138, 33 } },
    { "Bet 10 Less", 45, 0, { 6, 33, 138, 43 } },
    { "Bet The Limit", 76, 0, { 6, 43, 138, 53 } },
    { "Done", 68, 0, { 6, 53, 138, 63 } }
};
MenuItem cheat_menu_items[4] = {
    { "Bribe Opponent: 10", 66, 0, { 6, 23, 138, 33 } },
    { "Hire Physician: 30", 72, 0, { 6, 33, 138, 43 } },
    { "Invoke Gods: 50", 73, 0, { 6, 43, 138, 53 } },
    { "Done", 68, 0, { 6, 53, 138, 63 } }
};
Menu chariot_menu = { 6, 117, 156, 197, 0, chariot_menu_items, "Race what type of Chariot?", 4, 255, 65535 };
Menu race_menu = { 6, 79, 156, 197, 0, race_menu_items, "How Shall We Prepare?", 4, 255, 65535 };
Menu bet_menu = { 6, 79, 156, 197, 0, bet_menu_items, "What Will You Bet?", 4, 255, 65535 };
Menu cheat_menu = { 6, 79, 156, 197, 0, cheat_menu_items, "What Skulduggery?", 4, 255, 65535 };
int drivers_turn = -1;

/* 4:c30e - Everything before the race: loading, meeting the other drivers, buying a chariot,
 * betting, the ceremony, and drawing the screen. False if something is missing or if the player
 * leaves. */
int race_prepare(void)
{
    Sprite circus;
    Archive archive;
    WORD sand, places, number, item;
    int ready, loaded;

    ready = 0;
    race_clock = 0;
    if (race_sprites_load() == 0)
        return 0;
    ceremony_load();
    loaded = archive_open(0, &archive);
    if (loaded) {
        loaded = picture_load("circus.cbm", &archive, &circus);
        if (loaded)
            sprite_draw(&circus, 0, 0);
        archive_close(&archive);
    }
    if (loaded == 0) {
        race_sprites_free();
        ceremony_free();
        return 0;
    }
    sound_load(3);
    sound_load(2);
    draw_color = sand = graphics_display == 2 ? 17 : 7;
    draw_filled(0, 61, 319, 199);
    for (number = 0; number < 4; number++) {
        if (turn_number != drivers_turn)
            driver_create(number);
        chariots[number].racing = -1;
        stamina_changed_at[number] = race_clock;
    }
    drivers_turn = turn_number;
    for (number = 0; number < 3; number++)
        race_draw_driver(number);
    chariots[3].home = 0;
    menu_draw(&chariot_menu, 2);
    while (ready == 0) {
        menu_draw_item(&chariot_menu, item = menu_choose(&chariot_menu, 0), 0);
        if (item <= 2) {
            if (chariot_prices[item] <= treasury) {
                chariots[3].type = item;
                treasury -= chariot_prices[item];
                ready = -1;
                draw_color = sand;
                draw_filled(6, 89, 157, 199);
                race_draw_driver(3);
                message_show(empty_text);
            } else
                message_show(race_too_dear_text);
        } else if (question_ask(race_leave_text)) {
            race_cancel(&circus);
            return 0;
        }
    }
    sprite_draw(&circus, 0, 0);
    draw_color = sand;
    draw_filled(0, 61, 319, 199);
    places = random_below(4);
    for (number = 0; number < 4; number++) {
        chariot_set_type(chariots[number].type, number);
        chariots[number].max_speed = 100;
        if (number != 3)
            chariots[number].max_speed = 110;
        chariots[number].stamina = chariot_full_stamina[chariots[number].type];
        chariots[number].pace = chariots[number].speed = chariots[number].max_speed / 3;
        chariots[number].swing = 0;
        chariots[number].wheels = chariot_full_wheels[chariots[number].type];
        chariots[number].laps = laps_driven;
        chariots[number].action = chariots[number].shown_action = 0;
        chariots[number].distance = 16500;
        chariots[number].wreck_age = 0;
        finish_times[number] = 0xffff;
        chariot_positions[number].x = ((places + number) % 4) * 70;
        chariot_positions[number].y = 100;
    }
    money_now = treasury;
    opponents_bribed = 0;
    physician_hired = gods_invoked = race_bet = ready = 0;
    while (ready == 0) {
        money_now = treasury - race_bet;
        player_status_draw();
        province_status_draw(0);
        player_talents_draw(money_now);
        menu_draw(&race_menu, 1);
        switch (menu_choose(&race_menu, 0)) {
        case 0:
            if (race_bet == 0 && money_now)
                ready = question_ask("You Have Not Bet\nRace Anyway?") ? -1 : 0;
            else
                ready = -1;
            break;
        case 1:
            race_cheat();
            break;
        case 2:
            race_bet_choose();
            break;
        case 3:
        case 0xff:
            if (question_ask(race_leave_text)) {
                race_cancel(&circus);
                return 0;
            }
            break;
        }
    }
    treasury -= race_bet;
    ceremony_play_arrival();
    sprite_draw(&circus, 0, 0);
    draw_color = sand;
    draw_filled(0, 61, 319, 199);
    if (graphics_display != 2)
        draw_box(1, 171, 318, 198, menu_color);
    else
        draw_box(1, 171, 318, 198, 0);
    draw_frame(11, 180, 127, 189, menu_color);
    draw_frame(196, 176, 312, 184, menu_color);
    draw_frame(196, 185, 312, 193, menu_color);
    font = small_font;
    text_color = COLOR_WHITE;
    text_draw("S", 7, 181);
    text_draw("H", 191, 177);
    text_draw("C", 191, 186);
    font = normal_font;
    race_draw_speed();
    race_draw_wheels();
    race_draw_stamina();
    race_draw_laps();
    screen_save_area(0, 0, 319, 199);
    mouse_move_to(160, 100);
    picture_free(&circus);
    track_map_make();
    draw_to_hidden_screen();
    draw_color = sand;
    draw_filled(0, 61, 319, 170);
    draw_to_visible_screen();
    campaign_counts.races++;
    campaign_counts.games_sponsored++;
    return -1;
}

/* 4:c73f - The player leaves before the race: free everything that has been loaded for it, also the
 * picture of the circus. */
void race_cancel(Sprite *picture)
{
    race_sprites_free();
    ceremony_free();
    picture_free(picture);
    sound_free(2);
    sound_free(3);
}

/* 4:c760 - The player can spend money for a better chance in the race. The bet is set aside
 * meanwhile. */
void race_cheat(void)
{
    WORD talents, spent, item;
    int done;

    talents = treasury;
    done = spent = 0;
    treasury = money_now;
    menu_draw(&cheat_menu, 1);
    while (done == 0) {
        player_status_draw();
        province_status_draw(0);
        item = menu_choose(&cheat_menu, 0);
        switch (item) {
        case 0:
            if (treasury >= 10) {
                if (opponents_bribed >= 3)
                    message_show("All Opponents Bribed");
                else {
                    treasury -= 10;
                    spent += 10;
                    strcpy(file_buffer, driver_color_names[opponents_bribed]);
                    strcat(file_buffer, driver_bribed_text);
                    chariots[opponents_bribed].max_speed -= random_below(10);
                    opponents_bribed++;
                    message_show(file_buffer);
                }
            } else
                message_show(race_too_dear_text);
            break;
        case 1:
            if (treasury >= 30) {
                if (physician_hired)
                    message_show(only_once_text);
                else {
                    physician_hired = -1;
                    treasury -= 30;
                    spent += 30;
                    message_show(physician_text);
                    chariots[3].max_speed += random_below(10);
                }
            } else
                message_show(race_too_dear_text);
            break;
        case 2:
            if (treasury >= 50) {
                if (gods_invoked)
                    message_show(only_once_text);
                else {
                    gods_invoked = -1;
                    treasury -= 50;
                    spent += 50;
                    message_show(gods_text);
                    chariots[3].stamina += random_below(10) + 10;
                }
            } else
                message_show(race_too_dear_text);
            break;
        case 3:
        case 0xff:
            done = -1;
            break;
        }
        menu_draw_item(&cheat_menu, item, 0);
    }
    money_now = treasury;
    treasury = talents - spent;
}

char rival_level_changes[4] = { 8, 4, 0, -2 };
Point track_corners[72] = {
    { 120, 25 },
    { 109, 25 },
    { 108, 26 },
    { 107, 26 },
    { 106, 27 },
    { 105, 28 },
    { 105, 29 },
    { 104, 30 },
    { 104, 34 },
    { 105, 35 },
    { 105, 36 },
    { 106, 37 },
    { 107, 38 },
    { 108, 38 },
    { 109, 39 },
    { 270, 39 },
    { 271, 38 },
    { 272, 38 },
    { 273, 37 },
    { 274, 36 },
    { 274, 35 },
    { 275, 34 },
    { 275, 30 },
    { 274, 29 },
    { 274, 28 },
    { 273, 27 },
    { 272, 26 },
    { 271, 26 },
    { 270, 25 },
    { 266, 25 },
    { -1, -1 },
    { 263, 25 },
    { 260, 25 },
    { -1, -1 },
    { 257, 25 },
    { 240, 25 },
    { -1, -1 },
    { 237, 25 },
    { -1, -1 },
    { 234, 25 },
    { -1, -1 },
    { 231, 25 },
    { 225, 25 },
    { -1, -1 },
    { 222, 25 },
    { 208, 25 },
    { -1, -1 },
    { 205, 25 },
    { 204, 25 },
    { -1, -1 },
    { 201, 25 },
    { 195, 25 },
    { -1, -1 },
    { 192, 25 },
    { 186, 25 },
    { -1, -1 },
    { 183, 25 },
    { 182, 25 },
    { -1, -1 },
    { 179, 25 },
    { 162, 25 },
    { -1, -1 },
    { 159, 25 },
    { 150, 25 },
    { -1, -1 },
    { 147, 25 },
    { -1, -1 },
    { 144, 25 },
    { -1, -1 },
    { 141, 25 },
    { 123, 25 },
    { -1, -1 }
};
Point driver_box_places[4] = { { 6, 6 }, { 213, 6 }, { 213, 117 }, { 6, 117 } };
Point steering_mouse = { 160, 100 };

/* 4:c8be - The player bets up to 100 talents on winning the race, if the treasury has that many.
 * The menu has the key + for betting more. But without a mouse this key chooses the selected item
 * in every menu, so it can also do something else here. */
void race_bet_choose(void)
{
    char text[80];
    WORD item, limit;
    int done;

    done = item = 0;
    menu_draw(&bet_menu, 1);
    while (done == 0) {
        money_now = treasury - race_bet;
        player_talents_draw(money_now);
        strcpy(text, "Your Bet: ");
        strcat(text, itoa(race_bet, file_buffer, 10));
        strcat(text, " Talents\nOdds: ");
        strcat(text, itoa(race_odds[chariots[3].type], file_buffer, 10));
        strcat(text, " to 1");
        draw_filled(10, 150, 145, 180);
        text_draw_centered(text, 78, 150);
        limit = treasury;
        if (limit > 100)
            limit = 100;
        item = menu_choose(&bet_menu, item);
        switch (item) {
        case 0:
            race_bet = add_capped(race_bet, 10, limit);
            break;
        case 1:
            race_bet = subtract_floored(race_bet, 10, 0);
            break;
        case 2:
            race_bet = limit;
            break;
        case 3:
        case 0xff:
            done = -1;
            break;
        }
        menu_draw_item(&bet_menu, item, 0);
    }
}

/* 4:c9e6 - Tell the player the result of the race, with everything that follows from it. If another
 * driver has won, the province that this driver comes from is more content. */
void race_result_show(void)
{
    WORD order[4];
    WORD number, other, first, place, result;
    int swap;

    for (number = 0; number < 4; number++)
        order[number] = number;
    for (number = 1; number < 4; number++)
        for (other = 3; other >= number; other--) {
            swap = 0;
            first = order[number - 1];
            place = order[other];
            if (finish_times[first] > finish_times[place])
                swap = -1;
            else if (finish_times[place] == finish_times[first]) {
                if (chariots[place].distance > chariots[first].distance)
                    swap = -1;
                else if (chariots[first].distance == chariots[place].distance && random_below(1) == 0)
                    swap = -1;
            }
            if (swap) {
                order[number - 1] ^= order[other];
                order[other] ^= order[number - 1];
                order[number - 1] ^= order[other];
            }
        }
    for (number = 0; number < 4; number++)
        if (order[number] == 3)
            result = number;
    if (finish_times[3] != 0xffff) {
        message_show(race_place_texts[result]);
        switch (result) {
        case 0:
            prestige_change(10);
            reputation = add_capped(reputation, 1, 100);
            treasury += (race_odds[chariots[3].type] + 1) * race_bet;
            campaign_totals.bets_won += (race_odds[chariots[3].type] + 1) * race_bet;
            if (race_odds[chariots[3].type] > 1)
                race_odds[chariots[3].type]--;
            campaign_counts.races_won++;
            ceremony_play_victory(0);
            break;
        case 1:
            prestige_change(5);
            break;
        case 2:
            prestige_change(1);
        case 3:
            if (race_odds[chariots[3].type] < 5)
                race_odds[chariots[3].type]++;
            break;
        }
        rival_level += rival_level_changes[result];
        switch (difficulty[1]) {
        case 0:
            rival_level -= 3;
            break;
        case 1:
            rival_level += 3;
            break;
        case 2:
            rival_level += 6;
            break;
        }
        rival_level = rival_level > 95 ? 95 : rival_level;
        rival_level = rival_level < 75 ? 75 : rival_level;
    } else {
        message_show(race_not_finished_text);
        if (race_odds[chariots[3].type] < 5)
            race_odds[chariots[3].type]++;
    }
    if (order[0] != 3)
        provinces[chariots[order[0]].home].unrest = max(provinces[chariots[order[0]].home].unrest - 10, 1);
}

/* 4:cc16 - Make the small map: the place for the dot of a chariot at every position of the track.
 * All chariots are at the start then. Without memory for the map, the original writes it over the
 * first variables of the game. Here there is no map then, and the race goes on without the dots. */
void track_map_make(void)
{
    int x, y, at;
    WORD count;
    int number;

    track_map = heap_reserve_cleared(368, 4);
    count = 0;
    x = track_corners[0].x + 1;
    y = track_corners[0].y;
    for (number = 0; number < 72; number++)
        if (track_corners[number].x == -1) {
            track_map[count].x = -1;
            track_map[count].y = -1;
            count++;
            track_map[count].x = -1;
            track_map[count].y = -1;
            count++;
            x = track_corners[number + 1].x;
            y = track_corners[number + 1].y;
        } else {
            if (abs(x - track_corners[number].x) > 1) {
                if (track_corners[number].x < x)
                    for (at = x; at >= track_corners[number].x; at--) {
                        track_map[count].x = at;
                        track_map[count].y = track_corners[number].y;
                        count++;
                    }
                else
                    for (at = x; track_corners[number].x >= at; at++) {
                        track_map[count].x = at;
                        track_map[count].y = track_corners[number].y;
                        count++;
                    }
            } else if (abs(y - track_corners[number].y) > 1) {
                if (track_corners[number].y < y)
                    for (at = y; track_corners[number].y <= at; at--) {
                        track_map[count].x = track_corners[number].x;
                        track_map[count].y = at;
                        count++;
                    }
                else
                    for (at = y; track_corners[number].y >= at; at++) {
                        track_map[count].x = track_corners[number].x;
                        track_map[count].y = at;
                        count++;
                    }
            } else {
                track_map[count].x = track_corners[number].x;
                track_map[count].y = track_corners[number].y;
                count++;
            }
            x = track_corners[number].x;
            y = track_corners[number].y;
        }
    for (number = 0; number < 4; number++)
        for (at = 0; at < 2; at++)
            ((int *)&track_positions[number])[at] = 220;
}

/* 4:cdfe - A box with a picture of the chariot, where the driver comes from, and, for computer
 * drivers, what they are like. */
void race_draw_driver(WORD chariot)
{
    int middle, line;

    draw_box(driver_box_places[chariot].x, driver_box_places[chariot].y,
             driver_box_places[chariot].x + 100, driver_box_places[chariot].y + 80, menu_color);
    middle = driver_box_places[chariot].x + 50;
    line = font.line_spacing + font.height + 6;
    text_color = driver_box_colors[chariot];
    text_draw_centered(area_names[chariots[chariot].home], middle, driver_box_places[chariot].y + 6);
    if (chariot != 3)
        text_draw_centered(driver_temper_names[driver_temper[chariot]], middle, driver_box_places[chariot].y + line);
    text_draw_centered(chariot_type_names[chariots[chariot].type], middle, driver_box_places[chariot].y - line + 80);
    sprite_draw(chariot_sprites + driver_box_sprite[chariots[chariot].type], driver_box_places[chariot].x + 33,
                driver_box_places[chariot].y + 36);
}

/* 4:cefc - Once for each picture of the race: choose the next action of the player's chariot, with
 * the mouse, the arrow keys or both. Without a mouse, the chariot goes on in the last direction as
 * long as other keys are pressed. */
void player_chariot_steer(void)
{
    int strike, x, y, width, height;
    BYTE key;

    strike = 0;
    key = key_poll();
    keys_clear();
    if (chariots[3].racing && chariots[3].shown_action != 11 && chariots[3].action != 11) {
        if (mouse_present) {
            player_steering = 0;
            mouse_poll();
            x = steering_mouse.x - mouse_position.x;
            y = steering_mouse.y - mouse_position.y;
            if (mouse_position.x < 20 || mouse_position.x > 300 || mouse_position.y < 20 || mouse_position.y > 180) {
                mouse_move_to(160, 100);
                steering_mouse.x = 160;
                steering_mouse.y = 100;
            }
            width = abs(x);
            height = abs(y);
            if (height < width) {
                if (width > 2)
                    if (x < 0)
                        player_steering |= 1;
                    else if (x > 0)
                        player_steering |= 2;
            } else if (height > 2)
                if (y < 0)
                    player_steering |= 8;
                else if (y > 0)
                    player_steering |= 4;
            if (mouse_button)
                if ((mouse_button & 2) && (mouse_button & 1))
                    strike = 1;
                else if (mouse_button & 2)
                    strike = 3;
                else if (mouse_button & 1)
                    strike = 2;
            steering_mouse.x = mouse_position.x;
            steering_mouse.y = mouse_position.y;
        }
        if (mouse_present == 0 && key == 0)
            player_steering = 0;
        if (arrows_held)
            if (arrows_held & 8) {
                player_steering |= 4;
                if (chariots[3].shown_action == 0)
                    if (arrows_held & 1)
                        strike = 3;
                    else
                        strike = arrows_held & 2 ? 2 : 1;
            } else {
                if (arrows_held & 4)
                    player_steering |= 8;
                if (arrows_held & 2)
                    player_steering |= 2;
                else if (arrows_held & 1)
                    player_steering |= 1;
            }
        keys_clear();
        if (player_steering & 2)
            chariots[3].action = 9;
        else if (player_steering & 1)
            chariots[3].action = 10;
        else if (player_steering & 8)
            chariots[3].action = 8;
        if (strike)
            chariots[3].action = strike;
    }
}
