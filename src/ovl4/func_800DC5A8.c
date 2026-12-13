#include "common.h"

extern s8 D_80144C1C[];

void func_800DC5A8(void *arg0, void *arg1) {
    u8 *out = (u8 *)arg1;
    u16 *p;
    u32 i, j;
    s32 best = 0;
    s32 idx = -1;
    s32 v;
    u16 c;

#ifdef TARGET_PC /* on PC, arg0 is port.h's ModelPart, whose palette stays in the N64's byte order */
    p = ((ModelPart *)arg0)->pal;
#else
    p = *(u16 **)((u8 *)arg0 + 0x24);
#endif
    for (i = 0; i < 16; i++) {
#ifdef TARGET_PC
        c = READ_BE16(p);
        p++;
#else
        c = *p++;
#endif
        for (j = 0; j < 3; j++) {
            v = (c >> D_80144C1C[j]) & 0x1F;
            if (best < v) {
                best = v;
                idx = i;
            }
        }
    }
    if ((s8)idx >= 0) {
#ifdef TARGET_PC
        p = ((ModelPart *)arg0)->pal;
        c = READ_BE16(p + (s8)idx);
#else
        p = *(u16 **)((u8 *)arg0 + 0x24);
        c = p[(s8)idx];
#endif
        out[0x20] = (c >> 8) & 0xF8;
        out[0x21] = (c >> 3) & 0xF8;
        out[0x22] = (c << 2) & 0xF8;
        for (j = 0; j < 3; j++) {
            u8 *q = out + j;
            if (q[0x20] != 0) {
                q[0x20] += 7;
            }
        }
    } else {
        for (j = 0; j < 3; j++) {
            u8 *q = out + j;
            q[0x20] = 0xFF;
        }
    }
}
