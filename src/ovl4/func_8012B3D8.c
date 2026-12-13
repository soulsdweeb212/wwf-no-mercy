#include "common.h"

typedef struct Man {
    char pad0[0x18];
    s32 unk18;
} Man;
typedef struct Task {
    char pad0[0x2C];
    Man *unk2C;
} Task;

void func_800EC880(void *, s32);
s32 func_8012069C(Man *, s32, s32);
void func_80121330(void *, s32, u32);
s32 func_8012A400(Man *);
s32 func_8012F660(void *, u16);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012F848 */
void func_8012F848(Man *, s32, s32);
#endif

void func_8012B3D8(Task *task) {
    s32 hit;

    if (func_8012A400(task->unk2C) == 0) {
        switch (task->unk2C->unk18) {
        case 0:
            func_800EC880(task->unk2C, 0x57);
            func_8012F848(task->unk2C, 0x32C0, 6);
            task->unk2C->unk18++;
            return;
        case 1:
            hit = func_8012069C(task->unk2C, 0, 0x1A);
            if (hit != -1) {
                task->unk2C->unk18++;
                func_80121330(task->unk2C, hit, 1);
            }
        case 2:
            func_8012F660(task, 0);
            break;
        }
    }
}
