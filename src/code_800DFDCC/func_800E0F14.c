#include "common.h"

extern s8 D_800A9462;
extern s16 D_80154622;
extern s16 D_80154628[];
typedef struct { u32 *p; u8 pad[0xD8]; } S;
extern S D_80153A9C[];
extern S D_80153C54[];

void func_800E0F14(void) {
    u32 i;
    u32 *q;
    s32 lim = 10;
    if (D_800A9462 == 2) lim = 20;
    if (D_80154622 < lim) {
        for (i = 0; i < 2; i++) {
            D_80154628[i] = -1;
            q = D_80153A9C[i].p;
            if (!(*q & 0x80)) {
                *q |= 0x80;
                *D_80153C54[i].p |= 0x80;
            }
        }
    }
    D_80154622 = 0;
}
