#include "common.h"

typedef struct { s32 a; s32 b; } P2;
extern P2 *D_80053124[];
extern s32 D_80053120;
extern u8 *D_800A9958;
s32 func_8002AA90();
s32 func_800331A4();

s32 func_8002AD88(void) {
    P2 **p = D_80053124;
    s32 m;
    s32 v;
    m = 0;
    if (*p != 0) {
        do {
            v = (*p)->a;
            if (m < v) m = v;
            p++;
        } while (*p != 0);
    }
    return m;
}

s32 func_8002AE10(s32 i) {
    u8 *r;
    if (!(i < D_80053120)) {
        return 1;
    }
    func_8002AA90(D_80053124[i]);
    r = *(u8 **)(D_800A9958 + 0x34);
    func_800331A4(*(s32 *)(r + 0x20), 1, r);
    return 0;
}
