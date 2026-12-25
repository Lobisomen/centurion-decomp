/* Naval battle: ships that sink, and the shark */
#include "game.h"

extern char oar_first_frame[16];
extern WORD draw_color;
extern Point ship_positions[2];
extern BYTE ship_type[2];
extern char ship_heading[2];
extern char ship_oar_frame[2];
extern Sprite *ship_sprites[2];
extern Sprite *oar_sprites[2];
extern Sprite *smoke_sprites;
void draw_filled(int x1, int y1, int x2, int y2);
int rect_intersect(Rect *a, Rect *b, Rect *common);
void timer0_start(void);
WORD random_below(WORD limit);
void sprite_draw(Sprite *sprite, int x, int y);
WORD timer0_elapsed(void);
int rect_contains(int x, int y, Rect *rect);
void rect_union(Rect *a, Rect *b, Rect *both);
int archive_open(WORD number, Archive *archive);
void archive_close(Archive *archive);
Sprite * sprites_load(char *name, Archive *archive, BYTE colors[16]);
void sprites_free(Sprite *sprites);
void message_show(char *text);
void screen_save_scene(void);
void draw_to_hidden_screen(void);
void draw_to_visible_screen(void);
BYTE screen_flip_end(void);
BYTE screen_flip(void);
void screen_show_area(int left, int top, int right, int bottom);
void ship_draw(WORD ship);
void shark_draw(WORD shark);
Rect ship_hull_on_screen(int ship);
Rect ship_outline(WORD ship);

static BYTE shark_step[2];
static int shark_x[SHIP_COUNT];
static int shark_y[2];

Rect ship_hull[3] = { { -28, -19, 19, 17 }, { -27, -21, 21, 20 }, { -28, -18, 25, 18 } };
int sinking_picture_count[3] = { 22, 27, 24 };
char *sinking_file = "xsink";
BYTE sinking_file_letters[3] = { 115, 109, 108 };
Sprite *shark_sprites = 0;
char back_off_x[16] = { 0, -1, -1, -1, -1, -1, -1, -1, 0, 1, 1, 1, 1, 1, 1, 1 };
char back_off_y[16] = { 1, 1, 1, 1, 0, -1, -1, -1, -1, -1, -1, -1, 0, 1, 1, 1 };

/* 5:d41c - Part the two ships before one of them sinks. It turns its bow to the right, by the
 * shorter way, likely because the pictures of a sinking ship show it only like that. Meanwhile the
 * other one rows backwards until it is clear of the wreck. In the end, the hidden screen has only
 * the sea and the ship that is left, ready for these pictures. If both ships sink, it has only the
 * sea, and nothing moves. `sunk` has the ..._SHIP_SUNK flags. */
void ships_separate(WORD sunk)
{
    char turn;
    int ready = 0, touching;
    WORD loser, winner, picture;
    int smoke_x, smoke_y;
    Rect hull, outline;

    if (sunk) {
        draw_color = 9;
        if (sunk == 3) {
            draw_to_hidden_screen();
            draw_filled(0, 0, 319, 185);
        } else {
            if (sunk & 1) {
                loser = 1;
                hull = ship_hull_on_screen(1);
                winner = 0;
            } else {
                loser = 0;
                hull = ship_hull_on_screen(0);
                winner = 1;
            }
            ship_oar_frame[winner] = 6;
            ship_oar_frame[loser] = 3;
            outline = ship_outline(winner);
            turn = 1;
            if (ship_heading[loser] > 4 && ship_heading[loser] < 12)
                turn = -1;
            smoke_x = ship_positions[loser].x;
            smoke_y = ship_positions[loser].y;
            if (rect_intersect(&outline, &hull, 0)) {
                smoke_x += ship_positions[winner].x;
                smoke_x /= 2;
                smoke_y += ship_positions[winner].y;
                smoke_y /= 2;
            }
            while (ready == 0) {
                timer0_start();
                draw_filled(0, 0, 319, 185);
                touching = rect_intersect(&outline, &hull, 0);
                if (touching) {
                    ship_positions[winner].x += back_off_x[ship_heading[winner]];
                    ship_positions[winner].y += back_off_y[ship_heading[winner]];
                    if (--ship_oar_frame[winner] < 0)
                        ship_oar_frame[winner] = 6;
                    if (ship_oar_frame[winner] == 5)
                        ship_oar_frame[winner] = 3;
                    outline = ship_outline(winner);
                }
                if (ship_heading[loser] == 4) {
                    if (touching == 0)
                        ready = -1;
                } else {
                    ship_heading[loser] += turn;
                    ship_heading[loser] &= 15;
                }
                ship_draw(winner);
                ship_draw(loser);
                picture = random_below(3);
                sprite_draw(smoke_sprites + picture, smoke_x, smoke_y);
                screen_flip();
                while (timer0_elapsed() < 14)
                    ;
            }
            ship_oar_frame[loser] = 6;
            screen_save_scene();
            screen_flip_end();
            draw_to_hidden_screen();
            draw_filled(0, 0, 319, 185);
            ship_draw(winner);
        }
    }
}

/* 5:d636 - Show how the flagships that have lost sink. `sunk` has the ..._SHIP_SUNK flags. Before
 * that, ships_separate has left only the sea and the other ship on the hidden screen. Original
 * quirks: if pictures of a ship are missing, the archive stays open and nothing is freed. Two ships
 * of the same type share their pictures, and then the second shark is not put next to its ship. It
 * goes on from where it was in an earlier battle. */
void flagships_sink(WORD sunk)
{
    int roman_done, enemy_done, roman_loaded, enemy_loaded, number;
    Sprite *roman, *enemy;
    Archive archive;
    Rect roman_hull, enemy_hull;

    number = enemy_loaded = roman_loaded = enemy_done = roman_done = enemy = roman = 0;
    if (sunk && archive_open(ARCHIVE_NAVAL_VGA, &archive)) {
        roman_hull = ship_hull_on_screen(1);
        enemy_hull = ship_hull_on_screen(0);
        if (sunk & 1) {
            *sinking_file = sinking_file_letters[ship_type[1]];
            roman = sprites_load(sinking_file, &archive, 0);
            if (roman == 0) {
                message_show("Failed to Load Human Sinking");
                return;
            }
            roman_loaded = -1;
            shark_x[0] = roman_hull.left;
            shark_y[0] = roman_hull.bottom + 4;
            if (shark_y[0] >= 185)
                shark_y[0] = roman_hull.top - 2;
            shark_step[0] = 0;
        }
        if (sunk & 2) {
            if (roman && ship_type[1] == ship_type[0])
                enemy = roman;
            else {
                *sinking_file = sinking_file_letters[ship_type[0]];
                enemy = sprites_load(sinking_file, &archive, 0);
                if (enemy == 0) {
                    message_show("Failed to Load Computer Sinking");
                    return;
                }
                enemy_loaded = -1;
                shark_x[1] = enemy_hull.left;
                shark_y[1] = enemy_hull.bottom + 4;
                if (shark_y[1] >= 185)
                    shark_y[1] = enemy_hull.top - 2;
                shark_step[1] = 1;
            }
        }
        shark_sprites = sprites_load("shark", &archive, 0);
        archive_close(&archive);
        draw_to_hidden_screen();
        if (roman)
            sprite_draw(roman, ship_positions[1].x, ship_positions[1].y);
        if (enemy)
            sprite_draw(enemy, ship_positions[0].x, ship_positions[0].y);
        draw_to_visible_screen();
        screen_show_area(0, 0, 319, 199);
        draw_to_hidden_screen();
        draw_color = 9;
        while (!roman_done || !enemy_done) {
            timer0_start();
            if (roman) {
                if (!rect_contains(shark_x[0], shark_y[0], &enemy_hull))
                    shark_draw(0);
                if (sinking_picture_count[ship_type[1]] > number) {
                    draw_filled(roman_hull.left, roman_hull.top, roman_hull.right, roman_hull.bottom);
                    sprite_draw(&roman[number], ship_positions[1].x, ship_positions[1].y);
                } else
                    roman_done = -1;
            } else
                roman_done = -1;
            if (enemy) {
                if (!rect_contains(shark_x[1], shark_y[1], &roman_hull))
                    shark_draw(1);
                if (sinking_picture_count[ship_type[0]] > number) {
                    draw_filled(enemy_hull.left, enemy_hull.top, enemy_hull.right, enemy_hull.bottom);
                    sprite_draw(&enemy[number], ship_positions[0].x, ship_positions[0].y);
                } else
                    enemy_done = -1;
            } else
                enemy_done = -1;
            screen_flip();
            number++;
            while (timer0_elapsed() < 14)
                ;
        }
        if (roman_loaded)
            sprites_free(roman);
        if (enemy_loaded)
            sprites_free(enemy);
        if (shark_sprites)
            sprites_free(shark_sprites);
    }
}

/* 5:d8c5 - Move a shark one pixel to the right. It comes up (frames 0 to 4), stays for a while and
 * goes down again (5 to 7). */
void shark_draw(WORD shark)
{
    if (shark_sprites) {
        draw_filled(shark_x[shark] - 5, shark_y[shark] - 3, shark_x[shark] + 4, shark_y[shark] + 2);
        sprite_draw(shark_sprites + shark_step[shark], ++shark_x[shark], shark_y[shark]);
        shark_step[shark]++;
        if (shark_step[shark] == 5) {
            if (random_below(10))
                shark_step[shark] = 2;
        } else if (shark_step[shark] == 8)
            shark_step[shark] = 0;
    }
}

/* 5:d943 - The part of a ship that can be hit. Returns `hull`. */
Rect ship_hull_on_screen(WORD ship)
{
    Rect hull;

    hull = ship_hull[ship_type[ship]];
    hull.left += ship_positions[ship].x;
    hull.top += ship_positions[ship].y;
    hull.right += ship_positions[ship].x;
    hull.bottom += ship_positions[ship].y;
    hull.bottom = hull.bottom > 185 ? 185 : hull.bottom;
    return hull;
}

/* 5:d9a6 - Rectangle around a ship and its oars at rest. Returns `outline`. */
Rect ship_outline(WORD ship)
{
    Sprite *sprites, *sprite, *oars;
    Rect picture, oar_picture, outline;

    sprites = ship_sprites[ship];
    sprite = &sprites[ship_heading[ship]];
    picture.left = ship_positions[ship].x - sprite->hotspot_x;
    picture.right = sprite->width + picture.left;
    picture.top = ship_positions[ship].y - sprite->hotspot_y;
    picture.bottom = sprite->height + picture.top;
    if (ship_heading[ship] < 8)
        oars = oar_sprites[0] + oar_first_frame[ship_heading[ship]] + 6;
    else
        oars = oar_sprites[1] + oar_first_frame[ship_heading[ship]] - 50;
    oar_picture.left = ship_positions[ship].x - oars->hotspot_x;
    oar_picture.right = oars->width + oar_picture.left;
    oar_picture.top = ship_positions[ship].y - oars->hotspot_y;
    oar_picture.bottom = oars->height + oar_picture.top;
    rect_union(&picture, &oar_picture, &outline);
    return outline;
}
