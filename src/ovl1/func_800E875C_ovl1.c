#include "common.h"

extern u16 *D_801064A8;
extern u8 D_801064AC[2];

void func_800E875C_ovl1(void) {
    s32 i;
    u16 *p;

    D_801064AC[0] = D_801064AC[1] = 0;
    p = D_801064A8 + 1;
    for (i = 1; i < 0xB0; i++, p++) {
        if (*p & 0x2000) {
            D_801064AC[0]++;
        }
        if (*p & 0x4000) {
            D_801064AC[1]++;
        }
    }
}
