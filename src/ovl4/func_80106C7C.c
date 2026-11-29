#include "common.h"

typedef struct { char p0[0x14]; s32 st; s32 st2; char p1[0x86 - 0x1C]; u16 f86; char p2[0x9E - 0x88]; s16 a; s16 b; char p3[0xCC - 0xA2]; s16 c; char p4[0xEC - 0xCE]; u8 f; char p5[0x358 - 0xED]; } P;
extern struct { char p[0x9E]; s16 id; } *D_8016B8E8;
extern P *D_8016B8EC;

s32 func_80106C7C(s32 arg0) {
    s32 i;
    P *p = D_8016B8EC;
    for (i = 0; i < 4; i++, p++) {
        if (p->b == -1) continue;
        if (p->a == D_8016B8E8->id) continue;
        if (p->c != arg0) continue;
        if (p->st == 0x18 && p->st2 < 5) return 0;
        if (p->st == 0xA) return 0;
        if (p->st == 0x1C) return 0;
        if (p->f & 8) return 0;
        if (p->st == 3 && (p->f86 & 8)) return 0;
    }
    return 1;
}
