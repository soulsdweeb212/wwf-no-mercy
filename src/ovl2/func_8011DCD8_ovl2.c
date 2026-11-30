#include "common.h"

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
} Spot;

f32 func_80034EF0(f32);
s32 func_80036110(void);
f32 func_80036460(f32);
void func_8011B6A8_ovl2(s32, s32, s32, s32, s32, s32, s32, s32);
extern s32 D_800F5510;
extern Spot *D_8014E630;

void func_8011DCD8_ovl2(s32 arg0) {
    s32 n;
    s32 r;
    s32 p;
    s32 q;
    s32 u;
    s32 w;
    s32 b;
    f32 x;
    f32 z;
    f32 y;
    f32 f;

    if (D_8014E630->unk0 != 0) {
        n = D_8014E630->unk0;
        if (D_800F5510 == 2) {
            n /= 3;
        }
        if (arg0 % n == 0) {
            x = D_8014E630->unk4;
            z = D_8014E630->unk8;
            f = D_8014E630->unk2;
            b = D_8014E630->unk6;
            switch (D_800F5510) {
            case 2:
                r = func_80036110() % 511 - 0x100;
                x = x + f * r * (3.0 / 256);
                y = 0x400 - r;
                p = 10;
                q = 0;
                u = 0xE0;
                w = 0x60;
                break;
            case 3: {
                f32 a;

                r = func_80036110() % 1023 + 0x200;
                a = ((r / 8) & 0xFF) * (6.28318 / 256);
                z += f * func_80036460(a);
                x += f * func_80034EF0(a) * 0.5f;
                y = r;
                p = 5;
                q = 0x50;
                u = 0x100;
                w = 0x30;
                break;
            }
            default: {
                f32 a;

                r = func_80036110() % 1023 + 0x200;
                a = ((r / 8) & 0xFF) * (6.28318 / 256);
                x += f * func_80036460(a);
                z += f * func_80034EF0(a) * 2.0f * (1.0f / 3.0f);
                y = r;
                p = 5;
                q = 0x50;
                u = 0x100;
                w = 0x30;
                break;
            }
            }
            func_8011B6A8_ovl2(x, b, z, y, p, q, u, w);
        }
    }
}
