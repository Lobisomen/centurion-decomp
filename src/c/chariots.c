/* Chariot race: what is shown, the damage, and the computer drivers */
#include "game.h"

extern BYTE difficulty[4];
extern SpriteNode *chariot_nodes[4];
extern Rect track_area;
extern Rect whole_screen;
extern DrawTarget visible_screen;
extern WORD draw_color;
extern WORD graphics_display;
extern DrawTarget draw_target;
extern DrawTarget hidden_screen;
extern Chariot chariots[4];
extern Sprite *lap_sprites;
extern TrackPosition track_positions[4];
extern WORD player_speed_changed;
extern WORD player_stamina_changed;
extern WORD laps_changed;
extern Point chariot_positions[4];
extern BYTE chariot_contacts[6][2];
extern char laps_driven;
extern Sprite *medic_sprites;
extern BYTE driver_temper[4];
extern WORD player_wheels_changed;
void sprite_draw(Sprite *sprite, int x, int y);
void draw_filled(int x1, int y1, int x2, int y2);
void draw_pixel_line(int x1, int y1, int x2, int y2);
int rect_intersect(Rect *a, Rect *b, Rect *common);
WORD random_below(WORD limit);
void keys_clear(void);
void timer0_start(void);
BYTE key_poll(void);
WORD timer0_elapsed(void);
void sound_stop(void);
void draw_to_hidden_screen(void);
void draw_to_visible_screen(void);
void screen_show_area(int left, int top, int right, int bottom);
void track_marks_draw(int hidden);
void sprite_tree_draw(SpriteNode *node, int x, int y);
void race_draw_speed(void);
void race_draw_speed_mark(void);
void race_draw_stamina(void);
void race_draw_wheels(void);
void track_draw(void);
int driver_attack_right(WORD chariot);
int driver_attack_left(WORD chariot);

static BYTE driver_speed[4];
static BYTE driver_skill[4];

/* 4:d3c2 */
void race_draw_laps(void)
{
    char lap = 0;

    if (laps_driven > 0)
        lap = laps_driven;
    sprite_draw(lap_sprites + lap, 134, 185);
}

/* 4:d3f2 - Bring the status display up to date. `all_shown` is only 0 on the Tandy, where the same
 * has to be drawn on a second screen. */
void race_draw_status(WORD all_shown)
{
    race_draw_speed();
    if (player_stamina_changed)
        race_draw_stamina();
    if (player_wheels_changed)
        race_draw_wheels();
    if (laps_changed)
        race_draw_laps();
    if (all_shown)
        laps_changed = player_speed_changed = player_stamina_changed = player_wheels_changed = 0;
}

/* 4:d430 - The speed of the player's chariot, with a mark. */
void race_draw_speed(void)
{
    int length;

    if (chariots[3].shown_action != 5) {
        length = (max(chariots[3].speed * 110 / 130, 0));
        draw_color = COLOR_GREEN;
        draw_filled(14, 183, length + 14, 186);
        draw_color = COLOR_LIGHT_GRAY;
        draw_filled(length + 14, 183, 124, 186);
        race_draw_speed_mark();
    }
}

/* 4:d483 - The mark shows how fast a curve can be taken: the farther outside, the faster. */
void race_draw_speed_mark(void)
{
    int place;

    if (chariots[3].shown_action != 5) {
        draw_color = COLOR_RED;
        place = (BYTE)(((chariot_positions[3].x / 16 > 15 ? 15 : chariot_positions[3].x / 16) + 15) * 4) * 110 / 130 + 13;
        draw_pixel_line(place, 183, place, 186);
    }
}

/* 4:d4ca */
void race_draw_stamina(void)
{
    int length;

    if (chariots[3].shown_action != 5) {
        length = (max(chariots[3].stamina * 110 / 60, 0));
        draw_color = COLOR_RED;
        draw_filled(199, 179, length + 199, 181);
        draw_color = COLOR_LIGHT_GRAY;
        draw_filled(length + 199, 179, 309, 181);
    }
}

/* 4:d51c */
void race_draw_wheels(void)
{
    int length;

    if (chariots[3].shown_action != 5) {
        length = (max(chariots[3].wheels * 110 / 20, 0));
        draw_color = COLOR_BLUE;
        draw_filled(199, 188, length + 199, 190);
        draw_color = COLOR_LIGHT_GRAY;
        draw_filled(length + 199, 188, 309, 190);
    }
}

/* 4:d56e - Without wheels the chariot crashes. */
void chariot_damage_wheels(WORD chariot, char amount)
{
    if (chariots[chariot].wheels > amount)
        chariots[chariot].wheels -= amount;
    else
        chariots[chariot].wheels = 0;
    if (chariot == 3)
        player_wheels_changed = -1;
    if (chariots[chariot].wheels <= 0 && chariots[chariot].shown_action != 11)
        chariots[chariot].action = 11;
}

/* 4:d5c0 - Also applies the top speed. */
void chariot_tire(WORD chariot, char amount)
{
    if (chariots[chariot].stamina > amount)
        chariots[chariot].stamina -= amount;
    else
        chariots[chariot].stamina = 0;
    if (chariot == 3)
        player_stamina_changed = -1;
    chariots[chariot].speed = chariots[chariot].max_speed > chariots[chariot].speed ? chariots[chariot].speed : chariots[chariot].max_speed;
}

Rect contact_areas[6] = {
    { 42, 0, 45, 31 },
    { 42, 31, 45, 46 },
    { -4, 31, -1, 46 },
    { -4, 0, -1, 31 },
    { 0, -2, 41, -1 },
    { 0, 47, 41, 48 }
};
Rect chariot_body = { 0, 0, 41, 31 };
Rect chariot_wheels = { 0, 31, 41, 46 };
Point medics_places[4] = { { 133, 181 }, { 143, 178 }, { 152, 178 }, { 161, 177 } };
BYTE medics_drop_pictures[28] = { 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 6, 4, 5, 2, 3, 0, 1 };
BYTE medics_carry_pictures[26] = { 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 21, 22, 23, 24, 27, 28, 25, 26, 25 };
FrameOffset medics_drop_offsets[28] = {
    { -19, 11 },
    { -17, 9 },
    { -10, 9 },
    { -9, 5 },
    { 0, 4 },
    { 1, 2 },
    { 1, -1 },
    { 1, -1 },
    { 2, -2 },
    { 4, -5 },
    { 4, -2 },
    { 4, 2 },
    { 4, -1 },
    { 4, -1 },
    { 4, -1 },
    { 4, -1 },
    { 1, -1 },
    { -6, -2 },
    { -7, -4 },
    { -9, -2 },
    { -9, -1 },
    { 1, -1 },
    { 0, -2 },
    { 1, -4 },
    { 1, -4 },
    { 3, -8 },
    { 7, -4 },
    { 8, -7 }
};
FrameOffset medics_carry_offsets[26] = {
    { -19, 11 },
    { -17, 9 },
    { -10, 9 },
    { -9, 5 },
    { 0, 4 },
    { 1, 2 },
    { 1, -1 },
    { 1, -1 },
    { 2, -2 },
    { 4, -5 },
    { 4, -2 },
    { 4, 2 },
    { 4, -1 },
    { 4, -1 },
    { 4, -1 },
    { 4, -1 },
    { 1, -1 },
    { 3, -2 },
    { 1, -4 },
    { -1, -2 },
    { 0, -1 },
    { 4, 1 },
    { 4, -4 },
    { 7, 0 },
    { 9, -3 },
    { 15, -5 }
};
char rival_level = 95;
BYTE held_action[4] = { 0, 0, 0, 0 };
BYTE held_action_time[4] = { 0, 0, 0, 0 };

/* 4:d611 - Which parts of other chariots are touching this one? An area has room for two of them.
 * The original does not check that, so further ones go to the next area and stay there unless that
 * one has its own. After the last area it changes the number of laps driven, which is not done
 * here. */
void chariot_find_contacts(WORD chariot)
{
    int row, other;
    WORD area;
    int count, number, x, y;
    Rect rect, bodies[4], wheels[4];

    for (row = 0; row < 6; row++)
        for (other = 0; other < 2; other++)
            chariot_contacts[row][other] = 0;
    for (number = 0; number < 4; number++) {
        bodies[number] = chariot_body;
        bodies[number].left += chariot_positions[number].x;
        bodies[number].top += chariot_positions[number].y;
        bodies[number].right += chariot_positions[number].x;
        bodies[number].bottom += chariot_positions[number].y;
        wheels[number] = chariot_wheels;
        wheels[number].left += chariot_positions[number].x;
        wheels[number].top += chariot_positions[number].y;
        wheels[number].right += chariot_positions[number].x;
        wheels[number].bottom += chariot_positions[number].y;
    }
    x = chariot_positions[chariot].x;
    y = chariot_positions[chariot].y;
    for (area = 0; area < 6; area++) {
        rect = contact_areas[area];
        rect.left += x;
        rect.top += y;
        rect.right += x;
        rect.bottom += y;
        count = 0;
        for (other = 0; other < 4; other++)
            if (chariot != other && chariots[other].racing) {
                if (rect_intersect(&rect, &bodies[other], 0)) {
                    chariot_contacts[area][count] = other & 15 | CONTACT_BODY;
                    count++;
                }
                if (rect_intersect(&rect, &wheels[other], 0)) {
                    chariot_contacts[area][count] = other & 15 | CONTACT_WHEELS;
                    count++;
                }
            }
    }
}

/* 4:d768 - The end of the race for a player whose chariot has crashed: two men with a stretcher
 * come for the driver. Half of the time they carry the driver away. Otherwise they drop the driver
 * again and leave with the empty stretcher. Escape ends the scene. */
void medics_play(void)
{
    int step, steps, speed, stop, carried, count, first;
    BYTE *pictures;
    FrameOffset *offsets;
    Point men, place, horses;

    stop = 0;
    sound_stop();
    if (random_below(2)) {
        offsets = medics_drop_offsets;
        pictures = medics_drop_pictures;
        count = 28;
        carried = first = 0;
    } else {
        offsets = medics_carry_offsets;
        pictures = medics_carry_pictures;
        count = 26;
        first = 25;
        carried = -1;
    }
    horses = chariot_positions[3];
    place.x = chariot_positions[3].x + 9;
    place.y = chariot_positions[3].y + 29;
    draw_target.clip = track_area;
    hidden_screen.clip = track_area;
    visible_screen.clip = track_area;
    speed = chariots[3].speed * 8 / 75;
    steps = (170 - place.y) / 2 + 15;
    men.x = place.x - steps * 2 - 19;
    men.y = place.y + (steps + 6) * 2;
    keys_clear();
    for (step = 0; step < steps; step++) {
        timer0_start();
        draw_to_hidden_screen();
        track_draw();
        if (horses.y >= -22)
            sprite_tree_draw(chariot_nodes[3], horses.x, horses.y -= speed);
        sprite_draw(medic_sprites + 29, place.x + 14, place.y + 6);
        sprite_draw(medic_sprites + (step & 1), men.x, men.y);
        men.x += 2;
        men.y -= 2;
        if (key_poll() == 27) {
            stop = -1;
            break;
        }
        while (timer0_elapsed() < 7)
            ;
        draw_to_visible_screen();
        screen_show_area(track_area.left, track_area.top, track_area.right, track_area.bottom);
    }
    if (stop == 0)
        for (step = 0; step < count; step++) {
            timer0_start();
            draw_to_hidden_screen();
            track_draw();
            if (step <= 7)
                sprite_draw(medic_sprites + 29, place.x + 14, place.y + 6);
            if (carried == 0 && step > 19)
                sprite_draw(medic_sprites + 29, place.x - 9, place.y + 7);
            sprite_draw(medic_sprites + pictures[step], offsets[step].x + place.x, offsets[step].y + place.y);
            if (key_poll() == 27) {
                stop = -1;
                break;
            }
            while (timer0_elapsed() < 7)
                ;
            draw_to_visible_screen();
            screen_show_area(track_area.left, track_area.top, track_area.right, track_area.bottom);
        }
    men.x += 27;
    men.y -= 18;
    if (carried) {
        men.x += 9;
        men.y -= 2;
    }
    step = 0;
    while (stop == 0) {
        if (men.x >= 319 || men.y <= 21)
            break;
        step++;
        timer0_start();
        draw_to_hidden_screen();
        track_draw();
        if (carried == 0)
            sprite_draw(medic_sprites + 29, place.x - 9, place.y + 7);
        sprite_draw(medic_sprites + ((step & 1) + first), men.x, men.y);
        men.x += 2;
        men.y -= 2;
        if (key_poll() == 27)
            stop = -1;
        while (timer0_elapsed() < 7)
            ;
        draw_to_visible_screen();
        screen_show_area(track_area.left, track_area.top, track_area.right, track_area.bottom);
    }
    draw_to_visible_screen();
    track_draw();
    draw_target.clip = whole_screen;
    hidden_screen.clip = whole_screen;
    visible_screen.clip = whole_screen;
    keys_clear();
}

/* 4:da5e */
void track_draw(void)
{
    draw_color = 7;
    if (graphics_display == 2)
        draw_color = 17;
    draw_filled(0, 61, 319, 170);
    track_marks_draw(0);
}

/* 4:da8a - A driver from anywhere, in any chariot. Half of them are steady, a quarter aggressive
 * and a quarter cautious. */
void driver_create(WORD chariot)
{
    char temper;

    chariots[chariot].home = random_below(27);
    chariots[chariot].type = random_below(3);
    temper = random_below(4);
    temper = temper == 3 ? 1 : temper;
    driver_temper[chariot] = temper;
    driver_skill[chariot] = random_below(11) + rival_level - 5;
}

/* 4:daea - Choose the next action of the computer drivers. */
void drivers_decide(void)
{
    WORD n, distance, farthest, choice;     /* the original gives farthest no first value */
    int behind, before, curve, luck, mistake;
    BYTE lane, speed;

    for (n = 0; n < 4; n++) {
        distance = (chariots[n].laps + 1) * 368 + track_positions[n].shown;
        if (distance > farthest)
            farthest = distance;
    }
    for (n = 0; n < 3; n++)
        if (chariots[n].racing && chariots[n].shown_action != ACTION_CRASH && chariots[n].shown_action != ACTION_LIE_WRECKED) {
            curve = before = behind = 0;
            if (track_positions[n].now > 338)
                before = -1;
            else if (track_positions[n].now > 142 && track_positions[n].now < 172)
                before = -1;
            if (track_positions[n].now && track_positions[n].now < 42)
                curve = -1;
            else if (track_positions[n].now > 172 && track_positions[n].now < 213)
                curve = -1;
            if ((WORD)((chariots[n].laps + 1) * 368 + track_positions[n].shown) < farthest) {
                behind = -1;
                if (chariots[3].shown_action == ACTION_LIE_WRECKED) {
                    chariots[n].action = ACTION_SLOW_DOWN;
                    continue;
                }
            }
            lane = chariot_positions[n].x / 16 > 15 ? 15 : chariot_positions[n].x / 16;
            speed = (lane + 14) * 4;
            chariot_find_contacts(n);
            if (!(before || curve)) {
                if (held_action_time[n]) {
                    if (--held_action_time[n] == 0)
                        held_action[n] = 0;
                    chariots[n].action = held_action[n];
                } else if (!driver_attack_right(n) && !driver_attack_left(n)) {
                    if (chariot_contacts[4][0]) {
                        if (lane < 7) {
                            held_action[n] = chariots[n].action = ACTION_MOVE_RIGHT;
                            held_action_time[n] = 25;
                        } else {
                            held_action[n] = chariots[n].action = ACTION_MOVE_LEFT;
                            held_action_time[n] = 25;
                        }
                    } else if (!behind && (BYTE)(chariots[n].max_speed + 10) <= chariots[n].speed) {
                        choice = random_below(10);
                        if (choice > 6) {
                            held_action[n] = chariots[n].action = ACTION_MOVE_RIGHT;
                            held_action_time[n] = 25;
                        } else if (choice > 2) {
                            held_action[n] = chariots[n].action = ACTION_MOVE_LEFT;
                            held_action_time[n] = 25;
                        } else {
                            held_action[n] = chariots[n].action = 0;
                            held_action_time[n] = 25;
                        }
                    } else if (lane > 10 && random_below(2) == 0) {
                        held_action[n] = chariots[n].action = ACTION_MOVE_LEFT;
                        held_action_time[n] = 25;
                    } else {
                        chariots[n].action = ACTION_WHIP;
                        held_action[n] = 0;
                    }
                }
            } else {
                luck = random_below(100) - driver_skill[n];
                mistake = abs(luck);
                switch (difficulty[1]) {
                case 0:
                    if (luck < 0)
                        switch (driver_temper[n]) {
                        case DRIVER_AGGRESSIVE:
                            driver_speed[n] = random_below(mistake) + speed;
                            driver_speed[n] -= mistake / 4;
                            break;
                        case DRIVER_STEADY:
                            driver_speed[n] = random_below(mistake) + speed;
                            driver_speed[n] -= mistake / 2;
                            break;
                        case DRIVER_CAUTIOUS:
                            driver_speed[n] = random_below(mistake) + speed;
                            driver_speed[n] -= mistake * 3 / 4;
                            break;
                        }
                    else
                        driver_speed[n] = speed;
                    break;
                case 1:
                    if (luck < 0)
                        switch (driver_temper[n]) {
                        case DRIVER_AGGRESSIVE:
                            driver_speed[n] = random_below(mistake) + speed;
                            driver_speed[n] -= mistake / 8;
                            break;
                        case DRIVER_STEADY:
                            driver_speed[n] = random_below(mistake) + speed;
                            driver_speed[n] -= mistake / 4;
                            break;
                        case DRIVER_CAUTIOUS:
                            driver_speed[n] = random_below(mistake) + speed;
                            driver_speed[n] -= mistake * 3 / 8;
                            break;
                        }
                    else
                        driver_speed[n] = speed;
                    if (random_below(3) == 0)
                        chariots[n].action = ACTION_MOVE_LEFT;
                    break;
                case 2:
                    driver_speed[n] = speed;
                    if (random_below(8) == 0)
                        chariots[n].action = ACTION_MOVE_LEFT;
                    break;
                case 3:
                    driver_speed[n] = speed;
                    if (random_below(4) == 0)
                        chariots[n].action = ACTION_MOVE_LEFT;
                    break;
                }
                if (driver_speed[n] < chariots[n].speed)
                    chariots[n].speed = driver_speed[n];
                chariots[n].speed = chariots[n].speed < 20 ? 20 : chariots[n].speed;
            }
        }
}

/* 4:dded - Attack the player's chariot if it is on the right: push against its wheels, or hit the
 * driver. */
int driver_attack_right(WORD chariot)
{
    if ((chariot_contacts[1][0] & 15) == 3) {
        held_action[chariot] = chariots[chariot].action = 10;
        held_action_time[chariot] = 25;
        return -1;
    }
    if ((chariot_contacts[0][0] & 15) == 3) {
        chariots[chariot].action = 3;
        held_action[chariot] = 0;
        held_action_time[chariot] = 25;
        return -1;
    }
    return 0;
}

/* 4:de40 */
int driver_attack_left(WORD chariot)
{
    if ((chariot_contacts[2][0] & 15) == 3) {
        held_action[chariot] = chariots[chariot].action = 9;
        held_action_time[chariot] = 25;
        return -1;
    }
    if ((chariot_contacts[3][0] & 15) == 3) {
        chariots[chariot].action = 2;
        held_action[chariot] = 0;
        held_action_time[chariot] = 25;
        return -1;
    }
    return 0;
}
