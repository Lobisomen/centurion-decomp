/* Talks with the leaders of other nations */
#include "game.h"

extern char *continue_text;
extern WORD mouse_button;
extern Legion legions[13];
int archive_open(WORD number, Archive *archive);
extern char empty_text[1];
extern BYTE reputation;
void view_draw_edge(void);
extern char *area_names[37];
extern Sprite *palace_sprites;
void draw_shadow(int left, int top, int right, int bottom);
extern WORD text_color;
extern Province provinces[27];
void screen_save_area(int left, int top, int right, int bottom);
extern WORD menu_color;
void screen_copy_area(DrawTarget *from, DrawTarget *to, Rect *area, int x, int y);
extern WORD draw_color;
extern char file_buffer[1024];
extern WORD view_color;
extern BYTE usual_tribute;
void sprite_draw(Sprite *, int, int);
int talks_show(BYTE province, ArchiveItem *texts);
void palace_lightning(void);
void landscape_draw(BYTE province, Archive *archive);
void story_wait(void);
void timer0_start(void);
void screen_show_area(int left, int top, int right, int bottom);
extern CampaignCounts campaign_counts;
extern BYTE rank;
void menu_draw(Menu *menu, int background);
char * roman_numeral(WORD);
void fleets_disband_foreign(WORD home_province);
void mouse_limit_x(int left, int right);
void text_table_copy(char *to, WORD index, ArchiveItem *table);
int archive_load(char *name, Archive *archive, ArchiveItem *item);
void sprites_free(Sprite *sprites);
int picture_load(char *name, Archive *archive, Sprite *sprite);
WORD menu_choose(Menu *menu, WORD item);
void draw_to_hidden_screen(void);
void message_show(char *text);
int land_battle_run(WORD province, WORD legion, WORD invader);
void sound_free(BYTE number);
Sprite * sprites_load(char *, Archive *, BYTE [16]);
WORD random_below(WORD limit);
void sound_stop(void);
void mouse_poll(void);
void scout_report_show(BYTE province, Archive *archive);
void draw_filled(int x1, int y1, int x2, int y2);
void pause_wait(WORD ticks);
void picture_free(Sprite *sprite);
void program_disk_wait(void);
WORD timer0_elapsed(void);
BYTE key_poll(void);
void cursor_pop(void);
void text_draw_centered(char *text, int x, int y);
void archive_close(Archive *archive);
void click_end(void);
void archive_item_free(ArchiveItem *item);
void cursor_push(WORD change);
void draw_to_visible_screen(void);
void sound_play(BYTE);
void mouse_limit_y(int top, int bottom);
char * text_pick_variant(char *text);
void story_skip_lines(WORD count);
BYTE screen_flip_end(void);
void palace_play(void);
void mouse_move_to(WORD x, int y);
void story_print(char *, WORD, char);

DrawTarget hidden_screen;
Sprite *queen_sprites;
Sprite *talk_window_sprites;

char *answer_kind_names[17] = {
    "Withdraw", "Go to War", "Ultimatum", "Offer Alliance", "Aggressive", "Friendly", "Diplomatic", "Warm", "Sarcastic",
    "Gentle", "Pushy", "Rude", "Approach", "Leave", "Low", "Medium", "High"
};
BYTE answer_kind_keys[17] = { 87, 71, 85, 79, 65, 70, 68, 87, 83, 71, 80, 82, 65, 76, 76, 77, 72 };
MenuItem talk_items[3] = {
    { empty_text, 0, 0, { 7, 4, 93, 14 } },
    { empty_text, 0, 0, { 7, 17, 93, 27 } },
    { empty_text, 0, 0, { 7, 30, 93, 40 } }
};
Menu talk_menu = { 8, 151, 103, 197, 0, talk_items, empty_text, 3, 255, 65535 };
BYTE talk_rank_needed[27] = { 0, 4, 6, 4, 2, 4, 4, 2, 3, 2, 4, 0, 2, 1, 2, 2, 2, 2, 1, 3, 1, 1, 2, 4, 0, 1, 1 };
BYTE talk_reputation_needed[27] = {
    0, 70, 80, 60, 40, 70, 50, 60, 40, 30, 10, 10, 30, 20, 30, 30, 40, 40, 10, 30, 20, 40, 40, 10, 10, 10, 10
};
BYTE talk_tribute_limit[27] = { 0, 1, 2, 2, 1, 1, 1, 2, 2, 3, 1, 1, 1, 2, 1, 3, 2, 2, 1, 2, 1, 1, 1, 1, 1, 0, 1 };
BYTE answer_kinds[62] = {
    255, 2, 5, 6, 1, 0, 3, 4, 5, 6, 3, 4, 1, 6, 14, 15, 16, 3, 6, 4, 5, 6, 3, 6, 4, 3, 2, 5, 6, 4, 5, 6, 4, 6, 3, 3, 5,
    5, 6, 4, 6, 4, 5, 6, 4, 6, 6, 5, 6, 3, 3, 4, 3, 7, 8, 4, 9, 10, 11, 12, 13, 0
};
BYTE answer_columns[62] = {
    0, 0, 1, 2, 0, 0, 3, 4, 5, 6, 7, 8, 0, 9, 0, 0, 0, 0, 1, 2, 3, 5, 6, 7, 8, 9, 10, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 2,
    4, 6, 11, 3, 8, 0, 2, 3, 4, 7, 1, 4, 0, 5, 7, 11, 12, 13, 14, 15, 16, 17, 18, 0
};
BYTE talk_answers_2[64] = {
    4, 5, 61, 27, 28, 29, 0, 0, 0, 4, 5, 61, 30, 31, 34, 31, 29, 1, 32, 33, 34, 4, 5, 61, 36, 31, 35, 4, 5, 61, 4, 5, 61,
    4, 5, 61, 4, 5, 61, 14, 15, 16, 4, 5, 61, 53, 54, 55, 56, 57, 58, 0, 0, 0, 0, 0, 0, 0, 0, 0, 59, 60, 61, 0
};
BYTE talk_answers_4[46] = {
    4, 5, 1, 8, 13, 11, 0, 0, 0, 4, 5, 61, 3, 8, 10, 12, 7, 1, 1, 4, 5, 4, 5, 61, 7, 5, 6, 1, 7, 9, 4, 5, 61, 4, 5, 61,
    12, 5, 1, 14, 15, 16, 2, 7, 10, 0
};
BYTE talk_answers_12[46] = {
    4, 5, 1, 8, 13, 11, 0, 0, 0, 4, 5, 61, 3, 8, 10, 12, 7, 1, 1, 4, 5, 4, 5, 61, 8, 7, 6, 1, 7, 9, 4, 5, 61, 4, 5, 61,
    12, 5, 1, 14, 15, 16, 2, 7, 10, 0
};
BYTE talk_answers_13[40] = {
    26, 4, 5, 17, 18, 19, 0, 0, 0, 4, 5, 61, 23, 4, 5, 20, 21, 22, 20, 21, 22, 4, 5, 61, 26, 7, 22, 26, 24, 25, 4, 5, 61,
    4, 5, 61, 14, 15, 16, 0
};
BYTE talk_answers_1[40] = {
    4, 5, 61, 2, 40, 11, 0, 0, 0, 37, 38, 10, 13, 39, 6, 26, 4, 5, 39, 1, 4, 37, 13, 10, 4, 5, 61, 4, 5, 61, 4, 5, 61, 4,
    5, 61, 8, 38, 6, 0
};
BYTE talk_answers_6[42] = {
    4, 5, 61, 2, 3, 7, 0, 0, 0, 4, 5, 61, 8, 43, 22, 4, 5, 61, 4, 5, 61, 14, 15, 16, 4, 5, 61, 13, 41, 10, 4, 5, 61, 4,
    5, 61, 4, 5, 61, 42, 13, 10
};
BYTE talk_answers_10[40] = {
    4, 5, 61, 2, 45, 44, 0, 0, 0, 4, 5, 61, 4, 5, 61, 4, 5, 61, 47, 46, 22, 4, 5, 61, 14, 15, 16, 4, 5, 61, 4, 5, 61, 47,
    45, 22, 8, 46, 17, 0
};
BYTE talk_answers_3[40] = {
    4, 5, 61, 8, 48, 19, 0, 0, 0, 4, 5, 61, 43, 11, 49, 13, 11, 22, 4, 5, 61, 4, 5, 61, 14, 15, 16, 26, 4, 5, 4, 5, 61,
    20, 13, 10, 4, 5, 61, 0
};
BYTE talk_answers_15[36] = {
    4, 5, 61, 2, 46, 39, 0, 0, 0, 4, 5, 61, 4, 5, 61, 4, 5, 61, 45, 39, 52, 4, 5, 61, 4, 5, 61, 14, 15, 16, 3, 51, 50, 3,
    11, 50
};
BYTE *talk_answers[27] = {
    0, talk_answers_1, talk_answers_2, talk_answers_3, talk_answers_4, talk_answers_1, talk_answers_6, talk_answers_3,
    talk_answers_6, talk_answers_6, talk_answers_10, talk_answers_4, talk_answers_12, talk_answers_13, talk_answers_1,
    talk_answers_15, talk_answers_15, talk_answers_10, talk_answers_15, talk_answers_3, talk_answers_3, talk_answers_15,
    talk_answers_6, talk_answers_13, talk_answers_1, talk_answers_13, talk_answers_1
};
BYTE talk_reaction_columns[27] = {
    0, 12, 19, 11, 10, 12, 10, 11, 10, 10, 8, 10, 10, 11, 12, 9, 9, 8, 9, 11, 11, 9, 10, 11, 12, 11, 12
};
BYTE talk_reactions_2[114] = {
    14, 5, 5, 7, 8, 14, 9, 10, 11, 12, 14, 16, 17, 18, 20, 19, 19, 21, 22, 14, 5, 5, 14, 8, 14, 14, 10, 11, 12, 14, 16,
    17, 18, 20, 19, 19, 21, 22, 14, 5, 5, 7, 8, 14, 9, 10, 11, 12, 14, 16, 17, 18, 20, 19, 19, 21, 22, 14, 5, 5, 14, 8,
    14, 14, 10, 11, 12, 14, 16, 17, 18, 20, 19, 19, 21, 22, 14, 4, 6, 7, 8, 14, 9, 10, 11, 13, 14, 16, 17, 18, 20, 19,
    19, 21, 22, 14, 4, 6, 14, 8, 14, 14, 10, 11, 12, 14, 16, 17, 18, 20, 19, 19, 21, 22
};
BYTE talk_reactions_4[60] = {
    7, 5, 12, 3, 10, 12, 3, 5, 14, 12, 7, 5, 12, 3, 11, 12, 3, 5, 14, 12, 7, 4, 8, 3, 10, 9, 3, 5, 14, 12, 7, 5, 12, 6,
    11, 12, 3, 5, 14, 12, 7, 4, 8, 13, 10, 9, 3, 5, 14, 12, 7, 4, 8, 6, 11, 9, 3, 5, 14, 9
};
BYTE talk_reactions_13[66] = {
    4, 7, 8, 11, 11, 11, 10, 11, 11, 10, 11, 4, 7, 8, 11, 3, 11, 10, 11, 11, 10, 11, 4, 7, 8, 11, 11, 11, 10, 11, 11, 10,
    11, 4, 7, 8, 11, 3, 11, 10, 11, 11, 10, 11, 5, 6, 9, 11, 11, 11, 10, 11, 11, 12, 11, 5, 6, 9, 11, 3, 11, 10, 11, 11,
    10, 11
};
BYTE talk_reactions_1[72] = {
    9, 12, 10, 8, 7, 7, 10, 11, 6, 11, 9, 3, 9, 12, 10, 8, 7, 7, 10, 11, 5, 11, 9, 3, 9, 12, 10, 8, 7, 7, 10, 11, 6, 11,
    9, 4, 9, 12, 10, 8, 7, 7, 10, 11, 5, 11, 9, 4, 9, 12, 10, 8, 7, 7, 10, 11, 6, 11, 9, 4, 9, 12, 10, 8, 7, 7, 10, 11,
    5, 11, 9, 4
};
BYTE talk_reactions_6[60] = {
    6, 12, 9, 11, 10, 6, 8, 5, 4, 6, 6, 13, 9, 11, 10, 6, 8, 5, 4, 6, 6, 12, 9, 11, 10, 6, 8, 5, 4, 6, 6, 13, 9, 11, 10,
    6, 8, 5, 4, 6, 6, 12, 9, 11, 10, 6, 7, 5, 4, 6, 6, 13, 9, 11, 10, 6, 7, 5, 4, 6
};
BYTE talk_reactions_10[48] = {
    8, 12, 5, 4, 7, 6, 10, 9, 8, 12, 5, 4, 7, 6, 10, 9, 8, 11, 5, 4, 7, 6, 10, 9, 8, 11, 5, 4, 7, 6, 10, 9, 8, 11, 5, 4,
    7, 6, 10, 9, 8, 11, 5, 4, 7, 6, 10, 9
};
BYTE talk_reactions_3[66] = {
    5, 12, 7, 12, 6, 11, 8, 12, 12, 12, 10, 5, 12, 7, 12, 6, 11, 9, 12, 12, 12, 10, 5, 12, 7, 12, 6, 11, 8, 12, 12, 12,
    10, 5, 12, 7, 12, 6, 11, 9, 12, 12, 12, 10, 5, 4, 7, 12, 6, 11, 8, 12, 12, 12, 10, 5, 4, 7, 12, 6, 11, 9, 12, 12, 12,
    10
};
BYTE talk_reactions_15[54] = {
    5, 10, 5, 8, 11, 5, 4, 9, 7, 5, 10, 5, 8, 11, 5, 4, 9, 7, 5, 10, 5, 8, 11, 5, 4, 9, 6, 5, 10, 5, 8, 11, 5, 4, 9, 7,
    5, 10, 5, 8, 11, 5, 4, 9, 6, 5, 10, 5, 8, 11, 5, 4, 9, 7
};
BYTE *talk_reactions[27] = {
    0, talk_reactions_1, talk_reactions_2, talk_reactions_3, talk_reactions_4, talk_reactions_1, talk_reactions_6,
    talk_reactions_3, talk_reactions_6, talk_reactions_6, talk_reactions_10, talk_reactions_4, talk_reactions_4,
    talk_reactions_13, talk_reactions_1, talk_reactions_15, talk_reactions_15, talk_reactions_10, talk_reactions_15,
    talk_reactions_3, talk_reactions_3, talk_reactions_15, talk_reactions_6, talk_reactions_13, talk_reactions_1,
    talk_reactions_13, talk_reactions_1
};
char surrender_or_die_text[18] = "Surrender or die!";
char we_come_in_friendship_text[23] = "We come in friendship.";
char your_courage_and_wisdom_text[39] = "Your courage and wisdom are legendary.";
char then_we_are_at_text[20] = "Then we are at war.";
char we_leave_you_in_text[23] = "We leave you in peace.";
char we_offer_alliance_text[22] = "We offer an alliance.";
char submit_power_rome_text[29] = "Submit to the power of Rome!";
char we_should_trust_each_text[39] = "We should trust each other, my friend.";
char our_terms_are_extremely_text[34] = "Our terms are extremely generous.";
char we_want_you_as_text[23] = "We want you as allies.";
char lay_down_your_weapons_text[23] = "Lay down your weapons.";
char die_barbarian_pig_text[20] = "Die, barbarian pig!";
char we_seek_negotiate_with_text[31] = "We seek to negotiate with you.";
char lowest_in_republic_text[28] = "The lowest in the Republic.";
char our_demands_will_not_text[38] = "Our demands will not be unreasonable.";
char we_require_tribute_befitti_text[51] = "We require tribute befitting the grandeur of Rome.";
char we_come_in_peace_text[35] = "We come in peace and seek an ally.";
char hear_me_wise_and_text[39] = "Hear me, wise and honorable chieftain.";
char your_choice_is_simple_text[64] = "Your choice is simple. Surrender with honor or die in disgrace.";
char i_am_here_make_text[25] = "I am here to make peace.";
char forgive_our_arrogance_hono_text[44] = "Forgive our arrogance, honorable chieftain.";
char join_us_and_armies_text[49] = "Join us and the armies of Rome will protect you.";
char we_will_try_earn_text[32] = "We will try to earn your trust.";
char that_is_choice_we_text[60] = "That is the choice we offer, and we will not make it again.";
char then_we_offer_alliance_text[58] = "Then we offer an alliance, and the promise of protection.";
char submit_now_or_be_text[29] = "Submit now, or be destroyed.";
char rome_can_be_powerful_text[31] = "Rome can be a powerful friend.";
char great_queen_we_merely_text[42] = "Great queen, we merely wish to negotiate.";
char capitulate_now_and_there_text[48] = "Capitulate now, and there will be no bloodshed.";
char protection_great_queen_aeg_text[68] = "Protection, great queen.  Aegyptus has weakened, and Rome is great.";
char rome_desires_only_peace_text[51] = "Rome desires only peace between our great nations.";
char take_care_arrogant_queens_text[47] = "Take care! Arrogant queens are easily crushed!";
char indeed_we_are_humbled_text[41] = "Indeed, we are humbled by your presence.";
char i_can_offer_you_text[39] = "I can offer you an alliance with Rome.";
char we_offer_alliance_and_text[70] = "We offer an alliance, and promise protection in exchange for tribute.";
char we_should_trust_each_text_2[41] = "We should trust each other, great queen.";
char my_feelings_for_you_text[95] = "My feelings for you are genuine.  Your beauty, Cleopatra, is unsurpassed throughout the world.";
char how_you_flatter_yourself_text[39] = "How you flatter yourself, great Queen.";
char you_are_only_conquest_text[61] = "You are the only conquest I seek, and I never lose a battle.";
char my_queen_hunger_is_text[63] = "My queen, hunger is a simple need, while love is a great gift.";
char romans_take_what_is_text[48] = "Romans take what is theirs.  It is that simple.";
char i_grow_impatient_with_text[38] = "I grow impatient with you, Cleopatra.";
char then_i_offer_you_text[30] = "Then I offer you this gift...";
char my_queen_i_must_text[21] = "My queen, I must go.";
char *answer_texts[61] = {
    empty_text, surrender_or_die_text, we_come_in_friendship_text, your_courage_and_wisdom_text, then_we_are_at_text,
    we_leave_you_in_text, we_offer_alliance_text, submit_power_rome_text, we_should_trust_each_text,
    our_terms_are_extremely_text, we_want_you_as_text, lay_down_your_weapons_text, die_barbarian_pig_text,
    we_seek_negotiate_with_text, lowest_in_republic_text, our_demands_will_not_text, we_require_tribute_befitti_text,
    we_come_in_peace_text, hear_me_wise_and_text, your_choice_is_simple_text, i_am_here_make_text,
    forgive_our_arrogance_hono_text, join_us_and_armies_text, we_will_try_earn_text, that_is_choice_we_text,
    then_we_offer_alliance_text, submit_now_or_be_text, rome_can_be_powerful_text, great_queen_we_merely_text,
    capitulate_now_and_there_text, protection_great_queen_aeg_text, rome_desires_only_peace_text,
    take_care_arrogant_queens_text, indeed_we_are_humbled_text, i_can_offer_you_text, we_offer_alliance_and_text,
    we_should_trust_each_text_2, i_am_here_make_text, we_will_try_earn_text, capitulate_now_and_there_text,
    rome_desires_only_peace_text, your_choice_is_simple_text, rome_can_be_powerful_text, rome_desires_only_peace_text,
    lay_down_your_weapons_text, we_seek_negotiate_with_text, hear_me_wise_and_text, rome_can_be_powerful_text,
    your_courage_and_wisdom_text, then_we_offer_alliance_text, we_offer_alliance_text, submit_power_rome_text,
    we_offer_alliance_and_text, my_feelings_for_you_text, how_you_flatter_yourself_text, you_are_only_conquest_text,
    my_queen_hunger_is_text, romans_take_what_is_text, i_grow_impatient_with_text, then_i_offer_you_text,
    my_queen_i_must_text
};
char cleopatra_calls_guards_and_text[200] = "Cleopatra calls the guards, and you quickly turn to leave, wishing to avoid the humiliation of being escorted to the door.  The audience has not turned out very well, but the alliance remains intact.";
char cleopatra_entertains_roman_text[84] = "Cleopatra entertains the Romans in her palace, and the celebration lasts five days.";
char infatuated_with_aegyptian__text[164] = "Infatuated with the Aegyptian queen, you tarry in Alexandria until finally you gain entrance to her bedchamber on her barge. Cleopatra is as sharp-tongued as ever.";
char *rebel_words[4] = { 0, " arrives in ", 0, "\nto quell the rebellion, and meets\nthe rebel army on the battlefield." };
char love_file[6] = "love1";

/* 0:5fa6 - A legion meets the leader of a free province. In the end the player leaves, or there is
 * a battle, or the province becomes an ally. Returns whether it belongs to Rome then. Original
 * quirk: a victory does not change `agreed_level`. If Rome loses an ally and then conquers it, the
 * old agreement still counts: more tribute than that costs reputation every turn. */
int talks_hold(BYTE province, BYTE legion)
{
    ArchiveItem texts;
    BYTE answers[3];
    BYTE *answer_list, *reactions;
    BYTE topic, trust, columns, shift, answer, kind;
    WORD item;
    int done, joined;

    click_end();
    if (provinces[province].was_lost) {
        strcpy(file_buffer, roman_numeral(legions[legion].number));
        rebel_words[0] = legions[legion].name;
        rebel_words[2] = area_names[province];
        for (item = 0; item < 4; item++)
            strcat(file_buffer, rebel_words[item]);
        message_show(file_buffer);
        program_disk_wait();
        joined = land_battle_run(province, legion, 0xff);
        if (joined) {
            provinces[province].status = 1;
            provinces[province].status_turns = 0;
            provinces[province].tribute_level = usual_tribute;
            fleets_disband_foreign(province);
        }
        return joined;
    }
    cursor_push(0);
    if (talks_show(province, &texts) == 0) {
        cursor_pop();
        return 0;
    }
    done = joined = 0;
    shift = topic = 0;
    trust = reputation / 34;
    reactions = talk_reactions[province];
    answer_list = talk_answers[province];
    columns = talk_reaction_columns[province];
    if (provinces[province].unrest > 75 && trust)
        trust--;
    if (legions[legion].infantry + legions[legion].cavalry < provinces[province].infantry + provinces[province].cavalry)
        shift = columns;
    if (talk_rank_needed[province] <= rank && talk_reputation_needed[province] <= reputation)
        topic = 1;
    while (done == 0) {
        text_table_copy(file_buffer, topic, &texts);
        story_print(text_pick_variant(file_buffer), 15, '"');
        talk_menu.item_count = 3;
        for (item = 0; item < 3; item++) {
            answers[item] = answer = answer_list[topic * 3 + item];
            if (answer == 61)
                talk_menu.item_count = 2;
            talk_items[item].text = answer_kind_names[answer_kinds[answer]];
            talk_items[item].hotkey = answer_kind_keys[answer_kinds[answer]];
        }
        draw_to_hidden_screen();
        draw_color = menu_color;
        draw_filled(10, 151, 103, 197);
        for (item = 0; item < 4; item++)
            sprite_draw(talk_window_sprites + item + 4, talk_menu.area.left, talk_menu.area.top);
        menu_draw(&talk_menu, 0);
        draw_to_visible_screen();
        screen_show_area(8, 151, 110, 198);
        for (item = 0; (item = menu_choose(&talk_menu, item)) == 0xff; item = 0)
            ;
        answer = answers[item];
        kind = answer_kinds[answer];
        story_print(answer_texts[answer], 9, '"');
        if (kind > 1) {
            pause_wait(72);
            topic = kind >= 14 ? ((BYTE)(kind - 14) < talk_tribute_limit[province] ? 2 : 3) : reactions[columns * trust * 2 + (BYTE)(answer_columns[answer] + shift)];
            if (topic == 2) {
                provinces[province].agreed_level = provinces[province].tribute_level = item + 1;
                provinces[province].status = 2;
                campaign_counts.alliances++;
                provinces[province].status_turns = 0;
                provinces[province].manpower += provinces[province].cavalry;
                provinces[province].manpower += provinces[province].infantry;
                if (provinces[province].manpower_full < provinces[province].manpower)
                    provinces[province].manpower = provinces[province].manpower_full;
                text_table_copy(file_buffer, topic, &texts);
                story_print(text_pick_variant(file_buffer), 15, '"');
                if (province != 2) {
                    story_skip_lines(1);
                    story_wait();
                    archive_item_free(&texts);
                    joined = done = -1;
                } else {
                    story_skip_lines(1);
                    story_wait();
                    sound_play(8);
                    sprite_draw(queen_sprites + 2, 0, 0);
                    draw_color = view_color;
                    draw_filled(8, 151, 107, 198);
                    story_print(cleopatra_entertains_roman_text, 0, 0);
                    story_skip_lines(1);
                    story_print(infatuated_with_aegyptian__text, 0, 0);
                    story_skip_lines(1);
                    story_wait();
                    sprite_draw(queen_sprites + 1, 0, 0);
                    sprite_draw(queen_sprites, 8, 79);
                    topic = 15;
                }
            }
            if (province == 2) {
                switch (topic) {
                case 17:
                case 18:
                case 19:
                    text_table_copy(file_buffer, topic, &texts);
                    story_print(text_pick_variant(file_buffer), 15, '"');
                    story_skip_lines(1);
                    pause_wait(144);
                    story_print(cleopatra_calls_guards_and_text, 0, 0);
                    story_wait();
                    break;
                case 21:
                    story_skip_lines(2);
                    draw_color = view_color;
                    draw_filled(8, 151, 107, 198);
                    palace_play();
                    pause_wait(144);
                    draw_color = view_color;
                    draw_filled(8, 79, 105, 146);
                    sprite_draw(queen_sprites + 2, 0, 0);
                    text_color = COLOR_RED;
                    text_draw_centered(continue_text, 212, 184);
                    screen_save_area(0, 0, 319, 199);
                    mouse_poll();
                    palace_lightning();
                    while (mouse_button == 0) {
                        if (key_poll())
                            break;
                        mouse_poll();
                        if (timer0_elapsed() > 72) {
                            timer0_start();
                            if (random_below(12) < 2)
                                palace_lightning();
                        }
                    }
                    screen_flip_end();
                    break;
                case 22:
                    break;
                default:
                    continue;
                }
                archive_item_free(&texts);
                sprites_free(palace_sprites);
                sprites_free(queen_sprites);
                joined = done = -1;
                sound_stop();
                sound_free(8);
            }
        } else {
            archive_item_free(&texts);
            if (province == 2) {
                sprites_free(palace_sprites);
                sprites_free(queen_sprites);
            }
            done = -1;
            if (kind == 0)
                pause_wait(72);
            else {
                program_disk_wait();
                joined = land_battle_run(province, legion, 0xff);
                if (joined) {
                    provinces[province].status = 1;
                    provinces[province].status_turns = 0;
                    provinces[province].tribute_level = usual_tribute;
                }
            }
        }
    }
    if (joined)
        fleets_disband_foreign(province);
    cursor_pop();
    sprites_free(talk_window_sprites);
    return joined;
}

/* 0:6525 - Some messages come in several versions with a '~' between them. Returns a random one of
 * the first three; the text is cut apart in the process. With fewer than three versions the last
 * one comes up more often. */
char *text_pick_variant(char *text)
{
    WORD wanted, number;
    char *start, *end;

    wanted = (BYTE)(random_below(3) + 1);
    for (number = 0; number < wanted; number++) {
        start = text;
        end = strchr(text, '~');
        if (end) {
            *end = 0;
            text = end + 1;
        }
    }
    return start;
}

/* 0:656f - A short flash of lightning above the queen's ship. The hidden screen has the picture
 * without it. */
void palace_lightning(void)
{
    sprite_draw(queen_sprites + 3, 0, 0);
    pause_wait(9);
    screen_show_area(0, 0, 319, 63);
}

char talk_file[10] = "textA.lzw";
char leader_file[12] = "leaderA.cbm";

/* 0:6594 - Show the land with its leader and the scout's report. `texts` gets everything that can
 * be said in the talks. Returns false if the archive with all this cannot be opened. */
int talks_show(BYTE province, ArchiveItem *texts)
{
    Archive archive;
    Rect behind;
    Sprite leader;
    int number;

    if (archive_open(7, &archive)) {
        draw_to_hidden_screen();
        draw_color = view_color;
        draw_filled(0, 65, 319, 199);
        landscape_draw(province, &archive);
        behind.left = 159;
        behind.top = 0;
        behind.right = 254;
        behind.bottom = 65;
        screen_copy_area(&hidden_screen, &hidden_screen, &behind, 9, 80);
        leader_file[6] = province + 64;
        if (picture_load(leader_file, &archive, &leader)) {
            sprite_draw(&leader, 8, 79);
            picture_free(&leader);
        }
        talk_file[4] = province + 64;
        archive_load(talk_file, &archive, texts);
        if (province == EGYPT) {
            palace_sprites = sprites_load(love_file, &archive, 0);
            queen_sprites = sprites_load("love2", &archive, 0);
        }
        talk_window_sprites = sprites_load("tab", &archive, 0);
        draw_to_visible_screen();
        screen_show_area(0, 0, 319, 64);
        draw_color = view_color;
        draw_filled(0, 65, 319, 199);
        view_draw_edge();
        text_color = COLOR_BLACK;
        text_draw_centered(area_names[province], 160, 65);
        draw_color = menu_color;
        draw_filled(117, 82, 307, 192);
        for (number = 0; number < 4; number++)
            sprite_draw(talk_window_sprites + number, 113, 79);
        scout_report_show(province, &archive);
        screen_show_area(8, 79, 103, 144);
        draw_shadow(8, 79, 103, 144);
        mouse_move_to(88, 171);
        mouse_limit_x(8, 103);
        mouse_limit_y(151, 197);
        archive_close(&archive);
        return -1;
    }
}
