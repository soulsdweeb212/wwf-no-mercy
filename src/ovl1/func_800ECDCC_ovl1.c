#include "common.h"

typedef struct {
    u8 pad0[4];
    u16 unk4[10];
    u16 unk18;
    u8 pad1A[2];
} Unk800F8E90;

extern Unk800F8E90 D_800F8E90[];

s32 func_800ECDCC_ovl1(s32 arg0) {
    Unk800F8E90 *p = D_800F8E90;
    s32 i;
    s32 j;

    if (arg0 == 0 || arg0 >= 0x14E) {
        return 0;
    }
    for (j = 0; j < 8; j++, p++) {
        if (arg0 >= p->unk4[0] && arg0 < p->unk18) {
            for (i = 0; i < 10; i++) {
                if (arg0 < p->unk4[i + 1] && arg0 >= p->unk4[i]) {
                    return j * 16 + i;
                }
            }
        }
    }
    return 0;
}
