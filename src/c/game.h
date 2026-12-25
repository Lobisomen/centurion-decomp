/* The records, variables and functions of the game. The order of the variables matters, see README.md. */
#include "library.h"

typedef struct {
    int x, y;
} Point;
#define ARCHIVE_RACE                    0
#define ARCHIVE_BATTLE_VGA              1
#define ARCHIVE_BATTLE                  2
#define ARCHIVE_GENERAL                 3
#define ARCHIVE_TITLE                   4
#define ARCHIVE_MAP                     5
#define ARCHIVE_ARENA                   6
#define ARCHIVE_TALKS                   7
#define ARCHIVE_NAVAL_VGA               8
#define ARCHIVE_NAVAL                   9
#define ARCHIVE_COUNT                   10
#define DISK_COUNT                      3
#define ENTRY_NAME_SIZE                 13
#define ENTRY_PACKED                    128
#define PACKED_SIZE_BYTES               4
typedef struct Archive {
    int file;
    ArchiveEntry *entries;
    int size;
} Archive;
typedef struct {
    int left, top, right, bottom;
} Rect;
typedef struct {
    int x, y, radius;
} Circle;
typedef struct Sprite {
    int width;
    int hotspot_x;
    int hotspot_y;
    BYTE row_bytes;
    BYTE height;
    BYTE transparent;
    BYTE palette;
    BYTE far *pixels;
} Sprite;
typedef struct Surface {
    BYTE far *pixels;
    WORD row_bytes;
    WORD height;
} Surface;
#define PICTURE_PALETTE_COUNT           33
#define GLADIATOR_COUNT                 10
#define ANIMAL_COUNT                    3
#define ARENA_CANDIDATES                6
#define WEAPON_COUNT                    2
#define GLADIATOR_AVAILABLE             0
#define GLADIATOR_CHOSEN                1
#define GLADIATOR_ON_OFFER              3
#define STYLE_ATTACKS                   0
#define STYLE_KEEPS_AWAY                1
#define STYLE_COUNT                     4
#define STYLE_ANIMAL                    4
typedef struct {
    char *name;
    BYTE number;
    BYTE bouts_won;
    BYTE bouts_lost;
    BYTE status;
    BYTE style;
    BYTE weapon;
    BYTE quality;
    BYTE unused_09;
} Gladiator;
#define MOVE_NONE                       0
#define MOVE_FORWARD                    1
#define MOVE_BACK                       2
#define MOVE_SLOW_ATTACK                3
#define MOVE_FAST_ATTACK                4
#define MOVE_GUARD                      5
#define MOVE_GUARD_SLOW                 6
#define MOVE_GUARD_SLOW_2               7
#define MOVE_NO_MERCY                   8
#define MOVE_COLLAPSE                   9
#define MOVE_ANIMAL_ATTACK              3
#define MOVE_ANIMAL_COLLAPSE            4
typedef struct {
    char advance;
    BYTE next;
    BYTE picture;
    BYTE flags;
} MovementStep;
#define STEP_FREE                       1
#define STEP_BLOW                       6
#define STEP_GUARD                      24
#define STEP_GUARD_SHIFT                2
#define STEP_DOWN                       255
typedef struct {
    MovementStep * movements;
    int x, y;
    BYTE step;
    BYTE last_move;
    BYTE quality;
    BYTE defeated_step;
    char strength;
    BYTE unused;
} Fighter;
#define ARENA_LEFT_END                  30
#define ARENA_RIGHT_END                 290
#define CLOSE_MOVE_COUNT                10
#define ARENA_SEATS                     0
#define ARENA_PILLAR                    1
#define ARENA_BEAM                      2
#define ARENA_THUMBS                    3
#define FIGHTER_RIGHT                   0
#define FIGHTER_LEFT                    1
#define FIGHTER_COUNT                   2
#define HALL_STRIPE_COUNT               16
#define HALL_PART_COUNT                 14
typedef struct {
    WORD color;
    BYTE y;
    BYTE unused;
} HallStripe;
typedef struct {
    int x, y;
    BYTE sprite;
    BYTE unused;
} HallPart;
#define CROWD_MOOD_MAX                  30
#define CROWD_NOISE_COUNT               3
#define NO_MENU_ITEM                    256
#define MENU_CANCELLED                  255
typedef struct {
    char * text;
    BYTE hotkey;
    BYTE disabled;
    Rect area;
} MenuItem;
typedef struct Menu {
    Rect area;
    int text_color;
    MenuItem *items;
    char * title;
    BYTE item_count;
    BYTE one_handle;
    WORD active;
} Menu;
#define MENU_ON_SCREEN                  0
#define MENU_IN_PANEL                   1
#define MENU_IN_BOX                     2
#define NO_GLADIATOR                    255
#define TRAINING_LEVEL_COUNT            4
typedef struct {
    char x, y;
} FrameOffset;
typedef struct SpriteNode {
    struct SpriteNode *next;
    struct SpriteNode *child;
    Sprite *sprite;
    FrameOffset *frame_offsets;
    char x;
    char y;
    int visible;
    BYTE frame_count;
    BYTE frame;
    BYTE frame_time;
    BYTE frame_delay;
} SpriteNode;
#define CHARIOT_COUNT                   4
#define PLAYER_CHARIOT                  3
#define CHARIOT_MIN_SPEED               20
#define CHARIOT_MAX_X                   280
typedef struct {
    WORD distance;
    WORD unused_02;
    WORD racing;
    char laps;
    BYTE home;
    BYTE type;
    BYTE max_speed;
    BYTE speed;
    BYTE pace;
    char swing;
    BYTE shown_action;
    BYTE action;
    char wheels;
    char stamina;
    BYTE wreck_age;
} Chariot;
#define CHARIOT_LIGHT                   0
#define CHARIOT_MEDIUM                  1
#define CHARIOT_HEAVY                   2
#define CHARIOT_TYPE_COUNT              3
#define ACTION_WHIP                     1
#define ACTION_HIT_LEFT                 2
#define ACTION_HIT_RIGHT                3
#define ACTION_LIE_WRECKED              5
#define ACTION_FINISH                   7
#define ACTION_SLOW_DOWN                8
#define ACTION_MOVE_LEFT                9
#define ACTION_MOVE_RIGHT               10
#define ACTION_CRASH                    11
#define CONTACT_RIGHT_FRONT             0
#define CONTACT_RIGHT_WHEEL             1
#define CONTACT_LEFT_WHEEL              2
#define CONTACT_LEFT_FRONT              3
#define CONTACT_AHEAD                   4
#define CONTACT_BEHIND                  5
#define CONTACT_AREAS                   6
#define TRACK_LENGTH                    368
#define TRACK_STEP                      75
#define TRACK_START                     220
#define RACE_LAPS                       3
typedef struct {
    int shown;
    WORD now;
} TrackPosition;
#define NO_MAP_PLACE                    -1
#define TRACK_CORNER_COUNT              72
#define NOT_AT_FINISH                   65535
#define TRACK_BOTTOM                    170
#define CONTACT_BODY                    16
#define CONTACT_WHEELS                  32
#define TRACK_LANE_COUNT                20
#define MAX_CURVE_LANE                  15
#define DRIVER_AGGRESSIVE               0
#define DRIVER_STEADY                   1
#define DRIVER_CAUTIOUS                 2
#define DRIVER_TEMPER_COUNT             3
#define CHARIOT_PART_COUNT              12
#define WRECK_FRAME_COUNT               7
#define CEREMONY_FLAME_STEPS            5
#define CEREMONY_WAVE_STEPS             5
#define SOUND_CEREMONY                  2
#define SOUND_RACE                      3
#define MEDICS_CARRY_STEPS              26
#define MEDICS_DROP_STEPS               28
#define TRACK_MARK_COUNT                10
typedef struct {
    int x, y;
    WORD looks;
} TrackMark;
#define SCREEN_WIDTH                    320
#define SCREEN_HEIGHT                   200
#define SCREEN_BYTES                    64000
typedef struct DrawTarget {
    WORD *row_offsets;
    BYTE far *pixels;
    int width;
    int height;
    Rect clip;
} DrawTarget;
#define TANDY_HIDDEN_PAGE               4
#define TANDY_VISIBLE_PAGE              6
#define BACKGROUND_MAP                  0
#define BACKGROUND_BATTLEFIELD          1
#define BACKGROUND_CEREMONY             3
#define BACKGROUND_ARENA                4
#define BACKGROUND_COUNT                5
#define CURSOR_MAX_WIDTH                24
#define CURSOR_MAX_HEIGHT               16
#define CURSOR_STACK_SIZE               30
#define CURSOR_HIDE                     0
#define CURSOR_SHOW                     1
#define CURSOR_KEEP                     2
#define EXIT_NORMAL                     0
#define EXIT_NOT_STARTED                1
#define EXIT_WRONG_ANSWER               2
#define EXIT_NO_TANDY_MEMORY            2
#define EXIT_FILE_MISSING               4
#define DISPLAY_NONE                    0
#define DISPLAY_MCGA                    2
#define DISPLAY_EGA                     4
#define DISPLAY_TANDY                   6
#define DISPLAY_VGA                     8
#define EGA_PLANES                      4
#define EGA_CURSOR_BACKGROUND           8000
#define EGA_HIDDEN_SCREEN               8192
#define EGA_SCREENS_END                 16384
#define DRAW_INVERT                     16384
#define COLOR_BLACK                     0
#define COLOR_BLUE                      1
#define COLOR_GREEN                     2
#define COLOR_RED                       4
#define COLOR_DISABLED                  6
#define COLOR_LIGHT_GRAY                7
#define COLOR_GRAY                      8
#define COLOR_WHITE                     15
typedef void (*PointVisitor)(int x, int y);
#define BOX_NOT_FILLED                  65535
#define EVENT_COUNT                     19
#define EVENT_LOSE_HALF                 -128
#define EVENT_LOSE_ALL                  127
typedef struct {
    BYTE repeats;
    char prestige;
    char talents;
} EventEffect;
#define PROVINCE_COUNT                  27
#define FIRST_SEA_ZONE                  27
#define SEA_ZONE_COUNT                  10
#define MAP_AREA_COUNT                  37
#define MAP_LINK_COUNT                  8
#define NO_AREA                         255
#define PROVINCE_FREE                   0
#define PROVINCE_OCCUPIED               1
#define PROVINCE_ALLY                   2
#define PROVINCE_COLONY                 3
#define PROVINCE_HOME                   4
#define PROVINCE_STATUS_COUNT           5
#define MOOD_REBELLIOUS                 0
#define MOOD_ANGRY                      1
#define MOOD_RESTLESS                   2
#define MOOD_CONTENT                    3
#define MOOD_COUNT                      4
typedef struct {
    WORD infantry_full;
    WORD cavalry_full;
    WORD infantry;
    WORD cavalry;
    WORD manpower;
    WORD manpower_full;
    BYTE full_tribute;
    BYTE terrain;
    BYTE morale;
    BYTE discipline;
    BYTE elephants;
    char loyalty;
    char unrest;
    BYTE income;
    char favor;
    BYTE tribute;
    BYTE tribute_level;
    BYTE agreed_level;
    BYTE wealth;
    BYTE status;
    BYTE tactics;
    BYTE was_lost;
    BYTE legions_raised;
    BYTE status_turns;
    BYTE distance;
    BYTE unused_1f;
} Province;
#define TRIBUTE_LEVEL_COUNT             5
#define TERRAIN_FIELD                   0
#define TERRAIN_DESERT                  1
#define TERRAIN_COUNT                   2
#define ITALY                           0
#define EGYPT                           2
#define RANK_COUNT                      9
#define RANK_CAESAR                     8
#define MAX_PRESTIGE                    256
#define DIFFICULTY_LAND_BATTLE          0
#define DIFFICULTY_CHARIOT_RACE         1
#define DIFFICULTY_ARENA                2
#define DIFFICULTY_NAVAL_BATTLE         3
#define DIFFICULTY_COUNT                4
#define DIFFICULTY_LEVELS               4
typedef struct {
    DWORD enemies_killed;
    DWORD legionaries_killed;
    DWORD enemy_ships_sunk;
    DWORD roman_ships_sunk;
    DWORD tribute;
    DWORD bets_won;
    DWORD plunder;
} CampaignTotals;
typedef struct {
    int battles, battles_won;
    int sea_battles, sea_battles_won;
    int games_sponsored;
    int races, races_won;
    int alliances;
} CampaignCounts;
#define NONE                            255
#define FORCE_READY                     0
#define FORCE_MOVED                     1
#define FORCE_FORMING                   2
#define FORCE_STATUS_COUNT              3
#define FLEET_COUNT                     6
#define FIRST_FOREIGN_FLEET             3
#define INVASION_FLEET                  6
#define SHIP_TYPE_COUNT                 3
typedef struct {
    WORD ships[SHIP_TYPE_COUNT];
    BYTE sea_zone;
    BYTE home_province;
    BYTE status;
    BYTE legion;
    BYTE men_per_ship;
    BYTE unused_0b;
} Fleet;
#define FOREIGN_FLEET_COUNT             3
#define LEGION_COUNT                    12
#define ROME_GARRISON                   12
#define COMMANDER_COUNT                 24
#define LEGION_INFANTRY                 0
#define LEGION_CAVALRY                  1
#define LEGION_CONSULAR                 2
#define LEGION_TYPE_COUNT               3
typedef struct {
    char name[6];
    WORD infantry;
    WORD cavalry;
    BYTE number;
    BYTE morale;
    BYTE province;
    BYTE type;
    BYTE status;
    BYTE met_elephants;
    BYTE commander;
    BYTE fleet;
    BYTE home_province;
    BYTE unused_13;
} Legion;
#define COMMANDER_IN_FIELD              0
#define COMMANDER_AVAILABLE             1
#define COMMANDER_DEAD                  2
typedef struct {
    char *name;
    BYTE leadership;
    BYTE voice_range;
    BYTE status;
    BYTE unused_05;
} Commander;
#define INVADER_COUNT                   14
#define GREAT_NATION_COUNT              7
#define FIRST_RANDOM_INVADER            7
#define FIRST_FLEET_CREW                11
typedef struct {
    WORD nation;
    WORD cavalry;
    WORD infantry;
    WORD active;
    BYTE elephants;
    BYTE discipline;
    BYTE morale;
    BYTE unused_0b;
} EnemyArmy;
typedef struct {
    BYTE wandering;
    BYTE area;
    EnemyArmy army;
} Invader;
#define INVASION_PERIOD_COUNT           5
#define FORCE_LIST_LINES                3
#define FLEET_BUY                       0
#define FLEET_CANCEL                    1
#define FLEET_ONE_MORE                  2
#define FLEET_ONE_LESS                  3
#define FLEET_MENU_ITEMS                4
typedef struct {
    char name[13];
    BYTE price;
} ShipOffer;
#define GAME_MENU_SAVE                  0
#define GAME_MENU_LOAD                  1
#define GAME_MENU_START_OVER            2
#define GAME_MENU_ABOUT                 3
#define GAME_MENU_DIFFICULTY            4
#define GAME_MENU_QUIT                  5
#define GAME_MENU_CONTINUE              6
#define BATTLE_MAP_SIZE                 48
#define BATTLE_MAP_EMPTY                0
#define BATTLE_CELL_BLOCKED             254
#define BATTLE_CELL_OTHER               255
typedef struct {
    char row, column;
} BattleCell;
#define BATTLE_ROMAN                    0
#define BATTLE_ENEMY                    1
#define UNIT_CAVALRY                    0
#define UNIT_ELEPHANTS                  1
#define UNIT_INFANTRY                   2
#define UNIT_COMMANDER                  3
#define FIGHTING_KIND_COUNT             3
#define UNIT_KIND_COUNT                 4
#define UNIT_NEW                        0
#define UNIT_IN_FORMATION               1
#define UNIT_CHARGING                   2
#define UNIT_FLEEING                    3
#define UNIT_GONE                       4
#define TO_HIGHER_ROW                   0
#define TO_HIGHER_COLUMN                1
#define TO_LOWER_ROW                    2
#define TO_LOWER_COLUMN                 3
#define UNIT_ORDER_COUNT                3
#define UNIT_STANDING                   0
#define UNIT_MARCHING                   1
#define UNIT_TURNING                    2
#define UNIT_FIGHTING                   3
#define UNIT_FALLING                    4
#define UNIT_ACTION_COUNT               5
typedef struct {
    int strength;
    BattleCell cell;
    WORD must_turn;
    BYTE orders[UNIT_ORDER_COUNT];
    BYTE animation;
    BYTE kind;
    BYTE side;
    char morale;
    BYTE condition;
    BYTE facing;
    BYTE step;
    BYTE action;
    BYTE next_action;
} BattleUnit;
#define UNIT_MAX_FRONT                  2
#define BATTLE_PLAN_NO_ORDER            65535
typedef struct {
    char *name;
    WORD orders[UNIT_ORDER_COUNT];
    WORD charges_later;
} BattlePlan;
#define FORMATION_COUNT                 5
#define FORMATION_PLACES                17
#define COMMANDER_PLACE                 16
#define CAVALRY_PLACES                  4
typedef struct {
    char *name;
    BattleCell places[FORMATION_PLACES];
    BattleCell origins[2];
    BYTE cavalry_places[CAVALRY_PLACES];
} Formation;
#define ELEPHANT_PLACES                 6
#define BATTLE_PLAN_COUNT               5
#define TACTICS_COUNT                   6
#define ENEMY_SIZE_COUNT                4
#define BATTLE_BUTTON_COUNT             4
#define COMMAND_STATUS                  0
#define COMMAND_DONE                    1
#define COMMAND_MELEE                   2
#define COMMAND_RETREAT                 3
#define COMMAND_NONE                    4
#define BATTLE_DRAW_LIMIT               36
typedef struct {
    int place;
    WORD picture;
    BYTE step, animation;
} BattleDraw;
#define BATTLE_ANIMATION_COUNT          84
#define BATTLE_FILE_COUNT               7
typedef struct BattlePictures {
    int first_picture;
    Sprite *sprites;
    char name[4];

    BYTE *colors;
} BattlePictures;
#define NO_INVADER                      255
#define ENEMY_SHIP                      0
#define ROMAN_SHIP                      1
#define SHIP_COUNT                      2
#define SPEED_SETTING_COUNT             5
#define SHIP_TOP_SPEED                  6
#define HEADING_COUNT                   16
#define SCREEN_SEA_BOTTOM               185
#define SHIP_FULL_CONDITION             60
#define OAR_FRAME_COUNT                 7
#define OARS_AT_REST                    6
#define RAMP_DIRECTION_COUNT            8
#define FIRST_RAMP_SPRITE               58
#define PORT                            0
#define STARBOARD                       1
#define SHIP_SIDES                      2
typedef struct {
    char x[SHIP_TYPE_COUNT][HEADING_COUNT];
    char y[SHIP_TYPE_COUNT][HEADING_COUNT];
} RampPlaces;
#define ENEMY_LEVEL                     2
#define MISSILE_COUNT                   4
#define FIRST_CLOSE_SHOT                2
#define MISSILE_FLYING                  255
#define MISSILE_MISSED                  1
#define SHIP_CIRCLE_COUNT               5
#define AXIS_X                          0
#define AXIS_Y                          1
#define NAVAL_KEY_RETREAT               4
#define GAME_TEXT_SIZE                  200
#define TEXT_RANK                       5778
#define TEXT_TALENTS                    5785
#define TEXT_STATUS                     22607
#define TEXT_TRIBUTE                    22616
#define TEXT_MANPOWER                   22627
#define TEXT_COURAGE                    22639
#define TEXT_MOOD                       22988
#define TEXT_LEVEL                      22650
#define TEXT_BC                         15550
#define TEXT_AD                         15554
#define TEXT_END_TURN                   15558
#define TEXT_BOUTS_WON                  32173
#define TEXT_FLEET_LIST                 4884
#define TEXT_LEGION_LIST                7930
#define TEXT_NO_LEGION                  5022
#define TEXT_COST                       4826
#define TEXT_AVAILABLE_TALENTS          4832
#define TEXT_BUY_KEYS                   4851
#define TEXT_GAME_DESCRIPTION           23344
#define TEXT_UNTITLED                   23771
#define TEXT_ENEMY_UNIT                 29978
#define TEXT_PANICKED                   29984
#define TEXT_CHARISMA                   29993
#define TEXT_VOICE                      30004
#define TEXT_MEN                        39098
#define DIFFICULTY_MIXED                4
#define COURAGE_LEVELS                  4
#define GAMES_IN_ROME                   0
#define GAMES_IN_PROVINCE               1
#define GAMES_PLACE_COUNT               2
#define GAMES_ANIMALS                   0
#define GAMES_GLADIATORS                1
#define GAMES_RACES                     2
#define GAMES_EVERYTHING                3
#define GAMES_KIND_COUNT                4
#define ROME_GAMES_RACE                 0
#define ROME_GAMES_SHOW                 1
#define LARGE_BLOCK_UNIT                16
#define KEY_BACKSPACE                   8
#define KEY_ENTER                       13
#define KEY_INSERT                      16
#define KEY_ESCAPE                      27
#define MOUSE_LEFT                      1
#define MOUSE_RIGHT                     2
#define ARROW_RIGHT                     1
#define ARROW_LEFT                      2
#define ARROW_DOWN                      4
#define ARROW_UP                        8
#define SHIFT_CTRL                      4
#define SHIFT_SCROLL_LOCK               16
#define LEGION_MENU_RAISE               0
#define LEGION_MENU_REINFORCE           1
#define LEGION_MENU_MARCH               2
#define LEGION_MENU_UPGRADE             3
#define LEGION_MENU_LIST                4
#define LEGION_MENU_CONTINUE            5
#define RANK_FOR_CAVALRY                2
#define RANK_FOR_CONSULAR               6
#define MANUAL_PLACE_COUNT              66
typedef struct {
    BYTE province;
    BYTE kind;
    char name[18];
} ManualPlace;
#define PLACE_DETAIL_COUNT              7
#define PLACE_KIND_COUNT                4
#define LOCKED_NAME_COUNT               7
#define HIDDEN_VILLAGE                  254
#define WATER_GROUP_COUNT               2
#define WATER_COLOR_COUNT               11
typedef struct {
    WORD red, green, blue;
} WaterColor;
#define SOUND_SLOW_SHIP                 13
#define SOUND_FAST_SHIP                 16
#define SEA_COLOR                       9
#define SMOKE_SPRITE_COUNT              3
#define ROMAN_SHIP_SUNK                 1
#define ENEMY_SHIP_SUNK                 2
#define ROMAN_FLEET_LOST                1
#define ENEMY_FLEET_LOST                2
#define BOTH_FLEETS_LOST                3
#define BOTH_FLEETS_LEFT                4
#define ROMAN_SHIP_ESCAPED              4
#define ENEMY_SHIP_ESCAPED              8
#define PALACE_STEP_COUNT               28
#define QUEEN_FACE                      0
#define QUEEN_ON_COUCH                  1
#define QUEEN_SHIP                      2
#define QUEEN_LIGHTNING                 3
typedef struct {
    char *name;
    BYTE memory_chain;
    BYTE unused_03;
    WORD loaded;
    Surface * surface;
} BackgroundFile;
#define FILE_NAME_SIZE                  13
typedef struct {
    char name[FILE_NAME_SIZE];
    DWORD size;
} FileInfo;
typedef struct {
    int (*find_first)(char *pattern, FileInfo *found);
    int (*find_next)(FileInfo *found);
    int (*open)(char *name);
    int (*create)(char *name);
    int (*read)(int file, void *to, WORD size);
    int (*write)(int file, void *from, WORD size);
    void (*seek)(int file, DWORD position);
    void (*close)(int file);
    int (*current_drive)(void);
    void (*select_drive)(int drive);
    int (*floppy_drive_count)(void);
} PlatformFiles;
#define ROME_MENU_LEGIONS               0
#define ROME_MENU_TRIBUTE               1
#define ROME_MENU_GAMES                 2
#define ROME_MENU_FLEET                 3
#define ROME_MENU_TRIBUTE_POLICY        4
#define ROME_MENU_LIST                  5
#define ROME_MENU_CONTINUE              6
#define PROVINCE_MENU_LEGIONS           0
#define PROVINCE_MENU_PLUNDER           1
#define PROVINCE_MENU_TRIBUTE           2
#define PROVINCE_MENU_GAMES             3
#define PROVINCE_MENU_FLEET             4
#define PROVINCE_MENU_LIST              5
#define PROVINCE_MENU_CONTINUE          6
#define PROVINCE_MENU_ITEMS             7
#define PROVINCE_LIST_HEADINGS          4
typedef struct {
    char * text;
    int x;
} ColumnHeading;
#define RACE_MENU_START                 0
#define RACE_MENU_CHEAT                 1
#define RACE_MENU_BET                   2
#define RACE_MENU_LEAVE                 3
#define BET_MORE                        0
#define BET_LESS                        1
#define BET_LIMIT                       2
#define BET_DONE                        3
#define CHEAT_BRIBE                     0
#define CHEAT_PHYSICIAN                 1
#define CHEAT_GODS                      2
#define CHEAT_DONE                      3
#define STEER_RIGHT                     1
#define STEER_LEFT                      2
#define STEER_UP                        4
#define STEER_DOWN                      8
#define SAVE_SIZE                       1780
#define SAVE_SIGNATURE_SIZE             4
#define SAVE_DESCRIPTION_SIZE           48
#define SAVE_SLOT_COUNT                 9
#define NO_SAVE_SLOT                    255
#define SOUND_COUNT                     17
#define DRIVER_COUNT                    4
#define DRIVER_SPEAKER                  17
#define DRIVER_ADLIB                    18
#define DRIVER_ROLAND                   19
#define DRIVER_TANDY                    20
#define NO_DRIVER                       255
#define NO_SOUND                        255
#define SOUND_TITLE                     0
#define SOUND_MAP                       1
#define SOUND_PALACE                    8
typedef struct {
    char *name;
    WORD archive;
} SoundFile;
#define SOUND_SLOT_COUNT                4
typedef struct SoundSlot {
    WORD sound;
    BYTE used;
    BYTE number;
} SoundSlot;
#define DISPLAY_IS_FINE                 0
#define DISPLAY_UNKNOWN                 1
#define DISPLAY_MONOCHROME              2
#define DISPLAY_EGA_TOO_SMALL           3
#define DISPLAY_CGA                     4
#define DISPLAY_MCGA_RGB                5
#define DISPLAY_EGA_INACTIVE            6
#define DISPLAY_PROBLEM_COUNT           7
#define DISPLAY_OPTION_COUNT            5
#define SOUND_OPTION_COUNT              8
#define STORY_TOP                       86
#define STORY_TEXT_SIZE                 256
#define REPORT_LEVELS                   4
#define ANSWER_LEAVE                    0
#define ANSWER_ATTACK                   1
#define ANSWER_FIRST_OFFER              14
#define ANSWER_KIND_COUNT               17
#define ANSWER_COUNT                    61
#define NO_ANSWER                       61
#define TOPIC_ANSWER_COUNT              3
typedef struct Font {
    BYTE *widths;
    BYTE *tops;
    BYTE *pixels;
    BYTE height;
    BYTE line_spacing;
    BYTE letter_spacing;
    BYTE wide;
} Font;
#define TEXT_ON_BACKGROUND              32768
#define TIMER_COUNT                     16
#define SECOND                          72
#define TITLE_WATER_COLOR_COUNT         5
typedef struct {
    char *heading, *names;
} Credit;
#define CREDIT_COUNT                    19
#define TITLE_LINE_COUNT                8
#define PROVINCES_PER_CHANCE            5
#define LIST_MAX_SIZE                   2560
#define DISKS_16_COLORS                 0
#define DISKS_256_COLORS                1
#define TEXT_NO_MEMORY                  544
#define TEXT_DATA_ENDING                632
#define TEXT_LIST_ENDING                638
#define TEXT_INSERT_DISK                710
#define TEXT_INTO_DRIVE                 725
#define TEXT_FILE_MISSING               752
#define TEXT_NOT_OPENED                 790
#define TEXT_NOT_FOUND                  829
#define TEXT_LOSER_QUESTION             32782
#define TURN_TICKS                      4
#define CROWD_TIMER                     1
#define TEXT_TRAINING_PRICE             31592
#define TEXT_TOO_POOR_FOR_TWO           31938
#define TEXT_CHOOSE_OWN                 31972
#define TEXT_TOO_POOR_FOR_SECOND        32010
#define TEXT_CHOOSE_OPPONENT            32089
#define TEXT_TRAINING_TOO_DEAR          32125
#define TRAINING_TEXTS                  44128
#define TRAINING_TEXT_SIZE              25
#define TALENTS_PER_LEVEL               10
#define TEXT_TITLE_FILE                 31625
#define TEXT_GLADIATOR_FILES            31638
#define TEXT_ARENA_FILES                31643
#define TEXT_NO_SHOW                    31649
#define TEXT_BETWEEN_NAMES              31679
#define TEXT_BEFORE_FIGHT               31686
#define TEXT_AFTER_FIGHT                31687
#define SOUND_FANFARE                   4
#define SOUND_CROWD                     5
#define SOUND_CROWD_LOUD                6
#define SOUND_CROWD_QUIET               7
typedef struct {
    int rows, columns;
} Footprint;
#define TEXT_CHARGE                     29800
#define TEXT_WHOLE_ARMY                 29808
#define TEXT_ALL_RETREAT                29908
#define TEXT_UNIT_RETREATS              29928
#define TEXT_BEFORE_NUMBER              29938
#define TEXT_VICTORY_TITLE              31234
#define TEXT_DEFEAT_TITLE               31254
#define TEXT_ROMANS                     31276
#define TEXT_HAVE_MET                   31299
#define TEXT_ON_FIELD                   31322
#define TEXT_USED                       31349
#define TEXT_AGAINST                    31367
#define TEXT_OF                         31388
#define TEXT_OUTCOME                    31393
#define TEXT_VICTORY                    31203
#define TEXT_DEFEAT                     31170
#define TEXT_VERSUS                     31415
#define TEXT_TABLE_ROWS                 31422
#define REPORT_SIZE                     400
typedef struct {
    WORD lost, left;
} Casualties;
#define TEXT_DESERT_FILE                29380
#define TEXT_FIELD_FILE                 29391
#define TEXT_WATER_FILE                 29404
#define TEXT_ORDERS_FILE                29501
#define FORMATION_CHANCES               30704
#define TRACK_STRAIGHT                  0
#define TRACK_BEFORE_CURVE              1
#define TRACK_CURVE                     2
#define MIDDLE_X                        159
#define MIDDLE_Y                        99
#define BORDER                          7
#define TEXT_DIFFICULTY_MENU            1062
#define TEXT_PROGRAM_DISK               1708
#define TEXT_NO_PROGRAM                 1755
#define TEXT_TITLE                      36048
#define TEXT_NEGOTIATED                 36099
#define TEXT_ALLIANCE                   36124
#define TEXT_PLURAL                     36134
#define TEXT_ALLIANCES_END              36136
#define TEXT_BATTLES                    36139
#define TEXT_BATTLES_WON                36144
#define TEXT_BATTLES_LOST               36163
#define TEXT_LEGIONARIES_KILLED         36183
#define TEXT_ENEMIES_KILLED             36214
#define TEXT_SEA_BATTLES                36244
#define TEXT_VICTORIES                  36249
#define TEXT_SEA_BATTLES_WON            36254
#define TEXT_DEFEATS                    36274
#define TEXT_ONE_SEA_BATTLE_LOST        36280
#define TEXT_NO_SEA_BATTLE              36297
#define TEXT_SEA_BATTLES_LOST           36300
#define TEXT_SHIPS                      36315
#define TEXT_ROMAN_SHIPS_SUNK           36327
#define TEXT_ENEMY_SHIPS_SUNK           36357
#define TEXT_GAMES                      36383
#define TEXT_GAMES_SPONSORED            36398
#define TEXT_NO_RACE                    36415
#define TEXT_RACES                      36418
#define TEXT_NO_RACE_WON                36435
#define TEXT_RACES_WON                  36440
#define TEXT_INCOME                     36444
#define TEXT_TRIBUTE_PAID               36459
#define TEXT_BETS_WON                   36481
#define TEXT_PLUNDER                    36504
#define TEXT_EPILOGUE                   35800
#define SUMMARY_SIZE                    600
#define EVENT_STORM_AT_SEA              0
#define EVENT_STORM_AT_ANCHOR           1
#define EVENT_NEAR_PROMOTION            2
#define EVENT_DISEASE                   3
#define TEXT_STORM                      1796
#define TEXT_CAUGHT_AT_SEA              1858
#define TEXT_AT_ANCHOR                  1878
#define TEXT_SHIPS_LOST                 1841
#define TEXT_DISEASE                    1899
#define TEXT_TENTH_DIES                 1946
#define TEXT_FULL_STOP                  3793
#define TEXT_RANK_TOO_LOW               4632
#define TEXT_NO_MORE_FLEETS             4676
#define TEXT_NO_COAST                   4724
#define TEXT_FOREIGN_FLEET              4748
#define TEXT_ALL_FLEETS_BUILT           4790
#define TEXT_FLEET_HAS_ACTED            4936
#define TEXT_ALL_HAVE_ACTED             4970
#define TEXT_CHOOSE_FLEET               5008
#define TEXT_ALL_FLEETS                 5027
#define FLEET_HEADINGS_X                80
#define LEGION_HEADINGS_X               115
#define TEXT_REALLY_QUIT                370
#define TEXT_EMPIRE_LOST                383
#define PART_POSITION                   46080
#define PART_SIZE                       50192
#define SEGMENT_SIZE                    65536
typedef struct {
    Rect area;
    WORD text_color;
    WORD items;
    WORD title;
    BYTE item_count;
    BYTE one_handle;
    WORD active;
} StoredMenu;
typedef struct {
    WORD widths, tops, pixels;
    BYTE height, line_spacing, letter_spacing, wide;
} StoredFont;
typedef struct {
    WORD first_picture;
    WORD sprites;
    char name[4];
    WORD colors;
} StoredBattlePictures;
typedef struct {
    WORD next, child, sprite, frame_offsets;
    char x, y;
    WORD visible;
    BYTE frame_count, frame, frame_time, frame_delay;
} StoredNode;
#define NODES                           32908
#define NODE_COUNT                      48
#define CHARIOT_NODES                   33740
#define TEXT_VERSION                    1134
#define TEXT_ABOUT                      1518
#define TEXT_QUIT_QUESTION              1650
#define TEXT_ROME_WANTS_GAMES           3950
#define TEXT_GOVERNOR                   4018
#define TEXT_WANTS_GAMES                4035
#define TEXT_GAMES_TOO_DEAR             5225
#define TEXT_GAMES_HELD                 5276
#define TEXT_RACE_WAS_HELD              5596
#define TEXT_RACE_TOO_DEAR              5619
#define TEXT_BUILDING_TOO_DEAR          5662
#define TEXT_BUILD_QUESTION             5710
#define TEXT_SHOW_WAS_HELD              5754
#define TEXT_RESERVE                    23112
#define TEXT_RESERVE_CLEARED            23119
#define TEXT_FAILED                     23151
#define TEXT_BYTES                      23160
#define TEXT_FREED_NOTHING              23126
#define TEXT_ARMY_FROM                  15568
#define TEXT_INVADES                    15582
#define TEXT_LINE_END                   15592
#define TEXT_MEETS_ENEMY                15594
#define TEXT_ON_LAND                    15619
#define TEXT_AT_SEA                     15636
#define TEXT_ARMY_AT_ROME               15773
#define TEXT_MEETS_GARRISON             15796
#define TEXT_FLEET_DESTROYED            15822
#define TEXT_ROME_FILE                  22657
#define TEXT_LAND_FILE                  22722
#define TEXT_HORIZON_FILE               22734
#define TEXT_CLOUDS_FILE                22746
#define TEXT_ROME                       23106
#define TEXT_ALL_LEGIONS_RAISED         7324
#define TEXT_NO_MORE_LEGIONS            7354
#define TEXT_LEGION_HAS_ACTED           7438
#define TEXT_LEGIONS_HERE               7512
#define TEXT_LEGION_TOO_EXPENSIVE       7530
#define TEXT_RANK_TOO_LOW_FOR_CAVALRY   7582
#define TEXT_RANK_TOO_LOW_FOR_CONSULAR  7632
#define TEXT_NO_BETTER_TYPE             7682
#define TEXT_BECOMES_CONSULAR           7718
#define TEXT_BECOMES_CAVALRY            7756
#define TEXT_LEGION_FULL                7796
#define TEXT_TOO_FEW_RECRUITS           7832
#define TEXT_ALL_LEGIONS_HEADINGS       7884
#define TEXT_LEFT_BEHIND                7976
#define TEXT_CHOOSE_LEGION              8030
#define TEXT_ALL_LEGIONS                8048
#define TEXT_GETS_COMMAND               8073
#define WINDOW_SIZE                     4096
#define SHORTEST_COPY                   3
#define LONGEST_COPY                    18
#define READ_SIZE                       1024
#define PACKED_END                      -1
typedef struct {
    int file;
    WORD left;
    int size, next;
    BYTE bytes[READ_SIZE];
} PackedFile;
typedef struct {
    BYTE window[WINDOW_SIZE];
    WORD place;
    BYTE *to;
} Unpacked;
#define TEXT_PLACES_FILE                25535
#define TEXT_QUESTION                   25546
#define TEXT_PROVINCE                   25559
#define TEXT_QUESTION_END               25580
#define TEXT_KEY                        25668
#define TEXT_HIDDEN_VILLAGE             22134
#define SEA_LEFT                        15
#define SEA_TOP                         15
#define SEA_RIGHT                       304
#define SEA_BOTTOM                      170
#define FIGHT_TEXT_SIZE                 300
#define TEXT_ROMANS_BOARD               37894
#define TEXT_ENEMIES_BOARD              37973
#define TEXT_ROMANS_BEATEN              38014
#define TEXT_ENEMIES_BEATEN             38106
#define TEXT_BOTH_BEATEN                38193
#define TEXT_FLEETS_MET                 36526
#define TEXT_PLACE                      36536
#define TEXT_PLACE_END                  36569
#define TEXT_ENEMY_SHIP_SUNK            36666
#define TEXT_ROMAN_SHIP_SUNK            36766
#define TEXT_BOTH_SHIPS_SUNK            36834
#define TEXT_ENEMY_SHIP_FLED            36926
#define TEXT_WON_AFTER_FLIGHT           37016
#define TEXT_LOST_AFTER_FLIGHT          37116
#define TEXT_WON_WITHOUT_FLAGSHIP       37200
#define TEXT_LOST_WITHOUT_FLAGSHIP      37256
#define TEXT_WON                        37348
#define TEXT_LOST                       37484
#define TEXT_BOTH_LOST                  37630
#define TEXT_RETREAT                    37732
#define STATUS_LEFT                     144
#define STATUS_MIDDLE                   159
#define STATUS_RIGHT                    174
#define TEXT_OPENING_FILE               38860
#define TEXT_OPENING_PICTURE_FILE       38884
#define TEXT_OARS_FILES_1               38872
#define TEXT_OARS_FILES_2               38878
#define TEXT_MISSILE_FILES              38896
#define TEXT_SMOKE_FILES                38902
#define TEXT_SHAPES_FILE                38907
#define TEXT_FLAG_FILES                 38919
#define TEXT_ATTACK_AGAIN               36590
#define TEXT_SINKING_FILES              39212
#define TEXT_NO_ROMAN_PICTURES          39288
#define TEXT_NO_ENEMY_PICTURES          39317
#define TEXT_SHARK_FILES                39349
#define SPRITE_HALL                     0
#define SPRITE_WALL                     1
#define SPRITE_GUARD                    2
#define SPRITE_VISITOR                  3
#define VISITOR_STEPS                   13
#define WALL_X                          224
#define SCENE_BOTTOM                    63
#define TEXT_HEADERS_ENDING             644
#define TEXT_PIXELS_ENDING              652
#define TEXT_NO_LARGE_BLOCK             560
#define TEXT_CARD_FULL                  576
#define TEXT_NO_HEADERS                 809
typedef struct {
    int width;
    int hotspot_x, hotspot_y;
    BYTE row_bytes;
    BYTE height;
    BYTE transparent;
    BYTE palette;
} PictureHeader;
typedef struct {
    PictureHeader picture;
    WORD offset;
    WORD segment;
} SpriteHeader;
#define PIXELS_START                    2
typedef struct {
    Sprite *sprites;
    WORD count;
    SpriteHeader *headers;
    WORD *plane_sizes;
    WORD block_size;
} SpriteFiles;
#define TEXT_PLUNDER_QUESTION           22462
#define TEXT_LEGION_NEEDED              22476
#define TEXT_PLUNDERED                  22516
#define TEXT_PEOPLE_ANGRY               22546
#define TEXT_NOTHING_TO_PLUNDER         22580
#define TEXT_PROVINCE_LIST              22255
#define TEXT_ARMY_OF                    22755
#define TEXT_ARMY_IS_IN                 22774
#define TEXT_FLEET_IS_IN                22779
#define LINES_PER_PAGE                  14
#define TEXT_PICTURE_FILE               33786
#define TEXT_SPRITES_FILE               33799
typedef struct {
    int picture;
    int x;
    int step;
} Team;
#define START_X                         331
#define STOP_X                          56
#define GONE_X                          -90
#define RUN_STEPS                       4
#define STAND_STEP                      4
#define TRIUMPH_TEAMS                   10
#define SPRITE_CAESAR                   20
#define SPRITE_CAESAR_WAVES             21
#define SPEED_LEFT                      14
#define SPEED_TOP                       183
#define SPEED_BOTTOM                    186
#define SPEED_LENGTH                    110
#define SPEED_FULL                      130
#define TEXT_BET                        35141
#define TEXT_ODDS                       35152
#define TEXT_TO_ONE                     35168
#define TEXT_TOO_DEAR                   33888
#define TEXT_ONLY_ONCE                  34432
#define TEXT_DRIVER_BRIBED              34071
#define TEXT_ALL_BRIBED                 35120
#define TEXT_PHYSICIAN                  34120
#define TEXT_GODS                       34273
#define TEXT_CHARIOTS_FILE              33772
#define TEXT_LAPS_FILE                  33777
#define TEXT_MEDICS_FILE                33782
#define TEXT_CIRCUS_FILE                34735
#define TEXT_EMPTY                      15874
#define TEXT_LEAVE_QUESTION             33998
#define TEXT_NO_BET_QUESTION            34746
#define TEXT_NOT_AT_FINISH              34035
#define TEXT_SPEED                      34776
#define TEXT_STAMINA                    34778
#define TEXT_WHEELS                     34780
#define TRACK_TOP                       61
#define WRECK_SPEED                     70
#define SPRITE_EMPTY_STRETCHER          0
#define SPRITE_FULL_STRETCHER           25
#define SPRITE_DRIVER                   29
typedef struct {
    BYTE *pictures;
    FrameOffset *offsets;
    int step_count;
    int dropped;
} Rescue;
#define TEXT_NEW_GAME_FILE              23298
#define TEXT_INSERT_SAVE_DISK           23215
#define TEXT_INSERT_GAME_DISK           23263
#define TEXT_SAVE_FILE                  23314
#define TEXT_CHOOSE_SLOT                23320
#define TEXT_CHOOSE_GAME                23370
#define TEXT_DRIVE_NAME                 23630
#define TEXT_WRITE_FAILED               23633
#define TEXT_CREATE_FAILED              23666
#define TEXT_EMPTY_SLOT                 23701
#define TEXT_LOAD_FAILED                23732
#define TEXT_SAVE_PATTERN               23764
#define TEXT_LOAD_PATTERN               23780
#define TITLE_X                         160
#define TITLE_Y                         46
#define LINE_X                          65
#define FIRST_LINE_Y                    63
#define LINE_HEIGHT                     10
#define TEXT_SOUND_ENDING               16196
#define TEXT_NO_MOUSE                   25346
#define TEXT_NOT_SUPPORTED              39506
#define TEXT_REMOVE_PROGRAMS            39521
#define TEXT_CLICK                      15918
#define TEXT_COLORS_FILE                25392
#define TEXT_PANEL_FILE                 25452
#define TEXT_MOOD_FILE                  25406
#define TEXT_PALACE_FILES               20180
#define TEXT_QUEEN_FILES                20186
#define TEXT_WINDOW_FILES               20192
#define TEXT_TALK_FILE                  20196
#define TEXT_LEADER_FILE                20206
#define TEXT_SCOUT_FILE                 24225
#define TEXT_WEALTH_OF                  24235
#define TEXT_WEALTH_IS                  24250
#define TEXT_ARMY_IS                    24255
#define TEXT_SOLDIERS_KNOWN_FOR         24270
#define TEXT_LEADER_OF                  24309
#define TEXT_GREETS                     24326
#define TEXT_ARRIVES_IN                 16341
#define TEXT_MEETS_REBELS               16354
#define TEXT_GUEST_SHOWN_OUT            19724
#define TEXT_FEAST                      19924
#define TEXT_ON_BOARD                   20008
#define TOPIC_UNWELCOME                 0
#define TOPIC_WELCOME                   1
#define TOPIC_ALLIANCE                  2
#define TOPIC_TOO_MUCH_TRIBUTE          3
#define TOPIC_EVENING                   15
#define TOPIC_FIRST_REFUSAL             17
#define TOPIC_LAST_REFUSAL              19
#define TOPIC_NIGHT                     21
#define TOPIC_GUEST_LEAVES              22
#define TALKS_LEFT                      0
#define TALKS_BATTLE                    1
#define TALKS_ALLIANCE                  2
#define TEXT_STORY_FILE                 27159
#define TEXT_WORLD_FILE                 27181
#define TEXT_WORLD_PICTURE_FILE         27191
#define TEXT_PICTURES_MISSING           27201
#define TEXT_SCENE                      26137
#define PANEL_X                         84
#define PANEL_Y                         40
#define TEXT_REBELLION_IN               204
#define TEXT_REBELLION_END              220
#define TEXT_REBELS_IN                  270
#define TEXT_PROVINCE_LOST              294
#define TEXT_REVOLT_IN                  347
#define TEXT_REVOLT_FAILS               362
#define FIRST_DANGEROUS_TURN            5
typedef struct {
    WORD ax, bx, cx, dx, es;
    void *memory;
    int zero, carry;
} Registers;
typedef void (*InterruptHandler)(void);
#define INTERRUPT_TIMER                 8
#define INTERRUPT_KEYBOARD              9
#define INTERRUPT_DISK_ERROR            36
#define INTERRUPT_BIOS_TIMER            100
#define DISK_ERROR_IGNORE               0
#define INTERRUPT_DOS                   33
#define EXIT_DISK_ERROR                 20
#define ERROR_BAD_DISK                  13
#define DOS_SELECT_DRIVE                14
#define DOS_CURRENT_DRIVE               25
#define DOS_SET_FOUND_FILE              26
#define DOS_CREATE                      60
#define DOS_OPEN                        61
#define DOS_CLOSE                       62
#define DOS_READ                        63
#define DOS_WRITE                       64
#define DOS_SEEK                        66
#define DOS_FIND_FIRST                  78
#define DOS_FIND_NEXT                   79
typedef struct {
    BYTE search[26];
    WORD size[2];
    char name[FILE_NAME_SIZE];
} FoundFile;
#define KEY_7                           71
#define KEY_8                           72
#define KEY_MINUS                       74
#define KEY_4                           75
#define KEY_PLUS                        78
#define KEY_3                           81
#define DRIVER_TICK                     0
#define DRIVER_PLAY                     1
#define DRIVER_STOP                     2
#define DRIVER_SOUND_OFF                3
#define DRIVER_SOUND_ON                 4
typedef struct {
    void (*tick)(void);
    void (*play)(BYTE *song);
    void (*stop)(void);
    void (*sound_off)(void);
} SoundDriver;
#define INTERRUPT_MOUSE                 51
#define MOUSE_RESET                     0
#define MOUSE_READ                      3
#define MOUSE_MOVE                      4
#define MOUSE_PRESSES                   5
#define MOUSE_RELEASES                  6
#define MOUSE_LIMIT_X                   7
#define MOUSE_LIMIT_Y                   8
#define PORT_ADLIB                      904
#define PORT_ADLIB_VALUE                905
#define REGISTER_TIMER                  2
#define REGISTER_TIMER_CONTROL          4
#define PORT_TIMER                      64
#define PORT_TIMER_MODE                 67
#define TIMER_MODE                      182
#define GAME_COUNT                      16383
#define BIOS_COUNT                      65535
#define TICKS_FOR_BIOS                  4
#define PORT_INTERRUPTS                 32
#define END_OF_INTERRUPT                32
#define INTERRUPT_VIDEO                 16
#define SCREEN_SEGMENT                  40960
#define TANDY_SCREEN_SEGMENT            47104

typedef struct {
    void *at;
    WORD size;
} SavedPart;
