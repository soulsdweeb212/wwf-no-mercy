#include "common.h"

#define F(p, t, o) (*(t *)((u8 *)(p) + (o)))
void func_80029470();
extern s32 D_8008D2A0;
f32 func_80036460(f32);

void func_80029774(s32 *p, s32 add, s32 n) {
    s32 i;
    for (i = 0; i < n; ) {
        i++;
        if (*p != 0) {
            *p += add;
        }
        p++;
    }
}

s32 func_800297AC(void *a, void *b, s16 c, s16 d, s32 e, s32 f) {
    s32 t;
    func_80029470();
    F(a, s16, 0xA6) = c;
    F(a, void *, 0x78) = b;
    F(a, s16, 0x9E) = d;
    F(a, s16, 0xB0) = e;
    F(a, s32, 0x44) = D_8008D2A0;
    F(a, s32, 0x48) = f;
    t = F(b, s32, 0x10);
    D_8008D2A0++;
    if (t != 0) {
        F(a, s32, 0x7C) = t;
    }
    t = F(b, s32, 0x18 + c * 8);
    F(a, s32, 0x80) = t;
    F(a, s32, 4) = t;
    return F(a, s32, 0x44);
}

f32 func_80028E74(void *a) {
    s32 t = F(a, u16, 0xAA) - F(a, u8, 0xB6);
    f32 r;
    if (t <= 0) {
        return 0.0f;
    }
    r = func_80036460((f32)t * F(a, f32, 0xDC)) * F(a, f32, 0x20);
    F(a, f32, 0x68) = r;
    return r;
}

void func_80028D64(void *a) {
    u32 x, y;
    do {
        x = F(a, u8, 0xD9) + F(a, u8, 0xD4);
        F(a, s32, 0x94) += 0x100;
        if (x < 0x40) {
            F(a, u8, 0xD9) = x;
        } else {
            y = x >> 6;
            F(a, u8, 0xD9) = x & 0x3F;
            if (F(a, u8, 0xDA) == 0) {
                F(a, u8, 0xBD) += y;
                if (F(a, u8, 0xBD) >= 0x80) {
                    F(a, u8, 0xBD) = 0x7F;
                    F(a, u8, 0xDA) = 1;
                }
            } else {
                F(a, u8, 0xBD) -= y;
                if (F(a, u8, 0xBD) >= 0x80 || F(a, u8, 0xBD) == 0) {
                    F(a, u8, 0xBD) = 0;
                    F(a, u8, 0xDA) = 0;
                }
            }
        }
    } while (F(a, s32, 0x94) - F(a, s32, 0xC) < 0);
}
