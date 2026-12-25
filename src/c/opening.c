/* The question from the manual */
#include "game.h"

extern char *area_names[37];
extern WORD menu_color;
extern WORD draw_color;
extern WORD graphics_display;
extern WORD text_color;
WORD random_below(WORD limit);
void draw_filled(int x1, int y1, int x2, int y2);
extern Font font;
int archive_open(WORD number, Archive *archive);
void archive_close(Archive *archive);
int archive_load(char *name, Archive *archive, ArchiveItem *item);
void draw_box(int left, int top, int right, int bottom, WORD color);
int text_edit(char *text, Point *place, int max_length, int max_width);
void text_draw_centered(char *text, int x, int y);

char locked_name_0[6] = { 19, 11, 11, 9, 22, 0 };
char locked_name_1[6] = { 19, 23, 15, 13, 28, 0 };
char locked_name_2[6] = { 19, 2, 2, 15, 29, 0 };
char locked_name_3[6] = { 19, 8, 15, 30, 0, 0 };
char locked_name_4[7] = { 19, 11, 15, 24, 24, 108, 0 };
char locked_name_5[6] = { 19, 12, 0, 7, 13, 0 };
char locked_name_6[5] = { 9, 4, 26, 2, 0 };
char cent_name[5] = "cent";
char *locked_archive_names[7] = {
    locked_name_0, locked_name_1, locked_name_2, locked_name_3, locked_name_4, locked_name_5, locked_name_6
};
char *place_detail_names[7] = { "Northern ", "Southern ", "Eastern ", "Western ", "Land ", "Naval ", "" };
char *place_kind_names[4] = { "Capital", "City", "Town", "Battle" };
char archive_key[6] = ",\"))>";
BYTE locked_name_lengths[7] = { 5, 5, 5, 4, 6, 5, 4 };

/* 1:b496 - Ask for the name of a random place from the printed manual. The player can answer three
 * times. Returns true after the right answer, and only then can the game find its files. If the
 * list of places cannot be loaded, the result is false as well. The original does not clear the
 * byte behind the longest answer that can be typed, 20 letters, which may then go on with whatever
 * is in memory there. Here it always ends. It is wrong either way, because no name is that long. */
int manual_question_ask(void)
{
    char text[66], name[22], answer[22];
    ArchiveItem list;
    Archive archive;
    Point place;
    int right;
    ManualPlace *places;
    WORD detail, kind, number, attempt, letter;

    right = 0;
    if (archive_open(3, &archive)) {
        if (archive_load("places.lzw", &archive, &list)) {
            places = (ManualPlace *)list.data;
            memset(answer, 0, 20);
            number = random_below(66);
            kind = places[number].kind & 15;
            detail = places[number].kind >> 4;
            draw_box(70, 70, 240, 130, menu_color);
            strcpy(text, "What is the ");
            strcat(text, place_detail_names[detail]);
            strcat(text, place_kind_names[kind]);
            strcat(text, " in the\nprovince of ");
            strcat(text, area_names[places[number].province]);
            strcat(text, "?");
            text_draw_centered(text, 155, 80);
            text_color = COLOR_WHITE;
            place.x = 97;
            place.y = 112;
            for (attempt = 0; attempt < 3; attempt++) {
                draw_color = COLOR_GRAY;
                draw_filled(95, 110, 215, font.height + 114);
                strset(answer, 0);
                if (text_edit(answer, &place, 20, 120)) {
                    strupr(answer);
                    strcpy(name, places[number].name);
                    strupr(name);
                    if (strcmp(answer, name) == 0) {
                        right = -1;
                        for (letter = 0; letter < strlen(archive_key); letter++)
                            archive_key[letter] ^= 0x47;
                        for (attempt = 0; attempt < 7; attempt++)
                            for (letter = 0; letter < locked_name_lengths[attempt]; letter++)
                                locked_archive_names[attempt][letter] ^= archive_key[letter];
                        memset(archive_key, 0xea, strlen(archive_key));
                        for (attempt = 0; attempt < 6; attempt++)
                            locked_archive_names[attempt][0] = graphics_display == 2 ? 'm' : 'e';
                        break;
                    }
                }
            }
            free(places);
        }
        archive_close(&archive);
    }
    return right;
}
