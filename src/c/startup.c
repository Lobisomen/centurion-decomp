/* Loading what the whole game needs */
#include "game.h"

void cursor_set_shape(Sprite *shape);
extern Sprite *ship_type_sprites[3];
extern Fleet fleets[7];
extern DrawTarget visible_screen;
int background_load(WORD number, Archive *archive);
int archive_load(char *name, Archive *archive, ArchiveItem *item);
Sprite * sprites_load(char *name, Archive *archive, BYTE colors[16]);
extern Font font;
void draw_filled(int x1, int y1, int x2, int y2);
void title_show(void);
extern Sprite *menu_button_sprite;
extern Sprite *invader_sprite;
int cursor_reserve_background(void);
void archive_item_free(ArchiveItem *item);
int manual_question_ask(void);
extern Sprite *pointer_sprite;
extern BYTE sound_driver_number;
void colors_load(BYTE *colors);
void draw_to_visible_screen(void);
void timer_install(void);
void foreign_fleet_man(WORD fleet);
void mouse_move_to(WORD x, int y);
extern int mouse_present;
extern int background_memory;
int mouse_reset(void);
extern Province provinces[27];
void game_quit(int code);
extern Sprite *legion_at_sea_sprite;
extern DrawTarget hidden_screen;
extern WORD display_kind;
extern char click_text[18];
void sound_load(BYTE number);
extern Font normal_font;
extern Invader invaders[14];
extern Sprite *panel_frame;
extern Sprite *legion_target_sprite;
extern Sprite *fleet_target_sprite;
extern BackgroundFile background_files[5];
extern BYTE ship_capacity[3];
int adlib_detect(void);
void disk_errors_install(void);
extern Sprite *foreign_fleet_sprite;
extern Sprite *mood_sprites;
void hidden_screen_reserve(void);
int archive_open(WORD number, Archive *archive);
extern Sprite *fleet_less_sprite;
void archive_close(Archive *archive);
void sound_free(BYTE number);
void keyboard_install(void);
extern Sprite *fleet_more_sprite;
void sound_driver_load(void);
extern WORD draw_color;
extern char *continue_text;
extern Sprite *roman_fleet_sprite;
extern Sprite *legion_sprite;
extern WORD graphics_display;
WORD large_block_reserve(WORD units);

char *display_option_names[5] = { "x", "m", "e", "tandy", "v" };
WORD display_option_kinds[5] = { 0, 2, 4, 6, 8 };
char *sound_option_names[8] = { "nosnd", "pc", "tn", "roland", "mt", "lapc", "adlib", "ad" };
BYTE sound_option_drivers[8] = { 255, 17, 20, 19, 19, 19, 18, 18 };

/* 1:b110 - Choose the sound driver. Then look at the words behind the name of the program, which
 * count more than what the game has found out: the kind of display or sound card, or that the mouse
 * should not be used. */
void options_read(int count, char *words[])
{
    int number, option;

    if (display_kind == 6)
        sound_driver_number = 20;
    if (adlib_detect())
        sound_driver_number = 18;
    if (count > 1)
        for (number = 1; number < count; number++) {
            if (strcmp(words[number], "k") == 0)
                mouse_present = 0;
            option = 0;
            do {
                if (strcmp(words[number], display_option_names[option]) == 0)
                    display_kind = display_option_kinds[option];
                option++;
            } while (option < 5);
            for (option = 0; option < 8; option++)
                if (strcmp(words[number], sound_option_names[option]) == 0)
                    sound_driver_number = sound_option_drivers[option];
        }
}

WORD view_color = 3;
WORD menu_color = 7;
WORD text_erase_color = 7;
WORD treasury = 20;
WORD turn_number = 0;
BYTE reputation = 1;
Sprite **sprite_places[14] = {
    &pointer_sprite, &menu_button_sprite, &legion_sprite, &legion_target_sprite, &legion_at_sea_sprite, &invader_sprite,
    &roman_fleet_sprite, &fleet_target_sprite, &foreign_fleet_sprite, ship_type_sprites, ship_type_sprites + 1,
    ship_type_sprites + 2, &fleet_more_sprite, &fleet_less_sprite
};
char panel_file_name[6] = "xmenu";

/* 1:b1ba - Everything before the first turn, with the title. Returns false if files or memory are
 * missing. */
int game_prepare(void)
{
    int result = -1, fleet;
    WORD number;
    Sprite *sprites;
    Archive archive;
    ArchiveItem colors;

    disk_errors_install();
    timer_install();
    keyboard_install();
    font = normal_font;
    draw_to_visible_screen();
    if (manual_question_ask() == 0)
        game_quit(2);
    draw_color = COLOR_BLACK;
    draw_filled(0, 0, 319, 199);
    if (mouse_present)
        if (mouse_reset() == 0)
            mouse_present = 0;
        else
            continue_text = click_text;
    hidden_screen_reserve();
    if (result &= archive_open(3, &archive)) {
        if (graphics_display == 2) {
            archive_load("cmap.bin", &archive, &colors);
            colors_load(colors.data);
            archive_item_free(&colors);
            view_color = 0x74;
            menu_color = 0x1a;
            text_erase_color = 0x10c;
            panel_file_name[0] = 'm';
        } else
            panel_file_name[0] = 'e';
        panel_frame = sprites_load(panel_file_name, &archive, 0);
        sound_driver_load();
        sound_load(0);
        archive_close(&archive);
    }
    title_show();
    sound_free(0);
    if (result &= archive_open(4, &archive)) {
        sprites = sprites_load("init", &archive, 0);
        for (number = 0; number < 14; number++)
            *sprite_places[number] = &sprites[number];
        mood_sprites = sprites_load("init2", &archive, 0);
        archive_close(&archive);
    }
    result &= cursor_reserve_background();
    mouse_move_to(160, 100);
    cursor_set_shape(pointer_sprite);
    switch (graphics_display) {
    case 2:
        background_memory = large_block_reserve(4000);
        break;
    case 4:
        background_memory = 0;
        for (number = 0; number < 5; number++)
            background_files[number].memory_chain = number;
        break;
    case 6:
        background_memory = large_block_reserve(2000);
        break;
    }
    if (archive_open(5, &archive)) {
        background_load(0, &archive);
        archive_close(&archive);
    }
    for (fleet = 3; fleet < 6; fleet++)
        foreign_fleet_man(fleet);
    return result;
}

/* 1:b386 - A second screen of the same kind, on which most pictures are put together. Only VGA
 * needs normal memory for it; see screen.h. */
void hidden_screen_reserve(void)
{
    hidden_screen = visible_screen;
    switch (graphics_display) {
    case 2:
        FP_SEG(hidden_screen.pixels) = large_block_reserve(4000);
        FP_OFF(hidden_screen.pixels) = 0;
        break;
    case 4:
        FP_SEG(hidden_screen.pixels) = 0xa000;
        FP_OFF(hidden_screen.pixels) = 0x2000;
        break;
    }
}

/* 1:b3c7 - At the start of a game: put men on a foreign fleet, as many as fit but at most 8000. */
void foreign_fleet_man(WORD fleet)
{
    WORD type, slot, ships, men, nation;

    fleets[fleet].legion = slot = fleet + 8;
    nation = fleets[fleet].home_province;
    invaders[slot].army.nation = nation;
    invaders[slot].area = fleets[fleet].sea_zone;
    invaders[slot].army.elephants = 0;
    invaders[fleet + 8].army.cavalry = 0;
    invaders[slot].army.discipline = provinces[nation].discipline;
    invaders[slot].army.morale = provinces[nation].morale;
    invaders[slot].army.active = -1;
    for (type = 0; type < 3; type++) {
        ships = fleets[fleet].ships[type];
        if (ships) {
            invaders[slot].army.infantry = men = min(ship_capacity[type] * ships, 8000);
            fleets[fleet].men_per_ship = men / ships;
        }
    }
}
