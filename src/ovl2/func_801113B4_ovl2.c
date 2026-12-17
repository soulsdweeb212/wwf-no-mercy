#include "common.h"

#ifndef TARGET_PC /* on PC, port.h defines Gfx */
typedef struct {
    u32 w0;
    u32 w1;
} Gfx;
#endif

#define GW(pkt, a, b) { Gfx *_g = (Gfx *)(pkt); _g->w0 = (u32)(a); _g->w1 = (u32)(b); }
#define VXY(x, y) (((u32)((y) << 18) >> 16) | ((x) << 18))

#ifndef TARGET_PC /* on PC, port_decls.h declares func_801108F8_ovl2 and func_80110820_ovl2 */
s32 func_801108F8_ovl2(Gfx **, s32);
void func_80110820_ovl2(s32);
#endif
extern u16 D_8012E400[];
#ifndef TARGET_PC /* on PC, port_decls.h declares the lists by their own addresses, D_800F3748 and D_800F3780 */
extern u8 D_F3748[];
extern u8 D_F3780[];
#endif

/* func_801113B4_ovl2 - name: drawFlashPicture(gfx, frame, size)
 *
 * Asks for the five pictures of D_8012E400 so that they are cached, then draws one of them as a quad from
 * (size + 8, 0xA0 - size / 2) to (size + 0x68, 0xA0 + size / 2): the one that frame picks (frame % 5), or, once size
 * reaches 0x1000, the one that bits 12 to 14 of size pick, at full alpha.
 *
 * Worth knowing:
 *   - With size of 0x1000 or more the function returns without drawing on odd i; i is always 5 there, so it never
 *     returns early (inferred: a leftover test).
 */
void func_801113B4_ovl2(Gfx **arg0, s32 arg1, s32 arg2) {
    Gfx *g = *arg0;
    s32 i;
    s32 k;
    s32 x1;
    s32 x2;
    s32 y1;
    s32 y2;

    for (i = 0; i < 5; i++) {
        func_80110820_ovl2(D_8012E400[i]);
    }
    if (arg2 >= 0x1000) {
        if (i & 1) {
            return;
        }
        k = (((u32)arg2 >> 12) & 7) - 1;
        GW(g++, 0xFA000000, 0xFF);
    } else {
        GW(g++, 0xFA000000, 0x80);
        k = arg1 % 5;
    }
    x1 = arg2 + 8;
    y1 = 0xA0 - arg2 / 2;
    x2 = arg2 + 0x68;
    y2 = arg2 / 2 + 0xA0;
    if (func_801108F8_ovl2(&g, D_8012E400[k]) != 0) {
        GW(g++, 0xFC5196A3, 0x112CFE7F);
#ifdef TARGET_PC
        /* PC: the lists are called by their PC addresses (port_decls.h), where the N64 writes their physical ones. */
        port_dl_write_addr(g++, 0xDE000000, D_800F3780); /* DL: call the list D_800F3780 */
        port_dl_write_addr(g++, 0xDE000000, D_800F3748); /* DL: call the list D_800F3748 */
#else
        GW(g++, 0xDE000000, D_F3780);
        GW(g++, 0xDE000000, D_F3748);
#endif
        GW(g++, 0x02180000, VXY(x1, y1));
        GW(g++, 0x02180002, VXY(x2, y1));
        GW(g++, 0x02180004, VXY(x1, y2));
        GW(g++, 0x02180006, VXY(x2, y2));
        GW(g++, 0x02140000, 0);
        GW(g++, 0x02140002, 0x08000000);
        GW(g++, 0x02140004, 0x800);
        GW(g++, 0x02140006, 0x08000800);
        GW(g++, 0x07000206, 0x604);
    }
    *arg0 = g;
}
