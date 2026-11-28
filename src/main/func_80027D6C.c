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

s32 func_80027D6C(s32 arg0) {
    s32 i;
    Ent *e;
    P *p;
    if (arg0 == 0) return 0;
    e = D_8008D28C;
    for (i = 0; i < D_8008D284; ) {
        if (e->owner == arg0) {
            p = e->a;
            if (p != 0) return p->f8;
            return e->b->f8;
        }
        i++;
        e++;
    }
    return 0;
}
