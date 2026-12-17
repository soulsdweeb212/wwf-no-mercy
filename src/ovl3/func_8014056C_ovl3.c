#include "common.h"

extern s32 D_800A9478;
extern u16 D_8015A932;

void *func_8014056C_ovl3(void) {
    return (D_8015A932 * 0xC) + (((s8 *)&D_800A9478 + 0x128));
}
