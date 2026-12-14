#include "common.h"

typedef struct { u8 pad[0x18]; s32 state; } A;
typedef struct { u8 pad[0x2C]; SLOT_OF(A) a; SLOT_OF(void) b; } S;
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012C9B0 */
extern void func_8012C9B0(void *, void *, s32, f32, s32, s32);
#endif
extern void func_8012F660(void *, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012F848 and func_80134420 */
extern void func_8012F848(void *, s32, s32);
extern void func_80134420(void *, void *, s32);
#endif
extern s32 func_801356A4(void *, s32);

void func_800EFDB4(S *arg0) {
    switch (SLOT_PTR(A, arg0->a)->state) {
    case 0:
        func_80134420(SLOT_PTR(A, arg0->a), SLOT_PTR(void, arg0->b), 0);
        func_8012F848(SLOT_PTR(A, arg0->a), 0x3232, 2);
        SLOT_PTR(A, arg0->a)->state++;
    case 1:
        if (func_801356A4(SLOT_PTR(A, arg0->a), 0) != 0) {
            SLOT_PTR(A, arg0->a)->state++;
        }
        return;
    case 2:
        func_8012C9B0(SLOT_PTR(void, arg0->a), SLOT_PTR(void, arg0->b), 0, 4.0f, 0, 0xFFFFE);
        func_8012F660(arg0, 0);
        break;
    }
}
