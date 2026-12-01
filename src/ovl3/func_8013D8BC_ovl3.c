#include "common.h"

typedef struct {
    u8 pad0[0x104];
    s32 unk104;
} Game;

extern Game D_800A9478;

s32 func_8013D8BC_ovl3(s32 arg0, s32 arg1) {
    if (arg1 == 0x15 && (D_800A9478.unk104 & 2)) {
        return 0;
    }
    return arg0 & (1 << arg1);
}
