#include "common.h"

#ifndef TARGET_PC /* on PC, port.h defines Gfx, a 16-byte command */
typedef struct {
    u32 w0;
    u32 w1;
} Gfx;
#endif

#define GW(pkt, a, b) { Gfx *_g = (Gfx *)(pkt); _g->w0 = (u32)(a); _g->w1 = (u32)(b); }

#ifdef TARGET_PC
/* PC: the entries are port_decls.h's MenuEntry (0xA0 bytes on the PC: its addresses from N64 +0x64 on take 8). */
typedef MenuEntry Obj;
#else
typedef struct {
    u8 pad0[0x60];
    u16 unk60;
    u16 unk62;
} Obj;
#endif

extern u16 D_8014E508[];
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800E0AF0_ovl1 */
s32 func_800E0AF0_ovl1(Gfx **, s32, s32, s32);
#endif

/* func_80120530_ovl3 - name: drawPartPictureRow(gfx, part)
 *
 * Draws row (+0x62 & 3) of 0x40 lines of picture D_8014E508[(+0x62 >> 2) & 3] (func_800E0AF0_ovl1) as the first or
 * the second quadrangle of the vertices loaded before (+0x60 bit 0).
 */
void func_80120530_ovl3(Gfx **arg0, Obj *arg1) {
    Gfx *g;
    s32 n;
    s32 k;

    g = *arg0;
    k = (arg1->unk62 >> 2) & 3;
    n = arg1->unk62 & 3;
    GW(g++, 0xFC5196A3, 0x112CFE7F);
    func_800E0AF0_ovl1(&g, n << 6, 0x40, D_8014E508[k]);
    if (arg1->unk60 & 1) {
        GW(g++, 0x07000206, 0x604);
    } else {
        GW(g++, 0x07080A0E, 0x80E0C);
    }
    *arg0 = g;
}
