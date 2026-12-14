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

#ifndef TARGET_PC /* on PC, port_decls.h declares func_800EE1E4 and func_8012CA7C */
void func_800EE1E4(void *);
u16 func_8012CA7C(void *, void *, s32 *, u16);
#endif
s32 func_8012F660(void *, u16);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012F848 */
void func_8012F848(Man *, s32, s32);
#endif
#ifndef TARGET_PC /* on PC, port_decls.h declares func_80134420 */
void func_80134420(Man *, Man *, s32);
#endif
s32 func_801356A4(void *, void *);

void func_8012A034(Task *task) {
    func_8012CA7C(SLOT_PTR(void, task->unk2C), SLOT_PTR(void, task->unk30), 0, 0);
    switch (SLOT_PTR(Man, task->unk2C)->unk18) {
    case 0:
        func_80134420(SLOT_PTR(void, task->unk2C), SLOT_PTR(void, task->unk30), 0);
        func_8012F848(SLOT_PTR(void, task->unk2C), SLOT_PTR(Man, task->unk30)->unkA6 + 1, 2);
        SLOT_PTR(Man, task->unk2C)->unk18++;
    case 1:
        if (func_801356A4(SLOT_PTR(void, task->unk2C), 0) != 0) {
            SLOT_PTR(Man, task->unk2C)->unk18++;
            return;
        }
        break;
    case 2:
        func_800EE1E4(SLOT_PTR(void, task->unk2C));
        func_8012F660(task, 0x7A00);
        break;
    }
}
