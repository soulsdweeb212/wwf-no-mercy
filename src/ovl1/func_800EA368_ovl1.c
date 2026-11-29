#include "common.h"

typedef struct {
    u8 unk0;
    u8 unk1;
} E80104C08;


typedef struct {
    u8 pad0[0x112];
    s16 unk112;
} S800A9478;

extern s32 D_800A9418;
extern S800A9478 D_800A9478;
extern E80104C08 D_80104C08[];

s32 func_800EA368_ovl1(void) {
    s32 r = D_80104C08[0].unk1;
    E80104C08 *p = D_80104C08;
    s32 i;
    s32 n;
    s32 pad[1];

    if (D_800A9418 & 2) {
        if (p[2].unk0 == 1) {
            r = -1;
        } else if (p[1].unk0 == 2 && D_80104C08[2].unk0 == 2) {
            r = -2;
        }
    } else if (D_80104C08[1].unk0 == 1) {
        r = -1;
    }
    n = 0;
    for (i = 0; i < D_800A9478.unk112; i++, p++) {
        if ((r == -1 && p->unk0 == 1) || (r == -2 && p->unk0 == 2)) {
            n++;
        }
    }
    if (n == 2) {
        D_800A9418 |= 4;
    }
    return r;
}
