#include "common.h"

typedef struct { u8 pad0[0x24]; s32 unk24; s32 unk28; s32 unk2C; s32 unk30; } S800A10E4;
extern S800A10E4 D_800A10E4;

s32 func_8010F558_ovl3(s32 arg0) {
    D_800A10E4.unk28 += D_800A10E4.unk2C;
    if (arg0 == 0) {
        D_800A10E4.unk2C += 2;
    }
    if (D_800A10E4.unk28 >= 0x100) {
        D_800A10E4.unk28 = 0;
        return -1;
    }
    return 0;
}
