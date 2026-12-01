#include "common.h"

typedef struct {
    u8 pad0[0x104];
    s32 unk104;
    u8 pad108[6];
    s16 unk10E;
    s16 unk110;
    s16 unk112;
    s16 unk114;
    s16 unk116;
    s16 unk118;
    s16 unk11A;
    s16 unk11C;
    s16 unk11E;
} Game;

extern Game D_800A9478;

typedef struct {
    u8 unk0;
    u8 unk1;
    s8 unk2;
    u8 unk3;
    s16 unk4;
    s16 unk6;
} Res;

typedef struct {
    u8 pad0[8];
    Res unk8[4];
} S800A84F0;

void func_80109FF4_ovl3(Res *, s32);
extern S800A84F0 D_800A84F0;

s32 func_8010A0B4_ovl3(s32 arg0, s32 arg1, s32 arg2) {
    s32 n;

    if (arg0 == arg1) {
        return 4;
    }
    if (arg0 < 0) {
        return 0;
    }
    if (arg0 >= D_800A9478.unk112 || arg1 < 0) {
        return 0;
    }
    if (arg1 >= D_800A9478.unk112) {
        return 0;
    }
    n = -1;
    if (arg1 < arg0) {
        if (arg2 == 1) {
            arg2 = 2;
        } else if (arg2 == 2) {
            arg2 = 1;
        }
    }
    func_80109FF4_ovl3(&D_800A84F0.unk8[n], arg2);
    return arg2;
}
