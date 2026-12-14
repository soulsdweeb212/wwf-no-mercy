#include "common.h"

#ifdef TARGET_PC
/* PC: SLOT_OF and SLOT_PTR need a name for the type that the field points to. */
typedef struct { char p0[6]; s8 u6; } P2E4;
typedef struct PP { char p0[0x94]; u16 u94; char p96[8]; s16 u9E; char pA0[0x49]; u8 uE9; char pEA[4]; u8 uEE; u8 uEF;
    char pF0[0x2E4 - 0xF0]; SLOT_OF(P2E4) u2E4; } PP;
#else
typedef struct PP { char p0[0x94]; u16 u94; char p96[8]; s16 u9E; char pA0[0x49]; u8 uE9; char pEA[4]; u8 uEE; u8 uEF; char pF0[0x2E4 - 0xF0]; struct { char p0[6]; s8 u6; } *u2E4; } PP;
#endif
typedef struct Q { char p0[8]; s32 u8; char pC[0x74]; u16 u80; u16 u82; char p84[0x1A]; s16 u9E; char pA0[0x49]; u8 uE9; char pEA[7]; u8 uF1; } Q;
typedef struct R { char p0[0x20]; s32 u20; char p24[0x1E]; s16 u42; char p44[4]; s32 u48; char p4C[8]; s16 u54; char p56[8]; f32 u60; char p64[0x1C]; u8 u80; } R;
extern PP *D_8016B8E8;
extern Q *D_80159618;
extern R *D_8015A6F0;
extern s8 D_8016B9E0, D_80159980, D_8016B93C, D_8016B9CE;
extern s16 D_801454F4[], D_80145500[], D_8014550C[], D_80145518[], D_80145524[], D_80145530[];
extern f32 D_80145538[];
extern s32 D_801454C8, D_801454E8;
extern f64 D_8014EF38, D_8014EF40;
s32 func_800F6154();
s32 func_800F4B30();
s32 func_800F7BFC();
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800F0E78 */
s32 func_800F0E78();
#endif
s32 func_8012DFF4();
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012E040 */
s32 func_8012E040();
#endif
s32 func_80138B14();
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800FCEB4 */
void func_800FCEB4();
#endif
void func_800FCFA4();

void func_800F4164(void) {
    s32 s0, a;
    u16 h;
    if (func_800F6154()) return;
    if (func_800F4B30()) return;
    if ((D_8016B8E8->uE9 & 1) && (D_80159618->uE9 & 2) && (D_80159618->uF1 & 2)) {
        func_800FCEB4(0x22);
        return;
    }
    if ((u32)(D_8015A6F0->u48 - 0x19) < 2) {
        func_800F7BFC();
        return;
    }
    if (func_800F0E78(D_8016B8E8->u9E, 0xF, 0xA, 1)) {
        if (func_8012E040(0x1F4)) {
            func_800FCEB4(0x21);
            return;
        }
        func_800FCEB4(0x22);
        return;
    }
    if (func_800F0E78(D_80159618->u9E, 0x6F, 0x10, 1) || func_800F0E78(D_80159618->u9E, 0x9B, 0x10, 1)) {
        s0 = func_8012DFF4();
        if (s0 < 0x190) {
            if (s0 >= 0xC8) {
                func_800FCEB4(0x22);
                return;
            }
            func_800FCEB4(0x21);
            return;
        }
    }
    if (!func_8012E040(D_8015A6F0->u20)) {
        func_800FCFA4(&D_801454C8);
        return;
    }
    if (D_8016B8E8->uE9 & 0x10) {
        if ((D_8016B8E8->uEF & 1) && D_8016B9E0 == 3 && (D_80159618->u82 & 1)) {
            func_800FCEB4(0x22);
            return;
        }
        if (D_8016B8E8->uEE & 2) {
            if (func_8012E040(0x1F4)) {
                func_800FCEB4(0x21);
                return;
            }
            func_800FCEB4(0x22);
            return;
        }
    }
    if ((f64)D_8015A6F0->u60 < D_8014EF38) {
        s0 = D_8014550C[D_8016B9E0];
        if (D_8015A6F0->u48 != 0xF && !(D_80159618->u80 & 3) && func_8012E040(s0)) {
            h = D_80159618->u82;
            if (!(h & 1)) {
                if (!(h & 2)) return;
                if (func_8012E040(D_80145524[D_80159980])) {
                    if (D_8015A6F0->u48 == 0x10) func_800FCEB4(9);
                    else func_800FCEB4(6);
                    return;
                }
            }
            if (!(D_8016B8E8->uEF & 1)) func_800FCEB4(1);
            return;
        }
        a = D_8015A6F0->u48;
        s0 = D_80145500[D_8016B9E0];
        switch (a) {
        case 8:
            if (D_80159618->u8 == D_8016B8E8->u9E) {
                if (func_8012E040(D_80145518[D_8016B93C])) func_800FCEB4(0x2E);
                else func_800FCEB4(0x2F);
                return;
            }
            break;
        case 0xF:
        case 0x10:
        case 0x13:
            if (func_8012E040(s0 * 2)) {
                if (func_8012E040(0x1F4)) {
                    func_800FCEB4(0x21);
                    return;
                }
                func_800FCEB4(0x22);
                return;
            }
            break;
        default:
            if (func_8012E040(s0 / 2)) {
                if (func_8012E040(0x1F4)) {
                    func_800FCEB4(0x21);
                    return;
                }
                func_800FCEB4(0x22);
                return;
            }
        }
        func_800FCFA4(&D_801454E8);
        return;
    } else {
        if (!(D_80159618->u80 & 5)) {
            if ((D_80159618->u82 & 2) && D_8015A6F0->u42 == D_8015A6F0->u54 &&
                D_8014EF40 < (f64)D_8015A6F0->u60 && func_8012E040(D_80145518[D_8016B93C])) {
                func_800FCEB4(0xA);
                return;
            }
        }
        if (!(D_8016B8E8->uEF & 1)) {
            s0 = (s16)(s32)((f32)D_801454F4[D_8016B9E0] * D_80145538[SLOT_PTR(P2E4, D_8016B8E8->u2E4)->u6]);
            s0 &= -((u32)(D_8016B8E8->u94 & 1) < 1);
            if (D_8015A6F0->u80 & 0x20) s0 &= -(func_80138B14(D_8016B8E8->u9E) != 0);
            if (func_8012E040(s0)) {
                func_800FCEB4(0x65);
                return;
            }
        }
        if (func_8012E040(D_80145500[D_8016B9E0])) {
            if (func_8012E040(0x1F4)) {
                func_800FCEB4(0x21);
                return;
            }
            func_800FCEB4(0x22);
            return;
        }
        if (!(D_8016B8E8->uEF & 1) && func_8012E040(D_80145530[D_8016B9CE])) {
            func_800FCEB4(0x26);
            return;
        }
    }
    func_800FCFA4(&D_801454C8);
}
