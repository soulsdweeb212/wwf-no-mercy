#include "common.h"

extern int func_80036CD0(int, int, int);
extern int func_80037290(int, unsigned char *);
extern void func_80037394();
extern void func_80037400();
extern unsigned char D_800A9C30[];
extern int D_800A9C6C;

int func_8002FE00(int arg0, int arg1) {
    int i;
    int r;
    unsigned char *p = D_800A9C30;
    func_80037394();
    D_800A9C6C = 1;
    for (i = 0; i < arg1; i++) {
        *p++ = 0;
    }
    p[0] = 0xFD;
    p[1] = 0xFE;
    func_80037290(1, D_800A9C30);
    func_80036CD0(arg0, 0, 1);
    r = func_80037290(0, D_800A9C30);
    func_80036CD0(arg0, 0, 1);
    func_80037400();
    return r;
}
