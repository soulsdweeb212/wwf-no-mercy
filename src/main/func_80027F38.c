#include "common.h"

typedef struct P { s32 f0; s32 f4; s32 f8; u8 pc[0x8]; s32 f14; u8 p18[8]; s32 f20; } P;
typedef struct Ent {
    u8 p0[0x44];
    s32 owner;
    u8 p48[0x2C];
    P *a;
    P *b;
    u8 p7c[0x13C - 0x7C];
} Ent;
extern s32 D_8008D284;
extern Ent *D_8008D28C;
extern s32 D_8008D2C4, D_8008D2C8, D_8008D2CC;
extern u8 *D_8008D2D0;
void func_8002B80C(void *, s32, s32);

s32 func_80027DD0(s32 arg0) {
    s32 i;
    Ent *e;
    P *p;
    if (arg0 == 0) return 0;
    e = D_8008D28C;
    for (i = 0; i < D_8008D284; ) {
        if (e->owner == arg0) {
            p = e->a;
            if (p != 0) return p->f20;
            return e->b->f14;
        }
        i++;
        e++;
    }
    return 0;
}

s32 func_80027F38(s32 arg0) {
    s32 next = (D_8008D2C8 + 1) % D_8008D2CC;
    if (next == D_8008D2C4) return 0;
    func_8002B80C(D_8008D2D0 + D_8008D2C8 * 8, arg0, 8);
    D_8008D2C8 = next;
    return 1;
}
