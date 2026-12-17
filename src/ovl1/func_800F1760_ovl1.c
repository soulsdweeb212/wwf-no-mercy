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

typedef struct {
    u8 pad0[0x18];
    s32 unk18;
    s32 unk1C;
    s32 unk20;
} S80097EC0;

#define _SHIFTL(v, s, w) ((u32)(((u32)(v) & ((1 << (w)) - 1)) << (s)))
#define GW(pkt, a, b) { Gfx *_g = (Gfx *)(pkt); _g->w0 = (u32)(a); _g->w1 = (u32)(b); }
#define VXY(x, y) (((u32)((y) << 18) >> 16) | ((x) << 18))

void func_8000A3B8(Gfx **);
void func_800DACD8_ovl1(Gfx **, void *, s32, s32, s32, s32, s32, s32, s32);
void func_800DB9E8_ovl1(Gfx **, void *, s32, s32, s32, s32, s32, s32, s32, s32);
#ifdef TARGET_PC
/* PC: port_decls.h declares func_800DC6F0_ovl1, func_800DF3BC_ovl1 and func_800E06D8_ovl1. func_800F1634_ovl1
 * returns the address of the text it writes, as its definition does. */
s8 *func_800F1634_ovl1(s32);
#else
void func_800DC6F0_ovl1(Gfx **, void *, s16, s16, s32, s32, s32);
Img *func_800DF3BC_ovl1(s32, s32);
s32 func_800E06D8_ovl1(Gfx **, s32);
s32 func_800F1634_ovl1(s32);
#endif
extern S80097EC0 D_80097EC0;
extern u8 D_80103818[];
#ifndef TARGET_PC /* on PC, port_decls.h declares the display lists D_800F3748 and D_800F3780 (overlay 1's data) */
extern u8 D_F3748[];
extern u8 D_F3780[];
#endif

/* func_800F1760_ovl1 - name: drawScoreBox(gfx, x, y, big)
 *
 * Draws picture 0x1D9 as a box (bit 0 of big: 0x48 by 0x30, else 0x30 by 0x20) and in it the number D_80097EC0 + 0x18
 * (func_800F1634_ovl1); in the big box also +0x20 and +0x1C (unless it is -1) and the text D_80103818.
 *
 * Worth knowing:
 *   - That the numbers are scores is inferred (func_800EF190_ovl1 counts +0x18's neighbours up).
 */
void func_800F1760_ovl1(Gfx **arg0, s32 arg1, s32 arg2, s32 arg3) {
    Gfx *g = *arg0;
    Img *p;
    s32 w;
    s32 h;

#ifdef TARGET_PC
    /* PC: the display lists' addresses go through DL_ADDR. */
    port_dl_write_addr(g++, 0xDE000000, D_800F3780); /* DL: call the list D_800F3780 */
    port_dl_write_addr(g++, 0xDE000000, D_800F3748); /* DL: call the list D_800F3748 */
#else
    GW(g++, 0xDE000000, D_F3780);
    GW(g++, 0xDE000000, D_F3748);
#endif
    GW(g++, 0xE3000C00, 0x80000);
    if (func_800E06D8_ovl1(&g, 0x1D9) != 0) {
        if (arg3 & 1) {
            w = 0x48;
            h = 0x30;
        } else {
            w = 0x30;
            h = 0x20;
        }
        GW(g++, 0x02180000, VXY(arg1, arg2));
        GW(g++, 0x02180002, VXY(arg1 + w, arg2));
        GW(g++, 0x02180004, VXY(arg1, arg2 + h));
        GW(g++, 0x02180006, VXY(arg1 + w, arg2 + h));
        GW(g++, 0x02140000, 0);
        GW(g++, 0x02140002, 0x06000000);
        GW(g++, 0x02140004, 0x400);
        GW(g++, 0x02140006, 0x06000400);
        GW(g++, 0x07000206, 0x604);
    }
    func_8000A3B8(&g);
#ifdef TARGET_PC
    /* PC: the text's address is a pointer, which the key holds whole (port_decls.h, MenuKey). */
    p = func_800DF3BC_ovl1(menu_key_text(func_800F1634_ovl1(D_80097EC0.unk18)), 0x8030);
#else
    p = func_800DF3BC_ovl1(func_800F1634_ovl1(D_80097EC0.unk18), 0x8030);
#endif
    if (p != NULL) {
        if (arg3 & 1) {
            arg1 += 0x54;
            arg2 += 8;
            h = 0x28;
        } else {
            arg1 += 0x38;
            arg2 += 4;
            h = 0x18;
        }
        func_800DB9E8_ovl1(&g, p->unk4, 0, arg1, arg2, p->unk10, p->unkE, p->unk10, h, p->unkC);
    }
    GW(g++, 0xE3000C00, 0);
    if ((arg3 & 1) && D_80097EC0.unk1C != -1) {
#ifdef TARGET_PC
        /* PC: as above. */
        p = func_800DF3BC_ovl1(menu_key_text(func_800F1634_ovl1(D_80097EC0.unk20)), 0x8030);
#else
        p = func_800DF3BC_ovl1(func_800F1634_ovl1(D_80097EC0.unk20), 0x8030);
#endif
        if (p != NULL) {
            func_800DACD8_ovl1(&g, p->unk4, 0, arg1, arg2 - 0x40, p->unkC, p->unkE, p->unk10, p->unkE);
        }
#ifdef TARGET_PC
        /* PC: as above. */
        p = func_800DF3BC_ovl1(menu_key_text(func_800F1634_ovl1(D_80097EC0.unk1C)), 0x8030);
#else
        p = func_800DF3BC_ovl1(func_800F1634_ovl1(D_80097EC0.unk1C), 0x8030);
#endif
        if (p != NULL) {
            func_800DACD8_ovl1(&g, p->unk4, 0, arg1, arg2 - 0x28, p->unkC, p->unkE, p->unk10, p->unkE);
        }
#ifdef TARGET_PC
        /* PC: as above. */
        func_800DC6F0_ovl1(&g, menu_key_text(D_80103818), arg1 - 8, arg2 - 0x28, 0xFF, 0x8030, 0x100);
#else
        func_800DC6F0_ovl1(&g, D_80103818, arg1 - 8, arg2 - 0x28, 0xFF, 0x8030, 0x100);
#endif
    }
    *arg0 = g;
}
