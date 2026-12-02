#include "common.h"

extern u8 D_8007AC58;
extern s8 D_8007D78C;

void func_8001B158(void) {
    s32 i;
    u8 *ptr;

    i = 0;
    ptr = &D_8007AC58;
    do {
        i += 1;
        *ptr |= 0x80;
        ptr += 0xDC;
    } while (i < 4);
    D_8007D78C = 2;
}
