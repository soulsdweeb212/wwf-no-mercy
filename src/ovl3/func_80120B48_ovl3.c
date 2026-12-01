#include "common.h"

typedef struct {
    s32 min;
    s32 max;
} Range;

typedef struct {
    s16 unk0;
    s16 unk2;
    u8 pad4[0x14];
    s16 unk18;
    s16 unk1A;
} Box;

void func_80120B48_ovl3(Box *arg0, s32 *arg1, s32 *arg2, s32 arg3, s32 arg4) {
    arg1[0] = arg0->unk0;
    arg1[1] = arg0->unk18;
    if (arg4 & 0x80) {
        arg2[0] = arg0->unk2 + (arg3 % 7 * 2 + 2) * 7;
        arg2[1] = arg0->unk1A + (arg3 % 7 * 2 + 2) * 7;
        if (arg3 < 7) {
            arg1[1] = 0;
        } else {
            arg1[0] = 0;
        }
    } else {
        arg2[0] = arg0->unk2 + (arg3 * 2 + 2) * 7;
        arg2[1] = arg0->unk1A + (arg3 * 2 + 2) * 7;
    }
}
