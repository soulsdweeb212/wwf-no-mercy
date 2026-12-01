#include "common.h"

typedef struct {
    u8 pad0[0x104];
    s32 unk104;
} Game;

typedef struct {
    u8 pad0[8];
    s32 unk8;
} S800A10E4;

extern Game D_800A9478;
extern S800A10E4 D_800A10E4;

s32 func_8010AED8_ovl3(s32 a) {
    if (D_800A9478.unk104 & 2) {
        if (D_800A10E4.unk8 & 0x200) {
            return (a == 0 || a == 1) ? 1 : 2;
        }
        if (D_800A10E4.unk8 & 0x100) {
            return (a == 2 || a == 3) ? 1 : 2;
        }
        return 3;
    }
    if (D_800A10E4.unk8 & 1) {
        return a == 0 ? 1 : 2;
    }
    if (D_800A10E4.unk8 & 2) {
        return a == 1 ? 1 : 2;
    }
    if (D_800A9478.unk104 & 0x204) {
        if (D_800A10E4.unk8 & 4) {
            return a == 2 ? 1 : 2;
        }
    }
    if (D_800A9478.unk104 & 0x200) {
        if (D_800A10E4.unk8 & 8) {
            return a == 3 ? 1 : 2;
        }
    }
    return 3;
}
