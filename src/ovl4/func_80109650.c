#include "common.h"

typedef struct {
    char p0[4];
    int state;
    char p8[4];
    s16 c;
    char pe[0x16];
    int f24;
    char p28[0x2E];
    s16 f56;
    char p58[0x10];
    float f68;
    char p6c[0x1A];
    s16 f86;
} S;
typedef struct { char p[0x14]; int f14; } T;
extern double D_80150508;
extern T *D_80159618;
extern S *D_8015A6F0;
extern void func_800FCEB4(int);
extern s16 func_800FD934();

void func_80109650(void) {
    S *a = D_8015A6F0;
    switch (a->state) {
    case 0:
        if (a->f68 < D_80150508) {
            a->state = 1;
        }
        if (D_8015A6F0->f56 != D_80159618->f14) {
            func_800FCEB4(0);
        }
        D_8015A6F0->c = func_800FD934();
        break;
    case 1:
        a->c = 0x20;
        a->state++;
        break;
    case 2:
        if (a->f24 == 0x33) {
            a->state = 3;
        } else {
            a->f86 = 0;
            func_800FCEB4(0);
        }
        break;
    case 3:
        if (a->f24 != 0x33) {
            func_800FCEB4(a->f86);
            a = D_8015A6F0;
            if (a->f86 == 2) {
                a->state = 1;
            } else if (a->f86 >= 2) {
                if (a->f86 < 6) {
                    if (a->f86 >= 4) {
                        a->state = 4;
                    }
                }
            }
        }
        break;
    }
}
