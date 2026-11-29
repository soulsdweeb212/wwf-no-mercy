#include "common.h"

typedef struct { char p0[8]; int f8; char p1[8]; int f14; char p2[0x60]; int f78; char p3[6]; u16 f82; char p4[0x2E]; s16 fB2; char p5[0x2A4]; } E;
extern E D_80159990[];
s32 func_80127214(void *, void *, void *, int);

s32 func_8012712C(E *arg0, E *arg1) {
    E *t = &D_80159990[arg1->f8];
    E *a = arg0;
    E *b = arg1;
    int a3;
    if (b->f82 & (t->f82 & a->f82) & 0x3C5) {
        if (b->f14 == 0x52 && (b->f78 & 0x800) && b->fB2 < 0xB) {
            if (t->f78 & 0x80) {
                a3 = 0x4000;
                if (a->f78 & 0x80) a3 = 0x2000;
            } else {
                a3 = 0x1000;
                if (a->f78 & 0x80) a3 = 0x4000;
            }
            func_80127214(t, a, b, a3);
            return 1;
        }
        return 0;
    }
    return 0;
}
