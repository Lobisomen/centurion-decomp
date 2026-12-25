/* Filling an area of any shape */
#include "game.h"

extern WORD draw_color;
WORD pixel_color(int x, int y);
void draw_pixel(int x, int y);
void * heap_reserve_cleared(WORD count, WORD size);
void heap_free(void *block);

static Point *fill_places;

/* 0:22ca - Get the memory that flood_fill needs. The original has no value for a failure either; it is 0 by chance. */
int flood_memory_reserve(void)
{
    fill_places = heap_reserve_cleared(500, 4);
    if (fill_places)
        return -1;
}

/* 0:22e0 - Give it back. */
void flood_memory_free(void)
{
    heap_free(fill_places);
}

/* 0:22e8 - Give a new color to everything that is connected to a point and has the same color. This
 * colors the borders of the provinces on the map. Original quirk: the borders of four provinces
 * reach the left or upper edge, and there it looks at other memory. The row above the screen begins
 * where shark_y[1] of the last sea battle says. Nobody can see it, because whatever it finds there,
 * nothing is drawn beyond the edge. The area is filled in rows. Where a new part of the row above
 * or below begins, its first point waits in a ring of 500. */
void flood_fill(int x, int y, WORD color)
{
    int above, below;
    WORD old, first, last;

    draw_color = color;
    old = pixel_color(x, y);
    if (old != color) {
        first = 0;
        last = 1;
        fill_places[0].x = x;
        fill_places[0].y = y;
        while (first != last) {
            x = fill_places[first].x;
            y = fill_places[first].y;
            first = (first + 1) % 500;
            if (x < 319 && y < 199) {
                while (pixel_color(x, y) == old) {
                    if (x >= 319)
                        break;
                    x--;
                }
                above = below = -1;
                while (pixel_color(++x, y) == old && x < 319) {
                    draw_pixel(x, y);
                    if (pixel_color(x, y - 1) == old && above) {
                        above = 0;
                        fill_places[last % 500].x = x;
                        fill_places[last % 500].y = y - 1;
                        last = (last + 1) % 500;
                    } else
                        above = -1;
                    if (pixel_color(x, y + 1) == old && below) {
                        below = 0;
                        fill_places[last % 500].x = x;
                        fill_places[last % 500].y = y + 1;
                        last = (last + 1) % 500;
                    } else
                        below = -1;
                }
            }
        }
    }
}
