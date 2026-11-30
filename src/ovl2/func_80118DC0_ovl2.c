#include "common.h"

typedef struct {
    u8 pad0[0xEA];
    s16 unkEA;
} Unk80118DC0;

s32 func_80118DC0_ovl2(Unk80118DC0 *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    s32 k;
    if (arg1 < arg2 - arg4 || arg1 >= arg2 + arg3) {
        arg0->unkEA = 0;
        return 0;
    }
    if (arg1 >= arg2) {
        k = arg1 + 1;
        arg0->unkEA = (arg2 + arg3 - k) * (0x100 / arg3);
        return -1;
    }
    arg0->unkEA = 0xFF;
    return -1;
}
