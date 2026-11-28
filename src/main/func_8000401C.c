#include "common.h"

extern s16 func_80003E90(s16);
extern s16 D_80062FE4;
extern u16 D_80062FE8;
extern u8 D_80043630[];
extern u8 D_80043638[];

s16 func_80003F84(void) {
    u16 v;
    s16 a;
    if ((D_80062FE8 & 0x7F) != 0 || (a = func_80003E90(D_80062FE8), v = -1, a != func_80003E90(D_80062FE4))) {
        v = D_80062FE8++;
        if ((s16)D_80062FE8 >= 0x3FE) {
            D_80062FE8 = 0;
        }
    }
    return v;
}

typedef struct { u8 p0[8]; u8 a[8]; s32 magic; u8 p1[4]; u8 b[8]; } H;
s32 func_80004368(H *h) {
    s32 r = 0;
    u32 i = 0;
    if (h->magic == 0x80721) {
        while (i < 8) {
            if (h->a[i] != D_80043630[i] || h->b[i] != D_80043638[i]) {
                r = -1;
                break;
            }
            i++;
        }
    } else {
        r = -1;
    }
    return r;
}

s32 func_8000401C(s32 *p) {
    s32 *q = p;
    s32 save = p[1];
    s32 x = -1;
    u32 i = 0;
    p[1] = 0;
    do {
        x ^= *q;
        i++;
        q++;
    } while (i < 0x20);
    p[1] = save;
    return x;
}
