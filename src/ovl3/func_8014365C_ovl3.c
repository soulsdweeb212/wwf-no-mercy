#include "common.h"

extern u16 *D_8015B924;
extern u16 *D_801064A8;

void func_8014365C_ovl3(void) {
    s32 i;

    for (i = 0; i < 0xB0; i++) {
        D_8015B924[i] = D_801064A8[i] & 0xEFFF;
    }
}
