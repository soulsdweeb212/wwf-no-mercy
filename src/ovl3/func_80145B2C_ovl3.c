#include "common.h"

typedef struct {
    u8 pad0[0x112];
    s16 unk112;
} Game;

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
} Row;

extern Game D_800A9478;
s32 func_801458B4_ovl3(u16 *, s32, s32, s32);
void func_801456FC_ovl3(u16 *, Row *);
void bcopy(void *, void *, s32);

s32 func_80145B2C_ovl3(u16 *arg0, s32 arg1) {
    Row rows[16];
    u16 results[0x78];
    s32 ret[16];
    u16 results2[0x78];
    s32 i;
    s32 j;
    s32 k;
    s32 open;
    s32 open2;

    ret[0] = 0;
    for (i = 0; i < D_800A9478.unk112; i++) {
        bcopy(arg0, results, sizeof(results));
        open = 0;
        for (j = 0; j < D_800A9478.unk112; j++) {
            rows[j].unk0 = j;
        }
        for (j = 0; j < D_800A9478.unk112; j++) {
            open += func_801458B4_ovl3(results, i, j, arg1 ^ 1);
        }
        if (arg1 == 0) {
            ret[0] |= 1 << i;
        }
        func_801456FC_ovl3(results, rows);
        for (j = 0; j < D_800A9478.unk112; j++) {
            if (j != i) {
                bcopy(results, results2, sizeof(results2));
                open2 = 0;
                for (k = 0; k < D_800A9478.unk112; k++) {
                    open2 += func_801458B4_ovl3(results2, j, k, arg1);
                }
                func_801456FC_ovl3(results2, rows);
                if (arg1 != 0) {
                    if (rows[j].unk8 > rows[i].unk8) {
                        ret[0] |= 1 << i;
                    }
                } else if (open2 != 0 || open != 0) {
                    if (rows[j].unk8 >= rows[i].unk8) {
                        ret[0] &= ~(1 << i);
                    }
                } else if (rows[j].unk8 > rows[i].unk8) {
                    ret[0] &= ~(1 << i);
                }
            }
        }
    }
    return ret[0] & 0xFF;
}
