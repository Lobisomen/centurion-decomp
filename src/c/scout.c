/* The report of the scouts */
#include "game.h"

extern char *continue_text;
extern char *area_names[37];
extern Province provinces[27];
extern WORD text_erase_color;
extern WORD text_color;
extern char file_buffer[1024];
extern int story_y;
void text_table_copy(char *to, WORD index, ArchiveItem *table);
int archive_load(char *name, Archive *archive, ArchiveItem *item);
void archive_item_free(ArchiveItem *item);
void confirm_wait(void);
void story_skip_lines(WORD count);
void story_print(char *text, WORD color, char quote);
void story_wait(void);
void text_draw_centered(char *text, int x, int y);

char *leader_names[27] = {
    "Cinna", "Hannibal", "Cleopatra", "Philip of Macedon", "Vercingetorix", "Darius the Great", "Antiochus",
    "Thorax of Thrace", "Mithridates", "Attalus", "Absolna the Rotten", "Vindelic", "Arminius", "Bato", "Decebalus",
    "Hasdrubal", "King Juba", "Bocchus", "Mamud the Terrible", "Horaxus", "Bertonus", "Hamilcar", "Darminus",
    "Caswallon", "Galba", "Chrysogones", "Malodor the Impaler"
};
char *wealth_names[4] = { "small", "unremarkable", "immense", "legendary" };
char *army_size_names[4] = { "insignificant", "ordinary", "strong", "huge" };
char *army_courage_names[4] = { "tendency to panic.", "lack of courage.", "tenacity.", "fierce courage." };

/* 0:7b7a - What a scout has found out about a province. After that, its leader appears. */
void scout_report_show(BYTE province, Archive *archive)
{
    ArchiveItem reports;

    story_y = 86;
    if (archive_load("scout.lzw", archive, &reports)) {
        text_table_copy(file_buffer, province, &reports);
        story_print(file_buffer, COLOR_BLACK, 0);
        story_skip_lines(1);
        strcpy(file_buffer, "The wealth of ");
        strcat(file_buffer, area_names[province]);
        strcat(file_buffer, " is ");
        strcat(file_buffer, wealth_names[min(provinces[province].wealth / 40, 3)]);
        strcat(file_buffer, ", the army is ");
        strcat(file_buffer, army_size_names[(provinces[province].cavalry * 3 + provinces[province].infantry) / 2500]);
        strcat(file_buffer, " and the soldiers are known for their ");
        strcat(file_buffer, army_courage_names[provinces[province].morale / 25]);
        story_print(file_buffer, COLOR_BLACK, 0);
        story_wait();
        story_skip_lines(2);
        strcpy(file_buffer, leader_names[province]);
        strcat(file_buffer, ", the leader of ");
        strcat(file_buffer, area_names[province]);
        strcat(file_buffer, ", offers a greeting:");
        story_print(file_buffer, COLOR_BLACK, 0);
        archive_item_free(&reports);
    }
}

/* 0:7cdd - Tell below the text how to go on, and wait until the player has done it. */
void story_wait(void)
{
    text_color = COLOR_RED;
    text_draw_centered(continue_text, 212, 183);
    confirm_wait();
    text_color = text_erase_color;
    text_draw_centered(continue_text, 212, 183);
}
