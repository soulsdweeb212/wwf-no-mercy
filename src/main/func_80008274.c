#include "common.h"

extern u8 D_80067C60[];
s32 func_80008228(u8 *p, s32 unused);

u8 *func_80008274(u8 *p) {
    s32 i = func_80008228(p, 0);
    u8 *r;
    if (i < 0) {
        r = 0;
    } else {
        r = D_80067C60 + i;
    }
    return r;
}
