#include "common.h"

typedef struct {
    u8 pad0[4];
    u16 unk4[12];
} Unk800F8E90;

extern u8 D_80097ED1;
extern Unk800F8E90 D_800F8E90[];

s32 func_800ECC00_ovl1(s32 arg0) {
    u16 *p = D_800F8E90[D_80097ED1].unk4;
    s32 i;

    for (i = 0; i < 10; i++, p++) {
        if (p[0] == p[1]) {
            break;
        }
        if (arg0 < p[1] && arg0 >= p[0]) {
            return (i << 4) | (arg0 - p[0]);
        }
    }
    return 0xFF;
}
