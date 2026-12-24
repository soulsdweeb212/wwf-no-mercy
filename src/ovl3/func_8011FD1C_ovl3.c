#include "common.h"

#ifndef TARGET_PC /* on PC, port.h defines Gfx, a 16-byte command */
typedef struct {
    u32 w0;
    u32 w1;
} Gfx;
#endif

#ifdef TARGET_PC
/* PC: port_decls.h's MenuRange, the type of func_8011CE80_ovl3's x and y there. */
typedef MenuRange Range;
#else
typedef struct {
    s32 min;
    s32 max;
} Range;
#endif

typedef struct {
    s16 x, y, z;
    u16 flag;
    s16 s, t;
    u8 r, g, b, a;
} Vtx;

#ifdef TARGET_PC
/* PC: the box's points are MenuPoints; an entry's +0x68 is a row of D_8014BA98, MenuEntryStyle (its box's points at
 * +0x4); the entries are port_decls.h's MenuEntry (0xA0 bytes on the PC: its addresses from N64 +0x64 on take 8). */
typedef MenuPoint Pos;
typedef MenuEntryStyle Sub;
#else
typedef struct {
    s16 x, y, z;
    u16 flag;
} Pos;

typedef struct {
    s32 unk0;
    Pos *unk4;
} Sub;
#endif

#ifdef TARGET_PC
/* PC: a text's entry is port_decls.h's TextSlot (+0x0E its height, +0x10 its width, at other places on the PC). */
typedef TextSlot Tex;
#else
typedef struct {
    u8 pad0[0xE];
    s16 unkE;
    s16 unk10;
} Tex;
#endif

#define GW(pkt, a, b) { Gfx *_g = (Gfx *)(pkt); _g->w0 = (u32)(a); _g->w1 = (u32)(b); }

#ifdef TARGET_PC
/* PC: as above. */
typedef MenuEntry Part;
#else
typedef struct {
    u8 pad0[0x56];
    u8 unk56;
    u8 unk57;
    u8 pad58[8];
    u16 unk60;
    u16 unk62;
    u8 pad64[4];
    Sub *unk68;
} Part;
#endif

typedef struct {
    u8 b[0x18];
    s32 unk18;
} Rec;

typedef struct {
    u8 pad0[0x244C];
    Rec unk244C[4];
} S800A1974;

extern Vtx *D_80158328;
#ifdef TARGET_PC
/* PC: D_80147F62 is entry 0x1 of the picture ids D_80147F60 (port_decls.h), the one variable there. */
#define D_80147F62 (&D_80147F60[1])
/* PC: the four rows at +0x244C of D_800A1974 are D_800A3DC0, a variable of its own (port_decls.h's EntrantRow, as
 * func_800EE084_ovl1 declares it); unk244C[n].b[0] and b[1] are its unk0 and unk1. */
extern EntrantRow D_800A3DC0[];
#else
extern u16 D_80147F62[];
extern S800A1974 D_800A1974;
#endif
extern s32 D_8015B930[4][11];
extern u16 D_800BD4D0[];
extern u8 D_800A9358[];

#ifndef TARGET_PC /* on PC, the vertices' address goes into the command whole (port_dl_write_addr) */
u32 func_80034AE0(Vtx *);
#endif
void func_8000A3B8(Gfx **);
u8 *func_8000A888(s32, s32);
s32 func_8010AED8_ovl3(s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares these five */
u8 *func_800DD740_ovl1(s32);
Tex *func_800E0E04_ovl1(Gfx **, u8 *, s32);
Tex *func_800DD6C4_ovl1(s32, s32);
Tex *func_800DF3BC_ovl1(u8 *, s32);
s32 func_800E06D8_ovl1(Gfx **, s32);
#endif
void func_8011BD60_ovl3(Gfx *, s32, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8011BF68_ovl3 */
void func_8011BF68_ovl3(Vtx *, s32, s32, s32, s32);
#endif
void func_8011CA60_ovl3(Gfx **, Range *, Range *, s32, s32, s32, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8011CD58_ovl3 and func_8011CE80_ovl3 */
s32 func_8011CD58_ovl3(Tex *, Range *, s32);
void func_8011CE80_ovl3(Gfx **, Tex *, Range *, Range *, s32, s32);
#endif
void func_8011FAF0_ovl3(Gfx **, s32, s32, Pos *);

/* func_8011FD1C_ovl3 - name: drawPlayerRecords(gfx, part)
 *
 * Draws a player's page of records (inferred) for player n = +0x60 & 3: two pictures (D_80147F62[n], 0x59 + n), a
 * mark by func_8010AED8_ovl3 (character 0xF605 or 0xF606, upright), the player's state (character 0xF602 to 0xF604 by
 * D_800A1974's bytes), the wrestler's name (func_8000A888) and ten lines of D_8015B930[n] (func_8011FAF0_ovl3).
 */
void func_8011FD1C_ovl3(Gfx **arg0, Part *arg1) {
    Range x;
    Range y;
    Gfx *g;
    Pos *pos;
    Tex *tex;
    s32 n;
    s32 m;
    s32 id;
    s32 i;

    g = *arg0;
    pos = arg1->unk68->unk4;
    n = arg1->unk60 & 3;
#ifdef TARGET_PC
    /* PC: row n of D_800A3DC0, as above. */
    m = D_800A3DC0[n].unk18;
#else
    m = D_800A1974.unk244C[n].unk18;
#endif
    GW(g++, 0xFC5196A3, 0x112CFE7F);
    func_8011BD60_ovl3(g++, 0, arg1->unk56 * 0xA0 / 256);
    func_800E06D8_ovl1(&g, D_80147F62[n]);
    x.min = arg1->unk68->unk4[0].x;
    y.min = arg1->unk68->unk4[0].y;
    x.max = arg1->unk68->unk4[5].x;
    y.max = arg1->unk68->unk4[5].y;
    func_8011CA60_ovl3(&g, &x, &y, 0, 0, 0x3F, 0x3F);
    func_8011BD60_ovl3(g++, 0, arg1->unk56 * 0x50 / 256);
    func_800E06D8_ovl1(&g, n + 0x59);
    x.min = pos[8].x;
    y.min = pos[8].y;
    x.max = pos[11].x;
    y.max = pos[11].y;
    func_8011CA60_ovl3(&g, &x, &y, 0, 0, 0x20, 0x10);
    func_8000A3B8(&g);
    switch (func_8010AED8_ovl3(n)) {
    case 1:
        func_8011BD60_ovl3(g++, 0, arg1->unk56 * 0xE0 / 256);
        id = 0xF605;
        break;
    case 2:
        func_8011BD60_ovl3(g++, 0, arg1->unk56 / 2);
        id = 0xF606;
        break;
    default:
        id = 0;
        break;
    }
    if (id != 0) {
#ifdef TARGET_PC
        /* PC: the character's text goes to func_800E0E04_ovl1 as a text's key (port_decls.h, MenuKey). */
        tex = func_800E0E04_ovl1(&g, menu_key_text(func_800DD740_ovl1(id)), 0x80008000);
#else
        tex = func_800E0E04_ovl1(&g, func_800DD740_ovl1(id), 0x80008000);
#endif
        if (tex != NULL) {
            x.min = pos[0].x;
            x.max = pos[1].x;
            y.min = pos[1].y;
            y.max = pos[3].y;
            func_8011BD60_ovl3(g++, 0, arg1->unk56 * 0x50 / 256);
#ifdef TARGET_PC
            /* PC: the vertices' address through port.h's port_dl_write_addr, where the N64 writes the physical address
             * (func_80034AE0); the text's height and width by TextSlot's names (the N64 reads the width as s16). */
            port_dl_write_addr(g++, 0x01004008, D_80158328); /* VTX: 4 vertices at D_80158328 into slots 0 to 3 */
            func_8011BF68_ovl3(D_80158328++, x.min, y.min, 0, tex->height - 1);
            func_8011BF68_ovl3(D_80158328++, x.max, y.min, 0, 0);
            func_8011BF68_ovl3(D_80158328++, x.min, y.max, (s16)tex->width - 1, tex->height - 1);
            func_8011BF68_ovl3(D_80158328++, x.max, y.max, (s16)tex->width - 1, 0);
#else
            GW(g++, 0x01004008, func_80034AE0(D_80158328));
            func_8011BF68_ovl3(D_80158328++, x.min, y.min, 0, tex->unkE - 1);
            func_8011BF68_ovl3(D_80158328++, x.max, y.min, 0, 0);
            func_8011BF68_ovl3(D_80158328++, x.min, y.max, tex->unk10 - 1, tex->unkE - 1);
            func_8011BF68_ovl3(D_80158328++, x.max, y.max, tex->unk10 - 1, 0);
#endif
            GW(g++, 0x07000206, 0x604);
        }
    }
    func_8011BD60_ovl3(g++, 0, arg1->unk56);
#ifdef TARGET_PC
    /* PC: row n of D_800A3DC0, as above. */
    if (D_800A3DC0[n].unk0 == 0) {
        id = 0xF603;
    } else {
        id = 0xF602;
        if (D_800A3DC0[n].unk1 != 0) {
            id = 0xF604;
        }
    }
#else
    if (D_800A1974.unk244C[n].b[0] == 0) {
        id = 0xF603;
    } else {
        id = 0xF602;
        if (D_800A1974.unk244C[n].b[1] != 0) {
            id = 0xF604;
        }
    }
#endif
    tex = func_800DD6C4_ovl1(id, 0x30);
    if (tex != NULL) {
        x.min = pos[10].x;
        y.min = pos[10].y;
        x.max = pos[11].x;
        y.max = pos[11].y;
        func_8011CE80_ovl3(&g, tex, &x, &y, 4, func_8011CD58_ovl3(tex, &x, 0x60));
    }
#ifdef TARGET_PC
    /* PC: the name goes to func_800DF3BC_ovl1 as a text's key (port_decls.h, MenuKey). */
    tex = func_800DF3BC_ovl1(menu_key_text(func_8000A888(D_800BD4D0[m], D_800A9358[m])), 0x30);
#else
    tex = func_800DF3BC_ovl1(func_8000A888(D_800BD4D0[m], D_800A9358[m]), 0x30);
#endif
    if (tex != NULL) {
        x.min = pos[8].x;
        y.min = pos[8].y;
        x.max = pos[9].x;
        y.max = pos[9].y;
        func_8011CE80_ovl3(&g, tex, &x, &y, 4, func_8011CD58_ovl3(tex, &x, 0x60));
    }
    for (i = 0; i < 10; i++) {
        func_8011FAF0_ovl3(&g, D_8015B930[n][i], i, pos);
    }
    *arg0 = g;
}
