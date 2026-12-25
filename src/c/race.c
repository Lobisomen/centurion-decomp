/* Chariot race: one step of it */
#include "game.h"

extern DrawTarget draw_target;
void track_mark_draw(int x, int y, WORD looks);
extern BYTE ram_chance[3];
void screen_show_area(int left, int top, int right, int bottom);
extern WORD graphics_display;
void chariot_damage_wheels(WORD chariot, char amount);
extern WORD draw_color;
void draw_to_visible_screen(void);
int chariot_move_right(WORD chariot);
WORD random_below(WORD);
void chariot_ram_area(WORD chariot, WORD area);
void wreck_move(WORD chariot);
void archive_close(Archive *archive);
void draw_filled(int x1, int y1, int x2, int y2);
extern WORD driver_box_colors[4];
void chariot_show_driver(WORD, int);
void chariot_parts_set(SpriteNode *node, BYTE *sprites, BYTE *part);
int chariot_slow_down(WORD chariot);
void chariot_act(int chariot, int old_y);
void chariot_ram(WORD chariot, WORD other, WORD wheels);
void draw_pixel(int x, int y);
void chariot_hit(WORD chariot, WORD area);
int chariot_scroll(WORD chariot);
void draw_to_hidden_screen(void);
void draw_pixel_line(int x1, int y1, int x2, int y2);
int chariot_move_left(WORD chariot);
void chariot_find_contacts(WORD);
void sprite_draw(Sprite *sprite, int x, int y);
Sprite * sprites_load(char *name, Archive *archive, BYTE colors[16]);
void sprite_tree_draw(SpriteNode *node, int x, int y);
void chariot_tire(WORD chariot, char amount);
int chariot_speed_up(WORD, WORD);
int archive_open(WORD number, Archive *archive);
void sprites_free(Sprite *sprites);
void medics_play(void);

Sprite *chariot_sprites;
Chariot chariots[4];
Sprite *lap_sprites;
Point *track_map;
TrackPosition track_positions[4];
WORD finish_times[4];
WORD race_clock;
WORD stamina_changed_at[4];
WORD race_over;
WORD player_speed_changed;
WORD player_stamina_changed;
WORD laps_changed;
Point chariot_positions[4];
BYTE chariot_contacts[6][2];
char laps_driven;
Sprite *medic_sprites;

static WORD chariot_on_screen;
static TrackMark track_marks[10];
static WORD others_in_view;

/* 4:b110 */
void track_marks_scatter(void)
{
    WORD number;

    for (number = 0; number < 10; number++) {
        track_marks[number].x = random_below(77) * 4 + 5;
        track_marks[number].y = 45;
        track_marks[number].y = random_below(109) + 45;
        track_marks[number].looks = random_below(0xffff);
    }
}

FrameOffset chariot_offsets_0[7] = { { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 } };
FrameOffset chariot_offsets_1[4] = { { 2, 29 }, { 4, 29 }, { 6, 29 }, { 4, 29 } };
FrameOffset wreck_offsets_2[7] = { { 4, 29 }, { 8, 29 }, { 4, 29 }, { 11, 29 }, { 4, 29 }, { 5, 29 }, { 4, 29 } };
FrameOffset wreck_offsets_1[7] = { { 4, 29 }, { 10, 29 }, { 10, 29 }, { 12, 29 }, { 7, 29 }, { 5, 29 }, { 5, 29 } };
FrameOffset wreck_offsets_0[7] = { { 8, 29 }, { 10, 29 }, { 6, 29 }, { 12, 29 }, { 7, 29 }, { 4, 29 }, { 6, 29 } };
FrameOffset chariot_offsets_2[4] = { { 12, -2 }, { 12, -2 }, { 12, -2 }, { 12, -2 } };
FrameOffset chariot_offsets_3[6] = { { 9, 29 }, { 9, 29 }, { 9, 29 }, { 9, 29 }, { 9, 29 }, { 9, 29 } };
FrameOffset chariot_offsets_4[2] = { { 0, 0 }, { 0, 0 } };
FrameOffset chariot_offsets_5[3] = { { 11, -4 }, { 8, -7 }, { 6, -38 } };
FrameOffset chariot_offsets_6[3] = { { 10, -2 }, { 5, -7 }, { -20, -23 } };
FrameOffset chariot_offsets_7[3] = { { 10, 1 }, { 3, 3 }, { 10, -20 } };
SpriteNode chariot_node_0 = { 0, 0, 0, chariot_offsets_3, 0, 0, 0, 6, 0, 0, 2 };
SpriteNode chariot_node_1 = { 0, 0, 0, chariot_offsets_4, 0, 0, -1, 2, 0, 0, 2 };
SpriteNode chariot_node_2 = { 0, 0, 0, chariot_offsets_7, 0, 0, -1, 3, 0, 0, 2 };
SpriteNode chariot_node_3 = { 0, 0, 0, chariot_offsets_6, 0, 0, -1, 3, 0, 0, 2 };
SpriteNode chariot_node_4 = { 0, 0, 0, chariot_offsets_5, 0, 0, -1, 3, 0, 0, 2 };
SpriteNode chariot_node_5 = { 0, &chariot_node_2, 0, chariot_offsets_2, 0, 0, 0, 3, 0, 0, 2 };
SpriteNode chariot_node_6 = { &chariot_node_5, &chariot_node_3, 0, chariot_offsets_2, 0, 0, 0, 3, 0, 0, 2 };
SpriteNode chariot_node_7 = { &chariot_node_6, &chariot_node_4, 0, chariot_offsets_2, 0, 0, 0, 3, 0, 0, 2 };
SpriteNode chariot_node_8 = { &chariot_node_7, 0, 0, chariot_offsets_2, 0, 0, -1, 3, 0, 0, 2 };
SpriteNode chariot_node_9 = { &chariot_node_0, &chariot_node_1, 0, wreck_offsets_2, 0, 0, 0, 7, 0, 0, 1 };
SpriteNode chariot_node_10 = { &chariot_node_9, &chariot_node_8, 0, chariot_offsets_1, 0, 0, -1, 4, 0, 0, 1 };
SpriteNode chariot_node_11 = { &chariot_node_10, 0, 0, chariot_offsets_0, 0, 0, -1, 7, 0, 0, 1 };
SpriteNode chariot_node_12 = { 0, 0, 0, chariot_offsets_3, 0, 0, 0, 6, 0, 0, 2 };
SpriteNode chariot_node_13 = { 0, 0, 0, chariot_offsets_4, 0, 0, -1, 2, 0, 0, 2 };
SpriteNode chariot_node_14 = { 0, 0, 0, chariot_offsets_7, 0, 0, -1, 3, 0, 0, 2 };
SpriteNode chariot_node_15 = { 0, 0, 0, chariot_offsets_6, 0, 0, -1, 3, 0, 0, 2 };
SpriteNode chariot_node_16 = { 0, 0, 0, chariot_offsets_5, 0, 0, -1, 3, 0, 0, 2 };
SpriteNode chariot_node_17 = { 0, &chariot_node_14, 0, chariot_offsets_2, 0, 0, 0, 3, 0, 0, 2 };
SpriteNode chariot_node_18 = { &chariot_node_17, &chariot_node_15, 0, chariot_offsets_2, 0, 0, 0, 3, 0, 0, 2 };
SpriteNode chariot_node_19 = { &chariot_node_18, &chariot_node_16, 0, chariot_offsets_2, 0, 0, 0, 3, 0, 0, 2 };
SpriteNode chariot_node_20 = { &chariot_node_19, 0, 0, chariot_offsets_2, 0, 0, -1, 3, 0, 0, 2 };
SpriteNode chariot_node_21 = { &chariot_node_12, &chariot_node_13, 0, wreck_offsets_2, 0, 0, 0, 7, 0, 0, 1 };
SpriteNode chariot_node_22 = { &chariot_node_21, &chariot_node_20, 0, chariot_offsets_1, 0, 0, -1, 4, 0, 0, 1 };
SpriteNode chariot_node_23 = { &chariot_node_22, 0, 0, chariot_offsets_0, 0, 0, -1, 7, 0, 0, 1 };
SpriteNode chariot_node_24 = { 0, 0, 0, chariot_offsets_3, 0, 0, 0, 6, 0, 0, 2 };
SpriteNode chariot_node_25 = { 0, 0, 0, chariot_offsets_4, 0, 0, -1, 2, 0, 0, 2 };
SpriteNode chariot_node_26 = { 0, 0, 0, chariot_offsets_7, 0, 0, -1, 3, 0, 0, 2 };
SpriteNode chariot_node_27 = { 0, 0, 0, chariot_offsets_6, 0, 0, -1, 3, 0, 0, 2 };
SpriteNode chariot_node_28 = { 0, 0, 0, chariot_offsets_5, 0, 0, -1, 3, 0, 0, 2 };
SpriteNode chariot_node_29 = { 0, &chariot_node_26, 0, chariot_offsets_2, 0, 0, 0, 3, 0, 0, 2 };
SpriteNode chariot_node_30 = { &chariot_node_29, &chariot_node_27, 0, chariot_offsets_2, 0, 0, 0, 3, 0, 0, 2 };
SpriteNode chariot_node_31 = { &chariot_node_30, &chariot_node_28, 0, chariot_offsets_2, 0, 0, 0, 3, 0, 0, 2 };
SpriteNode chariot_node_32 = { &chariot_node_31, 0, 0, chariot_offsets_2, 0, 0, -1, 3, 0, 0, 2 };
SpriteNode chariot_node_33 = { &chariot_node_24, &chariot_node_25, 0, wreck_offsets_2, 0, 0, 0, 7, 0, 0, 1 };
SpriteNode chariot_node_34 = { &chariot_node_33, &chariot_node_32, 0, chariot_offsets_1, 0, 0, -1, 4, 0, 0, 1 };
SpriteNode chariot_node_35 = { &chariot_node_34, 0, 0, chariot_offsets_0, 0, 0, -1, 7, 0, 0, 1 };
SpriteNode chariot_node_36 = { 0, 0, 0, chariot_offsets_3, 0, 0, 0, 6, 0, 0, 2 };
SpriteNode chariot_node_37 = { 0, 0, 0, chariot_offsets_4, 0, 0, -1, 2, 0, 0, 2 };
SpriteNode chariot_node_38 = { 0, 0, 0, chariot_offsets_7, 0, 0, -1, 3, 0, 0, 2 };
SpriteNode chariot_node_39 = { 0, 0, 0, chariot_offsets_6, 0, 0, -1, 3, 0, 0, 2 };
SpriteNode chariot_node_40 = { 0, 0, 0, chariot_offsets_5, 0, 0, -1, 3, 0, 0, 2 };
SpriteNode chariot_node_41 = { 0, &chariot_node_38, 0, chariot_offsets_2, 0, 0, 0, 3, 0, 0, 2 };
SpriteNode chariot_node_42 = { &chariot_node_41, &chariot_node_39, 0, chariot_offsets_2, 0, 0, 0, 3, 0, 0, 2 };
SpriteNode chariot_node_43 = { &chariot_node_42, &chariot_node_40, 0, chariot_offsets_2, 0, 0, 0, 3, 0, 0, 2 };
SpriteNode chariot_node_44 = { &chariot_node_43, 0, 0, chariot_offsets_2, 0, 0, -1, 3, 0, 0, 2 };
SpriteNode chariot_node_45 = { &chariot_node_36, &chariot_node_37, 0, wreck_offsets_2, 0, 0, 0, 7, 0, 0, 1 };
SpriteNode chariot_node_46 = { &chariot_node_45, &chariot_node_44, 0, chariot_offsets_1, 0, 0, -1, 4, 0, 0, 1 };
SpriteNode chariot_node_47 = { &chariot_node_46, 0, 0, chariot_offsets_0, 0, 0, -1, 7, 0, 0, 1 };
BYTE chariot_part_sprites_0[12] = { 6, 20, 0, 59, 77, 53, 71, 56, 74, 32, 84, 80 };
BYTE chariot_part_sprites_3[12] = { 13, 20, 3, 68, 77, 62, 71, 65, 74, 32, 90, 86 };
WORD chariot_part_visible[12] = { 65535, 65535, 65535, 0, 65535, 0, 65535, 0, 65535, 0, 65535, 0 };
BYTE *chariot_part_sprites[4] = { chariot_part_sprites_0, chariot_part_sprites_0, chariot_part_sprites_0, chariot_part_sprites_3 };
BYTE chariot_first_sprite[4] = { 28, 24, 20, 0 };
BYTE wreck_first_sprite[4] = { 46, 39, 32, 0 };
SpriteNode *chariot_nodes[4] = { &chariot_node_11, &chariot_node_23, &chariot_node_35, &chariot_node_47 };
Rect track_area = { 0, 61, 319, 170 };
Rect whole_screen = { 0, 0, 319, 199 };
FrameOffset *wreck_offsets[3] = { wreck_offsets_0, wreck_offsets_1, wreck_offsets_2 };
WORD track_scroll = 0;

/* 4:b14c - Draw all marks. With `moving` they go down as fast as the player's chariot goes up;
 * those that leave the track come in again at the top with new looks. */
void track_marks_draw(int moving)
{
    WORD down, number;

    if (moving) {
        track_scroll += chariots[3].speed;
        down = track_scroll >> 4;
        track_scroll &= 15;
    } else
        down = 0;
    for (number = 0; number < 10; number++) {
        track_mark_draw(track_marks[number].x, track_marks[number].y, track_marks[number].looks);
        track_marks[number].y += down;
        if (track_marks[number].y > 170) {
            track_marks[number].x = random_below(77) * 4 + 5;
            track_marks[number].y = 45;
            track_marks[number].looks = random_below(0xffff);
        }
    }
}

/* 4:b1c0 - One step of the race: draw the track, let every chariot drive on, and show the picture.
 * The player's chariot stays where it is on the screen, and the track moves. A Tandy draws right on
 * the screen that comes next; chariot_race_run shows it. */
void race_step(void)
{
    WORD on_the_way;
    int chariot;
    int old_y;
    WORD moved;
    BYTE pace;

    others_in_view = 0;
    race_clock++;
    draw_color = COLOR_LIGHT_GRAY;
    if (graphics_display == 2)
        draw_color = 17;
    if (graphics_display != 6)
        draw_to_hidden_screen();
    draw_filled(0, 61, 319, 170);
    for (chariot = 0; chariot < 4; chariot++) {
        if (graphics_display == 6)
            draw_pixel(track_map[track_positions[chariot].shown].x, track_map[track_positions[chariot].shown].y);
        track_positions[chariot].shown = track_positions[chariot].now;
    }
    draw_target.clip = track_area;
    track_marks_draw(-1);
    for (chariot = 0; chariot < 4; chariot++)
        if (chariots[chariot].racing) {
            chariot_find_contacts(chariot);
            if (chariot_contacts[4][0] == 0)
                pace = chariots[chariot].pace;
            else
                pace = min(chariots[chariot].pace, chariots[chariot_contacts[4][0] & 15].pace);
            if (chariot_contacts[5][0])
                pace = max(pace, chariots[chariot_contacts[5][0] & 15].pace);
            chariots[chariot].distance += pace;
            moved = chariots[chariot].distance / 75 - track_positions[chariot].now;
            track_positions[chariot].now += moved;
            if (track_positions[chariot].now >= 368) {
                chariots[chariot].distance -= 27600;
                track_positions[chariot].now -= 368;
                chariots[chariot].laps++;
                if (chariots[chariot].laps > laps_driven) {
                    laps_changed = -1;
                    laps_driven++;
                    if (laps_driven == 2) {
                        draw_target.clip = whole_screen;
                        draw_color = COLOR_WHITE;
                        draw_pixel_line(120, 22, 120, 28);
                        draw_target.clip = track_area;
                    }
                }
            }
            if (chariots[chariot].laps == 3 && chariots[chariot].shown_action != 7) {
                chariots[chariot].shown_action = 7;
                finish_times[chariot] = race_clock;
            }
            old_y = chariot_positions[chariot].y;
            chariot_on_screen = chariot_scroll(chariot);
            if (chariot != 3) {
                others_in_view |= chariot_on_screen;
                if (chariot_on_screen == 0 && chariots[3].shown_action == 5) {
                    chariots[chariot].shown_action = chariots[chariot].action = 7;
                    chariots[chariot].racing = 0;
                }
            }
            if (chariots[chariot].shown_action == 5)
                wreck_move(chariot);
            if (chariots[chariot].racing)
                chariot_act(chariot, old_y);
        }
    draw_target.clip = whole_screen;
    if (graphics_display != 6) {
        draw_to_visible_screen();
        screen_show_area(track_area.left, track_area.top, track_area.right, track_area.bottom);
        screen_show_area(104, 22, 275, 39);
    }
    on_the_way = 0;
    for (chariot = 0; chariot < 4; chariot++)
        if (chariots[chariot].racing && chariots[chariot].laps != 3) {
            on_the_way++;
            draw_color = driver_box_colors[chariot];
            draw_pixel(track_map[track_positions[chariot].now].x, track_map[track_positions[chariot].now].y);
        }
    if (chariots[3].racing && chariots[3].shown_action != 7) {
        if (on_the_way == 1 && chariots[3].shown_action != 5 && chariots[3].shown_action != 11) {
            race_over = -1;
            finish_times[3] = race_clock + 1;
        }
    } else
        race_over = -1;
}

/* 4:b490 - Carry out the action of a chariot and draw it. */
void chariot_act(int chariot, int old_y)
{
    switch (chariots[chariot].action) {
    case 0:
    case ACTION_MOVE_LEFT:
    case ACTION_MOVE_RIGHT:
        if (chariots[chariot].action == ACTION_MOVE_RIGHT) {
            if (!chariot_move_right(chariot) && chariot_contacts[1][0])
                chariot_ram_area(chariot, 1);
        } else if (chariots[chariot].action == ACTION_MOVE_LEFT) {
            if (!chariot_move_left(chariot) && chariot_contacts[2][0])
                chariot_ram_area(chariot, 2);
        }
        if (chariot_positions[chariot].y > old_y && chariot_contacts[5][0]) {
            chariot_positions[chariot].y = old_y;
            chariot_ram_area(chariot, 5);
        }
        if (chariot_positions[chariot].y < old_y && chariot_contacts[4][0]) {
            chariot_positions[chariot].y = old_y;
            chariot_ram_area(chariot_contacts[4][0] & 15, 5);
        }
        break;
    case ACTION_SLOW_DOWN:
        if (!chariot_slow_down(chariot))
            chariot_ram_area(chariot, 5);
        break;
    }
    if (chariot_nodes[chariot]->next->visible && chariot_nodes[chariot]->next->frame == 0
            || chariot_nodes[chariot]->next->next->visible && chariot_nodes[chariot]->next->next->frame == 0) {
        if (chariots[chariot].max_speed < chariots[chariot].speed) {
            chariots[chariot].speed = chariots[chariot].max_speed;
            if (chariot == 3)
                player_speed_changed = -1;
        }
        switch (chariots[chariot].action) {
        case 0:
        case ACTION_SLOW_DOWN:
        case ACTION_MOVE_LEFT:
        case ACTION_MOVE_RIGHT:
            chariot_show_driver(chariot, 0);
            break;
        case ACTION_HIT_LEFT:
            if (chariot_contacts[3][0]) {
                chariot_hit(chariot, 3);
                chariot_show_driver(chariot, 2);
            } else
                chariots[chariot].action = ACTION_WHIP;
            break;
        case ACTION_HIT_RIGHT:
            if (chariot_contacts[0][0]) {
                chariot_hit(chariot, 0);
                chariot_show_driver(chariot, 3);
            } else
                chariots[chariot].action = ACTION_WHIP;
            break;
        case ACTION_CRASH:
            chariot_nodes[chariot]->next->visible = 0;
            chariot_nodes[chariot]->next->next->visible = -1;
            break;
        }
        if (chariots[chariot].action == ACTION_WHIP && chariot_contacts[4][0] == 0) {
            if (chariots[chariot].stamina) {
                chariot_speed_up(chariot, random_below(10) + 10);
                chariots[chariot].stamina--;
                if (chariot == 3)
                    player_stamina_changed = -1;
            } else
                chariot_speed_up(chariot, random_below(10));
            chariot_show_driver(chariot, 1);
            stamina_changed_at[chariot] = race_clock;
        }
        chariots[chariot].shown_action = chariots[chariot].action;
        chariots[chariot].action = 0;
        if (chariots[chariot].shown_action == ACTION_CRASH)
            chariots[chariot].action = ACTION_LIE_WRECKED;
        else if (chariots[chariot].shown_action == ACTION_LIE_WRECKED) {
            chariot_nodes[chariot]->next->next->visible = 0;
            chariot_nodes[chariot]->next->next->next->visible = -1;
            chariots[chariot].action = ACTION_LIE_WRECKED;
        }
    }
    sprite_tree_draw(chariot_nodes[chariot], chariot_positions[chariot].x, chariot_positions[chariot].y);
}

/* 4:b6fb - One step of a chariot that has crashed. The horses run on and drag the driver along.
 * They swerve for 24 steps, and then they keep to the right. Who cannot be seen any more is out of
 * the race. As soon as the player's wreck is alone on the screen, the race ends for everybody, and
 * two men come for the driver. Original quirk: while horses swerve, the speed of the player's
 * chariot decides whether they get slower or faster, whoever has crashed. */
void wreck_move(WORD chariot)
{
    WORD number;

    chariot_nodes[chariot]->next->next->visible = 0;
    chariot_nodes[chariot]->next->next->next->visible = -1;
    if (chariot_on_screen == 0) {
        chariots[chariot].shown_action = chariots[chariot].action = 7;
        chariots[chariot].racing = 0;
    }
    chariots[chariot].wreck_age++;
    if (chariots[chariot].wreck_age < 24) {
        if (chariots[3].speed > 70)
            chariot_slow_down(chariot);
        else
            chariot_speed_up(chariot, random_below(10) + 10);
        if (random_below(2) == 0)
            chariots[chariot].action = 9;
        else
            chariots[chariot].action = 10;
    } else {
        if (chariot == 3) {
            if (others_in_view == 0) {
                for (number = 0; number < 4; number++)
                    chariots[number].racing = 0;
                chariot_nodes[3]->next->next->next->visible = 0;
                medics_play();
                return;
            }
            if (chariots[chariot].wreck_age > 48 && chariots[chariot].speed > chariots[chariot].max_speed || chariots[chariot].speed > 70)
                chariot_slow_down(chariot);
        } else if (chariots[chariot].max_speed / 3 < chariots[chariot].speed)
            chariot_slow_down(chariot);
        chariots[chariot].action = 10;
    }
}

/* 4:b802 - The caller applies the top speed afterwards. */
int chariot_speed_up(WORD chariot, WORD amount)
{
    WORD speed;

    if (chariot_contacts[4][0] == 0) {
        speed = chariots[chariot].speed + amount;
        chariots[chariot].speed = speed < 20 ? 20 : speed;
        if (chariot == 3)
            player_speed_changed = -1;
        return -1;
    }
    return 0;
}

/* 4:b840 */
int chariot_slow_down(WORD chariot)
{
    int speed;

    if (chariot_contacts[5][0] == 0) {
        speed = chariots[chariot].speed - 5;
        chariots[chariot].speed = speed < 20 ? 20 : speed;
        if (chariot == 3)
            player_speed_changed = -1;
        return -1;
    }
    return 0;
}

/* 4:b87e */
int chariot_move_right(WORD chariot)
{
    if (chariot_contacts[0][0] == 0 && chariot_contacts[1][0] == 0) {
        chariot_positions[chariot].x += 2;
        chariot_positions[chariot].x = chariot_positions[chariot].x > 280 ? 280 : chariot_positions[chariot].x;
        return -1;
    }
    return 0;
}

/* 4:b8b6 */
int chariot_move_left(WORD chariot)
{
    if (chariot_contacts[3][0] == 0 && chariot_contacts[2][0] == 0) {
        chariot_positions[chariot].x -= 2;
        chariot_positions[chariot].x = chariot_positions[chariot].x < 0 ? 0 : chariot_positions[chariot].x;
        return -1;
    }
    return 0;
}

/* 4:b8ec - The driver of a chariot hits whoever is touching it in one of the areas on its sides.
 * The other driver gets tired, or his wheels are damaged if nothing else is within reach. The
 * original also wants to slow the other chariot down by up to 9 and note the time. But it forgets
 * to take CONTACT_BODY off the number and changes memory behind the two tables instead. Only one of
 * those changes matters here: the time ends up in chariot_contacts. */
void chariot_hit(WORD chariot, WORD area)
{
    BYTE first, second, hit, old_speed;

    if (chariots[chariot].racing) {
        first = chariot_contacts[area][0];
        second = chariot_contacts[area][1];
        hit = first;
        if (second & CONTACT_BODY && first & CONTACT_WHEELS)
            hit = second;
        if (hit & CONTACT_WHEELS)
            chariot_damage_wheels(hit & 15, 1);
        else if (hit & CONTACT_BODY) {
            /* the original does not take CONTACT_BODY off the number here */
            old_speed = chariots[hit].speed;
            chariots[hit].speed += random_below(10);
            chariots[hit].speed = chariots[hit].speed < 20 ? 20 : chariots[hit].speed;
            stamina_changed_at[hit] = race_clock;
            chariot_tire(hit & 15, 1);
            if (chariots[hit].speed != old_speed && hit == 3)
                player_speed_changed = -1;
        }
    }
}

/* 4:b9a7 - Drive against whoever is touching the chariot in an area, preferably against the wheels.
 * If there is nobody, chariot 0 is hit instead, wherever it is. */
void chariot_ram_area(WORD chariot, WORD area)
{
    BYTE first, second, hit;

    if (chariots[chariot].racing) {
        first = chariot_contacts[area][0];
        second = chariot_contacts[area][1];
        hit = first;
        if (second & 0x20 && first & 0x10)
            hit = second;
        chariot_ram(chariot, hit & 15, hit & 0x20);
    }
}

/* 4:b9f9 - Drive against another chariot, with two chances to do damage. Heavy chariots are better
 * at it. */
void chariot_ram(WORD chariot, WORD other, WORD wheels)
{
    int number;
    BYTE damage;

    damage = 0;
    for (number = 0; number < 2; number++)
        if (random_below(100) < ram_chance[chariots[chariot].type])
            damage++;
    if (damage)
        if (wheels)
            chariot_damage_wheels(other, damage);
        else
            chariot_tire(other, 1);
}

/* 4:ba58 - Show one of the four pictures of the driver, unless the last action is still being
 * shown. */
void chariot_show_driver(WORD chariot, int picture)
{
    SpriteNode *first, *node;
    int number;

    if (chariots[chariot].shown_action != (BYTE)picture && chariots[chariot].shown_action != ACTION_CRASH) {
        first = node = chariot_nodes[chariot]->next->child;
        if (chariots[chariot].shown_action >= 4 && chariots[chariot].shown_action <= 7) {
            if (chariots[chariot].shown_action == ACTION_CRASH)
                for (number = 0; number <= 3; number++) {
                    node->visible = 0;
                    if (node->next)
                        node = node->next;
                }
        } else {
            for (number = 0; number <= 3; number++) {
                node->visible = 0;
                if (node->next)
                    node = node->next;
            }
            for (number = 0; number < picture; number++)
                if (first->next)
                    first = first->next;
            first->visible = -1;
        }
    }
}

/* 4:baf5 - Move a chariot up or down the screen to where it belongs, as seen from the player's
 * chariot. Small changes are made in steps of 4 pixels. Returns whether the chariot is on the
 * screen. */
int chariot_scroll(WORD chariot)
{
    int distance, y, step;

    distance = track_positions[3].shown - track_positions[chariot].shown;
    if (distance > 0) {
        if (distance > 184)
            distance -= 368;
    } else if (distance < -184)
        distance += 368;
    y = distance * 8 + 100;
    if (abs(distance) > 24)
        chariot_positions[chariot].y = y;
    else if (chariot_positions[chariot].y > 170 && y > 170 || chariot_positions[chariot].y < -22 && y < -22)
        chariot_positions[chariot].y = y;
    else {
        if (chariot_positions[chariot].y > 170)
            chariot_positions[chariot].y = 170;
        else if (chariot_positions[chariot].y < -22)
            chariot_positions[chariot].y = -22;
        step = abs(y - chariot_positions[chariot].y);
        if (step > 4)
            step = 4;
        if (chariot_positions[chariot].y > y)
            chariot_positions[chariot].y -= step;
        else if (chariot_positions[chariot].y < y)
            chariot_positions[chariot].y += step;
    }
    if (chariot_positions[chariot].y <= 170 && chariot_positions[chariot].y >= -22)
        return -1;
    return 0;
}

/* 4:bbdd - Select the pictures for a type of chariot, and hide the wreck. */
void chariot_set_type(BYTE type, WORD chariot)
{
    chariot_nodes[chariot]->next->sprite = chariot_sprites + chariot_first_sprite[type];
    chariot_nodes[chariot]->next->next->sprite = chariot_sprites + wreck_first_sprite[type];
    chariot_nodes[chariot]->next->next->frame_offsets = wreck_offsets[type];
    chariot_nodes[chariot]->next->visible = -1;
    chariot_nodes[chariot]->next->next->visible = 0;
}

/* 4:bc45 - Load the sprites of the race and give every chariot its parts. False if there can be no
 * race. Original quirks: nobody checks the sprites of the men with the stretcher. If only some of
 * the sprites are missing, the others stay in memory. And if the archive cannot be opened, the
 * chariots get the sprites of the last race, which have been freed; but nothing is drawn then. */
int race_sprites_load(void)
{
    Archive archive;
    int opened, number;
    BYTE part;

    opened = archive_open(0, &archive);
    if (opened) {
        chariot_sprites = sprites_load("race", &archive, 0);
        lap_sprites = sprites_load("laps", &archive, 0);
        medic_sprites = sprites_load("med", &archive, 0);
        archive_close(&archive);
    }
    if (chariot_sprites && lap_sprites)
        for (number = 0; number < 4; number++) {
            part = 0;
            chariot_parts_set(chariot_nodes[number], chariot_part_sprites[number], &part);
        }
    else
        opened = 0;
    return opened;
}

/* 4:bcd0 - Give every part of a chariot its picture. `sprites` lists the picture numbers in the
 * order parent, children, next; `part` counts along. */
void chariot_parts_set(SpriteNode *node, BYTE *sprites, BYTE *part)
{
    while (node) {
        node->sprite = chariot_sprites + sprites[*part];
        node->visible = chariot_part_visible[*part];
        (*part)++;
        if (node->child)
            chariot_parts_set(node->child, sprites, part);
        node = node->next;
    }
}

/* 4:bd24 */
void race_sprites_free(void)
{
    sprites_free(medic_sprites);
    sprites_free(lap_sprites);
    sprites_free(chariot_sprites);
}

/* 4:bd3a - Draw the visible pictures of a list, and those that belong to each of them. Every time a
 * picture is drawn it moves on to its next frame. The delay should slow that down, but the original
 * compares the wrong way round: only a delay of 0 has an effect, and then the picture stands still
 * for 256 turns. The game has delays of 1 and 2. */
void sprite_tree_draw(SpriteNode *node, int x, int y)
{
    int node_x, node_y;

    for (; node; node = node->next)
        if (node->visible) {
            node_x = node->x + node->frame_offsets[node->frame].x + x;
            node_y = node->y + node->frame_offsets[node->frame].y + y;
            sprite_draw(node->sprite + node->frame, node_x, node_y);
            node->frame_time++;
            if (node->frame_time <= node->frame_delay) {
                node->frame_time = 0;
                node->frame++;
                if (node->frame >= node->frame_count)
                    node->frame = 0;
            }
            if (node->child)
                sprite_tree_draw(node->child, node_x, node_y);
        }
}
