/* Naval battle: one round, and the losses */
#include "game.h"

extern WORD text_color;
extern WORD roman_hit_remainder[3];
extern DrawTarget hidden_screen;
extern WORD draw_color;
void text_draw_number_right_on_field(long value, int x, int y, int width);
extern BYTE ship_type[2];
extern char ship_condition[2];
void roman_fleet_lose_ships(BYTE fleet);
extern CampaignTotals campaign_totals;
extern Legion legions[13];
extern BYTE difficulty[4];
WORD random_below(WORD limit);
void enemy_fleet_lose_ships(BYTE fleet);
void text_draw_number_on_field(long value, int x, int y, int width);
extern Fleet fleets[7];
extern WORD menu_color;
extern DrawTarget draw_target;
extern Invader invaders[14];
extern DrawTarget visible_screen;

WORD hits_on_enemy;
WORD hits_on_romans;
WORD roman_ship_total;
WORD enemy_ship_total;
WORD roman_men_total;
WORD enemy_men_total;

BYTE ship_hit_chance[4][3] = { { 5, 8, 12 }, { 4, 6, 10 }, { 3, 5, 8 }, { 2, 3, 5 } };
BYTE sunk_ship_hit_chance[4][3] = { { 2, 4, 6 }, { 2, 3, 5 }, { 1, 2, 4 }, { 1, 1, 2 } };
BYTE flagship_throws[4] = { 8, 6, 4, 2 };

/* 5:da7a - One round of losses for the two fleets behind the ships on the screen: the men, all
 * other ships and the ship on the screen get their throws. Returns whether one of the fleets is
 * destroyed. */
int naval_battle_round(BYTE roman_fleet, BYTE enemy_fleet)
{
    BYTE legion, chance;
    WORD place, ships, throws, type, number;

    roman_men_total = enemy_men_total = roman_ship_total = enemy_ship_total = hits_on_enemy = hits_on_romans = 0;
    legion = fleets[roman_fleet].legion;
    if (legion != 255) {
        roman_men_total = legions[legion].infantry + legions[legion].cavalry;
        for (number = 0; number < roman_men_total; number += 500)
            if (random_below(100) <= 5)
                hits_on_enemy++;
    }
    for (type = 0; type < 3; type++) {
        ships = fleets[roman_fleet].ships[type];
        roman_ship_total += ships;
        place = difficulty[3] * 3 + type;
        chance = ship_hit_chance[0][place];
        if (ship_condition[1] == 0)
            chance = sunk_ship_hit_chance[0][place];
        for (number = 0; number < ships; number++)
            if (random_below(100) <= chance)
                hits_on_enemy++;
    }
    if (roman_ship_total) {
        throws = flagship_throws[difficulty[3]];
        for (number = 0; number < throws; number++)
            if ((int)random_below(100) <= ship_condition[1] / 4)
                hits_on_enemy++;
    }
    legion = fleets[enemy_fleet].legion;
    if (legion != 255) {
        enemy_men_total = invaders[legion].army.cavalry + invaders[legion].army.infantry;
        for (number = 0; number < enemy_men_total; number += 500)
            if (random_below(100) <= 5)
                hits_on_romans++;
    }
    enemy_ship_total = fleets[enemy_fleet].ships[ship_type[0]];
    chance = ship_hit_chance[2][ship_type[0]];
    if (ship_condition[0] == 0)
        chance = sunk_ship_hit_chance[2][ship_type[0]];
    for (number = 0; number < enemy_ship_total; number++)
        if (random_below(100) <= chance)
            hits_on_romans++;
    if (enemy_ship_total)
        for (number = 0; number < 4; number++)
            if ((int)random_below(100) <= ship_condition[0] / 4)
                hits_on_romans++;
    if (roman_ship_total)
        roman_fleet_lose_ships(roman_fleet);
    if (enemy_ship_total)
        enemy_fleet_lose_ships(enemy_fleet);
    for (type = roman_ship_total = enemy_ship_total = 0; type < 3; type++) {
        roman_ship_total += fleets[roman_fleet].ships[type];
        enemy_ship_total += fleets[enemy_fleet].ships[type];
    }
    if (roman_ship_total && enemy_ship_total)
        return 0;
    return -1;
}

/* 5:dcb8 - Count the ships of both fleets and show the numbers. */
void naval_draw_totals(BYTE roman_fleet, BYTE enemy_fleet)
{
    WORD type;

    for (type = roman_ship_total = enemy_ship_total = 0; type < 3; type++) {
        roman_ship_total += fleets[roman_fleet].ships[type];
        enemy_ship_total += fleets[enemy_fleet].ships[type];
    }
    visible_screen.clip.bottom = hidden_screen.clip.bottom = draw_target.clip.bottom = 199;
    draw_color = menu_color;
    text_color = COLOR_BLACK;
    text_draw_number_on_field(roman_ship_total, 174, 187, 25);
    text_draw_number_right_on_field(enemy_ship_total, 144, 187, 25);
    visible_screen.clip.bottom = hidden_screen.clip.bottom = draw_target.clip.bottom = 185;
}

/* 5:dd58 - Sink Roman ships and drown the legion on board. The hits are spread over the three
 * types of ship; what is left over counts in the next round. `left`, `sunk` and `hits` are used
 * again for the cavalry, the men and the infantry. */
void roman_fleet_lose_ships(BYTE fleet)
{
    WORD left, lost, sunk, hits, type;
    BYTE legion;

    if (roman_ship_total) {
        legion = fleets[fleet].legion;
        sunk = 0;
        for (type = 0; type < 3; type++) {
            left = fleets[fleet].ships[type];
            hits = left * hits_on_romans + roman_hit_remainder[type];
            lost = hits / roman_ship_total;
            roman_hit_remainder[type] = hits % roman_ship_total;
            if (left >= lost)
                left -= lost;
            else {
                lost = fleets[fleet].ships[type];
                left = 0;
            }
            fleets[fleet].ships[type] = left;
            sunk += lost;
        }
        if (sunk) {
            campaign_totals.roman_ships_sunk += sunk;
            if (roman_men_total) {
                left = legions[legion].cavalry;
                lost = legions[legion].infantry;
                sunk = fleets[fleet].men_per_ship * sunk;
                hits = sunk * left / roman_men_total / 4;
                if (hits <= left)
                    left -= hits;
                else {
                    hits = left;
                    left = 0;
                }
                legions[legion].cavalry = left;
                sunk -= hits;
                if (sunk <= lost)
                    lost -= sunk;
                else {
                    sunk = lost;
                    lost = 0;
                }
                legions[legion].infantry = lost;
                campaign_totals.legionaries_killed += sunk + hits;
            }
        }
    }
}

/* 5:de7b - The same for the enemy. Only ships of the type that is fighting are sunk. `ships` and
 * `sunk` are used again for the cavalry and for the men. */
void enemy_fleet_lose_ships(BYTE fleet)
{
    WORD ships, sunk, infantry, elephants, cavalry_lost, elephants_lost;
    BYTE crew;

    crew = fleets[fleet].legion;
    ships = fleets[fleet].ships[ship_type[0]];
    sunk = hits_on_enemy;
    if (ships >= sunk)
        ships -= sunk;
    else {
        sunk = ships;
        ships = 0;
    }
    fleets[fleet].ships[ship_type[0]] = ships;
    if (sunk) {
        campaign_totals.enemy_ships_sunk += sunk;
        if (enemy_men_total) {
            ships = invaders[crew].army.cavalry;
            infantry = invaders[crew].army.infantry;
            elephants = invaders[crew].army.elephants;
            sunk = fleets[fleet].men_per_ship * sunk;
            elephants_lost = sunk * elephants / enemy_men_total / 8;
            if (elephants_lost <= elephants)
                elephants -= elephants_lost;
            else {
                elephants_lost = elephants;
                elephants = 0;
            }
            invaders[crew].army.elephants = elephants;
            sunk -= elephants_lost;
            cavalry_lost = sunk * ships / enemy_men_total / 4;
            if (cavalry_lost <= ships)
                ships -= cavalry_lost;
            else {
                cavalry_lost = ships;
                ships = 0;
            }
            invaders[crew].army.cavalry = ships;
            sunk -= cavalry_lost;
            if (sunk <= infantry)
                infantry -= sunk;
            else {
                sunk = infantry;
                infantry = 0;
            }
            invaders[crew].army.infantry = infantry;
            campaign_totals.enemies_killed += sunk + elephants_lost + cavalry_lost;
        }
    }
}
