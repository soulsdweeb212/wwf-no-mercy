#include "common.h"
#ifdef TARGET_PC
/* PC: overlay 1's files name this overlay 3 variable D_8015A932_ovl3 (it lies where overlay 2 has memory of its
 * own); overlay 3 uses the same name, so both reach one variable. */
#define D_8015A932 D_8015A932_ovl3
#endif

extern s32 D_800A9478;
extern u16 D_8015A932;

void *func_8014056C_ovl3(void) {
    return (D_8015A932 * 0xC) + (((s8 *)&D_800A9478 + 0x128));
}
