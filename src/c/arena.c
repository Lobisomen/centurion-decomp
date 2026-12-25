/* Gladiator games: choosing the fighters, and what comes before the fight */
#include "game.h"

int arena_choose_fighters(void);
void arena_fight(BYTE opponent);
void message_show(char *text);
void arena_draw_fighters(void);
void arena_draw_hall(void);
void cursor_push(WORD change);
void sprite_draw(Sprite *sprite, int x, int y);
WORD random_below(WORD limit);
extern BYTE last_key;
int background_load(WORD number, Archive *archive);
extern WORD mouse_button;
WORD menu_choose(Menu *menu, WORD item);
extern WORD turn_number;
void arena_finish(BYTE player, BYTE opponent);
char * roman_numeral(WORD number);
extern WORD treasury;
void draw_filled(int x1, int y1, int x2, int y2);
void arena_release_candidates(BYTE *candidates);
void click_end(void);
void arena_draw_gladiator(WORD place, WORD gladiator, int faces_right);
void draw_to_hidden_screen(void);
void sound_load(BYTE number);
int picture_load(char *name, Archive *archive, Sprite *sprite);
BYTE key_poll(void);
void screen_show_area(int left, int top, int right, int bottom);
int archive_open(WORD number, Archive *archive);
void draw_horizontal(int x1, int y, int x2);
BYTE arena_choose_gladiator(BYTE candidates[ARENA_CANDIDATES]);
extern Point mouse_position;
void arena_place_fighters(BYTE right, BYTE left);
void text_draw_centered(char *text, int x, int y);
void sound_free(BYTE number);
void cursor_pop(void);
int rect_contains(int x, int y, Rect *rect);
extern char games_chance[2];
extern CampaignCounts campaign_counts;
void cursor_show(void);
extern WORD games_wanted[2];
extern WORD draw_color;
void sound_stop(void);
BYTE click_wait(void);
extern Surface backgrounds[5];
extern DrawTarget draw_target;
void sprites_free(Sprite *sprites);
WORD timer0_elapsed(void);
void draw_to_visible_screen(void);
void picture_free(Sprite *sprite);
void surface_draw(DrawTarget *to, Point *position, Surface *surface);
Sprite * sprites_load(char *name, Archive *archive, BYTE colors[16]);
void cursor_hide(void);
void timer0_start(void);
void sound_play(BYTE number);
void menu_draw(Menu *menu, int background);
extern int last_show_turn;
extern Gladiator gladiators[13];
void archive_close(Archive *archive);
void menu_draw_item(Menu *menu, WORD item, int selected);
extern WORD text_color;

Sprite *arena_sprites;
Sprite *fighter_sprites[2];
Sprite *gladiator_sprites;

static BYTE opponent_gladiator;
static BYTE player_gladiator;

Point arena_corner = { 0, 126 };
char *fighter_files_right[2] = { "rman", "rwimp" };
char *fighter_files_left[5] = { "lman", "lwimp", "lcat0", "lcat1", "lcat2" };
HallStripe hall_stripes[16] = {
    { 8, 0, 0 },
    { 8, 95, 0 },
    { 8, 100, 0 },
    { 8, 195, 0 },
    { 0, 1, 0 },
    { 0, 94, 0 },
    { 0, 101, 0 },
    { 0, 194, 0 },
    { 7, 96, 0 },
    { 7, 99, 0 },
    { 7, 196, 0 },
    { 7, 199, 0 },
    { 15, 97, 0 },
    { 15, 98, 0 },
    { 15, 197, 0 },
    { 15, 198, 0 }
};
HallPart hall_parts[14] = {
    { -11, 2, 1, 0 },
    { 94, 2, 1, 0 },
    { 201, 2, 1, 0 },
    { 307, 2, 1, 0 },
    { -11, 102, 1, 0 },
    { 94, 102, 1, 0 },
    { 201, 102, 1, 0 },
    { 307, 102, 1, 0 },
    { 16, 86, 2, 0 },
    { 122, 86, 2, 0 },
    { 228, 86, 2, 0 },
    { 16, 186, 2, 0 },
    { 122, 186, 2, 0 },
    { 228, 186, 2, 0 }
};
char *training_names[4] = { "Trainee", "Slave", "Veteran", "Master" };
char *hunger_names[4] = { "Fat", "Well-Fed", "Hungry", "Ravenous" };
char *training_price = " (20 Talents)";
MenuItem training_items[4] = {
    { 0, 49, 0, { 6, 23, 138, 33 } },
    { 0, 50, 0, { 6, 33, 138, 43 } },
    { 0, 51, 0, { 6, 43, 138, 53 } },
    { 0, 52, 0, { 6, 53, 138, 63 } }
};
Menu training_menu = { 91, 79, 241, 197, 0, training_items, "How Much Training?", 4, 255, 65535 };

/* 3:b110 - Hold a show with gladiators: the player chooses the two fighters, and controls the one
 * on the right. If the player gives up the choice, there can still be a show in the same turn. As
 * in the original, nobody checks whether all sprites could be loaded. */
void arena_run(void)
{
    int ready;
    Archive archive;
    Sprite title;

    ready = archive_open(6, &archive);
    if (ready) {
        ready &= background_load(4, &archive);
        if (ready & picture_load("coloseum.cbm", &archive, &title)) {
            draw_to_hidden_screen();
            draw_color = COLOR_BLACK;
            draw_filled(0, 0, 319, 199);
            sprite_draw(&title, 0, 0);
            draw_to_visible_screen();
            picture_free(&title);
            screen_show_area(0, 0, 319, 199);
        }
        gladiator_sprites = sprites_load("show", &archive, 0);
        arena_sprites = sprites_load("arena", &archive, 0);
    } else {
        message_show("Can't Load Gladiator Graphics");
        return;
    }
    cursor_push(0);
    text_color = COLOR_WHITE;
    sound_free(1);
    sound_load(4);
    sound_load(5);
    sound_load(6);
    sound_load(7);
    sound_play(4);
    timer0_start();
    while (timer0_elapsed() < 432 && key_poll() == 0 && mouse_button == 0)
        ;
    sound_play(7);
    if (arena_choose_fighters() == 0) {
        sound_free(4);
        sound_free(5);
        sound_free(6);
        sound_free(7);
        sprites_free(gladiator_sprites);
        sprites_free(arena_sprites);
        archive_close(&archive);
        cursor_pop();
        sound_stop();
        return;
    }
    sound_play(5);
    arena_draw_hall();
    text_draw_centered("VERSUS", 160, 125);
    arena_draw_gladiator(5, player_gladiator, -1);
    arena_draw_gladiator(3, opponent_gladiator, 0);
    sprites_free(gladiator_sprites);
    fighter_sprites[0] = sprites_load(fighter_files_right[gladiators[player_gladiator].weapon], &archive, 0);
    fighter_sprites[1] = sprites_load(fighter_files_left[gladiators[opponent_gladiator].weapon], &archive, 0);
    archive_close(&archive);
    sound_play(4);
    message_show("");
    draw_to_hidden_screen();
    draw_color = COLOR_BLACK;
    draw_filled(0, 0, 319, 199);
    sprite_draw(arena_sprites, 0, 0);
    surface_draw(&draw_target, &arena_corner, &backgrounds[4]);
    draw_to_visible_screen();
    screen_show_area(0, 0, 319, 199);
    arena_place_fighters(player_gladiator, opponent_gladiator);
    arena_draw_fighters();
    sound_play(5);
    campaign_counts.games_sponsored++;
    if (games_chance[0] > 10)
        games_chance[0] = 10;
    games_wanted[0] = 0;
    arena_fight(opponent_gladiator);
    draw_to_visible_screen();
    last_show_turn = turn_number;
    arena_finish(player_gladiator, opponent_gladiator);
    draw_to_visible_screen();
    sound_stop();
    sound_free(4);
    sound_free(5);
    sound_free(6);
    sound_free(7);
    message_show("");
    gladiators[opponent_gladiator].status = gladiators[player_gladiator].status = 0;
    sprites_free(arena_sprites);
    sprites_free(fighter_sprites[0]);
    sprites_free(fighter_sprites[1]);
    cursor_pop();
}

/* 3:b3bb - Let the player choose a gladiator and an opponent, and pay for both. Returns false if
 * the player does not have enough talents, or gives up. After giving up at the second choice, the
 * first gladiator is available again, but the talents for the training are lost. The original does
 * not fill the list of candidates before it is used, see candidates_offer. Here the places left
 * over belong to the first gladiator. */
int arena_choose_fighters(void)
{
    BYTE candidates[6];
    WORD talents, place, start, gladiator;

    if (treasury < 20) {
        message_show("You Cannot Afford\nTwo Gladiators.");
        return 0;
    }
    talents = treasury;
    arena_draw_hall();
    for (place = 0; place < 6; place++) {
        gladiator = start = random_below(10);
        do {
            if (gladiators[gladiator].status == 0) {
                candidates[place] = gladiator;
                gladiators[gladiator].status = 3;
                break;
            }
            gladiator = (gladiator + 1) % 10;
        } while (gladiator != start);
        arena_draw_gladiator(place, gladiator, -1);
    }
    message_show("Select a Gladiator\nfor You to Control");
    player_gladiator = arena_choose_gladiator(candidates);
    if (player_gladiator == 0xff) {
        arena_release_candidates(candidates);
        cursor_hide();
        return 0;
    }
    cursor_hide();
    arena_draw_hall();
    for (place = 0; place < 6; place++)
        arena_draw_gladiator(place, candidates[place], 0);
    cursor_show();
    if (treasury < 10) {
        message_show("You Cannot Afford a Second Gladiator.\nYour Talents for the First are Refunded.");
        treasury = talents;
        gladiators[player_gladiator].status = 0;
        arena_release_candidates(candidates);
        return 0;
    }
    message_show("Select a Gladiator\nTo Fight Against");
    opponent_gladiator = arena_choose_gladiator(candidates);
    if (opponent_gladiator == 0xff) {
        cursor_hide();
        gladiators[player_gladiator].status = 0;
        arena_release_candidates(candidates);
        return 0;
    }
    arena_release_candidates(candidates);
    cursor_hide();
    return -1;
}

/* 3:b4d3 - Make the gladiators who were offered but not chosen available again. */
void arena_release_candidates(BYTE *candidates)
{
    int number, gladiator;

    for (number = 0; number < 6; number++) {
        gladiator = candidates[number];
        if (gladiators[gladiator].status == 3)
            gladiators[gladiator].status = 0;
    }
}

/* 3:b50a - Let the player choose one of the candidates and pay for the training. Returns the number
 * of the gladiator, or NO_GLADIATOR if the player gives up. In that case the gladiator stays marked
 * as chosen, as in the original, and is never offered again. */
BYTE arena_choose_gladiator(BYTE candidates[6])
{
    char texts[4][25];
    Rect area;
    int chosen, clicked, done, place;
    WORD level;
    int number;
    BYTE gladiator;

    level = clicked = done = chosen = 0;
    cursor_show();
    while (chosen == 0) {
        while (clicked == 0)
            if (click_wait()) {
                if (last_key == 27) {
                    cursor_hide();
                    return 0xff;
                }
                clicked = -1;
            }
        for (place = 0; place < 6; place++) {
            area.left = place % 3 * 106 + 7;
            area.top = place / 3 * 100 + 2;
            area.right = area.left + 91;
            area.bottom = area.top + 91;
            if (rect_contains(mouse_position.x, mouse_position.y, &area)) {
                gladiator = candidates[place];
                gladiators[gladiator].status = 1;
                candidates[place] = random_below(3) + 10;
                chosen = -1;
                break;
            }
        }
        click_end();
    }
    cursor_hide();
    for (number = 0; number < 4; number++) {
        if (gladiators[gladiator].style == STYLE_ANIMAL)
            strcpy(texts[number], hunger_names[number]);
        else
            strcpy(texts[number], training_names[number]);
        training_price[2] = number + '1';
        strcat(texts[number], training_price);
        training_items[number].text = texts[number];
    }
    menu_draw(&training_menu, 1);
    cursor_show();
    while (done == 0) {
        level = menu_choose(&training_menu, level);
        switch (level) {
        default:
            if ((level + 1) * 10 <= treasury) {
                gladiators[gladiator].quality = level;
                treasury -= (level + 1) * 10;
                done = -1;
            } else {
                menu_draw_item(&training_menu, level, 0);
                message_show("You Cannot Afford Such\na Well-Trained Gladiator");
            }
            break;
        case 0xff:
            done = -1;
            gladiator = 0xff;
            break;
        }
    }
    return gladiator;
}

/* 3:b6ac - Draw the empty hall in two rows of three places. */
void arena_draw_hall(void)
{
    WORD number;

    draw_to_hidden_screen();
    draw_color = COLOR_BLUE;
    draw_filled(0, 0, 319, 199);
    for (number = 0; number < 16; number++) {
        draw_color = hall_stripes[number].color;
        draw_horizontal(0, hall_stripes[number].y, 319);
    }
    for (number = 0; number < 14; number++)
        sprite_draw(arena_sprites + hall_parts[number].sprite, hall_parts[number].x, hall_parts[number].y);
    draw_to_visible_screen();
    screen_show_area(0, 0, 319, 199);
}

/* 3:b71c - Draw a gladiator with his name and the bouts he has won in one of the six places of the
 * hall. Animals always look to the right. */
void arena_draw_gladiator(WORD place, WORD gladiator, int faces_right)
{
    int x, y, left;
    WORD picture;
    char name[40];

    y = place / 3 * 100 + 87;
    x = place % 3 * 106 + 56;
    strcpy(name, gladiators[gladiator].name);
    if (gladiators[gladiator].style != 4 && gladiators[gladiator].number != 1)
        strcat(name, roman_numeral(gladiators[gladiator].number));
    text_draw_centered(name, x, y - 80);
    if (gladiators[gladiator].bouts_won) {
        text_draw_centered("Bouts Won", x, y - 70);
        text_draw_centered(roman_numeral(gladiators[gladiator].bouts_won), x, y - 60);
    }
    if (faces_right) {
        picture = gladiators[gladiator].weapon;
        left = x - 10;
    } else {
        picture = gladiators[gladiator].weapon + 2;
        left = x + 10;
        if (gladiators[gladiator].style == 4)
            left += 15;
    }
    sprite_draw(gladiator_sprites + picture, left, y);
}
