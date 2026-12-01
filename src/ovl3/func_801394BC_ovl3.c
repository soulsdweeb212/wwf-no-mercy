#include "common.h"

typedef struct {
    u8 pad0[0x34];
    s32 unk34;
} S800AA050;

typedef struct {
    u8 pad0[0x100];
    s8 unk100;
    u8 unk101;
} S800A9478;

void func_80109264_ovl3(void);
extern S800AA050 D_800AA050;
extern S800A9478 D_800A9478;

s32 func_801394BC_ovl3(s32 arg0) {
    func_80109264_ovl3();
    D_800AA050.unk34 = -1;
    switch (arg0) {
    case 0:
        D_800A9478.unk101 = 0;
        break;
    case 1:
        D_800A9478.unk101 = 1;
        break;
    case 2:
        D_800A9478.unk101 = 2;
        break;
    case 3:
        D_800A9478.unk101 = 3;
        break;
    case 4:
        D_800A9478.unk101 = 4;
        break;
    case 5:
        D_800A9478.unk101 = 5;
        break;
    case 6:
        D_800A9478.unk101 = 6;
        break;
    }
    return 0x1A;
}
