#include "common.h"

#ifndef TARGET_PC /* on PC, port.h defines Gfx, a 16-byte command */
typedef struct {
    u32 w0;
    u32 w1;
} Gfx;
#endif

#define GW(pkt, a, b) { Gfx *_g = (Gfx *)(pkt); _g->w0 = (u32)(a); _g->w1 = (u32)(b); }

typedef struct {
    s16 x, y, z;
    u16 flag;
    s16 s, t;
    u8 r, g, b, a;
} Vtx;

typedef struct {
    s32 min;
    s32 max;
} Range;

extern Vtx *D_80158328;
#ifndef TARGET_PC /* on PC, the vertices' address goes into the command whole (port_dl_write_addr) */
u32 func_80034AE0(void *);
#endif
void func_8011C004_ovl3(Vtx *, Range *, Range *, s32, s32, s32, s32);

/* func_8011CA60_ovl3 - name: drawQuadInRanges(gfx, x, y, s0, t0, s1, t1)
 *
 * As func_8011C948_ovl3, with the corners given as two ranges (func_8011C004_ovl3).
 */
void func_8011CA60_ovl3(Gfx **arg0, Range *arg1, Range *arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6) {
    Gfx *g = *arg0;

#ifdef TARGET_PC
    /* PC: the vertices' address through port.h's port_dl_write_addr; the N64 writes the physical address. */
    port_dl_write_addr(g++, 0x01004008, D_80158328); /* VTX: load the 4 vertices at D_80158328 */
#else
    GW(g++, 0x01004008, func_80034AE0(D_80158328));
#endif
    func_8011C004_ovl3(D_80158328++, arg1, arg2, arg3, arg4, arg5, arg6);
    GW(g++, 0x07000206, 0x604);
    D_80158328 += 3;
    *arg0 = g;
}
