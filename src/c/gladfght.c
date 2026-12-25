/* Gladiator games: the fight */
#include "game.h"

void draw_to_hidden_screen(void);
void keys_clear(void);
extern DrawTarget draw_target;
extern WORD graphics_display;
extern Sprite *arena_sprites;
WORD random_below(WORD limit);
void draw_to_visible_screen(void);
extern BYTE difficulty[4];
BYTE key_poll(void);
extern Sprite *fighter_sprites[2];
void cursor_move(int x, int y);
int rect_contains(int x, int y, Rect *rect);
void sprite_draw(Sprite *sprite, int x, int y);
extern WORD draw_color;
void fighter_strike(Fighter *attacker, Fighter *defender);
void mouse_poll(void);
void arena_choose_move(BYTE gladiator);
void surface_draw(DrawTarget *to, Point *position, Surface *surface);
void message_show(char *text);
void timer0_start(void);
extern BYTE arrows_held;
void timer_start(WORD timer);
extern WORD menu_color;
extern Surface backgrounds[5];
void sound_stop(void);
extern Point mouse_position;
void gladiator_replace(WORD gladiator);
void crowd_mood_change(int change);
void prestige_change(int amount);
void arena_draw_fighter_strength(WORD on_the_right);
WORD timer0_elapsed(void);
extern int mouse_present;
void arena_draw_strength(int strength, WORD on_the_right);
void draw_filled(int x1, int y1, int x2, int y2);
extern Point arena_corner;
void screen_show_area(int left, int top, int right, int bottom);
void draw_frame(int left, int top, int right, int bottom, WORD color);
void arena_draw_fighters(void);
void cursor_show(void);
extern WORD mouse_button;
void arena_draw_crowd_mood(int mood);
WORD timer_elapsed(WORD timer);
void sound_play(BYTE number);

static Fighter own_swordsman;
static int blows_that_landed;
static int crowd_cheering;
static int crowd_pleasure;
static int blows_turned_away;
static int crowd_noise;
static int crowd_protests;
static Fighter left_fighter;

/* 3:b82e - The fight, until one of the two stays on the ground. `opponent` is the gladiator or
 * animal on the left, which the computer controls. */
void arena_fight(BYTE opponent)
{
    WORD number;
    int over, left_pause, right_pause, right_turns, left_turns, left_begins, right_begins, right_x, left_x;

    left_turns = right_turns = 6;
    blows_turned_away = blows_that_landed = crowd_cheering = crowd_protests = left_pause = right_pause = left_begins = right_begins = over = 0;
    crowd_noise = 1;
    own_swordsman.strength = left_fighter.strength = 10;
    for (number = 0; number < own_swordsman.quality; number++)
        own_swordsman.strength += random_below(10);
    for (number = 0; number < left_fighter.quality; number++)
        left_fighter.strength += random_below(10);
    arena_draw_fighter_strength(1);
    arena_draw_fighter_strength(0);
    timer_start(1);
    crowd_pleasure = own_swordsman.quality + left_fighter.quality + 2;
    draw_frame(79, 10, 234, 20, menu_color);
    arena_draw_crowd_mood(crowd_pleasure);
    while (over == 0) {
        key_poll();
        keys_clear();
        if (own_swordsman.step == 0xff || left_fighter.step == 0xff)
            over = -1;
        if (right_pause <= 0) {
            right_pause = (4 - own_swordsman.quality) * 4;
            if (own_swordsman.movements[own_swordsman.step].flags & 1) {
                if (own_swordsman.strength > 0)
                    switch (arrows_held) {
                    default:
                        own_swordsman.step = 0;
                        break;
                    case 1:
                        if (own_swordsman.x < 290)
                            own_swordsman.step = 2;
                        break;
                    case 2:
                        if (own_swordsman.x > 30)
                            own_swordsman.step = 1;
                        break;
                    case 4:
                        own_swordsman.step = 5;
                        break;
                    case 6:
                        own_swordsman.step = 4;
                        break;
                    case 8:
                        if (own_swordsman.step == 0) {
                            own_swordsman.step = 7;
                            if (random_below(2))
                                own_swordsman.step = 6;
                        }
                        break;
                    case 10:
                        own_swordsman.step = 3;
                        break;
                    }
                else
                    own_swordsman.step = 9;
                own_swordsman.last_move = own_swordsman.step;
                right_begins = -1;
            }
        }
        right_pause--;
        right_turns--;
        if (left_pause <= 0) {
            left_pause = (4 - left_fighter.quality) * 2;
            if (left_fighter.movements[left_fighter.step].flags & 1) {
                arena_choose_move(opponent);
                left_begins = -1;
            }
        }
        left_pause--;
        left_turns--;
        if (over == 0) {
            timer0_start();
            if (right_begins) {
                right_x = own_swordsman.movements[own_swordsman.step].advance + own_swordsman.x;
                right_begins = 0;
            } else
                right_x = own_swordsman.x;
            if (left_begins) {
                left_x = left_fighter.movements[left_fighter.step].advance + left_fighter.x;
                left_begins = 0;
            } else
                left_x = left_fighter.x;
            if (left_x < right_x) {
                own_swordsman.x = right_x;
                left_fighter.x = left_x;
            } else if (random_below(2) == 0) {
                if (left_fighter.x < right_x)
                    own_swordsman.x = right_x;
            } else if (own_swordsman.x > left_x)
                left_fighter.x = left_x;
            arena_draw_fighters();
            if (right_turns == 0) {
                fighter_strike(&own_swordsman, &left_fighter);
                arena_draw_fighter_strength(0);
                own_swordsman.step = own_swordsman.movements[own_swordsman.step].next;
                right_begins = -1;
                right_turns = 6;
            }
            if (left_turns == 0) {
                fighter_strike(&left_fighter, &own_swordsman);
                arena_draw_fighter_strength(1);
                left_fighter.step = left_fighter.movements[left_fighter.step].next;
                left_begins = -1;
                left_turns = 6;
            }
            while (timer0_elapsed() < 4)
                ;
            if (timer_elapsed(1) > 216) {
                crowd_mood_change(-1);
                timer_start(1);
            }
            if ((own_swordsman.step == 0xff || left_fighter.step == 0xff)
                && (own_swordsman.step == 0 || own_swordsman.step == 0xff)
                && (left_fighter.step == 0 || left_fighter.step == 0xff))
                over = -1;
        }
    }
    keys_clear();
    sound_stop();
}

Gladiator gladiators[13] = {
    { "Flavius ", 1, 0, 0, 0, 1, 1, 0, 0 },
    { "Marcus ", 1, 0, 0, 0, 0, 0, 0, 0 },
    { "Brutus ", 1, 0, 0, 0, 0, 0, 0, 0 },
    { "Marius ", 1, 0, 0, 0, 2, 0, 0, 0 },
    { "Tillius ", 1, 0, 0, 0, 1, 1, 0, 0 },
    { "Cassius ", 1, 0, 0, 0, 2, 0, 0, 0 },
    { "Flaminius ", 1, 0, 0, 0, 1, 1, 0, 0 },
    { "Spartacus ", 1, 0, 0, 0, 3, 1, 0, 0 },
    { "Julius ", 1, 0, 0, 0, 0, 0, 0, 0 },
    { "Publius ", 1, 0, 0, 0, 2, 1, 0, 0 },
    { "Black Panther ", 0, 0, 0, 0, 4, 2, 0, 0 },
    { "Wild Lioness ", 0, 0, 0, 0, 4, 3, 0, 0 },
    { "Snow Leopard ", 0, 0, 0, 0, 4, 4, 0, 0 }
};
Rect thumb_up_area = { 79, 20, 156, 81 };
Rect thumb_down_area = { 157, 20, 234, 81 };
BYTE defeated_step_right[2] = { 14, 12 };
BYTE defeated_step_left[5] = { 14, 12, 6, 6, 6 };
MovementStep movements_right_0[16] = {
    { 0, 0, 0, 1 },
    { 0, 12, 1, 0 },
    { 15, 15, 1, 0 },
    { 0, 10, 2, 0 },
    { 0, 15, 2, 2 },
    { 0, 5, 6, 9 },
    { 0, 6, 7, 17 },
    { 0, 7, 8, 17 },
    { 0, 8, 5, 1 },
    { 0, 13, 9, 0 },
    { 0, 11, 3, 0 },
    { 0, 15, 4, 4 },
    { -16, 15, 0, 0 },
    { 0, 14, 10, 0 },
    { 0, 255, 11, 0 },
    { 0, 0, 0, 0 }
};
MovementStep movements_right_1[14] = {
    { 0, 0, 0, 1 },
    { 0, 11, 1, 0 },
    { 7, 13, 1, 0 },
    { 0, 10, 2, 0 },
    { 0, 13, 2, 2 },
    { 0, 5, 5, 9 },
    { 0, 6, 6, 17 },
    { 0, 7, 7, 17 },
    { 0, 8, 4, 1 },
    { 0, 12, 8, 0 },
    { 0, 13, 3, 4 },
    { -8, 13, 0, 0 },
    { 0, 255, 9, 0 },
    { 0, 0, 0, 0 }
};
MovementStep movements_left_0[16] = {
    { 0, 0, 0, 1 },
    { 0, 12, 1, 0 },
    { -15, 15, 1, 0 },
    { 0, 10, 2, 0 },
    { 0, 15, 2, 2 },
    { 0, 5, 6, 9 },
    { 0, 6, 7, 17 },
    { 0, 7, 8, 17 },
    { 0, 8, 5, 1 },
    { 0, 13, 9, 0 },
    { 0, 11, 3, 4 },
    { 0, 15, 4, 0 },
    { 16, 15, 0, 0 },
    { 0, 14, 10, 0 },
    { 0, 255, 11, 0 },
    { 0, 0, 0, 0 }
};
MovementStep movements_left_1[14] = {
    { 0, 0, 0, 1 },
    { 0, 11, 1, 0 },
    { -7, 13, 1, 0 },
    { 0, 10, 2, 0 },
    { 0, 13, 2, 2 },
    { 0, 5, 5, 9 },
    { 0, 6, 6, 17 },
    { 0, 7, 7, 17 },
    { 0, 8, 4, 1 },
    { 0, 12, 8, 0 },
    { 0, 13, 3, 4 },
    { 8, 13, 0, 0 },
    { 0, 255, 9, 0 },
    { 0, 0, 0, 0 }
};
MovementStep movements_left_2[8] = {
    { 0, 0, 0, 1 },
    { 0, 5, 1, 0 },
    { -20, 7, 1, 0 },
    { 0, 7, 2, 2 },
    { 0, 6, 3, 0 },
    { 20, 7, 0, 0 },
    { 0, 255, 4, 0 },
    { 0, 0, 0, 0 }
};
MovementStep *movements_right[2] = { movements_right_0, movements_right_1 };
MovementStep *movements_left[5] = { movements_left_0, movements_left_1, movements_left_2, movements_left_2, movements_left_2 };
BYTE careful_moves[10] = { 6, 6, 7, 7, 5, 5, 4, 3, 2, 2 };
BYTE mixed_moves[10] = { 6, 7, 5, 4, 3, 1, 2, 5, 4, 3 };
BYTE crowd_sounds[3] = { 7, 5, 6 };
BYTE arena_reaction = 0;

/* 3:bb6b - The crowd likes something (`change` is above 0) or not. After four reactions of the same
 * kind in a row it gets louder or quieter, and only then its sound starts again. */
void crowd_mood_change(int change)
{
    crowd_pleasure += change;
    if (crowd_pleasure < 0)
        crowd_pleasure = 0;
    else if (crowd_pleasure > 30)
        crowd_pleasure = 30;
    arena_draw_crowd_mood(crowd_pleasure);
    if (change > 0) {
        crowd_protests = 0;
        crowd_cheering++;
        if (crowd_cheering > 3) {
            crowd_cheering = 0;
            crowd_noise++;
            if (crowd_noise > 2)
                crowd_noise = 2;
            sound_play(crowd_sounds[crowd_noise]);
        }
    } else {
        crowd_cheering = 0;
        crowd_protests++;
        if (crowd_protests > 3) {
            crowd_protests = 0;
            crowd_noise--;
            if (crowd_noise < 0)
                crowd_noise = 0;
            sound_play(crowd_sounds[crowd_noise]);
        }
    }
}

/* 3:bbf8 - If the step of the attacker has a blow, look whether it reaches the other one. The guard
 * against this kind of blow stops it. The crowd likes both. */
void fighter_strike(Fighter *attacker, Fighter *defender)
{
    char blow;

    blow = attacker->movements[attacker->step].flags & 6;
    if (blow && abs(defender->x - attacker->x) < 20) {
        if ((((char)defender->movements[defender->step].flags & 24) >> 2) != blow) {
            blows_that_landed++;
            defender->strength -= attacker->quality + 1;
        } else
            blows_turned_away++;
        crowd_mood_change(1);
        timer_start(1);
    }
}

/* 3:bc7c - Choose the next movement of the computer's fighter. */
void arena_choose_move(BYTE gladiator)
{
    int close, near_enough;
    WORD number;

    near_enough = close = 0;
    if (left_fighter.strength <= 0)
        left_fighter.step = gladiators[gladiator].style == 4 ? 4 : 9;
    else {
        arena_reaction += left_fighter.quality + difficulty[2] + 5;
        if (arena_reaction >= 30) {
            arena_reaction = 0;
            if (left_fighter.x + 20 >= own_swordsman.x)
                close = -1;
            if (left_fighter.x + 36 >= own_swordsman.x && close == 0)
                near_enough = -1;
            switch (gladiators[gladiator].style) {
            case 0:
                if (close)
                    left_fighter.step = random_below(2) ? 3 : 4;
                else
                    left_fighter.step = 1;
                break;
            case 1:
                if (near_enough)
                    left_fighter.step = 1;
                else if (close)
                    left_fighter.step = careful_moves[random_below(10)];
                else
                    left_fighter.step = 2;
                break;
            case 2:
            case 3:
                if (close)
                    left_fighter.step = mixed_moves[random_below(10)];
                else if (near_enough)
                    left_fighter.step = 1;
                else {
                    number = random_below(4);
                    if (number >= 2) {
                        left_fighter.step = 6;
                        if (number == 3)
                            left_fighter.step = 7;
                    } else
                        left_fighter.step = 5;
                }
                break;
            case 4:
                if (left_fighter.strength > 5)
                    if (near_enough)
                        left_fighter.step = 1;
                    else
                        left_fighter.step = close ? 3 : 1;
                else if (left_fighter.x < 30)
                    left_fighter.step = 3;
                else
                    left_fighter.step = close ? 3 : 2;
                break;
            }
            if (gladiators[gladiator].style != 4) {
                if (left_fighter.step == 1 && left_fighter.x > 290)
                    left_fighter.step = 4;
                if (left_fighter.step == 2 && left_fighter.x < 30)
                    left_fighter.step = random_below(2) ? 6 : 5;
            } else if (left_fighter.step == 1 && left_fighter.x > 290 || left_fighter.step == 2 && left_fighter.x < 30)
                left_fighter.step = 3;
        }
    }
}

/* 3:be1a - What comes after the fight: the bout is counted, the player decides whether the loser
 * may live, and the dead are replaced. Nobody asks when one of the two was an animal: then the
 * loser is always dead. If both have collapsed, both are dead. The people want mercy if the fight
 * has made their mood more than twice as good. */
void arena_finish(BYTE player, BYTE opponent)
{
    int surprise, passed, down, right_won, player_dies, opponent_dies, up, mercy_wanted, left_won;

    mercy_wanted = passed = surprise = down = up = opponent_dies = player_dies = left_won = right_won = 0;
    if ((own_swordsman.quality + left_fighter.quality + 2) * 2 < crowd_pleasure)
        mercy_wanted = -1;
    if (own_swordsman.strength > 0) {
        gladiators[player].bouts_won++;
        right_won = -1;
        if (own_swordsman.quality < left_fighter.quality) {
            prestige_change(left_fighter.quality - own_swordsman.quality);
            surprise = -1;
        }
        prestige_change(3);
    } else
        gladiators[player].bouts_lost++;
    if (left_fighter.strength > 0) {
        gladiators[opponent].bouts_won++;
        left_won = -1;
        if (own_swordsman.quality > left_fighter.quality) {
            prestige_change(own_swordsman.quality - left_fighter.quality);
            surprise = -1;
        }
        if (gladiators[opponent].style == 4)
            player_dies = -1;
    } else {
        gladiators[opponent].bouts_lost++;
        if (gladiators[opponent].style == 4)
            opponent_dies = -1;
    }
    if (surprise)
        prestige_change(3);
    if (right_won == 0 && left_won == 0) {
        prestige_change(3);
        player_dies = opponent_dies = -1;
    } else if (opponent_dies == 0 && player_dies == 0) {
        while (passed == 0) {
            timer0_start();
            if (right_won) {
                left_fighter.step = left_fighter.defeated_step;
                if (own_swordsman.movements[own_swordsman.step].flags & 1)
                    own_swordsman.step = 1;
                own_swordsman.x += own_swordsman.movements[own_swordsman.step].advance;
            } else {
                own_swordsman.step = own_swordsman.defeated_step;
                if (left_fighter.movements[left_fighter.step].flags & 1)
                    left_fighter.step = 1;
                left_fighter.x += left_fighter.movements[left_fighter.step].advance;
            }
            arena_draw_fighters();
            while (timer0_elapsed() < 4)
                ;
            if (left_fighter.x > own_swordsman.x)
                passed = -1;
            own_swordsman.step = own_swordsman.movements[own_swordsman.step].next;
            left_fighter.step = left_fighter.movements[left_fighter.step].next;
        }
        sprite_draw(arena_sprites + 3, 79, 20);
        arena_draw_crowd_mood(crowd_pleasure);
        if (mouse_present)
            cursor_show();
        message_show("Thumbs Up or Down?");
        while (up == 0 && down == 0) {
            if (mouse_present) {
                mouse_poll();
                cursor_move(mouse_position.x, mouse_position.y);
                if (mouse_button) {
                    if (rect_contains(mouse_position.x, mouse_position.y, &thumb_up_area))
                        up = -1;
                    if (rect_contains(mouse_position.x, mouse_position.y, &thumb_down_area))
                        down = -1;
                }
            }
            if (arrows_held == 8)
                up = -1;
            else if (arrows_held == 4)
                down = -1;
        }
        keys_clear();
        if (down) {
            if (right_won) {
                opponent_dies = -1;
                own_swordsman.step = 8;
                left_fighter.step = left_fighter.defeated_step;
            } else if (left_won) {
                player_dies = -1;
                left_fighter.step = 8;
                own_swordsman.step = own_swordsman.defeated_step;
            }
            arena_draw_fighters();
            if (mercy_wanted) {
                crowd_mood_change(-5);
                prestige_change(-5);
            } else {
                crowd_mood_change(5);
                prestige_change(5);
            }
        } else if (mercy_wanted) {
            crowd_mood_change(5);
            prestige_change(5);
        } else {
            crowd_mood_change(-5);
            prestige_change(-5);
        }
    }
    if (opponent_dies)
        gladiator_replace(opponent);
    if (player_dies)
        gladiator_replace(player);
}

/* 3:c129 - A dead gladiator's place is taken by a new one of the same name. */
void gladiator_replace(WORD gladiator)
{
    gladiators[gladiator].bouts_lost = 0;
    gladiators[gladiator].bouts_won = 0;
    gladiators[gladiator].number++;
    if (gladiators[gladiator].style != STYLE_ANIMAL) {
        gladiators[gladiator].weapon = random_below(WEAPON_COUNT);
        gladiators[gladiator].style = random_below(STYLE_COUNT);
    }
    gladiators[gladiator].status = GLADIATOR_AVAILABLE;
}

/* 3:c179 - How much the crowd likes the fight, from 0 to 30. The bar can be 145 pixels long, but
 * the frame has only room for 139, so the end is cleared again. */
void arena_draw_crowd_mood(int mood)
{
    int length;

    length = mood * 145 / 30;
    if (length < 0)
        length = 0;
    else if (length > 145)
        length = 145;
    draw_color = COLOR_WHITE;
    draw_filled(82, 13, length + 82, 17);
    draw_color = menu_color;
    draw_filled(length + 82, 13, 221, 17);
}

/* 3:c1d4 - The one on the right is in front, unless the other one lies on the ground. */
void arena_draw_fighters(void)
{
    BYTE right_picture, left_picture;

    draw_to_hidden_screen();
    surface_draw(&draw_target, &arena_corner, &backgrounds[4]);
    right_picture = own_swordsman.movements[own_swordsman.step].picture;
    left_picture = left_fighter.movements[left_fighter.step].picture;
    if (left_fighter.step != left_fighter.defeated_step) {
        sprite_draw(fighter_sprites[1] + left_picture, left_fighter.x, left_fighter.y);
        sprite_draw(fighter_sprites[0] + right_picture, own_swordsman.x, own_swordsman.y);
    } else {
        sprite_draw(fighter_sprites[0] + right_picture, own_swordsman.x, own_swordsman.y);
        sprite_draw(fighter_sprites[1] + left_picture, left_fighter.x, left_fighter.y);
    }
    draw_to_visible_screen();
    screen_show_area(0, 126, 319, 185);
}

/* 3:c28f */
void arena_draw_fighter_strength(int on_the_right)
{
    int strength;

    draw_color = COLOR_GRAY;
    strength = on_the_right == 0 ? left_fighter.strength : own_swordsman.strength;
    arena_draw_strength(strength, on_the_right);
}

/* 3:c2b8 - Put two gladiators into the arena, facing each other. */
void arena_place_fighters(BYTE right, BYTE left)
{
    own_swordsman.quality = gladiators[right].quality;
    left_fighter.quality = gladiators[left].quality;
    own_swordsman.step = left_fighter.step = 0;
    own_swordsman.movements = movements_right[gladiators[right].weapon];
    left_fighter.movements = movements_left[gladiators[left].weapon];
    own_swordsman.defeated_step = defeated_step_right[gladiators[right].weapon];
    left_fighter.defeated_step = defeated_step_left[gladiators[left].weapon];
    own_swordsman.x = 192;
    left_fighter.x = 127;
    own_swordsman.y = left_fighter.y = 175;
}

/* 3:c332 - A bar at the lower edge of the screen that gets shorter towards its corner. 50 is full. */
void arena_draw_strength(int strength, WORD on_the_right)
{
    WORD lost;
    int length;

    lost = 8;
    if (graphics_display == 2)
        lost = 54;
    strength = strength < 0 ? 0 : strength;
    length = strength * 128 / 50;
    draw_color = COLOR_RED;
    if (on_the_right == 0) {
        draw_filled(0, 188, length, 193);
        draw_color = lost;
        draw_filled(length, 188, 128, 193);
    } else {
        draw_filled(319, 188, 319 - length, 193);
        draw_color = lost;
        draw_filled(319 - length, 188, 191, 193);
    }
}
