#include "common.h"

extern u8 D_80067C60[];
void *func_80008110(s32, s32);
void bzero(void *, s32);

void func_80008214(u8 *p) {
    *(s32 *)(p + 0x50) = 0;
    *(s32 *)(p + 0x54) = 0;
    *p = 0xFF;
}



