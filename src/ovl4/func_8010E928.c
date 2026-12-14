#include "common.h"

typedef struct Man {
    char pad0[0x18];
    s32 unk18;
} Man;
typedef struct Task {
    char pad0[0x2C];
    SLOT_OF(Man) unk2C;
    s32 unk30;
} Task;

s32 func_8012F660(void *, u16);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012F848 */
void func_8012F848(Man *, s32, s32);
#endif
#ifndef TARGET_PC /* on PC, port_decls.h declares func_80134420 */
void func_80134420(Man *, Man *, s32);
#endif
s32 func_801356A4(void *, void *);

void func_8010E928(Task *task) {
    switch (SLOT_PTR(Man, task->unk2C)->unk18) {
    case 0:
        func_8012F848(SLOT_PTR(Man, task->unk2C), 0x2F2D, 2);
        func_80134420(SLOT_PTR(Man, task->unk2C), SLOT_PTR(void, task->unk30), 0);
        SLOT_PTR(Man, task->unk2C)->unk18++;
    case 1:
        func_801356A4(SLOT_PTR(Man, task->unk2C), 0);
        func_8012F660(task, 0);
        break;
    }
}
