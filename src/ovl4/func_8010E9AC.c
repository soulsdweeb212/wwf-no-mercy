#include "common.h"

typedef struct Task {
    char pad0[0x2C];
    s32 unk2C;
} Task;

s32 func_8012F660(void *, u16);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012F848 */
void func_8012F848(void *, s32, s32);
#endif

void func_8010E9AC(Task *task) {
    func_8012F848(SLOT_PTR(void, task->unk2C), 0x3151, 3);
    func_8012F660(task, 0xA4D);
}
