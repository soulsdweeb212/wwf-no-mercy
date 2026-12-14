#include "common.h"

typedef struct { u8 pad[0x18]; s32 state; } A;
typedef struct { u8 pad[0x78]; u32 flags; } B;
typedef struct { u8 pad[0x2C]; SLOT_OF(A) a; SLOT_OF(B) b; } S;
#ifndef TARGET_PC /* on PC, port_decls.h declares func_80130878 */
extern s32 func_80130878(void *, s32);
#endif
extern void func_8012F660(void *, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012F848 and func_80134420 */
extern void func_8012F848(void *, s32, s32);
extern void func_80134420(void *, void *, s32);
#endif
extern void func_801356A4(void *, s32);

void func_800EAA08(S *arg0) {
    switch (SLOT_PTR(A, arg0->a)->state) {
    case 0:
        if (SLOT_PTR(B, arg0->b)->flags & 0x08000000) {
            func_8012F848(SLOT_PTR(A, arg0->a), func_80130878(SLOT_PTR(void, arg0->b), 1), 3);
        } else {
            func_8012F848(SLOT_PTR(A, arg0->a), func_80130878(SLOT_PTR(void, arg0->b), 1), 2);
            func_80134420(SLOT_PTR(A, arg0->a), SLOT_PTR(B, arg0->b), 0);
        }
        SLOT_PTR(A, arg0->a)->state++;
        return;
    case 1:
        if (!(SLOT_PTR(B, arg0->b)->flags & 0x08000000)) {
            func_801356A4(SLOT_PTR(A, arg0->a), 0);
        }
        func_8012F660(arg0, 0x1A00);
        return;
    }
}
