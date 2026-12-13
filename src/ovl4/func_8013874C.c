#include "common.h"

typedef struct {
    char p0[0x18]; int st; char p1c[0x44]; int f60; char p64[0x3E]; s16 hA2; char pa4[0xE]; s16 hB2;
    char pb4[0x18]; s16 hCC; char pce[0x3E]; int f10C;
} B;
typedef struct { char p0[0x2C]; B *b; } T;
extern int D_8014D1E8[];
extern int D_8014D208[];
extern void func_800EBBF4();
extern int func_8012F660();
#ifndef TARGET_PC /* on PC, port_decls.h declares func_80138994 */
extern void func_80138994();
#endif
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012E294 */
extern int func_8012E294();
#endif
extern int func_8012E0DC();
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012F848 */
extern void func_8012F848();
#endif
extern void func_80141880();
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800EB6D4 */
extern void func_800EB6D4();
#endif

void func_8013874C(T *t) {
    int s = t->b->st;
    switch (s) {
    case 0:
        func_800EBBF4(t->b, (char *)t->b + 0xFC);
        t->b->f10C = D_8014D1E8[t->b->f60];
        func_8012F848(t->b, 0x327B, 2);
        func_80141880(t->b, 0);
        t->b->st++;
        break;
    case 1:
        if (func_8012F660(t, 0)) func_80138994(t->b);
        break;
    case 2:
        func_8012F848(t->b, (-(func_8012E0DC(func_8012E294(D_8014D208[t->b->hCC], t->b->f10C)) >= 0x400) & 0x327F) | 0x327E, 2);
        func_80141880(t->b, 0);
        t->b->st++;
        break;
    case 3:
        if (t->b->hA2 <= 0) {
#ifdef TARGET_PC
            /* PC: the N64 call passes no argument: t->b is still in a0, where the callee reads it. The PC passes it. */
            func_80138994((struct F_80138994 *)t->b);
#else
            func_80138994();
#endif
            func_8012F848(t->b, 0x2F3C, 2);
            func_800EB6D4(t->b, 0xA);
            t->b->st = s;
            t->b->hB2 = 0;
        }
        break;
    }
}
