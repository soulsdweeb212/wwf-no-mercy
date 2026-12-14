#include "common.h"

typedef struct B { char p0[0x20]; u32 f20; } B;
typedef struct A {
    char p0[0x78]; u32 f78; char p7c[6]; u16 f82; char p84[0x1A]; s16 f9e;
    char pa0[0x310 - 0xA0]; SLOT_OF(B) f310;
} A;
typedef struct C { s32 f0; char p4[0x28]; SLOT_OF(A) f2c; SLOT_OF(A) f30; } C;
#ifndef TARGET_PC /* on PC, port_decls.h declares func_80130878 */
s32 func_80130878(void *, s32);
#endif
void func_800EB77C(void *, s32, void *, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800EC698 */
void func_800EC698(void *, s32, s32);
#endif
s32 func_800EC7D8(void *, void *, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012F848 */
void func_8012F848(void *, s32, s32);
#endif

s32 func_800ED5AC(C *arg0) {
    if (SLOT_PTR(B, SLOT_PTR(A, arg0->f2c)->f310)->f20 & 0x1800) {
        if (SLOT_PTR(A, arg0->f2c)->f82 & 0x3C4) {
            func_800EC698(SLOT_PTR(A, arg0->f2c), arg0->f0, 0x11F);
#ifdef TARGET_PC
            /* PC: the same text on more lines, because the macros of port.h make it long. */
            func_800EC698(SLOT_PTR(A, arg0->f30), SLOT_PTR(A, arg0->f2c)->f9e,
                          func_800EC7D8(SLOT_PTR(A, arg0->f2c), SLOT_PTR(A, arg0->f30), 0));
#else
            func_800EC698(arg0->f30, arg0->f2c->f9e, func_800EC7D8(arg0->f2c, arg0->f30, 0));
#endif
            if (SLOT_PTR(A, arg0->f2c)->f78 & 0x180) {
                func_8012F848(SLOT_PTR(A, arg0->f2c), func_80130878(SLOT_PTR(void, arg0->f2c), 0), 1);
                func_8012F848(SLOT_PTR(A, arg0->f30), func_80130878(SLOT_PTR(void, arg0->f2c), 1), 1);
                return 0;
            }
            func_8012F848(SLOT_PTR(A, arg0->f2c), func_80130878(SLOT_PTR(void, arg0->f2c), 0), 3);
            func_8012F848(SLOT_PTR(A, arg0->f30), func_80130878(SLOT_PTR(void, arg0->f2c), 1), 3);
            return 0;
        }
#ifdef TARGET_PC
        /* PC: the same text on more lines, because the macros of port.h make it long. */
        func_800EC698(SLOT_PTR(A, arg0->f30), SLOT_PTR(A, arg0->f2c)->f9e,
                      func_800EC7D8(SLOT_PTR(A, arg0->f2c), SLOT_PTR(A, arg0->f30), 0));
#else
        func_800EC698(arg0->f30, arg0->f2c->f9e, func_800EC7D8(arg0->f2c, arg0->f30, 0));
#endif
        func_800EB77C(SLOT_PTR(A, arg0->f2c), 0x59, SLOT_PTR(A, arg0->f30), 0x5A);
        return 1;
    }
    return 0;
}
