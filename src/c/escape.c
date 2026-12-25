/* Naval battle: staying in the sea, and escaping from it */
#include "game.h"

extern Point ship_positions[2];
extern char ship_heading[2];
extern Point ship_fraction[2];
extern Point missile_fraction[4];
int same_sign(int a, int b);
WORD ship_escapes(WORD ship, WORD axis, int correction);
int ship_correction_y(WORD ship);
int ship_correction_x(WORD ship);

/* 5:d26c - The sea goes on beyond the edge of the screen. When a ship leaves, it is put back and
 * everything else is moved by the same distance: the other ship with its next step, and the
 * missiles in flight. Returns flags for ships that escape because the two are too far apart. */
WORD ships_keep_in_sea(void)
{
    WORD escapes;
    int roman, enemy, shift;

    roman = ship_correction_y(1);
    escapes = 0;
    enemy = ship_correction_y(0);
    if (roman && enemy)
        if (same_sign(roman, enemy)) {
            if (enemy < roman)
                enemy = 0;
            else
                roman = 0;
        } else {
            escapes = ship_escapes(1, 1, roman);
            escapes |= ship_escapes(0, 1, enemy);
        }
    ship_positions[1].y += roman;
    roman <<= 8;
    ship_fraction[0].y += roman;
    ship_positions[0].y += enemy;
    enemy <<= 8;
    ship_fraction[1].y += enemy;
    shift = enemy + roman;
    missile_fraction[1].y += shift;
    missile_fraction[0].y += shift;
    missile_fraction[3].y += shift;
    missile_fraction[2].y += shift;
    roman = ship_correction_x(1);
    enemy = ship_correction_x(0);
    if (roman && enemy)
        if (same_sign(roman, enemy)) {
            if (enemy < roman)
                enemy = 0;
            else
                roman = 0;
        } else {
            escapes |= ship_escapes(1, 0, roman);
            escapes |= ship_escapes(0, 0, enemy);
        }
    ship_positions[1].x += roman;
    shift = roman << 8;
    ship_fraction[0].x += shift;
    ship_positions[0].x += enemy;
    ship_fraction[1].x += enemy << 8;
    shift += enemy << 8;
    missile_fraction[1].x += shift;
    missile_fraction[0].x += shift;
    missile_fraction[3].x += shift;
    missile_fraction[2].x += shift;
    return escapes;
}

BYTE escape_flags[2] = { 8, 4 };
char outwards_after[2] = { 4, 8 };
char outwards_before[2] = { 12, 0 };

/* 5:d367 - When both ships are pushed back from opposite edges, does this one try to leave? It does
 * if it is heading for the edge, up to 67.5 degrees either way. Returns a flag for the ship, or 0. */
WORD ship_escapes(WORD ship, WORD axis, int correction)
{
    int outwards, turn;

    if (correction < 0)
        outwards = outwards_after[axis];
    else
        outwards = outwards_before[axis];
    turn = abs(outwards - ship_heading[ship]);
    return turn >= 4 && turn <= 12 ? 0 : escape_flags[ship];
}

/* 5:d3b7 */
int ship_correction_y(int ship)
{
    int correction = 0;

    if (ship_positions[ship].y < 15)
        correction = 15 - ship_positions[ship].y;
    else if (ship_positions[ship].y > 170)
        correction = 170 - ship_positions[ship].y;
    return correction;
}

/* 5:d3e9 */
int ship_correction_x(int ship)
{
    int correction = 0;

    if (ship_positions[ship].x < 15)
        correction = 15 - ship_positions[ship].x;
    else if (ship_positions[ship].x > 304)
        correction = 304 - ship_positions[ship].x;
    return correction;
}
