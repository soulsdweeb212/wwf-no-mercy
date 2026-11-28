#include "common.h"

typedef struct {
    char p0[0x24]; f32 f24; f32 f28; char p2c[8]; s32 i34; s32 i38; char p3c[0x30]; f32 f6c; f32 f70;
    char p74[0x2c]; u16 s_a0; u16 s_a2; u16 s_a4; char pa6[0x16]; u8 b_bc; u8 b_bd; u8 b_be;
    char pbf[0xd]; u8 b_cc; char pcd[0xe]; u8 idx; char pdc[4]; s32 a[4]; s32 b[4]; s32 c[4]; u16 d[4]; u16 e[4]; u8 cnt[4]; u8 g[4]; f32 h[4];
} Y;
s32 func_80026E8C(Y *y, s32 arg1) {
    s32 j = y->idx - 1;
    s32 r = arg1;
    if (y->cnt[j] != 0xFF) {
        y->cnt[j]--;
        if (y->cnt[j] == 0) {
            y->idx = j;
            j = -1;
        }
    }
    if (j >= 0) {
        r = y->a[j];
        y->i38 = y->b[j];
        y->i34 = y->c[j];
        y->b_bc = y->g[j];
        y->f70 = y->h[j];
        y->s_a2 = y->d[j];
        y->s_a4 = y->e[j];
        y->f24 = y->f70 * y->f6c;
    }
    y->s_a0 = 0xFFFF;
    y->b_cc = 0xFF;
    y->b_be = 0xFF;
    y->b_bd = 0x40;
    y->f28 = 99.9f;
    y->f6c = 0.03125f;
    return r;
}
