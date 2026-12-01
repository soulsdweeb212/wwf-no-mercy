#include "common.h"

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
