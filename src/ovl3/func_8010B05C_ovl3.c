#include "common.h"

typedef struct {
    u8 pad0[0x104];
    s32 unk104;
} Game;

typedef struct {
    u8 pad0[8];
    s32 unk8;
} S800A10E4;

typedef struct {
    u8 pad0[0x34];
    s32 unk34;
} S800AA050;

extern Game D_800A9478;
extern s32 D_8008FA60;
extern S800A10E4 D_800A10E4;
extern S800AA050 D_800AA050;
#ifndef TARGET_PC /* on PC, port_decls.h declares func_801091F0_ovl3 */
s32 func_801091F0_ovl3(void);
#endif

s32 func_8010B05C_ovl3(void) {
    s32 mode = D_800A9478.unk104;

    D_8008FA60 = -1;
    if (func_801091F0_ovl3() == 3) {
        return 0;
    }
    if (func_801091F0_ovl3() == 8) {
        return 0;
    }
    if (D_800A10E4.unk8 == 0) {
        return 0;
    }
    if (D_800AA050.unk34 < 0 || (D_800A10E4.unk8 & 0xA0000)) {
        return 0;
    }
    if (mode & 0x80) {
        if (mode & 1) {
            if (D_800A10E4.unk8 & 1) {
                D_8008FA60 = 0;
            } else if (D_800A10E4.unk8 & 2) {
                D_8008FA60 = 1;
            }
        } else if (D_800A10E4.unk8 & 1) {
            D_8008FA60 = 0;
        } else if (D_800A10E4.unk8 & 2) {
            D_8008FA60 = 1;
        } else if (D_800A10E4.unk8 & 4) {
            D_8008FA60 = 2;
        }
    } else if (mode & 0x20C) {
        if (D_800A10E4.unk8 & 1) {
            D_8008FA60 = 0;
        } else if (D_800A10E4.unk8 & 2) {
            D_8008FA60 = 1;
        } else if (D_800A10E4.unk8 & 4) {
            D_8008FA60 = 2;
        } else if ((mode & 0x200) && (D_800A10E4.unk8 & 8)) {
            D_8008FA60 = 3;
        }
    } else if (mode & 2) {
        if (D_800A10E4.unk8 & 0x200) {
            D_8008FA60 = 0;
        } else if (D_800A10E4.unk8 & 0x100) {
            D_8008FA60 = 2;
        }
    } else {
        if (D_800A10E4.unk8 & 1) {
            D_8008FA60 = 0;
        } else if (D_800A10E4.unk8 & 2) {
            D_8008FA60 = 1;
        }
    }
    return -(D_8008FA60 >= 0);
}
