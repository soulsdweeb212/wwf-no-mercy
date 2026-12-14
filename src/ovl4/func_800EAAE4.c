#include "common.h"

typedef struct B { u8 pad0[0x10C]; s32 v10C; u8 pad1[0x298-0x110]; s32 v298; } B;
typedef struct A { u8 pad0[0x18]; s32 state; u8 pad1[4]; s32 v20; s32 v24; u8 pad2[0xB2-0x28]; s16 v_b2; u8 pad3[0x10C-0xB4]; s32 v10C; u8 pad4[0x298-0x110]; s32 v298; } A;
typedef struct O { u8 pad[0x2C]; SLOT_OF(A) a; SLOT_OF(B) b; } O;
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012CA7C */
extern s32 func_8012CA7C();
#endif
extern s32 func_8012E0DC();
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012E13C and func_8012E294 */
extern s32 func_8012E13C();
extern s32 func_8012E294();
#endif
extern s32 func_8012F660();
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012F848 */
extern s32 func_8012F848();
#endif

void func_800EAAE4(O *o) {
    s32 v;
    s32 t;
    func_8012CA7C(SLOT_PTR(A, o->a), SLOT_PTR(B, o->b), 0, 0);
    switch (SLOT_PTR(A, o->a)->state) {
    case 0:
        if (func_8012E0DC(func_8012E294(SLOT_PTR(A, o->a)->v24, SLOT_PTR(B, o->b)->v10C)) < 0x400) {
            v = func_8012E13C(SLOT_PTR(A, o->a)->v24, 0x800);
        } else {
            v = SLOT_PTR(A, o->a)->v24;
        }
        SLOT_PTR(B, o->b)->v298 = v;
        t = func_8012E294(SLOT_PTR(B, o->b)->v298, SLOT_PTR(B, o->b)->v10C);
        func_8012F848(SLOT_PTR(A, o->a), (-(t >= 0) & 0x3111) | 0x3110, 3);
        SLOT_PTR(A, o->a)->v298 = func_8012E294(SLOT_PTR(A, o->a)->v24, SLOT_PTR(A, o->a)->v10C) / 6;
        SLOT_PTR(A, o->a)->v_b2 = 0;
        SLOT_PTR(A, o->a)->state++;
    case 1:
        if (++SLOT_PTR(A, o->a)->v_b2 < 7) {
            SLOT_PTR(A, o->a)->v10C = func_8012E13C(SLOT_PTR(A, o->a)->v10C, SLOT_PTR(A, o->a)->v298);
        }
        func_8012F660(o, 0);
    }
}
