#include "common.h"

extern u16 D_8005002C[];
extern u8 D_80050030[];

u8 func_800196F0(u16 *arg0, s32 arg1, u16 *arg2, u16 *arg3) {
    u16 buf[8];
    u32 ret;
    u32 i;
    u32 j;
    s32 start;
    u16 v;
    u32 w;
    u16 m;
    s32 s;

    start = arg1 + 0x10;
    ret = 0;
    for (i = 0; i < 2; i++) {
        buf[i] = 0xFF;
        buf[i + 4] = 0;
        for (j = start; (u8)j < (u8)start + 0x10; j++) {
#ifdef TARGET_PC /* on PC, the palette stays in the N64's byte order; the results are plain numbers */
            v = READ_BE16(&arg0[(u8)j]);
#else
            v = arg0[(u8)j];
#endif
            m = D_8005002C[i];
            w = v;
            if ((w & ~m) == 0) {
                if (w >= 2) {
                    s = (v & m) >> D_80050030[i];
                    ret |= 1 << i;
                    if ((u16)s < 0x10) {
                        if (arg3[i] < w) {
                            arg3[i] = v;
#ifdef TARGET_PC
                            arg2[i] = READ_BE16(&arg0[(u8)j - 16]);
#else
                            arg2[i] = arg0[(u8)j - 16];
#endif
                        }
                    } else if ((u16)s < buf[i]) {
                        buf[i] = s;
#ifdef TARGET_PC
                        buf[i + 4] = READ_BE16(&arg0[(u8)j - 16]);
#else
                        buf[i + 4] = arg0[(u8)j - 16];
#endif
                    }
                }
            }
        }
        if (arg3[i] == 0) {
            arg2[i] = buf[i + 4];
        }
    }
    return ret;
}
