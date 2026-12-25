/* Naval battle: its course from beginning to end */
#include "game.h"

extern BYTE difficulty[4];
extern char *fleet_names[7];
extern Fleet fleets[7];
extern Legion legions[13];
extern char empty_text[1];
extern char *area_names[37];
extern Province provinces[27];
extern BYTE ship_hit_chance[4][3];
extern DrawTarget visible_screen;
extern WORD draw_color;
extern Font normal_font;
extern char file_buffer[1024];
extern CampaignTotals campaign_totals;
extern DrawTarget draw_target;
extern CampaignCounts campaign_counts;
extern Invader invaders[14];
extern DrawTarget hidden_screen;
WORD timer_elapsed(WORD timer);
void timer_start(WORD timer);
WORD random_below(WORD limit);
WORD timer0_elapsed(void);
void timer0_start(void);
void draw_filled(int x1, int y1, int x2, int y2);
extern Font font;
void keys_clear(void);
void cursor_push(WORD change);
void cursor_pop(void);
void legion_destroy(WORD legion);
void message_show(char *text);
int question_ask(char *text);
void sound_play(BYTE number);
void screen_save_scene(void);
BYTE screen_flip_end(void);
BYTE screen_flip(void);
WORD naval_battle_run(BYTE roman_fleet, BYTE enemy_fleet);
void naval_report_show(WORD sunk, WORD escapes, WORD result);
void enemy_ship_decide(void);
void ship_move(WORD ship);
void ships_draw(void);
WORD ship_lower_ramp(WORD ship);
void ships_fight(BYTE roman_fleet, BYTE enemy_fleet, WORD attackers);
int naval_battle_open(void);
void naval_battle_reset(void);
void naval_scene_draw(BYTE roman_fleet, BYTE enemy_fleet);
BYTE flagship_choose(BYTE fleet);
void naval_pictures_free(void);
void naval_sounds_free(void);
WORD naval_keys(void);
void ship_steer(WORD ship);
void ship_change_speed(WORD ship);
WORD distance_between(int x1, int y1, int x2, int y2);
BYTE heading_to(Point *from, Point *to);
void naval_draw_status(void);
void ship_fire_long(WORD ship);
void ship_fire_close(WORD ship);
void close_shot_fly(WORD ship);
void long_shot_fly(WORD ship);
void missiles_draw(WORD ship);
WORD ships_ram(void);
void ship_update_bounds(WORD ship);
void ships_find_rammer(void);
WORD ships_keep_in_sea(void);
void ships_separate(WORD sunk);
void flagships_sink(WORD sunk);
int naval_battle_round(BYTE roman_fleet, BYTE enemy_fleet);
void naval_draw_totals(BYTE roman_fleet, BYTE enemy_fleet);

char ship_courage[2];
char ship_bearing[2];
Point ship_positions[2];
BYTE ship_type[2];
BYTE speed_name_time;
WORD roman_hit_remainder[3];
WORD ship_men[2];
WORD ship_distance;
WORD ramming_ship;
WORD losses_delay;
char ship_heading[2];
char ship_speed[2];
char ship_speed_setting[2];
char ship_condition[2];
char ship_oar_frame[2];
char long_shot_state[2];
char speed_input[2];
char steering_input[2];
Point ship_fraction[2];
BYTE ship_burning[2];
Sprite *ship_sprites[2];
Sprite *oar_sprites[2];
BYTE ramp_time[2];
Sprite *smoke_sprites;
Sprite *missile_sprites;
char *ship_circle_x;
char *ship_circle_y;
char *ship_circle_radius;
char *ship_bow_x;
char *ship_bow_y;
Sprite *flag_sprites;
char close_shot_state[2];
int close_shot_steps[2];
int long_shot_steps[2];
char missile_heading[4];
Point missile_positions[4];
Point missile_fraction[4];
Rect ship_bounds[2];

/* 5:b110 - A Roman fleet fights the foreign fleets in a sea zone, one after the other, until it
 * does not win. Returns whether none of them is left. */
int foreign_fleets_fight(BYTE sea_zone, BYTE roman_fleet)
{
    int won = 1;
    BYTE fleet;

    for (fleet = 3; fleet < 6; fleet++)
        if (fleets[fleet].sea_zone == sea_zone && fleets[fleet].status != 0xff)
            if (naval_battle_run(roman_fleet, fleet) & 2) {
            } else {
                won = 0;
                break;
            }
    return won;
}

BYTE ship_capacity[3] = { 50, 100, 200 };
BYTE ship_start_condition[3] = { 30, 45, 60 };
char enemy_courage_bonus[4] = { -5, -2, 0, 5 };
char roman_courage_bonus[4] = { 5, 3, 0, -5 };
char tides_battle_sweep_your_text[75] = "The tides of battle sweep\nyour flag ships apart.\nDo you wish to re-engage?";
char neptune_and_mars_smile_text[99] = "Neptune and Mars smile, and you destroy the enemy\nflagship, sending your foes to a watery death.\n\n";
char sea_and_war_gods_text[67] = "The Sea and War Gods frown, and your\nflagship sinks beneath you.\n\n";
char such_commanders_lead_these_text[91] = "Such commanders lead these fleets, that Neptune calls\nthem both to his underwater realm.\n\n";
char enemy_admiral_recognizing__text[90] = "The enemy admiral, recognizing your superiority,\nflees for the safety of his home port.\n\n";
char their_leader_s_flight_text[99] = "Their leader's flight from battle disheartens\nthe enemy, and your brave crews destroy them easily.";
char in_spite_their_admiral_text[84] = "In spite of their admiral's cowardly flight,\nthe enemy fleet overwhelms your ships.";
char in_spite_their_admiral_text_2[55] = "In spite of their admiral's bath,\nyour fleet prevails.";
char with_sinking_flagship_your_text[91] = "With the sinking of the flagship, your sailors lose\nheart and the Roman fleet is defeated.";
char enemy_force_is_disheartene_text[135] = "The enemy force is disheartened when their leader\nis sent to Neptune's locker without a sword, and\nyour ships make quick work of them.";
char alas_your_ship_duel_text[145] = "Alas, your ship duel was with the witless commander\nof the enemy fleet, and his more competent mates\nhave swept the seas clean of Roman vessels.";
char fleets_fight_until_sunset_text[101] = "The fleets fight until sunset, when the last two\nvessels sink, together forever in a deadly embrace.";
char you_retreat_safety_with_text[49] = "You retreat to safety with your remaining ships.";
char *report_words[8] = { 0, " met the ", 0, " on the gently\nrolling waves of ", 0, ".\n\n", 0, 0 };
char steer_towards[16] = { 0, -1, -1, -1, -1, -1, -1, -1, 0, 1, 1, 1, 1, 1, 1, 1 };
char course_weight_x[16] = { 1, 5, 1, 2, 0, 2, 1, 5, 1, 5, 1, 2, 0, 2, 1, 5 };
char course_weight_y[16] = { 0, 2, 1, 5, 1, 5, 1, 2, 0, 2, 1, 5, 1, 5, 1, 2 };
char course_side[16] = { -1, 1, 1, 1, 1, -1, -1, -1, 1, 1, 1, 1, -1, -1, -1, -1 };

/* 5:b15a - Two fleets fight. One ship of each meets the other in a duel, and the player steers the
 * Roman one. If one of them sinks or the enemy flees, the fleets fight on until one of them is
 * gone. If the Romans leave, both are left. For the return value see naval_battle.h. Original
 * quirk: if the player does not choose a flagship, the cursor_pop is missing. */
WORD naval_battle_run(BYTE roman_fleet, BYTE enemy_fleet)
{
    BYTE army;
    WORD type, retreat, attackers, escapes, sunk, result, roman_ships, enemy_ships;
    int done = 0;

    escapes = sunk = result = 0;
    cursor_push(0);
    ship_type[1] = flagship_choose(roman_fleet);
    if (ship_type[1] == 0xff)
        return 4;
    for (type = 0; type < 3; type++) {
        roman_hit_remainder[type] = 0;
        if (fleets[enemy_fleet].ships[type])
            ship_type[0] = type;
    }
    ship_condition[1] = ship_start_condition[ship_type[1]];
    ship_condition[0] = ship_start_condition[ship_type[0]];
    if (naval_battle_open()) {
        campaign_counts.sea_battles++;
        fleets[enemy_fleet].ships[ship_type[0]]--;
        ship_men[0] = ship_capacity[ship_type[0]];
        army = fleets[enemy_fleet].legion;
        if (army != 0xff)
            ship_courage[0] = invaders[army].army.morale;
        else
            ship_courage[0] = provinces[fleets[enemy_fleet].home_province].morale;
        ship_courage[0] += enemy_courage_bonus[difficulty[3]];
        fleets[roman_fleet].ships[ship_type[1]]--;
        ship_men[1] = ship_capacity[ship_type[1]];
        army = fleets[roman_fleet].legion;
        if (army != 0xff)
            ship_courage[1] = legions[army].morale;
        else {
            ship_men[1] >>= 1;
            ship_courage[1] = provinces[fleets[roman_fleet].home_province].morale;
        }
        ship_courage[1] += roman_courage_bonus[difficulty[3]];
        naval_scene_draw(roman_fleet, enemy_fleet);
        visible_screen.clip.bottom = hidden_screen.clip.bottom = draw_target.clip.bottom = 185;
        while (done == 0) {
            ship_distance = distance_between(ship_positions[1].y, ship_positions[1].x, ship_positions[0].y, ship_positions[0].x);
            ship_bearing[1] = heading_to(&ship_positions[1], &ship_positions[0]);
            ship_bearing[0] = ship_bearing[1] - 8;
            ship_bearing[0] &= 15;
            retreat = naval_keys();
            enemy_ship_decide();
            ship_steer(1);
            ship_steer(0);
            ship_change_speed(1);
            ship_change_speed(0);
            ship_move(1);
            ship_move(0);
            if (escapes == 0)
                escapes = ships_keep_in_sea();
            ship_update_bounds(1);
            ship_update_bounds(0);
            ships_find_rammer();
            attackers = ships_ram();
            long_shot_fly(1);
            long_shot_fly(0);
            ship_fire_close(1);
            ship_fire_close(0);
            close_shot_fly(1);
            close_shot_fly(0);
            if (timer_elapsed(8) > losses_delay) {
                timer_start(8);
                naval_battle_round(roman_fleet, enemy_fleet);
                losses_delay = (random_below(9) + 2) * 72;
            }
            if (timer0_elapsed() > 2) {
                timer0_start();
                draw_color = 9;
                draw_filled(0, 0, 319, 185);
                ships_draw();
                attackers |= ship_lower_ramp(1);
                attackers |= ship_lower_ramp(0);
                missiles_draw(1);
                missiles_draw(0);
                naval_draw_status();
                naval_draw_totals(roman_fleet, enemy_fleet);
                screen_flip();
            }
            if (ship_condition[1] == 0 || ship_condition[0] == 0)
                done = -1;
            else if (attackers) {
                sound_play(16);
                ships_fight(roman_fleet, enemy_fleet, attackers);
                done = -1;
            } else if (retreat) {
                done = -1;
                escapes = retreat;
            } else if (escapes & 4) {
                sound_play(13);
                screen_save_scene();
                screen_flip_end();
                draw_color = 9;
                draw_filled(0, 0, 319, 185);
                font = normal_font;
                if (question_ask(tides_battle_sweep_your_text)) {
                    escapes = 0;
                    naval_battle_reset();
                    naval_scene_draw(roman_fleet, enemy_fleet);
                } else
                    done = -1;
            } else if (escapes & 8)
                done = -1;
        }
        sound_play(13);
        if (ship_condition[1] == 0) {
            sunk |= 1;
            campaign_totals.roman_ships_sunk++;
        }
        if (ship_condition[0] == 0) {
            sunk |= 2;
            campaign_totals.enemy_ships_sunk++;
        }
        if (!(sunk & 1))
            fleets[roman_fleet].ships[ship_type[1]]++;
        if (!(sunk & 2))
            fleets[enemy_fleet].ships[ship_type[0]]++;
        speed_name_time = 0;
        naval_draw_status();
        screen_save_scene();
        ships_separate(sunk);
        naval_pictures_free();
        flagships_sink(sunk);
        screen_save_scene();
        screen_flip_end();
        if (escapes == 8)
            ship_condition[0] = 0;
        if (ship_condition[1] == 0 || ship_condition[0] == 0) {
            while (naval_battle_round(roman_fleet, enemy_fleet) == 0)
                ;
            naval_draw_totals(roman_fleet, enemy_fleet);
        }
        roman_ships = enemy_ships = 0;
        for (type = 0; type < 3; type++) {
            roman_ships += fleets[roman_fleet].ships[type];
            enemy_ships += fleets[enemy_fleet].ships[type];
        }
        if (roman_ships && enemy_ships)
            result = 4;
        else {
            if (roman_ships == 0) {
                fleets[roman_fleet].status = 0xff;
                if (fleets[roman_fleet].legion != 0xff)
                    legion_destroy(fleets[roman_fleet].legion);
                result |= 1;
            }
            if (enemy_ships == 0) {
                fleets[enemy_fleet].status = 0xff;
                army = fleets[enemy_fleet].legion;
                if (army != 0xff)
                    invaders[army].army.active = 0;
                result |= 2;
            }
        }
        report_words[0] = fleet_names[roman_fleet];
        report_words[2] = fleet_names[enemy_fleet];
        report_words[4] = area_names[fleets[enemy_fleet].sea_zone];
        naval_report_show(sunk, escapes, result);
        naval_sounds_free();
    }
    cursor_pop();
    return result;
}

/* 5:b633 - Tell the player how a battle has ended. `sunk` has the ..._SHIP_SUNK flags of the
 * flagships, `escapes` the flags of ship_escapes for those that have left, and `result` is one of
 * the ..._FLEET_LOST numbers. The caller has put the names into the report_... variables. */
void naval_report_show(WORD sunk, WORD escapes, WORD result)
{
    WORD part;

    keys_clear();
    switch (sunk) {
    case 0:
        report_words[6] = empty_text;
        break;
    case 1:
        report_words[6] = sea_and_war_gods_text;
        break;
    case 2:
        report_words[6] = neptune_and_mars_smile_text;
        break;
    case 3:
        report_words[6] = such_commanders_lead_these_text;
        break;
    }
    if (escapes == 8)
        report_words[6] = enemy_admiral_recognizing__text;
    switch (result) {
    case 1:
        report_words[7] = sunk & 1 ? with_sinking_flagship_your_text
            : alas_your_ship_duel_text;
        if (escapes == 8)
            report_words[7] = in_spite_their_admiral_text;
        break;
    case 2:
        campaign_counts.sea_battles_won++;
        report_words[7] = sunk & 1 ? in_spite_their_admiral_text_2
            : enemy_force_is_disheartene_text;
        if (escapes == 8)
            report_words[7] = their_leader_s_flight_text;
        break;
    case 3:
        report_words[7] = fleets_fight_until_sunset_text;
        break;
    case 4:
        report_words[7] = you_retreat_safety_with_text;
        break;
    }
    visible_screen.clip.bottom = hidden_screen.clip.bottom = draw_target.clip.bottom = 199;
    font = normal_font;
    strcpy(file_buffer, report_words[0]);
    for (part = 1; part < 8; part++)
        strcat(file_buffer, report_words[part]);
    message_show(file_buffer);
}

/* 5:b734 - The computer steers the enemy ship. It keeps the Romans in front of its bow and fires
 * when it points at them. When it is close, it only goes on if it can sink them by ramming, or if
 * they would win a fight on board. */
void enemy_ship_decide(void)
{
    char heading, turn, steer, fastest;
    int can_sink, romans_stronger, along, across;

    romans_stronger = can_sink = 0;
    if ((char)(ship_hit_chance[2][ship_type[0]] << 2) >= ship_condition[1])
        can_sink = -1;
    if (ship_courage[1] * (int)ship_men[1] > ship_courage[0] * (int)ship_men[0])
        romans_stronger = -1;
    heading = ship_heading[0];
    if (steering_input[0] == 0) {
        turn = (heading - ship_bearing[0]) & 15;
        if (turn == 8)
            turn = random_below(16);
        steer = steer_towards[turn];
        if (turn == 0)
            ship_fire_long(0);
        if (steer == 0) {
            along = course_weight_x[heading] * (ship_positions[0].x - ship_positions[1].x);
            across = course_weight_y[heading] * (ship_positions[0].y - ship_positions[1].y);
            if (along)
                across = abs(across);
            if (across)
                along = abs(along);
            if (across < along)
                steer = course_side[heading];
            else if (across > along)
                steer = -course_side[heading];
        }
        if (can_sink || romans_stronger || ship_distance > 95)
            steering_input[0] = steer;
        if (long_shot_state[1])
            steering_input[0] = random_below(3) - 1;
    }
    {
        if (!can_sink)
            fastest = 2;
        else
            fastest = 3;
    }
    if (fastest < ship_speed_setting[0])
        speed_input[0] = random_below(3) - 1;
    else
        speed_input[0] = random_below(2);
    if (romans_stronger && ship_distance < 85)
        ship_lower_ramp(0);
}
