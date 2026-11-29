#include "common.h"

typedef struct { s32 a; u8 p[0x1C]; u8 name[0x30]; } R;
extern R *D_800F613C;
extern s32 D_80104BDC;

s32 func_800E518C_ovl1(s32 i) {
    s32 r;
    if (i < D_80104BDC) {
        r = D_800F613C[i].a;
    } else {
        r = 0;
    }
    return r;
}
