#include "common.h"

typedef struct P { char p0[0x18]; s32 f18; char p1c[0x5C]; u32 f78; char p7c[0xE]; u16 f8A; } P;
typedef struct A { s32 f0; char p4[0x28]; SLOT_OF(P) p2C; s32 f30; char p34[8]; SLOT_OF(char) f3C; } A;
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
    SLOT_PTR(P, a->p2C)->f8A |= 0x2000;
    switch (SLOT_PTR(P, a->p2C)->f18) {
    case 0:
        func_8012A114(a);
        if (SLOT_PTR(P, a->p2C)->f78 & 0x3000) {
            v = SLOT_PTR(P, a->p2C)->f78 & 0x8000;
            b = v != 0;
        } else {
            w = SLOT_PTR(P, a->p2C)->f78 & 0x80;
            b = w != 0;
        }
        func_8012F848(SLOT_PTR(P, a->p2C), func_80130878(SLOT_PTR(void, a->f3C), b), 2);
        func_800EC990(SLOT_PTR(P, a->p2C), SLOT_PTR(void, a->f30), 0);
        SLOT_PTR(P, a->p2C)->f18++;
    case 1:
        if (func_8012A308(a)) SLOT_PTR(P, a->p2C)->f18++;
        break;
    case 2:
        func_8012CA7C(SLOT_PTR(P, a->p2C), SLOT_PTR(void, a->f30), SLOT_PTR(char, a->f3C), 0);
        func_800EE1E4(SLOT_PTR(void, a->p2C));
        if (func_8012F660(a, 0)) {
#ifdef TARGET_PC
            /* PC: the field at +0x310 holds a 4-byte handle for the address. */
            func_8011D05C(SLOT_PTR(P, a->p2C), ((s8 *)SLOT_TO_PTR(*(u32 *)(SLOT_PTR(char, a->f3C) + 0x310)))[7]);
#else
            func_8011D05C(a->p2C, *(s8 *)(*(char **)(a->f3C + 0x310) + 7));
#endif
        }
        break;
    }
}
