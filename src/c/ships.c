/* Naval battle: moving and drawing the ships */
#include "game.h"

extern Point ship_positions[2];
extern WORD ramming_ship;
extern char ship_heading[2];
extern char ship_speed[2];
extern char ship_oar_frame[2];
extern Point ship_fraction[2];
extern BYTE ship_burning[2];
extern Sprite *ship_sprites[2];
extern Sprite *oar_sprites[2];
WORD timer_elapsed(WORD timer);
void timer_start(WORD timer);
void sprite_draw(Sprite *sprite, int x, int y);
int heading_dx(WORD heading);
int heading_dy(WORD heading);
void ship_burn(WORD ship);

char oar_first_frame[16] = { 0, 7, 14, 21, 28, 35, 42, 49, 56, 63, 70, 77, 84, 91, 98, 105 };
char ship_move_step[7] = { 0, 1, 1, 2, 3, 4, 4 };
BYTE ship_move_delay[7] = { 21, 21, 17, 17, 12, 12, 8 };

/* 5:b88e - Move a ship by one step, and its oars, when it is time. */
void ship_move(WORD ship)
{
    WORD timer;
    int step, moved;

    timer = ship * 8 + 2;
    if (ship_move_delay[ship_speed[ship]] < timer_elapsed(timer)) {
        if (ship_speed[ship]) {
            ship_oar_frame[ship]++;
            if (ship_oar_frame[ship] > 6)
                ship_oar_frame[ship] = 0;
        }
        step = ship_move_step[ship_speed[ship]];
        moved = heading_dx(ship_heading[ship]) * step + ship_fraction[ship].x;
        ship_fraction[ship].x = moved & 0xff;
        if (moved < 0)
            ship_fraction[ship].x = -ship_fraction[ship].x;
        ship_positions[ship].x += moved / 256;
        moved = heading_dy(ship_heading[ship]) * step + ship_fraction[ship].y;
        ship_fraction[ship].y = moved & 0xff;
        if (moved < 0)
            ship_fraction[ship].y = -ship_fraction[ship].y;
        ship_positions[ship].y += moved / 256;
        timer_start(timer);
    }
}

/* 5:b977 */
void ship_draw(WORD ship)
{
    int x, y, heading, frame;
    Sprite *sprites;

    x = ship_positions[ship].x;
    y = ship_positions[ship].y;
    heading = ship_heading[ship];
    frame = (char)ship_oar_frame[ship] + oar_first_frame[heading];
    if (heading < 8)
        sprite_draw(oar_sprites[0] + frame, x, y);
    else
        sprite_draw(oar_sprites[1] + frame - 56, x, y);
    sprites = ship_sprites[ship];
    sprite_draw(&sprites[heading], x, y);
    if (ship_burning[ship])
        ship_burn(ship);
}

/* 5:b9fe - Draw both ships, with the ramming one on top. */
void ships_draw(void)
{
    WORD other;
    int x, y, heading, other_x, other_y, other_heading, frame, other_frame;
    Sprite *sprites;

    other = ramming_ship ^ 1;
    other_x = ship_positions[other].x;
    other_y = ship_positions[other].y;
    other_heading = ship_heading[other];
    other_frame = (char)ship_oar_frame[other] + oar_first_frame[other_heading];
    if (other_heading < 8)
        sprite_draw(oar_sprites[0] + other_frame, other_x, other_y);
    else
        sprite_draw(oar_sprites[1] + other_frame - 56, other_x, other_y);
    x = ship_positions[ramming_ship].x;
    y = ship_positions[ramming_ship].y;
    heading = ship_heading[ramming_ship];
    frame = (char)ship_oar_frame[ramming_ship] + oar_first_frame[heading];
    if (heading < 8)
        sprite_draw(oar_sprites[0] + frame, x, y);
    else
        sprite_draw(oar_sprites[1] + frame - 56, x, y);
    sprites = ship_sprites[other];
    sprite_draw(&sprites[other_heading], other_x, other_y);
    if (ship_burning[other])
        ship_burn(other);
    sprites = ship_sprites[ramming_ship];
    sprite_draw(&sprites[heading], x, y);
    if (ship_burning[ramming_ship])
        ship_burn(ramming_ship);
}
