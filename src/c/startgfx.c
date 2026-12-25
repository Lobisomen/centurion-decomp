/* Starting the graphics */
#include "game.h"

extern WORD graphics_display;
extern Sprite letter_sprite;
extern DrawTarget draw_target;
void text_print(char *text, WORD length);
int tandy_pages_reserve(void);
void show_visible_screen(void);

static WORD screen_rows[200];

char *display_problem_names[7] = {
    "No error", "Unknown display", "Monochrome text display", "EGA with less than 256K of memory", "CGA",
    "MCGA with RGB monitor", "Inactive EGA"
};
BYTE graphics_by_display[5] = { 0, 2, 4, 6, 2 };
WORD display_kind = 0;
WORD display_problem = 0;
DrawTarget visible_screen = { screen_rows, (BYTE far *)0xa0000000L, 320, 200, 0, 0, 319, 199 };

/* 0:7dd6 - Show the graphics mode for the display. If there is no display for the game, the program
 * ends, and also if another program uses the memory that a Tandy needs. */
void graphics_start(void)
{
    BYTE size;

    draw_target = visible_screen;
    graphics_display = graphics_by_display[display_kind >> 1];
    if (graphics_display == 0) {
        text_print(display_problem_names[display_problem], strlen(display_problem_names[display_problem]));
        text_print(" not supported", 14);
        exit(1);
    }
    if (tandy_pages_reserve()) {
        text_print("Remove TSRs: can't allocate high mem\n\r", 38);
        exit(2);
    }
    switch (graphics_display) {
    case 2:
        FP_SEG(visible_screen.pixels) = 0xa000;
        size = 128;
        break;
    case 4:
        FP_SEG(visible_screen.pixels) = 0xa000;
        size = 160;
        break;
    case 6:
        FP_SEG(visible_screen.pixels) = 0xb800;
        size = 128;
        break;
    }
    FP_OFF(letter_sprite.pixels) = malloc(size);
    if (FP_OFF(letter_sprite.pixels) == 0) {
        text_print("No mem for char_BM\n\r", 20);
        exit(2);
    }
    show_visible_screen();
}
