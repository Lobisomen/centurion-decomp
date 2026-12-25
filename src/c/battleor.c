/* Land battle: the orders of the player */
#include "game.h"

extern WORD battle_unit_count;
BYTE click_wait(void);
void battle_unit_order_charge(WORD unit, BYTE step);
extern BYTE *battle_map;
char * roman_numeral(WORD number);
void circle_walk(int x, int y, int radius, PointVisitor visit);
extern Font font;
extern WORD text_color;
extern BYTE arrows_held;
void battle_cell_from_screen(Point *screen, BattleCell *cell);
void text_draw_centered(char *text, int x, int y);
int battle_unit_hears_commander(WORD unit);
void cursor_hide(void);
extern WORD draw_color;
void battle_unit_retreat(WORD unit);
void cursor_show(void);
extern BYTE last_key;
void cursor_pop(void);
void battle_orders_show(void);
BYTE key_wait(void);
void timer0_start(void);
Rect text_box(char *text, int min_width, WORD extra_lines, int x, int y);
void draw_box(int left, int top, int right, int bottom, WORD color);
void battle_draw_units(void);
BYTE battle_order_towards(WORD unit, BYTE row, BYTE column);
void battle_unit_center(BYTE kind, BYTE facing, BattleCell *cell, Point *center);
extern WORD mouse_click_count;
void draw_square(int x, int y);
void battle_mark_square(int row, int column);
extern BYTE battle_commander_unit;
void cursor_move(int x, int y);
void battle_draw_voice_range(WORD unit);
int rect_contains(int x, int y, Rect *rect);
void screen_save_area(int left, int top, int right, int bottom);
void battle_draw_buttons(void);
WORD timer0_elapsed(void);
void battle_draw_unit_info(WORD unit);
extern char file_buffer[1024];
void battle_draw_orders(WORD unit);
extern BattleUnit *battle_units;
void battle_unit_order_retreat(WORD unit, BYTE step);
void confirm_wait(void);
void line_walk(int x1, int y1, int x2, int y2, PointVisitor visit);
void mouse_poll_presses(WORD button);
void screen_show_area(int left, int top, int right, int bottom);
extern BYTE unit_depth[4];
extern int mouse_present;
BYTE screen_flip_end(void);
BYTE screen_flip(void);
extern BYTE unit_front[4];
WORD battle_command(void);
extern Commander commanders[24];
void text_draw(char *text, int x, int y);
extern BYTE battle_commander;
extern Point mouse_position;
int battle_orders_take(void);
void battle_cell_to_screen(BattleCell *cell, Point *screen);
void battle_draw_background(void);
int battle_orders_change(void);
void click_end(void);
BYTE key_poll(void);
void mouse_poll(void);
void keys_clear(void);
extern WORD mouse_button;
void battle_unit_charge(WORD unit);
void message_show(char *text);
extern WORD menu_color;
void cursor_push(WORD change);

/* 2:d122 - The battle stops as soon as the player clicks, or presses one of the keys that stand for
 * a click. It goes on after a command that says so. */
void battle_interrupt(void)
{
    BYTE key;
    int stop, done;

    done = stop = 0;
    if (mouse_present) {
        mouse_poll_presses(0);
        if (mouse_click_count)
            stop = -1;
        mouse_poll_presses(1);
        if (mouse_click_count)
            stop = -1;
    }
    key = key_poll();
    if (key) {
        if (key == ' ' || key == 16 || key == '+' || key == 13)
            stop = -1;
        last_key = key;
    }
    if (stop) {
        keys_clear();
        screen_flip_end();
        battle_draw_background();
        battle_draw_units();
        screen_save_area(0, 0, 319, 199);
        while (done == 0)
            done = battle_orders_take();
        screen_show_area(0, 0, 319, 199);
        screen_flip();
        mouse_poll_presses(1);
        mouse_poll_presses(0);
    }
    cursor_hide();
}

char *courage_names[4] = { "Panicky", "Weak", "Good", "Fierce" };
Rect battle_buttons[4] = { { 124, 2, 209, 20 }, { 289, 2, 317, 20 }, { 211, 2, 244, 20 }, { 246, 2, 287, 20 } };
char *battle_button_names[6] = { "Select Roman Unit", "Done", "Melee", "Retreat", "Release", " The Legion!" };
char *cohort_name = " Cohort";
BattleCell near_steps[12] = {
    { 1, 1 },
    { 0, 1 },
    { -1, 1 },
    { -1, 0 },
    { -1, -1 },
    { 0, -1 },
    { 1, -1 },
    { 1, 0 },
    { 2, 1 },
    { 1, 2 },
    { 0, 2 },
    { 2, 0 }
};
char run_away_text[20] = "Run Away!\nRun Away!";

/* 2:d1c8 - Wait for a command of the player and carry it out. Returns true if the battle goes on
 * after that, also with Escape, and false if the player can give more commands. */
int battle_orders_take(void)
{
    BYTE facing;
    WORD result;
    WORD ready;
    WORD unit;

    ready = result = 0;
    mouse_poll();
    screen_show_area(0, 0, 319, 199);
    battle_draw_buttons();
    cursor_show();
    while (ready == 0)
        if (click_wait() == 0) {
        if (last_key == 27) {
            last_key = 0;
            return -1;
        }
        last_key = toupper(last_key);
        if (last_key == 'M' || last_key == 'R' || last_key == 'D' || last_key == 'S')
            ready = -1;
    } else {
        last_key = 0;
        ready = -1;
    }
    switch (battle_command()) {
    default:
        battle_orders_change();
        break;
    case 0:
        battle_orders_show();
        break;
    case 2:
        strcpy(file_buffer, battle_button_names[4]);
        strcat(file_buffer, battle_button_names[5]);
        message_show(file_buffer);
        for (unit = 1; unit < battle_unit_count; unit++)
            if (battle_units[unit].side == 0) {
                if (battle_units[unit].condition == 2) {
                    facing = battle_units[unit].orders[0] >> 6;
                    battle_units[unit].orders[0] = facing << 6;
                    battle_units[unit].condition = 1;
                }
                if (battle_units[unit].condition == 1)
                    if (battle_units[unit].kind != 3) {
                        battle_units[unit].condition = 2;
                        battle_unit_charge(unit);
                    } else {
                        facing = battle_units[unit].orders[0] >> 6;
                        battle_units[unit].orders[0] = facing << 6;
                    }
            }
        result = -1;
        break;
    case 3:
        message_show(run_away_text);
        for (unit = 1; unit < battle_unit_count; unit++) {
            if (battle_units[unit].side != 0 || battle_units[unit].condition == 4)
                continue;
            if (battle_units[unit].condition == 2)
                battle_units[unit].condition = 1;
            battle_unit_retreat(unit);
        }
        result = -1;
        break;
    case 1:
        result = -1;
        break;
    }
    click_end();
    return result;
}

/* 2:d30d - Unit on or next to a square, for clicks that just miss. If there is none, the result is
 * what the last square contains: BATTLE_MAP_EMPTY or one of the BATTLE_CELL_ values. */
BYTE battle_unit_near(BattleCell *cell)
{
    WORD step;
    BYTE content;

    for (step = 0; step < 12; step++) {
        content = battle_map[(near_steps[step].row + cell->row) * 48 + cell->column + near_steps[step].column];
        if (content != 0 && content != 0xff && content != 0xfe)
            break;
    }
    return content;
}

/* 2:d36a - Show what is known about the unit at the pointer. For a Roman one the player also sees
 * the orders and can change them, unless it flees or does not hear the commander. The box about an
 * enemy stays on the screen until battle_orders_take starts again. */
int battle_orders_change(void)
{
    BYTE key, unit, step, typed, content, facing, distance;
    BattleCell square, next;
    int ready = 0, hears, done, changed;
    WORD number;

    battle_cell_from_screen(&mouse_position, &square);
    unit = battle_map[square.row * 48 + square.column];
    if (unit == 0)
        unit = battle_unit_near(&square);
    if (unit && unit != 0xff && unit != 0xfe) {
        if (battle_units[unit].side) {
            battle_draw_unit_info(unit);
            if (mouse_present)
                click_end();
            else
                last_key = key_wait();
        } else {
            screen_save_area(0, 0, 319, 199);
            battle_draw_unit_info(unit);
            battle_draw_orders(unit);
            hears = battle_unit_hears_commander(unit);
            click_end();
            if (battle_units[unit].condition != 3 && hears) {
                last_key = 0;
                if (mouse_present == 0) {
                    square = battle_units[unit].cell;
                    content = unit;
                } else {
                    while (ready == 0)
                        if (click_wait() == 0) {
                            if (last_key == 27) {
                                last_key = 0;
                                return -1;
                            }
                            last_key = toupper(last_key);
                            if (last_key == 'M' || last_key == 'R' || last_key == 'D' || last_key == 'S')
                                ready = -1;
                        } else {
                            last_key = 0;
                            ready = -1;
                        }
                    battle_cell_from_screen(&mouse_position, &square);
                    content = battle_map[square.row * 48 + square.column];
                    if (content != unit)
                        content = battle_unit_near(&square);
                }
                facing = (char)battle_units[unit].orders[0] >> 6 & 3;
                distance = battle_units[unit].orders[0] & 0x3f;
                if (distance)
                    distance = 1;
                step = facing << 6 | distance;
                if (content == unit && last_key == 0) {
                    changed = 0;
                    if (mouse_present == 0) {
                        done = 0;
                        while (done == 0) {
                            next = square;
                            key = 0;
                            timer0_start();
                            while (timer0_elapsed() < 9) {
                                typed = key_poll();
                                if (typed)
                                    key = toupper(typed);
                            }
                            switch (key) {
                            default:
                                if (typed == 0) {
                                    switch (arrows_held) {
                                    case 1:
                                    case 5:
                                        next.row++;
                                        break;
                                    case 2:
                                    case 10:
                                        next.row--;
                                        break;
                                    case 4:
                                    case 6:
                                        next.column++;
                                        break;
                                    case 8:
                                    case 9:
                                        next.column--;
                                        break;
                                    }
                                    if (next.row != square.row || next.column != square.column) {
                                        changed = -1;
                                        screen_show_area(0, 0, 319, 199);
                                        battle_units[unit].orders[0] = battle_order_towards(unit, next.row, next.column);
                                        battle_units[unit].orders[1] = 0x80;
                                        battle_units[unit].orders[2] = 0x80;
                                        battle_draw_orders(unit);
                                        square = next;
                                    }
                                }
                                break;
                            case ' ':
                                square = next = battle_units[unit].cell;
                                screen_show_area(0, 0, 319, 199);
                                for (number = 0; number < 3; number++)
                                    battle_units[unit].orders[number] = 0x80;
                                battle_draw_orders(unit);
                                break;
                            case 'M':
                                screen_show_area(0, 0, 319, 199);
                                battle_unit_order_charge(unit, step);
                                done = -1;
                                break;
                            case 13:
                            case 16:
                            case 27:
                            case '+':
                                done = -1;
                                break;
                            case 'R':
                                screen_show_area(0, 0, 319, 199);
                                battle_unit_order_retreat(unit, step);
                                done = -1;
                                break;
                            }
                        }
                    } else
                        while (mouse_button) {
                            mouse_poll();
                            cursor_move(mouse_position.x, mouse_position.y);
                            battle_cell_from_screen(&mouse_position, &next);
                            if (next.row != square.row || next.column != square.column) {
                                changed = -1;
                                screen_show_area(0, 0, 319, 199);
                                battle_units[unit].orders[0] = battle_order_towards(unit, next.row, next.column);
                                battle_units[unit].orders[1] = 0x80;
                                battle_units[unit].orders[2] = 0x80;
                                battle_draw_orders(unit);
                                square = next;
                            }
                        }
                    if (changed) {
                        battle_units[unit].must_turn = -1;
                        battle_units[unit].condition = 1;
                    }
                    screen_show_area(0, 0, 319, 199);
                } else {
                    screen_show_area(0, 0, 319, 199);
                    done = -1;
                    switch (battle_command()) {
                    case 2:
                        battle_unit_order_charge(unit, step);
                        break;
                    case 3:
                        battle_unit_order_retreat(unit, step);
                        break;
                    }
                    return done;
                }
            } else {
                if (mouse_present)
                    click_end();
                else
                    last_key = key_wait();
                screen_show_area(0, 0, 319, 199);
                return -1;
            }
        }
        done = -1;
    }
    return done;
}

/* 2:d7ac - Order one unit to retreat. If it is on its way, `step` comes first: the one square that
 * it still goes in the old direction. */
void battle_unit_order_retreat(WORD unit, BYTE step)
{
    BYTE distance;

    distance = battle_units[unit].orders[0] & 0x3f;
    message_show("Run Away!");
    if (battle_units[unit].condition != 4) {
        if (battle_units[unit].condition == 2)
            battle_units[unit].condition = 1;
        battle_unit_retreat(unit);
        if (distance) {
            battle_units[unit].orders[1] = battle_units[unit].orders[0];
            battle_units[unit].orders[0] = step;
        }
    }
}

/* 2:d818 - Order one unit to charge, with the same `step` before. The commander does not do it. */
void battle_unit_order_charge(WORD unit, BYTE step)
{
    BYTE distance;
    BYTE facing;

    if (battle_units[unit].kind != 3) {
        distance = battle_units[unit].orders[0] & 0x3f;
        strcpy(file_buffer, battle_button_names[4]);
        strcat(file_buffer, cohort_name);
        strcat(file_buffer, " ");
        strcat(file_buffer, roman_numeral(unit));
        message_show(file_buffer);
        if (battle_units[unit].condition == 2) {
            facing = battle_units[unit].orders[0] >> 6;
            battle_units[unit].orders[0] = facing << 6;
            battle_units[unit].condition = 1;
        }
        if (battle_units[unit].condition == 1) {
            battle_units[unit].condition = 2;
            battle_unit_charge(unit);
            if (distance) {
                battle_units[unit].orders[1] = battle_units[unit].orders[0];
                battle_units[unit].orders[0] = step;
            }
        }
    }
}

/* 2:d8dd - Can the commander's voice reach the unit? */
int battle_unit_hears_commander(WORD unit)
{
    WORD row, column, distance;

    if (commanders[battle_commander].status == 0) {
        column = battle_units[unit].cell.column;
        row = battle_units[unit].cell.row;
        distance = (battle_units[battle_commander_unit].cell.column - column) * (battle_units[battle_commander_unit].cell.column - column);
        distance += (battle_units[battle_commander_unit].cell.row - row) * (battle_units[battle_commander_unit].cell.row - row);
        if ((WORD)commanders[battle_commander].voice_range * commanders[battle_commander].voice_range >= distance)
            return -1;
    }
    return 0;
}

/* 2:d95d */
void battle_draw_buttons(void)
{
    WORD number;

    cursor_push(0);
    text_color = COLOR_WHITE;
    for (number = 0; number < 4; number++) {
        draw_box(battle_buttons[number].left, battle_buttons[number].top, battle_buttons[number].right, battle_buttons[number].bottom, menu_color);
        text_draw(battle_button_names[number], battle_buttons[number].left + 5, battle_buttons[number].top + 5);
    }
    cursor_pop();
}

/* 2:d9a8 - Which command has the player chosen, with a key or a click on a button? Without a mouse
 * the pointer is moved with the keyboard, so its position counts. */
WORD battle_command(void)
{
    WORD button;

    switch (toupper(last_key)) {
    case 'S':
        return 0;
    case 'D':
        return 1;
    case 'M':
        return 2;
    case 'R':
        return 3;
    }
    if (mouse_present && mouse_button || mouse_present == 0)
        for (button = 0; button < 4; button++)
            if (rect_contains(mouse_position.x, mouse_position.y, &battle_buttons[button]))
                return button;
    return 4;
}

/* 2:da1f - Show the orders of all Roman units until the player clicks or presses a key. */
void battle_orders_show(void)
{
    WORD unit;

    screen_save_area(0, 0, 319, 199);
    for (unit = 1; unit < battle_unit_count; unit++)
        if (battle_units[unit].side == 0)
            battle_draw_orders(unit);
    confirm_wait();
    screen_show_area(0, 0, 319, 199);
}

/* 2:da65 - Draw the way on which the orders of a unit lead it, and for the commander how far his
 * voice reaches. */
void battle_draw_orders(WORD unit)
{
    Point points[4];
    BattleCell cell;
    BYTE kind, facing, distance;
    WORD number;

    if (battle_units[unit].condition != 4) {
        draw_color = COLOR_BLUE;
        cursor_push(0);
        kind = battle_units[unit].kind;
        facing = battle_units[unit].facing;
        for (number = 0; number < 4; number++)
            points[number].x = points[number].y = -1;
        cell = battle_units[unit].cell;
        battle_unit_center(kind, facing, &cell, &points[0]);
        for (number = 0; number < 3; number++)
            if (battle_units[unit].orders[number] != 128) {
                facing = (char)battle_units[unit].orders[number] >> 6 & 3;
                distance = battle_units[unit].orders[number] & 63;
                switch (facing) {
                case 0:
                    cell.row += distance;
                    break;
                case 1:
                    cell.column += distance;
                    break;
                case 2:
                    cell.row -= distance;
                    break;
                case 3:
                    cell.column -= distance;
                    break;
                }
                battle_unit_center(kind, facing, &cell, &points[number + 1]);
            } else
                draw_square(points[0].x, points[0].y);
        for (number = 1; number < 4; number++)
            if (points[number].x != -1 && points[number].y != -1 && points[number - 1].x != -1 && points[number - 1].y != -1)
                line_walk(points[number - 1].x, points[number - 1].y, points[number].x, points[number].y, draw_square);
        if (kind == 3)
            battle_draw_voice_range(unit);
        cursor_pop();
    }
}

/* 2:dbba - Mark the squares up to which the units hear the Roman commander. */
void battle_draw_voice_range(WORD unit)
{
    circle_walk(battle_units[unit].cell.row, battle_units[unit].cell.column,
                commanders[battle_commander].voice_range, battle_mark_square);
}

/* 2:dbef */
void battle_mark_square(BYTE row, BYTE column)
{
    BattleCell cell;
    Point place;

    cell.row = row;
    cell.column = column;
    battle_cell_to_screen(&cell, &place);
    draw_square(place.x, place.y);
}

/* 2:dc1b - Middle of a unit on the screen. `cell` is its first square. */
void battle_unit_center(BYTE kind, BYTE facing, BattleCell *cell, Point *center)
{
    BYTE rows, columns;
    BattleCell corner;
    Point first, second;

    rows = unit_front[kind];
    columns = unit_depth[kind];
    if (facing == 2 || facing == 0) {
        rows ^= columns;
        columns ^= rows;
        rows ^= columns;
    }
    corner = *cell;
    battle_cell_to_screen(&corner, &first);
    corner.row += rows;
    corner.column += columns;
    battle_cell_to_screen(&corner, &second);
    center->x = (second.x + first.x) / 2;
    center->y = (second.y + first.y - 8) / 2;
}

char *unit_kind_names[4] = { " Cavalry", " Elephants", " Infantry", "General" };
WORD courage_colors[4] = { 4, 12, 15, 9 };

/* 2:dca2 - A box about a unit, on the other side of the screen. */
void battle_draw_unit_info(WORD unit)
{
    char number[34];
    Rect window;
    Point screen, end, corner;
    int width, height, line_height;

    line_height = font.height + font.line_spacing;
    if (battle_units[unit].strength) {
        battle_cell_to_screen(&battle_units[unit].cell, &screen);
        corner.x = 2;
        corner.y = 24;
        if (screen.x < 159) {
            corner.x = 247;
            corner.y = 24;
        }
        end.x = corner.x + 70;
        end.y = corner.y + 40;
        if (battle_units[unit].kind != 3) {
            draw_box(corner.x, corner.y, end.x, end.y, menu_color);
            strcpy(file_buffer, roman_numeral(unit));
            if (battle_units[unit].side != 1)
                strcat(file_buffer, cohort_name);
            else
                strcat(file_buffer, " Unit");
            text_color = COLOR_WHITE;
            text_draw(file_buffer, corner.x + 5, corner.y + 5);
            itoa(battle_units[unit].strength, file_buffer, 10);
            strcat(file_buffer, unit_kind_names[battle_units[unit].kind]);
            text_draw(file_buffer, corner.x + 5, corner.y + line_height + 5);
            if (battle_units[unit].condition == 3) {
                text_color = COLOR_RED;
                text_draw("Panicked", corner.x + 5, corner.y + line_height * 2 + 5);
            } else {
                text_color = courage_colors[battle_units[unit].morale / 25];
                text_draw(courage_names[battle_units[unit].morale / 25], corner.x + 5, corner.y + line_height * 2 + 5);
            }
        } else {
            if (battle_units[unit].side == 1)
                strcpy(file_buffer, unit_kind_names[3]);
            else {
                strcpy(file_buffer, commanders[battle_commander].name);
                strcat(file_buffer, "\nCharisma:");
                strcat(file_buffer, itoa(commanders[battle_commander].leadership, number, 10));
                strcat(file_buffer, "\nVoice:");
                strcat(file_buffer, itoa(commanders[battle_commander].voice_range, number, 10));
            }
            window = text_box(file_buffer, 0, 0, 0, 0);
            width = (window.right += 7) - (window.left -= 7);
            height = (window.bottom += 7) - (window.top -= 7);
            if (screen.x < 159) {
                window.right = 317;
                window.left = 317 - width;
            } else {
                window.left = 2;
                window.right = width + 2;
            }
            draw_box(window.left, window.top = 24, window.right, window.bottom = height + 24, menu_color);
            text_color = COLOR_WHITE;
            text_draw_centered(file_buffer, (window.right + window.left) / 2, window.top + 7);
        }
    }
}
