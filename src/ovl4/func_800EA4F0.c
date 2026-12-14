#include "common.h"

typedef struct Man {
    char pad0[0x18];
    s32 unk18;
    char pad1C[0x8A];
    s16 unkA6;
} Man;
typedef struct Task {
    char pad0[0x2C];
    SLOT_OF(Man) unk2C;
    SLOT_OF(Man) unk30;
} Task;

#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012C928 */
s32 func_8012C928(void *, f32, u16, s32);
#endif
s32 func_8012F660(void *, u16);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012F848 */
void func_8012F848(Man *, s32, s32);
#endif

void func_800EA4F0(Task *task) {
    func_8012C928(SLOT_PTR(Man, task->unk2C), 1.0f, 0, 2);
    switch (SLOT_PTR(Man, task->unk2C)->unk18) {
    case 0:
        func_8012F848(SLOT_PTR(Man, task->unk2C), SLOT_PTR(Man, task->unk30)->unkA6 + 1, 3);
        SLOT_PTR(Man, task->unk2C)->unk18++;
        break;
    case 1:
        func_8012F660(task, 0x200);
        break;
    }
}
