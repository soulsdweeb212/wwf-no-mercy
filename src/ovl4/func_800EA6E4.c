#include "common.h"

typedef struct P { char p0[0x18]; s32 f18; char p1c[0x5C]; u32 f78; char p7c[0xE]; u16 f8A; } P;
typedef struct A { s32 f0; char p4[0x28]; P *p2C; s32 f30; char p34[8]; char *f3C; } A;
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800EE1E4, func_8012CA7C, func_8012F848 and func_80130878 */
int func_8012A114(); int func_80130878(); int func_800EC990(); int func_800EE1E4();
int func_8011D05C(); int func_8012A308(); int func_8012CA7C(); int func_8012F660(); int func_8012F848();
#else
int func_8012A114();
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800EC990 and func_8011D05C */
int func_800EC990();
int func_8011D05C();
#endif
int func_8012A308();
int func_8012F660();
#endif

void func_800EA6E4(A *a) {
    s32 v, w, b;
    a->p2C->f8A |= 0x2000;
    switch (a->p2C->f18) {
    case 0:
        func_8012A114(a);
        if (a->p2C->f78 & 0x3000) {
            v = a->p2C->f78 & 0x8000;
            b = v != 0;
        } else {
            w = a->p2C->f78 & 0x80;
            b = w != 0;
        }
        func_8012F848(a->p2C, func_80130878(a->f3C, b), 2);
        func_800EC990(a->p2C, a->f30, 0);
        a->p2C->f18++;
    case 1:
        if (func_8012A308(a)) a->p2C->f18++;
        break;
    case 2:
        func_8012CA7C(a->p2C, a->f30, a->f3C, 0);
        func_800EE1E4(a->p2C);
        if (func_8012F660(a, 0)) {
            func_8011D05C(a->p2C, *(s8 *)(*(char **)(a->f3C + 0x310) + 7));
        }
        break;
    }
}
