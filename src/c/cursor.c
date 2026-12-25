/* The pointer of the mouse */
#include "game.h"

extern WORD graphics_display;
void retrace_wait(void);
void surface_draw(DrawTarget *to, Point *position, Surface *surface);
void surface_grab(DrawTarget *from, Point *position, Surface *surface);
void sprite_draw(Sprite *sprite, int x, int y);
WORD large_block_reserve(WORD units);

DrawTarget draw_target;
Sprite *pointer_sprite;

static BYTE cursor_stack[30];
static Surface under_cursor;

Point cursor_position = { 160, 100 };
Sprite *cursor_shape = 0;
WORD cursor_visible = 0;
WORD cursor_unused = 0;
BYTE cursor_stack_count = 0;

/* 0:1be4 - Let a visible pointer follow the mouse. */
void cursor_move(int x, int y)
{
    Point old, place;

    if (cursor_visible && (cursor_visible == 0 || cursor_position.x != x || cursor_position.y != y)) {
        old.x = cursor_position.x - cursor_shape->hotspot_x;
        old.y = cursor_position.y - cursor_shape->hotspot_y;
        place.x = x - cursor_shape->hotspot_x;
        place.y = y - cursor_shape->hotspot_y;
        retrace_wait();
        if (cursor_visible)
            surface_draw(&draw_target, &old, &under_cursor);
        surface_grab(&draw_target, &place, &under_cursor);
        sprite_draw(cursor_shape, x, y);
        cursor_visible = -1;
        cursor_position.x = x;
        cursor_position.y = y;
    }
}

/* 0:1c7d - Reserve memory for what is below the pointer. False if there is not enough. */
int cursor_reserve_background(void)
{
    WORD bytes;

    under_cursor.height = 16;
    if (graphics_display == 4) {
        FP_SEG(under_cursor.pixels) = 0xa000;
        FP_OFF(under_cursor.pixels) = 8000;
        under_cursor.row_bytes = 3;
    } else {
        bytes = graphics_display == 6 ? 12 : graphics_display == 2 ? 24 : 24;       /* VGA, and any other. That the two are written apart is a guess */
        under_cursor.row_bytes = bytes;
        FP_SEG(under_cursor.pixels) = large_block_reserve(bytes);
        FP_OFF(under_cursor.pixels) = 0;
        if (((BYTE *)&under_cursor.pixels)[3] == 0xff)
            return 0;
    }
    return -1;
}

/* 0:1ccc */
void cursor_show(void)
{
    Point place;

    if (cursor_visible == 0) {
        place.x = cursor_position.x - cursor_shape->hotspot_x;
        place.y = cursor_position.y - cursor_shape->hotspot_y;
        surface_grab(&draw_target, &place, &under_cursor);
        sprite_draw(cursor_shape, cursor_position.x, cursor_position.y);
        cursor_visible = -1;
    }
}

/* 0:1d17 */
void cursor_hide(void)
{
    Point place;

    if (cursor_visible) {
        place.x = cursor_position.x - cursor_shape->hotspot_x;
        place.y = cursor_position.y - cursor_shape->hotspot_y;
        surface_draw(&draw_target, &place, &under_cursor);
        cursor_visible = 0;
    }
}

/* 0:1d53 - Remember whether the pointer is visible, then show or hide it. Every call needs a
 * cursor_pop, which goes back to the earlier state. If the list of states is full, nothing happens
 * at all. */
void cursor_push(int change)
{
    if (cursor_stack_count < 30) {
        cursor_stack[cursor_stack_count] = cursor_visible;
        cursor_stack_count++;
        if (change == 1)
            cursor_show();
        else if (change == 0)
            cursor_hide();
    }
}

/* 0:1d88 - Go back to the state before the last cursor_push. A visible pointer is drawn again,
 * because it may have moved or something may have changed below it. */
void cursor_pop(void)
{
    Point place;

    if (cursor_stack_count) {
        cursor_stack_count--;
        if (cursor_visible)
            cursor_hide();
        cursor_visible = (char)cursor_stack[cursor_stack_count];
        if (cursor_visible) {
            place.x = cursor_position.x - cursor_shape->hotspot_x;
            place.y = cursor_position.y - cursor_shape->hotspot_y;
            surface_grab(&draw_target, &place, &under_cursor);
            sprite_draw(cursor_shape, cursor_position.x, cursor_position.y);
            cursor_visible = -1;
        }
    }
}

/* 0:1df3 - Takes effect the next time the pointer is drawn. */
void cursor_set_shape(Sprite *shape)
{
    cursor_shape = shape;
}
