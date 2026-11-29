#include "common.h"

s32 func_8000AA80(s32, s32);

void func_80114CC4(char *arg0, s32 arg1, s32 arg2) {
    s32 a;
    char *p;

    a = func_8000AA80(arg1, arg2);
    switch (a) {
    case 0x1F4:
        a = 0x78;
        break;
    case 0x1F5:
        a = 0x8C;
        break;
    case 0x1F6:
        a = 0x12C;
        break;
    case 0x1F7:
        a = 0x78;
        break;
    }
    *(s8 *)(*(char **)(arg0 + 0x2E4) + 0x15) = a / 42;
    p = *(char **)(arg0 + 0x2E4);
    *(s32 *)(p + 0x34) &= ~0x1C00;
    if (a < 0x83) {
        *(s32 *)(*(char **)(arg0 + 0x2E4) + 0x34) |= 0x400;
    } else if (a >= 0x12C) {
        *(s32 *)(*(char **)(arg0 + 0x2E4) + 0x34) |= 0x1000;
    } else {
        *(s32 *)(*(char **)(arg0 + 0x2E4) + 0x34) |= 0x800;
    }
}
