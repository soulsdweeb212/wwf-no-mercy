#include "common.h"

typedef struct Man {
    char pad0[0x8C];
    u16 unk8C;
    char pad8E[0x14];
    s16 unkA2;
} Man;
typedef struct Task {
    char pad0[0x2C];
    SLOT_OF(Man) unk2C;
    s32 unk30;
} Task;

void func_800ED6E8(void *);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800EE1E4 */
void func_800EE1E4(void *);
#endif
#ifndef TARGET_PC /* on PC, port_decls.h declares func_801227A4 */
s32 func_801227A4(Man *, Man *, Man *, s32);
#endif
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012CA7C */
u16 func_8012CA7C(void *, s32 *, s32 *, u16);
#endif
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012FFF0 */
void func_8012FFF0(Man *);
#endif

void func_800E9724(Task *task) {
    func_8012CA7C(SLOT_PTR(Man, task->unk2C), SLOT_PTR(void, task->unk30), 0, 0);
    if (SLOT_PTR(Man, task->unk2C)->unkA2 == 1) {
        func_8012FFF0(SLOT_PTR(Man, task->unk2C));
        func_800ED6E8(SLOT_PTR(Man, task->unk2C));
        if (!(SLOT_PTR(Man, task->unk2C)->unk8C & 0x400)) {
            func_801227A4(SLOT_PTR(void, task->unk30), SLOT_PTR(void, task->unk30), SLOT_PTR(Man, task->unk2C), 2);
        }
        SLOT_PTR(Man, task->unk2C)->unk8C &= 0xFBFF;
    }
    func_800EE1E4(SLOT_PTR(void, task->unk2C));
}
