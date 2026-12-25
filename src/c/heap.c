/* Memory */
#include "game.h"

extern char file_buffer[1024];
void message_show(char *text);
void show_failure(char *what, WORD size);

/* 0:7488 */
void *heap_reserve(WORD size)
{
    void *block;

    block = malloc(size);
    if (block == 0)
        show_failure("malloc", size);
    return block;
}

/* 0:74ac - All bytes are 0. */
void *heap_reserve_cleared(WORD count, WORD size)
{
    void *block;

    block = calloc(count, size);
    if (block == 0)
        show_failure("calloc", size * count);
    return block;
}

/* 0:74db */
void heap_free(void *block)
{
    if (block)
        free(block);
    else
        message_show("free passed NULL pointer");
}

/* 0:74fa - Tell the player that there is not enough memory. */
void show_failure(char *what, WORD size)
{
    char number[34];

    strcpy(file_buffer, what);
    strcat(file_buffer, " failed\n");
    strcat(file_buffer, ultoa((long)size, number, 10));
    strcat(file_buffer, " bytes attempted");
    message_show(file_buffer);
}
