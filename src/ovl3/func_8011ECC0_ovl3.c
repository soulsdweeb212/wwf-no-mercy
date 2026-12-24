#include "common.h"

#ifndef TARGET_PC /* on PC, port.h defines Gfx, a 16-byte command */
typedef struct {
    u32 w0;
    u32 w1;
} Gfx;
#endif

#define GW(pkt, a, b) { Gfx *_g = (Gfx *)(pkt); _g->w0 = (u32)(a); _g->w1 = (u32)(b); }

typedef struct {
    s32 min;
    s32 max;
} Range;

typedef struct {
    Range y;
    Range x;
} Box;

#ifdef TARGET_PC
/* PC: D_80147F76 is entry 0xB of the picture ids D_80147F60 (port_decls.h), the one variable there. */
#define D_80147F76 (D_80147F60[0xB])
/* port_decls.h declares the list D_8014A930 and func_800E06D8_ovl1. */
#else
extern u16 D_80147F76;
extern u8 D_14A930[];
s32 func_800E06D8_ovl1(Gfx **, s32);
#endif
void func_8011E83C_ovl3(Gfx **, Box *, s32);

/* func_8011ECC0_ovl3 - name: drawFrameInRanges(gfx, frame, x, y)
 *
 * As func_8011EBB0_ovl3, with the box given as ranges.
 */
void func_8011ECC0_ovl3(Gfx **arg0, s32 arg1, Range *arg2, Range *arg3) {
    Box b;
    Gfx *g;

    g = *arg0;
    if (func_800E06D8_ovl1(&g, D_80147F76) != 0) {
        b.y.min = arg3->min;
        b.y.max = arg3->max;
        b.x.min = arg2->min;
        b.x.max = arg2->max;
        func_8011E83C_ovl3(&g, &b, arg1);
#ifdef TARGET_PC
        /* PC: the list's address through port.h's port_dl_write_addr; the N64 writes its physical address D_14A930. */
        port_dl_write_addr(g++, 0xDE000000, D_8014A930); /* DL: call the list D_8014A930 */
#else
        GW(g++, 0xDE000000, D_14A930);
#endif
        *arg0 = g;
    }
}
