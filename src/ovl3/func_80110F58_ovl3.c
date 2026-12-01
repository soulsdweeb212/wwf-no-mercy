#include "common.h"

typedef struct {
    s16 unk0[9][2];
    s16 unk24;
    u8 pad26[0x12];
} Row;

extern Row D_8015B828[];

void func_80110F58_ovl3(s32 arg0) {
    s32 a;
    s32 b;
    s32 i;

    if (arg0 == 0) {
        a = 0xA01;
        b = 0x41;
    } else {
        a = 0xA0A;
        b = 0x4A;
    }
    for (i = 0; i < 9; i++) {
        D_8015B828[arg0].unk0[i][0] = a++;
        D_8015B828[arg0].unk0[i][1] = b++;
    }
    D_8015B828[arg0].unk24 = 9;
}
