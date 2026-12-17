#include "common.h"

#ifndef TARGET_PC /* on PC, port.h defines Gfx */
typedef struct {
    u32 w0;
    u32 w1;
} Gfx;
#endif

typedef struct {
    u32 unk0;
    u32 unk4;
    u16 unk8;
} Model;

#define GW(pkt, a, b) { Gfx *_g = (Gfx *)(pkt); _g->w0 = (u32)(a); _g->w1 = (u32)(b); }
#define _SHIFTL(v, s, w) ((u32)(((u32)(v) & ((1 << (w)) - 1)) << (s)))

s32 func_8011C03C_ovl2(Gfx **, Model *, s32);
extern Model D_80131930;

/* func_8011C32C_ovl2 - name: drawModel80131930(gfx)
 *
 * The same for the model D_80131930 at frame 0.
 */
void func_8011C32C_ovl2(Gfx **arg0) {
    Gfx *g = *arg0;

    GW(g++, 0xDE000000, D_80131930.unk0);
    GW(g++, _SHIFTL(0x01, 24, 8) | _SHIFTL(D_80131930.unk8, 12, 8) | _SHIFTL(D_80131930.unk8, 1, 7), D_80131930.unk4);
    if (func_8011C03C_ovl2(&g, &D_80131930, 0) != 0) {
        GW(g++, 0x07000206, 0x604);
    }
    *arg0 = g;
}
