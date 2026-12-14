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
    SLOT_OF(Man) unk30;
} Task;

s32 func_8012F660(void *, u16);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012F848 */
void func_8012F848(Man *, s32, s32);
#endif
#ifndef TARGET_PC /* on PC, port_decls.h declares func_80134420 */
void func_80134420(Man *, Man *, s32);
#endif
s32 func_801356A4(void *, void *);

void func_8010E5C8(Task *task) {
    s32 anim;

    switch (SLOT_PTR(Man, task->unk2C)->unk18) {
    case 0:
        anim = 0x2F22;
        if (SLOT_PTR(Man, task->unk30)->unk8A & 1) {
            anim = 0x2F24;
        }
        func_8012F848(SLOT_PTR(Man, task->unk2C), anim, 2);
        func_80134420(SLOT_PTR(Man, task->unk2C), SLOT_PTR(Man, task->unk30), 0);
        SLOT_PTR(Man, task->unk2C)->unk18++;
    case 1:
        func_801356A4(SLOT_PTR(Man, task->unk2C), 0);
        func_8012F660(task, 0);
        break;
    }
}
