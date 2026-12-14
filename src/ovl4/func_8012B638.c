#include "common.h"

typedef struct Task {
    char pad0[0x2C];
    s32 unk2C;
} Task;

s32 func_8012A400(void *);
s32 func_8012F660(void *, u16);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012F848 */
void func_8012F848(void *, s32, s32);
#endif

void func_8012B638(Task *task) {
    if (func_8012A400(SLOT_PTR(void, task->unk2C)) == 0) {
        func_8012F848(SLOT_PTR(void, task->unk2C), 0x32C2, 6);
        func_8012F660(task, 0x5C);
    }
}
