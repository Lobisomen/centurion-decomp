/* Naval battle: directions and distances */
#include "game.h"

void text_draw_number_right(long, int, int);
extern WORD menu_color;
extern WORD ship_distance;
extern WORD draw_color;
extern WORD text_color;
void text_draw_number(long, int, int);
extern char ship_condition[2];
extern DrawTarget draw_target;
void text_draw_centered(char *text, int x, int y);
extern WORD ship_men[2];
extern BYTE speed_name_time;
extern DrawTarget visible_screen;
void draw_filled(int, int, int, int);
extern char ship_speed_setting[2];
WORD square_root(DWORD value, WORD *steps);
extern DrawTarget hidden_screen;

char *ship_speed_names[5] = { "STOPPED", "CRUISING SPEED", "BATTLE SPEED", "ATTACK SPEED", "RAMMING SPEED" };
int heading_steps_x[16] = { 0, 98, 181, 237, 256, 237, 181, 98, 0, -98, -181, -237, -256, -237, -181, -98 };
int heading_steps_y[16] = { -256, -237, -181, -98, 0, 98, 181, 237, 256, 237, 181, 98, 0, -98, -181, -237 };

/* 5:c502 - Movement to the right per step, times 256. heading: 0 to 15. */
int heading_dx(WORD heading)
{
    return heading_steps_x[heading];
}

/* 5:c512 - Movement down the screen per step, times 256 (minus the cosine). The original keeps a
 * second table; it is the first one turned by 270 degrees. */
int heading_dy(WORD heading)
{
    return heading_steps_y[heading];
}

/* 5:c522 */
WORD distance_between(int x1, int y1, int x2, int y2)
{
    WORD steps = 0;
    long square;

    square = (long)abs(x1 - x2) * abs(x1 - x2) + (long)abs(y1 - y2) * abs(y1 - y2);
    return square ? square_root(square, &steps) : 0;
}

/* 5:c582 - Square root of a number above 0, rounded to the nearest. Newton's method, starting from
 * a distance that is common on the screen. Adds the number of steps taken to `steps`, which nobody
 * uses. */
WORD square_root(DWORD value, WORD *steps)
{
    DWORD next_error, next, root, error;

    root = 140;
    error = abs((value - 19600));
    do {
        next = (value / root + root) / 2;
        next_error = abs((value - next * next));
        if (next_error == error)
            break;
        root = next;
        error = next_error;
        ++*steps;
    } while (*steps != 20);
    next = root + 1;
    if (abs((value - next * next)) < error)
        root = next;
    else {
        next = root - 1;
        if (abs((value - next * next)) < error)
            root = next;
    }
    return root;
}

/* 5:c66b - The heading that leads from one point to another. Tries all of them and takes the one
 * that ends nearest to the target, after the distance between the ships or, if they are far apart,
 * a quarter of it. */
BYTE heading_to(Point *from, Point *to)
{
    char heading;
    BYTE best_heading;
    int distance, dx, dy;
    DWORD best = 150000, square;

    if (ship_distance > 100)
        distance = ship_distance >> 2;
    else
        distance = ship_distance;
    for (heading = 0; heading < 16; heading++) {
        dx = heading_dx(heading) * distance / 256;
        dy = heading_dy(heading) * distance / 256;
        square = (long)abs(to->x - from->x - dx) * abs(to->x - from->x - dx)
            + (long)abs(to->y - from->y - dy) * abs(to->y - from->y - dy);
        if (square < best) {
            best_heading = heading;
            best = square;
        }
    }
    return best_heading;
}

/* 5:c745 - The condition of both ships, and between them the men on board. After a change of the
 * speed, its name is shown instead for some time. */
void naval_draw_status(void)
{
    int length;

    visible_screen.clip.bottom = hidden_screen.clip.bottom = draw_target.clip.bottom = 199;
    if (ship_condition[0] <= 0) {
        ship_condition[0] = 0;
        ship_men[0] = 0;
    }
    length = ship_condition[0] * 115 / 60;
    draw_color = COLOR_RED;
    draw_filled(0, 190, length, 196);
    draw_color = menu_color;
    draw_filled(length, 190, 115, 196);
    if (ship_condition[1] <= 0) {
        ship_condition[1] = 0;
        ship_men[1] = 0;
    }
    length = ship_condition[1] * 115 / 60;
    draw_color = COLOR_RED;
    draw_filled(319, 190, 319 - length, 196);
    draw_color = menu_color;
    draw_filled(319 - length, 190, 204, 196);
    draw_filled(119, 193, 199, 199);
    text_color = COLOR_BLACK;
    if (speed_name_time == 0) {
        text_draw_centered("MEN", 159, 193);
        text_draw_number(ship_men[1], 174, 193);
        text_draw_number_right(ship_men[0], 144, 193);
    } else {
        speed_name_time--;
        text_draw_centered(ship_speed_names[(char)ship_speed_setting[1]], 159, 193);
    }
    visible_screen.clip.bottom = hidden_screen.clip.bottom = draw_target.clip.bottom = 185;
}
