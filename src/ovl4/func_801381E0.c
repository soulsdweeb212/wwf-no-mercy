#include "common.h"

typedef struct P {
    char pad0[0x14];
    s32 f14;
    char pad18[0x6a];
    u16 f82;
    char pad84[0x48];
    s16 fCC;
    char padCE[0x1b];
    u8 fE9;
    char padEA[0x12];
    f32 fFC;
    char pad100[4];
    f32 f104;
} P;
extern f64 D_80151750;
extern f64 D_80151758;

s32 func_801381E0(P *p) {
    s32 t;
    if ((p->f82 & 1) && p->f14 == 0xA) {
        t = ((p->fE9 & 0x20) == 0) * 2;
        if (t == p->fCC) return 1;
    }
    if (p->f82 & 2) {
        if (p->fE9 & 0x20) {
            if (D_80151750 < p->fFC) {
                if (D_80151750 < p->f104) return 1;
            }
        } else {
            if (p->fFC < D_80151758) {
                if (p->f104 < D_80151758) return 1;
            }
        }
    }
    return 0;
}
