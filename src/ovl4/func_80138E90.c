#include "common.h"

extern char D_80159998[];
extern char D_801599A4[];
extern char D_801599A8[];
extern char D_80159A30[];
extern u8 D_80159A7A;

s32 func_80138E90(u8 *arg0) {
    s32 i = 0;
    s32 neg = -1;
    s32 off;
    s32 t;
    u8 *p;
    p = &D_80159A7A;
    off = 0;
    do {
        if (*(s16 *)(D_80159A30 + off) != neg && *(s32 *)(D_80159998 + off) == *(s16 *)(arg0 + 0x9E)) {
            t = *(s32 *)(D_801599A4 + off);
            if (t < 0x7C) {
                if (t >= 0x79) {
                    if ((*p & 2) && (u32)(*(s32 *)(D_801599A8 + off) - 2) < 2 && !(*p & 1)) {
                        *p |= 0x10;
                        return 1;
                    }
                }
            }
        }
        p += 0x358;
        i++;
        off += 0x358;
    } while (i < 4);
    return 0;
}
