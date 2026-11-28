#include "common.h"

extern int func_8002FFE0(int *, int *);
extern int bzero(void *, int);
extern int func_80036B60(void *, void *, int);
extern int func_8003D5F0(void *);
extern int D_80090B90;
extern int D_800A111C;
extern int D_800A8448;
extern char D_800A844C;
extern char D_800A844D;
extern char D_800A844E;
extern char D_800A844F;
extern char D_800A8450;
extern char D_800A8451;
extern unsigned int D_800A8454[];
extern int D_800A8458;
extern int D_800A9420;

int *func_8002FED0(void) {
    int sp10;
    int sp14;
    unsigned int *p = D_800A8454;

    func_80036B60(&D_800A9420, &D_800A111C, 1);
    if (*p != 0xA8000000) {
        D_800A844C = 8;
        *p = 0xA8000000;
        D_800A844D = 5;
        D_800A8450 = 0xC;
        D_800A844E = 0xF;
        D_800A844F = 2;
        D_800A8451 = 1;
        D_800A8458 = 0;
        bzero(p + 2, 0x60);
        func_8003D5F0(p - 3);
        func_8002FFE0(&sp10, &sp14);
        if (sp14 == 0xC2001E || sp14 == 0xC20001 || sp14 == 0xC20000) {
            D_80090B90 = 0;
        } else {
            D_80090B90 = 1;
        }
    }
    return &D_800A8448;
}
