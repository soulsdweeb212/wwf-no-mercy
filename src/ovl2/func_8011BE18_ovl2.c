#include "common.h"

void bcopy(void *, void *, s32);
extern s16 D_80152728[16];

void func_8011BE18_ovl2(s32 arg0) {
    s16 buf[16];
    s32 j = 1;
    s32 i;

    buf[0] = arg0;
    for (i = 0; i < 16; i++) {
        if (D_80152728[i] != arg0) {
            buf[j++] = D_80152728[i];
        }
    }
    bcopy(buf, D_80152728, 0x20);
}
