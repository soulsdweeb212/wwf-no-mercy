#include "common.h"

extern void bzero(void *, int);
void func_8001A4A4(s32 a0, s32 a1, u8 *p, s32 sel)
{
    bzero(p, 0x3F);
    switch (sel) {
    case 0:
        return;
    case 1:
        p[0] = 0;
        p[3] = 0x12;
        p[0x27] = 1;
        p[0x30] = 1;
        p[0xF] = 0x56;
        p[0x12] = 1;
        p[0x13] = 4;
        p[0x15] = 1;
        p[0x3C] = 0x54;
        break;
    case 2:
        p[0] = 6;
        p[3] = 0x12;
        p[6] = 0x4E;
        p[0x30] = 1;
        p[0xC] = 8;
        p[0xF] = 0x49;
        p[0x12] = 0x17;
        p[0x13] = 1;
        p[0x15] = 0x3C;
        p[0x3C] = 0x55;
        break;
    case 3:
        p[0] = 2;
        p[1] = 3;
        p[3] = 0x7F;
        p[0x1E] = 6;
        p[0x30] = 0x15;
        p[0x1B] = 0xD;
        p[0x1F] = 3;
        p[0x3C] = 0x52;
        break;
    default:
        return;
    }
}
