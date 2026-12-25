/* Naval battle: the keys */
#include "game.h"

extern BYTE arrows_held;
extern BYTE speed_sounds[5];
extern BYTE ship_type[2];
extern BYTE speed_name_time;
extern char ship_heading[2];
extern char ship_speed[2];
extern char ship_speed_setting[2];
extern char ship_oar_frame[2];
extern char speed_input[2];
extern char steering_input[2];
extern BYTE ramp_time[2];
BYTE key_poll(void);
WORD timer_elapsed(WORD timer);
void timer_start(WORD timer);
void sound_stop(void);
void sound_play(BYTE number);
void ship_fire_long(WORD ship);

/* 5:c390 - The player: arrow keys for the speed and the rudder, Enter or '+' for the boarding ramp,
 * space or Insert for a long shot. Returns NAVAL_KEY_RETREAT for 'r', otherwise 0. */
WORD naval_keys(void)
{
    WORD result = 0;

    if (arrows_held) {
        if (arrows_held & 8)
            speed_input[1] = 1;
        if (arrows_held & 4)
            speed_input[1] = -1;
        if (arrows_held & 2)
            steering_input[1] = -1;
        if (arrows_held & 1)
            steering_input[1] = 1;
    }
    switch (key_poll()) {
    case 13:
    case '+':
        ramp_time[1] = 20;
        break;
    case 16:
    case ' ':
        ship_fire_long(1);
        break;
    case 'r':
        result = 4;
        break;
    }
    return result;
}

BYTE ship_speeds[3][5] = { { 0, 2, 3, 5, 6 }, { 0, 2, 3, 4, 5 }, { 0, 1, 2, 3, 4 } };
BYTE ship_turn_delay[3] = { 72, 108, 144 };
BYTE ship_speed_delay[3] = { 72, 108, 144 };

/* 5:c3fd - Turn a ship by one step if it is moving and enough time has passed. */
void ship_steer(WORD ship)
{
    WORD timer = ship * 8 + 3;

    if (ship_turn_delay[ship_type[ship]] < timer_elapsed(timer)) {
        if (ship_speed[ship] && steering_input[ship]) {
            ship_heading[ship] += steering_input[ship];
            ship_heading[ship] &= 15;
            timer_start(timer);
        }
        steering_input[ship] = 0;
    }
}

/* 5:c44c - Make a ship faster or slower if enough time has passed since the last change. What one
 * hears is the speed of the Roman ship. */
void ship_change_speed(WORD ship)
{
    WORD timer = ship * 8 + 4;

    if (ship_speed_delay[ship_type[ship]] < timer_elapsed(timer)) {
        if (speed_input[ship]) {
            ship_speed_setting[ship] += speed_input[ship];
            if (ship_speed_setting[ship] > 4) {
                ship_speed_setting[ship] = 4;
                speed_input[ship] = 0;
            } else if (ship_speed_setting[ship] <= 0) {
                if (ship_oar_frame[ship] != 6)
                    ship_speed_setting[ship]++;
                else
                    speed_input[ship] = ship_speed_setting[ship] = 0;
            } else {
                if (ship == 1)
                    speed_name_time = 10;
                timer_start(timer);
                speed_input[ship] = 0;
            }
        }
        ship_speed[ship] = ship_speeds[ship_type[ship]][ship_speed_setting[ship]];
        switch (ship) {
        case 1:
            if (ship_speed[ship])
                sound_play(speed_sounds[ship_speed_setting[1]]);
            else
                sound_stop();
            break;
        }
    }
}
