#include "common.h"

typedef struct {
    u8 pad0[0xA];
    u8 unkA;
} Unk54;

extern Unk54 *D_80097F14;
extern u16 D_800F8BA0[];

u16 func_800EE4FC_ovl1(s32 arg0) {
    u16 ret;

    switch (arg0) {
        case 16:
            ret = (D_80097F14->unkA & 0xF) | 0x200;
            break;
        case 17:
            ret = ((D_80097F14->unkA + 0xA) & 0xF) | 0x200;
            break;
        default:
            ret = D_800F8BA0[arg0];
            break;
    }
    return ret;
}
