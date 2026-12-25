/* Drawing text */
#include "game.h"

void text_draw_right(char *, int, int);
void text_draw_centered(char *, int, int);
void draw_filled(int, int, int, int);
extern WORD draw_color;
void text_draw_letter(BYTE letter, int x, int y);
extern Font font;
int text_width(char *);
extern WORD text_color;

/* 0:89c8 - Draw one or more lines of text, starting at (x, y). */
void text_draw(char *text, int x, int y)
{
    char letter;
    BYTE line_height;
    int letter_x, line_y, width, top;
    WORD old_color;
    char *line;

    line_height = font.height + font.line_spacing;
    letter_x = x;
    line_y = y;
    if (text_color & 0x8000 && *text) {
        old_color = draw_color;
        draw_color = (text_color & 0xf0) >> 4;
        line = text;
        do {
            if (*line == '\n')
                line++;
            width = text_width(line);
            top = font.tops[0] + line_y - 1;
            draw_filled(letter_x - 1, top - 1, width + letter_x, (line_y += line_height) - 1);
            line = strchr(line, '\n');
        } while (line);
        line_y = y;
        draw_color = old_color;
    }
    while (letter = *text++) {
        if (letter == '\n') {
            letter_x = x;
            line_y += line_height;
        } else if (letter >= ' ') {
            text_draw_letter(letter, letter_x, line_y);
            letter_x += font.widths[letter - ' '] + font.letter_spacing;
        }
    }
}

/* 0:8aca */
void text_draw_number(long number, int x, int y)
{
    char text[34];

    text_draw(ltoa(number, text, 10), x, y);
}

/* 0:8af4 - Draw a number that ends at x. */
void text_draw_number_right(long number, int right, int y)
{
    char text[34];

    text_draw_right(ltoa(number, text, 10), right, y);
}

/* 0:8b1e */
void text_draw_number_on_field(long value, int x, int y, int width)
{
    int top = y + *font.tops;

    draw_filled(x, top, x + width, top + font.height);
    text_draw_number(value, x, y);
}

/* 0:8b58 - The number and the field end at x. */
void text_draw_number_right_on_field(long value, int x, int y, int width)
{
    int top = y + *font.tops;

    draw_filled(x - width, top, x, top + font.height);
    text_draw_number_right(value, x, y);
}

/* 0:8b92 - The game never uses this one and the next one. */
void text_draw_on_field(char *text, int x, int y, int width)
{
    int top = y + *font.tops;

    draw_filled(x, top, x + width, top + font.height);
    text_draw(text, x, y);
}

/* 0:8bc9 - The same with the middle of the text at x. The field is half a text too wide on the
 * right. */
void text_draw_centered_on_field(char *text, int x, int y)
{
    WORD top;
    int width;

    top = y + *font.tops;
    width = text_width(text);
    draw_filled(x - width / 2, top, x + width, top + font.height);
    text_draw_centered(text, x, y);
}

/* 0:8c10 - Draw lines of text with their middle at x. The text is cut apart for a moment, so it
 * cannot be a constant. */
void text_draw_centered(char *text, int x, int y)
{
    char *end;

    while (text) {
        end = strchr(text, '\n');
        if (end)
            *end = 0;
        text_draw(text, x - (WORD)text_width(text) / 2, y);
        if (end) {
            *end = '\n';
            end++;
        }
        y += font.height + font.line_spacing;
        text = end;
    }
}

/* 0:8c66 - Draw a line of text that ends at x. */
void text_draw_right(char *text, int right, int y)
{
    text_draw(text, right - text_width(text), y);
}

/* 0:8c84 - Width of the first line in pixels. Control characters and characters above 127 count as
 * nothing. */
int text_width(char *text)
{
    int width = 0;

    if (text && *text)
        while (*text && *text != '\n') {
            if (*text >= ' ')
                width += font.widths[*text - ' '] + font.letter_spacing;
            text++;
        }
    return width;
}

/* 0:8ccb - Rectangle around a text of one or more lines, with its middle at (x, y). It is never
 * narrower than min_width. Returns `box`. */
Rect text_box(char *text, int min_width, int extra_lines, int x, int y)
{
    int line_height, lines, width, line_width;
    char *line;
    Rect box;

    line_height = font.height + font.line_spacing;
    lines = extra_lines;
    width = min_width;
    if (strlen(text)) {
        line = text;
        do {
            if (*line == '\n')
                line++;
            line_width = text_width(line);
            width = line_width < width ? width : line_width;
            lines++;
            line = strchr(line, '\n');
        } while (line);
    }
    box.left = x - width / 2;
    box.right = width / 2 + x;
    box.top = y - lines * line_height / 2;
    box.bottom = lines * line_height / 2 + y;
    return box;
}
