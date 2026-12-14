#include "common.h"

typedef struct Man {
    char pad0[0x18];
    s32 unk18;
    char pad1C[0x66];
    u16 unk82;
    u16 unk84;
} Man;

typedef struct Task {
    char pad0[0x2C];
    SLOT_OF(Man) unk2C;
    SLOT_OF(Man) unk30;
} Task;

#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012C9B0 and func_8012CA7C */
void func_8012C9B0(Man *, Man *, s32, f32, s32, s32);
void func_8012CA7C(Man *, Man *, s32, s32);
#endif
s32 func_8012F660(Task *, s32);
void func_801336D4(Task *);
s32 func_80133C58(Task *);

void func_801332F0(Task *task) {
    switch (SLOT_PTR(Man, task->unk2C)->unk18) {
    case 0:
        func_801336D4(task);
        SLOT_PTR(Man, task->unk2C)->unk18++;
    case 1:
        if (func_80133C58(task)) {
            SLOT_PTR(Man, task->unk2C)->unk18++;
        }
        break;
    case 2:
        if ((SLOT_PTR(Man, task->unk30)->unk84 & 6) || (SLOT_PTR(Man, task->unk30)->unk82 & 0x3C0)) {
            func_8012C9B0(SLOT_PTR(Man, task->unk2C), SLOT_PTR(Man, task->unk30), 0, 4.0f, 0, 2);
        } else {
            func_8012CA7C(SLOT_PTR(void, task->unk2C), SLOT_PTR(void, task->unk30), 0, 0);
        }
        func_8012F660(task, 0);
        break;
    }
}
