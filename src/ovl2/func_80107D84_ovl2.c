#include "common.h"

#ifndef TARGET_PC /* on PC, port.h defines Gfx, a 16-byte command */
typedef struct {
    u32 w0;
    u32 w1;
} Gfx;
#endif

typedef struct Img Img;

#define GW(pkt, a, b) { Gfx *_g = (Gfx *)(pkt); _g->w0 = (u32)(a); _g->w1 = (u32)(b); }

void func_8000A3B8(Gfx **);
#ifdef TARGET_PC
/* PC: port_decls.h declares func_8000A8E0, which returns the address of a text (a wrestler's record + 0x20).
 * func_8003D7C0 counts a text's characters, with the type of its definition. */
s32 func_8003D7C0(s8 *text);
#else
s32 func_8000A8E0(s32, s32);
s32 func_8003D7C0(s32);
#endif
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800DD740_ovl1 and func_800DF3BC_ovl1 */
s32 func_800DD740_ovl1(s32);
Img *func_800DF3BC_ovl1(s32, s32);
#endif
void func_80107AD0_ovl2(Gfx **, Img *, s32, s32, s32, s32);
s32 func_80107C08_ovl2(s32, s32);
s32 func_8010CAFC_ovl2(s32);
s32 func_8010CB10_ovl2(s32);
#ifdef TARGET_PC
/* PC: D_800AA084 is the s32 at +0x34 of overlay 4's D_800AA050, the only variable there (docs/port.md, "Names inside
 * other objects"). */
extern s32 D_800AA050[];
#define D_800AA084 D_800AA050[0x34 / 4]
#else
extern s32 D_800AA084;
#endif
extern s32 D_80106260;
#ifndef TARGET_PC /* on PC, port_decls.h declares D_80125150, a display list */
extern u8 D_80125150[];
#endif
extern u16 D_801254F0[];

/* func_80107D84_ovl2 - name: drawNamePlate(gfx, x, y, alpha, name, secondName, cacheFlags, flags)
 *
 * Draws the name (and secondName, when it is not 0, above it) at (x, y) with alpha, through overlay 1's text cache
 * (func_800DF3BC_ovl1) and func_80107AD0_ovl2; with flag 0x200 a mark (overlay 1's code 0xF0EF) above the name
 * instead. Then, unless flag 0x200 is set, a title's picture (func_80107C08_ovl2) or the wrestler's second text
 * (func_8000A8E0, when it is not empty).
 *
 * Worth knowing:
 *   - name and secondName are text keys; the N64 passes them in s32s.
 */
#ifdef TARGET_PC
/* PC: the two texts come as their keys (MenuKey, port_decls.h), which the N64 passes in s32s, and the text addresses
 * that func_800DD740_ovl1 and func_8000A8E0 return become keys too; the list's address goes into its command whole
 * (port.h). */
void func_80107D84_ovl2(Gfx **arg0, s32 arg1, s32 arg2, s32 arg3, MenuKey name, MenuKey secondName, s32 arg6,
                        s32 arg7) {
    Gfx *g = *arg0;
    s32 a;
    s32 b;
    u8 *r;
    s32 k;

    GW(g++, 0xFA000000, arg3 & 0xFF);
    port_dl_write_addr(g++, 0xDE000000, D_80125150); /* DL: call the list D_80125150 */
    func_8000A3B8(&g);
    if (secondName != 0) {
        if (arg7 & 0x100) {
            func_80107AD0_ovl2(&g, func_800DF3BC_ovl1(secondName, arg6 | 0x8000), arg1, arg2 + 0xC, 0xA0, 0xB);
        } else {
            func_80107AD0_ovl2(&g, func_800DF3BC_ovl1(secondName, arg6 | 0x8000), arg1, arg2 + 8, 0xA0, 0x10);
            arg2 += 2;
        }
        func_80107AD0_ovl2(&g, func_800DF3BC_ovl1(name, arg6 | 0x8000), arg1, arg2 - 3, 0xA0, 0x10);
    } else if (arg7 & 0x200) {
        MenuKey text = menu_key_text(func_800DD740_ovl1(0xF0EF));
        func_80107AD0_ovl2(&g, func_800DF3BC_ovl1(text, arg6 | 0x8000), arg1, arg2 - 10, 0x8C, 0xA);
        func_80107AD0_ovl2(&g, func_800DF3BC_ovl1(name, arg6 | 0x8000), arg1, arg2 + 10, 0xA0, 0x10);
    } else {
        func_80107AD0_ovl2(&g, func_800DF3BC_ovl1(name, arg6 | 0x8000), arg1, arg2 + 5, 0xA0, 0x10);
    }
    k = D_80106260 >> 8;
    a = func_8010CAFC_ovl2(k);
    b = func_8010CB10_ovl2(k);
    if (!(arg7 & 0x200)) {
        if (D_800AA084 >= 0) {
            s32 m = func_80107C08_ovl2(a, b);

            if (m >= 0) {
                MenuKey text = menu_key_text(func_800DD740_ovl1(D_801254F0[m]));
                func_80107AD0_ovl2(&g, func_800DF3BC_ovl1(text, arg6 | 0x8000), arg1, arg2 - 0x10, 0xA0, 0xB);
            }
        } else {
            r = func_8000A8E0(a, b);
            if (func_8003D7C0((s8 *)r) != 0) {
                MenuKey text = menu_key_text(r);
                func_80107AD0_ovl2(&g, func_800DF3BC_ovl1(text, arg6 | 0x8000), arg1, arg2 - 0xE, 0xA0, 0xB);
            }
        }
    }
    GW(g++, 0xE7000000, 0);
    *arg0 = g;
}
#else
void func_80107D84_ovl2(Gfx **arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7) {
    Gfx *g = *arg0;
    s32 a;
    s32 b;
    s32 r;
    s32 k;

    GW(g++, 0xFA000000, arg3 & 0xFF);
    GW(g++, 0xDE000000, D_80125150);
    func_8000A3B8(&g);
    if (arg5 != 0) {
        if (arg7 & 0x100) {
            func_80107AD0_ovl2(&g, func_800DF3BC_ovl1(arg5, arg6 | 0x8000), arg1, arg2 + 0xC, 0xA0, 0xB);
        } else {
            func_80107AD0_ovl2(&g, func_800DF3BC_ovl1(arg5, arg6 | 0x8000), arg1, arg2 + 8, 0xA0, 0x10);
            arg2 += 2;
        }
        func_80107AD0_ovl2(&g, func_800DF3BC_ovl1(arg4, arg6 | 0x8000), arg1, arg2 - 3, 0xA0, 0x10);
    } else if (arg7 & 0x200) {
        func_80107AD0_ovl2(&g, func_800DF3BC_ovl1(func_800DD740_ovl1(0xF0EF), arg6 | 0x8000), arg1, arg2 - 10, 0x8C, 0xA);
        func_80107AD0_ovl2(&g, func_800DF3BC_ovl1(arg4, arg6 | 0x8000), arg1, arg2 + 10, 0xA0, 0x10);
    } else {
        func_80107AD0_ovl2(&g, func_800DF3BC_ovl1(arg4, arg6 | 0x8000), arg1, arg2 + 5, 0xA0, 0x10);
    }
    k = D_80106260 >> 8;
    a = func_8010CAFC_ovl2(k);
    b = func_8010CB10_ovl2(k);
    if (!(arg7 & 0x200)) {
        if (D_800AA084 >= 0) {
            s32 m = func_80107C08_ovl2(a, b);

            if (m >= 0) {
                func_80107AD0_ovl2(&g, func_800DF3BC_ovl1(func_800DD740_ovl1(D_801254F0[m]), arg6 | 0x8000), arg1, arg2 - 0x10, 0xA0, 0xB);
            }
        } else {
            r = func_8000A8E0(a, b);
            if (func_8003D7C0(r) != 0) {
                func_80107AD0_ovl2(&g, func_800DF3BC_ovl1(r, arg6 | 0x8000), arg1, arg2 - 0xE, 0xA0, 0xB);
            }
        }
    }
    GW(g++, 0xE7000000, 0);
    *arg0 = g;
}
#endif
