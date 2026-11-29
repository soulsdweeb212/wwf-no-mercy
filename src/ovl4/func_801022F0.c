#include "common.h"

typedef struct { char p[0xEE]; u8 fEE; } U;
extern U *D_8016B8E8, *D_80159618;
s32 func_80102360(s32);
s32 func_8012E040(s32);
s32 func_801022F0(void) {
    s32 lim = 0x50;
    if (func_80102360(1) > lim) {
        if (!(D_8016B8E8->fEE & 4)) {
            if (!(D_80159618->fEE & 4)) {
                if (func_8012E040(0x96) != 0) return 1;
            }
        }
    }
    return 0;
}
