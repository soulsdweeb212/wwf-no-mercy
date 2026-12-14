#include "common.h"

typedef struct Man {
    char pad0[0x18];
    s32 unk18;
    char pad1C[0x86];
    s16 unkA2;
} Man;
typedef struct Task {
    char pad0[0x2C];
    SLOT_OF(Man) unk2C;
} Task;

#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012F848 */
void func_8012F848(Man *, s32, s32);
#endif

void func_8011CC08(Task *task) {
    switch (SLOT_PTR(Man, task->unk2C)->unk18) {
    case 0:
        func_8012F848(SLOT_PTR(Man, task->unk2C), 0x2F09, 2);
        if (SLOT_PTR(Man, task->unk2C)->unkA2 < 2) {
            SLOT_PTR(Man, task->unk2C)->unk18++;
            return;
        }
        break;
    case 1:
        func_8012F848(SLOT_PTR(Man, task->unk2C), 0x2F0B, 1);
        break;
    }
}
