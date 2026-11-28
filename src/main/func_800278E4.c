#include "common.h"

typedef struct Ent {
    s32 flags;
    s32 f4[3];
    s32 f10;
    s32 f14[2];
    s32 f1C;
    u8 pad20[0x24];
    s32 owner;
    u8 pad48[0x56];
    s16 h9E;
    u8 padA0[0x10];
    s16 hB0;
    u8 padB2[0xC];
    u8 bBE;
    u8 padBF[0x13C - 0xBF];
} Ent;
extern s32 D_8008D284;
extern Ent *D_8008D28C;

s32 func_8002782C(s32 arg0) {
    s32 i, n, cnt;
    Ent *e;
    if (arg0 == 0) return 0;
    n = 0;
    cnt = D_8008D284;
    e = D_8008D28C;
    for (i = 0; i < cnt; i++) {
        n += e->owner == arg0;
        e++;
    }
    return n;
}

s32 func_80027884(s32 arg0, s16 arg1) {
    s32 i, n;
    Ent *e;
    if (arg0 == 0) return 0;
    n = 0;
    e = D_8008D28C;
    for (i = 0; i < D_8008D284; i++) {
        if (e->owner == arg0) {
            e->h9E = arg1;
            n++;
        }
        e++;
    }
    return n;
}

s32 func_80027778(s32 arg0, s32 arg1) {
    s32 i, n, t;
    Ent *e;
    if (arg0 == 0) return 0;
    t = arg1;
    if (arg1 == 0) t = 1;
    i = 0;
    n = 0;
    e = D_8008D28C;
    for (; i < D_8008D284; i++, e++) {
        if (e->owner == arg0 && e->f10 == -1) {
            if (e->flags & 1) {
                e->f1C = 1;
                e->f10 = 0;
                e->flags &= ~1;
            } else {
                e->f1C = t;
                e->f10 = arg1;
            }
            n++;
        }
    }
    return n;
}

s32 func_800278E4(s32 arg0, s16 arg1) {
    s32 i, n;
    Ent *e;
    if (arg0 == 0) return 0;
    n = 0;
    e = D_8008D28C;
    for (i = 0; i < D_8008D284; i++) {
        if (e->owner == arg0) {
            n++;
            e->hB0 = arg1;
            e->bBE = 0xFF;
        }
        e++;
    }
    return n;
}
