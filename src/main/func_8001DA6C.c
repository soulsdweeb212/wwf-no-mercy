#include "common.h"

extern void func_80002268(void *);
extern int func_80010314(void *, int, int, s16);
extern void func_800105B4(void *, int, s16);
extern void func_8001062C(void *, void *, int, int);
extern int D_800507FC[];
extern int D_80050824[];
extern s16 D_8005084C[];
extern void *D_8007B7BC[];
extern int D_8007B7C4;
extern char *D_8007B7D0;
extern int D_8007B898;
extern char D_8007B8A0[];
extern s16 D_8007D798;

void func_8001DA6C(s16 arg0) {
    void **q;
    void *p;
    int r;
    func_800105B4(D_8007B8A0, D_8007B898, D_8005084C[D_8007D798]);
    q = D_8007B7BC;
    r = func_80010314(D_8007B8A0, D_800507FC[arg0], D_80050824[arg0], D_8005084C[arg0]);
    D_8007B898 = r;
    func_8001062C(q, D_8007B8A0, r, 0);
    *(float *)(D_8007B7D0 + 0x24) = 8000.0f;
    D_8007B7C4 = 0;
    p = (char *)q - 0xDC;
    *q = p;
    func_80002268(p);
}
