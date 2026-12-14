#include "common.h"

typedef struct { u8 pad0[0x18]; s32 state; u8 pad1[0x60]; s32 flags; u8 pad2[0x22]; s16 hp; u8 pad3[2]; s16 id; } E9Inner;
typedef struct { u8 pad[0x2C]; SLOT_OF(E9Inner) p; s32 q; } E9Outer;
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800EC990 */
s32 func_800EC990(void *, s32, s32);
#endif
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012CA7C */
s32 func_8012CA7C(void *, s32, s32, s32);
#endif
s32 func_8012F660(void *, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012F848 and func_80134420 */
s32 func_8012F848(void *, s32, s32);
s32 func_80134420(void *, s32, s32);
#endif
s32 func_801356A4(void *, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_801426CC and func_80142E24 */
s32 func_801426CC(void *, s32);
s32 func_80142E24(s32);
#endif

void func_800E9DA8(E9Outer *arg0) {
    s32 v;
    s32 a1;
    func_8012CA7C(SLOT_PTR(E9Inner, arg0->p), SLOT_PTR(void, arg0->q), 0, 0);
    switch (SLOT_PTR(E9Inner, arg0->p)->state) {
    case 0:
        v = func_80142E24(SLOT_PTR(void, arg0->q)) * 8;
        a1 = v + 0x308B;
        if (SLOT_PTR(E9Inner, arg0->p)->flags & 0x1000) {
            a1 = v + 0x308F;
        }
        func_8012F848(SLOT_PTR(E9Inner, arg0->p), a1, 2);
        func_80134420(SLOT_PTR(E9Inner, arg0->p), SLOT_PTR(void, arg0->q), 0);
        func_800EC990(SLOT_PTR(E9Inner, arg0->p), SLOT_PTR(void, arg0->q), 1);
        SLOT_PTR(E9Inner, arg0->p)->state++;
    case 1:
        func_801356A4(SLOT_PTR(E9Inner, arg0->p), 0);
        if (SLOT_PTR(E9Inner, arg0->p)->hp <= 0) {
            func_801426CC(SLOT_PTR(void, arg0->p), SLOT_PTR(void, arg0->q));
            func_8012F848(SLOT_PTR(E9Inner, arg0->p), SLOT_PTR(E9Inner, arg0->p)->id + 2, 0);
            SLOT_PTR(E9Inner, arg0->p)->state++;
        }
        break;
    case 2:
        func_8012F660(arg0, 0);
        break;
    }
}
