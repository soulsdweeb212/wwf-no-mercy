#include "common.h"
#ifdef TARGET_PC
/* PC: overlay 1's files name this overlay 3 variable D_8015B9E0_ovl3 (it lies where overlay 2 has memory of its
 * own); overlay 3 uses the same name, so both reach one variable. */
#define D_8015B9E0 D_8015B9E0_ovl3
#endif

typedef struct {
    u8 pad0[0x34];
    s32 unk34;
    s8 unk38;
} S800AA050;

extern S800AA050 D_800AA050;
extern s32 D_80158208;
extern s32 D_8015B9E0;

s32 func_8012E270_ovl3(void);

s32 func_8013BA00_ovl3(void) {
    s32 r;

    D_80158208 = D_800AA050.unk34 = -1;
    r = func_8012E270_ovl3();
    D_8015B9E0 = 0x402;
    return r;
}
