/* Chariot race: its course from beginning to end */
#include "game.h"

extern int last_race_turn;
extern WORD turn_number;
extern SpriteNode *chariot_nodes[4];
extern BYTE chariot_full_stamina[3];
extern WORD graphics_display;
extern Chariot chariots[4];
extern Point *track_map;
extern TrackPosition track_positions[4];
extern WORD race_clock;
extern WORD stamina_changed_at[4];
extern WORD race_over;
extern WORD player_speed_changed;
extern WORD player_stamina_changed;
extern WORD laps_changed;
extern Point chariot_positions[4];
extern BYTE chariot_contacts[6][2];
extern char laps_driven;
void timer0_start(void);
void timer0_wait(WORD ticks);
int add_capped(int value, int amount, int maximum);
WORD timer0_elapsed(void);
WORD random_below(WORD limit);
void sound_stop(void);
void sound_play(BYTE number);
void sound_free(BYTE number);
BYTE screen_flip_end(void);
BYTE screen_flip(void);
void heap_free(void *block);
void track_marks_scatter(void);
void race_step(void);
void chariot_ram(WORD chariot, WORD other, WORD wheels);
void race_sprites_free(void);
void ceremony_free(void);
int race_prepare(void);
void race_result_show(void);
void player_chariot_steer(void);
void chariots_take_curves(void);
void race_draw_status(WORD all_shown);
void chariot_find_contacts(WORD chariot);
void drivers_decide(void);

WORD player_wheels_changed;

/* 4:d0ba - A chariot race in Rome, with everything before and after it. A Tandy shows its two
 * screens in turn, so the status display has to be drawn on both. */
void chariot_race_run(void)
{
    WORD number;

    laps_driven = -1;
    track_marks_scatter();
    if (race_prepare()) {
        last_race_turn = turn_number;
        race_over = laps_changed = player_stamina_changed = player_wheels_changed = player_speed_changed = 0;
        sound_play(3);
        timer0_start();
        timer0_wait(18);
        while (race_over == 0) {
            timer0_start();
            drivers_decide();
            player_chariot_steer();
            chariots_take_curves();
            race_step();
            for (number = 0; number < 4; number++)
                if (stamina_changed_at[number] + 150 <= race_clock) {
                    chariots[number].stamina = add_capped(chariots[number].stamina, 1, chariot_full_stamina[chariots[number].type]);
                    stamina_changed_at[number] = race_clock;
                    if (number == 3)
                        player_stamina_changed = -1;
                }
            if (graphics_display == 6)
                race_draw_status(0);
            while (timer0_elapsed() < 7)
                ;
            if (graphics_display == 6)
                screen_flip();
            race_draw_status(-1);
        }
        race_sprites_free();
        heap_free(track_map);
        if (graphics_display == 6)
            screen_flip_end();
        sound_stop();
        sound_free(2);
        sound_free(3);
        race_result_show();
        ceremony_free();
    }
}

BYTE player_steering = 0;
BYTE curve_loss[20] = { 10, 15, 20, 25, 30, 35, 40, 45, 50, 55, 55, 60, 65, 70, 75, 75, 75, 75, 75, 75 };

/* 4:d1aa - What the curves do to all chariots: those on the outside have a longer way, and whoever
 * is too fast swings out, slides to the outside or crashes. */
void chariots_take_curves(void)
{
    WORD n;
    int before, curve;
    BYTE lane, limit, first, second;
    char room, pull;

    for (n = 0; n < 4; n++)
        if (chariots[n].racing && chariots[n].shown_action != ACTION_CRASH && chariots[n].action != ACTION_CRASH) {
        curve = before = 0;
        if (track_positions[n].now > 338 || track_positions[n].now > 142 && track_positions[n].now < 172)
            before = -1;
        if (track_positions[n].now && track_positions[n].now < 42
                || track_positions[n].now > 172 && track_positions[n].now < 213)
        curve = -1;
        if (!curve && !before) {
            chariot_nodes[n]->next->x = chariots[n].swing = chariots[n].swing - 3 < 0 ? 0 : chariots[n].swing - 3;
            chariots[n].pace = chariots[n].speed;
        } else {
            lane = chariot_positions[n].x / 16;
            limit = (lane + 15) * 4;
            /* the compiler turns the - a / b into + a / -b */
            if (curve)
                chariots[n].pace = chariots[n].speed - curve_loss[lane] * chariots[n].speed / ((lane + 15) * 4);
            room = limit - chariots[n].speed;
            pull = room > 0 ? 15 - ((char)(room / 4) > 15 ? 15 : (char)(room / 4)) : 15;
            if (pull > chariots[n].swing)
                chariots[n].swing = chariots[n].swing + 3 > pull ? pull : chariots[n].swing + 3;
            else if (pull < chariots[n].swing)
                chariots[n].swing = chariots[n].swing - 3 < pull ? pull : chariots[n].swing - 3;
            if (chariots[n].swing < 0)
                chariots[n].swing = 0;
            if (room < 0) {
                pull = abs(room);
                if (curve && (char)random_below(15) < pull)
                    chariots[n].action = ACTION_CRASH;
            }
            if (curve && pull > 8) {
                chariot_find_contacts(n);
                first = chariot_contacts[1][0];
                second = chariot_contacts[1][1];
                if (chariots[n].shown_action != ACTION_LIE_WRECKED) {
                    if (first & CONTACT_WHEELS) {
                        chariot_ram(n, first & 15, -1);
                        chariot_ram(first & 15, n, -1);
                    } else if (second & CONTACT_WHEELS) {
                        chariot_ram(n, second & 15, -1);
                        chariot_ram(second & 15, n, -1);
                    }
                }
                if (first == 0 && second == 0 && lane < 14)
                    chariot_positions[n].x += (char)(pull / 8) + 1;
            }
            chariot_nodes[n]->next->x = chariots[n].swing > 15 ? 15 : chariots[n].swing;
        }
    }
}
