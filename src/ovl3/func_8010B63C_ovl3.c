#include "common.h"
#ifdef TARGET_PC
/* PC: overlay 1's files name this overlay 3 variable D_8015832C_ovl3 (it lies where overlay 2 has memory of its
 * own); overlay 3 uses the same name, so both reach one variable. */
#define D_8015832C D_8015832C_ovl3
#endif

extern s16 D_8015832C;
extern u8 D_80158217[];

s32 func_8010B63C_ovl3(s32 n) {
    s32 i = D_8015832C - n;

    if (i <= 0) {
        i = -1;
    } else {
        i = D_80158217[i * 2];
    }
    return i;
}
