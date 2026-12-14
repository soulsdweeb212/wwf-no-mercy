#include "common.h"

struct B { char p0[0x18]; int st; char p1[0x6E]; unsigned short f8a; char p2[0x27c]; short s308; char p3[6]; SLOT_OF(struct C) c310; };
struct C { char p[0x20]; unsigned int f20; };
struct A { char p[0x2C]; SLOT_OF(struct B) b; SLOT_OF(struct B) e; };
#ifndef TARGET_PC /* on PC, port_decls.h declares func_80130878 */
extern int func_80130878(void *, int);
#endif
extern void func_800EB948(void *, int);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012C00C */
extern void func_8012C00C(void *, float);
#endif
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012C928 and func_8012CA7C */
extern void func_8012C928(void *, float, int, int);
extern void func_8012CA7C(void *, void *, int, int);
#endif
extern void func_8012F660(void *, int);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012F848 and func_80134420 */
extern void func_8012F848(void *, int, int);
extern void func_80134420(void *, void *, int);
#endif
extern void func_801356A4(void *, int);

void func_800E9C44(struct A *a) {
    switch (SLOT_PTR(struct B, a->b)->st) {
    case 0:
        SLOT_PTR(struct B, a->b)->s308 = SLOT_PTR(struct B, a->e)->s308;
        if (SLOT_PTR(struct C, SLOT_PTR(struct B, a->e)->c310)->f20 & 0x01000000) {
            func_800EB948(SLOT_PTR(struct B, a->b), 2);
            return;
        }
        func_8012F848(SLOT_PTR(struct B, a->b), func_80130878(SLOT_PTR(void, a->e), 1), 2);
        func_80134420(SLOT_PTR(struct B, a->b), SLOT_PTR(struct B, a->e), 0);
        SLOT_PTR(struct B, a->b)->st++;
    case 1:
        func_801356A4(SLOT_PTR(struct B, a->b), 0);
        func_8012CA7C(SLOT_PTR(struct B, a->b), SLOT_PTR(struct B, a->e), 0, 0);
        if (SLOT_PTR(struct B, a->b)->s308 == SLOT_PTR(struct B, a->e)->s308) {
            func_8012F660(a, 0x1A00);
        } else {
            func_8012F660(a, 0x200);
        }
        return;
    case 2:
        SLOT_PTR(struct B, a->b)->f8a |= 0x6000;
        func_8012C00C(SLOT_PTR(struct B, a->b), 4.0f);
        func_8012C928(SLOT_PTR(struct B, a->b), 4.0f, 0, 0xFFFFE);
        func_8012F660(a, 0x200);
    }
}
