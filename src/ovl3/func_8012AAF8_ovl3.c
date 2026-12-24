#include "common.h"

#ifndef TARGET_PC /* on PC, port.h defines Gfx */
typedef struct {
    u32 w0;
    u32 w1;
} Gfx;
#endif

#ifdef TARGET_PC
/* PC: x and y are MenuRanges, as the functions declared in port_decls.h take them; the entries are port_decls.h's
 * MenuEntry (0xA0 bytes on the PC: its addresses from N64 +0x64 on take 8). */
typedef MenuRange Range;
#else
typedef struct {
    s32 min;
    s32 max;
} Range;
#endif

#ifdef TARGET_PC
/* PC: Pos is a point of a part's box, port_decls.h's MenuPoint, the type of D_8014BE64's lists (z and flag here are
 * its s and t). */
typedef MenuPoint Pos;
#else
typedef struct {
    s16 x;
    s16 y;
    s16 z;
    u16 flag;
} Pos;
#endif

typedef struct {
    s16 x;
    s16 y;
    s16 z;
    u16 flag;
    s16 s;
    s16 t;
    u8 r;
    u8 g;
    u8 b;
    u8 a;
} Vtx;

typedef struct {
    s8 x;
    s8 y;
} Spot;

#ifdef TARGET_PC
/* PC: as above. */
typedef MenuEntry Part;
#else
typedef struct {
    u8 pad0[0x4A];
    u16 unk4A;
    u8 pad4C[0xA];
    u8 unk56;
    u8 unk57;
    u8 pad58[8];
    u8 unk60;
    u8 unk61;
} Part;
#endif

#define GW(pkt, a, b) { Gfx *_g = (Gfx *)(pkt); _g->w0 = (u32)(a); _g->w1 = (u32)(b); }
#define _SHIFTL(v, s, w) ((u32)(((u32)(v) & ((1 << (w)) - 1)) << (s)))
#define TRI(v0, v1, v2) (_SHIFTL((v0) * 2, 16, 8) | _SHIFTL((v1) * 2, 8, 8) | _SHIFTL((v2) * 2, 0, 8))
#define gSPVertex(pkt, v, n, v0) GW(pkt, _SHIFTL(1, 24, 8) | _SHIFTL(n, 12, 8) | _SHIFTL((v0) + (n), 1, 7), v)
#define gSP1Quadrangle(pkt, v0, v1, v2, v3) GW(pkt, _SHIFTL(7, 24, 8) | TRI(v0, v1, v2), TRI(v0, v2, v3))

extern Vtx *D_80158328;
extern u8 D_8014FA0C[][6];
extern s8 D_8014F8C8[][7];
extern Spot D_8014F874[];
extern Spot D_8014F87A[];
extern Spot D_8014F884[];
extern Spot D_8014F892[];
extern Spot D_8014F89A[];
#ifdef TARGET_PC
/* PC: D_8014BE98 is entry 13 of the table D_8014BE64, which port_decls.h declares. */
#define D_8014BE98 D_8014BE64[13]
/* PC: D_80147F78 is entry 0xC of the picture ids D_80147F60 (port_decls.h), the one variable there. */
#define D_80147F78 (D_80147F60[0xC])
#else
extern Pos *D_8014BE98;
extern u16 D_80147F78;
#endif

u32 func_80034AE0(void *);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800E06D8_ovl1 */
s32 func_800E06D8_ovl1(Gfx **, s32);
#endif
void func_8011BD60_ovl3(Gfx *, s32, s32);
void func_8011C004_ovl3(Vtx *, Range *, Range *, s32, s32, s32, s32);
void func_80122FBC_ovl3(Gfx **, Part *, Pos *);
void func_8012AA4C_ovl3(Spot *, Range *, Range *, s32);

/* func_8012AAF8_ovl3 - name: drawScoreDigits(gfx, part)
 *
 * Draws a row of up to seven picture cells (picture D_80147F78) by the row of D_8014F8C8 that D_8014FA0C names for
 * the part's +0x61 (inferred: a score in digits); one wide cell when the row's first is 5 or more.
 *
 * Terms:
 *   part  one thing on a menu screen, a 0x88-byte entry that func_80106B14_ovl3 hands to a drawing function by its kind
 *         (+0x60's high byte): +0x54 its frame count, +0x56 its opacity, +0x57 its highlight, +0x68 the address of a
 *         record whose +0x4 is the part's box (its points: x, y, s, t, an s16 each).
 */
void func_8012AAF8_ovl3(Gfx **arg0, Part *arg1) {
    Range a; /* a and b are not used: 0x10 bytes of the stack frame in the ROM */
    Range b;
    Range x;
    Range y;
    Gfx *g;
    Vtx *v;
    Spot *spot;
    s8 *row;
    s32 id;
    s32 n;
    s32 count;
    s32 i;
    s32 s;

    g = *arg0;
    n = 0;
#ifdef TARGET_PC
    /* PC: the N64 reads the byte +0x61, the low byte of the u16 at +0x60 */
    id = arg1->unk60 & 0xFF;
#else
    id = arg1->unk61;
#endif
    GW(g++, 0xFC5196A3, 0x112CFE7F);
    if (arg1->unk4A & 8) {
        func_8011BD60_ovl3(g++, 0x80, arg1->unk56 >> 1);
    } else if (arg1->unk57 != 0) {
        GW(g++, 0xFA000000, arg1->unk56);
    } else {
        func_80122FBC_ovl3(&g, arg1, D_8014BE98);
        GW(g++, 0xFA000000, arg1->unk56 | 0x6FFF00);
    }
    row = D_8014F8C8[D_8014FA0C[id][1]];
    v = D_80158328;
    if (row[0] >= 5) {
        if (arg1->unk57 != 0) {
            x.min = -0x17;
            x.max = 0x17;
            y.min = -6;
            y.max = 6;
        } else {
            x.min = -0x1B;
            x.max = 0x1B;
            y.min = -7;
            y.max = 7;
        }
        func_8011C004_ovl3(D_80158328++, &x, &y, 0x4B, 0, 0x7D, 0x10);
        n += 4;
        D_80158328 += 3;
        if (func_800E06D8_ovl1(&g, D_80147F78) != 0) {
#ifdef TARGET_PC
            /* PC: the vertices go into the command by their address (DL_ADDR), where the N64 writes the physical
             * address that func_80034AE0 (osVirtualToPhysical) gives; the first word is the one gSPVertex builds. */
            port_dl_write_addr(g++, _SHIFTL(1, 24, 8) | _SHIFTL(n, 12, 8) | _SHIFTL(n, 1, 7),
                               v); /* VTX: n vertices, slots 0 to n - 1 */
#else
            gSPVertex(g++, func_80034AE0(v), n, 0);
#endif
            gSP1Quadrangle(g++, 0, 1, 3, 2);
        }
    } else {
        if (row[3] < -3) {
            spot = D_8014F874;
            count = 3;
        } else if (row[4] < -3) {
            spot = D_8014F892;
            count = 4;
        } else if (row[5] < -3) {
            spot = D_8014F87A;
            count = 5;
        } else if (row[6] < -3) {
            spot = D_8014F89A;
            count = 6;
        } else {
            spot = D_8014F884;
            count = 7;
        }
        for (i = 0; i < count; i++, spot++) {
            if (arg1->unk57 != 0) {
                func_8012AA4C_ovl3(spot, &x, &y, 0);
            } else {
                func_8012AA4C_ovl3(spot, &x, &y, 1);
            }
            if (row[i] < 0) {
                s = ~row[i] * 25;
                func_8011C004_ovl3(D_80158328++, &x, &y, s, 0, s + 25, 0x10);
                D_80158328 += 3;
            } else {
                s = row[i] * 25;
                func_8011C004_ovl3(D_80158328++, &x, &y, s, 0x10, s + 25, 0x20);
                D_80158328 += 3;
            }
            n += 4;
        }
        if (func_800E06D8_ovl1(&g, D_80147F78) != 0) {
#ifdef TARGET_PC
            /* PC: the vertices' address, as above. */
            port_dl_write_addr(g++, _SHIFTL(1, 24, 8) | _SHIFTL(n, 12, 8) | _SHIFTL(n, 1, 7),
                               v); /* VTX: n vertices, slots 0 to n - 1 */
#else
            gSPVertex(g++, func_80034AE0(v), n, 0);
#endif
            for (i = 0; i < count; i++) {
                gSP1Quadrangle(g++, i * 4, i * 4 + 1, i * 4 + 3, i * 4 + 2);
            }
        }
    }
    GW(g++, 0xE7000000, 0);
    *arg0 = g;
}
