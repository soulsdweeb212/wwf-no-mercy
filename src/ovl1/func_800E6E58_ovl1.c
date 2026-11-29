#include "common.h"

typedef struct {
    u8 pad0[0x318];
} Unk80106128;

s32 func_800E6540_ovl1(Unk80106128 *, s32);
s32 func_800E6E2C_ovl1(s32);
extern s32 D_801056E0;
extern Unk80106128 *D_80106128;

s32 func_800E6E58_ovl1(s32 arg0) {
    s32 flag = (u32) (D_801056E0 + 0x19) < 2;

    if (func_800E6540_ovl1(&D_80106128[arg0], flag) != 0) {
        return -1;
    }
    return func_800E6E2C_ovl1(arg0);
}
