#include "common.h"

typedef struct Inner {
    char pad0[0x14];
    s32 f14;
    char pad18[0x6a];
    u16 f82;
    char pad84[6];
    u16 f8a;
    char pad8c[0x63];
    u8 fEF;
} Inner;
typedef struct Arg {
    char pad0[0x20];
    u16 f20;
    char pad22[0xa];
    SLOT_OF(Inner) p2c;
    s32 f30;
} Arg;
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800EB6D4 and func_8013E870 */
void func_800EB6D4(Inner *, int);
s32 func_8013E870(Inner *, s32, u16);
#endif

s32 func_8013E798(Arg *a) {
    Inner *p;
    SLOT_PTR(Inner, a->p2c)->f8a &= 0xFF7F;
    p = SLOT_PTR(Inner, a->p2c);
    if (p->f82 & 0x400) {
        if (a->f20 & 0x8000) {
            func_800EB6D4(p, 0xCF);
            return 1;
        }
    } else if ((a->f20 & 0x8000) && (p->fEF & 1)) {
        func_800EB6D4(p, 0x8B);
        return 1;
    }
    if (func_8013E870(SLOT_PTR(void, a->p2c), SLOT_PTR(void, a->f30), a->f20)) return 1;
    if (a->f20 & 0x8000) {
        p = SLOT_PTR(Inner, a->p2c);
        if (p->f14 == 0x1B) {
            p->f8a |= 0x80;
            p = SLOT_PTR(Inner, a->p2c);
        }
        func_800EB6D4(p, 0x50);
        return 1;
    }
    return 0;
}
