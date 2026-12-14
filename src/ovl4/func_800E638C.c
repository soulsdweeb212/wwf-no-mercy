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

#ifndef TARGET_PC /* on PC, port_decls.h declares func_800EB6D4 and func_8012C928 */
void func_800EB6D4(void *, s32);
s32 func_8012C928(void *, f32, u16, s32);
#endif
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012F848 */
void func_8012F848(Man *, s32, s32);
#endif
void func_80137FD0(void *);

void func_800E638C(Task *task) {
    func_8012C928(SLOT_PTR(Man, task->unk2C), 2.0f, 0, 0xFFFFE);
    func_80137FD0(SLOT_PTR(Man, task->unk2C));
    switch (SLOT_PTR(Man, task->unk2C)->unk18) {
    case 0:
        func_8012F848(SLOT_PTR(Man, task->unk2C), 0x2E64, 2);
        SLOT_PTR(Man, task->unk2C)->unk18++;
        break;
    case 1:
        if (SLOT_PTR(Man, task->unk2C)->unkA2 <= 0) {
            func_800EB6D4(SLOT_PTR(Man, task->unk2C), 1);
        }
        break;
    }
}
