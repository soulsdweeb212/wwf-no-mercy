#include "common.h"

typedef struct P { s32 f0; s32 f4; s32 f8; u8 pc[0x8]; s32 f14; u8 p18[8]; s32 f20; } P;
typedef struct Ent {
    u8 p0[0x30];
    f32 f30;
    u8 p34[0x10];
    s32 owner;
    u8 p48[0x2C];
    P *a;
    P *b;
    u8 p7c[0x14];
    f32 f90;
    u8 p94[0x13C - 0x94];
} Ent;
extern s32 D_8008D284;
extern Ent *D_8008D28C;
extern s32 D_8008D2C4, D_8008D2C8, D_8008D2CC;
extern u8 *D_8008D2D0;
void func_8002B80C(void *, s32, s32);

s32 func_80027D6C(s32 arg0);

s32 func_80027DD0(s32 arg0);

s32 func_80027F38(s32 arg0);

s32 func_80027954(s32 arg0, f32 arg1) {
    s32 i, n;
    Ent *e;
    if (arg0 == 0) return 0;
    i = 0;
    n = 0;
    e = D_8008D28C;
    for (; i < D_8008D284; ) {
        i++;
        if (e->owner == arg0) {
            n++;
            e->f30 = arg1 + e->f90;
        }
        e++;
    }
    return n;
}
