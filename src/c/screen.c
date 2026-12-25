/* The visible and the hidden screen */
#include "game.h"

extern DrawTarget visible_screen;
extern WORD graphics_display;
extern char roman_text[13];
extern DrawTarget draw_target;
extern DrawTarget hidden_screen;
void screen_copy(WORD from_segment, WORD to_segment);
void retrace_wait(void);
void ega_screen_show(WORD offset);
void copy_tandy_page(BYTE from, BYTE to, Rect *area);
void screen_copy_area(DrawTarget *from, DrawTarget *to, Rect *area, int x, int y);
void cursor_push(WORD change);
void cursor_pop(void);
BYTE screen_flip(void);
void screen_save_area(int left, int top, int right, int bottom);
void screen_show_area(int left, int top, int right, int bottom);
BYTE unused_bytes[154];

char roman_too_large[6] = "OOPS";
char *roman_ones[10] = { "", "I", "II", "III", "IV", "V", "VI", "VII", "VIII", "IX" };
char *roman_tens[10] = { "", "X", "XX", "XXX", "XL", "L", "LX", "LXX", "LXXX", "XC" };
char *roman_hundreds[10] = { "", "C", "CC", "CCC", "CD", "D", "DC", "DCC", "DCCC", "CM" };
WORD screen_page = 0;
Rect full_screen = { 0, 0, 319, 199 };

/* 0:675c - The result is overwritten by the next call. */
char *roman_numeral(WORD number)
{
    BYTE hundreds, tens;

    tens = hundreds = 0;
    if (number > 999)
        strcpy(roman_text, roman_too_large);
    else {
        while (number >= 100) {
            hundreds++;
            number -= 100;
        }
        while (number >= 10) {
            tens++;
            number -= 10;
        }
        strcpy(roman_text, roman_hundreds[hundreds]);
        strcat(roman_text, roman_tens[tens]);
        strcat(roman_text, roman_ones[number]);
    }
    return roman_text;
}

/* 0:67da - Put the last picture of a moving scene on both screens. EGA and Tandy cards may be
 * showing the hidden screen, see screen_page; then it is copied to the visible one. */
void screen_save_scene(void)
{
    if (screen_page != 1 && graphics_display != 2)
        screen_show_area(0, 0, 319, 199);
    else
        screen_save_area(0, 0, 319, 199);
}

/* 0:6808 - On a Tandy, draw_target stays as it is, with its clip area. */
void draw_to_hidden_screen(void)
{
    if (graphics_display != 6)
        draw_target = hidden_screen;
    else
        outp(0x3df, 0xe6);
}

/* 0:6833 */
void draw_to_visible_screen(void)
{
    draw_target = visible_screen;
    if (graphics_display == 6)
        outp(0x3df, 0xf6);
}

/* 0:685b - Go back to drawing on the visible screen. Returns the page that was shown before. */
BYTE screen_flip_end(void)
{
    BYTE flipped;

    flipped = screen_page != 0;
    if (screen_page == 0)
        screen_flip();
    if (graphics_display == 6)
        outp(0x3df, 0xf6);
    screen_page = 0;
    draw_target = visible_screen;
    return flipped;
}

/* 0:68ab - Show what was drawn, and draw the next picture on the other screen. Returns the page. */
BYTE screen_flip(void)
{
    screen_page ^= 1;
    switch (graphics_display) {
    case 2:
        draw_target = hidden_screen;
        screen_copy(FP_SEG(hidden_screen.pixels), FP_SEG(visible_screen.pixels));
        break;
    case 4:
        retrace_wait();
        if (screen_page) {
            ega_screen_show(FP_OFF(visible_screen.pixels));
            draw_target = hidden_screen;
        } else {
            ega_screen_show(FP_OFF(hidden_screen.pixels));
            draw_target = visible_screen;
        }
        retrace_wait();
        break;
    case 6:
        if (screen_page)
            outp(0x3df, 0xe6);
        else
            outp(0x3df, 0xf4);
        break;
    }
    if (screen_page)
        return 1;
    return 0;
}

/* 0:693f - Keep a copy of what is visible, for example before a window covers it. The mouse pointer
 * is not copied. */
void screen_save_area(int left, int top, int right, int bottom)
{
    Rect area;

    area.left = left;
    area.top = top;
    area.right = right;
    area.bottom = bottom;
    cursor_push(0);
    if (graphics_display == 6)
        copy_tandy_page(6, 4, &area);
    else
        screen_copy_area(&visible_screen, &hidden_screen, &area, area.left, area.top);
    cursor_pop();
}

/* 0:6997 - Show what was saved or drawn on the hidden screen. */
void screen_show_area(int left, int top, int right, int bottom)
{
    Rect area;

    area.left = left;
    area.top = top;
    area.right = right;
    area.bottom = bottom;
    cursor_push(0);
    if (graphics_display == 6)
        copy_tandy_page(4, 6, &area);
    else
        screen_copy_area(&hidden_screen, &visible_screen, &area, area.left, area.top);
    cursor_pop();
}
