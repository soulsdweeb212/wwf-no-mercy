#include "common.h"

extern s16 *D_801506B0;

s16 func_8012865C_ovl5(s32 arg0) {
    s16 id;

    if (D_801506B0 == NULL) {
        id = 0;
    } else {
        id = D_801506B0[arg0];
        if (id == -1) {
            id = 0;
        }
    }
    return id;
}
