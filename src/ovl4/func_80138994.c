#include "common.h"

typedef struct F_80138994 {
    char p0[8]; int f8; int fC; char p10[0x8E]; s16 h9E; s16 hA0; char pa2[8]; u16 hAA; char pac[0x30]; s16 hDC; u16 hDE; char pe0[9]; u8 fE9; char pea[8]; u8 fF2; char pf3[0x265];
} F;
extern F D_80159990[];

void func_80138994(F *a) {
    F *b;
    int v;
    a->fE9 |= 0x10;
    b = &D_80159990[a->fC];
    b->fE9 &= ~0x10;
    b->fF2 |= 4;
    a->hDC = 0;
    a->hDE = a->hAA;
    if ((a->fE9 & 8) != (b->fE9 & 8)) {
        a->fE9 &= ~8;
        b->fE9 |= 8;
    }
    v = (s16)(a->h9E ^ 2);
    a->f8 = v;
    if (D_80159990[v].hA0 == -1 || !(D_80159990[v].fE9 & 0x10))
        a->f8 = v ^ 1;
    if (D_80159990[a->f8].hA0 != -1)
        D_80159990[a->f8].f8 = a->h9E;
    if (D_80159990[a->f8 ^ 1].hA0 != -1)
        D_80159990[a->f8 ^ 1].f8 = a->h9E;
}
