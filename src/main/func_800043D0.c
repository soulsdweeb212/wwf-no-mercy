#include "common.h"

extern s32 func_80004148(s32);
extern s32 func_80004368(u32 *);
extern void bcopy(void *, void *, s32);
extern void bzero(void *, s32);
extern char D_80062CA8[];
extern u32 D_80062CB0;
extern u32 D_80062CB4;
extern s16 D_80062DAA;
extern u32 D_80062DB0;
extern u32 D_80062DB4;

s32 func_800043D0(void) {
    s16 i;
    s32 ret = -1;
    u32 *p;
    u32 *q;
    bzero(D_80062CA8, 0x80);
    for (i = 0; i < 0x3FE; i++) {
        if (func_80004148(i) == 0) {
            p = &D_80062DB0;
            q = &D_80062CB0;
            if (func_80004368(p) == 0 && D_80062DAA == 0x4000) {
                if (*p > *q || (*p == *q && D_80062DB4 > D_80062CB4)) {
                    bcopy((char *)p - 8, (char *)q - 8, 0x80);
                    ret = 0;
                }
            }
        }
    }
    return ret;
}
