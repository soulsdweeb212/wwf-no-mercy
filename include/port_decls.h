/* port_decls.h: the PC declarations of the game's functions and variables, PC only (Final Mutiny).
 * Adapted from include/port_decls.h of the WCW/nWo Revenge decompilation (its port-groundwork branch).
 *
 * Game files declare what they call themselves, and many declare the same function with other types: an int where
 * the function takes a pointer, an old-style "()" declaration, an int where it returns a pointer. On the N64 that
 * works, and the matched code depends on those exact declarations, so they stay. On a 64-bit PC such a call can go
 * wrong: a pointer is 8 bytes there, and floats travel in registers of their own. So this file gives the PC one
 * declaration per function or variable, with the types of its definition, and the game files keep their own
 * declarations for the N64 only (#ifndef TARGET_PC).
 *
 * common.h includes this file as its last line on PC only, after port.h, whose renames apply here too. Nothing here
 * reaches the N64 build. */
#ifndef PORT_DECLS_H
#define PORT_DECLS_H

/* sqrtf (src/main/sqrtf.c; port.h renames it n64_sqrtf). common.h declares it static for the N64 only, so that the
 * game's calls stay real calls there. */
f32 sqrtf(f32);

/* The ROM loader (src/main): func_8000062C reads ROM, func_800007D4 and func_8000093C allocate and free heap blocks,
 * func_80003AB0 builds the resource tables, func_80003BD0 looks a resource up, func_80003C94 loads one and
 * func_80003D64 unpacks one (LZSS). Their ROM addresses are RomAddr and their descriptor a ResDesc (port.h). */
void func_8000062C(RomAddr src, void *dst, s32 size);
void *func_800007D4(u32 bytes);
void func_8000093C(void *block);
void func_80003AB0(void);
void func_80003BD0(void *out, u16 id);
ResDesc func_80003C94(u16 id, void *dst);
void func_80003D64(int *src, u8 *dst);

/* The loader's tables, which func_80003AB0 allocates and fills: D_80062C10 is the resource table as the ROM has it,
 * big-endian, and D_80062C14 each resource's size once loaded. D_800A945C, the count of heap blocks in use, is not
 * declared here: the same name also stands for the bytes behind the count (+0x6 to +0x14), and each file declares the
 * view it uses. The port's definition must cover them all. */
extern u32 *D_80062C10;
extern u32 *D_80062C14;

/* Model parts (port.h's ModelPart) and their pools (ModelPool), src/main. A record parameter is void *: each file
 * reads the record through a view of its own, which follows port.h's layout ("PC definition": the file's PC version
 * of the definition takes void * where its N64 one takes its view). */
void func_8000BEB0(void *part, u8 *mesh);                            /* triangle list; PC definition */
void func_8000C1A8(void *vertices, void *mesh);                      /* vertices; PC definition */
void func_8000C314(void *part, s16 vertices, s16 triangles, s16 materialCommands); /* heap block; PC definition */
void func_8000C398(void *part, u16 id);                              /* loads a mesh; PC definition */
void func_8000C674(u16 *pixels, u16 pixelCount);                     /* a palette's grey levels */
void func_8000C8CC(void *part, s16 texture, s16 palette);            /* loads a texture; PC definition */
void func_8000CA18(void *part, s16 texture, s16 palette);            /* texture and material list */
Gfx *func_8000E784(void *part, s16 mode);                            /* textured material list; PC definition */
void func_8000F278(void *part);                                      /* untextured material list; PC definition */
void *func_80010980(void *pool, s32 count);                          /* vertices from a pool; PC definition */
Gfx *func_800109E8(void *pool, s32 count);                           /* commands from a pool; PC definition */
/* func_8000C674's weights for green and blue, and the factor that turns the sum of red, green and blue into a grey
 * level: N64 .rodata, which the files declare const. */
extern f64 D_80055B30;
extern f64 D_80055B40;
extern f64 D_80055B48;
/* The grey mode: when it is 1, func_8000C8CC turns each palette it loads grey (func_8000C674). */
extern u16 D_80047EB0;
/* func_8000F278 and func_8000E784 pick their colour combiner and render settings by it; what it stands for is not known
 * yet. */
extern u16 D_80047EB2;
/* The buffer func_8000C398 loads each mesh into, 0x600 bytes on N64 (from 0x800698F0 to the next symbol, D_80069EF0).
 * The N64 code names its bytes 1 to 3 as symbols of their own. */
extern u8 D_800698F0[0x600];

/* Effect sprites (src/main): their pairs of buffers are port.h's SpritePair. */
void func_8000F944(void *pair, s16 texture, s16 palette);            /* loads a texture and palette; PC definition */
void func_8001072C(void *vertex, s16 x, s16 y, s16 s, u16 t, u8 r, u8 g, u8 b, u8 a); /* fills one vertex */
void func_80010800(u16 *palette, s32 mode);                          /* a 16-entry palette's grey levels */
Gfx *func_80023250(void *pair, Gfx *out, u16 lod);                   /* material list; PC definition */

/* Pictures (src/ovl1): a picture drawn in tiles, and one tile's texture load. D_80103260 is overlay 1's 1.0, by which
 * func_800DACD8_ovl1 scales the height it draws a picture at. */
extern f64 D_80103260;
void func_800DACD8_ovl1(Gfx **gfxp, void *tex, s32 fmt, s32 x, s32 y, s32 texw, s32 h, s32 w, s32 dh);
void func_800E1448_ovl1(Gfx **out, void *texture, s32 format, s32 width, s32 height, s32 uls, s32 ult, s32 lrs,
                        s32 lrt);

/* ---- Functions and variables that game files declare with other types (src/main, src/ovl4) ---- */
/* The functions that game files call through declarations of their own whose types differ from the definition's
 * (tools/port_calls.py rates those calls crash or wrong value), each declared here with the types of its definition
 * as the PC compiles it. The callers' own declarations stand behind #ifndef TARGET_PC. Where a definition's
 * parameter or result is a pointer to a struct that its own file defines under a tag, the declaration names the
 * struct by that tag, and the lines below declare the tags. A caller that passes a pointer to another struct type,
 * or an integer, gets a compiler message at the call. But a tag names one type in each file: a caller whose file
 * defines its own struct under the same tag, with whatever layout, passes it without a message (short tags such as
 * C, E and W are defined so in many files). */
struct A110; struct C; struct E; struct G; struct H; struct Looks; struct Man;
struct Model; struct Move; struct N; struct Obj; struct SE; struct Task; struct V; struct Vec3; struct W;

/* One entry of the text table D_80091C84 (128 entries), 0x1C bytes on the N64 and 0x28 on the PC, where its two
 * addresses take 8 bytes each. func_80009F6C fills an entry and returns it. Each file reads the entries through a view
 * of its own, which follows this layout on the PC. */
typedef struct TextSlot {
    uptr text;   /* N64 +0x00: the text's address, or a number (TEXT_IS_NUMBER) */
    u8 *image;   /* +0x04: the heap block with the drawn text, 4 bits a pixel */
    s32 size;    /* +0x08: its bytes */
    s16 pitch;   /* +0x0C: pixels from one row to the next */
    s16 height;  /* +0x0E */
    u16 width;   /* +0x10 */
    u16 flags;   /* +0x12 */
    u16 length;  /* +0x14: the characters counted by func_80008694 */
    u16 unk16;   /* +0x16 */
    s32 sum;     /* +0x18: func_80008694's check sum of the text */
} TextSlot;
_Static_assert(sizeof(TextSlot) == 0x28, "TextSlot's PC layout");

/* A text that func_800DBE60 draws: the text's entry, its place and its scale in halves. The N64 code names the fields
 * of the two records by symbols of their own, D_80153194 to D_8015319C and D_801531A4 to D_801531AC; the PC reaches
 * them through the records. They keep the N64's 0xC bytes, so they cover none of the variables behind them
 * (D_801531A0, D_801531A2 and D_801531B0). */
typedef struct TextSprite {
    s16 id;              /* +0x00: the palette in D_80144800; -1: nothing is drawn */
    s16 scale;           /* +0x02 */
    s16 x;               /* +0x04: the middle */
    s16 y;               /* +0x06: the top */
    SLOT_OF(TextSlot) tex; /* +0x08: a handle */
} TextSprite;
_Static_assert(sizeof(TextSprite) == 0xC, "TextSprite keeps the N64's layout");
extern TextSprite D_80153194;
extern TextSprite D_801531A4;
/* Where the N64 tests bit 30 of a text argument: a caller passes 0x40000000 | number to draw a number (overlay 1's
 * cache passes 0xC0000000 | number, see MenuKey below), and an N64 address (0x80xxxxxx) has that bit clear. A PC
 * address may have it set, so the PC looks at the bits above it too: a value below 0x100000000 whose bit 30 is set
 * (its bits 30 and up are 1 or 3) is a number. */
#define TEXT_IS_NUMBER(text) ((((uptr)(text) >> 30) & ~(uptr)2) == 1)

/* Three records that func_8001692C and func_80023E9C build and func_80016B94 and func_80024AE4 free, all in src/main.
 * Their addresses take 8 bytes each on the PC. Each file reads them through a view of its own, which follows these
 * layouts on the PC. */
/* A mesh with its vertices and its triangle list, but no material (0x10 bytes on the N64), which func_8000D514 loads
 * and func_8000D610 frees. */
typedef struct MeshPart {
    u8 loaded;       /* N64 +0x00 */
    u8 triCount;     /* +0x01 */
    s8 vtxCount;     /* +0x02 */
    u8 firstVtx;     /* +0x03 */
    void *vtx;       /* +0x04 */
    Gfx *tri;        /* +0x08 */
    ModelPool *pool; /* +0x0C: the pool both come from, or NULL: the heap */
} MeshPart;
/* A texture with its palette and a material list (0x14 bytes on the N64), which func_8000D688 loads and func_8000DD30
 * frees. */
typedef struct TexPart {
    s16 texWidth;  /* N64 +0x00 */
    s16 texHeight; /* +0x02 */
    s32 texSize;   /* +0x04 */
    Gfx *dl;       /* +0x08 */
    u8 *tex;       /* +0x0C */
    u16 *pal;      /* +0x10 */
} TexPart;
/* Three copies of a mesh's vertices and three short lists (0x24 bytes on the N64), which func_8000DDA4 allocates,
 * func_8000DEC4 fills in turn and func_8000DE40 frees. */
typedef struct MeshRing {
    u16 used;     /* N64 +0x00 */
    u16 index;    /* +0x02 */
    u8 *vtx;      /* +0x04: the block that vtxs point into */
    u8 *vtxs[3];  /* +0x08 */
    Gfx *cmds;    /* +0x14: the block that lists point into */
    Gfx *lists[3]; /* +0x18 */
} MeshRing;
_Static_assert(sizeof(MeshPart) == 0x20 && sizeof(TexPart) == 0x20 && sizeof(MeshRing) == 0x48,
               "the PC layouts of MeshPart, TexPart and MeshRing");

/* An entry of D_80069F20, 0xC0 bytes on the N64, only used in src/main: func_80011D64 sets up the four,
 * and func_80011340 reads a resource piece by piece into the two buffers in turn. The addresses take 8
 * bytes each here. The queues are Nintendo's OSMesgQueue (two thread pointers, three counts, the messages' address),
 * which the port's functions fill in. */
typedef struct AnimChannel {
    u8 unk0;        /* N64 +0x00 */
    u8 unk1;        /* +0x01 */
    u8 cur;         /* +0x02: the buffer that the next read fills */
    u8 busy;        /* +0x03 */
    s16 anim;       /* +0x04 */
    s16 frame;      /* +0x06 */
    u8 *buf[2];     /* +0x08: 0x80 bytes each */
    s32 pos;        /* +0x10: the ROM address of the next read */
    s32 remain;     /* +0x14: the bytes still to read */
    f32 mtx[4][4];  /* +0x18 */
    void *mq[2][5]; /* +0x58: one queue for each buffer, 0x18 bytes each on the N64 */
    struct {
        u16 type;
        u8 pri;
        u8 status;
        void *retQueue;
        u8 *dramAddr;
        s32 devAddr;
        s32 size;
        void *piHandle;
    } mb[2];        /* +0x88: one read request (Nintendo's OSIoMesg) for each buffer, 0x18 bytes each on the N64 */
    u32 msg[2];     /* +0xB8: each queue's one message */
} AnimChannel;
extern AnimChannel D_80069F20[4];

/* Arrays of the records above and of port.h's, four rows or entries except where noted. Game files give
 * them N64 sizes, which do not fit the PC layouts, so the PC declares them here. */
extern ModelPart D_800A4050[4][28]; /* on the N64 D_800A4460 is [0][20], and D_800A4070 and D_800A4480 are texture
                                     * fields inside it */
extern ModelPart D_80070D60[4][20];
extern ModelPool D_80070D20[4];
extern MeshPart D_80076BC0[4][4];
extern MeshPart D_80076A60[2][11];  /* one set of meshes for all */
extern MeshPart D_80076920[2][2][5]; /* one set of meshes for all */
extern ModelPool D_80076578[1];     /* their pool */
extern TexPart D_800767E0[4][4];
extern MeshRing D_800765A0[4][4];
extern u8 *D_80076CF8[4][2];        /* heap blocks */

/* Arrays of port.h's SceneNode and ModelPart, and single ones. Game files declare each with a type of their own whose
 * size is the N64's. Where they also name a field inside an array by a symbol of its own, the PC reaches the field
 * through the array. Each array has as many rows as fill the N64's memory up to the next variable. */
extern SceneNode D_80071DA0[4][20];
extern SceneNode D_800771D0[12];
extern SceneNode D_80077ED0[8];
extern SceneNode D_800785B0[25];
extern SceneNode D_8007A290;
extern SceneNode D_8007A3B0[7];
extern SceneNode D_8007AB28;
extern SceneNode D_8007AC40[4];
extern SceneNode D_8007B080[6];
extern SceneNode D_8007B6E0[2];
extern SceneNode D_8007D7B0;
extern SceneNode D_8007E868;
extern SceneNode D_8007EC60[61];
extern SceneNode D_80082D40[9];
extern SceneNode D_800836D8;
extern SceneNode D_80083B78;
extern SceneNode D_80084000[4];
extern SceneNode D_80084630[9];
#define D_80084B58 (&D_80084630[6]) /* a name of its own in the N64 code, which also steps through all nine */
extern SceneNode D_80088278[4];
extern SceneNode D_80088748[4];
extern SceneNode D_80088F18;
extern SceneNode D_80091CC0[4][28];
extern SceneNode D_80151F00;
extern SceneNode D_801520B0;
extern SceneNode D_801532E0[5];
extern SceneNode D_80153788;
extern SceneNode D_80153868;
extern SceneNode D_80153A88[2];
extern SceneNode D_80153C40[2];
extern SceneNode D_80154668[4];
extern SceneNode D_80154B80[4];
extern SceneNode D_80155198[4];
extern SceneNode D_801555D8;
extern SceneNode D_801556F0[4];
extern SceneNode D_80155B50[4];
extern SceneNode D_80157D30;
extern SceneNode D_80157E48;
extern SceneNode D_80157F60[4][3];
extern SceneNode D_80158F18; /* the N64 code names its work field D_80158F2C */
extern SceneNode D_801589C0[4];
extern ModelPart D_80077C20[12];
extern ModelPart D_80079B30[25];
extern ModelPart D_8007A048;
extern ModelPart D_8007A080[8];
extern ModelPart D_8007A228[2];
extern ModelPart D_8007A370;
extern ModelPart D_8007A9B8[7];
extern ModelPart D_8007AC08;
extern ModelPart D_8007AFB0[4];
extern ModelPart D_8007B5A8[2][3];
extern ModelPart D_8007C0A0[2][3];
extern ModelPart D_8007C1E0[2][9];
extern ModelPart D_8007C590[2][22];
extern ModelPart D_8007CE90[2][22];
extern ModelPart D_800820D0[61];
extern ModelPart D_80083500[9];
extern ModelPart D_80083800[17];
extern ModelPart D_80083C98[16];
extern u8 D_800A8980[4][0x270]; /* four records without addresses, as on the N64; D_800A8BD4 is the first's +0x254 */
extern ModelPart D_80153948[3];
extern ModelPart D_801539E8[3];
extern ModelPart D_80153E00[2][10];
extern ModelPart D_80154210[2][10];
extern ModelPart D_80154AA8[4];
extern ModelPart D_80154F08[4];
extern ModelPart D_80154FD8[4];
extern ModelPart D_801550A8[4];
extern ModelPart D_80155508[4];
extern ModelPart D_801556B8;
extern ModelPart D_80155A60[4];
extern ModelPart D_80155EC0[4];
extern ModelPart D_80157E10;
extern ModelPart D_80157F28;
extern ModelPart D_80158D30[4];

/* Overlay 4's pairs of a picture and a palette (port.h's SpritePair), which func_800DDB10 loads and func_800DE6EC
 * frees, the buffers of five pictures (resource 0x395; the N64 code names the last one D_801578C0), which are no model
 * parts although 20 of those have the same size on the N64, and the two frame records. */
extern SpritePair D_80153730[11];
extern SpritePair D_801549D8[4];
extern SpritePair D_801549F8[2];
extern SpritePair D_80154A08[20];
extern SpritePair D_80154EF0;
extern SpritePair D_80154EF8;
extern SpritePair D_80154F00;
extern SpritePair D_80155178[4];
extern SpritePair D_80155B30[4];
extern SpritePair D_80157CD0[12];
extern u8 D_80156880[5][0x410];
extern FrameRecord D_80158EB0[2];

/* The display lists that func_80010314 allocates and returns in several arrays, s32 in the game
 * files. Each belongs to an array of model parts. */
extern Gfx *D_8007A044;
extern Gfx *D_8007A07C;
extern Gfx *D_8007A220;
extern Gfx *D_8007A36C;
extern Gfx *D_8007AC04;
extern Gfx *D_8007B898;
extern Gfx *D_8007BBAC;
extern Gfx *D_8007BCB4;
extern Gfx *D_8007BFC4;
extern Gfx *D_8007C098[2];
extern Gfx *D_8007C1D8[2];
extern Gfx *D_8007C588[2];
extern Gfx *D_8007CE80[2];
extern Gfx *D_8007D88C;
extern Gfx *D_8007E944;
extern Gfx *D_800837B8[17];
extern Gfx *D_80083C58[16];
extern Gfx *D_80084DF0[34]; /* the N64 code also names its entries as symbols of their own, up to D_80084E64 */
extern Gfx *D_8008902C;

/* A display list of three commands in the main program's data, 8 bytes each on the N64, whose first one func_8001ED20
 * rewrites. The N64 code also names its second word, D_8005087C. */
extern Gfx D_80050878[3];

/* Three display lists and four state bytes, 0x608 bytes on the N64, where the lists' commands have 8 bytes. The N64
 * code also names the four state bytes of the first record, D_80085D20 to D_80085D23. */
typedef struct EffectLists {
    Gfx dl[3][0x40];
    u8 frame; /* N64 +0x600 */
    u8 type;
    u8 idx;
    s8 timer;
    u8 pad604[4];
} EffectLists;
extern EffectLists D_80085720[7];

/* main (src/main): the game's functions. */
void func_80000590(void *client, void *mq);                          /* PC definition */
void func_800005E0(void *task);                                      /* PC definition */
s32 *func_80000620(void);
s32 *func_80000F8C(void);
void func_80001580(void *frame, void *proj, void *view);             /* PC definition */
void func_800015A4(void *frame, s16 arg1);                           /* PC definition */
void *func_800016E4(void *arg0);
void func_800018E0(u8 *arg0, u8 *arg1, s32 arg2);
void func_80001918(u8 a, u8 b, u8 *c);
void func_80001A78(s32 slot, u8 *rgba);                              /* PC definition */
void func_80001E08(void *a, void *b, void *out);                     /* PC definition */
void func_80002DE4(void *frame, Gfx *end, s16 last, s16 useF3dlx);   /* PC definition */
s16 func_80002FA4(void *frame, s16 field, s16 first);                /* PC definition */
void func_80003050(void *frame);                                     /* PC definition */
s32 func_80003754(void *song);                                       /* PC definition */
f32 func_800055D8(f32 x, f32 y);
void func_800063BC(void *cfg, u8 *packed);                           /* PC definition */
u8 *func_80007F94(u8 *arg0, u8 *arg1);
u8 *func_800084E0(u8 *a, s32 f);
s32 func_80008630(s32 c);
s32 func_80008720(u8 *s);
s32 func_80008824(u8 *p);
s32 func_800088D4(u8 *code, s32 flags);                              /* PC definition */
s32 func_80008968(u8 *code, u8 *dst, s32 x, s32 y, s32 pitch, s32 flags); /* PC definition */
s32 func_80008AEC(u8 *chr, u8 *dst, s32 x, s32 y, s32 pitch, s32 flags); /* PC definition */
s32 func_80008D6C(s32 arg0, u8 *dst, s32 x0, s32 y0, s32 stride, s32 flags);
s32 *func_80009594(s32 arg0);
s32 func_80009654(s32 a0, s32 a1);
void func_80009DD0(void *slot, void *buffer, s32 mode);              /* PC definition */
TextSlot *func_80009F6C(uptr text, u16 flags);                       /* PC definition */
void func_8000A1BC(void *slot);                                      /* PC definition */
u8 *func_8000A830(s32 a, s32 b);                                     /* PC definition */
u8 *func_8000A888(s32 a, s32 b);                                     /* PC definition */
u8 *func_8000A900(s32 a, s32 b);                                     /* PC definition */
s32 func_8000A958(s32 a, s32 b);                                     /* PC definition */
s32 func_8000AA24(s32 a, s32 b);                                     /* PC definition */
s32 func_8000AE38(u32 a);
void func_8000AFD4(void *dst, s32 i);                                /* PC definition */
void func_8000B60C(void *record, u8 *a);                             /* PC definition */
void func_8000B780(void *record, s32 a1);                            /* PC definition */
void func_8000B834(int arg0, int arg1, char *arg2);
void func_8000B914(s32 a0, void *record);                            /* PC definition */
void func_8000BDF0(void *data);
void func_8000C4FC(void *part);                                      /* PC definition */
void func_8000CA58(void *part, s32 texture, s32 palette);            /* PC definition */
void func_8000CAA8(void *part);                                      /* PC definition */
void func_8000D24C(void *block, void *vertices, s16 count, s16 first); /* PC definition */
void func_8000D3F0(void *node, void *list);                          /* PC definition */
void func_8000D3F8(void *node, void *part);                          /* PC definition */
void func_8000E098(void *frame, f32 arg1, f32 arg2, f32 arg3, f32 arg4, f32 arg5, f32 arg6); /* PC definition */
void func_8000E1D8(void *gfx, f32 pitch, f32 eyeX, f32 eyeY, f32 eyeZ, f32 atX, f32 atY, f32 atZ, u16 flag);
void func_8000F3B0(Gfx **dl, const void *img, char fmt, u32 siz, u32 width, s32 height, u32 stepx, u32 stepy, s32 x0,
                   s32 y0, s32 x1, s32 y1, f32 sx, f32 sy);          /* PC definition */
void func_80010FD4(void *arg0, f32 arg1);
f32 func_80011324(f32 arg0, f32 arg1);                               /* PC definition */
s16 func_8001195C(s16 a);
s16 func_80011A54(s32 arg0);
u32 func_80011AC0(s32 arg0);
u8 func_80011AE8(s16 a);
u8 *func_80011D30(s16 i);                                            /* PC definition */
void func_80012A8C(s32 a, s32 b);
void func_80012F48(s16 id, s16 speed, u16 flags);
void func_80013860(s16 arg0, s32 arg1);
void func_80013F48(s16 a, s32 b);
u8 func_80013FA4(s16 a);
void func_80013FD4(void *part, s16 b, s16 c);                        /* PC definition */
void func_80014494(s16 arg0, f32 arg1, f32 arg2);
void func_800154E0(void *nodes, void *parts);                        /* PC definition */
s32 func_800173C0(s32 a);
void func_80017780(s16 arg0, s16 arg1);
s32 func_80018510(u32 arg0, u16 arg1);
void func_80019550(s16 arg0, void *arg1, s16 arg2, s32 arg3);        /* PC definition */
u8 func_800196F0(u16 *arg0, s32 arg1, u16 *arg2, u16 *arg3);
void func_8001AC44(u8 *packed, void *looks);                         /* PC definition */
void func_8001B220(s32 arg0);
void func_800225BC(short arg0, s16 arg1, f32 arg2);
void func_80022B98(int arg0);
void func_8002312C(s32 enable);
void func_80024F84(s16 arg0, s16 arg1, s32 arg2, struct V *arg3);
void func_800266D0(void *cursor, u8 *buf, u8 size);                  /* PC definition */
s32 func_800266E4(void *cursor, u32 val, s32 n);                     /* PC definition */
void func_80035040(f32 mf[4][4], f32 xEye, f32 yEye, f32 zEye, f32 xAt, f32 yAt, f32 zAt, f32 xUp, f32 yUp, f32 zUp);
void func_80038AC0(void *mtx, f32 x, f32 y, f32 z);                  /* PC definition */
void func_80038B20(void *arg0, f32 arg1, f32 arg2, f32 arg3, f32 *arg4, f32 *arg5, f32 *arg6);

/* main (src/main): Nintendo SDK functions that the port replaces with its own versions
 * (docs/sdk_functions.md). The types of the decompilation's definitions, which the PC does not
 * compile; a record that the definition's file declares without a tag is void * here. */
void func_80000D38(void *sc, void *client, void *mq);                /* the N64 definition takes mq as an s32 */
s32 func_8002782C(s32 arg0);
void func_80027CA0(void *fxBank);
void func_80027D50(void *fxBank, void *ptrBank);                     /* the N64 definition takes ptrBank as an s32 */
void func_800343C0(void *addr, s32 len);
s32 func_80036E00(void *q, s32 msg, s32 wait);
void osInvalDCache(void *addr, s32 len);

/* overlay 4 (src/ovl4): the game's functions. */
void func_800DA630(Gfx **arg0, s16 arg1, s16 arg2);                  /* PC definition */
void func_800DA6B4(Gfx **arg0, s16 arg1);                            /* PC definition */
u8 func_800DC52C(void *arg0);
void func_800DCC74(void *arg0);                                      /* keeps the address; PC definition */
void func_800E1540(u8 *arg0, s32 arg1, s32 arg2, s32 arg3);
s32 func_800E22D8(s16 arg0, s32 arg1);
void func_800EB6D4(void *arg0, s32 arg1);                            /* passes arg1 on (a1); PC definition */
void func_800EB704(void *arg0, s32 arg1);                            /* passes arg1 on (a1); PC definition */
void func_800EB760(void *man);                                       /* PC definition */
void func_800EB7DC(void *arg0, s32 arg1, void *arg2, s32 arg3);      /* passes arg3 on (a3); PC definition */
void func_800EB824(u8 *arg0, s32 arg1, u8 *arg2, s32 arg3);
s32 func_800EBA84(void *arg0, s32 arg1, s32 arg2, s32 arg3);         /* PC definition */
void func_800EC698(void *w, s32 a, s32 b);                           /* PC definition */
s32 func_800ED5AC(struct C *arg0);
s32 func_800ED844(s32 a);
s32 func_800ED8F8(s32 a);
void func_800EE1E4(u8 *arg0);
u16 func_800EE768(struct Task *arg0, s32 input);
void func_800F0D04(s32 arg0);
void func_800F0DA4(s32 arg0);
u32 func_800F0E78(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
s32 func_800FA920(s32 arg0);
void func_800FCEB4(s32 arg0);
f32 func_800FD5FC(s32 arg0, f32 *arg1);
int func_80110880(void *a, void *b, int c);                          /* PC definition */
s32 func_80110A90(void *arg0, s32 arg1);                             /* PC definition */
s32 func_801117E4(void *man, void *other, s32 flags);                /* PC definition */
s32 func_80112074(void *o, void *e);                                 /* PC definition */
s32 func_801128C8(struct Man *arg0, struct Man *arg1, int kind);
s32 func_801161E8(s32 arg0);
u16 func_8011C1C8(struct Man *arg0, struct Man *arg1);
s32 func_8011D100(void *e, u32 mode);                                /* PC definition */
u16 func_8011FD20(void *arg0, s32 arg1);                             /* PC definition */
void func_80120D98(struct Man *man, s32 item, s32 kind, s32 *list);
s32 func_801227A4(void *arg0, void *arg1, void *arg2, s32 mode);     /* PC definition */
s32 func_801250C4(struct Man *man, s32 anim);
s32 func_80128F5C(void *a0, void *a1);                               /* no a2; PC definition */
void func_8012906C(u8 *a, u8 *b, s32 c);
s32 func_8012BE50(void *pos, s32 arg1);                              /* PC definition */
s32 func_8012C00C(void *a0, f32 a1);                                 /* PC definition */
void func_8012C0A0(void *a0, f32 a1);
s32 func_8012C474(void *man, void *partner, f32 scale, u16 dirs, s32 skip, s32 mode); /* PC definition */
u16 func_8012C928(void *man, f32 scale, u16 dirs, s32 parts);        /* PC definition */
u16 func_8012C9B0(struct Man *man, struct Man *partner, struct Man *third, f32 scale, u16 dirs, s32 parts);
u16 func_8012CA7C(void *a0, void *a1, void *a2, u16 a3);             /* PC definition */
s32 func_8012E040(s32 a);
s32 func_8012E13C(s32 arg0, s32 arg1);                               /* PC definition */
s32 func_8012E198(s32 arg0);                                         /* PC definition */
s32 func_8012E1CC(s32 arg0);
s32 func_8012E1E4(void *a, void *b);                                 /* PC definition */
s32 func_8012E294(s32 a, s32 b);
u16 func_8012E2D8(void *a, void *b);                                 /* PC definition */
f32 func_8012EA74(void *a, void *b);                                 /* PC definition */
s32 func_8012EA9C(void *a, void *b);                                 /* PC definition */
void func_8012EAC4(s32 arg0, f32 arg1, f32 *arg2);
void func_8012ECA0(void *a, void *b, void *c);                       /* PC definition */
f32 func_8012ECD4(f32 *v);                                           /* PC definition */
f32 func_8012ED0C(f32 x, f32 y);                                     /* PC definition, in func_8012ECD4.c */
s32 func_8012ED34(f32 x, f32 y);                                     /* PC definition */
s32 func_8012ED58(void *a);                                          /* PC definition */
void func_8012EF94(void *a0, void *a1, void *a2, void *a3);
f32 func_8012F000(void *a, void *b, void *c);                        /* PC definition */
void func_8012F83C(struct Obj *obj);
void func_8012F848(void *man, s32 anim, s32 blend);                  /* PC definition */
void func_8012F980(void *man, s32 anim, s32 blend);                  /* PC definition */
void func_8012F9CC(void *man, void *arg1, s32 arg2);                 /* PC definition */
void func_8012FFF0(void *man);                                       /* PC definition */
s32 func_8013061C(u8 *arg0, s32 arg1);
s32 func_80130878(struct Man *man, s32 n);
u8 func_80130898(s16 arg0, s32 arg1);
void func_80131BD0(void *arg0, void *arg1);                          /* moves arg0's vectors; PC definition */
s32 func_80131DC8(s32 *arg0, s32 arg1);
s16 func_80132374(void *task, void *target, s32 step);               /* PC definition */
s32 func_80132700(void *pos, s32 angle, void *out);                  /* PC definition */
s32 func_80132EEC(s32 arg0);
s32 func_80132F28(s32 arg0);
s32 func_80132F90(s32 arg0);
s32 func_80132FCC(s32 arg0);
s32 func_80132FFC(void *man, s32 buttons, s32 attack, s32 mode);     /* PC definition */
void func_80134420(void *man, void *other, s32 dirs);                /* PC definition */
s32 func_801382BC(struct Task *arg0);
s32 func_80138BE0(u8 *arg0);
void func_801399B0(void *man, void *other, s32 start);               /* PC definition */
void func_80139E74(u8 *arg0);
s32 func_80139F10(void *man, void *opp);                             /* PC definition */
void func_8013CBAC(s32 n, u8 *stream, struct Looks *looks);
s32 func_8013E870(void *arg0, void *arg1, u16 buttons);              /* PC definition */
void func_801426CC(struct Man *arg0, struct Man *arg1);
s32 func_80142E24(void *a);                                          /* PC definition */
u8 func_801445F8(u32 a, s32 b, s32 c);

/* Variables that game files declare both as a pointer and as an integer (tools/port_calls.py
 * --externs, "pointer and integer views"). On the PC each is declared once, with the pointer
 * view; where the files have several, with one that keeps every file's arithmetic on it as it was
 * (a byte pointer where a file adds byte offsets to it). D_8014D1D8 alone has its integer view (see
 * its comment). The comment names the files' N64 views. */
extern u8 *D_80047E94;                                               /* views s32 (5), s32 * and u8 *; as D_80047E90 */
extern u8 *D_80047E98;                                               /* view s32; as D_80047E90 */
extern u8 *D_80047E9C;                                               /* view s32; as D_80047E90 */
extern char *D_80047EA0; /* views s32 (5) and char *, which adds byte offsets to it */
extern u8 *D_80047EA4; /* views s32 (5), u16 * (4) and u8 *, which adds byte offsets */
extern void *D_80052354[]; /* views s32[] (3), which compare entries with 0, and void *[] */
extern void **D_80060B3C;                                            /* views s32 (4) and void ** */
extern void *D_80062BF0;                                             /* views int; the five are heap blocks */
extern void *D_80062BF4;
extern void *D_80062BF8;
extern void *D_80062BFC;                                             /* views int and s32 */
extern void *D_80062C00;
extern WorkBlock *D_80060BA0[900];                                   /* as many as work blocks, as on the N64 */
extern WorkBlock *D_80061D40[900];
extern GfxBuffer *D_8005D8E0[2];
extern TextSlot *D_80091C84;                                         /* views s32 and pointers to five record types */
extern void *D_80069EF0[4];                                          /* views s32[2][4] (2), void *[4] and s16 *[4] */
extern char *D_800BD94C;                                             /* views char * and s32 */
extern s32 D_8014D1D8[]; /* views s32[] (16) and void *[]; every file passes an entry to an s32 parameter */
extern struct G *D_80151FDC[3];                                      /* views struct G *[3] (2) and s32[] */
extern void *D_80152000[0x29];                                       /* views void *[0x29], s32[] and s32 */
extern u32 *D_80158E90;                                              /* views s32 (3) and u32 *, which steps it */
extern struct Move *D_8016B344;                                      /* views struct Move * (2) and s32 */
extern void *D_8016B57C; /* views s32 (2) and void *; one file adds a byte offset to it */

/* ---- More functions that game files declare with other types (src/main, src/ovl4) ---- */
/* As above, each with the types of its definition as the PC compiles it. A record type that only the definition's
 * file has is named there with the function's address, so no caller's own type passes for it by having the same name.
 * func_800015B4, func_8000C548, func_8000E4BC, func_8000E6C0, func_80010FC4 and func_800DB420 have PC definitions that
 * take floats, where the N64's take the floats' bits in s32 parameters. */
struct A_8013A738;
struct Ent2_8011CF9C;
struct F_80138994;
struct Img;
struct ObjE_800FBE54;
struct Obj_80102120;
struct Obj_80131C40;
struct Place_80012130;
void func_800015B4(void *node, s8 arg1, f32 arg2, f32 arg3, f32 arg4); /* PC definition */
Gfx *func_80002BB4(void *frame, s16 arg1);                           /* PC definition */
void func_80009C94(void *slot, u8 *dst, s32 arg2);                   /* PC definition */
void func_8000C548(void *a0, void *a1, s8 a2, f32 a3, f32 a4, f32 a5);
void func_8000C58C(void *node, void *part, void *pool, s16 mesh, void *arg4, void *arg5,
                   void *arg6);                                      /* PC definition */
void func_8000D284(void *node, void *part, void *a2, void *a3);      /* PC definition */
void func_8000D514(void *part, void *pool, int mesh);                /* PC definition */
void func_8000E4BC(void *a, f32 b, f32 c, f32 d, f32 w, f32 x, f32 y, f32 z);
void func_8000E6C0(void *obj, f32 arg1, f32 arg2, f32 arg3);
Gfx *func_80010314(void *parts, void *meshes, void *textures, s16 count); /* PC definition */
void func_800105B4(void *parts, void *a1, s16 n);                    /* PC definition */
void func_8001062C(void *node, void *parts, void *list, s16 i);      /* PC definition */
void func_80010688(void *node, void *parts, void *list, s16 i);      /* PC definition */
void func_80010C84(s16 arg0, void *part, f32 arg2);                  /* PC definition */
void func_80010FC4(void *obj, f32 arg1, f32 arg2, f32 arg3);
void func_80012130(s16 man, s16 anim, s16 frame, struct Place_80012130 *pos, f32 *look, u8 flags, s32 rx, s32 rz);
u8 *func_800135D0(u8 *p, f32 *out, void *vec);                       /* PC definition */
void func_80018808(void *arg0, void *arg1, void *arg2, void *arg3);  /* PC definition */
void func_8001AEE0(Gfx *g);                                          /* PC definition */
void func_80021B10(void *vertices, s32 a);                           /* PC definition */
void func_800220D0(void *spring, s16 a, s16 b, f32 c, f32 x, f32 y); /* PC definition */
void func_80023598(void *node, void *vertices, void *list, s16 c);   /* PC definition */
void func_800DB420(Gfx **arg0, struct Img *img, void *palette, f32 arg3, f32 arg4);
void func_800DB560(Gfx **p, s32 a1, s32 a2, s32 a3, s32 a4);
void func_800EB5E0(void *a, s32 b);                                  /* PC definition */
s32 func_800EC484(void *w, s32 flag);                                /* PC definition */
void func_800EC990(void *arg0, void *arg1, s32 kind);                /* PC definition */
s32 func_800FBE54(struct ObjE_800FBE54 *o);
s32 func_80102120(struct Obj_80102120 *p, s32 arg1, struct Obj_80102120 *a2, s32 a3);
s32 func_8010EEE8(void *arg0, s32 arg1, s32 arg2);                   /* PC definition */
int func_8011B168(void *t);                                          /* PC definition */
void func_8011CF9C(struct Ent2_8011CF9C *a, struct Ent2_8011CF9C *b, struct Ent2_8011CF9C *c);
void func_8011D05C(void *e, int d);                                  /* PC definition */
void *func_8012EC5C(void *in, void *out);                            /* returns out; PC definition */
void *func_8012EE14(void *a, void *b, void *out);                    /* returns out; PC definition */
f32 func_8012EF14(void *a, void *b);                                 /* PC definition */
s32 func_8012F050(void *a, void *b, void *src, void *outN, f32 *outD, s32 mode); /* PC definition */
f32 func_80131C40(struct Obj_80131C40 *arg0, s32 arg1);
void func_80138994(struct F_80138994 *a);
s32 func_8013A738(struct A_8013A738 *a, struct E *p);
void func_80142CB4(void *arg0, void *arg1);                          /* PC definition */
s32 func_80144098(void *arg0, f32 arg1);                             /* PC definition */

/* ---- Functions with PC definitions that take the registers their N64 versions pass on, and the functions they
 * call (src/main) ---- */
/* On the N64, func_8000B530 and func_8000B5E8 are defined to return nothing, and func_8000B5E8, func_8000AAF4,
 * func_8000AA80 and func_8000AB64 to take no parameters: the callers read the address that the last call left in
 * v0, and a function without parameters passes its caller's a0 and a1 on to the next call unchanged. On the PC
 * func_8000B530, func_8000B5E8, func_8000AAF4, func_8000AA80 and func_8000AB64 have PC
 * definitions ("PC definition") that take the parameters and return what the N64 leaves in v0. Every other file that
 * declares them with the N64 types keeps that declaration for the N64 only. */
s32 func_8000AE78(s32 a);
char *func_8000B4B8(s32 a, s32 b);
char *func_8000B560(s32 a);
u8 *func_8000B530(s32 a, s32 b);              /* returns func_8000B4B8's result; PC definition */
u8 *func_8000B5E8(s32 a);                     /* returns func_8000B560's result; PC definition */
s32 func_8000A690(s32 a, s32 b);
s32 func_8000AA80(s32 a, s32 b);              /* PC definition */
s32 func_8000AAF4(s32 a, s32 b);              /* PC definition: computes overlay 1's table, see its file */
s32 func_8000AB64(s32 a, s32 b);              /* PC definition: reads overlay 1's table from the ROM, see its file */
void func_8000BAD8(s32 arg0, s32 arg1, u8 *arg2);
/* func_8000B280 stores the address of a heap block (func_800007D4's result) in D_80047E90, and func_8000B314 frees
 * the block and sets D_80047E90 to NULL. Many files declare it as an s32; on the PC it holds a 64-bit address. */
extern u8 *D_80047E90;

/* ---- Overlay 1, the front end: its keys, its cache, and its pictures (src/ovl1) ----
 * Overlay 1 is the code that the opening (overlay 2), the menus (overlay 3) and create-a-wrestler (overlay 5) share: it
 * draws texts and pictures, and keeps the resources and drawn texts it has loaded in a cache. Files of all four call
 * the functions below, so their PC types are settled here once. Adapted from Turnbuckle Dive's menu keys (the Revenge
 * decompilation's port.h, "the menus' picture keys").
 *
 * MenuKey: what overlay 1 is asked to draw, in one 32-bit word on the N64:
 *   1 to RES_COUNT   a resource id (a picture);
 *   -1               nothing;
 *   negative         a text: the address of its characters (0x80xxxxxx), or a number tagged 0xC0000000, which the
 *                    text code draws as digits (func_80009F6C, func_800096D0).
 * Other numbers are codes of overlay 1's own (func_800DD5A4_ovl1 tags a number whose top four bits are 0 with
 * 0x10000000). The N64 code tells a text from a number by the sign. On the PC a text's address takes 8 bytes and is
 * never negative, so a MenuKey is as wide as a pointer and the code asks menu_key_is_text instead:
 * - A number stays below 0x100000000, as on the N64 (a tagged number too: menu_key_number builds it).
 * - A text's address is 0x100000000 or more: a 64-bit program's data lies above 4 GiB on the systems the port runs
 *   on (position-independent programs on Linux, the default image base and heap of 64-bit Windows programs), and
 *   menu_key_text stops the program on an address below that rather than take it for a number.
 * - menu_key_is_text holds for what is negative on the N64: a text's address, a number tagged 0xC0000000 (both
 *   0x80000000 or more), and MENU_KEY_NONE, as (s32)-1 < 0. Code that tests for MENU_KEY_NONE does it first, as the
 *   N64 code does. */
typedef uptr MenuKey;
#define MENU_KEY_NONE ((MenuKey)-1)          /* N64: -1 */
#define MENU_KEY_NUMBER_TAG 0xC0000000u      /* N64: n | 0xC0000000, a number drawn as digits */
#define MENU_KEY_NUMBER_MASK 0x003FFFFFu     /* the number's bits under the tag (func_800E0E04_ovl1) */

/* menu_key_is_text: whether key names a text, a tagged number or nothing (N64: (s32)key < 0). */
static inline int menu_key_is_text(MenuKey key) {
    return key >= 0x80000000u;
}

/* menu_key_number: the key of the number n drawn as digits (N64: n | 0xC0000000). */
static inline MenuKey menu_key_number(u32 n) {
    u32 tagged = MENU_KEY_NUMBER_TAG | (n & MENU_KEY_NUMBER_MASK);
    return (MenuKey)tagged;
}

/* menu_key_text: the key of the text at chars (N64: (s32)chars). */
static inline MenuKey menu_key_text(const void *chars) {
    MenuKey key = (MenuKey)chars;
    if (key < 0x100000000u) {
        port_fatal("menu_key_text: the text at %p could be taken for a number (port_decls.h, MenuKey)", chars);
    }
    return key;
}

/* One entry of overlay 1's cache D_80104D30 (0x80 entries), 0x10 bytes on the N64 and 0x18 on the PC, where its key
 * and its data's address take 8 bytes each. func_800DF1F0_ovl1 empties the cache, func_800DF2C8_ovl1 and
 * func_800DF344_ovl1 find or claim an entry, func_800DF3BC_ovl1 hands out its data, func_800DF570_ovl1 releases it. */
typedef struct MenuCacheEntry {
    MenuKey key; /* N64 +0x00: what it holds; MENU_KEY_NONE: a free entry */
    void *data;  /* +0x04: a text's TextSlot, or the resource's bytes once loaded */
    s32 uses;    /* +0x08: how many users hold it */
    s32 flags;   /* +0x0C: bit 0 a resource not loaded yet (inferred), bit 1 a text */
} MenuCacheEntry;
_Static_assert(sizeof(MenuCacheEntry) == 0x18, "MenuCacheEntry's PC layout");
extern MenuCacheEntry D_80104D30[0x80];

/* The 16-byte header of a "TEX" picture, the resources that overlay 1 draws. The palette follows it (paletteCount
 * entries of 16 bits, in the N64's byte order, as LibUltraShip reads palettes), then the texels row by row. The port
 * turns the header's 16-bit numbers into the PC's byte order when the resource is loaded (step 16's decision: the
 * menus' resources are turned at load, as in Turnbuckle Dive), so the code reads them as plain numbers. */
typedef struct MenuPicture {
    char magic[4];   /* +0x00: "TEX" and a zero byte */
    u16 width;       /* +0x04 */
    u16 height;      /* +0x06 */
    u8 bitsPerTexel; /* +0x08: 4 or 8 */
    u8 unk9;         /* +0x09 */
    u16 paletteCount; /* +0x0A: entries in the palette */
    u8 unkC[4];      /* +0x0C */
} MenuPicture;
_Static_assert(sizeof(MenuPicture) == 0x10, "MenuPicture keeps the N64's 16 bytes");

/* The functions that files of several groups call (PC definitions in their files; until a file has its PC
 * definition, it does not compile for the PC against these). */
void *func_800DF3BC_ovl1(MenuKey key, s32 flags);         /* a text's TextSlot or a resource's bytes, or NULL */
MenuPicture *func_800E0660_ovl1(MenuPicture *picture, u8 **texels, u16 **palette); /* finds its palette, texels */
MenuPicture *func_800E0680_ovl1(MenuKey key, u8 **texels, u16 **palette);           /* the same, by key; or NULL */
MenuPicture *func_800E06D8_ovl1(Gfx **gfx, MenuKey key);  /* loads a picture's texture; NULL when it is missing */
MenuPicture *func_800E0890_ovl1(Gfx **gfx, MenuKey key, s32 arg2, s32 arg3, s32 arg4, s32 arg5);
TextSlot *func_800E0E04_ovl1(Gfx **gfx, MenuKey text, s32 flags);
void func_800DC6F0_ovl1(Gfx **gfx, MenuKey text, s16 x, s16 y, s32 arg4, s32 arg5, u16 flags);
s32 func_800DD5A4_ovl1(MenuKey key, s32 arg1, s32 arg2, s32 arg3, s32 flags);
void *func_800DD740_ovl1(s32 code);                       /* a character's picture */

/* ---- The main program's files that only the natural boot reaches: text, printf, scenes (src/main) ----
 * Declarations for the boot's main-program files beyond the developer match, other than the save data below. */

/* ---- The save data: flash, its bit packers, and overlay 1's save code (src/main, src/ovl1) ----
 * The flash wrappers (func_80003EB0 to func_80005390), the bit readers and writers (func_80008350, func_800082A8,
 * func_80008468, func_800083BC) and overlay 1's functions that pack and unpack the save (0x800E2700 to 0x800E5A00,
 * 0x800E7400 to 0x800E7C00). */

/* ---- Overlay 1: drawing, from its start to 0x800E2700 (src/ovl1) ----
 * Beyond the shared declarations above: overlay 1's loop and scenes, texts and pictures. */

/* ---- Overlay 1: the rest, 0x800E5A00 to 0x800E7400 and 0x800E7C00 to its end (src/ovl1) ---- */

/* ---- Overlay 2, up to 0x80110398: its entries and scene screens (src/ovl2) ---- */

/* ---- Overlay 2, from 0x80110398 to its end (src/ovl2) ---- */

#endif /* PORT_DECLS_H */
