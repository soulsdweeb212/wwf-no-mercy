#include "common.h"

typedef struct {
    char p0[0xC]; int f0C; char p10[8]; int st; char p1c[0x86]; s16 hA2; char pa4[0xE]; u16 hB2;
    char pb4[0x18]; s16 hCC; char pce[0x3E]; int f10C;
} B;
typedef struct { char p0[0x22]; u16 f22; char p24[8]; B *b; } T;
typedef struct { u16 f0; char p[0x356]; } E;
extern E D_80159A10[];
extern int D_8014D208[];
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800EB6D4 */
extern void func_800EB6D4();
#endif
extern int func_8012F660();
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012E294 */
extern int func_8012E294();
#endif
extern int func_8012E0DC();
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012F848 */
extern void func_8012F848();
#endif
extern void func_80137FD0();

void func_80138588(T *t) {
    int s;
    func_80137FD0(t->b);
    s = t->b->st;
    switch (s) {
    case 0:
        func_8012F848(t->b, (D_80159A10[t->b->f0C].f0 & 8) ? 0x3278 : 0x3277, 2);
        t->b->st++;
        break;
    case 1:
        if (t->f22 & 8) {
            u16 v = *(u16 *)((char *)t->b + 0x96);
            if ((v & 0xC0) && !(v & 0x400)) {
                func_800EB6D4(t->b, 1);
                break;
            }
        }
        func_8012F660(t, 0);
        break;
    case 2:
        func_8012F848(t->b, (func_8012E0DC(func_8012E294(D_8014D208[t->b->hCC], t->b->f10C)) < 0x400) ? 0x3279 : 0x327A, 1);
        t->b->st++;
        break;
    case 3:
        *(u16 *)((char *)t->b + 0x82) |= 0x800;
        t->b->hB2++;
        if (t->f22 & 0x10) *(u8 *)((char *)t->b + 0xF0) |= 2;
        if (t->b->hA2 <= 0) {
            func_8012F848(t->b, 0x2F3C, 1);
            func_800EB6D4(t->b, 0xA);
            t->b->st = s;
        }
        break;
    }
}
