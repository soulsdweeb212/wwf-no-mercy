#include "common.h"

extern int func_8002EDA0(void *, void *, int);
extern int osInvalDCache(void *, int);
extern int func_80036CD0(void *, int, int);
extern int func_8003D530(void *, int, int);
extern int func_8003D660(void *);
extern char D_80091C92;
extern void *D_80091C94;
extern void *D_80091C98;
extern int D_80091C9C;
extern int D_80091CA0;
extern int D_800A10B8;
extern int D_800A10BC;
extern int D_800A8448;
extern int D_800A8454;
extern int D_800A9420;

void func_8002FFE0(int *arg0, int *arg1) {
    int sp10[2];
    int *a = &D_800A8448;
    int *q = &D_800A10B8;
    char *p = &D_80091C92;
    int *r = &D_800A9420;

    func_8003D660(sp10);
    func_8003D530(a, D_800A8454 | 0x10000, 0xE1000000);
    *p = 0;
    D_80091C94 = r;
    D_80091C98 = q;
    D_80091C9C = 0;
    D_80091CA0 = 8;
    osInvalDCache(q, 0x10);
    func_8002EDA0(a, p - 2, 0);
    func_80036CD0(r, 0, 1);
    *arg0 = *q;
    *arg1 = D_800A10BC;
}
