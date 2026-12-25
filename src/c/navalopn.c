/* Naval battle: loading, the opening scene and the water */
#include "game.h"

void heap_free(void *block);
WORD menu_choose(Menu *menu, WORD item);
extern char *ship_bow_x;
void picture_free(Sprite *sprite);
extern Point ship_fraction[2];
extern BYTE ship_burning[2];
BYTE screen_flip_end(void);
int archive_load_to(char *name, Archive *archive, WORD segment, BYTE *to);
extern BYTE ship_type[2];
extern Fleet fleets[7];
void text_draw_centered(char *text, int x, int y);
void naval_opening_show(void);
extern WORD text_color;
extern Point ship_positions[2];
void color_set(int color, int red, int green, int blue);
extern char ship_speed[2];
extern char ship_speed_setting[2];
void sound_free(BYTE number);
extern Sprite *missile_sprites;
void naval_draw_status(void);
extern BYTE speed_name_time;
BYTE key_poll(void);
BYTE screen_flip(void);
extern char ship_oar_frame[2];
extern Sprite *ship_sprites[2];
extern BYTE ship_speeds[3][5];
extern Sprite ceremony_picture;
void mouse_poll(void);
Sprite * sprites_load(char *name, Archive *archive, BYTE colors[16]);
void draw_to_hidden_screen(void);
extern char steering_input[2];
extern char *ship_circle_x;
void sound_load(BYTE number);
void timer0_start(void);
extern Sprite *flag_sprites;
extern WORD menu_color;
extern Sprite *oar_sprites[2];
extern char long_shot_state[2];
extern WORD losses_delay;
void menu_draw(Menu *menu, int background);
extern char *ship_bow_y;
void sound_play(BYTE number);
extern BYTE ramp_time[2];
int archive_load(char *name, Archive *archive, ArchiveItem *item);
int archive_open(WORD number, Archive *archive);
void archive_close(Archive *archive);
void draw_horizontal(int x1, int y, int x2);
void ship_draw(WORD ship);
void sprite_draw(Sprite *sprite, int x, int y);
int picture_load(char *name, Archive *archive, Sprite *sprite);
extern Sprite *smoke_sprites;
extern char speed_input[2];
void sprites_free(Sprite *sprites);
WORD timer0_elapsed(void);
extern Point battle_place;
extern char empty_text[1];
extern DWORD timer_ticks;
extern char *ship_circle_radius;
void timer_start_all(void);
extern WORD mouse_button;
void retrace_wait(void);
extern Font font;
void naval_battle_reset(void);
void screen_show_area(int left, int top, int right, int bottom);
void naval_draw_totals(BYTE roman_fleet, BYTE enemy_fleet);
extern char ship_heading[2];
extern Font small_font;
int naval_files_load(void);
extern WORD draw_color;
void screen_save_area(int left, int top, int right, int bottom);
extern WORD ramming_ship;
extern char close_shot_state[2];
void draw_to_visible_screen(void);
extern char *ship_circle_y;
extern DrawTarget hidden_screen;
void draw_filled(int x1, int y1, int x2, int y2);
extern WORD graphics_display;
void sound_stop(void);
void water_colors_move(void);
void screen_save_scene(void);

/* 5:be1e - Load the battle, show its opening picture and put the ships to their starting positions.
 * Returns false if something is missing. */
int naval_battle_open(void)
{
    sound_stop();
    sound_free(1);
    if (naval_files_load()) {
        naval_opening_show();
        naval_battle_reset();
        return -1;
    }
}

BYTE speed_sounds[5] = { 0, 13, 14, 15, 16 };
void **shape_places[5] = { &ship_circle_x, &ship_circle_y, &ship_circle_radius, &ship_bow_x, &ship_bow_y };
BYTE shape_sizes[5] = { 240, 240, 240, 48, 48 };
Point ship_start[2] = { { 280, 160 }, { 40, 40 } };
char *ship_type_names[3] = { "Trireme", "Quinquereme", "Galleon" };
BYTE ship_type_keys[3] = { 84, 81, 71 };
MenuItem flagship_items[3] = {
    { empty_text, 0, 0, { 7, 18, 93, 28 } },
    { empty_text, 0, 0, { 7, 31, 93, 41 } },
    { empty_text, 0, 0, { 7, 44, 93, 54 } }
};
Menu flagship_menu = { 110, 70, 210, 118, 0, flagship_items, "Choose a flag ship:", 3, 255, 65535 };
WORD water_screen_colors[11] = { 140, 139, 138, 137, 136, 135, 132, 103, 133, 191, 134 };
WaterColor water_colors[11] = {
    { 28, 36, 40 },
    { 24, 32, 32 },
    { 20, 28, 28 },
    { 16, 24, 28 },
    { 20, 28, 32 },
    { 32, 36, 36 },
    { 20, 20, 24 },
    { 20, 24, 28 },
    { 24, 28, 32 },
    { 20, 24, 28 },
    { 12, 20, 24 }
};
char ships_file[6] = "SHIPS";

/* 5:be38 - Starting positions, both ships at cruising speed. */
void naval_battle_reset(void)
{
    ship_heading[1] = 12;
    ship_heading[0] = 4;
    ship_oar_frame[1] = ship_oar_frame[0] = 6;
    ship_positions[1] = ship_start[0];
    ship_positions[0] = ship_start[1];
    ship_fraction[1] = ship_fraction[0] = battle_place;
    ship_speed_setting[1] = ship_speed_setting[0] = 1;
    ship_speed[1] = ship_speeds[ship_type[1]][1];
    ship_speed[0] = ship_speeds[ship_type[0]][1];
    close_shot_state[1] = close_shot_state[0] = long_shot_state[1] = long_shot_state[0] = steering_input[1] = steering_input[0]
        = speed_input[1] = speed_input[0] = speed_name_time = ramp_time[1] = ramp_time[0] = ship_burning[1] = ship_burning[0] = 0;
    ramming_ship = 1;
    losses_delay = 216;
}

/* 5:bed7 - Draw the sea with both ships, and the status display below it. This is done when the
 * duel starts, and again if it goes on after the ships have lost each other. All timers start here.
 * The next pictures are drawn on the hidden screen. */
void naval_scene_draw(BYTE roman_fleet, BYTE enemy_fleet)
{
    timer_start_all();
    draw_color = 9;
    draw_filled(0, 0, 319, 185);
    draw_color = COLOR_BLACK;
    draw_horizontal(0, 186, 319);
    draw_color = menu_color;
    draw_filled(0, 187, 319, 199);
    text_color = COLOR_BLACK;
    font = small_font;
    text_draw_centered(ships_file, 159, 187);
    naval_draw_status();
    naval_draw_totals(roman_fleet, enemy_fleet);
    ship_draw(1);
    ship_draw(0);
    screen_save_area(0, 0, 319, 199);
    screen_flip();
}

char *ship_files[3] = { "sml", "med", "lrg" };
DWORD water_moved_at = 0;
BYTE water_steps[2] = { 0, 0 };

/* 5:bf79 - Load the files for the battle. The opening picture appears first, and the rest is loaded
 * while the player looks at it. Returns false if something is missing; the opening picture, the
 * flag and the sounds do not count. Original quirk: what was loaded before a failure is not freed.
 * The second archive is opened even if the first one is missing, and then it stays open. */
int naval_files_load(void)
{
    int complete;
    WORD number, offset;
    Archive archive;
    ArchiveItem shapes;

    complete = archive_open(9, &archive);
    if (complete) {
        if (graphics_display == 2)
            archive_load_to("galleys.lzw", &archive, FP_SEG(hidden_screen.pixels), FP_OFF(hidden_screen.pixels));
        oar_sprites[0] = sprites_load("oars1", &archive, 0);
        oar_sprites[1] = sprites_load("oars2", &archive, 0);
        archive_close(&archive);
    }
    if (complete &= archive_open(8, &archive)) {
        if (graphics_display != 2) {
            picture_load("galleys.cbm", &archive, &ceremony_picture);
            draw_to_hidden_screen();
            sprite_draw(&ceremony_picture, 0, 0);
            draw_to_visible_screen();
            picture_free(&ceremony_picture);
        }
        screen_show_area(0, 0, 319, 199);
        missile_sprites = sprites_load("bombs", &archive, 0);
        smoke_sprites = sprites_load("smok", &archive, 0);
        ship_sprites[0] = sprites_load(ship_files[ship_type[0]], &archive, 0);
        if (ship_type[1] != ship_type[0])
            ship_sprites[1] = sprites_load(ship_files[ship_type[1]], &archive, 0);
        else
            ship_sprites[1] = ship_sprites[0];
        if (ship_sprites[0] == 0 || ship_sprites[1] == 0 || missile_sprites == 0 || oar_sprites[0] == 0 || oar_sprites[1] == 0
            || smoke_sprites == 0)
            complete = 0;
        if (archive_load("collide.lzw", &archive, &shapes))
            for (number = offset = 0; number < 5; number++) {
                *shape_places[number] = shapes.data + offset;
                offset += shape_sizes[number];
            }
        else
            complete = 0;
        flag_sprites = sprites_load("flag", &archive, 0);
        archive_close(&archive);
    }
    for (number = 1; number < 5; number++)
        sound_load(speed_sounds[number]);
    sound_play(13);
    return complete;
}

/* 5:c12e - Show the opening picture until the player presses a key or a mouse button. The water
 * glitters, and a flag waves. Without the pictures of the flag, the original draws something from
 * unrelated memory; here its place stays empty. */
void naval_opening_show(void)
{
    WORD picture = 0, sky;

    if (graphics_display == 2)
        sky = 128;
    else
        sky = 11;
    timer0_start();
    screen_flip();
    mouse_poll();
    while (key_poll() == 0 && mouse_button == 0) {
        if (graphics_display == 2)
            water_colors_move();
        if (timer0_elapsed() > 3) {
            timer0_start();
            draw_color = sky;
            draw_filled(38, 2, 68, 15);
            picture++;
            if (picture > 3)
                picture = 0;
            sprite_draw(flag_sprites + picture, 38, 5);
            screen_flip();
        }
        mouse_poll();
    }
    screen_save_scene();
    screen_flip_end();
    sprites_free(flag_sprites);
}

/* 5:c1b5 - Give the water its colors as they are at first. Only VGA can change the colors. The game
 * never uses it. */
void water_colors_set(void)
{
    WORD number;

    if (graphics_display == 2) {
        retrace_wait();
        for (number = 0; number < 11; number++)
            color_set(water_screen_colors[number], water_colors[number].red, water_colors[number].green, water_colors[number].blue);
    }
}

/* 5:c1e4 - Let the water glitter: when it is time, every color moves on by one place. */
void water_colors_move(void)
{
    WORD color;

    if (water_moved_at + 4 < timer_ticks) {
        water_steps[0]++;
        if (water_steps[0] > 5)
            water_steps[0] = 0;
        water_steps[1]++;
        if (water_steps[1] > 4)
            water_steps[1] = 0;
        retrace_wait();
        for (color = 0; color < 6; color++)
            color_set(water_screen_colors[(int)(water_steps[0] + color) % 6], water_colors[color].red,
                      water_colors[color].green, water_colors[color].blue);
        for (color = 0; color < 5; color++)
            color_set(water_screen_colors[(int)(water_steps[1] + color) % 5 + 6], water_colors[color + 6].red,
                      water_colors[color + 6].green, water_colors[color + 6].blue);
        water_moved_at = timer_ticks;
    }
}

/* 5:c29d - Let the player choose the type of the Roman flagship. There is only a menu if the fleet
 * has several types. Returns the type, or NONE if the player gives up. For a fleet without ships,
 * which should never fight, the original returns an unrelated number, this one NONE. */
BYTE flagship_choose(BYTE fleet)
{
    BYTE type;
    WORD item, count;
    BYTE types[3];

    item = count = 0;
    for (type = 0; type < 3; type++)
        if (fleets[fleet].ships[type]) {
            types[count] = type;
            flagship_items[count].text = ship_type_names[type];
            flagship_items[count].hotkey = ship_type_keys[type];
            count++;
        }
    flagship_menu.item_count = count;
    if (count > 1) {
        flagship_menu.area.bottom = count == 2 ? 118 : 130;
        menu_draw(&flagship_menu, 2);
        item = menu_choose(&flagship_menu, 0);
        if (item == 0xff)
            return 0xff;
    }
    return types[item];
}

/* 5:c33b - Free the pictures of the duel and the shapes of the ships. */
void naval_pictures_free(void)
{
    if (ship_sprites[1] != ship_sprites[0])
        sprites_free(ship_sprites[1]);
    sprites_free(ship_sprites[0]);
    sprites_free(oar_sprites[0]);
    sprites_free(oar_sprites[1]);
    sprites_free(missile_sprites);
    sprites_free(smoke_sprites);
    heap_free(*shape_places[0]);
}

/* 5:c378 */
void naval_sounds_free(void)
{
    WORD speed;

    sound_stop();
    for (speed = 1; speed < 5; speed++)
        sound_free(speed_sounds[speed]);
}
