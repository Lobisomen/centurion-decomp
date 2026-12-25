/* Land battle: its course from beginning to end */
#include "game.h"

extern WORD battle_unit_count;
int battle_unit_march(WORD unit);
extern Legion legions[13];
extern WORD menu_color;
extern BYTE enemy_formation;
extern char *leader_names[27];
extern BYTE battle_commander;
void mouse_move_to(WORD, int);
extern WORD battle_fears_elephants[2];
extern EnemyArmy enemy_army;
extern BYTE roman_formation;
extern BYTE battle_sound;
extern BYTE map_links[37][8];
extern BattleUnit *battle_units;
extern BYTE enemy_charges_later;
extern BattlePlan battle_plans[5][5];
void battle_unit_turn(WORD unit);
extern BYTE enemy_plan;
void legion_appoint_commander(WORD);
extern CampaignCounts campaign_counts;
extern WORD text_color;
void text_draw_centered(char *text, int x, int y);
extern BYTE sound_on;
void battle_draw_clear(void);
extern Commander commanders[24];
extern BYTE *battle_map;
extern Province provinces[27];
extern WORD *battle_strength_left;
extern WORD battle_side_moved[2];
char * roman_numeral(WORD number);
extern char *area_names[37];
Rect text_box(char *text, int min_width, WORD extra_lines, int x, int y);
extern char file_buffer[1024];
void battle_unit_animate(WORD unit);
extern BYTE roman_plan;
void mouse_poll(void);
extern Invader invaders[14];
int text_width(char *);
int subtract_floored(int, int, int);
void draw_box(int left, int top, int right, int bottom, WORD color);
void battle_unit_lose_patience(WORD unit, WORD round);
extern BYTE battle_start_sound;
void text_draw_number_right(long value, int x, int y);
extern CampaignTotals campaign_totals;
void timer0_start(void);
void battle_draw_add(WORD unit, WORD advance);
void battle_pictures_free(void);
void battle_draw_arrange(void);
void heap_free(void *);
int add_capped(int value, int amount, int maximum);
extern char roman_text[13];
int battle_prepare(WORD province, WORD legion);
void * heap_reserve_cleared(WORD count, WORD size);
WORD timer_elapsed(WORD timer);
int battle_finish(WORD province, WORD legion);
void cursor_pop(void);
void battle_draw_units(void);
void draw_to_hidden_screen(void);
void confirm_wait(void);
void battle_unit_run_wild(WORD);
void battle_draw_background(void);
void cursor_push(WORD change);
int battle_is_over(void);
void mouse_limit_x(int left, int right);
void battle_interrupt(void);
void battle_apply_losses(void);
BYTE screen_flip_end(void);
void legion_destroy(WORD);
void battle_unit_fight(WORD unit);
BYTE screen_flip(void);
void sound_stop(void);
void timer0_wait(WORD);
void mouse_poll_presses(WORD button);
void sound_play(BYTE number);
void mouse_limit_y(int, int);
void text_draw_number(long value, int x, int y);
void sound_free(BYTE number);
void timer_start(WORD);

static BYTE battle_still_rounds[2];
static BYTE battle_quiet_rounds;

/* 2:df54 - Fight a whole battle on land: a legion against an invader, or against the people of the
 * province if there is NO_INVADER. Returns whether the Romans have won. An invader that is not
 * active any more counts as beaten. If the battle cannot begin, or the player gives up in one of
 * the menus before it, this is no victory, but nobody has lost anything. All of these count as
 * battles in `campaign_counts`. If there is no memory for the map, the original goes on without it,
 * and crashes or fights with what is left of the last battle. */
int land_battle_run(WORD province, WORD legion, WORD invader)
{
    int won = 0;
    WORD round, unit, side;

    sound_stop();
    battle_commander = legions[legion].commander;
    campaign_counts.battles++;
    round = 0;
    cursor_push(0);
    if (invader == 0xff) {
        enemy_army.infantry = provinces[province].infantry;
        enemy_army.cavalry = provinces[province].cavalry;
        enemy_army.elephants = provinces[province].elephants;
        enemy_army.discipline = provinces[province].discipline;
        enemy_army.morale = provinces[province].morale;
        enemy_army.nation = province;
        enemy_army.active = -1;
    } else
        enemy_army = invaders[invader].army;
    if (enemy_army.active == 0) {
        cursor_pop();
        return -1;
    }
    mouse_limit_x(0, 319);
    mouse_limit_y(0, 199);
    mouse_move_to(159, 99);
    battle_map = heap_reserve_cleared(1, 2304);
    battle_quiet_rounds = 0;
    if (battle_map == 0 || battle_prepare(province, legion)) {
        draw_to_hidden_screen();
        battle_fears_elephants[0] = legions[legion].met_elephants == 0;
        if (enemy_army.elephants) {
            legions[legion].met_elephants = 0xff;
            battle_fears_elephants[1] = 0;
        }
        for (side = 0; side < 2; side++) {
            battle_still_rounds[side] = 0;
            battle_side_moved[side] = 0;
        }
        mouse_poll_presses(0);
        mouse_poll_presses(1);
        if (sound_on == 0xff) {
            timer_start(2);
            sound_play(battle_start_sound);
            while (timer_elapsed(2) < 432)
                ;
        }
        sound_play(battle_sound);
        while (battle_is_over() == 0) {
            battle_draw_clear();
            timer0_start();
            mouse_poll();
            for (unit = 1; unit < battle_unit_count; unit++)
                battle_strength_left[unit] = battle_units[unit].strength;
            for (unit = 1; unit < battle_unit_count; unit++)
                if (battle_units[unit].condition != 4) {
                    if (battle_units[unit].step == 0) {
                        if (battle_units[unit].must_turn == 0) {
                            if (battle_unit_march(unit) == 0)
                                battle_unit_fight(unit);
                            if (battle_units[unit].condition == 3 && battle_units[unit].kind == 1)
                                battle_unit_run_wild(unit);
                        } else
                            battle_unit_turn(unit);
                        if (battle_units[unit].side == 1)
                            battle_unit_lose_patience(unit, round);
                        battle_unit_animate(unit);
                    }
                    battle_draw_add(unit, -1);
                }
            battle_apply_losses();
            battle_draw_arrange();
            battle_draw_background();
            battle_draw_units();
            screen_flip();
            timer0_wait(12);
            battle_interrupt();
            for (side = 0; side < 2; side++) {
                if (battle_side_moved[side] == 0)
                    battle_still_rounds[side]++;
                else
                    battle_still_rounds[side] = 0;
                battle_side_moved[side] = 0;
            }
            if (enemy_charges_later == 1 && battle_still_rounds[1] >= 10)
                for (unit = 1; unit < battle_unit_count; unit++)
                    if (battle_units[unit].side == 1 && battle_units[unit].condition == 1)
                        battle_units[unit].condition = 2;
            round++;
        }
        battle_pictures_free();
        screen_flip_end();
        won = battle_finish(province, legion);
        if (enemy_army.nation != province)
            invaders[invader].army = enemy_army;
        else if (won == 0) {
            provinces[province].cavalry = enemy_army.cavalry;
            provinces[province].elephants = enemy_army.elephants;
            provinces[province].infantry = enemy_army.infantry;
        }
        sound_stop();
        sound_free(battle_start_sound);
        sound_free(battle_sound);
    }
    heap_free(battle_map);
    cursor_pop();
    return won;
}

char *battle_report_words[25] = {
    "an\nignominious defeat for Rome\n\n", "a\nglorious victory for Rome!\n\n", "A Glorious Victory!",
    "An Ignominious Defeat", 0, "\n\nThe legionnaires of ", roman_text, 0, " have met the army of ", 0,
    "\non the field of battle.  ", 0, "'s army used the\n", 0, " tactic against the ", 0, " of\n", 0,
    " and the outcome was ", 0, roman_text, 0, "  vs  ", 0, "\nCasualties\nSurvivors"
};

/* 2:e24a - The battle is over. Write the losses into the legion and `enemy_army`, change what
 * depends on the result, and show a report until the player clicks. Returns whether the Romans have
 * won. Men who have fled count as survivors, on both sides. Elephants count as losses, but the
 * report does not say how many are left. */
int battle_finish(WORD province, WORD legion)
{
    Rect box;
    int won;
    WORD roman_cavalry, roman_infantry, enemy_cavalry, enemy_elephants, enemy_infantry;
    WORD roman_lost, enemy_lost, roman_left, enemy_left;
    WORD unit, number;
    BYTE neighbour;

    won = enemy_infantry = enemy_elephants = enemy_cavalry = roman_infantry = roman_cavalry = 0;
    sound_stop();
    for (unit = 1; unit < battle_unit_count; unit++)
        if (battle_units[unit].strength) {
            if (battle_units[unit].side == 0) {
                if (battle_units[unit].condition != 3 && battle_units[unit].condition != 4 && battle_units[unit].kind != 3)
                    won = -1;
                switch (battle_units[unit].kind) {
                case 0:
                    roman_cavalry += battle_units[unit].strength;
                    break;
                case 2:
                    roman_infantry += battle_units[unit].strength;
                    break;
                }
            }
            if (battle_units[unit].side == 1)
                switch (battle_units[unit].kind) {
                case 0:
                    enemy_cavalry += battle_units[unit].strength;
                    break;
                case 1:
                    enemy_elephants += battle_units[unit].strength;
                    break;
                case 2:
                    enemy_infantry += battle_units[unit].strength;
                    break;
                }
        }
    roman_lost = legions[legion].infantry + legions[legion].cavalry - roman_infantry - roman_cavalry;
    roman_left = roman_infantry + roman_cavalry;
    legions[legion].cavalry = roman_cavalry;
    legions[legion].infantry = roman_infantry;
    heap_free(battle_strength_left);
    heap_free(battle_units);
    enemy_lost = enemy_army.elephants - enemy_infantry - enemy_elephants - enemy_cavalry + enemy_army.infantry + enemy_army.cavalry;
    enemy_left = enemy_infantry + enemy_cavalry;
    enemy_army.cavalry = enemy_cavalry;
    enemy_army.elephants = enemy_elephants;
    enemy_army.infantry = enemy_infantry;
    if (won) {
        enemy_army.active = 0;
        if (legions[legion].morale > 94)
            legions[legion].morale = 99;
        else
            legions[legion].morale += 5;
        if (province == enemy_army.nation) {
            provinces[province].manpower = enemy_infantry + enemy_cavalry;
            if (provinces[province].manpower_full < provinces[province].manpower)
                provinces[province].manpower = provinces[province].manpower_full;
        }
        for (number = 0; number < 8; number++) {
            neighbour = map_links[province][number];
            if (neighbour < 27)
                provinces[neighbour].loyalty = add_capped(provinces[neighbour].loyalty, 25, 100);
        }
    } else if (legions[legion].cavalry == 0 && legions[legion].infantry == 0)
        legion_destroy(legion);
    else
        legions[legion].morale = subtract_floored(legions[legion].morale, 5, 0);
    roman_numeral(legions[legion].number);
    battle_report_words[7] = legions[legion].name;
    battle_report_words[9] = area_names[enemy_army.nation];
    battle_report_words[11] = leader_names[enemy_army.nation];
    battle_report_words[13] = battle_plans[enemy_formation][enemy_plan].name;
    battle_report_words[15] = battle_plans[roman_formation][roman_plan].name;
    battle_report_words[17] = commanders[battle_commander].name;
    if (won) {
        battle_report_words[4] = battle_report_words[2];
        battle_report_words[19] = battle_report_words[1];
        campaign_counts.battles_won++;
    } else {
        battle_report_words[4] = battle_report_words[3];
        battle_report_words[19] = battle_report_words[0];
    }
    battle_report_words[21] = battle_report_words[7];
    battle_report_words[23] = battle_report_words[9];
    strcpy(file_buffer, battle_report_words[4]);
    for (number = 5; number < 25; number++)
        strcat(file_buffer, battle_report_words[number]);
    box = text_box(file_buffer, text_width(battle_report_words[0]), 0, 159, 99);
    box.left -= 7;
    box.top -= 7;
    box.right += 7;
    box.bottom += 7;
    sound_play(battle_start_sound);
    text_color = COLOR_BLACK;
    draw_box(box.left, box.top, box.right, box.bottom, menu_color);
    text_draw_centered(file_buffer, (box.right + box.left) / 2, box.top + 7);
    text_draw_number_right(roman_lost, 120, 138);
    text_draw_number(enemy_lost, 196, 138);
    text_draw_number_right(roman_left, 120, 149);
    text_draw_number(enemy_left, 196, 149);
    campaign_totals.legionaries_killed += roman_lost;
    campaign_totals.enemies_killed += enemy_lost;
    confirm_wait();
    if (commanders[battle_commander].status == 2 && legions[legion].type != 0xff)
        legion_appoint_commander(legion);
    return won;
}

/* 2:e5e8 - Count the rounds in which one side has nobody left who can fight; the battle ends after
 * 30 of them. A commander alone does not count. */
int battle_is_over(void)
{
    int enemies = 0, romans = 0;
    WORD unit;

    for (unit = 1; unit < battle_unit_count; unit++)
        if (battle_units[unit].strength && battle_units[unit].kind != 3 && battle_units[unit].condition != 4 &&
            battle_units[unit].condition != 3) {
            if (battle_units[unit].side == 0)
                romans = -1;
            if (battle_units[unit].side == 1)
                enemies = -1;
        }
    if (enemies == 0 || romans == 0) {
        battle_quiet_rounds++;
        if (battle_quiet_rounds > 30)
            return -1;
    }
    return 0;
}
