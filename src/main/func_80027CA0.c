#include "common.h"

extern void *D_8008D2B8;
typedef struct H {
    s32 cnt;
    u8 p4[8];
    s32 fC;
    s32 f10;
    s32 f14;
    struct { s32 a; s32 b; } t[1];
} H;

void func_80027CA0(H *arg) {
    s32 i;
    s32 base = (s32)arg;
    H *h = arg;
    if (!(h->fC & 1)) {
        if (D_8008D2B8 == 0) D_8008D2B8 = h;
        h->fC = 1;
        h->f10 = 0;
        h->f14 = (s32)h + h->f14;
        for (i = 0; i < h->cnt; i++) {
            ((s32 *)h)[6 + i * 2] = base + ((s32 *)h)[6 + i * 2];
        }
    }
}
