#include "common.h"

#ifndef TARGET_PC /* on PC, port.h defines Gfx */
typedef struct {
    u32 w0;
    u32 w1;
} Gfx;
#endif

typedef struct {
    s32 unk0;
    void *unk4;
    s32 unk8;
    s16 unkC;
    s16 unkE;
    s16 unk10;
} Img;

#define GW(pkt, a, b) { Gfx *_g = (Gfx *)(pkt); _g->w0 = (u32)(a); _g->w1 = (u32)(b); }

void func_8000A3B8(Gfx **);
void func_800DB9E8_ovl1(Gfx **, void *, s32, s32, s32, s32, s32, s32, s32, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares these, and the lists D_800F3748 and D_800F3780 */
void func_800DC6F0_ovl1(Gfx **, s32, s16, s16, s32, u16, u16);
Img *func_800DF3BC_ovl1(s32, s32);
extern u8 D_F3748[];
extern u8 D_F3780[];
#endif

/* func_800F1240_ovl1 - name: drawTextInWidth(gfx, text, x, y, right, flags, align)
 *
 * Draws text from x to right: squeezed into that width (func_800DB9E8_ovl1) when it is wider, else as it is
 * (func_800DC6F0_ovl1); align 0x400 centres it on y.
 */
#ifdef TARGET_PC
/* PC: arg1 is the key of the text or picture to draw (port_decls.h, MenuKey), which holds a text's address whole; an
 * s32 on the N64. */
void func_800F1240_ovl1(Gfx **arg0, MenuKey arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6) {
    Gfx *g = *arg0;
    s32 w = arg4 - arg2;
    Img *p = func_800DF3BC_ovl1(arg1, arg5);

    if (p != NULL) {
        if (w < p->unk10) {
            port_dl_write_addr(g++, 0xDE000000, D_800F3780); /* DL: call the list D_800F3780 */
            port_dl_write_addr(g++, 0xDE000000, D_800F3748); /* DL: call the list D_800F3748 */
            func_8000A3B8(&g);
            if (arg6 & 0x400) {
                arg3 -= p->unkE / 2;
            }
            func_800DB9E8_ovl1(&g, p->unk4, 0, arg2, arg3, p->unk10, p->unkE, w, p->unkE, p->unkC);
        } else {
            func_800DC6F0_ovl1(&g, arg1, arg2, arg3, 0xFF, arg5, arg6);
        }
        *arg0 = g;
    }
}
#else
void func_800F1240_ovl1(Gfx **arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6) {
    Gfx *g = *arg0;
    s32 w = arg4 - arg2;
    Img *p = func_800DF3BC_ovl1(arg1, arg5);

    if (p != NULL) {
        if (w < p->unk10) {
            GW(g++, 0xDE000000, D_F3780);
            GW(g++, 0xDE000000, D_F3748);
            func_8000A3B8(&g);
            if (arg6 & 0x400) {
                arg3 -= p->unkE / 2;
            }
            func_800DB9E8_ovl1(&g, p->unk4, 0, arg2, arg3, p->unk10, p->unkE, w, p->unkE, p->unkC);
        } else {
            func_800DC6F0_ovl1(&g, arg1, arg2, arg3, 0xFF, arg5, arg6);
        }
        *arg0 = g;
    }
}
#endif
