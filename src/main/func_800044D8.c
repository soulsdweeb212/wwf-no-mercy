#include "common.h"

extern s16 func_80003E90(s16);
extern s32 func_80030220(s16);
extern s16 D_80062FE4;
extern u16 D_80062FE8;
extern u8 D_80043630[];
extern u8 D_80043638[];

s32 func_8000401C(s32 *p) {
    s32 save = p[1];
    s32 x = -1;
    u32 i;
    s32 *q = p;
    p[1] = 0;
    for (i = 0; i < 0x20; i++) {
        x ^= *q++;
    }
    p[1] = save;
    return x;
}

s16 func_80003F84(void) {
    s16 r;
    s16 a;
    if ((D_80062FE8 & 0x7F) == 0) {
        a = func_80003E90(D_80062FE8);
        if (a == func_80003E90(D_80062FE4)) {
            return -1;
        }
    }
    r = D_80062FE8++;
    if ((s16)D_80062FE8 >= 0x3FE) {
        D_80062FE8 = 0;
    }
    return r;
}

typedef struct { u8 p0[8]; u8 a[8]; s32 magic; u8 p1[4]; u8 b[8]; } H;
s32 func_80004368(H *h) {
    s32 r = 0;
    u32 i;
    if (h->magic == 0x80721) {
        for (i = 0; i < 8; i++) {
            if (h->a[i] != D_80043630[i]) {
                r = -1;
                break;
            }
            if (h->b[i] != D_80043638[i]) {
                r = -1;
                break;
            }
        }
    } else {
        r = -1;
    }
    return r;
}

s32 func_800044D8(s16 a) {
    s16 i = 0;
    s32 r;
    do {
        r = func_80030220(a);
        if (r == 0) break;
        i++;
    } while (i < 4);
    return r;
}
