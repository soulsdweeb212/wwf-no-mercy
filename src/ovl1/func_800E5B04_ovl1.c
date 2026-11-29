#include "common.h"

typedef struct {
    u8 b[0x20];
} Sig;

s32 func_80005248(s32, u8 *, s32, s32);
extern Sig D_801032D4;
extern u8 *D_80104BD4;

s32 func_800E5B04_ovl1(void) {
    Sig sig = D_801032D4;
    s32 r;
    s32 i;

    r = func_80005248(0, D_80104BD4, 0xA000, 0x440);
    if (r == 0) {
        for (i = 0; i < 0x20; i++) {
            if (sig.b[i] != D_80104BD4[i]) {
                r = 4;
            }
        }
    }
    return r;
}
