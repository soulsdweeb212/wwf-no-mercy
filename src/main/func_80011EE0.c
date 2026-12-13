#include "common.h"

typedef struct { s32 w[0x30]; } E;
extern u8 D_80069F22[];
extern u8 D_80069F23[];
extern E D_80069F78[];
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8000093C */
extern void func_8000093C(s32);
#endif
extern void func_80010BD8();
extern void func_80011BAC();
extern void func_80036CD0(void *, s32, s32);

void func_80011EE0(void) {
    u32 i = 0;
    E *base = D_80069F78;
    s32 *p2 = base->w - 19;
    s32 *p1 = base->w - 20;
    E *p3 = base;
    s32 off = 0;
    do {
        if (D_80069F23[off] != 0) {
            func_80036CD0((u8 *)p3 + (D_80069F22[off] ^ 1) * 0x18, 0, 1);
        }
        p3++;
        off += 0xC0;
        func_8000093C(*p1);
        *p1 = 0;
        i++;
        p1 += 0x30;
        func_8000093C(*p2);
        *p2 = 0;
        p2 += 0x30;
    } while (i < 4);
    func_80011BAC();
    func_80010BD8();
}
