#include "common.h"

typedef struct {
    s32 unk0;
} Dummy;

typedef struct {
    u8 pad0[0x60];
    u16 unk60;
    u8 pad62[0x26];
} Obj;

typedef struct {
    s16 unk0;
    u8 pad2[0xE];
    Obj *unk10;
    u8 pad14[0x124];
} Scene;

extern s16 D_800457A4;
extern u16 D_8014FD04[];
extern Scene D_80158364[];

s32 func_801240AC_ovl3(void) {
    s32 r = -1;
    s32 i;

    for (i = 0; i < 8; i++) {
        if (D_80158364[D_800457A4].unk10[D_80158364[D_800457A4].unk0].unk60 == D_8014FD04[i]) {
            r = i;
            break;
        }
    }
    return r;
}
