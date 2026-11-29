#include "common.h"

typedef struct { char pad0[0x80]; u16 f80; char pad82[8]; u16 f8A; char pad8C[0x74]; f32 f100; char pad104[0x1EA]; u8 f2EE; u8 f2EF; } T;
extern s32 func_801300F0(T *);
void func_80130038(T *a);
s32 func_80130180(T *a) {
    if ((u32)(a->f2EF - 0x14) >= 0x1C) return 0;
    if (a->f2EF & 1) a->f8A |= 1; else a->f8A &= 0xFFFE;
    if ((u32)(a->f2EF - 0x2C) < 2) a->f80 |= 0x10; else a->f80 &= 0xFFEF;
    return 1;
}
