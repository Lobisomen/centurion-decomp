/* Panels, boxes and frames */
#include "game.h"

extern WORD menu_color;
extern WORD draw_color;
void draw_filled(int x1, int y1, int x2, int y2);
void sprite_draw(Sprite *sprite, int x, int y);
void draw_line(int x1, int y1, int x2, int y2);
void draw_horizontal(int x1, int y, int x2);

Sprite *panel_frame;

/* 0:30e4 - Draw the large panel with a decorated frame, used for menus with pictures. */
void draw_panel(int x, int y)
{
    int part;

    draw_color = menu_color;
    draw_filled(x + 4, y + 3, x + 146, y + 113);
    for (part = 0; part < 4; part++)
        sprite_draw(panel_frame + part, x, y);
}

/* 0:3132 - The same with a second, thinner border inside. */
void draw_box(int left, int top, int right, int bottom, WORD color)
{
    if (color != BOX_NOT_FILLED) {
        draw_color = color;
        draw_filled(left, top, right, bottom);
    }
    draw_color = COLOR_GRAY;
    draw_line(left, top, left, bottom);
    draw_line(left + 1, top + 1, left + 1, bottom - 1);
    draw_line(right, top, right, bottom);
    draw_line(right - 1, top + 1, right - 1, bottom - 1);
    draw_line(left + 3, top + 3, left + 3, bottom - 3);
    draw_horizontal(left + 3, bottom - 3, right - 3);
    draw_line(right - 3, bottom - 3, right - 3, top + 3);
    draw_horizontal(left + 3, top + 3, right - 3);
    draw_color = COLOR_BLACK;
    draw_horizontal(left, bottom, right);
    draw_horizontal(left + 1, bottom - 1, right - 1);
    draw_color = COLOR_WHITE;
    draw_horizontal(left, top, right);
    draw_horizontal(left + 1, top + 1, right - 1);
}

/* 0:3231 - Draw a box with a border of two pixels that looks raised. The color is for the inside;
 * draw_color is white afterwards. */
void draw_frame(int left, int top, int right, int bottom, WORD color)
{
    if (color != BOX_NOT_FILLED) {
        draw_color = color;
        draw_filled(left, top, right, bottom);
    }
    draw_color = COLOR_GRAY;
    draw_line(left, top, left, bottom);
    draw_line(left + 1, top + 1, left + 1, bottom - 1);
    draw_line(right, top, right, bottom);
    draw_line(right - 1, top + 1, right - 1, bottom - 1);
    draw_color = COLOR_BLACK;
    draw_horizontal(left, bottom, right);
    draw_horizontal(left + 1, bottom - 1, right - 1);
    draw_color = COLOR_WHITE;
    draw_horizontal(left, top, right);
    draw_horizontal(left + 1, top + 1, right - 1);
}

/* 0:32e0 - Draw the shadow of a rectangle, below it and to the right. */
void draw_shadow(int left, int top, int right, int bottom)
{
    draw_color = COLOR_BLACK;
    draw_horizontal(left + 1, bottom + 1, right + 1);
    draw_line(right + 1, top + 1, right + 1, bottom + 1);
    draw_color = COLOR_GRAY;
    draw_horizontal(left + 2, bottom + 2, right + 2);
    draw_line(right + 2, top + 2, right + 2, bottom + 2);
}
