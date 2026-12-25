/* Loading and playing sounds */
#include "game.h"

WORD large_block_reserve(WORD);
void sound_silence(void);
int archive_open(WORD, Archive *);
WORD load_file(WORD);
void lzss_unpack(int, BYTE far *, WORD);
extern WORD sound_driver_at;
void archive_read_size(Archive *, DWORD far *);
void archive_close(Archive *);
void large_block_free(void *);
ArchiveEntry *archive_seek(char *, Archive *, ArchiveItem *);
void sound_load(BYTE);
void sound_start(BYTE *);

static SoundSlot sound_slots[4];

BYTE sound_on = 0;
BYTE sound_driver_number = 17;
WORD sound_present = 0;
BYTE sound_playing = 255;
SoundFile sound_files[21] = {
    { "cn1", 3 },
    { "cn2", 5 },
    { "cn3a", 0 },
    { "cn3b", 0 },
    { "cn4a", 6 },
    { "cn4b", 6 },
    { "cn4c", 6 },
    { "cn4d", 6 },
    { "cn6", 7 },
    { "cn7a", 2 },
    { "cn7b", 2 },
    { "cn8a", 2 },
    { "cn8b", 2 },
    { "cn9a", 8 },
    { "cn9b", 8 },
    { "cn9c", 8 },
    { "cn9d", 8 },
    { "speaker", 3 },
    { "adlib", 3 },
    { "roland", 3 },
    { "tandy", 3 }
};

/* 0:5d44 */
void sound_stop(void)
{
    sound_playing = 0xff;
    sound_silence();
}

/* 0:5d4d - Play a sound, unless it is the one that was started last. It is loaded if necessary. */
void sound_play(BYTE number)
{
    BYTE slot;

    sound_load(number);
    if (sound_playing != number)
        for (slot = 0; slot < 4; slot++)
            if (sound_slots[slot].number == number) {
                sound_start(sound_slots[slot].sound);
                sound_playing = number;
            }
}

/* 0:5d97 - Load a sound, if it is not in memory yet. Nothing happens if all slots are in use. */
void sound_load(BYTE number)
{
    BYTE slot, found = 0xff;

    for (slot = 0; slot < 4; slot++)
        if (sound_slots[slot].used && sound_slots[slot].number == number) {
            found = slot;
            break;
        }
    if (found == 0xff) {
        for (slot = 0; slot < 4; slot++)
            if (sound_slots[slot].used == 0) {
                found = slot;
                break;
            }
        if (found != 0xff) {
            sound_slots[found].sound = load_file(number);
            if (sound_slots[found].sound) {
                sound_slots[slot].number = number;
                sound_slots[found].used = 0xff;
            }
        }
    }
}

/* 0:5e3e - Free the memory of a sound. After that, any sound can be started again. */
void sound_free(BYTE number)
{
    BYTE slot, found = 0xff;

    for (slot = 0; slot < 4; slot++)
        if (sound_slots[slot].used && sound_slots[slot].number == number) {
            found = slot;
            break;
        }
    if (found != 0xff) {
        large_block_free(sound_slots[found].sound);
        sound_slots[found].sound = 0;
        sound_slots[found].used = 0;
        sound_playing = sound_slots[found].number = 0xff;
    }
}

/* 0:5eaa - Load the driver that was chosen when the game was started. */
void sound_driver_load(void)
{
    WORD number;
    DWORD one;

    sound_on = 0;
    number = sound_driver_number;
    if (number == 0xff)
        return;
    sound_driver_at = load_file(number);
    one = 1;
    if (sound_driver_at) {
        sound_on = 0xff;
        sound_present = -one;
    } else
        sound_present = 0;
}

/* 0:5ed9 - Load a sound or a driver. NULL if that is not possible; sounds need a driver. */
WORD load_file(WORD number)
{
    WORD block = 0;
    char name[13];
    Archive archive;
    ArchiveItem item;
    long size;
    BYTE far *place;

    if (sound_present == 0 && number < 17)
        return 0;
    strcpy(name, sound_files[number].name);
    strcat(name, ".lzw");
    if (archive_open(sound_files[number].archive, &archive)) {
        if (archive_seek(name, &archive, &item) && item.entry->flags & 0x80) {
            archive_read_size(&archive, &size);
            if (size < 65535L) {
                item.size = size;
                FP_SEG(place) = item.segment = large_block_reserve((item.size + 15) >> 4);
                if (item.segment >> 8 != 0xff) {
                    FP_OFF(place) = 0;
                    lzss_unpack(archive.file, place, item.entry->size - 4);
                    block = item.segment;
                }
            }
        }
        archive_close(&archive);
    }
    return block;
}
