#include "common.h"

#ifndef TARGET_PC /* on PC, port.h defines Gfx, a 16-byte command */
typedef struct {
    u32 w0;
    u32 w1;
} Gfx;
#endif

#define GW(pkt, a, b) { Gfx *_g = (Gfx *)(pkt); _g->w0 = (u32)(a); _g->w1 = (u32)(b); }

void func_800DB0D0_ovl1(Gfx *, s32, s32, s32, s32, s32, s32, s32, s32, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800E0890_ovl1 */
s32 func_800E0890_ovl1(Gfx **, s32, s32, s32, s32, s32);
#endif
extern u16 D_800F612C[][2];
#ifndef TARGET_PC /* on PC, port_decls.h declares the display list D_800F3780 */
extern u8 D_F3780[];
#endif

/* func_8010719C_ovl2 - name: drawPictureStrip(gfx, which)
 *
 * Draws one, two or three pictures side by side (which 0x15: three, 0x16: two, else one), each a resource id from
 * D_800F612C, loaded with func_800E0890_ovl1 and drawn as a rectangle (func_800DB0D0_ovl1). Called by
 * func_80107368_ovl2 for the list items whose code is 0x7Bxx.
 *
 * Worth knowing:
 *   - It passes func_800DB0D0_ovl1 the cursor itself (g++), where that function takes the address of a cursor
 *     (Gfx **): func_800DB0D0_ovl1 then reads the next free command as a cursor and writes its commands where that
 *     points. This is in the ROM (lw a0, 0x30(sp) before the jal). Unless the slot already holds a cursor, the N64
 *     writes to a stray address, so the path is likely never taken (inferred).
 */
void func_8010719C_ovl2(Gfx **arg0, s32 arg1) {
    s32 pad[2];
    Gfx *g = *arg0;
    s32 n;
    s32 w;
    s32 i;

#ifdef TARGET_PC
    /* PC: the command holds the list's address whole (port.h). */
    port_dl_write_addr(g++, 0xDE000000, D_800F3780); /* DL: call the list D_800F3780 */
#else
    GW(g++, 0xDE000000, D_F3780);
#endif
    switch (arg1) {
    case 0x15:
        arg1 = 0;
        n = 3;
        w = 0x18;
        break;
    case 0x16:
        arg1 = 0;
        n = 2;
        w = 0x20;
        break;
    default:
        n = 1;
        w = 0x40;
        break;
    }
    for (i = 0; i < n; i++) {
        if (func_800E0890_ovl1(&g, D_800F612C[arg1 + i][0], 1, 0, 6, 0) != 0) {
            func_800DB0D0_ovl1(g++, 0, (i << 7) / n + 0xB0, 0x40, ((i + 1) << 7) / n + 0xB0, 0x60, 0x40 - w, 0, w + 0x3F, 0x1F);
        }
    }
    *arg0 = g;
}
