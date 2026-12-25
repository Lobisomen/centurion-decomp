/* Saving and loading games. */
#include "game.h"

extern Legion legions[13];
extern WORD amphitheatre_built;
extern WORD games_wanted[2];
extern DrawTarget draw_target;
void text_draw_centered(char *text, int x, int y);
extern char rival_level;
extern WORD draw_color;
extern WORD turn_number;
extern BYTE reputation;
extern WORD text_erase_color;
extern CampaignTotals campaign_totals;
extern Province provinces[27];
void drive_select(BYTE);
extern BYTE usual_tribute;
extern char games_chance[2];
extern BYTE race_odds[3];
extern Commander commanders[24];
extern WORD runs_from_floppy;
void cursor_push(WORD change);
extern WORD text_color;
extern int prestige;
WORD save_scatter(void);
extern char file_buffer[1024];
extern WORD menu_color;
extern CampaignCounts campaign_counts;
extern Invader invaders[14];
extern Fleet fleets[7];
void archive_close(Archive *archive);
extern WORD event_happened[19];
void heap_free(void *block);
extern int last_show_turn;
void menu_draw(Menu *menu, int background);
extern Gladiator gladiators[13];
extern BYTE difficulty[4];
WORD save_files_find(char *pattern);
extern WORD treasury;
int text_edit(char *text, Point *place, int max_length, int max_width);
extern WORD own_segment;
void draw_to_hidden_screen(void);
int archive_load_to(char *, Archive *, WORD, BYTE *);
void cursor_pop(void);
void draw_to_visible_screen(void);
int archive_open(WORD, Archive *);
WORD save_slot_choose(void);
int drive_current(void);
void screen_show_area(int left, int top, int right, int bottom);
extern BYTE rank;
void cursor_hide(void);
void message_show(char *text);
extern BYTE start_drive;
void * heap_reserve_cleared(WORD, WORD);
void disk_message_show(char *text);
void save_slots_describe(int);
WORD save_gather(void);
void save_file_load(char *);
void text_draw(char *, int, int);
void screen_save_area(int left, int top, int right, int bottom);
unsigned cdecl _dos_findnext(void *);
WORD save_game_choose(void);
WORD menu_choose(Menu *, WORD);
WORD save_edit_description(WORD slot);

static char slot_descriptions[9][49];
static char save_file_names[9][13];
static char new_description[49];
static char file_version[4];

char save_signature[4] = "10A";                 /* the version of the game, at the start of every file */
char save_name[6] = "0.csv";
char choose_slot_text[23] = "Select a Save Position";
char game_description_text[25] = "Enter a Game Description";
char choose_game_text[22] = "Select a Game to Load";
MenuItem save_menu_items[9] = {
    { "1 -", '1', 0, { 6, 23, 254, 33 } },
    { "2 -", '2', 0, { 6, 33, 254, 43 } },
    { "3 -", '3', 0, { 6, 43, 254, 53 } },
    { "4 -", '4', 0, { 6, 53, 254, 63 } },
    { "5 -", '5', 0, { 6, 63, 254, 73 } },
    { "6 -", '6', 0, { 6, 73, 254, 83 } },
    { "7 -", '7', 0, { 6, 83, 254, 93 } },
    { "8 -", '8', 0, { 6, 93, 254, 103 } },
    { "9 -", '9', 0, { 6, 103, 254, 113 } }
};
Menu save_menu = { 30, 40, 290, 159, 0, save_menu_items, "", 9, 255, 65535 };
/* Everything that is saved, in this order */
SavedPart saved_parts[25] = {
    { save_signature, 4 },
    { new_description, 48 },
    { difficulty, 4 },
    { provinces, 864 },
    { legions, 240 },
    { fleets, 72 },
    { invaders, 196 },
    { gladiators, 100 },
    { &rank, 1 },
    { &reputation, 1 },
    { &treasury, 2 },
    { &prestige, 2 },
    { &turn_number, 2 },
    { &rival_level, 1 },
    { &last_show_turn, 4 },
    { &amphitheatre_built, 2 },
    { commanders, 144 },
    { race_odds, 3 },
    { &campaign_totals, 28 },
    { &campaign_counts, 16 },
    { games_chance, 3 },
    { games_wanted, 4 },
    { &usual_tribute, 1 },
    { event_happened, 38 },
    { 0, 0 }
};
Rect save_list_area = { 36, 46, 284, 153 };
char *save_disk_text = "Please Insert Your Save Game\nDiskette In Drive ";
char *program_disk_text = "Please Replace Game Disk\nIn Drive ";
char disk_name[3] = "A:";

/* 0:7552 - Start a new campaign. If the file for it cannot be loaded, the old one goes on. The same
 * happens here if there is no memory, when the original loads the file over its own data. */
void game_start_over(void)
{
    int loaded = 0;
    WORD size;
    BYTE *block;
    Archive archive;

    size = save_gather();
    if (archive_open(3, &archive)) {
        block = heap_reserve_cleared(size + 1, 1);
        if (archive_load_to("newgame.lzw", &archive, own_segment, block))
            loaded = -1;
        archive_close(&archive);
        if (loaded) {
            memcpy(file_buffer, block, size);
            save_scatter();
        }
        heap_free(block);
    }
}

/* 0:75c7 - Copy everything that is saved into one buffer; returns SAVE_SIZE. */
WORD save_gather(void)
{
    WORD total = 0, number;

    for (number = 0; number < 25; number++) {
        memcpy(file_buffer + total, saved_parts[number].at, saved_parts[number].size);
        total += saved_parts[number].size;
    }
    return total;
}

/* 0:760c - The opposite of save_gather. */
WORD save_scatter(void)
{
    WORD total = 0, number;

    for (number = 0; number < 25; number++) {
        memcpy(saved_parts[number].at, file_buffer + total, saved_parts[number].size);
        total += saved_parts[number].size;
    }
    return total;
}

/* 0:7651 - Save the game in a slot that the player chooses. */
void game_save(void)
{
    BYTE drive;
    WORD slot, size, error;
    int file;
    WORD written;

    disk_message_show(save_disk_text);
    if (runs_from_floppy) {
        drive = drive_current();
        drive_select(start_drive);
    }
    slot = save_slot_choose();
    if (slot != 0xff) {
        save_name[0] = slot + '0';
        if (_dos_creat(save_name, 0, &file) == 0) {
            size = save_gather();
            error = _dos_write(file, file_buffer, size, &written);
            _dos_close(file);
            if (error)
                message_show("Save Failed\nCould not write file");
        } else
            message_show("Save Failed\nCould not create file");
    }
    if (runs_from_floppy)
        drive_select(drive);
    disk_message_show(program_disk_text);
}

/* 0:76e6 - Go on with a saved game that the player chooses. */
void game_load(void)
{
    BYTE drive;
    int slot;

    disk_message_show(save_disk_text);
    if (runs_from_floppy) {
        drive = drive_current();
        drive_select(start_drive);
    }
    slot = save_game_choose();
    if (slot != 0xff)
        if (strcmp(slot_descriptions[slot], "") == 0)
            message_show("No saved game\nat that position");
        else {
            save_name[0] = slot + '0';
            save_file_load(save_name);
        }
    if (runs_from_floppy)
        drive_select(drive);
    disk_message_show(program_disk_text);
}

/* 0:775b - Go on with a saved game. Nobody notices if reading fails: whatever the file does not
 * have stays the way it is. */
void save_file_load(char *name)
{
    int file;
    WORD done, size;

    if (_dos_open(name, 0, &file) == 0) {
        size = save_gather();
        _dos_read(file, file_buffer, size, &done);
        _dos_close(file);
        save_scatter();
    } else
        message_show("Load Failed\nCould not open file");
}

/* 0:77a8 - Let the player choose where to save the game, and describe it. Returns the slot, or
 * NO_SAVE_SLOT if the player gives up. */
WORD save_slot_choose(void)
{
    WORD line;
    int slot;

    slot = 0;
    save_slots_describe(save_files_find("*.csv"));
    cursor_push(CURSOR_HIDE);
    screen_save_area(0, 0, 319, 199);
    draw_to_hidden_screen();
    save_menu.title = choose_slot_text;
    menu_draw(&save_menu, MENU_IN_BOX);
    draw_target.clip = save_list_area;
    text_color = COLOR_BLACK;
    for (line = 0; line < 9; line++)
        text_draw(slot_descriptions[line], 65, line * 10 + 63);
    draw_to_visible_screen();
    screen_show_area(0, 0, 319, 199);
    slot = menu_choose(&save_menu, slot);
    cursor_hide();
    text_color = text_erase_color;
    text_draw_centered(choose_slot_text, 160, 46);
    if (slot != 0xff)
        slot = save_edit_description(slot);
    cursor_pop();
    return slot;
}

/* 0:7876 - Ask for the description of a saved game, right in its line of the list. Returns the
 * slot, or NO_SAVE_SLOT if the player gives up. */
WORD save_edit_description(WORD slot)
{
    Point place;

    memset(new_description, 0, 48);
    strcpy(new_description, slot_descriptions[slot]);
    text_color = COLOR_WHITE;
    text_draw_centered(game_description_text, 160, 46);
    draw_color = menu_color;
    place.x = 65;
    place.y = slot * 10 + 63;
    text_color = COLOR_BLACK;
    if (text_edit(new_description, &place, 48, 213)) {
        if (strcmp(new_description, "") == 0)
            strcpy(new_description, "Untitled");
        return slot;
    }
    return 0xff;
}

/* 0:7914 - Let the player choose a saved game to load. Returns the slot, which can be an empty one,
 * or NO_SAVE_SLOT if the player gives up. */
WORD save_game_choose(void)
{
    WORD number;
    int slot;

    slot = 0;
    save_slots_describe(save_files_find("*.csv"));
    cursor_push(CURSOR_HIDE);
    screen_save_area(0, 0, 319, 199);
    draw_to_hidden_screen();
    save_menu.title = choose_game_text;
    menu_draw(&save_menu, MENU_IN_BOX);
    draw_target.clip = save_list_area;
    text_color = COLOR_BLACK;
    for (number = 0; number < 9; number++)
        text_draw(slot_descriptions[number], 65, number * 10 + 63);
    draw_to_visible_screen();
    screen_show_area(0, 0, 319, 199);
    slot = menu_choose(&save_menu, slot);
    cursor_pop();
    return slot;
}

/* 0:79ba - List the first files that match a pattern, sorted by name. Returns the number of the
 * last one: 0 for a single file, and also if there is none. */
WORD save_files_find(char *pattern)
{
    WORD last, first, second;
    char name[13], found[44];

    if (_dos_findfirst(pattern, last = 0, found) == 0) {
        strcpy(save_file_names[0], found + 30);
        while (_dos_findnext(found) == 0) {
            last++;
            if (last >= 9) {
                last = 8;
                break;
            }
            strcpy(save_file_names[last], found + 30);
        }
        for (first = 0; first <= last; first++)
            for (second = first; second <= last; second++)
                if (strcmp(save_file_names[first], save_file_names[second]) > 0) {
                    strcpy(name, save_file_names[first]);
                    strcpy(save_file_names[first], save_file_names[second]);
                    strcpy(save_file_names[second], name);
                }
    }
    return last;
}

/* 0:7a78 - Read the descriptions of the files found. Files of another version of the game are left
 * out. The original wants to clear all descriptions first, but uses the wrong variable and clears
 * the same one 9 times. */
void save_slots_describe(int last)
{
    int number, slot, file;
    WORD done;

    number = 0;
    while (number < 9) {
        strcpy(slot_descriptions[slot], "");
        number++;
    }
    for (number = 0; number <= last; number++)
        if (_dos_open(save_file_names[number], 0, &file) == 0) {
            if (_dos_read(file, file_version, 4, &done) == 0 && strcmp(save_signature, file_version) == 0) {
                slot = save_file_names[number][0] - '0';
                if (slot >= 0 && slot < 9 && _dos_read(file, slot_descriptions[slot], 48, &done))
                    strcpy(slot_descriptions[slot], "");
            }
            _dos_close(file);
        }
}

/* 0:7b42 - Ask for another disk, if the game runs from floppy disks. The name of the drive where it
 * was started comes after the text. */
void disk_message_show(char *text)
{
    if (runs_from_floppy) {
        strcpy(file_buffer, text);
        disk_name[0] = start_drive + 'A';
        strcat(file_buffer, disk_name);
        message_show(file_buffer);
    }
}
