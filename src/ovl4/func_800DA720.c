#include "common.h"

#ifndef TARGET_PC /* on PC, port.h defines Gfx */
typedef struct Gfx { u32 w0; u32 w1; } Gfx;
#endif
#define GFX(p, a, b) { Gfx *_g = (Gfx *)(p); _g->w0 = (a); _g->w1 = (b); }
extern s32 D_80097EC0;
extern s16 D_800A8968;
extern u8 D_800A945C[];
extern s16 D_80144708[];
extern s16 D_80144714[];
extern s16 D_80151FE8;
extern s16 D_80151FEA;
extern u16 D_80151FF6;
extern s16 D_80151FF8;
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800DA630 and func_800DA6B4 */
void func_800DA630(Gfx **, s16, s16);
void func_800DA6B4(Gfx **, s16);
#endif

s32 func_800DA720(Gfx **arg0, s16 arg1) {
    s32 pad[10];
    Gfx *gfx;
    s16 v;
    s16 cur;

    if (arg1 == 1) {
        gfx = *arg0;
        GFX(gfx++, 0xE200001C, 0x0F0A7008);
        GFX(gfx++, 0xFCFFFFFF, 0xFFFCF279);
        GFX(gfx++, 0xE3000A01, 0);
        GFX(gfx++, 0xE3001201, 0);
        GFX(gfx++, 0xE3000C00, 0);
        *arg0 = gfx;
        if (D_80151FE8 == 0) {
            func_800DA630(arg0, 0x4D1, 0x4C5);
            v = 0x4C5;
            if (D_80097EC0 & 0x400000) {
                v = 0x4C6;
            }
            func_800DA630(arg0, 0x4D4, v);
            v = 0x4C5;
            if (D_80097EC0 & 0x800000) {
                v = 0x4C6;
            }
            func_800DA630(arg0, 0x4D2, v);
            v = 0x4D7;
            if (D_800A945C[0xD] == 0) {
                v = 0x4D8;
            }
            func_800DA630(arg0, v, 0x4C5);
            if ((D_80097EC0 & 0x91000) != 0x1000 || D_800A8968 >= 0xA) {
                func_800DA630(arg0, 0x4D5, 0x4C6);
            } else {
                v = 0x4D5;
                if (D_80151FF8 == 0) {
                    v = 0x4D6;
                }
                func_800DA630(arg0, v, 0x4C5);
            }
            if ((D_80097EC0 & 0x91000) != 0x1000 || D_800A8968 >= 0xA) {
                func_800DA630(arg0, 0x4D9, 0x4C6);
            } else {
                v = 0x4D9;
                if (D_800A945C[0xE] == 0) {
                    v = 0x4DA;
                }
                func_800DA630(arg0, v, 0x4C5);
            }
            func_800DA630(arg0, D_80144708[D_80151FEA], 0x4C5);
            func_800DA6B4(arg0, D_80144714[D_80151FEA]);
        } else {
            func_800DA630(arg0, 0x4E2, 0x4C5);
            func_800DA630(arg0, 0x4E3, 0x4C5);
            cur = D_80151FEA;
            v = 0x4E1 + ((u8)cur >> 8);
            if (cur == arg1) {
                v = 0x4E0;
            }
            func_800DA630(arg0, v, 0x4C5);
            func_800DA6B4(arg0, D_80151FE8 == 1 ? 0x4E2 : 0x4E3);
            func_800DA630(arg0, 0x4DD, 0x4C5);
        }
        func_800DA630(arg0, 0x4E7, 0x4E6);
        func_800DA630(arg0, 0x4E9, 0x4E8);
        func_800DA630(arg0, 0x4E5, 0x4E4);
        func_800DA630(arg0, 0x4DB, 0x4C5);
        func_800DA630(arg0, 0x4DC, 0x4C5);
        func_800DA630(arg0, 0x4CB, D_80151FF6 + 0x4C7);
        func_800DA630(arg0, D_80151FF6 + 0x4CC, D_80151FF6 + 0x4C7);
        gfx = *arg0;
        GFX(gfx++, 0xE3000C00, 0x80000);
        GFX(gfx++, 0xE3001201, 0x2000);
        *arg0 = gfx;
    }
    return 1;
}
