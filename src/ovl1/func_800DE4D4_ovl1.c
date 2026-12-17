#include "common.h"

#ifndef TARGET_PC /* on PC, a command is port.h's Gfx */
typedef struct {
    u32 w0;
    u32 w1;
} Gfx;
#endif

#define GW(pkt, a, b) { Gfx *_g = (Gfx *)(pkt); _g->w0 = (u32)(a); _g->w1 = (u32)(b); }
#define VXY(x, y) (((u32)((y) << 18) >> 16) | ((x) << 18))
#define VST(s, t) (((u32)((t) << 21) >> 16) | ((s) << 21))

void func_800DDFA4_ovl1(Gfx **, s32, s32, s32, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800E06D8_ovl1 and func_800E0890_ovl1 */
s32 func_800E06D8_ovl1(Gfx **, s32);
s32 func_800E0890_ovl1(Gfx **, s32, s32, s32, s32, s32);
#endif
extern s32 D_800F2950;
#ifndef TARGET_PC /* on PC, port_decls.h declares D_800F36C8, D_800F3748 and D_800F3780 */
extern u8 D_F36C8[];
extern u8 D_F3748[];
extern u8 D_F3780[];
#endif

/* func_800DE4D4_ovl1 - name: drawBanner(gfx, which, x, y, fade)
 *
 * Darkens the screen by fade (fillScreen, func_800DDFA4_ovl1, black with alpha fade), then draws a band centred on
 * (x, y) whose size grows as fade falls (half width (0x1FF - fade) / 2 * 1.5, half height (0x1FF - fade) / 8):
 * picture 0xC4 repeating and scrolling with the frame count D_800F2950, and picture 0xC0 + which over it. Each is one
 * quad set with gSPModifyVertex.
 *
 * Worth knowing:
 *   - Called by func_80107368_ovl2 (list codes 0x0Axx) and overlay 3. "Banner" is inferred.
 */
void func_800DE4D4_ovl1(Gfx **arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    s32 x[2];
    s32 y[2];
    Gfx *g = *arg0;
    s32 w;
    s32 o;

#ifdef TARGET_PC
    /* PC: the list's address goes into the command whole. */
    port_dl_write_addr(g++, 0xDE000000, D_800F36C8); /* DL: call the list D_800F36C8 */
#else
    GW(g++, 0xDE000000, D_F36C8);
#endif
    func_800DDFA4_ovl1(&g, 0, 0, 0, arg4);
#ifdef TARGET_PC
    /* PC: the lists' addresses go into the commands whole. */
    port_dl_write_addr(g++, 0xDE000000, D_800F3780); /* DL: call the list D_800F3780 */
    port_dl_write_addr(g++, 0xDE000000, D_800F3748); /* DL: call the list D_800F3748 */
#else
    GW(g++, 0xDE000000, D_F3780);
    GW(g++, 0xDE000000, D_F3748);
#endif
    w = 0x1FF - arg4;
    x[0] = arg2 - w / 2 * 480 / 320;
    x[1] = arg2 + w / 2 * 480 / 320;
    y[0] = arg3 - w / 8;
    y[1] = arg3 + w / 8;
    if (func_800E0890_ovl1(&g, 0xC4, 0, 0, 5, 5) != 0) {
        GW(g++, 0x02180000, VXY(x[0], y[0]));
        GW(g++, 0x02180002, VXY(x[1], y[0]));
        GW(g++, 0x02180004, VXY(x[0], y[1]));
        GW(g++, 0x02180006, VXY(x[1], y[1]));
        o = D_800F2950 & 0x1F;
        GW(g++, 0x02140000, VST(0x20 - o, 0));
        GW(g++, 0x02140002, VST(0xA0 - o, 0));
        GW(g++, 0x02140004, VST(0x20 - o, 0x20));
        GW(g++, 0x02140006, VST(0xA0 - o, 0x20));
        GW(g++, 0x07000206, 0x604);
    }
    if (func_800E06D8_ovl1(&g, arg1 + 0xC0) != 0) {
        GW(g++, 0x02180000, VXY(x[0], y[0]));
        GW(g++, 0x02180002, VXY(x[1], y[0]));
        GW(g++, 0x02180004, VXY(x[0], y[1]));
        GW(g++, 0x02180006, VXY(x[1], y[1]));
        GW(g++, 0x02140000, VST(0, 0));
        GW(g++, 0x02140002, VST(0x80, 0));
        GW(g++, 0x02140004, VST(0, 0x20));
        GW(g++, 0x02140006, VST(0x80, 0x20));
        GW(g++, 0x07000206, 0x604);
    }
    *arg0 = g;
}
