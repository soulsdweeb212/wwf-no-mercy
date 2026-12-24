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
    s16 x, y;
    s16 s, t;
} Pos;

typedef struct {
    s32 unk0;
    Pos *unk4;
} Sub;
#endif

#ifdef TARGET_PC
/* PC: a text's entry is port_decls.h's TextSlot, which func_8011CD58_ovl3 and func_8011CE80_ovl3 take there. */
typedef TextSlot Tex;
#else
typedef struct Tex Tex;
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
    u8 pad0[0x108];
    s16 unk108;
} Game;

extern Vtx *D_80158328;
extern s32 D_800F2954;
extern Game D_800A9478;
#ifdef TARGET_PC
/* PC: D_80147F62 is entry 0x1 of the picture ids D_80147F60 (port_decls.h), the one variable there. */
#define D_80147F62 (&D_80147F60[1])
#else
extern u16 D_80147F62[];
#endif
extern u16 D_8015B8A0[];
extern u16 D_8014E40C[];
extern u16 D_8014E420[];
extern u16 D_8014E430[];

#ifndef TARGET_PC /* on PC, the vertices' address goes into the command whole (port_dl_write_addr) */
u32 func_80034AE0(Vtx *);
#endif
void func_8000A3B8(Gfx **);
void func_800DAC40_ovl1(s32, Range *, Range *);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800DD6C4_ovl1, func_800E06D8_ovl1 and func_800E0AF0_ovl1 */
Tex *func_800DD6C4_ovl1(s32, s32);
s32 func_800E06D8_ovl1(Gfx **, s32);
void func_800E0AF0_ovl1(Gfx **, s32, s32, s32);
#endif
void func_8011BD60_ovl3(Gfx *, s32, s32);
void func_8011C3D8_ovl3(Vtx *, Range *, Range *, s32, s32, s32, s32);
void func_8011CA60_ovl3(Gfx **, Range *, Range *, s32, s32, s32, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8011CD58_ovl3 and func_8011CE80_ovl3 */
s32 func_8011CD58_ovl3(Tex *, Range *, s32);
void func_8011CE80_ovl3(Gfx **, Tex *, Range *, Range *, s32, s32);
#endif

/* func_80122410_ovl3 - name: drawPlayerSettings(gfx, part)
 *
 * Draws player n's (+0x60 & 3) list of ten settings (inferred): its background, its pictures (D_80147F62[n], digit
 * row n + 1 of 0x3F), a cursor bar at line +0x62 & 0xF, and each line's texts from D_8015B8A0 (kind >> 4, value & 0xF)
 * by the tables D_8014E40C, D_8014E420 and D_8014E430. A player n at or beyond D_800F2954 gets a dark box only.
 */
void func_80122410_ovl3(Gfx **arg0, Part *arg1) {
    Range x;
    Range y;
    Gfx *g;
    Pos *pos;
    Pos *p;
    Tex *tex;
    s32 n;
    s32 i;
    s32 k;
    s32 id;
    s32 s;
    s32 t;

    g = *arg0;
    pos = arg1->unk68->unk4;
    n = arg1->unk60 & 3;
    GW(g++, 0xE7000000, 0);
    x.min = pos[4].x;
    y.min = pos[4].y;
    x.max = pos[7].x;
    y.max = pos[7].y;
    s = pos[7].s;
    t = pos[7].t;
#ifdef TARGET_PC
    /* PC: the vertices' address through port.h's port_dl_write_addr; the N64 writes the physical address (func_80034AE0). */
    port_dl_write_addr(g++, 0x01004010, D_80158328); /* VTX: 4 vertices at D_80158328 into slots 4 to 7 */
#else
    GW(g++, 0x01004010, func_80034AE0(D_80158328));
#endif
    func_8011C3D8_ovl3(D_80158328++, &x, &y, 0, 0, s, t);
    D_80158328 += 3;
    if (n >= D_800F2954) {
        GW(g++, 0xFC51FEA3, 0x44FE773B);
        GW(g++, 0xE7000000, 0);
        GW(g++, 0xFA000000, arg1->unk56 >> 2);
        GW(g++, 0x07080A0E, 0x80E0C);
        *arg0 = g;
        return;
    }
    GW(g++, 0xFC5196A3, 0x112CFE7F);
    if (func_800E06D8_ovl1(&g, D_80147F62[n]) != 0) {
        GW(g++, 0xE7000000, 0);
        func_8011BD60_ovl3(g++, 0, arg1->unk56 >> 1);
        GW(g++, 0x07080A0E, 0x80E0C);
    }
    GW(g++, 0xE7000000, 0);
    func_8011BD60_ovl3(g++, 0, arg1->unk56);
    func_800E0AF0_ovl1(&g, (n + 1) * 16, 0x10, 0x3F);
    x.min = pos[0].x;
    y.min = pos[0].y;
    x.max = pos[3].x;
    y.max = pos[3].y;
    s = pos[3].s;
    t = pos[3].t;
    func_8011CA60_ovl3(&g, &x, &y, 0, 0, s, t);
    p = arg1->unk68->unk4;
    func_800E06D8_ovl1(&g, 0x62);
    pos = &p[8];
    x.min = p[8].x;
    y.min = p[8].y + (arg1->unk62 & 0xF) * 12;
    x.max = p[13].x;
    y.max = p[13].y + (arg1->unk62 & 0xF) * 12;
    func_800DAC40_ovl1(D_800A9478.unk108, &x, &y);
    func_8011CA60_ovl3(&g, &x, &y, 0, 0, 0x60, 0x10);
    func_8000A3B8(&g);
    for (i = 0; i < 10; i++) {
        k = D_8015B8A0[n * 16 + i] >> 4;
        id = D_8015B8A0[n * 16 + i] & 0xF;
        if (k >= 2) {
            tex = func_800DD6C4_ovl1(D_8014E40C[k], D_8014E430[id] | 0x30);
            if (tex != 0) {
                x.min = pos[0].x;
                y.min = pos[0].y + i * 12;
                x.max = pos[4].x;
                y.max = pos[4].y + i * 12;
                func_8011CE80_ovl3(&g, tex, &x, &y, 0, 0x60);
            }
            tex = func_800DD6C4_ovl1(D_8014E420[id], 0x30);
            if (tex != 0) {
                x.min = pos[1].x;
                y.min = pos[1].y + i * 12;
                x.max = pos[5].x;
                y.max = pos[5].y + i * 12;
                if ((arg1->unk62 & 0xF) == i) {
                    func_800DAC40_ovl1(D_800A9478.unk108, &x, &y);
                }
                func_8011CE80_ovl3(&g, tex, &x, &y, 0, 0x10);
            }
        } else {
            tex = func_800DD6C4_ovl1(D_8014E40C[k], 0x20);
            if (tex != 0) {
                x.min = pos[0].x;
                y.min = pos[0].y + i * 12;
                x.max = pos[5].x;
                y.max = pos[5].y + i * 12;
                if ((arg1->unk62 & 0xF) == i) {
                    func_800DAC40_ovl1(D_800A9478.unk108, &x, &y);
                }
                func_8011CE80_ovl3(&g, tex, &x, &y, 0, func_8011CD58_ovl3(tex, &x, 0x78));
            }
        }
    }
    *arg0 = g;
}
