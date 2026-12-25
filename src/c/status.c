/* The status of the player, waiting for keys and the mouse, typing text */
#include "game.h"

extern Rect mouse_limits;
extern WORD treasury;
extern BYTE rank;
void draw_filled(int, int, int, int);
extern char file_buffer[1024];
extern WORD draw_color;
extern Point mouse_position;
extern BYTE arrow_repeats;
extern BYTE arrows_held;
extern WORD mouse_button;
extern BYTE last_key;
void cursor_move(int x, int y);
int text_width(char *text);
extern BYTE arrow_last;
extern char *rank_names[9];
extern int mouse_present;
void draw_panel(int x, int y);
void text_draw(char *, int, int);
WORD timer0_elapsed(void);
extern Font font;
void timer0_start(void);
void mouse_poll(void);
extern BYTE shift_keys;
BYTE key_poll(void);
BYTE key_poll_as_mouse(void);
extern WORD text_color;

/* 0:3510 - A panel with the rank and the money. */
void player_status_draw(void)
{
    char number[34];

    draw_panel(164, 79);
    text_color = COLOR_BLACK;
    strcpy(file_buffer, "Rank: ");
    strcat(file_buffer, rank_names[rank]);
    strcat(file_buffer, "\nTalents: ");
    strcat(file_buffer, ltoa((DWORD)(WORD)treasury, number, 10));
    text_draw(file_buffer, 171, 156);
}

/* 0:3588 */
BYTE key_wait(void)
{
    BYTE key;

    do
        key = key_poll();
    while (key == 0);
    return key;
}

/* 0:3599 - Wait for a click or a key. Returns MOUSE_LEFT, MOUSE_RIGHT, or 0 for a key, which is in
 * `last_key` then. */
BYTE click_wait(void)
{
    BYTE key;

    mouse_poll();
    while (mouse_button == 0) {
        mouse_poll();
        cursor_move(mouse_position.x, mouse_position.y);
        if (key = key_poll_as_mouse()) {
            last_key = key;
            return 0;
        }
    }
    last_key = 0;
    if (mouse_button & 1)
        return 1;
    if (mouse_button & 2)
        return 2;
    return 0;
}

/* 0:35d9 - Wait until no button is down. */
void click_end(void)
{
    while (mouse_button) {
        mouse_poll();
        cursor_move(mouse_position.x, mouse_position.y);
    }
}

/* 0:35f7 - Wait until the player has seen something. A button that is still down does not count. */
void confirm_wait(void)
{
    click_end();
    click_wait();
    click_end();
}

/* 0:3601 - Character of the next key that was pressed, or 0. If there is no mouse, some keys stand
 * in for it: Insert and the space bar for the left button, Enter and + for the right one. The arrow
 * keys move the pointer, in small steps together with Ctrl. */
BYTE key_poll_as_mouse(void)
{
    BYTE key;
    int step_x, step_y;

    step_y = step_x = 8;
    key = key_poll();
    if (!mouse_present) {
        switch (key) {
        case 13:
        case '+':
            mouse_button = 2;
            key = 0;
            break;
        case 16:
        case ' ':
            mouse_button = 1;
            key = 0;
            break;
        }
        if (arrows_held && timer0_elapsed() >= 2) {
            timer0_start();
            if (shift_keys & 0x14)
                step_x = step_y = 1;
            if (arrows_held & 8)
                step_y = -step_y;
            if (arrows_held & 2)
                step_x = -step_x;
            if (arrows_held & 12) {
                mouse_position.y += step_y;
                mouse_position.y = mouse_position.y > mouse_limits.bottom ? mouse_limits.bottom : mouse_position.y;
                mouse_position.y = mouse_position.y < mouse_limits.top ? mouse_limits.top : mouse_position.y;
            }
            if (arrows_held & 3) {
                mouse_position.x += step_x;
                mouse_position.x = mouse_position.x > mouse_limits.right ? mouse_limits.right : mouse_position.x;
                mouse_position.x = mouse_position.x < mouse_limits.left ? mouse_limits.left : mouse_position.x;
            }
            cursor_move(mouse_position.x, mouse_position.y);
            if (arrow_repeats == 0)
                arrows_held ^= arrow_last;
        }
    }
    return key;
}

/* 0:36eb - Let the player change a line of text. Its memory must be filled up with zeros. The white
 * block behind the text counts for max_width, the width in pixels. Returns false if the player
 * gives up with Escape. */
int text_edit(char *text, Point *place, int max_length, int max_width)
{
    WORD end, old_end;
    int length, block, bottom;
    WORD old_color;
    BYTE key;

    bottom = font.height + place->y + 1;
    block = font.widths['M' - ' '];
    old_color = draw_color;
    text_draw(text, place->x, place->y);
    end = text_width(text) + place->x;
    draw_color = COLOR_WHITE;
    draw_filled(end, place->y, block + end, bottom);
    length = strlen(text);
    for (;;) {
        key = key_wait();
        switch (key) {
        default:
            draw_color = old_color;
            draw_filled(end, place->y, block + end, bottom);
            if (length < max_length && max_width - block + place->x - 1 > end) {
                text[length] = key;
                length++;
            }
            text_draw(text, place->x, place->y);
            end = text_width(text) + place->x;
            draw_color = COLOR_WHITE;
            draw_filled(end, place->y, block + end, bottom);
            break;
        case 8:
            old_end = text_width(text) + place->x;
            if (--length < 0)
                length = 0;
            text[length] = 0;
            end = text_width(text) + place->x;
            draw_color = old_color;
            draw_filled(end, place->y, block + old_end, bottom);
            draw_color = COLOR_WHITE;
            draw_filled(end, place->y, block + end, bottom);
            break;
        case 13:
            return -1;
        case 27:
            return 0;
        }
    }
}
