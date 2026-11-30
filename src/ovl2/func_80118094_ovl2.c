#include "common.h"

typedef struct {
    u8 unk0;
    s8 unk1;
    u16 unk2;
} Unk8016CDB8;

void func_8011E304_ovl2(s32, s32, s32, s32);
extern Unk8016CDB8 *D_8016CDB8;

void func_80118094_ovl2(s32 arg0) {
    s32 x;
    s32 y;
    s32 z;

    switch (D_8016CDB8->unk2 & 0xF000) {
    case 0x1000:
        x = 0x80;
        y = 0x40;
        z = 0x40;
        break;
    case 0x2000:
        x = 0x40;
        y = 0x80;
        z = 0x40;
        break;
    case 0x3000:
        x = 0x20;
        y = 0x40;
        z = 0x80;
        break;
    case 0x4000:
        x = 0x60;
        y = 0x20;
        z = 0x80;
        break;
    case 0x5000:
        x = 0x40;
        y = 0x80;
        z = 0x80;
        break;
    case 0x6000:
        x = 0x80;
        y = 0x60;
        z = 0x40;
        break;
    case 0x7000:
        x = 0x60;
        y = 0x20;
        z = 0x20;
        break;
    case 0x8000:
        z = 0x80;
        x = 0x60;
        y = 0x60;
        break;
    case 0x9000:
        x = 0x60;
        y = 0x60;
        z = 0x60;
        break;
    default:
        x = 0x80;
        y = 0x80;
        z = 0x80;
        break;
    case 0xF000:
        return;
    }
    if (arg0 < 0) {
        x = -x;
        y = -y;
        z = -z;
    }
    func_8011E304_ovl2(x, y, z, arg0);
}
