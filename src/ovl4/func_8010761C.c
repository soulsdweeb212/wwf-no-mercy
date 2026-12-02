#include "common.h"

typedef struct Brain {
    char pad0[0xC];
    s16 unkC;
} Brain;

extern f64 D_801503F8;
extern f32 D_8015967C;
extern Brain *D_8015A6F0;

void func_800FCEB4(s32);

void func_8010761C(void) {
    if (D_8015967C < D_801503F8) {
        func_800FCEB4(0);
    }
    D_8015A6F0->unkC = 0x400;
}
