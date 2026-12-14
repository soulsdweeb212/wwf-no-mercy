#include "common.h"

typedef struct Man {
    char pad0[0x18];
    s32 unk18;
} Man;
typedef struct Task {
    char pad0[0x2C];
    SLOT_OF(Man) unk2C;
} Task;

void func_800EC880(void *, s32);
s32 func_8012069C(Man *, s32, s32);
void func_80121330(void *, s32, u32);
void func_80122B18(Man *);
s32 func_8012F660(void *, u16);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012F848 */
void func_8012F848(Man *, s32, s32);
#endif
#ifndef TARGET_PC /* on PC, port_decls.h declares func_80142E24 */
s32 func_80142E24(void *);
#endif

void func_801240F4(Task *task) {
    s32 hit;

    switch (SLOT_PTR(Man, task->unk2C)->unk18) {
    case 0:
        func_8012F848(SLOT_PTR(void, task->unk2C), func_80142E24(SLOT_PTR(void, task->unk2C)) * 5 + 0x30CC, 1);
        func_800EC880(SLOT_PTR(void, task->unk2C), 0x6D);
        SLOT_PTR(Man, task->unk2C)->unk18++;
    case 1:
        hit = func_8012069C(SLOT_PTR(Man, task->unk2C), 0, 3);
        if (hit != -1) {
            SLOT_PTR(Man, task->unk2C)->unk18++;
            func_80121330(SLOT_PTR(void, task->unk2C), hit, 0x400);
        }
    case 2:
        func_80122B18(SLOT_PTR(Man, task->unk2C));
        func_8012F660(task, 0);
        break;
    }
}
