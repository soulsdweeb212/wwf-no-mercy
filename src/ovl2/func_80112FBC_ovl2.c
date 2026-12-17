#include "common.h"

#ifndef TARGET_PC /* on PC, port.h defines Gfx */
typedef struct { u32 w0, w1; } Gfx;
#endif

#define GW(pkt, a, b) { Gfx *_g = (Gfx *)(pkt); _g->w0 = (u32)(a); _g->w1 = (u32)(b); }

#ifndef TARGET_PC /* on PC, port_decls.h declares the lists by their own addresses (D_800F3748, ...) */
extern Gfx D_12E360[];
extern Gfx D_12E3A0[];
extern Gfx D_131398[];
extern Gfx D_F3748[];
extern Gfx D_F3780[];
#endif

void func_800DDEA4_ovl1(Gfx **, s32, s32, s32, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_80110820_ovl2 */
u8 *func_80110820_ovl2(s32);
#endif

/* func_80112FBC_ovl2 - name: drawLetterbox(gfx)
 *
 * Draws picture 0xC5 across the middle of the screen (from y 0x18 to 0xD8) and fills the bars above and below it,
 * and a strip at the right edge, with func_800DDEA4_ovl1.
 */
void func_80112FBC_ovl2(Gfx **arg0) {
    Gfx *g = *arg0;
    u8 *img;

    img = func_80110820_ovl2(0xC5);
    if (img != NULL) {
#ifdef TARGET_PC
        /* PC: the lists are called by their PC addresses (port_decls.h), where the N64 writes their physical ones. */
        port_dl_write_addr(g++, 0xDE000000, D_800F3780); /* DL: call the list D_800F3780 */
        port_dl_write_addr(g++, 0xDE000000, D_800F3748); /* DL: call the list D_800F3748 */
        port_dl_write_addr(g++, 0xDE000000, D_80131398); /* DL: call the list D_80131398 */
        port_dl_write_addr(g++, 0xDE000000, D_8012E3A0); /* DL: call the list D_8012E3A0 */
#else
        GW(g++, 0xDE000000, D_F3780);
        GW(g++, 0xDE000000, D_F3748);
        GW(g++, 0xDE000000, D_131398);
        GW(g++, 0xDE000000, D_12E3A0);
#endif
#ifdef TARGET_PC
        /* PC: the texels' address goes into the command (DL_ADDR), where the N64 writes their physical address (img +
         * 0x80000030 wraps to it). They follow the picture's 16-byte header and its 16 colours. */
        port_dl_write_addr(g++, 0xFD500000, img + 0x30); /* SETTIMG: the texels, loaded as 16-bit words */
#else
        GW(g++, 0xFD500000, img + 0x80000030);
#endif
        GW(g++, 0xF5500000, 0x07000000);
        GW(g++, 0xE6000000, 0);
        GW(g++, 0xF3000000, 0x073FF100);
        GW(g++, 0xE7000000, 0);
        GW(g++, 0xF5401000, 0);
        GW(g++, 0xF2000000, 0x001FC07C);
        GW(g++, 0x02180000, 0xFFC00060);
        GW(g++, 0x02180002, 0x07C00060);
        GW(g++, 0x02180004, 0xFFC00360);
        GW(g++, 0x02180006, 0x07C00360);
        GW(g++, 0x02140000, 0);
        GW(g++, 0x02140002, 0x10000000);
        GW(g++, 0x02140004, 0x00000400);
        GW(g++, 0x02140006, 0x10000400);
        GW(g++, 0x07000206, 0x00000604);
#ifdef TARGET_PC
        /* PC: the lists by their PC addresses, as above. */
        port_dl_write_addr(g++, 0xDE000000, D_8012E360); /* DL: call the list D_8012E360 */
#else
        GW(g++, 0xDE000000, D_12E360);
#endif
        GW(g++, 0xFCFFFFFF, 0xFFFDF6FB);
        func_800DDEA4_ovl1(&g, 0x1F0, 0, 0x1DF, 0xEF);
        func_800DDEA4_ovl1(&g, 0, 0, 0x1DF, 0x18);
        func_800DDEA4_ovl1(&g, 0, 0xD8, 0x1DF, 0xEF);
        *arg0 = g;
    }
}
