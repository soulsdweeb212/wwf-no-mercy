#include "common.h"

typedef struct B { char p0[0x18]; int state; char p1[0x86]; short s1; char p2[2]; short s2; } B;
typedef struct A { char p0[0x2C]; SLOT_OF(B) b; SLOT_OF(B) c; } A;
extern void func_800EBBB4(B *);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012CA7C */
extern void func_8012CA7C(B *, B *, int, int);
#endif
extern void func_8012F660(A *, int);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012F848 */
extern void func_8012F848(B *, int, int);
#endif

void func_800E9EC8(A *a) {
    func_8012CA7C(SLOT_PTR(B, a->b), SLOT_PTR(B, a->c), 0, 0);
    switch (SLOT_PTR(B, a->b)->state) {
    case 0:
        func_800EBBB4(SLOT_PTR(B, a->b));
        func_8012F848(SLOT_PTR(B, a->b), SLOT_PTR(B, a->c)->s2 - 1, 2);
        SLOT_PTR(B, a->b)->state++;
        break;
    case 1:
        if (SLOT_PTR(B, a->b)->s1 <= 0) {
            func_8012F848(SLOT_PTR(B, a->b), SLOT_PTR(B, a->b)->s2 + 2, 0);
            SLOT_PTR(B, a->b)->state++;
        }
        break;
    case 2:
        func_8012F660(a, 0x248);
        break;
    }
}
