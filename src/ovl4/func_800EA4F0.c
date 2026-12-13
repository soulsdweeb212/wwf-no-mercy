#include "common.h"

typedef struct Man {
    char pad0[0x18];
    s32 unk18;
    char pad1C[0x8A];
    s16 unkA6;
} Man;
typedef struct Task {
    char pad0[0x2C];
    Man *unk2C;
    Man *unk30;
} Task;

#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012C928 */
s32 func_8012C928(void *, f32, u16, s32);
#endif
s32 func_8012F660(void *, u16);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012F848 */
void func_8012F848(Man *, s32, s32);
#endif

void func_800EA4F0(Task *task) {
    func_8012C928(task->unk2C, 1.0f, 0, 2);
    switch (task->unk2C->unk18) {
    case 0:
        func_8012F848(task->unk2C, task->unk30->unkA6 + 1, 3);
        task->unk2C->unk18++;
        break;
    case 1:
        func_8012F660(task, 0x200);
        break;
    }
}
