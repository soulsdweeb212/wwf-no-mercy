#include "common.h"

typedef struct {
    u8 pad0[0x18];
    s32 state;
    u8 pad1C[0xA2 - 0x1C];
    s16 unkA2;
} Man;

typedef struct {
    u8 pad0[0x20];
    u16 held;
    u16 pressed;
    u8 pad24[8];
    SLOT_OF(Man) man;
} Task;

#ifndef TARGET_PC /* on PC, port_decls.h declares these */
void func_800EB6D4(Man *, s32);
void func_8012C00C(Man *, f32);
void func_8012C928(Man *, f32, s32, s32);
void func_8012F848(Man *, s32, s32);
void func_80132FFC(Man *, u16, u16, s32);
#endif

void func_800E866C(Task *arg0) {
    func_8012C00C(SLOT_PTR(Man, arg0->man), 4.0f);
    func_8012C928(SLOT_PTR(Man, arg0->man), 2.0f, 0, 0xFFFFE);
    func_80132FFC(SLOT_PTR(Man, arg0->man), arg0->held, arg0->pressed, 1);
    switch (SLOT_PTR(Man, arg0->man)->state) {
    case 0:
        func_8012F848(SLOT_PTR(Man, arg0->man), 0x3112, 1);
        SLOT_PTR(Man, arg0->man)->state++;
        break;
    case 1:
        if (SLOT_PTR(Man, arg0->man)->unkA2 <= 0) {
            func_8012F848(SLOT_PTR(Man, arg0->man), 0x3113, 1);
            SLOT_PTR(Man, arg0->man)->state++;
        }
        break;
    case 2:
        if (SLOT_PTR(Man, arg0->man)->unkA2 <= 0) {
            func_800EB6D4(SLOT_PTR(Man, arg0->man), 1);
        }
        break;
    }
}
