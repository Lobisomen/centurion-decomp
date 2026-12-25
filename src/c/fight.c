/* Land battle: fighting and losses */
#include "game.h"

BYTE battle_unit_morale(WORD);
void battle_unit_set_action(WORD, BYTE);
WORD battle_attack_losses(BattleUnit *, BattleUnit *);
void battle_unit_look(WORD, BYTE, BYTE *);
void battle_side_lose_courage(BYTE);
int subtract_floored(int, int, int);
void battle_unit_retreat(WORD unit);
WORD random_below(WORD);
extern Commander commanders[24];

BYTE battle_commander;
WORD battle_fears_elephants[2];
BattleUnit *battle_units;
WORD battle_unit_count;
WORD *battle_strength_left;
BYTE battle_commander_unit;

BYTE unit_front[4] = { 2, 2, 2, 1 };
BYTE unit_depth[4] = { 2, 3, 2, 2 };
BYTE attack_resistance[3][3][4] = {
    { { 4, 8, 16, 8 }, { 32, 32, 64, 32 }, { 4, 8, 16, 8 } },
    { { 8, 16, 64, 16 }, { 16, 16, 16, 16 }, { 2, 8, 16, 8 } },
    { { 8, 16, 64, 16 }, { 8, 32, 64, 32 }, { 4, 8, 16, 8 } }
};
BYTE attack_strength_per_throw[3] = { 15, 2, 50 };

/* 2:b110 - A unit attacks every opponent right in front of it. Elephants trample their own side as
 * well, even while they flee. Units that have never met elephants should panic. But the original
 * looks at the side of the elephants instead of the side they attack, so it never happens. */
void battle_unit_fight(WORD unit)
{
    BYTE square, front, courage, facing;
    BYTE contents[2];
    WORD other;
    int hostile, losses, left;

    if (battle_units[unit].strength && (battle_units[unit].kind == 1 || battle_units[unit].condition != 3) &&
        battle_units[unit].condition != 4) {
        front = unit_front[battle_units[unit].kind];
        battle_unit_look(unit, battle_units[unit].facing, contents);
        for (square = 0; square < front; square++) {
            other = contents[square];
            if ((BYTE)other && (BYTE)other != 0xff && (BYTE)other != 0xfe) {
                hostile = 0;
                if (battle_units[other].side != battle_units[unit].side)
                    hostile = -1;
                if (battle_units[unit].kind == 1)
                    hostile = -1;
                if (hostile) {
                    battle_unit_set_action(unit, 3);
                    if (battle_units[unit].kind == 1 && battle_fears_elephants[battle_units[unit].side]) {
                        courage = subtract_floored(battle_unit_morale(other), 25, 0);
                        if (random_below(100) > courage) {
                            battle_units[other].condition = 3;
                            battle_unit_retreat(other);
                        }
                    }
                    if (battle_units[other].action == 0 && battle_units[unit].condition < 3) {
                        facing = (battle_units[unit].facing + 2) & 3;
                        if (facing != battle_units[other].facing) {
                            battle_units[other].must_turn = -1;
                            battle_units[other].orders[0] = facing << 6 | 1;
                        }
                    }
                    left = battle_strength_left[other];
                    if (battle_units[other].kind == 3) {
                        battle_units[other].strength--;
                        if (battle_units[other].strength == 0) {
                            battle_unit_set_action(other, 4);
                            battle_side_lose_courage(battle_units[other].side);
                            if (battle_units[other].side == 0)
                                commanders[battle_commander].status = 2;
                        }
                    } else {
                        if (battle_units[unit].kind == 3)
                            losses = 0;
                        else
                            losses = battle_attack_losses(&battle_units[unit], &battle_units[other]);
                        left -= losses;
                        if (left < 0)
                            left = 0;
                    }
                    battle_strength_left[other] = left;
                }
            }
        }
    }
}

extern BYTE difficulty[4];

/* 2:b349 - Losses that one unit causes with an attack: one throw of the dice for each full group of
 * attackers, and one more. Only elephants can get away without any. The easiest level helps the
 * Romans, the two hardest ones help their enemy. */
WORD battle_attack_losses(BattleUnit *attacker, BattleUnit *defender)
{
    BYTE resistance;
    WORD losses = 0, throws, limit, number;

    resistance = attack_resistance[attacker->kind][defender->kind][(attacker->facing - defender->facing) & 3];
    switch (difficulty[0]) {
    case 0:
        if (defender->side == 0)
            resistance = resistance * 3 / 2;
        break;
    case 2:
        if (defender->side == 1)
            resistance = resistance * 5 / 4;
        break;
    case 3:
        if (defender->side == 1)
            resistance = resistance * 3 / 2;
        break;
    }
    limit = 64 / resistance;
    throws = attacker->strength / attack_strength_per_throw[attacker->kind] + 1;
    for (number = 0; number < throws; number++)
        losses += random_below(limit + 1);
    if (defender->kind != 1)
        losses = losses < 1 ? 1 : losses;
    return losses;
}

/* 2:b435 - Take over what is left of each unit after a round of fighting. Units with heavy losses
 * may flee, and elephants panic easily. */
void battle_apply_losses(void)
{
    WORD unit, morale;
    int losses;

    for (unit = 1; unit < battle_unit_count; unit++)
        if (battle_units[unit].strength && battle_units[unit].kind != 3) {
            losses = battle_units[unit].strength - battle_strength_left[unit];
            if (losses * 16 > battle_units[unit].strength) {
                battle_units[unit].morale = (char)(battle_units[unit].morale - losses / 2) < 0 ? 0 : (char)(battle_units[unit].morale - losses / 2);
                if (battle_units[unit].morale < 50) {
                    morale = battle_unit_morale(unit);
                    if (random_below(100) > morale * 2) {
                        battle_units[unit].condition = 3;
                        battle_unit_retreat(unit);
                    }
                }
            } else if (battle_units[unit].kind == 1 && losses && random_below(100) > 75) {
                battle_units[unit].condition = 3;
                battle_unit_retreat(unit);
            }
            battle_units[unit].strength = battle_strength_left[unit];
            if (battle_units[unit].strength == 0)
                battle_unit_set_action(unit, 4);
        }
}

/* 2:b515 - The commander of a side has fallen: every unit loses courage and may flee. */
void battle_side_lose_courage(BYTE side)
{
    WORD unit;

    for (unit = 1; unit < battle_unit_count; unit++)
        if (battle_units[unit].side == side && battle_units[unit].condition != 4) {
            battle_units[unit].morale = subtract_floored(battle_units[unit].morale, 15, 0);
            if (battle_units[unit].morale < (char)random_below(100)) {
                battle_units[unit].condition = 3;
                battle_unit_retreat(unit);
            }
        }
}
