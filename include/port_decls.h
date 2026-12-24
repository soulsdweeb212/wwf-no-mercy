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
#define MENU_KEY_NUMBER_MASK 0x003FFFFFu     /* the 22 bits of a number that func_800E0E04_ovl1 keeps before the tag */

/* menu_key_is_text: whether key names a text, a tagged number or nothing (N64: (s32)key < 0). */
static inline int menu_key_is_text(MenuKey key) {
    return key >= 0x80000000u;
}

/* menu_key_number: the key of the number n drawn as digits (N64: n | 0xC0000000, every bit of n kept). For n = -1 the
 * N64's key is -1 too, the key of nothing, so the PC gives MENU_KEY_NONE. A caller whose N64 code keeps fewer bits
 * masks n first, as that code does (func_800E0E04_ovl1: n & MENU_KEY_NUMBER_MASK; func_800DD634_ovl1: 28 bits). */
static inline MenuKey menu_key_number(u32 n) {
    u32 tagged = MENU_KEY_NUMBER_TAG | n;
    if (tagged == 0xFFFFFFFFu) {
        return MENU_KEY_NONE;
    }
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

/* The camera's set-up for a frame record: perspective (fovy, aspect, near, far, scale) and look-at (eye, at). The N64
 * C declares near an int, which holds the float's bits; overlays 1 and 5 call it. */
void func_8000E538(void *frame, f32 fovy, f32 aspect, f32 near, f32 far, f32 scale, f32 eyeX, f32 eyeY, f32 eyeZ,
                   f32 atX, f32 atY, f32 atZ);
/* A display list of six commands and the palette of 16 colours (RGBA16, in the N64's byte order, as LibUltraShip reads
 * palettes) in the main program's data, which func_8000A3B8 calls and loads (for the texts its callers draw next,
 * inferred). The N64 code writes their physical addresses and so names them D_45830 and D_45860; on the PC they are named by their
 * addresses in memory, and the port provides them (the list with port.h's 16-byte Gfx). The palette is declared as its
 * 0x20 bytes: tools/port_data.py gives a u16 array a layout that turns each colour into the PC's byte order, and the
 * texts then came out in the wrong colours or not at all (step 16 phase C, cport/reports/tex.md). */
extern Gfx D_80045830[6];
extern u8 D_80045860[0x20];
/* Three rows of model parts (port.h's ModelPart) that func_8001D4D4 and func_8001CD34 set up; func_8001CD34, a file of
 * the developer match, declares them the same way in a PC block of its own. */
extern ModelPart D_8007BBB0[5];
extern ModelPart D_8007BCB8[15];
extern ModelPart D_8007BFC8[4];
/* Two readers of a wrestler's record (func_8000B530 of an id and a costume), which overlay 2 calls: the address
 * 0x20 bytes into it, and its byte at +0x4C. On the N64 both take no parameters and pass their caller's a0 and a1 on. */
u8 *func_8000A8E0(s32 a, s32 b);
u8 func_8000BBD0(s32 a, s32 b);
/* The unpacker of create-a-wrestler's moves and settings (inferred), which overlays 1 and 5 call (func_800078B8 and
 * func_800075DC). Its twin func_80005EC0, the packer, and func_80009934, the text code's measure of a text, are not
 * declared here: files of the developer match declare them with the N64's types. */
void func_80005EFC(void *arg0, void *arg1, u8 *arg2, s16 *arg3);
/* Readers that pass their caller's registers on (the N64 C gives them fewer parameters than the function they call
 * reads) and return what that function leaves in v0. */
s32 func_8000AD94(s32 a, s32 b);    /* func_8000ABC8(func_8000B5E8(a), 1, b) */
s32 func_8000ADC8(s32 a, s32 b);    /* func_8000ABC8(func_8000B5E8(a), 0, b) */
u16 func_8000AEC8(u32 a, s32 b);    /* the first u16 of func_8000A7D8's record */
u16 func_8000AEE8(u32 a, s32 b);    /* its second u16 */
s8 func_8000AB9C(s32 a, s32 b);     /* byte 0x3C of the looks that func_8001AC44 unpacks from func_8000B530's record */
/* Functions of the main program that the overlays call, with the types of their definitions (addresses where the
 * callers' own declarations have s32). */
s32 *func_80005BE4(void);                   /* waits on the queue D_80063368 and returns its address */
u8 *func_80007FF8(u8 *p);
s32 func_8000805C(u8 *p);
u8 *func_80008184(s32 a, s32 b);
s32 func_80039010(u8 *pfs, u16 flag, u16 address, u8 *buffer, u16 size);
/* Three more that overlays 2 and 3 call (wave C1), with the types of their definitions: func_8000BBF0, the text of
 * name i (its definition takes an int, of which the N64 callers pass the whole register); func_8000A3B8, which calls
 * the list D_80045830 and loads the palette D_80045860 above (it takes the display list's cursor by its address); and
 * func_8000A388, which takes a text as a uptr (an address or a number). */
u8 *func_8000BBF0(s32 i);
void func_8000A3B8(Gfx **gfx);
s32 func_8000A388(uptr text, u16 flags);
/* The twelve 0x38-byte rows of D_800A9990 (the main program's zeroed memory), which func_8000B004 fills from
 * D_80047784: up to nine pairs of 16-bit numbers (a wrestler's id and, inferred, his costume), how many there are, and
 * a name (func_8000AFD4). Overlay 3 calls a row a stable (inferred). The N64 C names the count of row 0 D_800A99B4
 * and steps through it by rows; on the PC that is `D_800A9990[i].count`. Files declare D_800A9990 with views of their
 * own, so it is not declared here: a file that reaches it through this type declares `extern Stable D_800A9990[12];`
 * in a PC block. */
typedef struct StableMember {
    u16 id;     /* N64 +0x0 */
    u16 unk2;   /* +0x2 */
} StableMember;
typedef struct Stable {
    StableMember members[9]; /* N64 +0x00 */
    u16 count;               /* +0x24: D_800A99B4 for row 0 (every reader loads it with lhu) */
    char name[18];           /* +0x26 */
} Stable;
_Static_assert(sizeof(Stable) == 0x38, "Stable keeps the N64's 0x38 bytes");

/* ---- The save data: flash, its bit packers, and overlay 1's save code (src/main, src/ovl1) ----
 * The flash wrappers (func_80003EB0 to func_80005390), the bit readers and writers (func_80008350, func_800082A8,
 * func_80008468, func_800083BC) and overlay 1's functions that pack and unpack the save (0x800E2700 to 0x800E5A00,
 * 0x800E7400 to 0x800E7C00).
 *
 * The save is a stream of bits: a field of n bits starts where the last one ended, and the bits fill each byte from
 * its lowest bit up. So the stream has no byte order of its own; the records that are packed into it and unpacked
 * from it are read and written at their own widths. A bit position counts bits from the start of the buffer. */

/* BitCursor: the bit cursor that func_800266D0 starts, func_800266E4 writes through and func_80026798 reads through;
 * func_800083BC and func_80008468 keep one on their stack. 8 bytes on the N64, 16 on the PC, where the buffer's
 * address takes 8. (Those three files read it through views of their own with the same fields.) */
typedef struct BitCursor {
    u8 *buf; /* N64 +0x00: the packed bytes */
    u8 size; /* +0x04: how many bytes buf holds */
    u8 bit;  /* +0x05: the next bit in the byte at pos, 0 to 7 */
    u16 pos; /* +0x06: the byte that holds the next bit */
} BitCursor;
_Static_assert(sizeof(BitCursor) == 0x10, "BitCursor's PC layout");

/* The bit packers (src/main). func_80008350 reads bitCount bits at *bitPos and func_800082A8 ORs value's low bitCount
 * bits in there; both move *bitPos on. func_800083BC packs count 7-bit characters (one byte each) into packed,
 * func_80008468 unpacks them. The buffers are void *, because each caller passes a record or text of its own; on the
 * N64 the packed buffer of the last two is an address in an s32. */
s32 func_80008350(s32 bitCount, void *buf, s32 *bitPos);              /* PC definition */
void func_800082A8(s32 value, s32 bitCount, void *buf, s32 *bitPos);  /* PC definition */
void func_800083BC(void *packed, void *chars, s32 count);             /* PC definition */
void func_80008468(void *chars, void *packed, s32 count);             /* PC definition */

/* The flash save (src/main). func_80004C28 opens it: it takes the image to save, the game's flash save image in RAM
 * (D_80062C20, an address in an s32 on the N64), and its size, and finds the newest copy on the flash. func_80003E90
 * gives the sector (0 to 7) of a flash page. */
u32 func_80003E90(s32 page);
s32 func_80004C28(u8 *image, s32 size);  /* PC definition */
/* D_80062C20 holds that image's address (func_80004C28 sets it; 0 until then), an s32 on the N64. func_80004148 reads
 * flash page arg0 into D_80062DA8 and checks it, up to eight times: 0 when it reads right, -1 if not. Its definition
 * takes an s32, where several files declare an s16. */
extern u8 *D_80062C20;
s32 func_80004148(s32 arg0);

/* The pages of the flash save. The flash holds 0x3FE pages of 0x80 bytes that the game uses (eight sectors of 0x80
 * pages; func_80003E90 gives a page's sector). The save image goes to the flash in chunks of 0x78 bytes, one in each
 * page, and a header page says where they are: it links to the page of the last chunk, each chunk's page to the page
 * of the chunk before, and func_8000423C follows the links back when it opens the save. The newest header on the
 * flash (the largest save counter, func_800043D0) holds the save.
 * The game builds and reads every page in one of three buffers of the main program's zeroed memory:
 *   D_80062CA8   the header of the save that is open;
 *   D_80062DA8   the page last read from the flash (func_80004148);
 *   D_80062EA8   the page to write next (func_80004054).
 * The N64 code names many fields of these three on their own (D_80062CAA is +0x02 of D_80062CA8, D_80062DB0 is +0x08
 * of D_80062DA8, ...); on the PC the code reaches them as fields of the buffers below.
 *
 * FlashSaveCounter: how many times the game has saved, a 64-bit number in the header (func_80004EE8 adds one before
 * each save; func_80004CE4 starts it at 1 on a new flash). The N64 code writes it as one u64 and reads it as two u32s,
 * the high half first (func_8000423C, func_800043D0, func_80004DD8): on the N64 a u64's high half lies first in
 * memory, on the PC its low half. So on the PC the counter is its two halves, read and written by name, in the N64's
 * order, and flash_save_counter_add_one counts it up as the u64 does. */
typedef struct FlashSaveCounter {
    u32 high; /* N64 +0x00: the high 32 bits */
    u32 low;  /* +0x04: the low 32 bits */
} FlashSaveCounter;

/* flash_save_counter_add_one: counter + 1 as a 64-bit number (N64: (*(u64 *)counter)++). */
static inline void flash_save_counter_add_one(FlashSaveCounter *counter) {
    counter->low += 1;
    if (counter->low == 0) {
        counter->high += 1;
    }
}

/* FlashHeader: the 0x78 bytes that a header page holds after its first 8. func_80004CE4 builds the first one on a new
 * flash; func_80004368 checks that a page read from the flash is a header of this game (its two marks). */
typedef struct FlashHeader {
    FlashSaveCounter saveCount; /* page +0x08: D_80062CB0 and D_80062CB4 in the open header */
    u8 mark1[8];                /* +0x10: the 8 bytes of D_80043630 (the game's mark, inferred) */
    s32 magic;                  /* +0x18: 0x80721 (D_80062CC0) */
    s16 firstPage;              /* +0x1C: the page of the first chunk (D_80062CC4; func_80004714) */
    s16 headerPage;             /* +0x1E: the page this header was written to (D_80062CC6; func_80004534) */
    u8 mark2[8];                /* +0x20: the 8 bytes of D_80043638 */
    s16 chunkCount;             /* +0x28: how many chunks the image has, 0 before the first save (D_80062CD0) */
    u8 unk2A[0x56];             /* +0x2A */
} FlashHeader;
_Static_assert(sizeof(FlashHeader) == 0x78, "FlashHeader keeps the N64's 0x78 bytes");

/* FlashPage: one page as the game writes it, 0x80 bytes on both machines. */
#define FLASH_PAGE_HEADER 0x4000 /* number of a header page */
typedef struct FlashPage {
    s16 link;     /* N64 +0x00: a chunk: the page of the chunk before (0x2000 for the first); a header: the page of the
                   * last chunk */
    s16 number;   /* +0x02: the chunk's number, or FLASH_PAGE_HEADER; a page with any of bits 12 to 15 set holds no
                   * chunk */
    s32 checksum; /* +0x04: func_8000401C of the page, worked out with this word as 0 */
    union {
        u8 bytes[0x78];     /* a chunk: 0x78 bytes of the save image */
        FlashHeader header; /* a header page */
    } data;       /* +0x08 */
} FlashPage;
_Static_assert(sizeof(FlashPage) == 0x80, "FlashPage keeps the N64's 0x80 bytes");
extern FlashPage D_80062CA8;
extern FlashPage D_80062DA8;
extern FlashPage D_80062EA8;

/* The flash chip holds the N64's bytes, so that a save file is the same on both machines (the port keeps the chip in a
 * file, as an emulator does). The game's code keeps the three page buffers above in the PC's order; a page's numbers
 * are turned on the way to the chip (func_80004054) and back (func_80004148). A chunk's 0x78 bytes are the save
 * image's, which is in the N64's order already (they are not turned); a header page's numbers are, when its number
 * says it is one. The checksum word is not turned: func_80004054 works it out over the N64's bytes, and the PC's
 * 32-bit XOR of those bytes, stored in the PC's order, is the N64's checksum stored in the N64's order. */
static inline void flash_page_to_n64(FlashPage *n64Page, const FlashPage *page) {
    *n64Page = *page;
    WRITE_BE16(&n64Page->link, page->link);
    WRITE_BE16(&n64Page->number, page->number);
    if (page->number == FLASH_PAGE_HEADER) {
        const FlashHeader *header = &page->data.header;
        FlashHeader *n64Header = &n64Page->data.header;

        WRITE_BE32(&n64Header->saveCount.high, header->saveCount.high);
        WRITE_BE32(&n64Header->saveCount.low, header->saveCount.low);
        WRITE_BE32(&n64Header->magic, header->magic);
        WRITE_BE16(&n64Header->firstPage, header->firstPage);
        WRITE_BE16(&n64Header->headerPage, header->headerPage);
        WRITE_BE16(&n64Header->chunkCount, header->chunkCount);
    }
}

/* flash_page_from_n64: the other way, in place: a page as the chip gave it becomes a page in the PC's order. */
static inline void flash_page_from_n64(FlashPage *page) {
    s16 number = (s16)READ_BE16(&page->number);

    page->link = (s16)READ_BE16(&page->link);
    page->number = number;
    if (number == FLASH_PAGE_HEADER) {
        FlashHeader *header = &page->data.header;

        header->saveCount.high = READ_BE32(&header->saveCount.high);
        header->saveCount.low = READ_BE32(&header->saveCount.low);
        header->magic = (s32)READ_BE32(&header->magic);
        header->firstPage = (s16)READ_BE16(&header->firstPage);
        header->headerPage = (s16)READ_BE16(&header->headerPage);
        header->chunkCount = (s16)READ_BE16(&header->chunkCount);
    }
}
/* func_80004368: 0 when header holds this game's two marks and its magic number, else -1. */
s32 func_80004368(FlashHeader *header);  /* PC definition */
/* The Transfer Pak (the Game Boy pak, src/main): func_80005248 reads size bytes of the Game Boy cartridge at address
 * into buffer, func_80005390 writes them there; channel is the controller port, 0 to 3. func_800051A8 selects the
 * cartridge's bank first; on the N64 it is void and leaves the result of its last osGbpakReadWrite in v0, which both
 * read, and its PC definition returns it. */
s32 func_800051A8(void);                                            /* PC definition */
s32 func_80005248(s32 channel, u8 *buffer, s32 address, s32 size);  /* PC definition */
s32 func_80005390(s32 channel, u8 *buffer, s32 address, s32 size);  /* PC definition */
/* D_8004365C: the address of the controllers' message queue while the Transfer Pak holds the bus (func_80005034 takes
 * it from func_80005BE4; func_8000512C gives the bus back and sets it to 0). An s32 on the N64. */
extern s32 *D_8004365C;
/* func_80005BE4 (src/main) waits until the controllers' bus is free and returns the address of its message queue,
 * which the Transfer Pak's and the Controller Pak's libultra functions take; func_80005C28 frees the bus again. */
s32 *func_80005BE4(void);
/* func_8000ABC8 (src/main) unpacks a wrestler's moves into overlay 1's tables and returns one of them; record is the
 * address that func_8000B5E8 returns, an s32 on the N64. */
s32 func_8000ABC8(u8 *record, s32 arg1, s32 arg2);  /* PC definition */

/* Overlay 1's save code (src/ovl1). D_800F6134 is the flash save image (0x7170 bytes) and D_80104BD0 the Controller
 * Pak's (0x2300 bytes), both in the heap block that func_800E49FC_ovl1 allocates. The functions below take or return
 * a place in such an image or in a game record; on the N64 many keep that address in an s32 ("PC definition"). Such
 * a parameter is void * where each caller passes a record or bytes of its own (a struct, a char or u8 array). */
void func_800E2784_ovl1(void *vec, f32 x, f32 y, f32 z);   /* PC definition: passes its parameters on */
void func_800E27A0_ovl1(void *packed, void *fields, s32 layout);  /* PC definition */
void func_800E2838_ovl1(void *packed, void *fields);      /* PC definition */
void func_800E28C8_ovl1(void *packed, void *record);      /* PC definition */
void func_800E299C_ovl1(void *packed, void *record);      /* PC definition */
void func_800E2A7C_ovl1(void *packed, void *record);      /* PC definition */
void func_800E2AC0_ovl1(void *packed, void *record);      /* PC definition */
void *func_800E3934_ovl1(void);                           /* PC definition */
void func_800E3BC4_ovl1(void *packed);                    /* PC definition */
void func_800E3CE0_ovl1(void *packed);                    /* PC definition */
/* SaveEntry: one of the 16 records of D_800A84F8, which the save keeps packed at +0x6FC8 of the image, five bytes of
 * bit stream each: func_800E3BC4_ovl1 unpacks them, func_800E3CE0_ovl1 packs them (the bits of each field in
 * D_800F5E1C). What an entry stands for is not known. Overlay 1's func_800EA774_ovl1 reads the fields at +6 and +7,
 * which the N64 code names D_800A84FE and D_800A84FF and steps through by 8 bytes. */
typedef struct SaveEntry {
    u8 unk0;  /* N64 +0x00: 6 bits in the save */
    u8 unk1;  /* +0x01: 6 bits */
    s8 unk2;  /* +0x02: 4 bits */
    u8 pad3;  /* +0x03 */
    s16 unk4; /* +0x04: 8 bits */
    s8 unk6;  /* +0x06: 5 bits, of which 0x1F in the save stands for -1 */
    s8 unk7;  /* +0x07: the same */
} SaveEntry;
_Static_assert(sizeof(SaveEntry) == 8, "SaveEntry keeps the N64's 8 bytes");
extern SaveEntry D_800A84F8[16];
/* The seven groups of six pairs of wrestlers (inferred: func_800E665C_ovl1 writes two wrestlers' rows at +2 and +3 of a
 * pair and their costumes at +4 and +5) at D_800A3EB0, which the save keeps packed at +0x7018 of the image:
 * func_800E3664_ovl1 unpacks them, func_800E37D4_ovl1 packs them. The N64 code of those two and of
 * func_800E66E4_ovl1 and func_800E6824_ovl1 reaches them as +0x68 of D_800A3E48 (0x1D4 bytes, the groups its last
 * 0x16C), so on the PC D_800A3E48 is the one variable; a file that names D_800A3EB0 or a place in it reaches it
 * through D_800A3E48 with a macro (func_800E665C_ovl1, func_800ED15C_ovl1, func_80107C08_ovl2). No addresses, so the PC
 * keeps the N64's layout. The files declare D_800A3E48 with views of their own, whose groups are this type on the PC
 * (func_800E3664_ovl1). */
typedef struct SavedPair {
    u16 unk0; /* N64 +0x00: 16 bits, from bytes 4 and 5 of the packed pair */
    u8 unk2;  /* +0x02: the first wrestler's row (func_8000AE38) */
    u8 unk3;  /* +0x03: the second wrestler's row */
    u8 unk4;  /* +0x04: the first wrestler's costume (inferred) */
    u8 unk5;  /* +0x05: the second wrestler's costume (inferred) */
    u16 unk6; /* +0x06 */
} SavedPair;
typedef struct SavedPairGroup {
    SavedPair unk0[6]; /* N64 +0x00 */
    u16 unk30;         /* +0x30: 7 bits in the save */
    u16 unk32;         /* +0x32: func_800E35E4_ovl1 of the group's number, not saved */
} SavedPairGroup;
_Static_assert(sizeof(SavedPairGroup) == 0x34, "SavedPairGroup keeps the N64's 0x34 bytes");
void func_800E4B30_ovl1(u8 *sum, void *data, s32 size);   /* PC definition */
/* D_800AA044: the fields record, 12 bytes of one byte each, which func_800E27A0_ovl1 packs into four bytes of the save
 * and func_800E2838_ovl1 unpacks (by the layouts of D_800F5DEC); func_800E2B44_ovl1 copies it. The N64 code of
 * func_800E2BC0_ovl1, func_800E3534_ovl1, func_800E3568_ovl1, func_800E39C0_ovl1 and func_800E3DD0_ovl1 names it
 * D_800A9FD4 + 0x70, a place inside the seven 0x8C-byte records of D_800A9C70; on the PC they use this name, as
 * func_800E3E64_ovl1 does. */
extern u8 D_800AA044[12];
/* The Controller Pak: on the N64 func_800E4E6C_ovl1 and func_800E4E1C_ovl1 pass their own channel on to
 * func_800E4E1C_ovl1 and func_800E5324_ovl1 without naming it (it stays in a0), and func_800E51EC_ovl1,
 * func_800E547C_ovl1 and func_800E54D8_ovl1 are void and leave the result of their last libultra call in v0, which
 * their callers read. The PC definitions take the channel and return those results. */
s32 func_800E4E1C_ovl1(s32 channel);                      /* PC definition */
s32 func_800E5324_ovl1(s32 channel);
u8 *func_800E514C_ovl1(s32 index);                        /* the text of file index of the Controller Pak's list */
s32 func_800E51EC_ovl1(void *file);                       /* PC definition */
s32 func_800E547C_ovl1(void);                             /* PC definition */
s32 func_800E54D8_ovl1(void);                             /* PC definition */
/* A wrestler's moves: func_8000ABC8 (main) calls these by their addresses. */
s32 func_800E74B8_ovl1(s32 id, s32 move);
u16 func_800E7558_ovl1(s32 id, s32 index);
u16 func_800E75E0_ovl1(s32 id, s32 index);
void func_800E76D0_ovl1(s32 arg0, s32 arg1);
void func_800E7B54_ovl1(u8 *ids, u16 *table);
u16 func_800E7BF8_ovl1(s32 id, u16 *table);
/* Packing and unpacking the 0xB0 moves and the 0x36 values of a wrestler (write 1: pack, 0: unpack). */
void func_800E77D8_ovl1(u16 *values, u8 *packed, s32 write);  /* PC definition */
void func_800E78BC_ovl1(u16 *values, u8 *packed);             /* PC definition */
void func_800E7904_ovl1(u16 *values, u8 *packed);             /* PC definition */
s32 func_800E7948_ovl1(u8 *packed, s32 index);                /* PC definition */
void func_800E79C0_ovl1(u16 *values, u8 *packed, s32 write);  /* PC definition */
void func_800E7A5C_ovl1(u16 *values, u8 *packed);             /* PC definition */
void func_800E7AA4_ovl1(u16 *values, u8 *packed);             /* PC definition */
s32 func_800E7AE8_ovl1(u8 *packed, s32 index);                /* PC definition */

/* ---- Overlay 1: drawing, from its start to 0x800E2700 (src/ovl1) ----
 * Beyond the shared declarations above: overlay 1's loop and scenes, texts and pictures. */

/* Overlay 1's display lists in its data, each named by its address in memory (D_800F36C8 for the list at 0x800F36C8).
 * The N64 code writes a list's physical address (the address less 0x80000000) into a DL command and so names most of
 * them by it (D_F36C8, D_102C90, ...); on the PC two names would be two variables, and the port places overlay 1's data
 * by its address in memory, so the PC text uses these names only. The port provides each list with port.h's 16-byte
 * Gfx (the ROM holds N64 commands of 8 bytes), with the addresses inside it as PC pointers. Each count is the list's
 * commands up to and including its end command (G_ENDDL).
 *   D_800F3748's second command is a G_VTX of the four vertices at 0x800F3688; D_800F5540's second a SETTIMG of the
 *   palette at 0x800F5520. D_800F3DA0, the list of overlay 1's scene, is declared with the scene below. */
extern Gfx D_800F36C8[16];
extern Gfx D_800F3748[7];
extern Gfx D_800F3780[6];
extern Gfx D_800F37B0[4];
extern Gfx D_800F37D0[14];
extern Gfx D_800F3840[16];
extern Gfx D_800F5540[9];
extern Gfx D_80102C90[13];
extern Gfx D_80102CF8[8];
extern Gfx D_80102D38[3];
extern Gfx D_80102E40[18];
extern Gfx D_80102ED0[12];
/* A palette of 16 colours in overlay 1's data (RGBA16, in the N64's byte order, as LibUltraShip reads palettes), which
 * func_800F0EA0_ovl1 loads by its physical address D_1031B4. Declared as its 0x20 bytes, like D_80045860 above, so that
 * tools/port_data.py keeps the N64's byte order. */
extern u8 D_801031B4[0x20];

/* Overlay 1's two frame records (port.h's FrameRecord), one for each frame buffer. func_800DA568_ovl1 hands one a
 * frame to func_80003050 and keeps its buffer's address in D_8010651C, which func_800DE1E0_ovl1 draws as a picture. */
extern FrameRecord D_801059E0[2];
extern void *D_8010651C;
/* The camera's vectors in overlay 1's data (inferred: where the camera is and where it looks). func_800E2120_ovl1
 * sets D_80104478, func_800E215C_ovl1 the second vector of D_801044A8, func_800E1A54_ovl1 its first, and
 * func_800E2388_ovl1 reads them and works out D_80104490 and D_801044C0, which func_800E20C4_ovl1 and
 * func_800E2070_ovl1 read. The N64 code also names single floats inside them (D_8010447C is the second float of
 * D_80104478, D_8010449C the fourth of D_80104490, ...); on the PC those names reach them through the object
 * (docs/port.md, "Names inside other objects"). */
typedef struct CameraVector {
    f32 x; /* N64 +0x00 */
    f32 y; /* +0x04 */
    f32 z; /* +0x08 */
} CameraVector;
typedef struct CameraPair {
    CameraVector a; /* N64 +0x00 */
    CameraVector b; /* +0x0C */
} CameraPair;
_Static_assert(sizeof(CameraPair) == 0x18, "CameraPair keeps the N64's 24 bytes");
extern CameraPair D_80104478;
extern CameraPair D_80104490;
extern CameraPair D_801044A8;
extern CameraVector D_801044C0;
void func_800E19BC_ovl1(FrameRecord *frames);   /* sets up the camera of both */
void func_800E2388_ovl1(FrameRecord *frame);    /* sets up the camera of one */
void func_800E2120_ovl1(f32 arg0, f32 arg1, f32 arg2, f32 arg3, f32 arg4, f32 arg5); /* the camera's two vectors */
void func_800E215C_ovl1(f32 arg0, f32 arg1, f32 arg2, s32 arg3);  /* the second vector; overlay 2 calls it */
/* Functions of this part that other overlays call, with the types of their definitions. */
void func_800DB2A4_ovl1(Gfx **gfx, void *tex, s32 fmt, s32 x, s32 y, s32 width, s32 height, s32 drawWidth,
                        s32 drawHeight, s32 texWidth, s32 angle);
u8 *func_800DF938_ovl1(u8 *a, s32 i);

/* Overlay 1's scene (port.h's SceneNode): a root and three nodes under it, which func_800DEAAC_ovl1 sets up with the
 * mesh in overlay 1's data, 30 vertices at 0x800F3BC0 and a display list of 24 commands at 0x800F3DA0 that draws
 * them. The port provides both (the list with port.h's 16-byte Gfx). */
extern SceneNode D_801055C0;
extern SceneNode D_80105B80[3];
/* Overlay 1's root scene node: func_800DA568_ovl1 hands it to func_80002268 each frame, and func_801067B4_ovl2 hangs
 * overlay 2's nodes under it. */
extern SceneNode D_80105900;
extern u8 D_800F3BC0[];
extern Gfx D_800F3DA0[24];

/* PadRecord: one controller's buttons and stick, 12 bytes on both machines. The main program keeps one for each port in
 * D_8009EDA0[4] (func_80005818 fills them each frame), and overlay 1 copies the port that drives the menus into
 * D_80106638 (func_800DA90C_ovl1, or func_800DA7A4_ovl1, which merges several ports). The N64 code
 * names D_80106638's fields on their own (D_8010663C is +0x04, D_8010663E +0x06, D_80106640 +0x08, D_80106642 and
 * D_80106643 +0x0A and +0x0B); on the PC they are macros through it (docs/port.md, "Names inside other objects").
 * The main program's files declare D_8009EDA0 with views of their own (func_80005818's PadState has these fields), so
 * it is not declared here. */
typedef struct PadRecord {
    u32 unk0;      /* N64 +0x00: in D_8009EDA0 the address of the port's status record (func_800056C0); the PC does not
                    * keep it (a pointer does not fit), and no file reads it from D_80106638 */
    u16 held;      /* +0x04: the buttons held */
    u16 pressed;   /* +0x06: the buttons pressed since the last frame */
    u16 unk8;      /* +0x08: in D_8009EDA0 the buttons released (func_80005818); in D_80106638 the buttons pressed or
                    * repeating while held (D_80106646, func_800DA90C_ovl1) */
    s8 stickX;     /* +0x0A */
    s8 stickY;     /* +0x0B */
} PadRecord;
_Static_assert(sizeof(PadRecord) == 0xC, "PadRecord keeps the N64's 12 bytes");
extern PadRecord D_80106638;

/* Overlay 1's tests of the saved progress (inferred): func_800D9A5C_ovl1 reads bit n of D_800BD910, and
 * func_800D9AB0_ovl1 looks a row up in the table that func_800D9CC0_ovl1 loads into D_80103870. The main program's
 * func_80025BA8 calls func_800D9AB0_ovl1 by address. */
void func_800D9A10_ovl1(u32 arg0);
s32 func_800D9A5C_ovl1(s32 arg0);
s32 func_800D9AB0_ovl1(s32 arg0, s32 arg1, s32 arg2);
/* The progress bits, 0xAF of them in 0x19 bytes of the main program's zeroed memory (inferred: what the player has
 * opened): func_800D9A10_ovl1 sets bit n, func_800D9D34_ovl1 clears it, func_800D9A5C_ovl1 reads it,
 * func_800D9D84_ovl1 and func_800D9DA8_ovl1 clear or fill all, and the save keeps them at +0x6B67 of the image
 * (func_800E2C44_ovl1, func_800E2C7C_ovl1). Most of these name them D_800BD900 + 0x10 on the N64; on the PC they all
 * use this name, and D_800BD900 ends before it. */
extern u8 D_800BD910[0x19];

/* The bits of a MenuCacheEntry's flags (func_800DF2C8_ovl1 and func_800DF344_ovl1 set them). */
#define MENU_CACHE_UNLOADED 1 /* a resource claimed but not loaded yet: func_800DF744_ovl1 loads it, then clears it */
#define MENU_CACHE_TEXT 2     /* a text: data is its TextSlot, which func_8000A1BC frees */

/* The cache's two other tables, of the same entries as D_80104D30, for resources only: their key is a resource id
 * and their data a place in a heap block of fixed rows. func_800DF1F0_ovl1 empties D_80105EA8 with D_80104D30 and
 * allocates both blocks; func_800DF42C_ovl1 and func_800E0760_ovl1 claim a row, func_800DF744_ovl1 loads it.
 * - D_80105EA8, 0x28 rows in D_80106140 (0x9620 bytes): row 0 at its start, row n at 0x20 + n * 0x3C0.
 * - D_801056F0, 0x12 rows in D_80105B70 (0x9360 bytes): row n at n * 0x830. func_800DF1F0_ovl1 does not empty it. */
extern MenuCacheEntry D_80105EA8[0x28];
extern MenuCacheEntry D_801056F0[0x12];
extern u8 *D_80106140;
extern u8 *D_80105B70;

/* The cache's own functions (the shared ones are above, in "Overlay 1, the front end"). */
MenuCacheEntry *func_800DF28C_ovl1(MenuKey key);               /* the entry with this key, or NULL */
MenuCacheEntry *func_800DF2C8_ovl1(MenuKey id);                /* finds or claims a resource's entry */
MenuCacheEntry *func_800DF344_ovl1(MenuKey text, u16 flags);   /* draws a text and finds or claims its entry */
u8 *func_800DF42C_ovl1(MenuKey id, s32 row);                   /* D_80105EA8's row, once loaded; or NULL */
void *func_800DF4D0_ovl1(s32 number, s32 flags);               /* func_800DF3BC_ovl1 of a number drawn as digits */
TextSlot *func_800DF4F0_ovl1(TextSlot *slot);                  /* puts a drawn text in the cache */
void func_800DF570_ovl1(MenuCacheEntry *entry);                /* frees an entry */
u8 *func_800E0760_ovl1(MenuKey id, s32 row);                   /* D_801056F0's row, once loaded; or NULL */

/* The texture loaders: each writes the commands that load a picture's palette and texels (bitsPerTexel == 8: flag 1)
 * at *dl and moves *dl past them. */
void func_800DF994_ovl1(Gfx **dl, s32 flag, s32 w, s32 h, u8 *img, u16 *pal);
void func_800DFD84_ovl1(Gfx **dl, s32 flag, s32 w, s32 h, u8 *img, u16 *pal, s32 cms, s32 cmt, s32 masks, s32 maskt);
void func_800E0230_ovl1(Gfx **dl, s32 f, s32 w, u8 *texels, u16 *palette);
void func_800E0454_ovl1(Gfx **dl, s32 f, s32 w, s32 h, u8 *texels, u16 *palette);
/* Two pictures' loaders that overlay 3 calls: D_801056F0's row (func_800E0760_ovl1), and rows of a picture. */
MenuPicture *func_800E0804_ovl1(Gfx **gfx, MenuKey id, s32 row);
MenuPicture *func_800E0AF0_ovl1(Gfx **gfx, s32 firstRow, s32 rows, MenuKey key);

/* Drawing a text or a picture at a place, which overlays 2 and 3 call (texts and pictures by their MenuKey). */
void func_800DC3C0_ovl1(Gfx **gfx, MenuKey key, s16 x, s16 y, s16 scale, s32 arg5, u16 place); /* a picture */
void func_800DCB14_ovl1(Gfx **gfx, MenuKey text, s32 x, s32 y, s32 scale, s32 flags, s32 maxW, s32 maxH);
void func_800DD094_ovl1(Gfx **gfx, MenuKey text, s16 x, s16 y, s32 fade, u16 flags, u16 place);
TextSlot *func_800E1024_ovl1(Gfx **gfx, s32 number, s32 flags);  /* func_800E0E04_ovl1 of a number */

/* The menu's pages: what func_800DD5A4_ovl1 is asked to draw, kept until it has faded out. func_800DD1EC_ovl1
 * allocates both tables, func_800DD298_ovl1 frees them.
 * MenuItem: one thing on a page, 0xC bytes on the N64 and 0x10 on the PC. */
#define MENU_KEY_ITEM_TAG 0x10000000u /* N64: n | 0x10000000, the tag func_800DD5A4_ovl1 gives a plain number */
typedef struct MenuItem {
    MenuKey key; /* N64 +0x00: what is drawn (a tagged number, a text or a number drawn as digits); 0: none */
    s16 x;       /* +0x04 */
    s16 y;       /* +0x06 */
    s32 flags;   /* +0x08: the drawing's flags (func_80107368_ovl2 hands them to func_800DD094_ovl1) */
} MenuItem;
_Static_assert(sizeof(MenuItem) == 0x10, "MenuItem's PC layout");
/* MenuPage: a list of items, with room for one of its own, 0x14 bytes on the N64 and 0x20 on the PC. D_80106490 points
 * to 0x40 of them; func_800DD1EC_ovl1 points each one's items at its own item, one of them. */
typedef struct MenuPage {
    MenuItem *items; /* N64 +0x00 */
    u32 count;       /* +0x04 */
    MenuItem item;   /* +0x08 */
} MenuPage;
_Static_assert(sizeof(MenuPage) == 0x20, "MenuPage's PC layout");
/* MenuPageSlot: a page on screen, 0xC bytes on the N64 and 0x10 on the PC. D_8010581C points to 0x60 of them. */
typedef struct MenuPageSlot {
    MenuPage *page; /* N64 +0x00: NULL: a free slot */
    s16 alpha;      /* +0x04: its opacity, 0 to 0xFF: func_800DD328_ovl1 raises it, the overlays' drawing lowers it */
    u16 flags;      /* +0x06: the drawing's flags; bits 0 to 2 choose the fading's speed (func_800DD2C8_ovl1) */
    s32 asked;      /* +0x08: 1 when func_800DD328_ovl1 was asked for it since the last frame */
} MenuPageSlot;
_Static_assert(sizeof(MenuPageSlot) == 0x10, "MenuPageSlot's PC layout");
extern MenuPage *D_80106490;
extern MenuPageSlot *D_8010581C;
s32 func_800DD328_ovl1(MenuPage *page, s32 flags);
MenuPage *func_800DD490_ovl1(MenuKey key, s32 x, s32 y, s32 flags);
MenuPage *func_800DD520_ovl1(MenuKey key, s32 x, s32 y, s32 flags);
void func_800DD438_ovl1(MenuPageSlot *slot);
void func_800DD614_ovl1(MenuKey key, s32 arg1, s32 arg2, s32 arg3, s32 flags);
void func_800DD634_ovl1(s32 number, s32 arg1, s32 arg2, s32 arg3, s32 flags);
void *func_800DD6C4_ovl1(s32 code, s32 flags);  /* func_800DF3BC_ovl1 of a character's text; overlay 3 calls it */
TextSlot *func_800DD670_ovl1(Gfx **gfx, s32 code, s32 flags); /* func_800E0E04_ovl1 of a character's text */

/* ---- Overlay 1: the rest, 0x800E5A00 to 0x800E7400 and 0x800E7C00 to its end (src/ovl1) ----
 * The functions of this part that several files call, with the types of their definitions as the PC compiles them
 * ("PC definition": the file has a PC version of the function). */

/* func_800E609C_ovl1 turns a slot of a menu wrestler's look (inferred) into a resource id. Files of overlays 1, 2, 3
 * and 5 call it, each with a record type of its own for the wrestler (0x318 bytes on the N64), so the PC takes
 * void *. */
s32 func_800E609C_ovl1(void *wrestler, s32 slot);                       /* PC definition */
/* func_800F068C_ovl1 finds frame number frame of a 60-frame animation (pictures 0x193 to 0x1CE) and returns it, as
 * func_800E0680_ovl1 does; the N64 version is defined void and leaves that result in v0 for its callers. */
MenuPicture *func_800F068C_ovl1(s32 frame, u8 **texels, u16 **palette); /* PC definition */
/* func_800EFCC4_ovl1 draws the lines of a text one under another; text is the address of its characters. */
void func_800EFCC4_ovl1(Gfx **gfx, u8 *text, s32 x, s32 y, s32 select, s32 centred); /* PC definition */
void func_800E9EBC_ovl1(s32 frame, s32 line1, s32 line2);
s32 func_800ECC00_ovl1(s32 id);
s32 func_800ECDCC_ovl1(s32 id);
s32 func_800ECEC8_ovl1(s32 index);
void func_800ED130_ovl1(s32 id);
s32 func_800EE3C4_ovl1(s32 value, s32 mode);

/* The six text banks of overlay 1, the resources 0x6A to 0x6F, which func_800E7188_ovl1 fetches through overlay 1's
 * cache and func_800E83A0_ovl1 reads (bank number >> 9). The N64 names each of the six addresses: D_800F87EC to
 * D_800F8800, four bytes apart. On the PC they are this one array; a file that uses another name reaches it through
 * the array (docs/port.md, "Names inside other objects"). */
extern u8 *D_800F87EC[6];

/* The font that func_800F0DB8_ovl1 draws texts with (inferred), resource 0x1DA, as func_800DF3BC_ovl1 returns it;
 * glyphs of 0x120 bytes from +0x24 (func_800F0B4C_ovl1). func_800F286C_ovl1 sets it to 0. */
extern u8 *D_80104C48;

/* One row of overlay 1's table D_800F6600 (8 bytes on the N64, 0x10 on the PC; 33 rows up to D_800F6708): a group of
 * menu wrestlers (inferred) with a text id, how many there are and the address of their indexes, one byte each, which
 * index D_800F6850 and D_8010644C (func_800E7F70_ovl1). The last row's list holds every index; the N64 C names its
 * count D_800F6702 (func_800E867C_ovl1). tools/port_tables.py describes the table. */
typedef struct WrestlerGroup {
    u16 unk0; /* +0x0: a text id */
    u16 unk2; /* +0x2: how many indexes the list holds */
    u8 *unk4; /* +0x4: the list */
} WrestlerGroup;
extern WrestlerGroup D_800F6600[33];

/* One row of overlay 1's table D_800F8FA4: a match of a run of several matches (inferred), 0x12 bytes, no addresses.
 * The table has 334 rows, up to D_800FA720. func_800ED130_ovl1 makes a row the current match; the fields' meanings
 * come from func_800EE640_ovl1, which sets the match up from it. */
typedef struct RunMatch {
    u16 unk0;  /* +0x00: a text id (func_800F2028_ovl1 draws it) */
    u16 unk2;  /* +0x02: the match's number, copied to the run record's +0x28 (func_800EEFE0_ovl1) */
    u16 unk4;  /* +0x04: a text id of several lines (func_800F2028_ovl1) */
    u16 unk6;  /* +0x06: the first entrant's row in D_800FBE72 (func_800EE640_ovl1) */
    u16 unk8;  /* +0x08: a row of D_800FA720 (func_800EC9EC_ovl1, func_800EE1F0_ovl1) */
    u8 unkA;   /* +0x0A: low 4 bits the arena (D_800BD5A0), bits 4 to 6 its variant, bit 7 a flag (inferred) */
    u8 unkB;   /* +0x0B */
    u8 unkC;   /* +0x0C: low 4 bits the champion's slot plus 1, 0 for none (func_800EE640_ovl1) */
    u8 unkD;   /* +0x0D: the kind of match, an index of D_800F8D98 (func_800EE640_ovl1) */
    u8 unkE;   /* +0x0E: the ring (func_800E2BC0_ovl1) */
    u8 unkF;   /* +0x0F: low 4 bits a count that func_800F2028_ovl1 draws */
    u16 unk10; /* +0x10: flags */
} RunMatch;
_Static_assert(sizeof(RunMatch) == 0x12, "RunMatch keeps the N64's 0x12 bytes");
extern RunMatch D_800F8FA4[334];

/* Overlay 3's variables that overlay 1's code names on paths that run only beside overlay 3, the menus: in
 * func_800EA774_ovl1's states that call overlay 3's functions, and in functions that only overlay 3's code calls. In
 * the developer boot their addresses lie inside overlay 2's own array D_80152750, so on the PC they carry overlay 3's
 * mark (pc_rules 3.9), and a file that names one says #define D_801581C0 D_801581C0_ovl3. The developer boot has no
 * overlay 3: the port gives these names a stand-in (step 16, B-port). */
extern s16 D_801581C0_ovl3;     /* func_800E8F74_ovl1 stores overlay 3's func_8012E2F4_ovl3's answer; func_800EA774_ovl1
                                 * tests it */
extern s8 D_801581E8_ovl3;      /* func_800EA774_ovl1 tests it (state 0x71) */
extern s32 D_801582C8_ovl3[0x18]; /* 24 words that func_800E4420_ovl1 loads from +0x6BD0 of the save image and
                                   * func_800E43DC_ovl1 saves one by one */
extern s16 D_8015832C_ovl3;     /* a count that func_800E8F74_ovl1 and func_800EA774_ovl1 count down */
extern s32 D_8015B9E0_ovl3;     /* func_800EA774_ovl1 sets it to -1 (state 0x72) */
/* Four more of overlay 1's names of overlay 3's memory lie inside overlay 3's menu screens D_80158360_ovl3
 * (MenuScreen, 0x138 bytes each on the N64; declared in the section "Overlay 3, the menus: functions 0x80106760 to
 * 0x80110254"), so on the PC the files reach them through it (pc_rules 3.8): D_801595B2 is D_80158360_ovl3[15].unkA
 * (func_800EA774_ovl1), D_80159F68 is screen 23 (func_800EBB68_ovl1, func_800EEFE0_ovl1), D_8015A932 is
 * D_80158360_ovl3[31].unkA (func_800E9CA0_ovl1) and D_8015ACE4 is D_80158360_ovl3[34].unk14 (func_800E9C50_ovl1). */

/* The health and the five body values of one wrestler that a run carries from match to match (inferred): overlay 4
 * writes them at a match's end (func_80114514: +0 the health, +1 to +5 the body values), func_800EF384_ovl1 fills them
 * with 100 and 50s for a new entrant. */
typedef struct RunWrestlerState {
    u8 unk0[8]; /* +0x00 */
} RunWrestlerState;

/* One row of the run record's +0x58 (10 bytes, one row for each match of the run): who fought the match, its kind and
 * its result. func_800EE640_ovl1 writes the four codes and the kind when it sets the match up; after the match
 * func_800EE1F0_ovl1 writes the result, or func_800EE084_ovl1 writes the codes again in the order the wrestlers
 * lasted (inferred) and sets the result to 1. func_800EBFDC_ovl1 reads the kind and the result to pick an entrant.
 * Every N64 reader and writer of +0x8 and +0x9 uses single bytes (lbu, sb), so they are two u8 here and not a fifth
 * u16: the PC gives the same numbers. The N64 copies the rows byte for byte into the save image and back
 * (func_800ECFFC_ovl1, func_800ECEF0_ovl1); the PC turns the codes on the way (save_put_run_rows, save_get_run_rows). */
typedef struct RunMatchLog {
    u16 entrants[4]; /* N64 +0x0: the four wrestlers' codes (id | costume << 12, func_800EE640_ovl1) */
    u8 kind;         /* +0x8: the kind of match, RunMatch +0x0D (func_800EE640_ovl1) */
    u8 result;       /* +0x9: func_80138360_ovl3's answer (func_800EE1F0_ovl1), or 1 (func_800EE084_ovl1) */
} RunMatchLog;
_Static_assert(sizeof(RunMatchLog) == 10, "RunMatchLog keeps the N64's 10 bytes");
#define RUN_MATCH_ROWS 10 /* the run record's rows at +0x58, 0x64 bytes, which go into the save image whole */

/* The run's rows in the save image (+0x14 of the block at +0x6D5C): the N64's bcopy puts each code there big-endian,
 * so the PC writes the codes with WRITE_BE16; kind and result are single bytes on both machines. */
static inline void save_put_run_rows(RunMatchLog *imageRows, const RunMatchLog *runRows) {
    s32 row;
    s32 i;

    for (row = 0; row < RUN_MATCH_ROWS; row++) {
        for (i = 0; i < 4; i++) {
            WRITE_BE16(&imageRows[row].entrants[i], runRows[row].entrants[i]);
        }
        imageRows[row].kind = runRows[row].kind;
        imageRows[row].result = runRows[row].result;
    }
}

/* save_get_run_rows: the other way, the save image's rows into the run record's. */
static inline void save_get_run_rows(RunMatchLog *runRows, const RunMatchLog *imageRows) {
    s32 row;
    s32 i;

    for (row = 0; row < RUN_MATCH_ROWS; row++) {
        for (i = 0; i < 4; i++) {
            runRows[row].entrants[i] = READ_BE16(&imageRows[row].entrants[i]);
        }
        runRows[row].kind = imageRows[row].kind;
        runRows[row].result = imageRows[row].result;
    }
}

/* The run record D_80097EC0 (0x118 bytes, in the main program's zeroed memory): the settings of the game mode that
 * runs, whose flags overlay 4 tests at +0 (bit 0x2000000: the attract demo), and the state of a run of several matches
 * (inferred) that overlay 1 keeps from match to match. The PC keeps the N64's layout, so the overlay 4 files, which
 * read +0 and +0xF8 through views of their own, need no change; for that reason +0x54 holds no address on the PC (see
 * matchRow). Files of the main program and overlay 4 declare it with types of their own, so it is not declared here:
 * a file that reaches it through this type declares `extern RunRecord D_80097EC0;` in a PC block. The N64 code gives
 * many of its fields names of their own (D_80097ED4 is +0x14); on the PC those are macros through this record
 * (docs/port.md, "Names inside other objects"). */
typedef struct RunRecord {
    s32 unk0;                     /* +0x00: the game mode's flags */
    s32 unk4;                     /* +0x04 */
    s32 unk8;                     /* +0x08: D_80097EC8 */
    s32 unkC;                     /* +0x0C */
    u8 unk10;                     /* +0x10 */
    u8 unk11;                     /* +0x11: D_80097ED1; the kind of run, an index of D_800F8E94 (inferred) */
    u8 unk12;                     /* +0x12: D_80097ED2 */
    u8 unk13;                     /* +0x13 */
    u16 unk14;                    /* +0x14: D_80097ED4; the current match, a row of D_800F8FA4 (func_800ED130_ovl1) */
    u16 unk16;                    /* +0x16: D_80097ED6; the step the run is at (func_800ED958_ovl1, inferred) */
    s32 unk18;                    /* +0x18: D_80097ED8 */
    s32 unk1C;                    /* +0x1C: D_80097EDC; a score that func_800EF190_ovl1 counts up to */
    s32 unk20;                    /* +0x20 */
    u16 unk24;                    /* +0x24 */
    u8 unk26[2];                  /* +0x26 */
    u16 unk28;                    /* +0x28: the match's number (RunMatch +0x02) */
    u16 unk2A;                    /* +0x2A */
    u16 unk2C[8];                 /* +0x2C: D_80097EEC; eight wrestlers of the run (inferred), the low 12 bits of
                                   * each code: func_800ECEF0_ovl1 and func_800ECFFC_ovl1 copy all eight */
    u8 unk3C[8];                  /* +0x3C: bits 12 and 13 of the same eight codes (func_800ECEF0_ovl1) */
    u8 unk44[2][8];               /* +0x44: two wrestlers' RunWrestlerState bytes, kept aside (func_800EBC40_ovl1) */
    s32 matchRow;                 /* +0x54: N64: the address of the current match's row of D_800F8FA4; PC: the row's
                                   * number, so that the record keeps its N64 size (func_800ED130_ovl1 writes it).
                                   * A reader takes &D_800F8FA4[D_80097EC0.matchRow]. */
    RunMatchLog unk58[10];        /* +0x58: D_80097F18; one row for each match of the run; unk10 - 1 is the current
                                   * match's */
    u8 unkBC[10];                 /* +0xBC */
    u8 unkC6[0x32];               /* +0xC6: a bit array (func_800ECCA0_ovl1, func_800ECCC4_ovl1) */
    RunWrestlerState unkF8[4];    /* +0xF8: D_80097FB8; one for each of the four wrestlers of a match */
} RunRecord;
_Static_assert(sizeof(RunRecord) == 0x118, "RunRecord keeps the N64's 0x118 bytes");
_Static_assert(offsetof(RunRecord, unk58) == 0x58 && offsetof(RunRecord, unkBC) == 0xBC,
               "RunRecord's rows of matches keep the N64's offsets");

/* One of the four 0x1C-byte rows at D_800A3DC0 (the main program's zeroed memory), one for each wrestler of a match
 * (inferred; overlay 4's func_80113E30 reaches them too). The N64 C names D_800A3DC2 (+2 of row 0) and D_800A3DD8
 * (+0x18 of row 0); on the PC those names reach the rows from their start. Overlay 4 declares D_800A3DC0 with a type
 * of its own, so it is not declared here. */
typedef struct EntrantRow {
    u8 unk0;        /* +0x00 */
    u8 unk1;        /* +0x01 */
    u8 unk2;        /* +0x02: subtracted from the number of wrestlers left (func_800EDD84_ovl1, inferred) */
    u8 unk3[0x13];  /* +0x03 */
    u8 unk16;       /* +0x16: the same */
    u8 unk17;       /* +0x17 */
    s32 unk18;      /* +0x18: low 3 bits a menu wrestler's index (func_800EE084_ovl1) */
} EntrantRow;
_Static_assert(sizeof(EntrantRow) == 0x1C, "EntrantRow keeps the N64's 0x1C bytes");

/* One of the four 0xB24-byte records at D_800A1130 (the main program's zeroed memory), one for each wrestler of a match
 * (inferred). Overlay 1 reads only the position at +0xD0 (func_800E5F64_ovl1, func_800E6020_ovl1), which the N64 C
 * names D_800A1200 (record 0's +0xD0) and D_800A11AC + 0x54; on the PC those names reach the records from their start.
 * Files of the main program and overlay 4 declare D_800A1130 with types of their own, so it is not declared here. */
typedef struct WrestlerRecord {
    u8 unk0[0xD0];  /* +0x000 */
    f32 x;          /* +0x0D0: the wrestler's position (inferred) */
    f32 y;          /* +0x0D4 */
    f32 z;          /* +0x0D8 */
    u8 unkDC[0xA48]; /* +0x0DC */
} WrestlerRecord;
_Static_assert(sizeof(WrestlerRecord) == 0xB24, "WrestlerRecord keeps the N64's 0xB24 bytes");

/* One row of overlay 1's table D_800FBE68 (0xC bytes; the rows go on up to D_80102030): the entrants of one match of a
 * run (inferred). func_800EC554_ovl1 picks one of the four codes; func_800ED628_ovl1 and func_800EE640_ovl1 read
 * +0xA, which the N64 C names D_800FBE72 (+0xA of row 0) and steps through by rows. Only overlay 1's files name the
 * table, so it is declared here. */
typedef struct EntrantChoice {
    u16 unk0[4]; /* +0x0: wrestler codes: the low 12 bits an id, or a code with bit 15 set (func_800EC554_ovl1) */
    u16 unk8;    /* +0x8 */
    u16 unkA;    /* +0xA: D_800FBE72; func_800EE640_ovl1 reads its low byte */
} EntrantChoice;
_Static_assert(sizeof(EntrantChoice) == 0xC, "EntrantChoice keeps the N64's 0xC bytes");
extern EntrantChoice D_800FBE68[];

/* One row of the table at +0x128 of D_800A9478 (0xC bytes; D_800A95A0 names the table), which func_800E39EC_ovl1
 * fills with two wrestlers' rows (func_8000AE38) and their picks. */
typedef struct MatchSlot {
    s16 unk0;    /* +0x00 */
    u8 unk2;     /* +0x02 */
    u8 unk3;     /* +0x03 */
    u8 unk4[8];  /* +0x04 */
} MatchSlot;

/* The record of overlay 1's match settings at D_800A9478 (in the main program's zeroed memory, 0x448 bytes up to
 * D_800A98C0, of which this type covers the first 0x2A8; overlay 3 reaches +0x380 and +0x390), which
 * the menus and the run fill and the opening reads. Files declare it with views of their own (S800A9478), whose fields
 * are named by their N64 offset as here; a file that reaches it through this type declares
 * `extern MatchRules D_800A9478;` in a PC block. The N64 code also names several of its fields on their own
 * (D_800A957C is +0x104); on the PC those are macros through this record. */
typedef struct MatchRules {
    u8 unk0[0x100];          /* +0x000 */
    s8 unk100;               /* +0x100: D_800A9578 */
    u8 unk101;               /* +0x101 */
    u8 unk102[2];            /* +0x102 */
    s32 unk104;              /* +0x104: D_800A957C; the rule flags (func_800EE640_ovl1 sets them) */
    s16 unk108;              /* +0x108: D_800A9580 (every reader loads it signed, lh) */
    s16 unk10A;              /* +0x10A */
    u8 unk10C[6];            /* +0x10C */
    s16 unk112;              /* +0x112: D_800A958A */
    s16 unk114;              /* +0x114: D_800A958C */
    s16 unk116;              /* +0x116: D_800A958E */
    s16 unk118;              /* +0x118: D_800A9590 */
    u8 unk11A[0xA];          /* +0x11A */
    s32 chosenRow;           /* +0x124: N64: the address of a 0x38-byte row, of D_800A9990 or of overlay 3's
                              * D_8015B828 (func_80110FD0_ovl3), whose name func_8013DC74_ovl3 hands out (+0x26).
                              * PC: which row, as a number (MATCH_ROW_MAIN, MATCH_ROW_OVL3), so that the record keeps
                              * its N64 layout for overlay 4's views. */
    MatchSlot unk128[32];    /* +0x128: D_800A95A0 */
} MatchRules;
_Static_assert(sizeof(MatchRules) == 0x2A8, "MatchRules keeps the N64's 0x2A8 bytes");
_Static_assert(offsetof(MatchRules, chosenRow) == 0x124, "MatchRules.chosenRow keeps the N64's offset");
/* MatchRules.chosenRow on the PC: MATCH_ROW_MAIN + n stands for &D_800A9990[n] (the main program's Stable rows, n 0 to
 * 11), MATCH_ROW_OVL3 + n for &D_8015B828[n] (overlay 3's rows of the same 0x38 bytes). */
#define MATCH_ROW_MAIN 0
#define MATCH_ROW_OVL3 0x100

/* ---- Overlay 2, up to 0x80110398: its entries and scene screens (src/ovl2) ---- */
/* Overlay 2's three entries, which overlay 1 calls at the second slot's addresses 0x80106760, 0x8010677C and
 * 0x80106798 while overlay 2 is the one loaded there (port.h, port_loaded_overlay). func_80106760_ovl2 sets the
 * opening's screens up and func_80106798_ovl2 runs one frame of them. On the N64 func_80106798_ovl2 is void and leaves
 * the frame's result in v0 (-1 when the screen is over, else 0), which func_800DAAE8_ovl1 reads; its PC definition
 * returns it. */
void func_80106760_ovl2(void);
void func_8010677C_ovl2(void);
s32 func_80106798_ovl2(void); /* PC definition */

/* func_8010CC38_ovl2: the text with the id given, from the sheet of texts that func_8010CCC8_ovl2 loaded; overlay 1's
 * func_800EF760_ovl1 calls it too. */
u8 *func_8010CC38_ovl2(s32 id);

/* The 0x36 bytes that overlay 1's func_800E430C_ovl1 fills from the save image (func_8010AEE4_ovl2 hands it
 * D_80133BE8): two texts of 0x16 bytes at +0x00 and +0x16 (func_80008468 fills each from 0x14 bytes of the image),
 * which func_8010B298_ovl2 draws, then three bytes at +0x2C to +0x2E, of which func_8010B298_ovl2 passes the first to
 * func_8000BBF0 (inferred: a wrestler whose name it draws). The N64 code names the second text D_80133BFE and the byte
 * at +0x2C D_80133C14; on the PC those are places in this array (docs/port.md, "Names inside other objects"). */
extern u8 D_80133BE8[0x36];

/* func_801089B4_ovl2: the record that func_8000A830 finds for the numbers at D_800A4038[index] and
 * D_800A8958[index] (inferred: a wrestler and a costume). Its callers func_8010B130_ovl2 and func_8010B778_ovl2 hand
 * it to func_800DD5A4_ovl1 as a text. The N64 function is void and leaves that address in v0. */
u8 *func_801089B4_ovl2(s32 index); /* PC definition */

/* One point of a path of overlay 2 (8 bytes, inferred: a path that a wrestler walks in the opening). D_8012E038 holds
 * the paths' addresses; func_8010EF5C_ovl2 finds a point by path and number, and func_8010EFC4_ovl2,
 * func_8010EF7C_ovl2 and func_8010EFA0_ovl2 read it. */
typedef struct PathPoint {
    s16 x;     /* N64 +0x00: func_8010F0A4_ovl2 takes the angle and distance on the ground from x and z */
    s16 z;     /* +0x02 */
    u16 flags; /* +0x04: bits 0-3 a count (func_8010EF7C_ovl2; inferred), bits 4-7 (func_8010EFA0_ovl2; bit 4: the
                * point's height is -400 instead of 0), bits 6-11 (func_8010EFC4_ovl2; bits 8-11 an angle, inferred) */
    u16 unk6;  /* +0x06 */
} PathPoint;
_Static_assert(sizeof(PathPoint) == 8, "PathPoint keeps the N64's 8 bytes");
PathPoint *func_8010EF5C_ovl2(s32 path, s32 point); /* PC definition */

/* Overlay 2's three scene nodes, port.h's SceneNode (0xE0 bytes apart on the N64): func_80106FF0_ovl2 links them as
 * siblings under overlay 1's node D_80105900, and func_801075DC_ovl2 and func_80107964_ovl2 write display lists for
 * them each frame (the files name each node's dl and local fields D_801338F0, D_801338FC and so on). */
extern SceneNode D_801338E0;
extern SceneNode D_801339C0;
extern SceneNode D_80133AA0;

/* Names that overlay 3 uses for memory of its own at the same addresses (pc_rules.md 3.9): overlay 2's files say
 * D_80148494 and D_80147F60, and on the PC mean these. Both addresses lie inside overlay 2's own picture cache
 * D_80146DC0 (three buffers of 0x1830 bytes from 0x80146DC0 to 0x8014B650, which func_80110698_ovl2 loads pictures
 * into), so for overlay 2 they are places inside its first buffer, u16 tables in whatever picture it holds: on the PC
 * macros into the cache (pc_rules.md 3.8), which is one object of its whole size. */
extern u8 D_80146DC0[3][0x1830];
#define D_80147F60_ovl2 ((u16 *)&D_80146DC0[0][0x11A0])
#define D_80148494_ovl2 ((u16 *)&D_80146DC0[0][0x16D4])

/* Variables of the main program's and overlay 1's memory that overlay 2's files use, each declared once with its whole
 * size. The N64 code also names places inside them by their own addresses (D_8010643C for entry 1 of D_80106438, and
 * so on); on the PC two names would be two variables, so each file that uses such a name makes it a macro for the
 * entry (pc_rules.md 3.8), and its own declaration stands behind a guard. */

/* A list of bytes ended by 0xFF, 12 bytes up to D_800A9350 (inferred: screens still to show, one after the other):
 * func_801068F8_ovl2 starts it with one entry, func_8010B454_ovl2 drops the first entry each time it is done, and
 * overlay 3's func_8013B24C_ovl3 writes it too. The N64 code names its second byte D_800A9345. */
extern u8 D_800A9344[12];

/* The alpha of the last frame's picture, which func_800DE1E0_ovl1 draws over the screen while this is not 0:
 * func_80108954_ovl2 sets it to 0xFF and func_80108910_ovl2 lowers it each frame. func_800DE1E0_ovl1 reads its last
 * byte on the N64 (D_800F295F), which is its low 8 bits. */
extern s32 D_800F295C;

/* The picture shows of overlay 1's data (inferred: pictures that follow one another, fading), the 58 rows of D_800F50CC
 * (12 bytes each on the N64; row 0 has no frames): func_8010C998_ovl2 starts show number 1 to 0x39 and steps through
 * its frames. Overlay 3 reads the text id at +0x06 (func_80127880_ovl3), overlay 5 the frames (func_8011E488_ovl5). */
typedef struct PictureShow {
    s16 *frames; /* N64 +0x00: pairs of a picture's id and its time (flag 0x8000: fade into the next); a negative id
                  * ends them, and the number after it is the frame to go back to */
    u16 unk4;    /* +0x04 */
    u16 unk6;    /* +0x06: a text's id (func_80127880_ovl3) */
    s32 unk8;    /* +0x08 */
} PictureShow;
_Static_assert(sizeof(PictureShow) == 0x10, "PictureShow's PC layout");
extern PictureShow D_800F50CC[58];

/* Words of overlay 1's memory for the four wrestlers of overlay 2's screens, one entry each; overlay 2's code indexes
 * them by the wrestler's number, 0 to 3. */
extern s32 D_801064B0[4]; /* the wrestler (an id, as in D_800A4038), or a negative number for none
                           * (func_80108970_ovl2, func_8010DB64_ovl2) */
extern s32 D_80106660[4]; /* bits 0 and 1 the wrestler's costume (as in D_800A8958), with flags above them
                           * (func_80108970_ovl2, func_8010DB64_ovl2) */
extern s32 D_80106438[4]; /* the place each starts at, -1 for none (func_80109B84_ovl2, func_80110200_ovl2) */
extern s32 D_80106450[4]; /* the path each walks, with the flags 0x400 and 0x800 (func_8010F794_ovl2) */
extern s32 D_801056A8[4]; /* the point each has reached on its path (func_8010F0A4_ovl2) */
extern s32 D_80106620[4]; /* each one's step in its walk (func_8010F794_ovl2, func_8010FD18_ovl2) */
extern s32 D_80106688[4]; /* a number for each that func_8010CE9C_ovl2 is given (func_80108FF4_ovl2,
                           * func_8010D29C_ovl2; inferred: what it shows) */

/* The sheets of overlay 2's texts, the 8 rows of D_80125CC4: each holds the texts whose ids lie between firstId and
 * lastId, in the resource resourceId. func_8010CC38_ovl2 finds a text's row, and gives the text when that sheet is the
 * one func_8010CCC8_ovl2 loaded last. The N64 code names the resource id of row 0 D_80125CC8 as well. */
typedef struct TextSheet {
    u16 firstId;    /* N64 +0x00 */
    u16 lastId;     /* +0x02 */
    u16 resourceId; /* +0x04 */
} TextSheet;
_Static_assert(sizeof(TextSheet) == 6, "TextSheet keeps the N64's 6 bytes");
extern TextSheet D_80125CC4[8];

/* The actions of the wrestlers in overlay 2's screens (inferred), the 61 rows of D_8012588C, up to D_80125980; a
 * wrestler's action number (D_8015CCCC) picks one. The N64 code names unk2 of row 0 D_8012588E as well, and reads that
 * field through it for every row. */
typedef struct WrestlerAction {
    u16 unk0; /* N64 +0x00: func_8010DB64_ovl2 copies it into D_80104CD8 */
    u16 unk2; /* +0x02: flags: 0x700 (func_8010D29C_ovl2), 0x800 (func_8010DF98_ovl2), bits 12 and 13
               * (func_8010D97C_ovl2), 0x8000 (func_8010D9A4_ovl2), bits 0 to 5 (func_8010DB64_ovl2) */
} WrestlerAction;
_Static_assert(sizeof(WrestlerAction) == 4, "WrestlerAction keeps the N64's 4 bytes");
extern WrestlerAction D_8012588C[61];

/* The four wrestlers of a versus screen of overlay 2 (func_8010E648_ovl2 fills them, func_8010DB64_ovl2 copies them
 * into D_801064B0 and D_80106660): their ids, and their costumes with flags. The N64 code names entries 1 to 3 of
 * D_80133C8E D_80133C90, D_80133C92 and D_80133C94 as well. */
extern s16 D_80133C8E[4];
extern s16 D_80133C96[4];

/* The colour of the light of the opening's scene: entries 0 to 2 red, green and blue (func_8011E274_ovl2 moves them
 * towards a colour; func_800DE424_ovl1 and func_8011B738_ovl2 draw with them), and entry 3 how far the three lie above
 * 0x80 together (func_8011E028_ovl2). */
extern s16 D_801056D4[4];

/* ---- Overlay 2, from 0x80110398 to its end (src/ovl2) ---- */
/* Overlay 2's pictures: func_80110820_ovl2 gives the bytes of a picture resource by its id, from one of overlay 2's
 * two small caches (func_80110698_ovl2) or from overlay 1's cache; func_801108A8_ovl2 also finds its texels and its
 * palette (func_800E0660_ovl1). */
void *func_80110820_ovl2(s32 id);
MenuPicture *func_801108A8_ovl2(s32 id, u8 **texels, u16 **palette); /* PC definition; NULL when there is none */
/* func_801108F8_ovl2 and func_80110CE8_ovl2 write the commands that load a picture's palette and texels (by its id),
 * the second with the texture's clamp and mask values; each returns the picture, or NULL when there is none. */
MenuPicture *func_801108F8_ovl2(Gfx **gfx, s32 id);
MenuPicture *func_80110CE8_ovl2(Gfx **gfx, s32 id, s32 cms, s32 cmt, s32 masks, s32 maskt);

/* Functions that other overlays' code calls. Each takes one parameter, which their N64 callers do not pass but leave
 * in a0 from their own callers: func_800DEC64_ovl1 passes on func_800DAAE8_ovl1's frame counter D_800F2950 to
 * func_8011E028_ovl2, func_800DEC8C_ovl1 the result of func_800DA3F4_ovl1 to func_8011E404_ovl2, and
 * func_80106AB0_ovl2 calls func_8011AFE8_ovl2 with D_800A872C in a0. */
void func_8011AFE8_ovl2(s32 arg0);
void func_8011E028_ovl2(s32 arg0);
void func_8011E404_ovl2(s32 arg0);

/* Display lists in overlay 2's data that overlay 2's drawing code calls (command 0xDE); overlay 1's lists that it calls
 * too are declared in overlay 1's section above. The N64 code names each by its physical address (D_12E248 for the
 * list at 0x8012E248, and so on), which the PC build does not link; the PC code names it by its own address. The port
 * gives each list its commands as port.h's 16-byte Gfx, with the addresses inside them (vertices, textures, other
 * lists) as PC pointers. Each count is the list's commands up to and including its end (0xDF). */
extern Gfx D_8012E248[12];
extern Gfx D_8012E2A8[11];
extern Gfx D_8012E300[12];
extern Gfx D_8012E360[4];
extern Gfx D_8012E3A0[12];
extern Gfx D_801312F0[4];
extern Gfx D_80131218[1];
extern Gfx D_80131360[3];
extern Gfx D_80131398[14];
/* The list that func_80107D84_ovl2 and func_80108038_ovl2 call for each name plate and picture piece (by its own
 * address, D_80125150): a G_VTX of the 12 vertices at 0x80124FF0, then G_MODIFYVTX for each of them. A second list
 * follows it in the data (0x801251C0 to 0x80125280), which no code or table names. */
extern Gfx D_80125150[14];
/* A palette of 16 colours in overlay 2's data (RGBA16, in the N64's byte order, as LibUltraShip reads palettes), which
 * func_80116F40_ovl2 loads by its physical address D_12ECAC. */
extern u16 D_8012ECAC[16];

/* Tables of the addresses of texts in overlay 2's data, which the port fills with the texts' PC addresses: D_8012E450
 * (7 texts, func_801111C0_ovl2) and D_8012ED20 (15 texts, func_80116F40_ovl2). func_801159AC_ovl2 names entries 7, 8
 * and 9 of D_8012ED20 by their own addresses, D_8012ED3C, D_8012ED40 and D_8012ED44. */
extern char *D_8012E450[7];
extern char *D_8012ED20[15];

/* The scenes of overlay 2's opening (inferred), the rows of D_8013046C (0x1C bytes each on the N64; D_8016CDB8 points
 * at the current one). The four words at +0x0C, one for each of the four wrestlers, each hold 0 (no part), a number
 * below 0x80000000 (bits 0 to 11 and 12 to 13 are read as two codes), or the address of the wrestler's script, rows of
 * 0x14 bytes. func_8011A918_ovl2 copies them into the four records of D_8014B6B8 (+0x00), which func_8011A980_ovl2
 * and func_80117DA8_ovl2 read. The N64 tells an address by its sign. On the PC such a word is as wide as a pointer: a
 * number stays below 0x80000000, and the port puts the script's PC address there (0x100000000 or more, as for
 * MenuKey), so scene_word_is_address asks instead. */
static inline int scene_word_is_address(uptr word) {
    return word >= 0x80000000u;
}
/* SceneRow: a row of D_8013046C, 0x1C bytes on the N64 and 0x30 on the PC, where the four words at +0x0C are as wide
 * as a pointer. Files that step through the rows, or from D_8016CDB8 to the next row, use it on the PC. */
typedef struct SceneRow {
    u8 unk0;      /* N64 +0x00: the scene's kind (func_801190D4_ovl2, func_80118F74_ovl2) */
    s8 unk1;      /* +0x01 */
    u16 unk2;     /* +0x02: flags */
    u16 unk4;     /* +0x04: a length; 0: none (func_8011A428_ovl2) */
    u16 unk6;     /* +0x06 */
    s16 unk8;     /* +0x08 */
    s16 unkA;     /* +0x0A */
    uptr unkC[4]; /* +0x0C: for each wrestler 0, a number below 0x80000000 or his script's address (above) */
} SceneRow;
_Static_assert(sizeof(SceneRow) == 0x30, "SceneRow's PC layout");

/* Overlay 2's scene records. Each begins with a scene node (port.h's SceneNode), which overlay 2 hands to the main
 * program's func_800015B4 and func_80002268, and goes on with fields of overlay 2's own. On the PC the node takes
 * 0xF8 bytes, so every field after it moves; the comments give the N64 offsets. */

/* What a ScenePicture shows (inferred: the start of a row of the tables that D_80130360 points to), as the code reads
 * it. */
typedef struct ScenePictureInfo {
    u16 unk0; /* N64 +0x00: the picture's resource id, or with flag 0x1000 the index of a text in D_8012ED20 */
    u16 unk2; /* +0x02: its width */
    u16 unk4; /* +0x04: its height */
    u16 unk6; /* +0x06: the width it is drawn at */
    u16 unk8; /* +0x08: the height it is drawn at */
    u16 unkA; /* +0x0A: flags; bits 0 to 4 pick an effect (func_80116394_ovl2) */
    s16 unkC; /* +0x0C: x */
    s16 unkE; /* +0x0E: y */
} ScenePictureInfo;
_Static_assert(sizeof(ScenePictureInfo) == 0x10, "ScenePictureInfo keeps the N64's 16 bytes");

/* The four pictures of a scene, D_8015C908 (0xF0 bytes each on the N64): func_8011A714_ovl2 makes them children of a
 * node, func_8011ACBC_ovl2 gives them their ScenePictureInfo, func_801190D4_ovl2 moves them frame by frame, and
 * func_80116F40_ovl2 builds each one's display list, through the picture drawers of overlay 2 (func_801111C0_ovl2 to
 * func_801159AC_ovl2, func_80111650_ovl2 and others), which reach the picture through this type. Each field has the
 * width and sign that the N64 code reads it with: every read of +0xE4 and +0xEA in the picture code (the drawers,
 * func_80116394_ovl2, func_80116F40_ovl2) is unsigned (lhu), so those two are u16; +0xE6 and +0xEC are read signed
 * (lh) where the sign matters, and the two files whose own views have them unsigned (func_801111C0_ovl2,
 * func_80112B40_ovl2) keep only bits that the sign does not change. */
typedef struct ScenePicture {
    SceneNode node;          /* N64 +0x00 */
    ScenePictureInfo *unkDC; /* +0xDC: NULL: nothing is drawn */
    s16 unkE0;               /* +0xE0: x */
    s16 unkE2;               /* +0xE2: y */
    u16 unkE4;               /* +0xE4: the scale, 0x100 for 1 */
    s16 unkE6;               /* +0xE6: a step (inferred); bits 12 to 14 pick a text in func_801111C0_ovl2 */
    u8 unkE8;                /* +0xE8: flags; 0x10 and 0x20 make it drawn */
    u8 unkE9;                /* +0xE9: its depth (inferred) */
    u16 unkEA;               /* +0xEA: its alpha */
    s16 unkEC;               /* +0xEC */
    s16 unkEE;               /* +0xEE: an angle */
} ScenePicture;
_Static_assert(sizeof(ScenePicture) == 0x110, "ScenePicture's PC layout");
extern ScenePicture D_8015C908[4];

/* The 32 quads of D_8014B730 (0x178 bytes each on the N64): func_8011B224_ovl2 makes them children of a node,
 * func_8011B6A8_ovl2 starts one, func_8011B83C_ovl2 moves them and func_8011BC40_ovl2 places them. Each has two
 * display lists of its own, of which func_8011B83C_ovl2 fills the one for this frame (D_80132DC0, which
 * func_8011E028_ovl2 flips every frame): set the colour, load four vertices of D_801525C0, call the list D_801312F0. */
typedef struct SceneQuad {
    SceneNode node;    /* N64 +0x000; +0x0DC to +0x0DF are not used */
    Gfx unkE0[2][8];   /* +0x0E0: the two display lists */
    s16 unk160;        /* +0x160: negative: the quad is free */
    s16 unk162;        /* +0x162 */
    s16 unk164;        /* +0x164 */
    s16 unk166;        /* +0x166 */
    s16 unk168;        /* +0x168 */
    s16 unk16A;        /* +0x16A */
    s16 unk16C;        /* +0x16C */
    s16 unk16E;        /* +0x16E */
    s16 unk170;        /* +0x170 */
    s16 unk172;        /* +0x172 */
    f32 unk174;        /* +0x174: a scale (two files write it as the s32 0) */
} SceneQuad;
_Static_assert(sizeof(SceneQuad) == 0x210, "SceneQuad's PC layout");
extern SceneQuad D_8014B730[32];

/* The shapes that overlay 2's scene models are drawn with, the 12 rows of D_801318A0 (16 bytes each on the N64; row 0
 * is empty, and the N64 code names rows 3, 4, 5, 9, 10 and 11 by their own addresses as well): func_8011C274_ovl2 calls
 * the shape's display list, loads its vertices and, through func_8011C03C_ovl2, the picture of the frame. The field
 * names from +0x0A on are those of the files that read them. */
typedef struct SceneModelShape {
    Gfx *dl;      /* N64 +0x00: a display list that calls D_80131398 first */
    void *vtx;    /* +0x04: the shape's vertices, vtxCount of them (four in every row) */
    u16 vtxCount; /* +0x08 */
    u16 unkA;     /* +0x0A: the number of its first picture; func_8011C03C_ovl2 adds the frame to it */
    u8 unkC;      /* +0x0C: handed to func_8011BF68_ovl2 with the picture's number */
    u8 unkD;      /* +0x0D: the texture is 1 << unkD texels wide */
    u8 unkE;      /* +0x0E: and 1 << unkE texels high */
    u8 unkF;      /* +0x0F */
} SceneModelShape;
_Static_assert(sizeof(SceneModelShape) == 0x18, "SceneModelShape's PC layout");
extern SceneModelShape D_801318A0[12];
/* func_8011C274_ovl2 draws a shape at a frame; func_8011C03C_ovl2 loads the picture of its frame and returns 0 when
 * there is none; func_8011C3E4_ovl2 draws shape 4 at frames below 0x13 and shape 10 from there on. */
void func_8011C274_ovl2(Gfx **gfx, u32 frame, SceneModelShape *shape); /* PC definition */
s32 func_8011C03C_ovl2(Gfx **gfx, SceneModelShape *shape, s32 frame);
void func_8011C3E4_ovl2(Gfx **gfx, s32 frame);                        /* PC definition */

/* What a SceneModel shows: a 4-byte entry of a scene's list (func_8011D05C_ovl2). */
typedef struct SceneModelInfo {
    u8 unk0; /* N64 +0x00: the model, a row of D_801318A0; 0: none */
    u8 unk1; /* +0x01 */
    u8 unk2; /* +0x02: flags; bits 0 to 5 a kind of motion (func_8011D734_ovl2) */
    u8 unk3; /* +0x03 */
} SceneModelInfo;
_Static_assert(sizeof(SceneModelInfo) == 4, "SceneModelInfo keeps the N64's 4 bytes");

/* The 32 models of D_80150640 (0xF4 bytes each on the N64; overlay 2's own name for it is D_80150640_ovl2, because
 * overlay 5 uses the same address for a variable of its own): func_8011D4F8_ovl2 makes them children of the node
 * D_801055C0, func_8011D05C_ovl2 fills them from a scene's list, func_8011D734_ovl2 moves them and func_8011DAFC_ovl2
 * builds their display lists. */
typedef struct SceneModel {
    SceneModelInfo *unk0; /* N64 +0x00 */
    SceneModelShape *unk4; /* +0x04: the model's row of D_801318A0 */
    SceneNode node;       /* +0x08 */
    s16 unkE4;            /* +0xE4: x */
    s16 unkE6;            /* +0xE6: y */
    s16 unkE8;            /* +0xE8: z */
    s16 unkEA;            /* +0xEA */
    s16 unkEC;            /* +0xEC: a frame counter; -1: stopped */
    s8 unkEE;             /* +0xEE: 1: not drawn */
    u8 unkEF;             /* +0xEF: the colour func_8011CDE4_ovl2 picks by default (read unsigned, lbu) */
    u8 unkF0;             /* +0xF0 to +0xF3: the colour func_8011CF50_ovl2 draws with (func_8011CDE4_ovl2) */
    u8 unkF1;             /* +0xF1 */
    u8 unkF2;             /* +0xF2 */
    u8 unkF3;             /* +0xF3 */
} SceneModel;
_Static_assert(sizeof(SceneModel) == 0x118, "SceneModel's PC layout");
extern SceneModel D_80150640_ovl2[32];

/* The cursor of overlay 2's display-list buffer for the models (D_8014E640, two buffers of 0x1000 bytes, one for each
 * frame), which func_8011E028_ovl2 sets and func_8011DAFC_ovl2 hands to func_8011CF50_ovl2. */
extern Gfx *D_8014E638;
/* The buffer itself: two of 0x200 commands, 0x1000 bytes each on the N64; on the PC port.h's commands take 16 bytes,
 * so the buffer is twice as large and the models' lists do not run into D_80150640_ovl2 after it. */
extern Gfx D_8014E640[2][0x200];

/* func_8011B224_ovl2 makes the 32 quads of D_8014B730 children of the node parent (func_8011D640_ovl2 passes
 * D_801055C0); func_8011A714_ovl2 makes the four pictures of D_8015C908 children of parent and returns the first
 * one's node (func_80106FF0_ovl2 passes its own parent). The N64 versions take the parent in an s32. */
void func_8011B224_ovl2(SceneNode *parent); /* PC definition */
/* func_8011D2F8_ovl2 fills the models of D_80150640_ovl2 for a scene (inferred; -1 in arg0 stops them); overlay 2's
 * files of both parts call it. Its definition takes three s32s, where func_8011ABC8_ovl2's own declaration has an
 * s16 first. */
void func_8011D2F8_ovl2(s32 arg0, s32 arg1, s32 arg2);
SceneNode *func_8011A714_ovl2(SceneNode *parent); /* PC definition */

/* The names that scroll on the title screen (inferred), each ended by a 0: 0x14C bytes, up to the palette D_8012ECAC.
 * func_80111F74_ovl2 reads them; the N64 code names them from their second byte, D_8012EB61. */
extern u8 D_8012EB60[0x14C];

/* Overlay 2's cache of small pictures (16 of 0x800 bytes, D_80152750): func_8011BE78_ovl2 gives the bytes of a
 * picture by its id, loading it into the entry used longest ago; func_8011BF34_ovl2 also knows resource 0xF7, which
 * func_8011B190_ovl2 loads once into D_8015A750 and points D_80152700 at; func_8011BF68_ovl2 finds the picture of a
 * model's frame: a resource that holds several, of which func_800DF938_ovl1 gives the one asked for. */
u8 *func_8011BE78_ovl2(s32 id);
u8 *func_8011BF34_ovl2(s32 id);                 /* PC definition */
u8 *func_8011BF68_ovl2(s32 frame, s32 arg1);    /* PC definition */
extern u8 *D_80152700;

/* ---- Overlay 3, the menus: functions 0x80106760 to 0x80110254 (src/ovl3; wave C1 group 1) ---- */
/* Overlay 3's three entries, which overlay 1 calls at the second slot's addresses 0x80106760, 0x8010677C and
 * 0x80106798 while overlay 3 is the one loaded there (port.h, port_loaded_overlay): func_80106760_ovl3 sets the menus
 * up (func_80108B10_ovl3), func_8010677C_ovl3 frees their memory (func_80108BB0_ovl3) and func_80106798_ovl3 runs one
 * frame of them (func_80108C54_ovl3). On the N64 func_80106798_ovl3 is void and leaves the frame's result in v0 (-1
 * when the menus are over, else 0), which func_800DAAE8_ovl1 reads; its PC definition returns it. */
void func_80106760_ovl3(void);
void func_8010677C_ovl3(void);
s32 func_80106798_ovl3(void); /* PC definition */

/* Overlay 3's memory for drawing, which func_80108B10_ovl3 allocates and func_80108BB0_ovl3 frees: two display lists
 * of MENU_DL_COMMANDS commands each at D_8015562C, used in turn (D_80155634 says which one this frame fills, and the
 * cursor D_80155630 starts at its first command), and two blocks of 0x5000 bytes at D_80155638 for each frame's
 * vertices (D_80158328 starts in the one of this frame). A vertex is 16 bytes on both machines, a command 8 bytes on
 * the N64 and 16 on the PC (port.h's Gfx), so the lists are counted in commands. */
#define MENU_DL_COMMANDS 0x1200 /* commands in each list: 0x9000 bytes of 8-byte commands on the N64 */
extern Gfx *D_8015562C;
extern u8 *D_80155638;

/* func_801091F0_ovl3: the game mode, the s8 at +0x100 of the match settings D_800A9478 (MatchRules' unk100, which
 * the N64 code also names D_800A9578). Files of every group of overlay 3 call it, most through a declaration that
 * returns s32: the N64 function loads the byte signed (lb), so the PC's s8 widens to the same number. */
s8 func_801091F0_ovl3(void);

/* Readers of the table of match slots at +0x128 of D_800A9478 (MatchRules' unk128, rows of 0xC bytes: MatchSlot).
 * func_8010AD10_ovl3 gives row index's byte +0x03, func_8010AD2C_ovl3 the same byte of row n, or of row 2n when bit 1
 * of the rule flags (+0x104) is set (inferred: a team match, two rows a team). Both load it unsigned (lbu). */
u8 func_8010AD10_ovl3(s32 index);
u8 func_8010AD2C_ovl3(s32 n);

/* The texts of a wrestler (inferred: his names), as the main program's func_8000A830 and func_8000A888 find them for
 * a wrestler and a costume: func_8010AC98_ovl3 and func_8010ACD4_ovl3 for match slot index, func_8010AE4C_ovl3 and
 * func_8010AE88_ovl3 for entrant index (D_800A4038[index] and D_800A8958[index]). func_8010AD64_ovl3 gives
 * func_8010AC98_ovl3's text of slot index, or, when bit 1 of the rule flags is set, the two texts of func_8010ACD4_ovl3
 * for slots 2 index and 2 index + 1 joined by func_8011298C_ovl3 (inferred: a team's name). On the N64 all five are
 * void and leave the text's address in v0, where their callers read it; their PC definitions return it. */
u8 *func_8010AC98_ovl3(s32 index); /* PC definition */
u8 *func_8010ACD4_ovl3(s32 index); /* PC definition */
u8 *func_8010AD64_ovl3(s32 index); /* PC definition */
u8 *func_8010AE4C_ovl3(s32 index); /* PC definition */
u8 *func_8010AE88_ovl3(s32 index); /* PC definition */

/* func_8010B254_ovl3 empties slot (0 to 3) of the four wrestlers on screen (D_801064B0[slot] = -1; overlay 2's section
 * above declares D_801064B0) and then, when level is 6 or more and D_801056E0 is not -1, puts wrestler there, with
 * costumeFlags (the costume in the low two bits) in D_80106660[slot]. It returns level, or 6 when it filled the slot.
 * Every caller passes 6 (what level stands for is not known). func_8010B428_ovl3 puts match
 * slot index's wrestler and costume there, func_8010B468_ovl3 entrant index's (D_800A4038, D_800A8958), each with
 * flags ORed into the costume. On the N64 those two take three parameters and pass their caller's a3 on as level
 * unchanged; their PC definitions take level. (They also leave func_8010B254_ovl3's result in v0, which no caller
 * reads.) */
s32 func_8010B254_ovl3(s32 slot, s32 wrestler, s32 costumeFlags, s32 level);
void func_8010B428_ovl3(s32 slot, s32 index, s32 flags, s32 level); /* PC definition */
void func_8010B468_ovl3(s32 slot, s32 index, s32 flags, s32 level); /* PC definition */

/* func_8010F0A8_ovl3 turns what a menu entry chose (next: a screen below 0x2B, or a code 0x200 or 0x400 and up) into
 * the screen to go to: a code 0x4xx runs func_8010DAF8_ovl3 for menu and entry until it gives no 0x4xx code.
 * menu is a menu record of D_80158360 (0x138 bytes on the N64) and entry one of its entries (0x88 bytes); the N64
 * keeps both addresses in s32 parameters. They are void * here because each file of overlay 3 has a view of its own of
 * both records (wave C2 gives them their PC types). */
s32 func_8010F0A8_ovl3(s32 next, void *menu, void *entry); /* PC definition */

/* The menus' screens and their entries (wave C2, group A). D_80158360 holds the 0x2B screens, 0x138 bytes each on the
 * N64; func_801067B4_ovl3 sets each up from its definition in D_8014DFC8 and gives it its entries, taken in turn from
 * the heap block D_80155624 (0x200 entries, 0x88 bytes each on the N64). An entry that is drawn gets a draw node from
 * the heap block D_80155628 (0x60 nodes, 0x128 bytes each on the N64; func_80108664_ovl3 finds a free one). The N64
 * code also names many places inside D_80158360 on their own (D_80158364 is +0x4 of screen 0, D_801583B8 its node,
 * D_80158F90 screen 10, D_801595B2 +0xA of screen 15, ...): on the PC each is a macro through D_80158360 (pc_rules
 * 3.8), for example `#define D_801595B2 (D_80158360[15].unkA)`. Fields keep the names unkXX of the files' own views
 * (what they stand for is inferred); each comment gives the N64 offset. */
typedef struct MenuVertex {
    s16 x;       /* N64 +0x0 */
    s16 y;       /* +0x2 */
    s16 z;       /* +0x4 */
    u16 flag;    /* +0x6 */
    s16 s;       /* +0x8 */
    s16 t;       /* +0xA */
    u8 rgba[4];  /* +0xC */
} MenuVertex;
_Static_assert(sizeof(MenuVertex) == 0x10, "MenuVertex keeps the N64's 16 bytes");

/* The definition of an entry, in overlay 3's data (D_8014DFC8's lists): 0x16 bytes, no address. */
typedef struct MenuEntryDef {
    s16 unk0;    /* N64 +0x00: x */
    s16 unk2;    /* +0x02: y */
    u16 unk4;    /* +0x04 */
    u8 unk6[4];  /* +0x06 */
    u16 unkA;    /* +0x0A */
    u16 unkC;    /* +0x0C */
    u8 unkE;     /* +0x0E: a row of D_8014BA98 */
    u8 unkF;     /* +0x0F: flags */
    s16 unk10;   /* +0x10: another entry of the same screen, -1 for none */
    s16 unk12;   /* +0x12: the entry's code (func_8010F0A8_ovl3) */
    u16 unk14;   /* +0x14: flags; func_801067B4_ovl3 reads its low byte (the N64's byte +0x15) */
} MenuEntryDef;
_Static_assert(sizeof(MenuEntryDef) == 0x16, "MenuEntryDef keeps the N64's 0x16 bytes");

/* The definition of a screen: D_8014DFC8's 0x2B rows. */
typedef struct MenuScreenDef {
    MenuEntryDef *unk0; /* N64 +0x0: the definitions of its entries */
    u8 unk4;            /* +0x4: how many entries */
} MenuScreenDef;
_Static_assert(sizeof(MenuScreenDef) == 0x10, "MenuScreenDef's PC layout (8 bytes on the N64)");

/* A row of D_8014BA98 (12 bytes on the N64), the look of an entry (its +0x68). */
typedef struct MenuEntryStyle {
    Gfx *unk0;          /* N64 +0x0: a display list called after the entry, or NULL */
    struct MenuPoint *unk4; /* +0x4: the entry's box: a list of points (MenuPoint, below) */
    u16 unk8;           /* +0x8: how many points (func_8010869C_ovl3) */
    s16 unkA;           /* +0xA */
} MenuEntryStyle;
_Static_assert(sizeof(MenuEntryStyle) == 0x18, "MenuEntryStyle's PC layout (12 bytes on the N64)");

struct MenuDrawNode;

/* An entry of a screen: 0x88 bytes on the N64, 0xA0 on the PC (its four addresses take 8 bytes each). */
typedef struct MenuEntry {
    u8 unk0[0x40];               /* N64 +0x00: no file reads it */
    f32 unk40;                   /* +0x40: x */
    f32 unk44;                   /* +0x44: y */
    s16 unk48;                   /* +0x48 */
    u16 unk4A;                   /* +0x4A: flags */
    s8 unk4C;                    /* +0x4C */
    s8 unk4D;                    /* +0x4D */
    s8 unk4E;                    /* +0x4E */
    s8 unk4F;                    /* +0x4F */
    s16 unk50;                   /* +0x50 */
    s16 unk52;                   /* +0x52 */
    s16 unk54;                   /* +0x54 */
    u8 unk56;                    /* +0x56 */
    u8 unk57;                    /* +0x57 */
    u8 unk58;                    /* +0x58 */
    s8 unk59;                    /* +0x59: func_801079B4_ovl3 reads it signed */
    s16 unk5A;                   /* +0x5A */
    s16 unk5C;                   /* +0x5C */
    s16 unk5E;                   /* +0x5E; the N64 loads +0x5A to +0x5E signed (lh), but for a few readers */
    u16 unk60;                   /* +0x60 */
    u16 unk62;                   /* +0x62 */
    MenuEntryDef *unk64;         /* +0x64: its definition; on the PC +0x68 */
    MenuEntryStyle *unk68;       /* +0x68: its look, a row of D_8014BA98; on the PC +0x70 */
    struct MenuDrawNode *unk6C;  /* +0x6C: its draw node, or NULL; on the PC +0x78 */
    struct MenuEntry *unk70;     /* +0x70: another entry of the screen, or NULL; on the PC +0x80 */
    union {
        struct {
            s16 unk74;           /* +0x74 */
            s16 unk76;           /* +0x76 */
            s16 unk78;           /* +0x78 */
            s16 unk7A;           /* +0x7A */
            s16 unk7C;           /* +0x7C */
        };
        struct {
            s16 pair74[2];       /* +0x74, +0x76: one number for each side i (func_801318E0_ovl3) */
            s16 pair78[2];       /* +0x78, +0x7A: the same */
        };
        u8 text74[0x14];         /* +0x74 to its end: some entries keep a text there */
    };
} MenuEntry;
_Static_assert(offsetof(MenuEntry, unk64) == 0x68 && offsetof(MenuEntry, unk74) == 0x88, "MenuEntry's PC layout");
_Static_assert(sizeof(MenuEntry) == 0xA0, "MenuEntry's PC size");
#define MENU_ENTRY_COUNT 0x200 /* entries in the block D_80155624: 0x11000 bytes on the N64 */

/* A draw node: a scene node (port.h's SceneNode) that draws an entry's box, with the box's four vertices. */
typedef struct MenuDrawNode {
    SceneNode node;              /* N64 +0x00 */
    s32 unkDC;                   /* +0xDC */
    MenuVertex unkE0[4];         /* +0xE0: the box's corners, which node.vtx points to */
    MenuEntry *unk120;           /* +0x120: the entry that uses it, NULL when it is free */
    s32 unk124;                  /* +0x124 */
} MenuDrawNode;
_Static_assert(offsetof(MenuDrawNode, unkE0) == 0xFC && offsetof(MenuDrawNode, unk120) == 0x140,
               "MenuDrawNode's PC layout");
#define MENU_DRAW_NODE_COUNT 0x60 /* draw nodes in the block D_80155628: 0x6F00 bytes on the N64 */

/* A screen: 0x138 bytes on the N64. */
typedef struct MenuScreen {
    MenuScreenDef *unk0;         /* N64 +0x00: its definition, a row of D_8014DFC8 */
    s16 unk4;                    /* +0x04: the chosen entry */
    s16 unk6;                    /* +0x06 */
    s16 unk8;                    /* +0x08 */
    u16 unkA;                    /* +0x0A */
    s16 unkC;                    /* +0x0C */
    s16 unkE;                    /* +0x0E */
    s16 unk10;                   /* +0x10 */
    s16 unk12;                   /* +0x12 */
    MenuEntry *unk14;            /* +0x14: its entries; on the PC +0x18 */
    u8 unk18[0x40];              /* +0x18: no overlay 3 file reads it */
    SceneNode unk58;             /* +0x58: its scene node */
    MenuDrawNode *unk134;        /* +0x134: the draw node of its first entry (func_801087B8_ovl3), or NULL */
} MenuScreen;
_Static_assert(offsetof(MenuScreen, unk14) == 0x18 && offsetof(MenuScreen, unk58) == 0x60, "MenuScreen's PC layout");
_Static_assert(sizeof(MenuScreen) == 0x160, "MenuScreen's PC size");
#define MENU_SCREEN_COUNT 0x2B
/* D_80158360 has overlay 3's mark (pc_rules 3.9): overlay 1's files, which are in every program, name places in it,
 * and where overlay 2 is loaded 0x80158360 is overlay 2's memory. Each overlay 3 file that names it says
 * #define D_80158360 D_80158360_ovl3 after its includes (decided 2026-12-22, as for overlay 3's other names). */
extern MenuScreen D_80158360_ovl3[MENU_SCREEN_COUNT];
extern MenuEntry *D_80155624;
extern MenuDrawNode *D_80155628;
extern MenuScreenDef D_8014DFC8[MENU_SCREEN_COUNT];
/* Six s8 of the menus' state (func_8010D874_ovl3 sets them up): the N64 code names its bytes +1 to +5 D_80158155 to
 * D_80158159 on their own; on the PC they are D_80158154[1] to D_80158154[5] (pc_rules 3.8), for example
 * `#define D_80158155 (D_80158154[1])`, or `(&D_80158154[5])` where a file indexes D_80158159. */
extern s8 D_80158154[6];
/* The back stack (C1 for_main.md): 0x40 entries, each a screen in the low byte and its chosen entry in the high byte;
 * func_8010B5D4_ovl3 pushes, func_8010B66C_ovl3 pops, D_8015832C counts. The N64 code also reads an entry's low byte
 * as the byte D_80158219 + 2n; the PC reads (u8)D_80158218[n]. */
#define MENU_BACK_STACK_COUNT 0x40
extern u16 D_80158218[MENU_BACK_STACK_COUNT];
/* Overlay 3's picture ids (16 bits each, up to D_80148044), which the menus hand to func_800E06D8_ovl1 and
 * func_800DC3C0_ovl1. The N64 code names some entries on their own: D_80147F62 is (&D_80147F60[1]), D_80147F76
 * D_80147F60[0xB], D_80147F78 D_80147F60[0xC], D_80147F7A D_80147F60[0xD], and D_80147F82 (&D_80147F60[0x11]), from
 * which func_80123588_ovl3 reads pairs (pc_rules 3.8). */
extern u16 D_80147F60[0x72];
/* Overlay 1's display list of one command (G_SPNOOP;the next object starts behind it) that a hidden draw node keeps
 * (func_801067B4_ovl3, func_80107498_ovl3, func_801087B8_ovl3 set it together with the node's hide bit 0x80). */
extern Gfx D_800F3930[1];

/* Two addresses where overlay 4 has variables of its own, which func_8010A19C_ovl3 reads when bit 0x200 of the rule
 * flags is set: it hands overlay 1's func_800E665C_ovl1 the u16 at 0x8016B920 + 2n and the s8 at 0x8015961C + 2n + 1
 * (n = D_8008FA60) as a wrestler and his costume (inferred). What the N64 finds there:
 * - 0x8015961C lies in overlay 3's zeroed data, at +0x74 of screen 15 of D_80158360, where the screen's scene node
 *   holds its local matrix (+0x1C of the node at +0x58): the byte read is a byte of a float, and the PC takes the same
 *   byte from the float (func_8010A19C_ovl3). Overlay 4 keeps D_8015961C there, four s16 beside its wrestlers (their
 *   costumes, inferred), so overlay 3's code looks written for overlay 4's memory (inferred).
 * - 0x8016B920 lies past overlay 3's memory (its zeroed data ends at 0x8015BA00, the overlay table's row D_80052DE8),
 *   where overlay 4 keeps D_8016B920, the four wrestlers of a match (s16 each; func_800E1980). Overlay 3 then reads
 *   what the last match left there, unless overlay 2 used that memory since (its buffer D_8015CDA0 covers it;
 *   inferred). For now the PC gives overlay 3 a variable of its own, D_8016B920_ovl3, that nothing writes (0); the
 *   file says #define D_8016B920 D_8016B920_ovl3 (pc_rules 3.9). n is below 4 as far as known (overlay 4's tables
 *   have four entries; inferred). */
extern u16 D_8016B920_ovl3[4];

/* ---- Overlay 3, the menus: functions 0x801104A0 to 0x80118070 (src/ovl3; wave C1 group 2) ---- */

/* The menus' texts that this part builds into the main program's text cache (func_80008184: 40 entries, each 0x50
 * bytes of text kept under a pair of numbers). Each returns the address of the cached text, or the empty text
 * D_801488B8 when there is none; other overlay 3 files pass the result on to overlay 1 as a text (menu_key_text). */
u8 *func_8011298C_ovl3(u8 *name, u8 *name2);  /* two names joined (inferred: a team's); kept under their addresses */
u8 *func_80112920_ovl3(u8 *dst, u8 *src, u8 *suffix); /* copies src, then suffix between two marks; returns the end */
u8 *func_80112FF4_ovl3(s32 id);               /* id's low byte as digits, after a letter for its high byte */
u8 *func_801131CC_ovl3(s32 id);               /* (id & 0xFF) + 1 as an English ordinal: "1st", "2nd", ... */
/* func_80113814_ovl3: six lines of text for kind (its low byte) and page, in D_80156770 (inferred: a menu's help box);
 * NULL when a line is missing. The N64 version returns the address in an s32. */
u8 *func_80113814_ovl3(s32 kind, s32 page);   /* PC definition */

/* Three scene nodes (port.h's SceneNode) in overlay 1's zeroed memory that only overlay 3 names: func_8011388C_ovl3
 * chains them under a parent node (inferred: the menus' backdrop), each drawing overlay 1's list D_800F36C8 with the
 * four vertices at 0x800F3688. */
extern SceneNode D_80105A38;
extern SceneNode D_80105820;
extern SceneNode D_80106530;
SceneNode *func_8011388C_ovl3(SceneNode *parent, SceneNode *next); /* PC definition; returns &D_80105A38 */

/* The address of a heap block that overlay 3 keeps at 0x80105A18 in overlay 1's zeroed memory: func_80111158_ovl3
 * (state 0x11) and func_80140D08_ovl3 free it with func_8000093C and set it to NULL. No code that stores a block there
 * was found; that it is one of func_800007D4's blocks follows from the free (inferred). The N64 C declares it s32. */
extern void *D_80105A18;

/* MenuPoint: a place on the screen and texture coordinates, 8 bytes on both machines (no address). Two kinds of
 * overlay 3 record are made of them:
 * - the corners of the quads that func_80118070_ovl3 draws (below);
 * - the points of a menu part's layout (the functions 0x80118424 to 0x80122978, below): a part's record holds
 *   the address of a list of them (the files read up to 14), mostly in pairs of a top left and a bottom right corner;
 *   func_8011C5D4_ovl3 draws the first or the second pair and puts s and t into a box's vertices, in whole texels
 *   (inferred), and func_80122978_ovl3 reads the first two as a text's box, with a width in s. */
typedef struct MenuPoint {
    s16 x; /* N64 +0x0 */
    s16 y; /* +0x2 */
    s16 s; /* +0x4 */
    s16 t; /* +0x6 */
} MenuPoint;
_Static_assert(sizeof(MenuPoint) == 8, "MenuPoint keeps the N64's 8 bytes");

/* The quads that func_80118070_ovl3 draws with picture 0x4483 (inferred: a frame or a box of the menus): each corner
 * is a MenuPoint; a MenuQuadList says how many quads and where they are. Overlay 3's table D_80149030 holds five such
 * lists (func_80118424_ovl3 passes one), over 14 quads at 0x80148E70 (0x1C0 bytes, up to the table). On the PC the
 * list's address of the quads takes 8 bytes, so the port provides the table with this layout. */
typedef struct MenuQuad {
    MenuPoint v[4]; /* N64 +0x00: the four corners */
} MenuQuad;
_Static_assert(sizeof(MenuQuad) == 0x20, "MenuQuad keeps the N64's 0x20 bytes");
typedef struct MenuQuadList {
    s32 count;       /* N64 +0x0: how many quads */
    MenuQuad *quads; /* +0x4, 4 bytes; on the PC +0x8 */
} MenuQuadList;
_Static_assert(sizeof(MenuQuadList) == 0x10, "MenuQuadList's PC layout");
extern MenuQuadList D_80149030[5];
void func_80118070_ovl3(Gfx **gfx, MenuQuadList *list); /* PC definition */

/* Overlay 3's display lists in its data that this part calls, named by their address in memory as overlay 1's are
 * (the N64 code names them by their physical address, D_14A568). The port provides each with port.h's 16-byte Gfx;
 * the count is the list's commands up to and including its end command (G_ENDDL). */
extern Gfx D_8014A568[8]; /* draws a quad of four vertices (inferred); func_80116194_ovl3 */
extern Gfx D_80148E10[12]; /* its third command is a G_VTX of overlay 1's four vertices at 0x800F3688;
                            * func_80117CCC_ovl3 */
/* A texture in overlay 3's data, 16 x 32 texels of 4 bits (0x100 bytes), which func_801166BC_ovl3 loads (with a
 * palette that its callers load first, inferred); it stays in the N64's byte order, as LibUltraShip reads textures. */
extern u8 D_80148BEC[0x100];

/* ---- Overlay 3, the menus: functions 0x80118424 to 0x80122978 (src/ovl3; wave C1 group 3) ---- */

/* MenuRange: the two ends of a span on one axis of the screen, 8 bytes on both machines (no address): min is the left
 * or top edge, max the right or bottom one. A menu part keeps one for x and one for y; overlay 1's func_800DABC0_ovl1
 * sets them to an offset from the part's box (inferred) and func_800DAC40_ovl1 widens them. Overlay 3's files call it
 * Range; a file whose functions are declared here uses this type on the PC (typedef MenuRange Range). */
typedef struct MenuRange {
    s32 min; /* N64 +0x0 */
    s32 max; /* +0x4 */
} MenuRange;

/* MenuPoint, one point of a menu part's layout (a place on the screen and texture coordinates), is declared above, in
 * the part for the functions 0x801104A0 to 0x80118070, where the menu quads' corners use it too. */

/* Overlay 3's variables at addresses where overlay 4 has variables of its own (overlays 3 and 4 are never loaded
 * together), with overlay 3's mark (pc_rules 3.9); a file of overlay 3 that names one says
 * #define D_8014FC48 D_8014FC48_ovl3.
 * D_8014FC48_ovl3: 32 small steps in overlay 3's data (0x80 bytes, up to D_8014FCC8), by which func_80124914_ovl3
 * moves a box's edges frame by frame and func_8011FA20_ovl3 dims a colour (both index it with a frame & 0xF, so they
 * read only the first 16; no code names the 16 after them). */
extern s32 D_8014FC48_ovl3[32];
/* D_8014FCF8_ovl3: a count that func_801212D8_ovl3 raises by one each time it draws, and whose bits 1 and 2 make its
 * frame pulse (inferred). */
extern s32 D_8014FCF8_ovl3;

/* The functions of this part that other groups' files call, with the types of their PC definitions. A vertex is one
 * of the menus' 16-byte vertices (in the buffer that D_80158328 walks); each caller has a view of its own of them, so
 * the parameter is void *. A part is a menu part's record, which these functions do not read through their own
 * pointer types (each file has a view of its own). */
void func_8011BF68_ovl3(void *vertex, s16 x, s16 y, s32 s, s32 t);   /* sets one vertex: z 0, s and t in texels */
s32 func_8011C5D4_ovl3(Gfx **gfx, MenuPoint *box, MenuPicture *picture, MenuRange *x, MenuRange *y, s8 pair,
                       s32 grow);                                    /* draws a box; 1 when it has a picture */
void func_8011C8C0_ovl3(Gfx **gfx, void *part, MenuPoint *box, MenuPicture *picture); /* a part's box */
s32 func_8011CD58_ovl3(TextSlot *slot, MenuRange *x, s32 width);     /* centres x on a narrower text */
s32 func_8011CDF8_ovl3(TextSlot *slot, MenuRange *x, s32 width);     /* moves x's left edge to a narrower text */
s32 func_8011CE80_ovl3(Gfx **gfx, TextSlot *slot, MenuRange *x, MenuRange *y, s32 firstVertex, s32 width);
void func_8011D5C8_ovl3(Gfx **gfx, MenuKey text, s32 textFlags, MenuRange *x, MenuRange *y, s32 flags, s32 width);
s32 func_8011D894_ovl3(Gfx **gfx, void *vertices, u16 picture, s32 *width, s32 *height, s8 palette, u8 alpha,
                       s32 colour);                                  /* loads a picture's texture; 0 when missing */
void func_80122978_ovl3(Gfx **gfx, void *part, MenuPoint *box, MenuKey text, s32 flags, s32 frame);

/* Overlay 3's display lists in its data, each named by its address in memory, as overlay 1's are (above): the N64
 * code writes a list's physical address into a DL command and so names it by that (D_14A3B8 for the list at
 * 0x8014A3B8). The port provides each list with port.h's 16-byte Gfx. Each count is the list's commands up to and
 * including its end command (G_ENDDL). */
/* The lists that func_80119F1C_ovl3 calls to draw the frame of a menu screen (inferred). Most of them change the four
 * vertices that the list before them loaded (G_MODIFYVTX); D_8014A360's second command is a G_VTX of the four vertices
 * at 0x8014A2E0, whose address the port makes a PC pointer. */
extern Gfx D_80149FD8[7];
extern Gfx D_8014A010[7];
extern Gfx D_8014A048[7];
extern Gfx D_8014A080[11];
extern Gfx D_8014A110[7];
extern Gfx D_8014A148[7];
extern Gfx D_8014A180[7];
extern Gfx D_8014A1B8[13];
extern Gfx D_8014A360[11];
/* The colour combiner and modes for 4-bit pictures with a palette (inferred): func_8011851C_ovl3, func_801189A8_ovl3. */
extern Gfx D_8014A3B8[5];
/* Nine quadrangles of the 16 vertices that func_8011E83C_ovl3 loads: a frame around a box (func_8011EBB0_ovl3,
 * func_8011ECC0_ovl3). */
extern Gfx D_8014A930[12];
/* Four quadrangles of the 8 vertices that func_80121BA0_ovl3 loads last: a frame around the chosen mark (inferred). */
extern Gfx D_8014E538[7];
/* The geometry modes, the palette mode and the colour combiner for the digits that func_8011ED80_ovl3 draws. */
extern Gfx D_8014FCD0[5];
/* menu_box_row: row `row` of the boxes D_8014E224 (55 rows of four s16) as the N64 reads it, also past the table's
 * end, where the N64 reads on into overlay 3's data (src/ovl3/func_8011E804_ovl3.c). For func_8011E804_ovl3 and
 * func_8011E748_ovl3. */
void menu_box_row(u8 row, s16 box[4]);

/* ---- Overlay 3, the menus: functions 0x80122ABC to 0x8012CEE8 (src/ovl3; wave C1 group 4) ---- */

/* The menus' text boxes: func_80122ABC_ovl3 draws the text of the special character code (func_800DD740_ovl1) in a
 * box, through func_80122978_ovl3; func_80122B40_ovl3 takes the character and its flags from row index of the pairs at
 * D_80148494. part is the menu part being drawn (func_80122978_ovl3 does not read it). box is the part's list of
 * MenuPoints (declared above, in the part for the functions 0x801104A0 to 0x80118070), which the menus' dispatcher
 * func_80106B14_ovl3 takes from +0x4 of the record at the part's +0x68; on the N64 both are addresses in s32
 * parameters. frame goes to func_800DAC40_ovl1, which moves the box's edges by one of 16 steps (D_800F3B3C) as the
 * menus' frame count goes on (inferred). */
void func_80122ABC_ovl3(Gfx **gfx, void *part, MenuPoint *box, s32 code, s32 flags, s32 frame); /* PC definition */
void func_80122B40_ovl3(Gfx **gfx, void *part, MenuPoint *box, u8 index, s32 frame);             /* PC definition */

/* menu_key_text_or_none: the key of the text at chars (MenuKey, "Overlay 1, the front end"), or 0 when chars is NULL.
 * Overlay 3's drawing code keeps a text's address in a variable or parameter that holds 0 for no text and tests it
 * against 0 before it draws (func_80127DCC_ovl3, func_80129144_ovl3); some of those addresses come from functions
 * that return NULL when there is no text (func_800E83A0_ovl1, func_80127120_ovl3). menu_key_text stops the program on
 * NULL, which on the N64 is the key 0, so those places use this instead. */
static inline MenuKey menu_key_text_or_none(const void *chars) {
    if (chars == NULL) {
        return 0;
    }
    return menu_key_text(chars);
}

/* D_8014FD00_ovl3: overlay 3's s32 at 0x8014FD00 (overlay 4 has a variable of its own there): whether the pulse of
 * the menus' selection frame grows (1) or shrinks (0); func_80122FBC_ovl3 counts D_8014FCFC between 0 and 10 by it
 * (inferred: the frame's size grows with that count). */
extern s32 D_8014FD00_ovl3;

/* D_80148168: 203 rows of two 16-bit numbers in overlay 3's data, up to D_80148494: a picture's id (0 for none;
 * func_80122BF8_ovl3, func_80127DCC_ovl3) and a special character code, whose low byte is the row of the
 * pairs at D_80148494 that func_80122B40_ovl3 draws. The N64 code also reaches the codes from the address of row 0's
 * code, D_8014816A (func_80122BA4_ovl3, 16 bits), and of its low byte, D_8014816B (func_80122E08_ovl3, one byte); on
 * the PC those files read row k's code as D_80148168[k * 2 + 1]. */
extern u16 D_80148168[203 * 2];

/* D_8014BE64: 14 addresses of lists of MenuPoints in overlay 3's data (a box's corners), up to 0x8014BE9C; entry 0
 * is NULL. func_80123588_ovl3 takes entry n (not 0) from D_80147F82's rows. The N64 code names entries
 * 2, 11, 12 and 13 on their own: D_8014BE6C (func_80123588_ovl3), D_8014BE90 and D_8014BE94 (func_80128384_ovl3),
 * D_8014BE98 (func_8012AAF8_ovl3), which func_80122FBC_ovl3 draws a selection frame around; on the PC those files
 * reach them through this array. */
extern MenuPoint *D_8014BE64[14];

/* ---- Overlay 3, the menus: functions 0x8012D2A0 to 0x8013ABD0 (src/ovl3; wave C1 group 5) ---- */

/* The functions of this part that several files call, with the types of their definitions as the PC compiles them
 * ("PC definition": the file has a PC version of the function). */
/* func_80130B38_ovl3 keeps the slots of D_800A9478 whose side matches the one chosen in D_800A9358 +0x6C and returns
 * func_80130ACC_ovl3's answer, the next state of overlay 1's save menu (0x19 or 0xA). The N64 version is defined void
 * and leaves that answer in v0, which func_800EA774_ovl1 reads. */
s32 func_80130B38_ovl3(s32 ignored, u8 *entries);   /* PC definition */
/* func_801300F8_ovl3 and func_80130124_ovl3 return byte +2 and byte +3 of row index of the rows that
 * func_80130004_ovl3 finds for D_800A9478's count at +0x112 (D_8015010C), as a u8. */
u8 func_801300F8_ovl3(s32 index);
u8 func_80130124_ovl3(s32 index);
/* func_8012E218_ovl3 copies the first four bytes of row row of D_8014FA0E (6 bytes a row) to byte +3 of the first
 * four match slots of D_800A9478 and clears that byte in the others. func_8012E2D0_ovl3 calls it and sets D_8015B80C
 * to 0; its N64 version takes no parameter and passes its caller's a0 on as row (the callers pass a menu entry's
 * +0x60). */
void func_8012E218_ovl3(u8 row);
void func_8012E2D0_ovl3(s32 row);                   /* PC definition */

/* Overlay 3's names for its own data at addresses where overlay 4 has variables of its own (pc_rules 3.9): each file
 * that uses one says #define D_XXXXXXXX D_XXXXXXXX_ovl3. The sizes run up to the next name that overlay 3's code
 * uses. */
/* Twelve lists of 16-bit values, the N64's addresses 0x8014FB58 to 0x8014FC00 in overlay 3's data: func_80133988_ovl3
 * picks one by bits 8 to 15 of func_80133308_ovl3's answer and reads as many values as its low 8 bits say. The port
 * fills the twelve addresses. */
extern u16 *D_8014FC18_ovl3[12];
/* 22 pairs of 16-bit values; func_8012D720_ovl3 copies pair n to a menu entry's +0x60 and +0x5A. */
extern u16 D_8014FDB0_ovl3[22 * 2];
/* 0x18 bytes; func_8013843C_ovl3 copies the first 9 and shuffles them. */
extern u8 D_801500E0_ovl3[0x18];
/* 0x14 bytes; func_80130004_ovl3 adds byte n to a row number of D_8015010C. */
extern u8 D_801500F8_ovl3[0x14];

/* The career record at D_80158170 (0x36 bytes, no address), which func_800E430C_ovl1 loads from the save image and
 * func_800E4218_ovl1 saves (+0x6E60 of the image). The N64 C names its fields D_80158186 (+0x16), D_8015819C (+0x2C),
 * D_8015819D (+0x2D), D_801581A0 (+0x30), D_801581A2 (+0x32) and D_801581A4 (+0x34); on the PC those names are macros
 * through it (pc_rules 3.8), for example `#define D_8015819C (D_80158170[0].unk2C)`. Files declare D_80158170 with
 * views of their own, so it is not declared here: a file that reads it through this type declares
 * `extern CareerRecord D_80158170[];` in a PC block. func_8013A0A4_ovl3 and others index it by D_800AA088 (set to 0
 * to 2 by the menu codes 0x6800 to 0x6802), but the save holds one record and func_80127120_ovl3 reads only the first;
 * past the first, the N64 would reach the variables behind it (D_801581AC, ...), so one record is used (inferred). */
typedef struct CareerRecord {
    u8 unk0[0x16];  /* N64 +0x00: a text (func_80008468 copies 0x14 bytes into it) */
    u8 unk16[0x16]; /* +0x16: a text */
    u8 unk2C;       /* +0x2C */
    u8 unk2D;       /* +0x2D */
    u8 unk2E;       /* +0x2E */
    u8 pad2F;       /* +0x2F */
    u16 unk30;      /* +0x30 */
    u16 unk32;      /* +0x32 */
    u8 unk34;       /* +0x34 */
    u8 unk35;       /* +0x35 */
} CareerRecord;
_Static_assert(sizeof(CareerRecord) == 0x36, "CareerRecord keeps the N64's 0x36 bytes");

/* One row of the two lists of wrestlers that func_80134C74_ovl3 builds the survival match's order of 101 from: 6 bytes,
 * no addresses. A row whose id is 0xFFFF ends a list. */
typedef struct SurvivalRow {
    u16 id;      /* N64 +0x0: the wrestler */
    u16 costume; /* +0x2 */
    u16 flags;   /* +0x4: bit 0: the row counts only when func_800D9AB0_ovl1 (kind 0) does not answer 0 for the id;
                  * bits 1 and 2: the costume to take when the row repeats the first wrestler and his costume */
} SurvivalRow;
_Static_assert(sizeof(SurvivalRow) == 6, "SurvivalRow keeps the N64's 6 bytes");
/* The first list: 58 rows (0x15C bytes), func_80134C74_ovl3's limit, then the end mark (4 bytes on the N64, up to
 * D_80150680), which the limit stops before. */
extern SurvivalRow D_80150520_ovl3[58];
/* The second list: 42 rows, then the end mark, whose id func_80134C74_ovl3 reads as row 42's. The N64 data has only
 * the first 4 bytes of that row (id and costume) before D_80150780, so the PC keeps those two numbers after the rows
 * (0x100 bytes in all, as on the N64); the mark's flags are never read. */
typedef struct SurvivalList {
    SurvivalRow rows[42]; /* N64 +0x00 */
    u16 endId;            /* +0xFC: the end mark's id */
    u16 endCostume;       /* +0xFE */
} SurvivalList;
_Static_assert(sizeof(SurvivalList) == 0x100, "SurvivalList keeps the N64's 0x100 bytes");
extern SurvivalList D_80150680_ovl3;

/* ---- Overlay 3, the menus: functions 0x8013AE64 to 0x80147A20 (src/ovl3; wave C1 group 6) ---- */

/* Three readers of the table D_801502E8 (3 bytes a row, 128 rows): func_8013DD9C_ovl3 gives byte 0 of row
 * (index & 0x7F), func_8013DDB8_ovl3 byte 1 and func_8013DDD4_ovl3 byte 2. Each returns a u8 (lbu), which callers
 * that declare an s32 result would read with the upper bits unset on the PC. */
u8 func_8013DD9C_ovl3(s32 arg0);
u8 func_8013DDB8_ovl3(s32 arg0);
u8 func_8013DDD4_ovl3(s32 arg0);
/* func_80140590_ovl3 asks func_8013702C_ovl3 about the wrestler of the current slot and returns its answer; the N64
 * version is declared void and leaves that answer in v0, which its callers read. func_80142B48_ovl3 likewise returns
 * func_800E6E58_ovl1(0)'s answer. */
s32 func_80140590_ovl3(void);                   /* PC definition */
s32 func_80142B48_ovl3(void);                   /* PC definition */
/* func_80144FE0_ovl3 stores its s16 in D_8015B42A and returns 0x28 (the next menu state); func_80146610_ovl3 shows (not
 * 0) or hides (0) three of overlay 3's objects. Both read only the low 16 bits of their parameter. */
s32 func_80144FE0_ovl3(s16 arg0);
void func_80146610_ovl3(s16 arg0);
/* func_801454E0_ovl3 swaps entries first and second of an array of s32s (func_80145504_ovl3 sorts the standings with
 * it); the N64 version takes the array's address in an s32. */
void func_801454E0_ovl3(s32 *list, s32 first, s32 second);  /* PC definition */

/* A name that overlay 4 also uses for memory of its own (pc_rules.md 3.9): overlay 3's files say D_80150DF0 and on the
 * PC mean this. It is one of four colour tables in overlay 3's data (D_80150DF0, D_80150E70, D_80150EF0, D_80150F70,
 * 0x80 bytes apart): 32 numbers each, one colour part (0 to 255) a number, 4 parts for each of 8 vertices.
 * func_80146800_ovl3 copies them into the vertices of a bracket line. */
extern s32 D_80150DF0_ovl3[32];
/* The looks of the menus' entries (wave C2, group D): 81 rows of MenuEntryStyle (12 bytes each on the N64; the type is
 * in the part for the functions 0x80106760 to 0x80110254, above), in overlay 3's data up to D_8014BE64. An entry's
 * +0x68 points to one: func_801067B4_ovl3 takes row MenuEntryDef.unkE, and many files set a row by its number. The N64
 * code also names rows by their own address (D_8014BAD4 is row 5, D_8014BC24 row 33, D_8014BD74 row 61, ...) and
 * D_8014BAA0 the field +0x8 of row 0: on the PC each is a macro through this table (pc_rules 3.8). */
#define MENU_ENTRY_STYLE_COUNT 81
extern MenuEntryStyle D_8014BA98[MENU_ENTRY_STYLE_COUNT];

/* A setting of the options screens whose value the player turns through with left and right (inferred): 22 rows at
 * D_80150AA0 in overlay 3's data, row 7 empty. func_8012412C_ovl3 draws row n's choices, func_8013F450_ovl3 and
 * func_8013F584_ovl3 turn the chosen value (D_80091CA0's +0x8 bytes, D_8015834C) round below unk4. */
typedef struct MenuChoiceRow {
    u16 *unk0;       /* N64 +0x00: the text of each choice (a text id) */
    s16 unk4;        /* +0x04: how many choices */
    MenuPoint *unk8; /* +0x08: the corners of the choice's box, two pairs; on the PC +0x10 */
    f32 unkC;        /* +0x0C: added to the boxes' x */
    f32 unk10;       /* +0x10: added to x once more for each choice before it */
} MenuChoiceRow;
_Static_assert(offsetof(MenuChoiceRow, unk8) == 0x10 && sizeof(MenuChoiceRow) == 0x20, "MenuChoiceRow's PC layout");
extern MenuChoiceRow D_80150AA0[22];

/* The tournament bracket that func_80146690_ovl3 and func_80146AF0_ovl3 draw from overlay 3's data (inferred: the
 * lines between the entrants, which light up step by step). For n entrants (D_80151558, 3 to 16), D_80151508 and
 * D_8015152C give the lines of the two sides, D_801511D4 each entrant's path through them, D_801511F8 and
 * D_8015123C the matches (func_80147040_ovl3 copies the second into the first). */
/* One step of a path: the two lines that light up in the two halves of the step (indexes into the side's lines). */
typedef struct MenuBracketStep {
    s32 unk0; /* N64 +0x0: the line of the first half */
    s32 unk4; /* +0x4: the line of the second half */
} MenuBracketStep;
/* The path of one entrant: rows of D_801511D4's lists (16 bytes on the N64, 0x18 on the PC). */
typedef struct MenuBracketPath {
    s32 unk0;              /* N64 +0x0: the steps lit so far on the first side (func_80147098_ovl3 counts it up) */
    s32 unk4;              /* +0x4: the same on the second side */
    s32 unk8;              /* +0x8: how many steps */
    MenuBracketStep *unkC; /* +0xC: the steps; on the PC +0x10 */
} MenuBracketPath;
_Static_assert(offsetof(MenuBracketPath, unkC) == 0x10 && sizeof(MenuBracketPath) == 0x18,
               "MenuBracketPath's PC layout");

/* Overlay 3's two small model scenes (inferred: 3D pictures behind a menu), set up by func_80146180_ovl3, moved each
 * frame by func_801463F0_ovl3 and freed by func_80146574_ovl3: three scene nodes (port.h's SceneNode, 0xDC bytes each
 * on the N64), their model parts (port.h's ModelPart) and the display lists that func_80010314 builds for the parts
 * (s32 * in the game files). D_80156D40 holds a list for each of ten versions of D_80156D68's model (each with
 * textures of its own, D_80150984), which func_801463F0_ovl3 hands to the node D_80156C60 in the order of D_801509AC;
 * func_80146610_ovl3 hides or shows the three nodes (bit 7 of SceneNode's unk18). */
extern SceneNode D_80156C60;
extern Gfx *D_80156D40[10];
extern ModelPart D_80156D68[10];
extern SceneNode D_80156F70;
extern Gfx *D_8015704C;
extern ModelPart D_80157050[0x4E];
extern SceneNode D_80158028;
extern ModelPart D_80158108;

/* ---- Overlay 5, create-a-wrestler and the Smackdown Mall: functions 0x80106760 to 0x8011BE74 (src/ovl5; wave D1 group A) ---- */
/* Overlay 5's three entries, which overlay 1 calls at the second slot's addresses 0x80106760, 0x8010677C and
 * 0x80106798 while overlay 5 is the one loaded there (port.h, port_loaded_overlay): func_80106760_ovl5 sets
 * create-a-wrestler and the Mall up (func_801067B4_ovl5), func_8010677C_ovl5 ends them (func_80106818_ovl5) and
 * func_80106798_ovl5 runs one frame of their scene (func_80107200_ovl5). On the N64 func_80106798_ovl5 is void and
 * leaves the frame's result in v0 (1 when the scene is over, else 0), which func_800DAAE8_ovl1 reads; its PC
 * definition returns it. */
void func_80106760_ovl5(void);
void func_8010677C_ovl5(void);
s32 func_80106798_ovl5(void); /* PC definition */

/* The scene of create-a-wrestler and the Mall, D_8014E100 (0xCC8 bytes on the N64), which func_80107200_ovl5 clears
 * and runs each frame, and which it hands to the functions of its pages. A page is one screen of the scene (inferred);
 * the scene shows one at a time (unk18) and runs the functions that D_80147108 gives it when it opens, when it closes
 * and each frame. The pages' functions keep numbers and texts of their own in unk2B6 and unk4DC, each in its own way
 * (the files' views of those bytes differ). */
typedef struct Ovl5Scene Ovl5Scene;

/* The first controller as func_80146EC0_ovl5 reads it each frame: the stick, and the buttons held, pressed, released,
 * changed and pressed with auto-repeat (two speeds). */
typedef struct {
    f32 x;        /* N64 +0x00 */
    f32 y;        /* N64 +0x04 */
    u16 held;     /* N64 +0x08 */
    u16 pressed;  /* N64 +0x0A */
    u16 released; /* N64 +0x0C */
    u16 changed;  /* N64 +0x0E */
    u16 repeat;   /* N64 +0x10 */
    u16 repeat2;  /* N64 +0x12 */
} Ovl5Input;
_Static_assert(sizeof(Ovl5Input) == 0x14, "Ovl5Input keeps the N64's 0x14 bytes");

/* The functions of a page (one row of D_80147108). */
typedef struct {
    void (*open)(Ovl5Scene *scene);  /* N64 +0x0 */
    void (*close)(Ovl5Scene *scene); /* N64 +0x4 */
    void (*frame)(Ovl5Scene *scene); /* N64 +0x8 */
} Ovl5PageFunctions;
_Static_assert(sizeof(Ovl5PageFunctions) == 0x18, "Ovl5PageFunctions' PC layout");
extern Ovl5PageFunctions D_80147108[0x1C];

/* Some of the pages' files name the first two fields cursor and back (their views' Node); the unions give the PC
 * type both names. */
typedef struct Ovl5Page {
    union {
        s32 unk0;                     /* N64 +0x00: the entry chosen on the page (inferred) */
        s32 cursor;
    };
    union {
        struct Ovl5Page *unk4;        /* N64 +0x04: the page to go back to; on the PC +0x08 */
        struct Ovl5Page *back;
    };
    void (*unk8)(Ovl5Scene *scene);   /* N64 +0x08: D_80147108's open; on the PC +0x10 */
    void (*unkC)(Ovl5Scene *scene);   /* N64 +0x0C: close; on the PC +0x18 */
    void (*unk10)(Ovl5Scene *scene);  /* N64 +0x10: frame; on the PC +0x20 */
} Ovl5Page;
_Static_assert(sizeof(Ovl5Page) == 0x28, "Ovl5Page's PC layout");

struct Ovl5Scene {
    s32 unk0;             /* N64 +0x000: the scene's state (inferred; 6 runs func_80130F08_ovl5) */
    Ovl5Input unk4;       /* N64 +0x004 */
    Ovl5Page *unk18;      /* N64 +0x018: the page shown; NULL ends the scene */
    Ovl5Page *unk1C;      /* N64 +0x01C: the page shown in the frame before; on the PC +0x20 */
    Ovl5Page unk20[0x1C]; /* N64 +0x020: the pages; on the PC +0x28 */
    s16 unk250;           /* N64 +0x250: the song (func_80017C64; inferred); on the PC +0x488 */
    u8 pad252[6];         /* N64 +0x252 */
    s32 wrestler;         /* N64 +0x258: the id of the wrestler being edited (0xA00 and up: a created one; inferred) */
    s32 costume;          /* N64 +0x25C */
    s32 unk260;           /* N64 +0x260 */
    s32 unk264;           /* N64 +0x264 */
    u8 profile[0x4E];     /* N64 +0x268: a copy of the wrestler's record (func_8000B530) */
    u8 unk2B6[0x206];     /* N64 +0x2B6: the pages' own numbers and texts */
    void *unk4BC;         /* N64 +0x4BC: overlay 1's wrestlers (D_80106128, 0x318 bytes each); on the PC +0x6F8 */
    s32 *unk4C0;          /* N64 +0x4C0: a number for each of the four players (D_801056E0; inferred) */
    s32 unk4C4[4];        /* N64 +0x4C4: a number for each player (0x80 at the start; inferred) */
    s32 unk4D4;           /* N64 +0x4D4: D_80090B94 when the scene starts */
    u8 unk4D8;            /* N64 +0x4D8: D_800A9350 when the scene starts */
    u8 pad4D9[3];         /* N64 +0x4D9 */
    u8 unk4DC[0xA4];      /* N64 +0x4DC: the pages' own numbers and texts; on the PC +0x720 */
    u8 moves[0x6D8];      /* N64 +0x580: what func_80005EC0 packs and func_80005EFC unpacks as the moves */
    s16 settings[0x37];   /* N64 +0xC58: what they pack and unpack as the settings (inferred) */
    u8 unkCC6;            /* N64 +0xCC6 */
    u8 padCC7;            /* N64 +0xCC7 */
};
_Static_assert(offsetof(Ovl5Scene, unk250) == 0x488 && offsetof(Ovl5Scene, unk4BC) == 0x6F8 &&
                   offsetof(Ovl5Scene, unk4DC) == 0x720 && sizeof(Ovl5Scene) == 0xF10,
               "Ovl5Scene's PC layout");
extern Ovl5Scene D_8014E100;
/* Where the byte that lies at N64 offset n64 of the scene lies in Ovl5Scene. The pages' files keep views of the scene
 * of their own (each names the fields its page uses, some of them in unk2B6 and unk4DC); on the PC a view's page rows
 * are Ovl5Pages, and it checks each of its fields with this. Behind the pages the scene holds only numbers and texts
 * but the two pointers at +0x4BC and +0x4C0, so a field there moves by what the pages and those pointers grow. n64 is
 * 0 to 0x17, +0x18, +0x1C, the start of a page row (+0x20 + 0x14 n), or +0x250 and on. */
#define OVL5_SCENE_PC_OFFSET(n64)                                                                                     \
    ((n64) < 0x18     ? (size_t)(n64)                                                                                 \
     : (n64) == 0x18  ? offsetof(Ovl5Scene, unk18)                                                                    \
     : (n64) == 0x1C  ? offsetof(Ovl5Scene, unk1C)                                                                    \
     : (n64) < 0x250  ? offsetof(Ovl5Scene, unk20) + ((n64) - 0x20) / 0x14 * sizeof(Ovl5Page)                         \
     : (n64) < 0x4BC  ? offsetof(Ovl5Scene, unk250) + ((n64) - 0x250)                                                 \
     : (n64) == 0x4BC ? offsetof(Ovl5Scene, unk4BC)                                                                   \
     : (n64) == 0x4C0 ? offsetof(Ovl5Scene, unk4C0)                                                                   \
                      : offsetof(Ovl5Scene, unk4C4) + ((n64) - 0x4C4))

/* The places of a wrestler's model (x, y, z and an angle) that func_80115A38_ovl5 copies into a wrestler's record, one
 * for each part of a look from the fifth on (inferred), and behind them the texts of the kinds 0x17 to 0x1A that
 * func_80116CC4_ovl5 shows: its N64 code reaches them as D_801478E4[0x17] to [0x1A], from an address inside place 17.
 * D_801477D0, 0x180 bytes. */
typedef struct {
    f32 x;     /* N64 +0x0 */
    f32 y;     /* N64 +0x4 */
    f32 z;     /* N64 +0x8 */
    s32 angle; /* N64 +0xC */
} Ovl5Place;
typedef struct {
    Ovl5Place places[23]; /* N64 +0x000 */
    char *kindTexts[4];   /* N64 +0x170: the texts of the kinds 0x17 to 0x1A */
} Ovl5PlaceTable;
_Static_assert(sizeof(Ovl5PlaceTable) == 0x190, "Ovl5PlaceTable's PC layout");
extern Ovl5PlaceTable D_801477D0;

/* D_80147950 (0x36 bytes): func_8011B998_ovl5, func_8011BB20_ovl5, func_8011BBD0_ovl5, func_8011BE74_ovl5 and
 * func_8011BF94_ovl5 read the s16 at entry n, n from 4 to 0x1A: the id of the resource with the texts of a kind of
 * setting (inferred), which func_801084CC_ovl5 loads. Entries 0 to 3 are, on the N64, two s32 counters that
 * func_8011AF2C_ovl5 counts (D_80147950 and D_80147954, values 0xB to 0x16); the PC keeps each in its lower half, the
 * s16 at entries 1 and 3. */
extern s16 D_80147950[0x1B];

/* The one resource that func_801084CC_ovl5 keeps loaded in D_8014EDD0 (0x1510 bytes): its id, its size and its bytes.
 * It loads a resource only when asked for another id, and returns the record; its callers read the texts in data. */
typedef struct {
    s16 id;          /* N64 +0x0 */
    s32 size;        /* N64 +0x4: the size in memory that func_80003BD0 gives */
    u8 data[0x1508]; /* N64 +0x8 */
} Ovl5Resource;
_Static_assert(sizeof(Ovl5Resource) == 0x1510, "Ovl5Resource keeps the N64's 0x1510 bytes");
extern Ovl5Resource D_8014EDD0;
Ovl5Resource *func_801084CC_ovl5(s16 arg0);

/* Functions of this part that other parts of overlay 5 call, with the types of their definitions, so that the PC
 * narrows the arguments as the N64 definitions do (callers declare s32). */
void func_8010783C_ovl5(u8 arg0);
void func_80108548_ovl5(s16 arg0, u32 arg1);
/* func_80113B2C_ovl5 sets up the page that types a name (func_8011217C_ovl5, func_80112ADC_ovl5): the title it shows,
 * the text it changes, the shortest and longest text it takes and the page that comes next (inferred from those two
 * pages' uses). The N64 version takes the two addresses in s32s. */
void func_80113B2C_ovl5(char *title, char *text, s32 minLength, s32 maxLength, s32 nextPage); /* PC definition */
/* func_80119A60_ovl5 draws one page of the 5 x 5 icons whose ids are in the s8 array icons (D_80150478_ovl5). */
s32 func_80119A60_ovl5(s8 page, s8 *icons, u8 show);

/* Overlay 5's variables at addresses where overlay 3 or 4 has variables of its own (pc_rules 3.9): overlay 5's files
 * say #define D_X D_X_ovl5. D_80150408_ovl5 keeps the three bytes at +0x2E8 of a wrestler's record, which
 * func_80114A8C_ovl5 saves and func_80115164_ovl5 puts back (inferred: to undo a change). */
typedef struct {
    s8 x; /* N64 +0x0 */
    s8 y; /* N64 +0x1 */
    s8 z; /* N64 +0x2 */
} Ovl5Vec3b;
extern Ovl5Vec3b D_80150408_ovl5;
extern f32 D_801502E8_ovl5;
extern s32 D_801502F8_ovl5;
extern u8 D_80150300_ovl5;
extern u8 D_801503D8_ovl5[0x20];
extern s32 D_801503F8_ovl5;
extern s32 D_80150400_ovl5;
extern s32 D_80150410_ovl5;
extern s32 D_80150418_ovl5;
extern s8 D_8015045C_ovl5[12];
extern s8 D_80150470_ovl5;
extern s8 D_80150478_ovl5[101];

/* ---- Overlay 5, create-a-wrestler and the Smackdown Mall: functions 0x8011BF94 to 0x80126400 (src/ovl5; wave D1 group B) ---- */
/* A page of create-a-wrestler's and the Mall's screens: one of the scene's page rows (group A's Ovl5Page; the files of
 * this part read its first two fields, the chosen row and the page to go back to). A screen record points to its page
 * at +0x18 (func_8011F40C_ovl5). Before a screen ends, its code leaves in D_80150644 the page that the next screen
 * starts with (0: none) and in D_80150648 the page to go back to, which func_8011F40C_ovl5 takes. */
typedef Ovl5Page CreatePage;
extern CreatePage *D_80150644;
/* Overlay 4 has variables of its own at 0x80150508 and 0x80150648 (data of 8 bytes each), so overlay 5's take the mark
 * (pc_rules 3.9). D_80150508_ovl5 holds the teams of the stables' screens, which func_801214C8_ovl5 fills (inferred
 * from it: a stable of D_800A9990, or -1 for the two "Edit Work" teams; the count of wrestlers; their ids). */
typedef struct CreateTeam {
    s8 id;      /* N64 +0x00: the stable's row in D_800A9990, or -1 */
    u8 unk1;    /* +0x01 */
    s16 count;  /* +0x02 */
    s16 ids[9]; /* +0x04: the wrestlers' ids (func_801214C8_ovl5 sets bit 0x8000 or -2 on some) */
} CreateTeam;
_Static_assert(sizeof(CreateTeam) == 0x16, "CreateTeam keeps the N64's 0x16 bytes");
extern CreateTeam D_80150508_ovl5[12];
extern CreatePage *D_80150648_ovl5;

/* The record of the wrestler that create-a-wrestler edits (inferred) is the scene D_8014E100 (group A's Ovl5Scene),
 * which func_80107200_ovl5 hands to its pages: func_80124060_ovl5 fills its profile, moves and settings from a wrestler
 * (an id and a costume) and func_801240D4_ovl5 writes them back. The callers pass their own views of the scene, so the
 * two functions take a void *. */
typedef Ovl5Scene CreateWork;
void func_80124060_ovl5(void *work, s32 wrestler, s32 costume); /* PC definition */
void func_801240D4_ovl5(void *work, s32 wrestler, s32 costume); /* PC definition */

/* Steps the picture show of D_800F50CC that create-a-wrestler shows (inferred: the face being edited) one frame on;
 * -1 hides it. The definition takes an s16 and narrows the register itself on the N64. */
void func_8011E488_ovl5(s16 show);
/* Functions of create-a-wrestler's screens whose callers declare s32 where the definitions take a u8 (each definition
 * narrows the register itself on the N64, `andi 0xFF`): with these prototypes the PC narrows at the call. */
void func_80121CE4_ovl5(u8 arg0);
void func_80121E68_ovl5(u8 arg0);
void func_80123074_ovl5(s32 arg0, u8 arg1, u8 arg2, s32 arg3);
void func_80123E40_ovl5(u8 arg0);

/* ---- Overlay 5, create-a-wrestler and the Smackdown Mall: functions 0x80126864 to 0x8013A690 (src/ovl5; wave D1 group C) ---- */

/* Overlay 5's 2D objects: the pictures, texts and boxes that create-a-wrestler's and the Smackdown Mall's screens show,
 * in four layers. func_801388E0_ovl5 sets the objects up in D_80150810_ovl5 and points D_8016CA20 (layer 0),
 * D_8016CA24[2] (layer 1, two sets of which D_8016CA34 picks the one in use), D_8016CA2C (layer 2) and D_8016CA30
 * (layer 3) at its parts; func_80141D34_ovl5 finds object n of a layer, func_80138CC0_ovl5 frees them all.
 * Each object holds a scene node (port.h's SceneNode), whose display list func_801390A8_ovl5, func_80139B90_ovl5 and
 * func_8013A690_ovl5 build for a picture, and its picture (port.h's SpritePair: an 8-byte header with the width - 1,
 * the height - 1 and 1 for 8-bit texels in its first three bytes, the texels behind it, and the palette), which
 * func_801407C8_ovl5 loads and func_80140918_ovl5 lets go. 0x13C bytes on the N64, 0x168 on the PC. */
typedef struct LayerObject {
    struct LayerObject *child; /* N64 +0x000: the first child (func_80141E30_ovl5) */
    struct LayerObject *next;  /* +0x004: the next sibling (func_80141E64_ovl5) */
    SceneNode node;            /* +0x008: node.vtx holds node.unk1B vertices (func_801390A8_ovl5) */
    SpritePair picture;        /* +0x0E4 */
    f32 x;                     /* +0x0EC */
    f32 y;                     /* +0x0F0 */
    f32 angle;                 /* +0x0F4: func_80141E98_ovl5 builds the matrix from x, y, angle and the scales */
    f32 scaleX;                /* +0x0F8 */
    f32 scaleY;                /* +0x0FC */
    f32 unk100;                /* +0x100 */
    s32 unk104;                /* +0x104: bits of what func_80141034_ovl5 moves each frame (inferred) */
    f32 unk108[10];            /* +0x108 */
    s32 unk130;                /* +0x130 */
    s16 fileId;                /* +0x134: the picture's resource id, as func_801407C8_ovl5 is given it */
    s16 paletteId;             /* +0x136: its palette's */
    u8 unk138;                 /* +0x138 */
} LayerObject;
_Static_assert(offsetof(LayerObject, picture) == 0x108 && offsetof(LayerObject, unk138) == 0x164 &&
               sizeof(LayerObject) == 0x168, "LayerObject's PC layout");

/* The objects of the four layers (238 of them, the N64's 0x125C8 bytes). pad125C8 is the 8 bytes up to D_80162DE0,
 * which no code reads (inferred: alignment). Overlay 3 has a variable of its own at 0x80150810 (pc_rules 3.9), so
 * overlay 5's name has the mark; func_801388E0_ovl5 says #define D_80150810 D_80150810_ovl5. */
typedef struct LayerObjectPool {
    LayerObject layer0[0x50];    /* N64 +0x00000 */
    LayerObject layer1[2][0x41]; /* +0x062C0 */
    LayerObject layer2[0x19];    /* +0x10338: their display lists are the rows of D_80162DE0 */
    LayerObject layer3[3];       /* +0x12214 */
    u8 pad125C8[8];              /* +0x125C8 */
} LayerObjectPool;
extern LayerObjectPool D_80150810_ovl5;
/* An object outside the layers: func_801388E0_ovl5 sets up its node, func_801404F4_ovl5 gives it a display list of one
 * triangle of three zero vertices, func_80138CC0_ovl5 frees its node. The N64 C names its node D_8016CA80
 * (func_80138CC0_ovl5); on the PC that is &D_8016CA78.node. */
extern LayerObject D_8016CA78;

/* 28 16-bit ids in overlay 5's data that func_8012CC20_ovl5 gives a man's +0x2FE (as the other cases there give
 * 0x2E85 and up: inferred, his animation) for the kinds 0x14 to 0x2F. The N64 C reads them as D_801479BC[kind]; on
 * the PC that is D_801479E4[kind - 0x14], and D_801479BC, entry 3 of the text table D_801479B0, is not named. */
extern u16 D_801479E4[28];

/* The functions of this part that files of other parts call, with the types of their definitions. */
void func_80136C7C_ovl5(s32 message, u8 group); /* opens message message of group group, or closes (-1) the window */
void func_80138FE8_ovl5(s8 value);              /* sets D_8016CBB4 */
/* Make object n of a layer a w x h sprite of the picture file with the palette palette (func_80139B90_ovl5: of the
 * part s0, t0 to s1, t1 of it), hung under parent or behind brother (-1: neither). */
void func_801390A8_ovl5(s32 layer, s32 n, s32 x, s32 y, s32 w, s32 h, s16 file, s16 palette, s32 parent, s32 brother,
                        s32 flags);
void func_80139B90_ovl5(s32 layer, s32 n, s32 x, s32 y, s32 w, s32 h, s16 file, s16 palette, s32 s0, s32 t0, s32 s1,
                        s32 t1, s32 parent, s32 brother, s32 flags);
/* The move id at place index of the list D_801506B0 (0 when there is none); its callers declare an s32. */
s16 func_8012865C_ovl5(s32 index);

/* Overlay 5's names for its own variables at addresses where overlay 3 or overlay 4 has variables of its own (pc_rules
 * 3.9): each overlay 5 file that uses one says #define D_XXXXXXXX D_XXXXXXXX_ovl5. */
extern s16 D_801506A0_ovl5[5]; /* the five move groups of the list (func_801270BC_ovl5; inferred) */
/* A move of create-a-wrestler's lists as func_801272A4_ovl5 reads it from a resource: 0x4C bytes, no address.
 * D_801506C0 and D_80150710_ovl5 hold one each (func_8012878C_ovl5 copies and clears 0x4C bytes); the files' own
 * views (MoveRec, Unk801506C0) are this type on the PC. The N64 C names the field +6 of D_80150710 D_80150716. */
typedef struct MoveRecord {
    u8 flags;      /* N64 +0x00: bits 4 to 7 its grade (func_8012743C_ovl5) */
    u16 unk2;      /* +0x02: flag bits */
    s16 unk4;      /* +0x04 */
    s16 unk6;      /* +0x06 */
    s16 unk8;      /* +0x08: -1 for none (inferred, func_8012C794_ovl5) */
    s16 unkA;      /* +0x0A */
    u8 name[0x40]; /* +0x0C */
} MoveRecord;
_Static_assert(sizeof(MoveRecord) == 0x4C, "MoveRecord keeps the N64's 0x4C bytes");
extern MoveRecord D_80150710_ovl5;
extern u8 D_80150768_ovl5;
extern u8 D_801507D0_ovl5;
extern s32 D_801507E0_ovl5;    /* the state of the Controller Pak and Game Boy screen (func_801337E0_ovl5; inferred) */

/* ---- Overlay 5, create-a-wrestler and the Smackdown Mall: functions 0x8013AB54 to 0x80146EC0 (src/ovl5; wave D1 group D) ---- */

/* The ten floats of a 2D object's LayerObject.unk108 (N64 +0x108 to +0x12C, group C's section), by what
 * func_80141034_ovl5 sets in them and func_80140D48_ovl5's effects step each frame: a step and a goal for the position
 * and the scale, a step for the angle and the alpha (the names of func_801421D8_ovl5's view). Some effects keep another
 * value in a slot: func_80142770_ovl5 an angle in LAYER_DX, func_8014241C_ovl5 one in LAYER_DSCALEX. */
enum LayerMotion {
    LAYER_DX,       /* N64 +0x108 */
    LAYER_DY,       /* +0x10C */
    LAYER_DANGLE,   /* +0x110 */
    LAYER_DSCALEX,  /* +0x114 */
    LAYER_DSCALEY,  /* +0x118 */
    LAYER_DALPHA,   /* +0x11C */
    LAYER_TOX,      /* +0x120 */
    LAYER_TOY,      /* +0x124 */
    LAYER_TOSCALEX, /* +0x128 */
    LAYER_TOSCALEY  /* +0x12C */
};

/* An operation on 2D objects: func_80141034_ovl5 runs operation op on one object, func_80140FB4_ovl5 on an object and
 * everything hung under and behind it, func_801409D4_ovl5 on object n of a layer, on its children or on whole layers
 * (which). The operation's two values travel in one 32-bit register each on the N64: a number for most operations, the
 * address of two floats or of a move (count, x, y) for others (3, 6, 0xB, 0xC, 0xE, 0x1E, 0x20). On the PC they are as
 * wide as a pointer; a caller that passes an address writes (intptr_t)&x. */
struct LayerObject;
s32 func_801409D4_ovl5(s32 layer, s32 n, s32 op, intptr_t value1, intptr_t value2, s32 which);
s32 func_80140FB4_ovl5(struct LayerObject *object, s32 op, intptr_t value1, intptr_t value2);
s32 func_80141034_ovl5(struct LayerObject *object, s32 op, intptr_t value1, intptr_t value2);
/* Hang child under parent, behind its last child; hang object behind sibling and the objects behind it. */
void func_80141E30_ovl5(struct LayerObject *parent, struct LayerObject *child);
void func_80141E64_ovl5(struct LayerObject *sibling, struct LayerObject *object);

/* The 2D objects' picture cache: func_801407C8_ovl5 gives an object the picture of a file and a palette, from an entry
 * here when one holds it already, and func_80140918_ovl5 gives it back; the last user's return frees it. 0x10 bytes an
 * entry on the N64, 0x18 on the PC. */
typedef struct LayerPicture {
    s16 file;           /* N64 +0x00 */
    s16 palette;        /* +0x02 */
    u8 users;           /* +0x04: 0: the entry is free */
    SpritePair picture; /* +0x08: func_8000F944 loads it */
} LayerPicture;
_Static_assert(sizeof(LayerPicture) == 0x18, "LayerPicture's PC layout");
extern LayerPicture D_8016CBD0[0x50];

/* A scrolling list of the menus' screens: its caller describes it in one of these and func_80145060_ovl5 copies that
 * into D_8016D8A0, makes a row object for each visible entry (layer 2, objects 0 to rows - 1) and the scroll bar
 * (objects 0x12 to 0x15); func_801458A0_ovl5 moves through it. draw makes the row object of one entry. 0x34 bytes on
 * the N64, 0x40 on the PC. The N64 code of func_801466BC_ovl5, func_801467F8_ovl5 and func_80146844_ovl5 names the
 * fields D_8016D8A4 to D_8016D8D0; on the PC those names are macros into D_8016D8A0. */
typedef struct ScrollList {
    s32 count;                             /* N64 +0x00: the entries */
    s32 rows;                              /* +0x04: how many show at once, at most 5 */
    s32 x;                                 /* +0x08: the first row's place */
    s32 y;                                 /* +0x0C */
    s32 width;                             /* +0x10 */
    s32 rowHeight;                         /* +0x14 */
    s32 first;                             /* +0x18: the entry chosen when the list opens */
    s32 barX;                              /* +0x1C: the scroll bar's centre (0: worked out from the rows) */
    s32 barY;                              /* +0x20 */
    s32 barWidth;                          /* +0x24 */
    s32 barHeight;                         /* +0x28 */
    void *arg;                             /* +0x2C: handed to draw */
    s32 (*draw)(s32 row, s32 entry, void *arg); /* +0x30: its result's low byte is the row's second colour (op 0x23) */
} ScrollList;
_Static_assert(sizeof(ScrollList) == 0x40, "ScrollList's PC layout");
extern ScrollList D_8016D8A0;

/* The builders of 2D objects that other parts call, with the types of their definitions. */
void func_8013AF70_ovl5(s32 layer, s32 index, s32 x, s32 y, s32 width, s32 height, u8 *text, s32 parent, s32 brother);
void func_8013B0D8_ovl5(s32 layer, s32 index, s32 x, s32 y, s32 width, s32 height, u8 *text, u32 flags, s32 pictureX,
                        s32 pictureY, s32 pictureWidth, s32 pictureHeight, s16 file, s16 palette, s32 parent,
                        s32 brother);
void func_8013CA58_ovl5(s32 layer, s32 id, s32 id2, s32 x, s32 y, s32 x2, s32 y2, s32 h, u32 colour, s16 file,
                        s16 palette);
void func_8013DCA4_ovl5(s32 layer, s32 index, s32 x, s32 y, u8 narrow); /* narrow: 60 wide, else 80 (inferred) */
void func_8013FAC8_ovl5(s32 layer, s32 index, s16 file);

/* Overlay 5's frame record (port.h's FrameRecord): func_80146D54_ovl5 hands it to the camera's set-up func_8000E538,
 * which writes the perspective's scale into it (func_800015A4, at +0x8 on the PC). */
extern FrameRecord D_8016D8F0;

#endif /* PORT_DECLS_H */
