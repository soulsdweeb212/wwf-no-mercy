#include "common.h"

typedef struct P {
    u8 pad[0x18];
    f32 x;
    f32 y;
    f32 z;
} P;
f32 func_8000567C(f32);
extern f64 D_80055828;

s32 func_800024F8(P *p) {
    f32 d = p->z + 150.0f;
    f64 lim;
    if (d <= 0.0f) {
        return 0;
    }
    lim = D_80055828;
    if (lim < func_8000567C(p->x / d)) {
        return 0;
    }
    if (lim < func_8000567C(p->y / d)) {
        return 0;
    }
    return 1;
}

void func_80001918(s32, s32, u8 *);

void func_80001A04(void) {
    u8 buf[4];
    u32 i;
    u32 j;
    buf[2] = 0x80;
    buf[1] = 0x80;
    buf[0] = 0x80;
    buf[3] = 0xFF;
    i = 0;
    do {
        j = 0;
        do {
            func_80001918(j & 0xFF, i & 0xFF, buf);
            j++;
        } while (j < 2);
        i++;
    } while (i < 4);
}
