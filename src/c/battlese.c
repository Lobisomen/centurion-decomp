/* Land battle: setting up the armies, and how the units move */
#include "game.h"

extern Formation *formations[5];
extern BYTE battle_start_sound;
extern BYTE unit_depth[4];
extern BattleUnit *battle_units;
extern WORD battle_unit_count;
void heap_free(void *block);
extern BYTE battle_sound;
extern WORD *battle_strength_left;
int archive_load(char *name, Archive *archive, ArchiveItem *item);
extern BYTE battle_commander_unit;
extern BYTE unit_front[4];
extern BYTE unit_first_animation[4][2];
extern BYTE *enemy_plan_chances[6][5];
BYTE battle_unit_obstacle(BattleUnit *unit, WORD number);
extern BattlePlan battle_plans[5][5];
extern Province provinces[27];
void * heap_reserve_cleared(WORD, WORD);
WORD random_below(WORD limit);
void sound_free(BYTE number);
void battle_side_form_up(BYTE facing, BYTE side, BYTE formation);
extern BYTE formation_chances[6][4][5];
extern Legion legions[13];
extern EnemyArmy enemy_army;
void battle_unit_put(WORD);
WORD menu_choose(Menu *menu, WORD item);
extern BYTE *battle_plan_orders;
void battle_draw(void);
int battle_pictures_load(WORD province);
void battle_pictures_free(void);
void battle_map_block(int, int);
void battle_units_add(WORD, int, BYTE, BYTE, BYTE, BYTE);
void archive_item_free(ArchiveItem *item);
extern char empty_text[1];
void battle_draw_background(void);
extern BYTE difficulty[4];
void sound_load(BYTE number);
void menu_draw(Menu *, int);
int archive_open(WORD, Archive *);
void cursor_hide(void);
void battle_side_give_orders(BYTE, BattlePlan *);
void screen_show_area(int, int, int, int);
void screen_save_area(int, int, int, int);
int battle_armies_create(WORD legion);
void archive_close(Archive *);

BYTE enemy_formation;
BYTE roman_formation;
BYTE enemy_plan;
BYTE roman_plan;
BYTE enemy_charges_later;
BYTE *battle_map;
WORD battle_side_moved[2];

static WORD battle_next_unit;

MenuItem formation_menu_items[4] = {
    { "Balanced Army", 66, 0, { 6, 23, 138, 33 } },
    { "Wedge", 87, 0, { 6, 33, 138, 43 } },
    { "Strong Right", 82, 0, { 6, 43, 138, 53 } },
    { "Strong Left", 76, 0, { 6, 53, 138, 63 } }
};
MenuItem battle_plan_items[5] = {
    { empty_text, 49, 0, { 6, 23, 138, 33 } },
    { empty_text, 50, 0, { 6, 33, 138, 43 } },
    { empty_text, 51, 0, { 6, 43, 138, 53 } },
    { empty_text, 52, 0, { 6, 53, 138, 63 } },
    { "Stand Fast", 53, 0, { 6, 63, 138, 73 } }
};
Menu formation_menu = { 2, 2, 106, 82, 0, formation_menu_items, "Choose Formation", 4, 255, 65535 };
Menu battle_plan_menu = { 2, 2, 106, 82, 0, battle_plan_items, "Choose Tactic", 5, 255, 65535 };
BYTE elephant_rows[5][6] = {
    { 23, 21, 25, 19, 27, 17 },
    { 26, 18, 28, 16, 30, 14 },
    { 21, 23, 19, 25, 17, 27 },
    { 21, 23, 19, 25, 17, 27 },
    { 24, 20, 26, 18, 28, 16 }
};
BYTE elephant_columns[5] = { 18, 19, 21, 21, 18 };
WORD enemy_unit_count = 0;
WORD roman_unit_count = 0;
WORD cohort_minimum[4] = { 500, 400, 300, 200 };
char turn_rows[4][4] = { { 0, 0, 0, 0 }, { 0, 0, -1, 0 }, { 0, 1, 0, 1 }, { 0, 0, -1, 0 } };
char turn_columns[4][4] = { { 0, 0, 0, -1 }, { 0, 0, 0, 0 }, { 0, 0, 0, -1 }, { 1, 0, 1, 0 } };

/* 2:be6c - Get everything ready for a battle against `enemy_army`: load it, set up both armies on
 * the empty `battle_map`, and let the player choose a formation and a plan. False if there will be
 * no battle, because the player has pressed Escape in a menu or something is missing. If the file
 * with the orders is missing, the original goes on with unrelated memory. The same happens when it
 * looks for the chances of an army without any men, which counts as a small one here. */
int battle_prepare(WORD province, WORD legion)
{
    ArchiveItem orders;
    Archive archive;
    BYTE *chances;
    WORD number, sum, roll;
    BYTE tactics, size;

    enemy_formation = 255;
    for (number = sum = 0; number < 19; number++)
        battle_map_block(18 - number, number);
    for (number = 0; number < 24; number++) {
        battle_map_block(number, number + 23);
        battle_map_block(43 - number, 23 - number);
    }
    for (number = 0; number < 20; number++)
        battle_map_block(number + 24, 47 - number);
    for (number = 19; number <= 21; number++)
        battle_map_block(0, number);
    battle_map_block(19, 0);
    if (battle_pictures_load(province) == 0) {
        battle_pictures_free();
        return 0;
    }
    sound_load(battle_start_sound);
    sound_load(battle_sound);
    if (archive_open(2, &archive)) {
        archive_load("tactics.lzw", &archive, &orders);
        battle_plan_orders = orders.data;
        archive_close(&archive);
    }
    battle_draw_background();
    screen_save_area(0, 0, 319, 199);
    cursor_hide();
    menu_draw(&formation_menu, 2);
    if (battle_armies_create(legion) == 0) {
        battle_pictures_free();
        sound_free(battle_start_sound);
        sound_free(battle_sound);
        archive_item_free(&orders);
        return 0;
    }
    tactics = provinces[enemy_army.nation].tactics;
    size = (enemy_unit_count - 2) / 4;
    roll = random_below(100);
    do {
        enemy_formation++;
        sum += formation_chances[tactics][size][enemy_formation];
    } while (sum <= roll);
    roman_formation = menu_choose(&formation_menu, 0);
    if (roman_formation == 255) {
        sound_free(battle_start_sound);
        sound_free(battle_sound);
        battle_pictures_free();
        heap_free(battle_units);
        heap_free(battle_strength_left);
        archive_item_free(&orders);
        return 0;
    }
    battle_side_form_up(2, 0, roman_formation);
    battle_side_form_up(0, 1, enemy_formation);
    screen_show_area(0, 0, 319, 199);
    battle_draw();
    screen_save_area(0, 0, 319, 199);
    for (number = 0; number < 4; number++)
        battle_plan_menu.items[number].text = battle_plans[roman_formation][number].name;
    chances = enemy_plan_chances[tactics][enemy_formation];
    if (chances) {
        roll = random_below(100);
        sum = 0;
        enemy_plan = 255;
        do {
            enemy_plan++;
            sum += chances[roman_formation * 5 + enemy_plan];
        } while (sum <= roll);
    } else
        enemy_plan = random_below(4);
    enemy_charges_later = battle_plans[enemy_formation][enemy_plan].charges_later;
    menu_draw(&battle_plan_menu, 2);
    roman_plan = menu_choose(&battle_plan_menu, 0);
    if (roman_plan == 255) {
        sound_free(battle_start_sound);
        sound_free(battle_sound);
        battle_pictures_free();
        heap_free(battle_units);
        heap_free(battle_strength_left);
        archive_item_free(&orders);
        return 0;
    }
    screen_show_area(0, 0, 319, 199);
    battle_side_give_orders(0, &battle_plans[roman_formation][roman_plan]);
    battle_side_give_orders(1, &battle_plans[enemy_formation][enemy_plan]);
    archive_item_free(&orders);
    return -1;
}

/* 2:c14e - Close off one square. Positions outside the map are ignored. */
void battle_map_block(int row, int column)
{
    BYTE *line;

    if (row >= 0 && row < 48 && column >= 0 && column < 48) {
        line = battle_map + row * 48;
        line[column] = 0xfe;
    }
}

/* 2:c183 - Divide a legion and `enemy_army` into units. A legion has 12 cohorts, or fewer if they
 * would be too small. At the easier levels, the player gets fewer but stronger ones. False if there
 * is not enough memory. */
int battle_armies_create(WORD legion)
{
    WORD cohort, least;
    BYTE morale;

    least = cohort_minimum[difficulty[0]];
    cohort = (legions[legion].infantry + 11) / 12;
    if (cohort < least)
        cohort = least;
    if (cohort > 500)
        cohort = 500;
    enemy_unit_count = (enemy_army.elephants + 19) / 20 + 1;
    enemy_unit_count += (enemy_army.cavalry + 149) / 150;
    enemy_unit_count += (enemy_army.infantry + 499) / 500;
    roman_unit_count = (legions[legion].cavalry + 149) / 150 + 1;
    roman_unit_count += (legions[legion].infantry + cohort - 1) / cohort;
    battle_unit_count = roman_unit_count + enemy_unit_count + 1;
    battle_units = heap_reserve_cleared(battle_unit_count, 18);
    if (battle_units == 0)
        return 0;
    battle_strength_left = heap_reserve_cleared(battle_unit_count, 2);
    if (battle_strength_left == 0) {
        heap_free(battle_units);
        return 0;
    }
    battle_next_unit = 1;
    morale = legions[legion].morale;
    battle_units_add(legions[legion].cavalry, 150, 0, 3, 0, morale);
    battle_units_add(legions[legion].infantry, cohort, 2, 3, 0, morale);
    battle_commander_unit = battle_next_unit;
    battle_units_add(5, 5, 3, 3, 0, morale);
    battle_units_add(enemy_army.elephants, 20, 1, 1, 1, morale = enemy_army.morale);
    battle_units_add(enemy_army.cavalry, 150, 0, 1, 1, morale);
    battle_units_add(enemy_army.infantry, 500, 2, 1, 1, morale);
    battle_units_add(5, 5, 3, 1, 1, morale);
    return -1;
}

void battle_cell_place(BattleCell *, BYTE, BattleCell *, BattleCell *);

/* 2:c322 - Put an army on the battlefield. Each unit remembers its place in its first order until
 * the battle plan is known (see battle_side_give_orders). The original goes one place too far. With
 * more than 17 units, it takes the origin of the Romans for another place, and that one is beyond
 * the edge of the battlefield. */
void battle_side_form_up(BYTE facing, BYTE side, BYTE formation)
{
    BYTE kind, place;
    WORD unit, next, number;
    int placed;
    BattleCell *places;
    BattleCell origin;

    next = 0;
    places = formations[formation]->places;
    origin = formations[formation]->origins[side];
    if (side == 1) {
        unit = 0;
        for (number = 1; number < battle_unit_count; number++)
            if (battle_units[number].kind == 1) {
                battle_units[number].cell.row = elephant_rows[formation][unit];
                battle_units[number].cell.column = elephant_columns[formation];
                battle_unit_put(number);
                battle_units[number].orders[0] = 0xfe;
                unit++;
            }
    }
    unit = 1;
    for (number = 0; number < 4; number++) {
        if (unit > battle_unit_count)
            break;
        for (; unit < battle_unit_count; unit++)
            if (battle_units[unit].side == side && battle_units[unit].kind == 0 && battle_units[unit].cell.row == 0 &&
                battle_units[unit].cell.column == 0) {
                battle_cell_place(&battle_units[unit].cell, facing, &places[formations[formation]->cavalry_places[number]], &origin);
                if (side == 1) {
                    battle_units[unit].cell.row--;
                    battle_units[unit].cell.column--;
                }
                battle_units[unit].orders[0] = formations[formation]->cavalry_places[number];
                battle_unit_put(unit);
                unit++;
                break;
            }
    }
    for (number = 1; number < battle_unit_count; number++)
        if (battle_units[number].side == side && battle_units[number].orders[0] == 0x80) {
            placed = 0;
            while (placed == 0) {
                kind = battle_units[number].kind;
                if (next > 17)
                    break;
                if (kind == 3) {
                    place = 16;
                    placed = -1;
                } else {
                    place = next;
                    next++;
                }
                battle_cell_place(&battle_units[number].cell, facing, &places[place], &origin);
                if (side == 1) {
                    battle_units[number].cell.row += 1 - unit_front[kind];
                    if (kind != 2)
                        battle_units[number].cell.column--;
                }
                if (battle_unit_obstacle(&battle_units[number], number) == 0)
                    placed = -1;
            }
            if (placed) {
                battle_units[number].orders[0] = place;
                battle_unit_put(number);
            }
        }
}

/* 2:c555 - Give all units of a side the orders of a battle plan. A unit's first order holds its
 * place in the formation until then. The table is made for the Romans; the enemy does the same in
 * the opposite direction. */
void battle_side_give_orders(BYTE side, BattlePlan *plan)
{
    BYTE facing, place, distance;
    WORD number;
    BYTE order;
    WORD unit;

    for (unit = 1; unit < battle_unit_count; unit++)
        if (battle_units[unit].side == side) {
            place = battle_units[unit].orders[0];
            battle_units[unit].orders[0] = 0x80;
            if (place == 0xfe)
                battle_units[unit].orders[0] = 0x4b;
            else
                for (number = 0; number < 3; number++)
                    if (plan->orders[number] != 0xffff) {
                        order = battle_plan_orders[place + plan->orders[number]];
                        facing = order >> 6;
                        distance = order & 0x3f;
                        if (battle_units[unit].side == 1)
                            facing = (facing + 2) & 3;
                        battle_units[unit].orders[number] = facing << 6 | distance;
                    } else
                        battle_units[unit].orders[number] = 0x80;
            battle_units[unit].condition = 1;
        }
}

/* 2:c61c - Set up `count` men, or elephants, in units of `unit_size`. */
void battle_units_add(int count, int unit_size, BYTE kind, BYTE facing, BYTE side, BYTE morale)
{
    WORD number;

    while (count > 0) {
        battle_units[battle_next_unit].side = side;
        battle_units[battle_next_unit].kind = kind;
        battle_units[battle_next_unit].facing = facing;
        battle_units[battle_next_unit].must_turn = -1;
        battle_units[battle_next_unit].strength = unit_size > count ? count : unit_size;
        count -= unit_size;
        battle_units[battle_next_unit].morale = morale;
        battle_units[battle_next_unit].condition = 0;
        battle_units[battle_next_unit].step = 0;
        battle_units[battle_next_unit].animation = unit_first_animation[kind][side];
        battle_units[battle_next_unit].action = 0;
        battle_units[battle_next_unit].next_action = 0;
        for (number = 0; number < 3; number++)
            battle_units[battle_next_unit].orders[number] = 0x80;
        battle_next_unit++;
    }
}

/* 2:c745 - Position of a unit in a formation. Formations are stored for an army with facing 2; any
 * other facing uses them mirrored through the origin. */
void battle_cell_place(BattleCell *result, BYTE side, BattleCell *offset, BattleCell *base)
{
    *result = *base;
    if (side == 2) {
        result->row += offset->row;
        result->column += offset->column;
    } else {
        result->row -= offset->row;
        result->column -= offset->column;
    }
}

void battle_unit_lift(WORD);

/* 2:c782 - The opposite of battle_cell_to_screen. */
void battle_cell_from_screen(Point *screen, BattleCell *cell)
{
    int x, y, row, column;

    y = (screen->y - 2) * 2;
    x = screen->x - 4;
    row = (y + x) / 16;
    column = y - x;
    if (column < 0)
        column -= 15;
    cell->row = row;
    column = column / 16 + 20;
    cell->column = column;
}

/* 2:c7e0 - The battlefield is drawn at an angle: moving down a row goes right and down on the
 * screen, moving along a column goes left and down. */
void battle_cell_to_screen(BattleCell *cell, Point *screen)
{
    int row = cell->row, column = cell->column;

    screen->x = (row - column) * 8 + 164;
    screen->y = (row + column) * 4 - 74;
}

/* 2:c817 - Is something other than unit `number` in the squares that `unit` covers? Returns
 * BATTLE_MAP_EMPTY if not, else BATTLE_CELL_BLOCKED for the edge of the battlefield or
 * BATTLE_CELL_OTHER for a unit, whichever is found last. */
BYTE battle_unit_obstacle(BattleUnit *unit, WORD number)
{
    BYTE columns, content, rows, column, row, obstacle;

    obstacle = 0;
    columns = unit_front[unit->kind];
    rows = unit_depth[unit->kind];
    if (unit->facing == 3 || unit->facing == 1) {
        columns ^= rows;
        rows ^= columns;
        columns ^= rows;
    }
    for (row = 0; row < rows; row++)
        for (column = 0; column < columns; column++) {
            content = battle_map[(BYTE)(unit->cell.row + row) * 48 + (BYTE)(unit->cell.column + column)];
            if (content == 0xfe)
                obstacle = content;
            else if (content && content != number)
                obstacle = 0xff;
        }
    return obstacle;
}

/* 2:c8c0 - The same, but units of its own side do not count. */
BYTE battle_unit_opponent(BattleUnit *unit)
{
    BYTE column, content, side, columns, row, rows;
    char obstacle;

    obstacle = 0;
    columns = unit_front[unit->kind];
    rows = unit_depth[unit->kind];
    if (unit->facing == 3 || unit->facing == 1) {
        columns ^= rows;
        rows ^= columns;
        columns ^= rows;
    }
    side = unit->side;
    for (row = 0; row < rows; row++)
        for (column = 0; column < columns; column++) {
            content = battle_map[(BYTE)(unit->cell.row + row) * 48 + (BYTE)(unit->cell.column + column)];
            if (content == 0xfe)
                obstacle = content;
            else if (content && battle_units[content].side != side)
                obstacle = 0xff;
        }
    return obstacle;
}

void battle_unit_charge(WORD);
void battle_unit_set_action(WORD unit, BYTE action);

/* 2:c978 - What is on the squares right in front of a unit when it looks in some direction?
 * `contents` gets one entry for each square of its front. */
void battle_unit_look(WORD unit, BYTE facing, BYTE *contents)
{
    BYTE depth, row, front;
    WORD number;
    BYTE column;

    front = unit_front[battle_units[unit].kind];
    depth = unit_depth[battle_units[unit].kind];
    row = battle_units[unit].cell.row;
    column = battle_units[unit].cell.column;
    switch (facing) {
    case 0:
        for (number = 0; number < front; number++)
            contents[number] = battle_map[(WORD)(row + depth) * 48 + column + number];
        break;
    case 1:
        for (number = 0; number < front; number++)
            contents[number] = battle_map[row * 48 + column + depth + number * 48];
        break;
    case 2:
        for (number = 0; number < front; number++)
            contents[number] = battle_map[48 * row + column + number - 48];
        break;
    case 3:
        for (number = 0; number < front; number++)
            contents[number] = battle_map[row * 48 + column + number * 48 - 1];
        break;
    }
}

/* 2:ca85 - Put a unit on the map, on the squares that are free. A unit that touches the edge of the
 * battlefield has left it. */
void battle_unit_put(WORD unit)
{
    BYTE column, place_row, row, place_column, columns, rows;

    if (battle_units[unit].condition != 4) {
        rows = unit_front[battle_units[unit].kind];
        columns = unit_depth[battle_units[unit].kind];
        if (battle_units[unit].facing == 2 || battle_units[unit].facing == 0) {
            rows ^= columns;
            columns ^= rows;
            rows ^= columns;
        }
        for (row = 0; row < rows; row++)
            for (column = 0; column < columns; column++) {
                place_row = battle_units[(WORD)unit].cell.row + row;
                place_column = battle_units[unit].cell.column + column;
                if (battle_map[place_row * 48 + place_column] == 0)
                    battle_map[place_row * 48 + place_column] = unit;
                if (battle_map[place_row * 48 + place_column] == 0xfe) {
                    battle_units[unit].condition = 4;
                    battle_unit_lift(unit);
                    return;
                }
            }
    }
}

/* 2:cb6c - Take a unit off the map. */
void battle_unit_lift(WORD unit)
{
    BYTE column, place_column, place_row, row, rows, columns;

    rows = unit_front[battle_units[unit].kind];
    columns = unit_depth[battle_units[unit].kind];
    if (battle_units[unit].facing == 2 || battle_units[unit].facing == 0) {
        rows ^= columns;
        columns ^= rows;
        rows ^= columns;
    }
    for (row = 0; row < rows; row++)
        for (column = 0; column < columns; column++) {
            place_row = battle_units[unit].cell.row + row;
            place_column = battle_units[unit].cell.column + column;
            if (battle_map[place_row * 48 + place_column] == (BYTE)unit)
                battle_map[place_row * 48 + place_column] = 0;
        }
}

/* 2:cc1e - Order that brings a unit closer to a square: straight along the longer side, for the
 * length of that side. */
BYTE battle_order_towards(WORD unit, BYTE row, BYTE column)
{
    BYTE facing, distance;
    int rows, columns, row_distance, column_distance;

    facing = 0;
    rows = battle_units[unit].cell.row - row;
    columns = battle_units[unit].cell.column - column;
    row_distance = abs(rows);
    column_distance = abs(columns);
    distance = column_distance < row_distance ? row_distance : column_distance;
    if (distance)
        if (column_distance <= row_distance) {
            facing = 2;
            if (row_distance != rows)
                facing = 0;
        } else {
            facing = 3;
            if (column_distance != columns)
                facing = 1;
        }
    return facing << 6 | distance;
}

/* 2:ccac - Turn a unit to where its first order leads. Infantry does it at once. */
void battle_unit_turn(WORD unit)
{
    BYTE old, wanted;
    BattleCell cell;

    if ((battle_units[unit].orders[0] & 0x3f) == 0)
        battle_units[unit].must_turn = 0;
    else {
        battle_unit_lift(unit);
        old = battle_units[unit].facing;
        wanted = (char)battle_units[unit].orders[0] >> 6 & 3;
        if (wanted != old)
            if (battle_units[unit].kind != 2) {
                wanted = (char)battle_units[unit].orders[0] >> 6 & 3;       /* a second time, as in the original */
                battle_units[unit].facing = abs(wanted - old) == 2 ? (wanted + old) / 2 : wanted;
                cell = battle_units[unit].cell;
                if (battle_units[unit].kind == 1 || battle_units[unit].kind == 3) {
                    battle_units[unit].cell.row += turn_rows[old][battle_units[unit].facing];
                    battle_units[unit].cell.column += turn_columns[old][battle_units[unit].facing];
                }
                if (battle_unit_obstacle(&battle_units[unit], unit) == 0xff) {
                    battle_units[unit].cell = cell;
                    battle_units[unit].facing = old;
                    battle_unit_set_action(unit, 0);
                } else {
                    if (battle_units[unit].facing == wanted)
                        battle_units[unit].must_turn = 0;
                    battle_unit_set_action(unit, old << 4 | 2);
                }
            } else {
                battle_units[unit].must_turn = 0;
                battle_units[unit].facing = wanted;
                battle_unit_set_action(unit, 0);
            }
        else
            battle_units[unit].must_turn = 0;
        battle_unit_put(unit);
    }
}

/* 2:cdf7 - A unit follows its first order for one square. Returns false if it stays where it is and
 * can fight. Units that reach either end of the battlefield are gone. */
int battle_unit_march(WORD unit)
{
    BYTE distance, facing;
    BYTE contents[2];
    BattleCell cell;
    WORD number;
    int moved = 0, alone;

    if (battle_units[unit].strength && battle_units[unit].condition != 4 && battle_units[unit].action != 4 &&
        (battle_units[unit].action & 15) != 2) {
        distance = battle_units[unit].orders[0] & 0x3f;
        if (battle_units[unit].orders[0] != 0x80 && distance) {
            cell = battle_units[unit].cell;
            battle_unit_lift(unit);
            facing = (char)battle_units[unit].orders[0] >> 6 & 3;
            switch (facing) {
            case 0:
                battle_units[unit].cell.row++;
                break;
            case 1:
                battle_units[unit].cell.column++;
                break;
            case 2:
                battle_units[unit].cell.row--;
                break;
            case 3:
                battle_units[unit].cell.column--;
                break;
            }
            distance--;
            battle_unit_set_action(unit, 1);
            if (battle_units[unit].condition == 3 && battle_units[unit].kind != 1) {
                if (battle_unit_opponent(&battle_units[unit]) == 0xff) {
                    distance++;
                    battle_units[unit].cell = cell;
                    battle_unit_set_action(unit, 0);
                } else
                    moved = -1;
            } else if (battle_unit_obstacle(&battle_units[unit], unit) == 0xff) {
                distance++;
                battle_units[unit].cell = cell;
                battle_unit_look(unit, battle_units[unit].facing, contents);
                alone = -1;
                for (number = 0; number < 2; number++)
                    if (contents[number] && battle_units[unit].side != battle_units[contents[number]].side)
                        alone = 0;
                if (alone && battle_units[unit].condition == 2) {
                    battle_unit_set_action(unit, 0);
                    battle_units[unit].orders[0] = 0x80;
                    battle_unit_charge(unit);
                    facing = (char)battle_units[unit].orders[0] >> 6 & 3;
                    distance = battle_units[unit].orders[0] & 0x3f;
                } else
                    battle_unit_set_action(unit, 0);
            } else
                moved = -1;
            if (distance == 0) {
                battle_units[unit].must_turn = -1;
                if (battle_units[unit].condition == 2) {
                    battle_unit_charge(unit);
                    moved = -1;
                } else {
                    battle_units[unit].orders[0] = battle_units[unit].orders[1];
                    battle_units[unit].orders[1] = battle_units[unit].orders[2];
                    battle_units[unit].orders[2] = 0x80;
                }
            } else
                battle_units[unit].orders[0] = facing << 6 | distance;
            battle_unit_put(unit);
            if (battle_units[unit].cell.column == 1 || battle_units[unit].cell.column == 44) {
                battle_units[unit].condition = 4;
                battle_unit_lift(unit);
            }
            battle_side_moved[battle_units[unit].side] = moved;
            return moved;
        }
        if (battle_units[unit].condition == 2) {
            battle_unit_charge(unit);
            return -1;
        }
    }
    return 0;
}

/* 2:d042 - Elephants in panic run straight on for two squares, or sometimes in any other direction. */
void battle_unit_run_wild(WORD unit)
{
    BYTE before;
    WORD facing;

    if (battle_units[unit].strength) {
        before = battle_units[unit].facing;
        battle_unit_lift(unit);
        if (random_below(3) == 0)
            facing = random_below(4);
        else
            facing = before;
        if (before != facing)
            battle_units[unit].must_turn = -1;
        battle_units[unit].orders[1] = facing << 6 | 2;
        battle_unit_put(unit);
    }
}

/* 2:d0be - Order a unit back to its own edge of the battlefield. */
void battle_unit_retreat(WORD unit)
{
    BYTE facing, distance;

    if (battle_units[unit].condition != 4) {
        if (battle_units[unit].side == 1) {
            facing = 3;
            distance = battle_units[unit].cell.column;
        } else {
            facing = 1;
            distance = 44 - battle_units[unit].cell.column;
        }
        battle_units[unit].orders[0] = facing << 6 | distance;
        if (battle_units[unit].facing != facing)
            battle_units[unit].must_turn = -1;
    }
}
