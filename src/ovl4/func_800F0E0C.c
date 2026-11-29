#include "common.h"

extern s16 D_8014521C[];
extern u8 *D_8016B8E8;

s32 func_800F0E0C(s32 arg0, s32 arg1) {
    char pad[8];
    s16 *p;
    s32 i;
    s32 key = arg0;
    if (arg1 > 10) arg1 = 10;
    i = 0;
    if (arg1 > 0) {
        s16 *base = D_8014521C;
        p = base + *(s16 *)(D_8016B8E8 + 0x9E) * 10;
        do {
            i++;
            if (*p == key) return 1;
            p++;
        } while (i < arg1);
    }
    return 0;
}
