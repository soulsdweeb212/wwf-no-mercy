#include "common.h"

#ifdef TARGET_PC
/* PC: the smallest index, 0x401, is the table at 0x8004838E, 0x3E bytes into the data at D_80048350. On the PC the two
 * names would be separate variables, so the PC counts from D_80048350. */
extern u8 D_80048350[];
#define D_80047B8C ((u16 *)((uptr)D_80048350 - 0x7C4))
#else
extern u16 D_80047B8C[];
#endif
extern s32 func_8000367C(s32, s32, s32, s32, s32);

s32 func_800173C0(s32 a) {
    s32 r = 0;
    s16 t;
    s32 v;
    if ((u16)(a - 0x401) < 0x2C) {
        t = D_80047B8C[(s16)a];
    } else {
        t = a;
    }
    v = t;
    if (v >= 0) {
        if (v < 0xB5) {
            r = func_8000367C(v, 0x80, 0x80, 1, -1);
        }
    }
    return r;
}
