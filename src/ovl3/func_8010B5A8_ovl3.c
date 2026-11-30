#include "common.h"

extern s16 D_8015832C;
extern u16 D_80158218[];

void func_8010B5A8_ovl3(void) {
    s32 i;

    D_8015832C = 0;
    for (i = 0x3F; i >= 0; i--) {
        D_80158218[i] = 0;
    }
}
