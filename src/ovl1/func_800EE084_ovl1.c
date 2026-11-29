#include "common.h"

typedef struct {
    s32 v[4];
} Order;

typedef struct {
    u8 pad0[0x6C];
    u32 unk6C[4];
} S8009FDEC;

typedef struct {
    s32 unk0;
    u8 pad4[0x18];
} E800A3DD8;

extern s32 D_800457AC;
extern S8009FDEC D_8009FDEC;
extern E800A3DD8 D_800A3DD8[];
extern s32 D_800A4038[];
extern s32 D_800A8958[];
extern u8 D_800A9358[];
extern u16 D_800BD4D0[];
extern Order D_801036C0;

void func_800EE084_ovl1(s16 *arg0) {
    Order t = D_801036C0;
    s32 i;
    s32 j;
    s32 k;
    s32 tmp;
    s32 x;
    s32 y;

    for (i = 0; i < 3; i++) {
        for (j = i; j < 4; j++) {
            if (D_8009FDEC.unk6C[t.v[i]] < D_8009FDEC.unk6C[t.v[j]]) {
                tmp = t.v[i];
                t.v[i] = t.v[j];
                t.v[j] = tmp;
            }
        }
    }
    for (i = 0; i < 4; i++) {
        if (D_800457AC >= 5) {
            s32 k = D_800A3DD8[t.v[i]].unk0 & 7;

            arg0[i] = (D_800BD4D0[k] & 0xFFF) | (D_800A9358[k] << 12);
        } else {
            s32 k = t.v[i] & 3;

            arg0[i] = (D_800A4038[k] & 0xFFF) | (D_800A8958[k] << 12);
        }
    }
    ((u8 *)arg0)[9] = 1;
}
