#include "common.h"

s32 func_801409D4_ovl5(s32, s32, s32, s32, s32, s32);
extern s32 D_80150674;

void func_801260FC_ovl5(void) {
    s32 i;

    for (i = 0; i < D_80150674; i++) {
        func_801409D4_ovl5(1, i + 1, 0xF, 5, 0, 0);
    }
    func_801409D4_ovl5(1, 0xA, 0xF, 5, 0, 0);
}
