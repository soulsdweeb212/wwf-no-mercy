#include "common.h"

#ifndef TARGET_PC /* on PC, port.h defines Gfx, a 16-byte command */
typedef struct {
    u32 w0;
    u32 w1;
} Gfx;
#endif

#define GW(pkt, a, b) { Gfx *_g = (Gfx *)(pkt); _g->w0 = (u32)(a); _g->w1 = (u32)(b); }

typedef struct {
    u8 pad0[0x104];
    s32 unk104;
    u8 pad108[0xA];
    s16 unk112;
} Game;

extern Game D_800A9478;

typedef struct {
    u8 pad0[0x34];
    s32 unk34;
} Career;

extern Career D_800AA050;

typedef struct {
    u8 pad0[0xD0];
    u8 unkD0;
} S800BD4D0;

#ifdef TARGET_PC
/* PC: D_800BD4D0 is 0xD0 bytes; the byte at its +0xD0 is the variable D_800BD5A0 (as the developer boot's table). */
extern u8 D_800BD5A0;
#else
extern S800BD4D0 D_800BD4D0;
#endif
extern s32 D_800457AC;
#ifdef TARGET_PC
/* PC: D_80147F7A is entry 0xD of overlay 3's picture ids D_80147F60 (port_decls.h; docs/port.md, "Names inside other
 * objects"). */
#define D_80147F7A (D_80147F60[0xD])
#else
extern u16 D_80147F7A;
#endif
extern s32 D_80149D68[][10];
extern s32 D_80149E80[][10];
#ifndef TARGET_PC /* on PC, port_decls.h declares overlay 1's lists D_800F3780 and D_800F37B0, and func_801091F0_ovl3 */
extern u8 D_F3780[];
extern u8 D_F37B0[];

s32 func_801091F0_ovl3(void);
#endif
void func_8000A3B8(Gfx **);
s32 func_80116194_ovl3(Gfx **, s32, s32);
void func_80115C28_ovl3(Gfx **, s32, s32);
void func_80115E0C_ovl3(Gfx **, s32, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800DC3C0_ovl1 */
void func_800DC3C0_ovl1(Gfx **, s32, s16, s16, s16, s32, u16);
#endif

/* func_8011649C_ovl3 - name: drawMatchCard(gfx, unused, alpha, scale)
 *
 * Draws the match's card: its pictures (func_80116194_ovl3), the kind and names (func_80115C28_ovl3,
 * func_80115E0C_ovl3), picture D_80147F7A scaled by scale, and a mark for the current record (0x458E, from D_80149D68
 * or D_80149E80).
 */
void func_8011649C_ovl3(Gfx **arg0, s32 arg1, s32 arg2, s32 arg3) {
    Gfx *g = *arg0;
    s32 x;
    s32 y;
    s32 n;

    x = func_80116194_ovl3(&g, 0xC8, arg2);
#ifdef TARGET_PC
    /* PC: the list's address through port.h's port_dl_write_addr; the N64 writes its physical address. */
    port_dl_write_addr(g++, 0xDE000000, D_800F3780); /* DL: call overlay 1's list D_800F3780 */
#else
    GW(g++, 0xDE000000, D_F3780);
#endif
    func_8000A3B8(&g);
    func_80115C28_ovl3(&g, x, 0xAA);
    func_80115E0C_ovl3(&g, x, 0xA0);
    y = 0x23;
    if (D_800A9478.unk104 & 0x80) {
        y = (D_800A9478.unk104 & 4) ? 0x39 : 0x30;
    } else if (D_800A9478.unk104 & 4) {
        y = 0x2B;
    }
    func_800DC3C0_ovl1(&g, D_80147F7A, x, y + 0xA0, arg3 * 0.8, 0, 0xC00);
    n = 0;
    if (D_800AA050.unk34 >= 0) {
        if (func_801091F0_ovl3() == 3) {
            if (D_800457AC == D_800A9478.unk112 - 2) {
#ifdef TARGET_PC
                /* PC: D_800BD5A0 (see above) */
                n = D_80149E80[D_800AA050.unk34][D_800BD5A0];
#else
                n = D_80149E80[D_800AA050.unk34][D_800BD4D0.unkD0];
#endif
            }
        } else {
#ifdef TARGET_PC
            /* PC: D_800BD5A0 (see above) */
            n = D_80149D68[D_800AA050.unk34][D_800BD5A0];
#else
            n = D_80149D68[D_800AA050.unk34][D_800BD4D0.unkD0];
#endif
        }
    }
    if (n != 0) {
        GW(g++, 0xFA000000, 0xFF);
        func_800DC3C0_ovl1(&g, 0x458E, n, 0xAA, 0xC0, 0, 0xC00);
    }
#ifdef TARGET_PC
    /* PC: the list's address through port_dl_write_addr, as above. */
    port_dl_write_addr(g++, 0xDE000000, D_800F37B0); /* DL: call overlay 1's list D_800F37B0 */
#else
    GW(g++, 0xDE000000, D_F37B0);
#endif
    *arg0 = g;
}
