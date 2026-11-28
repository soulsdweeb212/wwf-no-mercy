#include "common.h"

typedef struct { u16 a; u16 b; u16 c; u8 d[2]; } Ent;
extern u16 *D_80049598[];
extern u16 **D_8004955C[];
extern s8 D_8004958C[];
extern u16 *D_800496E4[];
extern u8 D_80049804[];

void func_8001858C(u8 *arg0, u8 *arg1, u8 arg2, u8 arg3) {
    u8 idx;
    u16 *p598;
    u16 *p55c;
    u16 *p6e4;
    s8 i, n, j;
    u16 v;
    s32 k;
    Ent *e, *f;

    if (arg3 == 0 || arg3 >= 0x48) return;
    idx = D_80049804[arg3];
    p598 = D_80049598[idx];
    p55c = D_8004955C[idx][arg2];
    p6e4 = D_800496E4[arg3];
    n = D_8004958C[idx];
    for (i = 0; i < n; i++) {
        v = p598[i];
        k = (s16)v >> 12;
        *(u16 *)(arg0 + 0x25A + k * 2) = v;
        if (arg0[0x254] & 0x80) {
            if (k == 0) continue;
        }
        e = (Ent *)(arg0 + (k + 0x19) * 8);
        e->a = p55c[i];
        e->c = p6e4[i];
        f = e;
        f->b = p6e4[i] + 1;
        for (j = 0; j < 2; j++) f->d[j] = arg1[j];
    }
}
