#include "common.h"

#ifndef TARGET_PC /* on PC, port_decls.h declares func_800FD5FC */
extern float func_800FD5FC(int, void *);
#endif
extern void func_80101EF0(int *);
extern int func_8012DFF4();
extern int func_8012E1CC(int);
extern signed char D_80145E58[];
extern char D_80159674[];
extern char *D_8016B8E8;

int func_80101BDC(void) {
    int sp[2];
    float f0, f1, f2;
    int a, b, c;
    signed char *p;
    func_80101EF0(sp);
    p = D_80145E58 + func_8012E1CC(*(int *)(D_8016B8E8 + 0x10C)) * 3;
    a = p[0];
    b = p[1];
    c = p[2];
    f0 = func_800FD5FC(a, D_80159674);
    f1 = func_800FD5FC(b, D_80159674);
    if (c == -1) f2 = func_800FD5FC(-1, D_80159674);
    else f2 = 0.0f;
    if (((f1 < f0) & (f2 < f0)) && sp[0] != a * 2 && sp[1] != a * 2) return a;
    if (f2 < f1 && sp[0] != b * 2 && sp[1] != b * 2) return b;
    if (c == -1) return func_8012DFF4() % 4;
    return c;
}
