#include "common.h"

typedef struct { int a, b, c, d, e, f, g; char h; int pad[2]; } L;
typedef struct { int p0; int p4; int p8; int pC; int p10[6]; int p28; int p2C; int p30; int p34; int p38; int p3C; } A;
extern char D_8008D330[], D_800A93C8[];
extern int D_8008D4E0, D_8008D4E4, D_8008D4E8;
extern int func_8002AE70(), func_80030730(), func_8002B7D4(), func_8002B880(), func_8002B78C();
extern void func_8002A620(), func_80037520(), func_800376E0(), func_8002B5B8();

void func_8002B480(A *arg0, int arg1, char arg2) {
    L l;
    unsigned int i;
    int n;
    l.a = l.b = arg0->p4;
    l.c = arg0->p28;
    l.e = func_8002AE70(arg0->p38, arg0->p3C);
    l.h = arg2;
    i = 0;
    l.g = func_80030730(arg0->p2C);
    l.f = func_8002B7D4();
    func_8002A620(D_800A93C8, &l);
    n = func_8002B880(arg0->p34, l.g, arg1, 10);
    D_8008D4E8 = func_8002B78C(arg0->p30 * 8);
    D_8008D4E4 = func_8002B78C(0x18);
    do {
        int t = i * 8;
        i++;
        *(int *)(t + D_8008D4E4) = func_8002B78C(n * 4);
    } while (i < 3);
    {
        int v = func_8002B78C(0x2000);
        D_8008D4E0 = v;
        func_80037520(D_8008D330, 3, func_8002B5B8, 0, v + 0x2000, arg0->pC);
    }
    func_800376E0(D_8008D330);
}
