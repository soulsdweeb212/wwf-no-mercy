#include "common.h"

#ifndef TARGET_PC /* on PC, port.h defines Gfx, a 16-byte command */
typedef struct { u32 w0, w1; } Gfx;
#endif

#define GW(pkt, a, b) { Gfx *_g = (Gfx *)(pkt); _g->w0 = (u32)(a); _g->w1 = (u32)(b); }
#define VXY(x, y) (((u32)((y) << 18) >> 16) | ((x) << 18))
#define VST(s, t) (((u32)((t) << 21) >> 16) | ((s) << 21))

#ifndef TARGET_PC /* on PC, port_decls.h declares overlay 1's lists D_800F3748, D_800F3780, D_800F37B0 and func_800E06D8_ovl1 */
extern Gfx D_F3748[];
extern Gfx D_F3780[];
extern Gfx D_F37B0[];

s32 func_800E06D8_ovl1(Gfx **, s32);
#endif

/* func_80117344_ovl3 - name: drawAnimationFrame(gfx, frame, y)
 *
 * Draws frame frame of picture 0x65 (16 x 16 pixels each, one under another) at x 0x79 to 0x91 and height y.
 */
void func_80117344_ovl3(Gfx **arg0, s32 frame, s32 y) {
    Gfx *g = *arg0;

#ifdef TARGET_PC
    /* PC: the lists' addresses through port.h's port_dl_write_addr; the N64 writes their physical addresses. */
    port_dl_write_addr(g++, 0xDE000000, D_800F3780); /* DL: call overlay 1's list D_800F3780 */
    port_dl_write_addr(g++, 0xDE000000, D_800F3748); /* DL: call overlay 1's list D_800F3748 */
#else
    GW(g++, 0xDE000000, D_F3780);
    GW(g++, 0xDE000000, D_F3748);
#endif
    func_800E06D8_ovl1(&g, 0x65);
    GW(g++, 0x02180000, VXY(0x79, y + 16));
    GW(g++, 0x02180002, VXY(0x79, y));
    GW(g++, 0x02180004, VXY(0x91, y + 16));
    GW(g++, 0x02180006, VXY(0x91, y));
    GW(g++, 0x02140000, VST(0, frame * 16));
    GW(g++, 0x02140002, VST(15, frame * 16));
    GW(g++, 0x02140004, VST(0, frame * 16 + 15));
    GW(g++, 0x02140006, VST(15, frame * 16 + 15));
    GW(g++, 0x07000206, 0x00000604);
#ifdef TARGET_PC
    /* PC: the list's address through port_dl_write_addr, as above. */
    port_dl_write_addr(g++, 0xDE000000, D_800F37B0); /* DL: call overlay 1's list D_800F37B0 */
#else
    GW(g++, 0xDE000000, D_F37B0);
#endif
    *arg0 = g;
}
