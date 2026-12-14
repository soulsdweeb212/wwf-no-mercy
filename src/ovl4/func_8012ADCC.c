#include "common.h"

typedef struct Man {
    char pad0[0x48];
    s32 unk48;
    char pad4C[0x36];
    u16 unk82;
} Man;
typedef struct Task {
    char pad0[0x2C];
    SLOT_OF(Man) unk2C;
} Task;

s32 func_8012A400(Man *);
s32 func_8012F660(void *, u16);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012F848 */
void func_8012F848(Man *, s32, s32);
#endif

void func_8012ADCC(Task *task) {
    if (func_8012A400(SLOT_PTR(Man, task->unk2C)) == 0) {
        func_8012F848(SLOT_PTR(void, task->unk2C), 0x32BC, 6);
        if (func_8012F660(task, 0) != 0) {
            SLOT_PTR(Man, task->unk2C)->unk48--;
            SLOT_PTR(Man, task->unk2C)->unk82 &= 0xFFEF;
        }
    }
}
