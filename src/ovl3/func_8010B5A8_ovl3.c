#include "common.h"
#ifdef TARGET_PC
/* PC: overlay 1's files name this overlay 3 variable D_8015832C_ovl3 (it lies where overlay 2 has memory of its
 * own); overlay 3 uses the same name, so both reach one variable. */
#define D_8015832C D_8015832C_ovl3
#endif

extern s16 D_8015832C;
extern u16 D_80158218[];

void func_8010B5A8_ovl3(void) {
    s32 i;

    D_8015832C = 0;
    for (i = 0x3F; i >= 0; i--) {
        D_80158218[i] = 0;
    }
}
