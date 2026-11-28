#include "common.h"

typedef struct E {
    unsigned int flags;
    int f4;
    int f8[2];
    int f10;
    int pad14[2];
    int f1C;
    char pad20[0x58];
    int f78;
    char pad7C[0x13C - 0x7C];
} E;
extern int D_8008D284;
extern E *D_8008D28C;

void func_8002762C(int arg0, int arg1) {
    E *p;
    int i;
    int v = arg1;
    if (arg1 == 0) {
        v = 1;
    }
    p = D_8008D28C;
    for (i = 0; i < D_8008D284; i++, p++) {
        if (p->f78 != 0 ? (arg0 & 1) : (arg0 & 2)) {
            if (p->f4 != 0 && p->f10 == -1) {
                if (p->flags & 1) {
                    p->f1C = 1;
                    p->f10 = 0;
                    p->flags &= ~1;
                } else {
                    p->f1C = v;
                    p->f10 = arg1;
                }
            }
        }
    }
}
