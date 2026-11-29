#include "common.h"

extern u16 *D_8010642C;
extern u16 D_80106448;

s32 func_800E834C_ovl1(s32 arg0) {
    s32 i;
    s32 pad[1];

    for (i = 0; i < D_80106448; i++) {
        if (D_8010642C[i] == arg0) {
            break;
        }
        if (arg0 < D_8010642C[i]) {
            i--;
            break;
        }
    }
    return i;
}
