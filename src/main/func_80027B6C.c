#include "common.h"

typedef struct Ent {
    u8 p0[0x44];
    s32 owner;
    u8 p48[0x34];
    s32 f7C;
    u8 p80[0x18];
    s16 h98;
    u8 p9A[2];
    s16 h9C;
    u8 p9E[0xA];
    u16 hA8;
    u8 pAA[0x21];
    s8 bCB;
    s8 bCC;
    u8 pCD[0x13C - 0xCD];
} Ent;
extern s32 D_8008D284;
extern Ent *D_8008D28C;
extern void *D_8008D2B8;

s32 func_80027B6C(s32 arg0) {
    s32 i;
    Ent *e;
    if (arg0 == 0) return 0;
    e = D_8008D28C;
    for (i = 0; i < D_8008D284; ) {
        i++;
        if (e->owner == arg0) return e->f7C;
        e++;
    }
    return 0;
}


typedef struct H {
    s32 cnt;
    u8 p4[8];
    s32 fC;
    s32 f10;
    s32 f14;
    struct { s32 a; s32 b; } t[1];
} H;


