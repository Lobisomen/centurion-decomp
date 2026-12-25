/* Naval battle: missiles, fire and collisions */
#include "game.h"

extern Point missile_positions[4];
extern Sprite *missile_sprites;
extern char long_shot_state[2];
extern char missile_heading[4];
extern WORD ramming_ship;
extern Point missile_fraction[4];
extern char *ship_circle_y;
int ships_touch(void);
extern char ship_bearing[2];
extern char *ship_circle_x;
extern char *ship_circle_radius;
extern int close_shot_steps[2];
extern BYTE ship_type[2];
extern char ship_speed_setting[2];
extern char *ship_bow_x;
extern Point battle_place;
extern WORD ship_men[2];
extern Rect ship_bounds[2];
extern Point ship_positions[2];
extern WORD ship_distance;
extern char ship_heading[2];
extern char ship_speed[2];
extern char *ship_bow_y;
int circles_touch(Circle *a, Circle *b);
extern BYTE ship_boards[2];
int heading_dy(WORD);
extern BYTE ship_burning[2];
int ship_contains(int x, int y, WORD ship);
extern Sprite *ship_sprites[2];
extern int long_shot_steps[2];
void missile_move(WORD missile, int distance);
extern BYTE difficulty[4];
extern char close_shot_state[2];
int close_shot_hits(WORD);
void sprite_draw(Sprite *sprite, int x, int y);
void timer_start(WORD timer);
extern char ship_condition[2];
WORD timer_elapsed(WORD);
WORD random_below(WORD);
int subtract_floored(int value, int amount, int minimum);
int rect_intersect(Rect *, Rect *, Rect *);
extern BYTE ship_hit_chance[4][3];
int rect_contains(int x, int y, Rect *rect);
int circle_contains(int, int, Circle *);
int heading_dx(WORD heading);

char long_shot_frame[2] = { 0, 0 };
BYTE long_shot_damage[2][4] = { { 8, 6, 4, 2 }, { 4, 6, 8, 10 } };
BYTE close_shot_chance[2][4] = { { 55, 50, 45, 40 }, { 45, 50, 55, 60 } };
char long_shot_lead[16] = { -4, -8, -16, -32, 0, 32, 16, 8, 4, 8, 16, 32, 0, -32, -16, -8 };
char fire_frame[2] = { 0, 0 };
BYTE heading_circles[16] = { 0, 5, 10, 15, 20, 25, 30, 35, 40, 45, 50, 55, 60, 65, 70, 75 };
BYTE type_circles[3] = { 0, 80, 160 };
char close_shot_circle_x[16] = { 0, 7, 8, 13, 13, 13, 13, 7, 0, -7, -8, -13, -13, -13, -13, -7 };
char close_shot_circle_y[16] = { -13, -13, -13, -7, 0, 7, 8, 13, 13, 13, 13, 7, 0, -7, -8, -13 };
BYTE close_shot_circle_radius[16] = { 5, 7, 7, 7, 5, 7, 7, 7, 5, 7, 7, 7, 5, 7, 7, 7 };

/* 5:c870 - Shoot straight ahead, at most once in 2 seconds. The flight is made shorter or longer
 * than the distance to the other ship, depending on where that one is heading and whether it is
 * fast. */
void ship_fire_long(WORD ship)
{
    WORD timer = ship * 8 + 5;
    int shorter, lead;

    if (long_shot_state[ship] == 0 && close_shot_state[ship] == 0 && timer_elapsed(timer) > 144) {
        timer_start(timer);
        long_shot_state[ship] = 0xff;
        missile_heading[ship] = ship_heading[ship];
        missile_positions[ship] = ship_positions[ship];
        missile_fraction[ship] = battle_place;
        long_shot_frame[ship] = 0;
        long_shot_steps[ship] = ship_distance;
        lead = long_shot_lead[abs(ship_heading[ship] - ship_heading[ship ^ 1])];
        if (lead)
            shorter = (int)ship_distance / lead;
        else
            shorter = 0;
        if (ship_speed[ship ^ 1] < 4)
            shorter /= 2;
        long_shot_steps[ship] = subtract_floored(ship_distance, shorter, 90);
    }
}

/* 5:c955 - Shoot at the other ship if it is near and nothing else is in the air. The missiles fly
 * to just before the target. */
void ship_fire_close(WORD ship)
{
    if (close_shot_state[ship] == 0 && long_shot_state[ship] == 0 && ship_distance < 90 && ship_men[ship]) {
        close_shot_state[ship] = 0xff;
        missile_heading[ship + 2] = ship_bearing[ship];
        missile_positions[ship + 2] = ship_positions[ship];
        missile_fraction[ship + 2] = battle_place;
        close_shot_steps[ship] = subtract_floored(ship_distance, 10, 7);
    }
}

/* 5:c9cd - Move the close shot of a ship by 6 pixels, when it is time. At the end of its flight it
 * can hit up to 10 men. */
void close_shot_fly(WORD ship)
{
    WORD timer, other, chance, killed, number;
    int way;

    timer = ship * 8 + 1;
    if (close_shot_state[ship] && timer_elapsed(timer) > 8) {
        if (close_shot_steps[ship] <= 0)
            close_shot_state[ship] = 0;
        else {
            close_shot_steps[ship] -= 6;
            way = heading_dx(missile_heading[ship + 2]) * 6;
            way += missile_fraction[ship + 2].x;
            missile_fraction[ship + 2].x = way & 255;
            missile_positions[ship + 2].x += way / 256;
            if (way < 0)
                missile_fraction[ship + 2].x = -missile_fraction[ship + 2].x;
            way = heading_dy(missile_heading[ship + 2]) * 6;
            way += missile_fraction[ship + 2].y;
            missile_fraction[ship + 2].y = way & 255;
            missile_positions[ship + 2].y += way / 256;
            if (way < 0)
                missile_fraction[ship + 2].y = -missile_fraction[ship + 2].y;
            if (close_shot_steps[ship] <= 0) {
                other = ship ^ 1;
                if (close_shot_hits(other)) {
                    chance = other == 0 ? close_shot_chance[0][difficulty[3]] : close_shot_chance[1][difficulty[3]];
                    for (number = killed = 0; number < 10; number++)
                        if (random_below(100) < chance)
                            killed++;
                    if (ship_men[other] > killed)
                        ship_men[other] -= killed;
                    else
                        ship_men[other] = 0;
                }
            }
            if (missile_positions[ship + 2].x <= 0 || missile_positions[ship + 2].x >= 319 || missile_positions[ship + 2].y <= 0 || missile_positions[ship + 2].y >= 185)
                close_shot_state[ship] = 0;
        }
        timer_start(timer);
    }
}

/* 5:cb3b - Move the long shot of a ship by 15 pixels, when it is time. It can only hit at the end
 * of its flight. Then it sets the other ship on fire. */
void long_shot_fly(WORD ship)
{
    WORD timer, other, distance, number;
    int hit;
    char damage;

    timer = ship * 8 + 1;
    hit = 0;
    if (long_shot_state[ship] && timer_elapsed(timer) > 6) {
        if (long_shot_state[ship] == 1) {
            long_shot_frame[ship]++;
            if ((char)long_shot_frame[ship] > 57)
                long_shot_state[ship] = 0;
        } else {
            long_shot_frame[ship] ^= 16;
            long_shot_steps[ship] -= 15;
            if (long_shot_steps[ship] > 0) {
                missile_move(ship, 15);
                if (missile_positions[ship].x <= 0 || missile_positions[ship].x >= 319 || missile_positions[ship].y <= 0 || missile_positions[ship].y >= 185)
                    long_shot_state[ship] = 0;
            } else {
                distance = long_shot_steps[ship] + 15;
                other = ship ^ 1;
                for (number = 0; number < distance; number++) {
                    missile_move(ship, 1);
                    if (ship_contains(missile_positions[ship].x, missile_positions[ship].y, other)) {
                        hit = -1;
                        break;
                    }
                }
                if (hit) {
                    damage = other == 0 ? long_shot_damage[0][difficulty[3]] : long_shot_damage[1][difficulty[3]];
                    ship_condition[other] -= damage;
                    ship_men[other] = subtract_floored(ship_men[other], random_below(damage * 2), 0);
                    ship_burning[other] = random_below(50) + 10;
                    long_shot_state[ship] = 0;
                } else {
                    long_shot_state[ship] = 1;
                    long_shot_frame[ship] = 51;
                }
            }
        }
        timer_start(timer);
    }
}

/* 5:cc77 */
void missile_move(WORD missile, int distance)
{
    int moved;

    moved = heading_dx(missile_heading[missile]) * distance;
    moved += missile_fraction[missile].x;
    missile_fraction[missile].x = moved & 0xff;
    missile_positions[missile].x += moved / 256;
    if (moved < 0)
        missile_fraction[missile].x = -missile_fraction[missile].x;
    moved = heading_dy(missile_heading[missile]) * distance;
    moved += missile_fraction[missile].y;
    missile_fraction[missile].y = moved & 0xff;
    missile_positions[missile].y += moved / 256;
    if (moved < 0)
        missile_fraction[missile].y = -missile_fraction[missile].y;
}

/* 5:cd08 - Draw what a ship has fired. */
void missiles_draw(WORD ship)
{
    char frame;

    if (long_shot_state[ship]) {
        frame = long_shot_frame[ship];
        if (long_shot_state[ship] != 1)
            frame += missile_heading[ship];
        sprite_draw(missile_sprites + frame, missile_positions[ship].x, missile_positions[ship].y);
    }
    if (close_shot_state[ship])
        sprite_draw(missile_sprites + (char)(missile_heading[ship + 2] + 32), missile_positions[ship + 2].x, missile_positions[ship + 2].y);
}

/* 5:cd75 - A burning ship loses one point of its condition every 16 pictures. */
void ship_burn(WORD ship)
{
    ship_burning[ship]--;
    if ((ship_burning[ship] & 15) == 0)
        ship_condition[ship]--;
    if (++fire_frame[ship] >= 3)
        fire_frame[ship] = 0;
    sprite_draw(missile_sprites + (char)(fire_frame[ship] + 48), ship_positions[ship].x, ship_positions[ship].y);
}

/* 5:cdc0 - Damage when the ships collide: more for a fast and a large ship, half as much from
 * straight ahead or behind. If they meet head-on, both are damaged. Returns a flag for each ship
 * that has rammed the other, 1 << ship. Slow ships can do less than no damage. The original does
 * not expect that: the number repairs the other ship, or, if it was to be halved, sinks it. */
WORD ships_ram(void)
{
    WORD other, result;
    char angle;
    BYTE damage, row;

    result = 0;
    if (ships_touch()) {
        angle = ship_heading[ramming_ship] - ship_heading[other = ramming_ship ^ 1];
        angle = abs(angle);
        row = ship_type[ramming_ship];
        row += ramming_ship == 1 ? difficulty[3] * 3 : 6;
        damage = random_below(16) + ship_hit_chance[0][row] * ship_speed_setting[ramming_ship] - 8;
        if (angle <= 2 || angle >= 14)
            damage >>= 1;
        ship_condition[other] -= damage;
        ship_men[other] = subtract_floored(ship_men[other], random_below(damage), 0);
        result = ship_boards[ramming_ship];
        if (angle >= 6 && angle <= 10) {
            ship_condition[ramming_ship] -= damage;
            ship_men[ramming_ship] = subtract_floored(ship_men[ramming_ship], random_below(damage), 0);
            result |= ship_boards[other];
        }
    }
    return result;
}

/* 5:cea8 */
int ships_touch(void)
{
    WORD enemy_index, enemy_part, part, index, enemy_first;
    int place_x, place_y, enemy_x, enemy_y;
    Circle circle, enemy_circle;
    Rect common;

    if (rect_intersect(&ship_bounds[1], &ship_bounds[0], &common)) {
        place_x = ship_positions[1].x;
        place_y = ship_positions[1].y;
        enemy_x = ship_positions[0].x;
        enemy_y = ship_positions[0].y;
        index = heading_circles[ship_heading[1]] + type_circles[ship_type[1]];
        enemy_first = heading_circles[ship_heading[0]] + type_circles[ship_type[0]];
        for (part = 0; part < 5; part++) {
            circle.x = ship_circle_x[index] + place_x;
            circle.y = ship_circle_y[index] + place_y;
            circle.radius = ship_circle_radius[index];
            index++;
            enemy_index = enemy_first;
            for (enemy_part = 0; enemy_part < 5; enemy_part++) {
                enemy_circle.x = ship_circle_x[enemy_index] + enemy_x;
                enemy_circle.y = ship_circle_y[enemy_index] + enemy_y;
                enemy_circle.radius = ship_circle_radius[enemy_index];
                enemy_index++;
                if (circles_touch(&circle, &enemy_circle))
                    return -1;
            }
        }
    }
    return 0;
}

/* 5:cfa9 */
void ship_update_bounds(int ship)
{
    struct {                    /* a guess: the original has some record of two bytes here */
        BYTE width, height;
    } size;

    ship_bounds[ship].left = ship_positions[ship].x - ship_sprites[ship][ship_heading[ship]].hotspot_x;
    ship_bounds[ship].right = ship_bounds[ship].left + ship_sprites[ship][ship_heading[ship]].width;
    ship_bounds[ship].top = ship_positions[ship].y - ship_sprites[ship][ship_heading[ship]].hotspot_y;
    size.height = ship_sprites[ship][ship_heading[ship]].height;
    ship_bounds[ship].bottom = ship_bounds[ship].top + size.height;
}

/* 5:d007 - Which of the two ships rams the other? The one that did it last has the advantage. */
void ships_find_rammer(void)
{
    WORD other;

    other = ramming_ship ^ 1;
    if (ship_contains(ship_bow_x[ship_type[ramming_ship] * 16 + ship_heading[ramming_ship]] + ship_positions[ramming_ship].x,
                      ship_positions[ramming_ship].y + ship_bow_y[ship_type[ramming_ship] * 16 + ship_heading[ramming_ship]], other) == 0
        && ship_contains(ship_bow_x[ship_type[other] * 16 + ship_heading[other]] + ship_positions[other].x,
                         ship_positions[other].y + ship_bow_y[ship_type[other] * 16 + ship_heading[other]], ramming_ship))
        ramming_ship = other;
}

/* 5:d09a */
int ship_contains(int x, int y, WORD ship)
{
    int part, ship_x, ship_y;
    WORD index;
    Circle circle;

    if (rect_contains(x, y, &ship_bounds[ship])) {
        ship_x = ship_positions[ship].x;
        ship_y = ship_positions[ship].y;
        index = heading_circles[ship_heading[ship]] + type_circles[ship_type[ship]];
        for (part = 0; part < 5; part++) {
            circle.x = ship_circle_x[index] + ship_x;
            circle.y = ship_circle_y[index] + ship_y;
            circle.radius = ship_circle_radius[index];
            index++;
            if (circle_contains(x, y, &circle))
                return -1;
        }
    }
    return 0;
}

/* 5:d145 - Has the close shot of the other ship hit this one? */
int close_shot_hits(WORD target)
{
    WORD other, index, part;
    char heading;
    int ship_x, ship_y;
    Circle shot, circle;
    Rect picture, common;
    Sprite *sprite;

    other = target ^ 1;
    heading = missile_heading[other + 2];
    sprite = &missile_sprites[heading + 32];
    picture.left = missile_positions[other + 2].x - sprite->hotspot_x;
    picture.right = sprite->width + picture.left;
    picture.top = missile_positions[other + 2].y - sprite->hotspot_y;
    picture.bottom = sprite->height + picture.top;
    if (rect_intersect(&ship_bounds[target], &picture, &common)) {
        shot.x = close_shot_circle_x[heading] + missile_positions[other + 2].x;
        shot.y = close_shot_circle_y[heading] + missile_positions[other + 2].y;
        shot.radius = close_shot_circle_radius[heading];
        ship_x = ship_positions[target].x;
        ship_y = ship_positions[target].y;
        index = heading_circles[ship_heading[target]] + type_circles[ship_type[target]];
        for (part = 0; part < 5; part++) {
            circle.x = ship_circle_x[index] + ship_x;
            circle.y = ship_circle_y[index] + ship_y;
            circle.radius = ship_circle_radius[index];
            index++;
            if (circles_touch(&shot, &circle))
                return -1;
        }
    }
    return 0;
}
