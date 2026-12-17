#include "common.h"

typedef struct {
    u32 w0;
    u32 w1;
} Gfx;

typedef struct {
    s32 unk0;
    u16 unk4;
    u16 unk6;
} Tex;

typedef struct {
    u8 pad0[0xE4];
    u16 unkE4;
    s16 unkE6;
    u8 padE8[4];
    s16 unkEC;
} Unk80111CCC;

#define GW(pkt, a, b) { Gfx *_g = (Gfx *)(pkt); _g->w0 = (u32)(a); _g->w1 = (u32)(b); }

void func_800DB2A4_ovl1(Gfx **, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
Tex *func_800F068C_ovl1(s32, s32 *, u8 **);

/* func_80111CCC_ovl2 - name: drawSpinningPicture(gfx, picture)
 *
 * Draws picture +0xEC of overlay 1's set of 60 (func_800F068C_ovl1) rotated and scaled at the centre of the screen
 * (func_800DB2A4_ovl1), its palette loaded first. +0xE4 is the size, +0xE6 squeezes it.
 *
 * Worth knowing:
 *   - func_800F068C_ovl1 is defined to return nothing and to take its out-parameters as s32s; the N64 caller reads
 *     the picture it leaves in v0.
 */
void func_80111CCC_ovl2(Gfx **arg0, Unk80111CCC *arg1) {
    s32 tex;
    u8 *pal;
    Gfx *g = *arg0;
    Tex *p;
    s32 w;
    s32 h;

    GW(g++, 0xE3000C00, 0x80000);
    GW(g++, 0xFC5196A3, 0x112CFE7F);
    GW(g++, 0xFA000000, 0xFF);
    GW(g++, 0xFB000000, 0);
    if (arg1->unkE6 != 0) {
        w = (arg1->unkE4 + arg1->unkE4 * arg1->unkE6) * 0x1E0 / 320;
        h = arg1->unkE4 * (8 - arg1->unkE6) / 8;
    } else {
        w = arg1->unkE4 * 0x1E0 / 320;
        h = arg1->unkE4;
    }
    p = func_800F068C_ovl1(arg1->unkEC, &tex, &pal);
    if (p != NULL) {
        GW(g++, 0xFD100000, pal - 0x80000000);
        GW(g++, 0xE8000000, 0);
        GW(g++, 0xF5000100, 0x07000000);
        GW(g++, 0xE6000000, 0);
        GW(g++, 0xF0000000, 0x0703C000);
        GW(g++, 0xE7000000, 0);
        func_800DB2A4_ovl1(&g, tex, 0, 0xF0, 0x78, p->unk4, p->unk6, w, h, p->unk4, 0);
    }
    *arg0 = g;
}
