#include "common.h"

typedef struct S_800EB5E0 {
    u8 pad0[0x14];
    s32 f14;
    s32 f18;
    s32 f1C;
    s32 f20;
    u8 pad24[0x80 - 0x24];
    u16 f80;
    s16 f82;
    s16 f84;
    u8 pad86[2];
    u16 f88;
    u16 f8A;
    u16 f8C;
    u16 f8E;
    u8 pad90[0x9C - 0x90];
    s16 f9C;
    u8 pad9E[0xA8 - 0x9E];
    s16 fA8;
    u8 padAA[0xF5 - 0xAA];
    u8 fF5;
    u8 fF6;
    u8 fF7;
    u8 padF8[0x350 - 0xF8];
    s32 f350;
} S;

#ifdef TARGET_PC
void func_800EB5E0(void *arg0, s32 b) {
    /* PC: port_decls.h declares the record void *, because each caller has a type of its own for it. */
    S *a = arg0;

#else
void func_800EB5E0(S *a, s32 b) {
#endif
    if (a->f14 != 0x30) {
        a->f1C = a->f14;
        a->f20 = a->f18;
    }
    a->f14 = b;
    a->f18 = 0;
    a->f84 = 0;
    a->f9C = 0;
    a->fA8 = 0;
    a->fF5 = 0;
    a->fF6 = 0;
    a->f350 = 0;
    a->f88 &= 0xFFFE;
    a->f8A &= 0xFFDF;
    a->f8C &= 0xFFEF;
    a->f8E &= 0xFFBE;
    a->fF7 &= 0xFE;
    a->f80 |= 1;
    a->f88 |= 0x10;
    if (((b == 1) | (b == 0x31)) || ((b == 0x18) | (b == 0x32))) {
        a->f8C &= 0xCFFF;
    }
    if (b != 0x31) {
        a->f8C &= 0xF7FF;
    }
}
