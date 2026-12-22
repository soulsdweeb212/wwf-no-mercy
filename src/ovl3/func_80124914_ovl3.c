#include "common.h"
#ifdef TARGET_PC
/* PC: overlay 4 uses 0x8014FC48 for a variable of its own; overlay 3's is D_8014FC48_ovl3. */
#define D_8014FC48 D_8014FC48_ovl3
#endif

extern s32 D_8014FC48[];

void func_80124914_ovl3(s32 arg0, s32 *arg1, s32 *arg2) {
    s32 pad[1];

    arg1[0] -= D_8014FC48[arg0 & 0xF];
    arg0 -= 3;
    arg1[1] += D_8014FC48[arg0 & 0xF];
    arg0 -= 1;
    arg2[0] -= D_8014FC48[arg0 & 0xF];
    arg0 -= 3;
    arg2[1] += D_8014FC48[arg0 & 0xF];
}
