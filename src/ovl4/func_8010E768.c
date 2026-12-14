#include "common.h"

typedef struct Man {
    char pad0[0x18];
    s32 unk18;
    char pad1C[0xD4];
    u8 unkF0;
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

void func_8010E768(Task *task) {
    switch (SLOT_PTR(Man, task->unk2C)->unk18) {
    case 0:
        if (SLOT_PTR(Man, task->unk30)->unkF0 & 6) {
            func_8012F848(SLOT_PTR(Man, task->unk2C), 0x2F33, 3);
            return;
        }
        func_8012F848(SLOT_PTR(Man, task->unk2C), 0x2F2A, 3);
        SLOT_PTR(Man, task->unk2C)->unk18++;
    case 1:
        func_8012F660(task, 0);
        break;
    }
}
