#include "common.h"

typedef struct Vtx {
    char pad0[0xF];
    s8 unkF;
} Vtx;                                  /* 0x10 */

void func_80113D98_ovl3(Vtx *vtx, s8 alpha) {
    s32 i;

    for (i = 0; i < 4; i++) {
        vtx->unkF = alpha;
        vtx++;
    }
}
