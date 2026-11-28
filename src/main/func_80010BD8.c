#include "common.h"

extern u8 D_80047FE8[];
extern u8 D_8006A268[];
extern f64 D_80055BA0, D_80055BA8, D_80055BB0, D_80055BB8;
extern u8 *D_8006A224;
extern s32 D_80047EB8;
extern s32 D_80069EF0[2][4];
extern void func_8000093C(s32);

void func_80011528(s16 a, s8 b) {
    D_8006A268[a] = D_80047FE8[b];
}

f32 func_80011270(f32 x) {
    if (x >= 0.0) {
        while (x > D_80055BA0) {
            x = x - D_80055BA8;
        }
    } else if (x <= D_80055BB0) {
        while (x <= D_80055BB0) {
            x = x + D_80055BB8;
        }
    }
    return x;
}

u8 *func_80011D30(s16 i) {
    return D_8006A224 + i * 0x24 + 0xFFF98D7C + 0x14;
}

void func_80010BD8(void) {
    u32 i;
    s16 j;
    if (D_80047EB8 == 0) {
        for (i = 0; i < 2; i++) {
            for (j = 0; j < 4; j++) {
                if (D_80069EF0[i][j] != 0) {
                    func_8000093C(D_80069EF0[i][j]);
                    D_80069EF0[i][j] = 0;
                }
            }
        }
        D_80047EB8 = 1;
    }
}
