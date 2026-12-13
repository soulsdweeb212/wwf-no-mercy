#include "common.h"

typedef struct B {
    s32 u0; s32 u4; s32 u8; char pC[8]; s32 u14; s32 u18; char p1C[0x14]; s32 u30; s32 u34; char p38[0x40]; s32 u78;
    char p7C[4]; u16 u80; u16 u82; char p84[4]; u16 u88; char p8A[0x14]; s16 u9E; char pA0[4]; s16 uA4; char pA6[0xC]; s16 uB2;
    char pB4[0x35]; u8 uE9; char pEA[2]; u8 uEC; char pED[7]; u8 uF4; char pF5; u8 uF6; char pF7[0x261];
} B;
extern B D_80159990[];
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012E2D8 */
s32 func_8012E2D8();
#endif
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8011D05C */
void func_8011D05C();
#endif
void func_80141880();
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800EB704 */
void func_800EB704();
#endif
void func_800EB77C();
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800EC698 */
void func_800EC698();
#endif
void func_80126EEC();
s32 func_8012712C();
#ifndef TARGET_PC /* on PC, port_decls.h declares func_80132FFC */
s32 func_80132FFC();
#endif

s32 func_801269DC(B *a, B *b) {
    B *s2;
    s32 x;
    u16 h;
#ifdef TARGET_PC /* on PC, the arguments are passed: on the N64, a and b are still in a0 and a1 at the call */
    if (func_8012E2D8((struct Man *)a, (struct Man *)b) & 8) a->u78 |= 0x80;
#else
    if (func_8012E2D8() & 8) a->u78 |= 0x80;
#endif
    if (b->u14 == 0x1B) func_8011D05C(b, -0xA);
    h = b->u80;
    if (h & 8) return 0;
    if ((h & 0xC0) && !(h & 0x200)) return 0;
    if (b->uF6 & 5) return 0;
    func_80141880(b, 0);
    if ((b->uF4 & 0xF) || ((x = b->u14) == 0x95 && b->u18 == 3) || (!(b->u80 & 1) && (u32)(x - 0x79) < 5)) {
        if (!(a->u82 & 1)) return 0;
        if (a->u78 & 0x40) return 0;
        if (b->uF4 & 2) a->u78 = 0x08000000;
        else a->u78 = 0;
        func_800EB77C(a, 0x88, b, 0x89);
        return 1;
    }
    if (a->u78 & 8) {
        if (a->u78 & 0x80) return 0;
        if (a->u78 & 0x1000) {
            s2 = &D_80159990[a->u4];
            if (s2->u14 != 0x50) return 0;
            if (s2->u18 != 4) return 0;
            func_800EB704(a, 0x83);
            func_800EB704(s2, 0x84);
            func_800EB704(b, 0x85);
            a->u80 |= 1;
            s2->u80 |= 1;
            b->u80 |= 1;
            a->u88 |= 6;
            s2->u88 |= 2;
            b->u88 |= 2;
            a->u30 = s2->u9E;
            a->u34 = b->u9E;
            a->u8 = b->u9E;
            s2->u8 = b->u9E;
            s2->u4 = a->u9E;
            b->u8 = a->u9E;
            b->u0 = a->u9E;
            b->u4 = s2->u9E;
        } else {
            func_800EB77C(a, 0x5B, b, 0x5C);
        }
        return 1;
    }
    if (!(b->uE9 & 1)) {
        if (!(a->u78 & 0x80)) {
            if (b->u14 == 0x6B) {
                if (!((a->u82 & b->u82) & 0x3C5)) return 0;
                {
                    s32 lim = 4;
                    if (lim < b->uB2) return 0;
                }
                if (a->u78 & 0x40) {
                    func_800EB77C(b, 0x5B, a, 0x5C);
                    func_800EC698(b, b->u9E, 0x5A);
                    return 0;
                }
                func_800EB77C(b, 0x6C, a, 0x6D);
                return 0;
            }
            if (b->u14 != 0x52 && func_80132FFC(b, 0, 0, 3)) {
                func_800EB77C(b, 0x6C, a, 0x6D);
                return 0;
            }
        }
        if (!(b->uE9 & 1) && !(a->u78 & 0xC0) && ((a->u82 & b->u82) & 0x3C5)) {
            if (b->u14 == 0x50 && b->u18 == 4 && b->uA4 < 3) {
                a->u78 |= 0x200000;
                func_80126EEC(a, b);
                return 1;
            }
            if (func_80132FFC(b, 0, 0, 4)) {
                if (b->u14 != 0x52) {
                    a->u78 |= 0x200000;
                    func_80126EEC(a, b);
                    return 1;
                }
            }
        }
    }
    if (b->u14 != 0x52 && (b->u80 & 1)) return 0;
    if (b->u14 == 0x81) return 0;
    if (b->u14 == 0x34) {
        if (!((a->u82 & b->u82) & 1)) return 0;
        if (!(b->uEC & 8)) return 0;
        func_800EB77C(a, 0x40, b, 0x41);
        return 0;
    }
    if (b->u14 == 0x52 && (b->u78 & 0x200000)) return 0;
    if ((a->u82 & 4) && (b->u82 & 2) && b->u14 != 0x52 && !(a->u78 & 0x40)) {
        func_80126EEC(a, b);
        return 1;
    }
    if (!(a->uE9 & 1) && !(a->u78 & 0x40) && func_8012712C(a, b)) return 1;
    if (b->u14 == 0x52) return 0;
    func_80126EEC(a, b);
    return 1;
}
