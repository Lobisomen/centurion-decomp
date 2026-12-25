/* The .DAT and .DIR files: finding, loading and unpacking what is in them */
#include "game.h"

extern WORD two_floppy_drives;
int read_background(WORD number, Archive *archive);
extern char locked_name_4[7];
extern char locked_name_2[6];
void sprite_remap_colors(BYTE colors[16], Sprite *sprite);
extern char locked_name_3[6];
void lzss_unpack(int file, BYTE far *to, WORD packed_size);
extern WORD graphics_display;
ArchiveEntry *archive_seek(char *name, Archive *archive, ArchiveItem *item);
extern WORD runs_from_floppy;
extern char locked_name_0[6];
void picture_planes_copy(Sprite *from, Surface *to);
extern char cent_name[5];
extern char locked_name_1[6];
int load_pixels(ArchiveItem *pixels, Archive *archive, Sprite *sprites, BYTE colors[16]);
ArchiveEntry * archive_find(char *name, ArchiveEntry *entries, WORD first, WORD last);
extern char locked_name_5[6];
extern char locked_name_6[5];
void * heap_reserve(WORD);
void drive_select(BYTE);
void large_block_free(void *);
void game_quit(int code);
WORD large_block_reserve(WORD);
void heap_free(void *block);
void picture_to_planes(Sprite *, BYTE far *);
void message_show_about(char *name, char *text);
void archive_read_size(Archive *archive, DWORD far *size);
void picture_free(Sprite *);
int drive_current(void);
void message_show(char *);
void picture_expand(Sprite *from, Surface *to);

Surface backgrounds[5];
int background_memory;
WORD own_segment;
WORD *plane_sizes;
WORD plane_block_size;
int sprite_count;

char no_data_memory_text[16] = ":No Data Memory";
char no_dos_memory_text[15] = ":No DOS Memory";
char no_ega_memory_text[16] = ":No EGA Memory";
BackgroundFile background_files[5] = {
    { "map.cbm", 0, 0, 0, backgrounds },
    { "bb1.cbm", 0, 0, 0, backgrounds + 1 },
    { "bb2.cbm", 1, 0, 0, backgrounds + 2 },
    { "raceest.cbm", 2, 0, 0, backgrounds + 3 },
    { "arenabtm.cbm", 3, 0, 0, backgrounds + 4 }
};
char data_file_ending[5] = ".DAT";
char directory_file_ending[5] = ".DIR";
char headers_name[8] = "HDR.LZW";
char pixels_name[8] = "DAT.LZW";
DWORD archive_signature = 3503344330;
char *disk_names[3] = { "Program", "Data 1", "Data 2" };
char *archive_names[10] = {
    locked_name_1, "batlvga", locked_name_6, cent_name, locked_name_5, locked_name_3, locked_name_2, locked_name_0,
    locked_name_4, "navl"
};
BYTE archive_disks[10][2] = {
    { 1, 2 },
    { 0, 0 },
    { 0, 0 },
    { 0, 0 },
    { 1, 2 },
    { 1, 2 },
    { 1, 0 },
    { 1, 2 },
    { 1, 2 },
    { 0, 0 }
};

/* 0:0f0a - Unpack an entry to a place that is large enough. Nothing happens if it is not packed, or
 * has exactly 64 KB, which is too much for one segment. */
int archive_load_to(char *name, Archive *archive, WORD segment, BYTE *to)
{
    DWORD size;
    BYTE far *place;
    ArchiveItem item;

    if (archive_seek(name, archive, &item)) {
        if (item.entry->flags & 0x80) {
            archive_read_size(archive, &size);
            if (size != 65536L) {
                item.size = size;
                FP_SEG(place) = item.segment = segment;
                FP_OFF(place) = to;
                lzss_unpack(archive->file, place, item.entry->size - 4);
            }
        }
        return -1;
    }
    return 0;
}

extern char file_buffer[1024];

/* 0:0f79 - Open one of the game's archives. If that fails, the player is told. Memory and files
 * that were in use by then are not given back. */
int archive_open(WORD number, Archive *archive)
{
    char name[13];
    FoundFile info;
    DWORD signature;
    char *title;
    ArchiveEntry *entries;
    int file, found, opened, disks;
    WORD size, done = 0;

    found = opened = disks = 0;
    if (graphics_display == 2)
        disks = 1;
    strncpy(name, title = archive_names[number], 8);
    name[8] = 0;
    strcat(name, directory_file_ending);
    while (found == 0) {
        if (_dos_findfirst(name, 0, &info) == 0)
            found = -1;
        else if (runs_from_floppy && two_floppy_drives) {
            drive_select(drive_current() ^ 1);
            if (_dos_findfirst(name, 0, &info) == 0)
                found = -1;
        }
        if (found == 0)
            if (runs_from_floppy) {
                strcpy(file_buffer, "Please Insert ");
                strcat(file_buffer, disk_names[archive_disks[number][disks]]);
                strcat(file_buffer, " Disk\n Into Drive A: or B:");
                message_show(file_buffer);
            } else {
                message_show("Exiting Program\nCannot Find Data File");
                game_quit(4);
            }
    }
    if (_dos_findfirst(name, 0, &info) == 0) {
        size = min(info.size[0], 2560);
        entries = archive->entries = heap_reserve(size);
        if (entries == 0)
            message_show_about(title, no_data_memory_text);
        else {
            archive->size = size;
            if (_dos_open(name, 0, &file) == 0) {
                _dos_read(file, entries, size, &done);
                _dos_close(file);
                strncpy(name, title, 8);
                name[8] = 0;
                strcat(name, data_file_ending);
                if (_dos_open(name, 0, &file) == 0) {
                    archive->file = file;
                    _dos_read(file, &signature, 4, &done);
                    if (signature == archive_signature)
                        opened = -1;
                }
            }
        }
    }
    if (opened != -1)
        message_show_about(title, ":OpenConcat Failed");
    return opened;
}

/* 0:1170 - Read the number in front of packed data: its size after unpacking. It is 0 if the file
 * ends there. */
void archive_read_size(Archive *archive, DWORD far *size)
{
    WORD done;

    _dos_read(archive->file, size, 4, &done);
    if (done != 4)
        *size = 0;
}

/* 0:11a7 */
void archive_close(Archive *archive)
{
    _dos_close(archive->file);
    heap_free(archive->entries);
}

/* 0:11c2 - Load an entry, packed or not, into new memory. */
int archive_load(char *name, Archive *archive, ArchiveItem *item)
{
    DWORD size;
    BYTE far *place;
    WORD count;

    if ((int)archive_seek(name, archive, item) != -1)
        return 0;
    FP_SEG(place) = item->segment = own_segment;
    if (item->entry->flags & 0x80) {
        archive_read_size(archive, &size);
        item->size = size;
        FP_OFF(place) = item->data = heap_reserve(item->size);
        if (item->data == 0) {
            message_show_about(name, no_data_memory_text);
            return 0;
        }
        count = item->entry->size - 4;
        lzss_unpack(archive->file, place, count);
    } else {
        item->size = item->entry->size;
        FP_OFF(place) = item->data = heap_reserve(item->size);
        if (item->data == 0) {
            message_show_about(name, no_data_memory_text);
            return 0;
        }
        _dos_read(archive->file, place, item->size, &count);
    }
    return -1;
}

/* 0:1271 */
int picture_load(char *name, Archive *archive, Sprite *sprite)
{
    WORD units, done;
    BYTE far *place;
    DWORD size;
    ArchiveItem item;

    if ((int)archive_seek(name, archive, &item) != -1)
        return 0;
    _dos_read(archive->file, sprite, 10, &done);
    if (item.entry->flags & 0x80) {
        archive_read_size(archive, &size);
        item.size = size;
    } else
        item.size = item.entry->size - 10;
    if (graphics_display == 4) {
        units = (sprite->height * ((WORD)(sprite->width + 7) >> 3) * 5 + 17) >> 4;
        FP_OFF(sprite->pixels) = 2;
        FP_SEG(sprite->pixels) = large_block_reserve(units);
        if (((BYTE *)&sprite->pixels)[3] == 0xff) {
            message_show_about(name, no_dos_memory_text);
            return 0;
        }
    }
    FP_OFF(place) = 2;
    FP_SEG(place) = large_block_reserve((item.size + 17) >> 4);
    if (graphics_display != 4) {
        FP_OFF(sprite->pixels) = FP_OFF(place);
        FP_SEG(sprite->pixels) = FP_SEG(place);
    }
    if (((BYTE *)&place)[3] == 0xff) {
        message_show_about(name, no_dos_memory_text);
        picture_free(sprite);
        return 0;
    }
    if (item.entry->flags & 0x80) {
        done = item.entry->size - 14;
        lzss_unpack(archive->file, place, done);
    } else
        _dos_read(archive->file, place, item.size, &done);
    if (graphics_display == 4) {
        picture_to_planes(sprite, place);
        large_block_free(FP_SEG(place));
    }
    return -1;
}

/* 0:13a6 - Load a background, if it is not still there from the last time. */
int background_load(WORD number, Archive *archive)
{
    WORD other;
    int loaded;

    if (background_files[number].loaded)
        return -1;
    loaded = read_background(number, archive);
    if (graphics_display != 4)
        for (other = 0; other < 5; other++)
            if (other != number)
                background_files[other].loaded = 0;
    return loaded;
}

extern WORD ega_backgrounds_start;

/* 0:13f6 - A picture has two pixels per byte. A Tandy needs it like that. For VGA, a background
 * needs one byte for each pixel: the original reads the picture into the second half of the memory,
 * one byte too early, and expands it from there. */
int read_background(WORD number, Archive *archive)
{
    WORD result = 0, other, last, done;
    Surface *surface;
    BYTE far *place;
    DWORD size;
    ArchiveItem item;
    Sprite picture;

    other = number;
    do {
        last = other;
        other = background_files[last].memory_chain;
        background_files[last].memory_chain = number;
        background_files[last].loaded = 0;
    } while (last != other);
    if (archive_seek(background_files[number].name, archive, &item)) {
        surface = background_files[number].surface;
        _dos_read(archive->file, &picture, 10, &done);
        if (item.entry->flags & 0x80) {
            archive_read_size(archive, &size);
            item.size = size;
        } else
            item.size = item.entry->size - 10;
        surface->row_bytes = picture.row_bytes;
        surface->height = picture.height;
        result = item.size;
        if (graphics_display == 4)
            surface->row_bytes >>= 2;
        if (graphics_display == 2) {
            surface->row_bytes <<= 1;
            result = item.size << 1;
        }
        result = (result + 15) >> 4;
        if (number == last) {
            if (graphics_display != 4)
                FP_SEG(surface->pixels) = item.segment = background_memory;
            else
                FP_SEG(surface->pixels) = item.segment = large_block_reserve(result);
            if (((BYTE *)&surface->pixels)[3] == 0xff) {
                message_show_about(background_files[number].name, no_dos_memory_text);
                return 0;
            }
        } else
            FP_SEG(surface->pixels) = item.segment = background_memory;
        FP_OFF(surface->pixels) = item.data = 0;
        if (graphics_display == 2) {
            item.data += item.size - 1;
            FP_OFF(picture.pixels) = item.data;
            FP_SEG(picture.pixels) = item.segment;
        }
        FP_OFF(place) = item.data;
        FP_SEG(place) = item.segment;
        if (item.entry->flags & 0x80) {
            done = item.entry->size - 14;
            lzss_unpack(archive->file, place, done);
        } else
            _dos_read(archive->file, place, item.size, &done);
        if (graphics_display == 2)
            picture_expand(&picture, surface);
        if (graphics_display == 4) {
            FP_OFF(picture.pixels) = 0;
            FP_SEG(picture.pixels) = large_block_reserve((picture.height * ((WORD)(picture.width + 7) >> 3) + 3) * 5 >> 4);
            if (((BYTE *)&picture.pixels)[3] == 0xff) {
                message_show_about(background_files[number].name, no_dos_memory_text);
                large_block_free(FP_SEG(surface->pixels));
                return 0;
            }
            ega_backgrounds_start -= surface->row_bytes * surface->height;
            if (ega_backgrounds_start < 0x4000) {
                message_show_about(background_files[number].name, no_ega_memory_text);
                return 0;
            }
            FP_OFF(surface->pixels) = ega_backgrounds_start;
            FP_SEG(surface->pixels) = 0xa000;
            picture_to_planes(&picture, place);
            picture_planes_copy(&picture, surface);
            large_block_free(FP_SEG(picture.pixels));
            large_block_free(FP_SEG(place));
        }
        result = background_files[number].loaded = -1;
    }
    return result;
}

int sprites_count(ArchiveItem *headers, Sprite *sprites);

/* 0:1639 - Load sprites that are in two files, one with their headers and one with their pixels;
 * the names of both start with `name`. If `colors` is given, all sprites get these colors in place
 * of their own ones. NULL if something goes wrong. */
Sprite *sprites_load(char *name, Archive *archive, BYTE colors[16])
{
    Sprite *sprites = 0;
    ArchiveItem headers, pixels;
    char file_name[13];

    strcpy(file_name, name);
    strcat(file_name, headers_name);
    if (archive_load(file_name, archive, &headers)) {
        sprite_count = sprites_count(&headers, sprites = (Sprite *)headers.data);
        if (sprite_count) {
            strcpy(file_name, name);
            strcat(file_name, pixels_name);
            if (archive_seek(file_name, archive, &pixels))
                if (load_pixels(&pixels, archive, sprites, colors) == 0) {
                    message_show_about(file_name, no_dos_memory_text);
                    heap_free(sprites);
                    sprites = 0;
                }
            if (graphics_display == 4)
                heap_free(plane_sizes);
        } else {
            message_show_about(name, ":Header Scan failed");
            heap_free(sprites);
            sprites = 0;
        }
    }
    return sprites;
}

/* 0:16f9 - Count the sprites, and for EGA cards, find out how much memory they need. The count is 0
 * if there is not enough memory for the list of sizes, or if the sprites are too large for one
 * block. Original quirk: in the second case, nobody frees the list. */
int sprites_count(ArchiveItem *headers, Sprite *sprites)
{
    int count;
    WORD number, size, largest = 0, end = 2;

    count = headers->size / sizeof(Sprite);
    if (graphics_display == 4) {
        plane_sizes = heap_reserve(count * 2);
        if (plane_sizes == 0)
            count = 0;
        else {
            for (number = 0; number < count; number++) {
                size = sprites[number].height * ((WORD)(sprites[number].width + 7) >> 3) * 5;
                plane_sizes[number] = size;
                end += size;
                if (largest < size)
                    largest = size;
            }
            if ((long)end + largest > 0xff00L)
                count = 0;
            else
                plane_block_size = end + largest;
        }
    }
    return count;
}

/* 0:17b2 - Load the pixels of some sprites. If their file is missing, the player is told and they
 * stay without pixels. False if there is not enough memory. */
int load_pixels(ArchiveItem *pixels, Archive *archive, Sprite *sprites, BYTE colors[16])
{
    int number, sprite;
    WORD units;
    long bytes;
    BYTE far *place;
    DWORD size;

    archive_read_size(archive, &size);
    pixels->size = size;
    if (graphics_display == 4) {
        bytes = plane_block_size + 17;
        units = bytes >> 4;
    } else
        units = (pixels->size + 17) >> 4;
    FP_OFF(place) = pixels->data = 2;
    FP_SEG(place) = pixels->segment = large_block_reserve(units);
    if (((BYTE *)&pixels->segment)[1] == 0xff)
        return 0;
    lzss_unpack(archive->file, place, pixels->entry->size - 4);
    for (number = 0; number < sprite_count; number++)
        FP_SEG(sprites[number].pixels) = pixels->segment;
    if (colors)
        for (number = 0; number < sprite_count; number++)
            sprite_remap_colors(colors, &sprites[number]);
    if (graphics_display == 4)
        for (sprite = sprite_count - 1; sprite >= 0; sprite--) {
            FP_OFF(place) = FP_OFF(sprites[sprite].pixels);
            FP_OFF(sprites[sprite].pixels) = plane_block_size -= plane_sizes[sprite];
            picture_to_planes(&sprites[sprite], place);
        }
    return -1;
}

/* 0:18c0 - Find an entry and go to its contents in the .DAT file. If it is not there, the player is
 * told and the result is NULL. */
ArchiveEntry *archive_seek(char *name, Archive *archive, ArchiveItem *item)
{
    ArchiveEntry *entry;
    int found, last;

    entry = archive->entries;
    found = 0;
    last = (WORD)archive->size / sizeof(ArchiveEntry) - 1;
    if (archive == 0)
        return 0;
    entry = archive_find(name, entry, 0, last);
    if (entry) {
        lseek(archive->file, entry->offset, 0);
        item->entry = entry;
        found = -1;
    } else
        message_show_about(name, ":not found");
    return found;
}

/* 0:1930 - Find an entry between two positions in the sorted list; NULL if it is not there. For a
 * name that sorts before the first entry the original continues with position 65535 and searches
 * unrelated memory. */
ArchiveEntry *archive_find(char *name, ArchiveEntry *entries, WORD first, WORD last)
{
    ArchiveEntry *entry;
    int middle, order;

    do {
        middle = (first + last) / 2;
        entry = &entries[middle];
        order = stricmp(name, entry->name);
        if (order < 0)
            last = middle - 1;
        else
            first = middle + 1;
    } while (order && first <= last);
    if (order)
        entry = 0;
    return entry;
}

/* 0:198d */
void archive_item_free(ArchiveItem *item)
{
    heap_free(item->data);
}

/* 0:199e - NULL is allowed. */
void sprites_free(Sprite *sprites)
{
    if (sprites) {
        picture_free(sprites);
        heap_free(sprites);
    }
}
