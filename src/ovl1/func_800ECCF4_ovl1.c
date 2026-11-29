#include "common.h"

typedef struct {
    u8 pad0[4];
    u16 unk4;
    u8 pad6[0x12];
    u16 unk18;
    u8 pad1A[2];
} Unk800F8E90;

s32 func_800ECCA0_ovl1(s32);
extern Unk800F8E90 D_800F8E90[];

s32 func_800ECCF4_ovl1(s32 arg0) {
    Unk800F8E90 *p = &D_800F8E90[arg0];
    s32 total = 0;
    s32 count = 0;
    s32 i;
    s32 ret;

    for (i = p->unk4; i < p->unk18; i++) {
        if (func_800ECCA0_ovl1(i) != 0) {
            count++;
        }
        total++;
    }
    if (total == 0) {
        ret = 0;
    } else {
        ret = count * 100 / total;
    }
    return ret;
}
