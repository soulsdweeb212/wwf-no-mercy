#include "common.h"

extern s32 func_80036CD0();
extern s32 func_80037920(void *, long long, long long, void *, void *);
extern s32 func_80038BD0();
extern s32 __osContRamWrite();
extern char D_8009FE70[];
extern char D_800A8738[];
extern char D_800A98C8[];

s32 func_80038EF0(s32 *a, s32 b) {
    char buf[32];
    s32 r;
    s32 i;

    for (i = 0; i < 32; i++) {
        buf[i] = b;
    }
    r = __osContRamWrite(a[1], a[2], 0x580, buf, 0);
    if (r == 2) {
        r = func_80038BD0(a[1], a, a[2]);
        if (r == 0) {
            r = __osContRamWrite(a[1], a[2], 0x580, buf, 0);
            if (r == 2) {
                r = 4;
            }
        }
    }
    if (b != 0) {
        func_80037920(D_800A8738, 0x55D4A8, 0, D_800A98C8, D_8009FE70);
        func_80036CD0(D_800A98C8, 0, 1);
    }
    return r;
}
