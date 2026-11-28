#include "common.h"

extern s32 D_80159218[];
extern s32 D_80159200;
extern s32 D_80159204;
extern s32 D_8015920C;
extern u8 D_8016B8F0[];
s32 func_8011D100(s32, s32);
void func_80138E80(void *, s32, s32);
void func_80118A20(void *, void *, s32, s32);

s32 func_80117F14(s32 i) {
    return D_80159218[i];
}

void func_80117EB0(u8 *p, s32 i) {
    D_80159218[i]++;
    if (D_80159218[i] >= 100) {
        D_80159218[i] = 99;
    }
    if (p != 0) {
        if (*(s16 *)(p + 0xAA) < 60) {
            *(s16 *)(p + 0xAA) = 60;
        }
        func_8011D100((s32)p, 7);
    }
}

void func_80116378(s32 i) {
    D_80159204 = -1;
    D_80159200 = 0;
    func_80138E80(D_8016B8F0 + i * 12, 0, 0);
}

void func_80116328(void) {
    s32 a[4];
    int i;
    for (i = 3; i >= 0; i--) a[i] = -1;
    func_80118A20(a, a, 0x1400, 1);
    D_8015920C = 1;
}
