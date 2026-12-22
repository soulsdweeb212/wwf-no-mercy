#include "common.h"
#ifdef TARGET_PC
/* PC: overlay 1's files name this overlay 3 variable D_8015832C_ovl3 (it lies where overlay 2 has memory of its
 * own); overlay 3 uses the same name, so both reach one variable. */
#define D_8015832C D_8015832C_ovl3
#endif

extern s16 D_8015832C;
extern u16 D_80158218[];

void func_8010B5D4_ovl3(s32 a, s32 b) {
    if (D_8015832C < 0) {
        D_8015832C = 0;
    }
    D_80158218[D_8015832C++] = a | (b << 8);
    if (D_8015832C >= 0x40) {
        D_8015832C = 0;
    }
}
