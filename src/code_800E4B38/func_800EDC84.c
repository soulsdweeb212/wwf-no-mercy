#include "common.h"

extern char D_801599A4[], D_80159A14[];

s32 func_800EDC84(s32 arg0) {
    s32 i = 0;
    s32 off;
    u16 *p = (u16 *)D_80159A14;
    for (off = 0; i < 4; i++, off += 0x358) {
        if ((u32)(*(s32 *)(D_801599A4 + off) - 0x6E) < 2) {
            if (arg0 == 0) {
                if (*p & 4) return 0;
            } else {
                if (*p & 8) return 0;
            }
        }
        p = (u16 *)((char *)p + 0x358);
    }
    return 1;
}
