#include "common.h"

typedef struct Nd { int f0; int f4; struct Nd *f8; } Nd;
typedef struct A0_8000D284 { int p[5]; Nd *f14; } A0;
typedef struct A1_8000D284 {
    u8 p0[2]; u8 b2; u8 p3; u8 b4; u8 b5; u8 p6[0xe]; void *f14; u8 p18[0x10];
    Nd *f28; Nd *f2c;
} A1;
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800016E4 and func_8000D24C */
extern void *func_800016E4();
extern void func_8000D24C(Nd *, void *, s16, s16);
#endif

void func_8000D284(A0 *a0, A1 *a1, int a2, int a3) {
    Nd *s1;
    Nd *s2 = a0->f14;
    if (a1->f2c == 0) a1->f2c = func_800016E4();
    if (a1->f28 == 0) a1->f28 = func_800016E4(a0);
    s1 = s2;
    s1->f8 = 0;
    func_8000D24C(s1, a1->f14, (s8)a1->b2 - ((s8)a1->b5 + (s8)a1->b4), (s8)a1->b5 + (s8)a1->b4);
    if ((s8)a1->b5 > 0) {
        s1 = s1->f8 = a1->f2c;
        a1->f2c->f4 = a2;
        func_8000D24C(a1->f2c, a1->f14, (s8)a1->b5, (s8)a1->b4);
    } else {
        func_8000D24C(a1->f2c, a1->f14, 0, 0);
    }
    s1->f8 = 0;
    if ((s8)a1->b4 > 0) {
        s1 = s1->f8 = a1->f28;
        a1->f28->f4 = a3;
        func_8000D24C(a1->f28, a1->f14, (s8)a1->b4, 0);
    } else {
        func_8000D24C(a1->f28, a1->f14, 0, 0);
    }
    s1->f8 = 0;
}
