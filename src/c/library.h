/* Short names for types, and what the game uses of the C library */
#define NULL 0

typedef unsigned char BYTE;
typedef unsigned int WORD;
typedef unsigned long DWORD;

/* The C library */
unsigned cdecl _dos_creat(char *, unsigned, int *);
unsigned cdecl _dos_write(int, void far *, unsigned, unsigned *);
void *cdecl calloc(unsigned int, unsigned int);
void cdecl exit(int);
void cdecl free(void *);
void *cdecl malloc(unsigned int);
char *cdecl ultoa(unsigned long, char *, int);
char *cdecl ltoa(long, char *, int);
char *cdecl itoa(int, char *, int);
int cdecl strlen(char *);
int cdecl stricmp(char *, char *);
unsigned cdecl _dos_open(char *, unsigned, int *);
unsigned cdecl _dos_read(int, void far *, unsigned, unsigned *);
char *cdecl strncpy(char *, char *, unsigned int);
long cdecl lseek(int, long, int);
int cdecl _dos_close(int);
unsigned cdecl _dos_findfirst(char *, unsigned, void *);
int cdecl toupper(int);
char *cdecl strcat(char *, char *);
char *cdecl strcpy(char *, char *);
typedef struct { DWORD offset; WORD size; char name[13]; BYTE flags; } ArchiveEntry;
typedef struct { WORD data; WORD segment; WORD size; ArchiveEntry *entry; } ArchiveItem;
char *cdecl strtok(char *, char *);
char *cdecl strset(char *, int);
char *cdecl strupr(char *);
int cdecl outp(unsigned int, int);
char *cdecl strchr(char *, int);
int cdecl strcmp(char *, char *);
int cdecl abs(int);
void *cdecl memcpy(void *, void *, unsigned int);
void *cdecl memset(void *, int, unsigned int);
#pragma intrinsic(abs, memcpy, memset)

#define FP_SEG(p) (*((unsigned *)&(p) + 1))
#define FP_OFF(p) (*((unsigned *)&(p)))
#define true (-1)
#define false 0
#define DOS_TRUE (-1)
#define UINT16_MAX 0xffff
#define ORDER(facing, distance) ((BYTE)((facing) << 6 | (distance)))
#define ORDER_NONE 128
#define max(a, b) ((a) > (b) ? (a) : (b))
#define min(a, b) ((a) < (b) ? (a) : (b))
