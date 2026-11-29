#include "common.h"

typedef struct { u8 pad[0x20]; u8 n[0x30]; } R;
extern R *D_800F613C;
extern s32 D_80104BDC;
extern u8 D_801032D0[];
u8 *func_800E514C_ovl1(s32 i) {
    if (i >= D_80104BDC) {
        return D_801032D0;
    }
    return D_800F613C[i].n;
}
