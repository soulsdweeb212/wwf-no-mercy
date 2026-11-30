#include "common.h"

typedef struct { s32 n; f32 x; f32 y; f32 unkC; f32 unk10; } Arg;
s32 func_801409D4_ovl5();
extern u32 D_8016D9D4;

void func_80121BD0_ovl5(u8 arg0) {
    Arg a;

    a.n = 5;
    if (D_8016D9D4 - 4 < 2) {
        if (arg0 == 0) {
            a.x = 260.0f;
            a.y = 70.0f;
        } else if (arg0 == 1) {
            a.x = 260.0f;
            a.y = 140.0f;
        } else {
            return;
        }
    } else {
        if (arg0 != 0) {
            return;
        }
        a.x = 260.0f;
        a.y = 120.0f;
    }
    func_801409D4_ovl5(1, 0x37, 0xB, &a, 0, 1);
    a.x = 2.0f;
    a.y = 2.0f;
    func_801409D4_ovl5(1, 0x37, 0xE, &a, 0, 1);
    func_801409D4_ovl5(1, 0x37, 0xF, a.n + 10, 0, 1);
}
