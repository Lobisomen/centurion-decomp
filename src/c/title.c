/* The title and the credits */
#include "game.h"

extern DWORD timer_ticks;
extern WORD menu_color;
extern WORD draw_color;
extern WORD graphics_display;
extern WORD text_color;
extern DrawTarget hidden_screen;
void sprite_draw(Sprite *sprite, int x, int y);
void picture_free(Sprite *sprite);
void draw_filled(int x1, int y1, int x2, int y2);
void timer0_start(void);
WORD timer0_elapsed(void);
BYTE key_poll(void);
void timer_start(WORD timer);
extern Font font;
WORD timer_elapsed(WORD timer);
void retrace_wait(void);
void color_set(int color, int red, int green, int blue);
void game_quit(int code);
int archive_load_to(char *name, Archive *archive, WORD segment, BYTE *to);
int archive_open(WORD number, Archive *archive);
void archive_close(Archive *archive);
int picture_load(char *name, Archive *archive, Sprite *sprite);
void draw_panel(int x, int y);
void message_show(char *text);
void sound_stop(void);
void sound_play(BYTE number);
void draw_to_hidden_screen(void);
void draw_to_visible_screen(void);
void screen_show_area(int left, int top, int right, int bottom);
void text_draw(char *text, int x, int y);
void text_draw_centered(char *text, int x, int y);
int text_width(char *text);
Rect text_box(char *text, int min_width, WORD extra_lines, int x, int y);
int title_key_poll(void);
void title_water_set(void);
void title_water_move(void);
int title_credits_show(void);
int credit_show(Credit *credit, WORD ticks);

char *title_lines[9] = {
    "THE LEGENDS SAY Rome was planned by the gods themselves.  After\n",
    "the fall of Troy it was the gods who led a band of Trojans to a\n",
    "promised land in the West.  There, Romulus and Remus were born\n",
    "to a Vestal Virgin and nursed by a friendly she-wolf.\n",
    "    Upon reaching manhood, the twins founded Rome on the banks\n",
    "of the Tiber River.  The city prospered and grew until one day the\n",
    "Romans reached out from their tiny domain with a great dream of\n", "glory...",
    "It is 400 years after the\nFounding, and a young Roman\ncenturion is camped with his\nlegion on the banks of the\nTiber.\nThey are waiting for orders..."
};
Credit credits[19] = {
    { "Game Design", "Kellyn Beck\nEvan Robinson\nNicky Robinson" },
    { "Programming", "Evan Robinson\nNicky Robinson\nKen Zarifes" },
    { "Graphic Artists", "Jim Sachs\nScott Wallin\nDennis Clevenger\nMichael Kosaka" },
    { "Music Composition", "Jon Newton\nMichael Bard" },
    { "Music Programming", "Rob Hubbard" },
    { "Producers", "Chris Wilson\nDave Albert" },
    { "Associate Producer", "Roland Kippenhan" },
    { "Assistant Producer", "James R. Bailey" },
    { "Tools", "Soft-ICE & MagicCV\nby Nu-Mega\n\nPlink-86plus by Polytron\n\nMSC v5.1, v6.0 & MASM v5.1\nby Microsoft" },
    { "Tools", "Deluxe Paint II for IBM and\nDeluxe Paint II & III\nfor Amiga\nby Dan Silva & Steve Shaw" },
    { "Project Director", "Kellyn Beck" },
    { "Technical Director", "Jesse Taylor" },
    { "Product Manager", "Chris Thompson" },
    { "Package Design\n& Illustration", "Lance Anderson\nRobert Hunt" },
    { "Documentation", "David Luoto" },
    { "Map Design", "Kid Blast Graphics\nJennie Maruyama" },
    { "Testers", "Karyn Taylor\nMike Meischeid\nJack Falk" },
    { "Artist Photo", "Bill Fiesterman" },
    { "", "\"Beware the ides of March\"" }
};
WaterColor title_water_colors[5] = { { 32, 56, 56 }, { 28, 56, 56 }, { 28, 56, 52 }, { 28, 52, 52 }, { 28, 52, 48 } };
WORD title_water_screen_colors[5] = { 162, 163, 164, 165, 166 };
DWORD title_water_moved_at = 0;
BYTE title_water_step = 0;

/* 1:b6c4 - Show the title before the game: the story of how Rome began, the title on a map of the
 * world, and the first of the credits. A key skips all of this. The last page tells when and where
 * the game begins, and always comes. The times for the first parts are counted from the start of
 * the music. If a picture is missing, the program ends. */
void title_show(void)
{
    Sprite world, title_picture, story_picture;
    Rect window;
    Archive archive;
    int loaded, pressed, y;
    WORD line;

    pressed = 0;
    loaded = archive_open(4, &archive);
    if (loaded) {
        loaded &= picture_load("romulus.cbm", &archive, &story_picture);
        loaded &= picture_load("title.cbm", &archive, &title_picture);
        draw_to_hidden_screen();
        if (graphics_display == 2)
            archive_load_to("world.lzw", &archive, FP_SEG(hidden_screen.pixels), FP_OFF(hidden_screen.pixels));
        else {
            loaded &= picture_load("world.cbm", &archive, &world);
            sprite_draw(&world, 0, 0);
            picture_free(&world);
        }
        archive_close(&archive);
        draw_to_visible_screen();
    }
    if (loaded == 0) {
        message_show("Could Not Open Data File.");
        game_quit(1);
    }
    sound_stop();
    draw_color = COLOR_BLACK;
    draw_filled(0, 0, 319, 199);
    sprite_draw(&story_picture, 0, 0);
    picture_free(&story_picture);
    timer0_start();
    sound_play(0);
    while (pressed == 0 && timer0_elapsed() < 504)
        if (key_poll())
            pressed = -1;
    if (pressed == 0) {
        text_color = 6;
        y = 5;
        for (line = 0; line < 8; line++) {
            timer_start(1);
            text_draw(title_lines[line], 5, y);
            y += font.height + font.line_spacing;
            while (pressed == 0 && timer_elapsed(1) < 144)
                if (key_poll())
                    pressed = -1;
        }
        while (pressed == 0 && timer0_elapsed() < 2664)
            if (key_poll())
                pressed = -1;
    }
    if (pressed == 0) {
        screen_show_area(0, 0, 319, 199);
        sprite_draw(&title_picture, 0, 64);
        while (pressed == 0 && timer0_elapsed() < 3024)
            if (title_key_poll())
                pressed = -1;
    }
    picture_free(&title_picture);
    if (pressed == 0) {
        screen_show_area(0, 0, 319, 199);
        title_credits_show();
    }
    draw_panel(84, 40);
    window = text_box(title_lines[8], 0, 0, 159, 99);
    text_color = COLOR_WHITE;
    text_draw_centered(title_lines[8], 159, window.top);
    timer0_start();
    while (timer0_elapsed() < 720)
        if (title_key_poll())
            break;
    title_water_set();
    sound_stop();
}

/* 1:b8e7 - Look for a key while the map is on the screen, and let its water glitter. Returns true
 * if a key was pressed. */
int title_key_poll(void)
{
    if (graphics_display == 2)
        title_water_move();
    if (key_poll())
        return -1;
    return 0;
}

/* 1:b8ff - Give the water its colors as they are at first. Only VGA can change the colors. */
void title_water_set(void)
{
    WORD number;

    if (graphics_display == 2) {
        retrace_wait();
        for (number = 0; number < 5; number++)
            color_set(title_water_screen_colors[number], title_water_colors[number].red, title_water_colors[number].green, title_water_colors[number].blue);
    }
}

/* 1:b92e - Let the water glitter: when it is time, every color moves on by one place. Original
 * quirk: the step goes through five values, but the colors go round in the first four places only.
 * So the fifth screen color never changes, the fifth color takes the place that the first one has
 * just got, and the last step looks like the first one. */
void title_water_move(void)
{
    WORD color;

    if (title_water_moved_at + 4 < timer_ticks) {
        title_water_step++;
        if (title_water_step > 4)
            title_water_step = 0;
        retrace_wait();
        for (color = 0; color < 5; color++)
            color_set(title_water_screen_colors[(int)(title_water_step + color) % 4], title_water_colors[color].red,
                      title_water_colors[color].green, title_water_colors[color].blue);
        title_water_moved_at = timer_ticks;
    }
}

/* 1:b9a0 - Show the first pages of the credits, before the game. Returns true if a key has ended
 * them. */
int title_credits_show(void)
{
    int stopped = 0;
    Credit *credit;

    draw_panel(84, 40);
    for (credit = credits; credit < &credits[11]; credit++)
        if ((stopped = credit_show(credit, 288)) == -1)
            break;
    return stopped;
}

/* 1:b9d1 - Show all the credits, at the end of the game. A key leads to the last page, which always
 * comes. */
void credits_show(void)
{
    Credit *credit;

    draw_panel(84, 40);
    for (credit = credits; credit < &credits[18]; credit++)
        if (credit_show(credit, 216) == -1)
            break;
    credit_show(&credits[18], 360);
}

/* 1:ba03 - Show one page of the credits on the panel for some ticks, and remove it again. Returns
 * true if a key was pressed, which ends the page at once. */
int credit_show(Credit *credit, WORD ticks)
{
    Rect window;
    int pressed;

    pressed = 0;
    window = text_box(credit->names, text_width(credit->heading), 0, 159, 99);
    text_color = COLOR_BLUE;
    text_draw_centered(credit->heading, 159, 47);
    text_color = COLOR_BLACK;
    text_draw_centered(credit->names, 159, window.top);
    draw_color = menu_color;
    timer_start(1);
    while (timer_elapsed(1) < ticks)
        if (title_key_poll()) {
            pressed = -1;
            break;
        }
    draw_filled(window.left, 47, window.right, window.bottom);
    return pressed;
}
