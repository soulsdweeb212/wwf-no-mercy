#include "common.h"

extern s32 D_80055B00;
extern s32 D_80055B08;
extern s32 D_80055B0C;
extern s32 D_80055B14;
extern s32 D_80055B18;
extern s32 D_80055B1C;
extern s32 D_80055B24;

s32 *func_80009594(s32 arg0) {
    s32 temp_a0;

    temp_a0 = arg0 & 0x8C0;
    switch (temp_a0) {
    case 0x40:
        return &D_80055B00;
    case 0x80:
        return &D_80055B08;
    case 0xC0:
        return &D_80055B0C;
    case 0x8C0:
        return &D_80055B14;
    case 0x800:
        return &D_80055B18;
    case 0x840:
        return &D_80055B1C;
    default:
        return &D_80055B24;
    }
}
