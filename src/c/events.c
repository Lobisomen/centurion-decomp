/* Drives and disks, and the events between the turns */
#include "game.h"

extern Fleet fleets[7];
extern Legion legions[13];
extern char *area_names[37];
extern Province provinces[27];
extern int prestige;
extern BYTE rank;
extern char *rank_names[9];
extern WORD treasury;
extern char locked_name_0[6];
extern char locked_name_1[6];
extern char locked_name_2[6];
extern char locked_name_3[6];
extern char locked_name_4[7];
extern char locked_name_5[6];
extern char locked_name_6[5];
extern char file_buffer[1024];
int drive_current(void);
int floppy_drives_count(void);
void drive_select(BYTE drive);
WORD random_below(WORD limit);
void game_quit(int code);
void games_ask(void);
WORD legion_fit_aboard(int fleet, int legion, WORD *cavalry, WORD *infantry);
void message_show(char *text);
void prestige_change(int amount);

BYTE start_drive;

WORD two_floppy_drives = 0;
WORD runs_from_floppy = 0;
char *archive_names_by_disk[8] = {
    locked_name_6, locked_name_3, locked_name_2, locked_name_4, locked_name_0, 0, locked_name_1, locked_name_5
};
char *program_file_name = "ovl0.ovl";

/* 0:1e00 */
void drives_detect(void)
{
    start_drive = drive_current();
    if (start_drive < 2)
        runs_from_floppy = -1;
    if (floppy_drives_count() >= 2)
        two_floppy_drives = -1;
}

/* 0:1e1f - Wait until the disk with the program is there: the original has to load parts of its
 * code again after the pictures from the other disks. */
void program_disk_wait(void)
{
    char file[44];
    int found = 0;

    do {
        if (_dos_findfirst(program_file_name, 0, file) == 0)
            found = -1;
        else if (runs_from_floppy && two_floppy_drives) {
            drive_select(drive_current() ^ 1);
            if (_dos_findfirst(program_file_name, 0, file) == 0)
                found = -1;
        }
        if (found == 0)
            if (runs_from_floppy)
                message_show("Please Insert Program Disk\nInto Drive A: or B:");
            else {
                message_show("Exiting Program\nCannot Find Overlay File");
                game_quit(4);
            }
    } while (found == 0);
}

char games_chance[2] = { 0, -20 };
char games_province = 0;
WORD games_wanted[2] = { 0, 0 };
WORD event_happened[19] = { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };
EventEffect event_effects[19] = {
    { 1, 0, 0 },
    { 1, 0, 0 },
    { 0, 5, 0 },
    { 1, 0, 0 },
    { 0, 0, -128 },
    { 0, 0, 127 },
    { 0, 0, -20 },
    { 1, 0, -10 },
    { 0, -5, 0 },
    { 0, -5, 0 },
    { 0, -5, 0 },
    { 0, -5, 0 },
    { 0, 0, -20 },
    { 0, 0, -20 },
    { 0, 5, 0 },
    { 1, 5, 0 },
    { 0, 0, 35 },
    { 0, 0, 25 },
    { 0, 0, 15 }
};
char *event_words[6] = {
    "Storms rage across Mare Nostrum!!  The\nnavy ", " ships are lost.", "is caught at sea!  ", "rides at anchor but ",
    "A mysterious disease decimates your legion\nin ", ".  You lose every tenth man."
};
char *event_texts[19] = {
    0, 0, "You discover Nero's fiddle in a junk shop\nand donate it to a museum.  The publicity\nwill help you reach ",
    0, "The senate approves a new road-building\nprogram and the cost swallows up half of\nthis year's tribute.",
    "Cilician pirates are on the loose!!\nThe brigands plunder a tribute fleet returning\nto Rome!  All of this year's tribute is lost!",
    "The senate passes a new tax on chariots\nto rebuild the Circus Maximus.  You must\npay 20 talents.",
    "Your chariot loses a wheel on the Appian\nWay.  The repairs cost you 10 talents.",
    "You organize an excursion to Mt. Vesuvius on the\nday of an eruption and the volcano swallows up a\nguest.  Your next promotion may be delayed.",
    "You take a senator's daughter to the catacombs\nand get lost.  You are the laughingstock of Rome.\nYour next rank may be delayed.",
    "A prophet parts the Red Sea and one of your\nlegations is caught in the backwash.  The\nSenate delays considering your promotion.",
    "A gladiator named Spartacus leads a slave\nrebellion in Italia.  The Senate looks on\nyou with disfavor.",
    "Romans burn the library at Alexandria\nand Cleopatra demands restitution.\nAll citizens must pay 20 talents.",
    "You find a large wooden horse on an\nexpedition to Asia Minor, but your\n'Buy a Piece of the Trojan Horse' idea\nis a dismal failure.  Lose 20 talents.",
    "You find a wooden ship on an expedition to\nMt. Ararat and it resembles an ark.  Your\nreputation swells and promotion is imminent.",
    "You support the winning candidate in this\nyear's consular elections.  He promises to\nsupport your next promotion.",
    "You find a jeweled bird while on\nvacation in Malta, and sell it to\nan Egyptian trader for 35 talents.",
    "You sell your gladiator training school\nto a wealthy publican.  The profit swells\nyour coffers by 25 talents.",
    "You sell a team of chariot ponies\nto an Arab chieftain, and get 15\ntalents out of the deal."
};

/* 0:1e96 - At the end of a turn. If nobody asks for games, an event comes in one turn out of five.
 * `tribute` is what the provinces have paid this turn. */
void event_happen(WORD tribute)
{
    char number[18];
    char talents;
    WORD percent, cavalry, infantry, ships, lost, left, sunk, fleet, count;
    int event, found, legion, place, other;
    WORD nothing;
    WORD type;

    nothing = percent = 0;
    games_ask();
    if (games_wanted[0] == 0 && games_wanted[1] == 0 && (int)random_below(100) < 20) {
        found = 0;
        while (found == 0) {
            event = random_below(19);
            if (event_effects[event].repeats == 0 && event_happened[event] == 0)
                found = -1;
            if (event_effects[event].repeats == 1)
                found = -1;
        }
        event_happened[event] = -1;
        switch (event) {
        default:
            strcpy(file_buffer, event_texts[event]);
            break;
        case 0:
            percent = 10;
        case 1:
            percent += random_below(10);
            for (fleet = sunk = 0; fleet < 3; fleet++)
                if (fleets[fleet].status != 0xff && fleets[fleet].sea_zone < 34) {
                    for (left = type = 0; (int)type < 3; type++) {
                        ships = fleets[fleet].ships[type];
                        if (ships) {
                            lost = ships * percent / 100;
                            if (lost == 1)
                                lost = 2;
                            sunk += lost;
                            fleets[fleet].ships[type] -= lost;
                            left += fleets[fleet].ships[type];
                        }
                    }
                    legion = fleets[fleet].legion;
                    if (legion != 0xff) {
                        legion_fit_aboard(fleet, legion, &cavalry, &infantry);
                        legions[legion].cavalry = cavalry;
                        legions[legion].infantry = infantry;
                        fleets[fleet].men_per_ship = (cavalry * 4 + infantry) / left;
                    }
                }
            if (sunk != 0) {
                strcpy(file_buffer, event_words[0]);
                if (event == 0)
                    strcat(file_buffer, event_words[2]);
                else
                    strcat(file_buffer, event_words[3]);
                strcat(file_buffer, itoa(sunk, number, 10));
                strcat(file_buffer, event_words[1]);
            } else {
                nothing = -1;
            }
            break;
        case 2:
            strcpy(file_buffer, event_texts[event]);
            strcat(file_buffer, rank_names[rank + 1]);
            strcat(file_buffer, ".");
            break;
        case 3:
            count = 0;
            for (other = 0; other < 12; other++)
                if (legions[other].type != 0xff)
                    count++;
            if (count == 0)
                nothing = -1;
            else {
                legion = random_below(0);
                other = 0;
                for (place = 0; place < 12; place++)
                    if (legion == other) {
                        legion = place;
                        break;
                    }
                for (other = 0; other < 12; other++)
                    if (legions[legion].province == legions[other].province)
                        legions[other].infantry -= legions[other].infantry / 10;
                strcpy(file_buffer, event_words[4]);
                strcat(file_buffer, area_names[legions[legion].province]);
                strcat(file_buffer, event_words[5]);
            }
            break;
        }
        if (nothing == 0) {
            prestige_change(event_effects[event].prestige);
            talents = event_effects[event].talents;
            if (talents == -128)
                treasury -= tribute / 2;
            else if (talents == 127)
                treasury -= tribute;
            else if (talents < 0) {
                if (abs(talents) < treasury)
                    treasury -= abs(talents);
                else
                    treasury = 0;
            } else
                treasury += talents;
            message_show(file_buffer);
        }
    }
}

/* 0:21a2 - From turn to turn it gets more likely that people ask for games, but not in Rome and in
 * a province at the same time. Then they ask again every turn until they get them. */
void games_ask(void)
{
    int count;
    WORD number;

    if (games_wanted[1] == 0 && (char)random_below(100) < games_chance[0])
        games_wanted[0] = -1;
    if (games_wanted[0] == 0 && (char)random_below(100) < games_chance[1])
        games_wanted[1] = -1;
    games_chance[0] = min(games_chance[0] + 5, 100);
    games_chance[1] = min(games_chance[1] + 5, 100);
    if (games_wanted[0]) {
        if (provinces[0].status == 4)
            message_show("The people of Rome are bored.\nThe citizens demand a gladiator show.");
    } else if (games_wanted[1]) {
        if (games_province == 0) {
            count = 0;
            for (number = 1; number < 27; number++)
                if (provinces[number].status)
                    count++;
            if (count > 0) {
                count = (char)random_below(count);
                games_province = 1;
                for (number = 1; number < 27; number++)
                    if (provinces[number].status) {
                        if (count == 0) {
                            games_province = number;
                            break;
                        }
                        count--;
                    }
            }
        }
        if (games_province) {
            strcpy(file_buffer, "The governor of ");
            strcat(file_buffer, area_names[(char)games_province]);
            strcat(file_buffer, "\nrequests that games be held to\nentertain the populace.  Rome's\nhonor is at stake, and you must\ncomply.");
            message_show(file_buffer);
        } else
            games_wanted[1] = 0;
    }
}
