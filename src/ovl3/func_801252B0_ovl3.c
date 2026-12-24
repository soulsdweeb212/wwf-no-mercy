#include "common.h"

#ifndef TARGET_PC /* on PC, port.h defines Gfx */
typedef struct {
    u32 w0;
    u32 w1;
} Gfx;
#endif

#define GW(pkt, a, b) { Gfx *_g = (Gfx *)(pkt); _g->w0 = (u32)(a); _g->w1 = (u32)(b); }

#ifdef TARGET_PC
/* PC: the box's points are MenuPoints; an entry's +0x68 is a row of D_8014BA98, MenuEntryStyle (its box's points at
 * +0x4); the entries are port_decls.h's MenuEntry (0xA0 bytes on the PC: its addresses from N64 +0x64 on take 8). */
typedef MenuPoint Pos;
#else
typedef struct {
    s16 x, y, z;
    u16 flag;
} Pos;
#endif

typedef struct {
    s16 x, y, z;
    u16 flag;
    s16 s, t;
    u8 r, g, b, a;
} Vtx;

#ifdef TARGET_PC
/* PC: as above. */
typedef MenuEntryStyle Sub;
#else
typedef struct {
    s32 unk0;
    Pos *unk4;
} Sub;
#endif
#define _SHIFTL(v, s, w) ((u32)(((u32)(v) & ((0x01 << (w)) - 1)) << (s)))
#define gDPSetPrimColor(pkt, m, l, r, g, b, a) \
    GW(pkt, _SHIFTL(0xFA, 24, 8) | _SHIFTL(m, 8, 8) | _SHIFTL(l, 0, 8), \
       _SHIFTL(r, 24, 8) | _SHIFTL(g, 16, 8) | _SHIFTL(b, 8, 8) | _SHIFTL(a, 0, 8))
#define gSPModifyVertex(pkt, vtx, where, val) \
    GW(pkt, _SHIFTL(0x02, 24, 8) | _SHIFTL(where, 16, 8) | _SHIFTL((vtx) * 2, 0, 16), val)
#define __gsSP1Triangle_w1(v0, v1, v2) (_SHIFTL((v0) * 2, 16, 8) | _SHIFTL((v1) * 2, 8, 8) | _SHIFTL((v2) * 2, 0, 8))
#define gSP1Quadrangle(pkt, v0, v1, v2, v3, flag) \
    GW(pkt, _SHIFTL(0x07, 24, 8) | __gsSP1Triangle_w1(v0, v1, v2), __gsSP1Triangle_w1(v0, v2, v3))

#define VST(s, t) (((s) << 21) | ((u32)((t) << 21) >> 16))

#ifdef TARGET_PC
/* PC: as above. */
typedef MenuEntry Part;
#else
typedef struct {
    u8 pad0[0x56];
    u8 unk56;
    u8 pad57[0xB];
    u16 unk62;
    u8 pad64[4];
    Sub *unk68;
} Part;
#endif

typedef struct {
    u8 pad0[0x24];
    s32 unk24;
} Ring;

typedef struct {
    u8 pad0[0x112];
    s16 unk112;
    u8 pad114[2];
    s16 unk116;
    s16 unk118;
} Game;

extern Game D_800A9478;
extern Ring D_800A10E4;
extern Vtx *D_80158328;

u32 func_80034AE0(Vtx *);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800E06D8_ovl1 */
s32 func_800E06D8_ovl1(Gfx **, s32);
#endif
s32 func_8010A070_ovl3(s32, s32);
void func_8011BD60_ovl3(Gfx *, s32, s32);
void func_8011C39C_ovl3(Vtx *, s32, s32, s32, s32, s32);
void func_801250D0_ovl3(Gfx **, s32, s32, s32, s32);

/* func_801252B0_ovl3 - name: drawRoundRobinGrid(gfx, part)
 *
 * Draws the grid of a round robin (inferred): 11 by 11 vertices 14 pixels apart from the box's first point, the
 * checkered cells, the results' pictures of resource 0x3E, and the marks of the current pair (func_801250D0_ovl3)
 * when D_800A10E4 + 0x24 is 2. With more than 8 entrants it shows 8 (or 9, scissored) from the part's +0x62.
 *
 * Terms:
 *   part  one thing on a menu screen, a 0x88-byte entry that func_80106B14_ovl3 hands to a drawing function by its kind
 *         (+0x60's high byte): +0x54 its frame count, +0x56 its opacity, +0x57 its highlight, +0x68 the address of a
 *         record whose +0x4 is the part's box (its points: x, y, s, t, an s16 each).
 */
void func_801252B0_ovl3(Gfx **arg0, Part *arg1) {
    Gfx *g;
    s32 show;
    s32 a;
    s32 b;
    s32 col0;
    s32 row0;
    s32 col1;
    s32 row1;
    s32 vrow;
    s32 vcol;
    Vtx *base;
    Pos *p;
    s32 i;
    s32 j;
    s32 k;
    s32 n;
    s32 v;
    s32 c;
    s32 t;

    g = *arg0;
    p = arg1->unk68->unk4;
    show = 0;
    if (D_800A10E4.unk24 == 2) {
        show = 1;
        a = D_800A9478.unk116;
        b = D_800A9478.unk118;
    }
    base = D_80158328;
    for (i = 0; i < 11; i++) {
        for (j = 0; j < 11; j++) {
            func_8011C39C_ovl3(D_80158328++, p->x + j * 14, p->y + i * 14, 0, 0, 0);
        }
    }
    col0 = arg1->unk62 & 0xF;
    row0 = (arg1->unk62 >> 4) & 0xF;
    if (D_800A9478.unk112 < 8) {
        row1 = D_800A9478.unk112;
        col1 = row1;
        vrow = 11;
        vcol = 1;
    } else if (arg1->unk62 & 0x8000) {
        row1 = row0 + 9;
        col1 = col0 + 9;
        vcol = 0;
        vrow = 0;
        row0--;
        col0--;
        GW(g++, 0xE7000000, 0);
        GW(g++, 0xED300128, 0x5D4304);
    } else {
        row1 = row0 + 8;
        col1 = col0 + 8;
        vrow = 11;
        vcol = 1;
    }
    for (k = 0; k < 2; k++) {
        GW(g++, 0xE7000000, 0);
        if (k == 0) {
            GW(g++, 0xFB000000, -1);
            GW(g++, 0xFC51FEA3, 0x44FE773B);
        } else {
            func_800E06D8_ovl1(&g, 0x3E);
            func_8011BD60_ovl3(g++, 0, arg1->unk56);
            GW(g++, 0xFC5196A3, 0x112CFE7F);
        }
        for (i = row0, n = vrow; i < row1; i++, n += 11) {
#ifdef TARGET_PC
            /* PC: the vertices go into the command by their address (DL_ADDR), where the N64 writes the physical
             * address that func_80034AE0 (osVirtualToPhysical) gives. */
            port_dl_write_addr(g++, 0x0101602C, &base[n]); /* VTX: 22 vertices, slots 0 to 21 */
#else
            GW(g++, 0x0101602C, func_80034AE0(&base[n]));
#endif
            for (j = col0, v = vcol; j < col1; j++, v++) {
                if (k == 0) {
                    c = ((i + j) & 1) * 0x30;
                    if (i == D_800A9478.unk116) {
                        if (j == D_800A9478.unk118) {
                            c = 0xFF;
                        } else {
                            c += 0x60;
                        }
                    } else if (j == D_800A9478.unk118) {
                        c += 0x60;
                    }
                    gDPSetPrimColor(g++, 0, 0, c, c, c, arg1->unk56);
                } else {
                    if (show && ((i == a && j == b) || (j == a && i == b))) {
                        continue;
                    }
                    t = func_8010A070_ovl3(j, i);
                    if (t == 0) {
                        continue;
                    }
                    gSPModifyVertex(g++, v, 0x14, VST(0, t * 16));
                    gSPModifyVertex(g++, v + 1, 0x14, VST(0xF, t * 16));
                    gSPModifyVertex(g++, v + 11, 0x14, VST(0, t * 16 + 0xF));
                    gSPModifyVertex(g++, v + 12, 0x14, VST(0xF, t * 16 + 0xF));
                }
                gSP1Quadrangle(g++, v, v + 1, v + 12, v + 11, 0);
            }
        }
    }
    if (show) {
        func_801250D0_ovl3(&g, a, b, col0, row0);
    }
    if (arg1->unk62 & 0x8000) {
        GW(g++, 0xE7000000, 0);
        GW(g++, 0xED000000, 0x7803C0);
    }
    *arg0 = g;
}
