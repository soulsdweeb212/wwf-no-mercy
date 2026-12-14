#include "common.h"

typedef struct Man {
    char pad0[0x18];
    s32 unk18;
    char pad1C[0x6E];
    u16 unk8A;
} Man;
typedef struct Task {
    char pad0[0x2C];
    SLOT_OF(Man) unk2C;
} Task;

s32 func_8012F660(void *, u16);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012F848 */
void func_8012F848(Man *, s32, s32);
#endif

void func_8010E550(Task *task) {
    s32 anim;

    switch (SLOT_PTR(Man, task->unk2C)->unk18) {
    case 0:
        anim = 0x2E14;
        if (SLOT_PTR(Man, task->unk2C)->unk8A & 4) {
            anim = 0x2E13;
        }
        func_8012F848(SLOT_PTR(Man, task->unk2C), anim, 0);
        SLOT_PTR(Man, task->unk2C)->unk18++;
        break;
    case 1:
        func_8012F660(task, 0);
        break;
    }
}
