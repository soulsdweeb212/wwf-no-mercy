#include "common.h"

typedef struct {
    u8 pad0[8];
    s32 unk8;
} S800A10E4;

typedef struct {
    u8 pad0[0x104];
    s32 unk104;
} S800A9478;

extern S800A10E4 D_800A10E4;
extern S800A9478 D_800A9478;

s32 func_80138360_ovl3(void) {
    s32 r;

    if (D_800A10E4.unk8 == 0) {
        return 0;
    }
    if (D_800A9478.unk104 & 4) {
        if (D_800A10E4.unk8 & 1) {
            r = 1;
        } else if (D_800A10E4.unk8 & 2) {
            r = 2;
        } else {
            r = (D_800A10E4.unk8 & 4) ? 3 : 0xF;
        }
        if (D_800A10E4.unk8 & 0x10) {
            r |= 4;
        } else if (D_800A10E4.unk8 & 0x20) {
            r |= 8;
        } else if (D_800A10E4.unk8 & 0x40) {
            r |= 0xC;
        }
    } else if (D_800A9478.unk104 & 0xA) {
        if (D_800A10E4.unk8 & 0x200) {
            r = 1;
        } else {
            r = (D_800A10E4.unk8 & 0x100) ? 2 : 3;
        }
    } else {
        if (D_800A10E4.unk8 & 1) {
            r = 1;
        } else {
            r = (D_800A10E4.unk8 & 2) ? 2 : 3;
        }
    }
    return r;
}
