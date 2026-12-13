#include "common.h"

typedef struct { f32 x, y, z; } V;
typedef struct {
    char p0[0x2C]; int f2C; char p30[0x30]; int f60; char p64[0x14]; int f78; char p7C[0x36]; s16 hB2; char pB4[0x18]; s16 hCC; char pCE[4]; s16 hD2; char pD4[0x28]; f32 fFC; char p100[4]; f32 f104; char p108[4]; int f10C;
    char p110[0x10]; f32 f120; f32 f124; f32 f128; char p12C[0x15C]; int f288; int f28C; int f290; char p294[4]; int f298;
} A;
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012E13C, func_8012E294 and func_8012EA9C */
extern int func_8012EA9C();
extern int func_8012E13C();
extern int func_8012E294();
#endif
extern void func_8012E374();
extern void func_800EBB28();
extern void func_800EBBF4();
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012F848 and D_8014D1D8 */
extern void func_8012F848();
extern int D_8014D1D8[];
#endif

void func_80127DCC(A *a, A *b) {
    V sp10, sp20, sp30;
    int s2;

    a->f2C = func_8012EA9C((char *)a + 0x120, (char *)b + 0x120);
    a->hD2 = 6;
    sp20.x = 0;
    if (a->f78 & 0x800) {
        s2 = 0x2E85;
        if (a->f78 & 0x80) {
            sp20.z = 53.5f;
        } else {
            s2 = 0x2E81;
            sp20.z = 73.5f;
        }
    }
    if (a->f78 & 0x100) {
        s2 = 0x2E8D;
        if (a->f78 & 0x80) {
            a->f2C = b->f10C;
            sp20.z = 30.0f;
        } else {
            s2 = 0x2E89;
            a->f2C = func_8012E13C(b->f10C, 0x800);
            sp20.z = 72.1f;
        }
    }
    if (a->f78 & 0x200) {
        a->hCC = b->f60;
        b->hCC = b->f60;
        s2 = 0x2E91;
        a->f2C = D_8014D1D8[b->f60];
        sp20.z = 76.0f;
    }
    if (a->f78 & 0x400) {
        a->hCC = a->f60;
        b->hCC = a->f60;
        s2 = 0x2E95;
        a->f2C = a->f10C;
    }
    if (a->f78 & 0x200000) {
        s2 = 0x2EA1;
    }
    if (a->f78 & 0x400) {
        a->f288 = 0;
        a->f28C = 0;
        a->f290 = 0;
    } else {
        if (a->f78 & 0x200) {
            func_800EBBF4(b, &sp10);
            func_8012E374(&sp10, &sp20, func_8012E13C(a->f2C, 0x800), &sp30);
        } else {
            func_8012E374((char *)b + 0x120, &sp20, func_8012E13C(a->f2C, 0x800), &sp30);
        }
        sp30.y = a->f124;
        func_800EBB28(a, (char *)a + 0x120, &sp30, a->hD2);
        a->fFC = a->f120;
        a->f104 = a->f128;
    }
    a->f298 = func_8012E294(a->f2C, a->f10C) / a->hD2;
    func_8012F848(a, s2, 2);
    a->hB2 = 0;
}
