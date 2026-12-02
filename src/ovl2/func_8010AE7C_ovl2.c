#include "common.h"

typedef struct S800A9478 {
    char pad0[0x104];
    s32 unk104;
} S800A9478;

extern S800A9478 D_800A9478;
extern s32 D_80106620[];

void func_800E1FE0_ovl1(s32, s32);
void func_80108954_ovl2(void);

void func_8010AE7C_ovl2(s32 side) {
    s32 n;

    if (D_800A9478.unk104 & 1) {
        n = side + 0x18;
    } else if (D_800A9478.unk104 & 2) {
        n = side + 0x1A;
    } else {
        n = side + 0x1E;
    }
    D_80106620[side] = -2;
    func_80108954_ovl2();
    func_800E1FE0_ovl1(0, n);
}
