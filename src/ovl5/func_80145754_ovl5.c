#include "common.h"

typedef struct {
    s32 n;
    f32 x, y, unkC, unk10;
} Arg;

extern s32 D_8016D8A8;
extern s32 D_8016D8AC;

s32 func_801409D4_ovl5();

void func_80145754_ovl5(void) {
    Arg arg;
    s32 i;

    arg.n = 10;
    arg.x = D_8016D8A8;
    arg.y = D_8016D8AC;
    for (i = 0; i < 0x12; i++) {
        if (func_801409D4_ovl5(2, i, 0x16, 0, 0, 0) != 0) {
            func_801409D4_ovl5(2, i, 0xB, &arg, 0, 1);
            func_801409D4_ovl5(2, i, 0xF, arg.n, 0, 1);
        }
        func_801409D4_ovl5(2, i, 0x26, 0, 0, 0);
    }
    for (i = 0x12; i < 0x16; i++) {
        if (func_801409D4_ovl5(2, i, 0x16, 0, 0, 0) != 0) {
            func_801409D4_ovl5(2, i, 0xF, arg.n, 0, 1);
        }
    }
}
