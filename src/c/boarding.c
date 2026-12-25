/* Naval battle: boarding the other ship */
#include "game.h"

extern BYTE speed_name_time;
extern char ship_courage[2];
extern Font normal_font;
extern char ship_bearing[2];
void message_show(char *text);
extern WORD draw_color;
extern char ship_condition[2];
extern WORD losses_delay;
extern char ship_oar_frame[2];
void timer_start(WORD timer);
int ship_contains(int x, int y, WORD ship);
WORD boarding_losses(WORD ship, BYTE percent);
WORD timer_elapsed(WORD timer);
void draw_filled(int x1, int y1, int x2, int y2);
void naval_draw_status(void);
BYTE screen_flip_end(void);
WORD random_below(WORD limit);
void screen_save_scene(void);
void sprite_draw(Sprite *sprite, int x, int y);
void ship_draw(WORD ship);
extern Font font;
void timer0_wait(WORD ticks);
void keys_clear(void);
extern char file_buffer[1024];
BYTE screen_flip(void);
extern char ship_heading[2];
extern Sprite *missile_sprites;
extern WORD ship_men[2];
int subtract_floored(int value, int amount, int minimum);
extern Font small_font;
extern BYTE ship_type[2];
extern Point ship_positions[2];
extern BYTE ramp_time[2];
extern Sprite *smoke_sprites;

BYTE ship_boards[2] = { 1, 2 };
BYTE ramp_direction[2][16] = {
    { 7, 7, 0, 0, 1, 1, 2, 2, 3, 3, 4, 4, 5, 5, 6, 6 },
    { 1, 2, 2, 3, 3, 4, 4, 5, 5, 6, 6, 7, 7, 0, 0, 1 }
};
RampPlaces ramp_places[2] = {
    { {
            { -2, 2, 6, 9, 12, 13, 11, 6, 2, -2, -6, -9, -12, -13, -10, -5 },
            { -2, 3, 8, 11, 15, 14, 12, 6, 2, -1, -8, -8, -15, -15, -12, -6 },
            { -3, 2, 7, 10, 14, 15, 10, 6, 3, -1, -8, -9, -14, -14, -11, -9 }
        }, {
            { -10, -12, -10, -8, -2, 2, 6, 8, 12, 13, 11, 6, 2, -1, -6, -8 },
            { -14, -14, -12, -8, -2, 2, 8, 8, 15, 11, 12, 6, 2, -2, -8, -9 },
            { -13, -14, -11, -7, -3, 1, 6, 8, 14, 12, 12, 7, 3, -2, -8, -11 }
        } },
    { {
            { 2, 7, 10, 12, 12, 10, 8, 1, -2, -7, -10, -11, -12, -12, -7, -1 },
            { 2, 8, 12, 14, 15, 12, 9, 1, -2, -6, -12, -11, -15, -14, -9, -1 },
            { 3, 8, 11, 12, 14, 12, 7, 0, -3, -7, -12, -11, -14, -12, -8, -3 }
        }, {
            { -10, -11, -7, -4, 2, 6, 10, 11, 12, 11, 8, 2, -2, -7, -10, -10 },
            { -14, -13, -9, -3, 2, 7, 12, 11, 15, 10, 9, 1, -2, -7, -12, -11 },
            { -13, -11, -8, -1, 3, 7, 10, 11, 14, 12, 9, 2, -3, -8, -12, -14 }
        } }
};
char ramp_end_x[8] = { 0, 10, 16, 10, 0, -10, -16, -10 };
char ramp_end_y[8] = { -14, -10, 0, 10, 14, 10, 0, -10 };
char *boarding_words[8] = {
    "Your sailors cheer lustily as they swing\nacross and board the enemy flagship.\n",
    "The enemy swarms across the gangplanks.\n",
    "the last of your men are thrown overboard,\nand the scurrilous enemy scuttles your flagship.",
    "your axemen chop gaping holes in the enemy\nvessel, allowing Neptune to claim the hulk.",
    "they are each too damaged to stay afloat,\nand the two flagships sink together, bound\neternally in Neptune's playground.",
    0, "After fierce combat aboard both ships,\n", 0
};

/* 5:bb0e - Draw the boarding ramp on the side where the other ship is. Returns the ship's number in
 * ship_boards if the ramp reaches the other one, otherwise 0. With the other ship exactly ahead or
 * astern, the ramp is pulled in at once. */
WORD ship_lower_ramp(WORD ship)
{
    int angle, place, x, y, reached;
    char heading;
    BYTE picture;

    picture = 255;
    reached = 0;
    if (ramp_time[ship]) {
        ramp_time[ship]--;
        heading = ship_heading[ship];
        place = heading + ship_type[ship] * 16;
        angle = heading - ship_bearing[ship] & 15;
        if (angle > 0 && angle < 8) {
            picture = ramp_direction[0][heading] + 58;
            x = ramp_places[0].x[0][place];
            y = ramp_places[0].y[0][place];
        }
        if (angle > 8) {
            picture = ramp_direction[1][heading] + 58;
            x = ramp_places[1].x[0][place];
            y = ramp_places[1].y[0][place];
        }
        if (picture != 255) {
            x += ship_positions[ship].x;
            sprite_draw(missile_sprites + picture, x, y += ship_positions[ship].y);
            x += ramp_end_x[(BYTE)(picture - 58)];
            y += ramp_end_y[(BYTE)(picture - 58)];
            reached = ship_contains(x, y, ship ^ 1);
        } else
            ramp_time[ship] = 0;
    }
    if (reached)
        return ship_boards[ship];
    return 0;
}

/* 5:bc12 - The men of the two ships fight until one side has none left. Then a message tells the
 * result. The men on a ship that was attacked get more courage. The fight is shown for at least 20
 * pictures, even if it is decided earlier. For `attackers` see has_attacked. The fleets do not
 * matter here. */
void ships_fight(BYTE roman_fleet, BYTE enemy_fleet, WORD attackers)
{
    BYTE pictures = 20;
    WORD romans, enemies, picture;
    int x, y, roman_y;

    keys_clear();
    speed_name_time = 0;
    timer0_wait(36);
    if (attackers & 2)
        ship_courage[0] += 10;
    if (attackers & 1)
        ship_courage[1] += 10;
    ship_oar_frame[0] = ship_oar_frame[1] = 6;
    losses_delay = 72;
    x = (ship_positions[1].x + ship_positions[0].x) / 2;
    roman_y = ship_positions[0].y;
    y = (ship_positions[1].y + roman_y) / 2;
    while (ship_men[0] && ship_men[1] || pictures)
        if (timer_elapsed(2) > 8) {
            timer_start(2);
            if (pictures)
                pictures--;
            if (timer_elapsed(8) > losses_delay) {
                timer_start(8);
                losses_delay = random_below(108);
                romans = boarding_losses(0, ship_courage[0]);
                enemies = boarding_losses(1, ship_courage[1]);
                ship_men[1] = subtract_floored(ship_men[1], romans, 0);
                ship_men[0] = subtract_floored(ship_men[0], enemies, 0);
            }
            draw_color = 9;
            draw_filled(0, 0, 319, 185);
            ship_draw(1);
            ship_draw(0);
            picture = random_below(3);
            sprite_draw(smoke_sprites + picture, x, y);
            naval_draw_status();
            screen_flip();
        }
    if (ship_men[0] == 0) {
        ship_condition[0] = 0;
        boarding_words[7] = boarding_words[3];
    }
    if (ship_men[1] == 0) {
        ship_condition[1] = 0;
        boarding_words[7] = ship_condition[0] == 0 ? boarding_words[4] : boarding_words[2];
    }
    screen_save_scene();
    screen_flip_end();
    font = normal_font;
    boarding_words[5] = attackers & 2 ? boarding_words[0] : boarding_words[1];
    strcpy(file_buffer, boarding_words[5]);
    strcat(file_buffer, boarding_words[6]);
    strcat(file_buffer, boarding_words[7]);
    message_show(file_buffer);
    font = small_font;
}

/* 5:bdd5 - How many opponents a boarded ship's men strike down in one round: each man needs two
 * lucky throws, one below `percent` and one below 25. */
WORD boarding_losses(WORD ship, BYTE percent)
{
    WORD man, losses;

    for (man = losses = 0; man < ship_men[ship]; man++)
        if (random_below(100) < percent && random_below(100) < 25)
            losses++;
    return losses;
}
