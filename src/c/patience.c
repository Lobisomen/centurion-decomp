/* Land battle: units that charge without an order */
#include "game.h"

extern WORD battle_unit_count;
extern BattleUnit *battle_units;
WORD random_below(WORD limit);

EnemyArmy enemy_army;

BYTE charge_limits[16] = { 25, 20, 15, 10, 20, 15, 10, 5, 15, 10, 5, 0, 10, 5, 0, 0 };

/* 2:b57c - From round 16 on, an enemy unit may leave the formation and charge. Few units on the
 * field, high morale and high discipline all make this less likely. charge_limits is a row of 4
 * morale steps for each army size of 1-4, 5-8, 9-12 and 13 units; the last row has one more entry
 * for morale 100 and above. */
void battle_unit_lose_patience(WORD unit, WORD round)
{
    WORD units = 0, number;
    BYTE *limits;

    if (round > 15) {
        for (number = 1; number < battle_unit_count; number++)
            if (battle_units[number].condition != 4)
                units++;
        units = units > 13 ? 13 : units;
        limits = &charge_limits[(units - 1) & 0xfffc];
        if (battle_units[unit].condition == 1 &&
            random_below(100) > enemy_army.discipline - limits[(battle_units[unit].morale / 25)])
            battle_units[unit].condition = 2;
    }
}

void battle_unit_look(WORD unit, BYTE facing, BYTE *contents);
extern BYTE battle_commander;

/* 2:b613 - Give a unit the order to go for its nearest opponent: half of the way, first along the
 * longer side. If its own men are in the way it starts with the other side. The original forgets
 * that distances can be negative, so it often starts with the shorter side. */
void battle_unit_charge(WORD unit)
{
    BYTE first, second, half_rows, half_columns, row_facing, column_facing;
    BYTE contents[2];
    WORD distance, target = 0, shortest = 0xffff, other, row, column, number;
    int rows, columns;

    for (other = 1; other < battle_unit_count; other++)
        if (battle_units[other].side != battle_units[unit].side && battle_units[other].condition != 4 &&
            battle_units[other].condition != 3) {
            column = battle_units[other].cell.column;
            distance = (battle_units[unit].cell.column - column) * (battle_units[unit].cell.column - column);
            row = battle_units[other].cell.row;
            distance += (battle_units[unit].cell.row - row) * (battle_units[unit].cell.row - row);
            if (distance < shortest || distance == shortest && battle_units[other].kind == 3) {
                target = other;
                shortest = distance;
            }
        }
    if (target) {
        rows = battle_units[unit].cell.row - battle_units[target].cell.row;
        columns = battle_units[unit].cell.column - battle_units[target].cell.column;
        half_rows = (abs(rows) + 1) / 2;
        half_columns = (abs(columns) + 1) / 2;
        row_facing = 0;
        if (rows > 0)
            row_facing = 2;
        column_facing = 1;
        if (columns > 0)
            column_facing = 3;
        first = row_facing << 6 | half_rows;
        second = half_columns | column_facing << 6;
        if (columns > rows) {
            first ^= second;
            second ^= first;
            first ^= second;
        }
        if (first & 0x3f) {
            battle_units[unit].orders[0] = first;
            battle_unit_look(unit, first >> 6, contents);
            for (number = 0; number < 2; number++)
                if (contents[number] && battle_units[unit].side == battle_units[contents[number]].side)
                    battle_units[unit].orders[0] = second;
        } else
            battle_units[unit].orders[0] = second;
        battle_units[unit].must_turn = -1;
    } else
        battle_units[unit].orders[0] = 0x80;
}

extern BYTE battle_commander_unit;
extern Commander commanders[24];

/* 2:b7ee - Morale including the commander's influence: his leadership, minus one for every square
 * between him and the unit. */
BYTE battle_unit_morale(WORD unit)
{
    BYTE morale;
    int rows, columns;

    morale = battle_units[unit].morale;
    if (commanders[battle_commander].status == 0 && battle_units[unit].side == 0) {
        rows = abs(battle_units[battle_commander_unit].cell.row - battle_units[unit].cell.row);
        columns = abs(battle_units[battle_commander_unit].cell.column - battle_units[unit].cell.column);
        return max(commanders[battle_commander].leadership - columns - rows, 0) + morale;
    }
    return morale;
}
