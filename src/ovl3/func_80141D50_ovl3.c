#include "common.h"

typedef struct {
    s8 unk0[2];
    s8 unk2;
    s8 unk3;
    u8 unk4;
    u8 unk5;
    u8 unk6[4];
} Row;

u8 *func_800E6DDC_ovl1(s32);
u8 *func_80141A78_ovl3(s32, u8 *);
extern Row D_8014F7B0[];
extern u8 D_8014E3DC[];

void func_80141D50_ovl3(s32 arg0, s32 arg1, u8 *arg2) {
    u8 *p;
    s32 j = 0;
    s32 i;
    s32 n;
    Row *row;

    switch (D_8014F7B0[arg0].unk5) {
        case 0xFF:
            return;
        case 0x41:
            p = func_80141A78_ovl3(0, func_800E6DDC_ovl1(0));
            break;
        case 0x81:
            p = func_80141A78_ovl3(0xD, func_800E6DDC_ovl1(0));
            break;
        default:
            p = func_80141A78_ovl3(arg0, func_800E6DDC_ovl1(0));
            break;
    }
    row = D_8014F7B0;
    row += arg0;
    n = row->unk3;
    for (i = 0; i < n; i++) {
        if (i == 2) {
            p = func_80141A78_ovl3(0x11, func_800E6DDC_ovl1(0));
        }
        if ((arg1 >> i) & 1) {
            (p + (i & 1))[1] = D_8014E3DC[arg2[j++]];
        }
    }
}
