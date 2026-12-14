#include "common.h"

typedef struct Man {
    char pad0[0x18];
    s32 unk18;
    char pad1C[0x86];
    s16 unkA2;
    char padA4[2];
    s16 unkA6;
    char padA8[0xA];
    s16 unkB2;
    char padB4[0x58];
    s32 unk10C;
    char pad110[0x188];
    s32 unk298;
} Man;
typedef struct Task {
    char pad0[0x2C];
    SLOT_OF(Man) unk2C;
    SLOT_OF(Man) unk30;
} Task;

#ifndef TARGET_PC /* on PC, port_decls.h declares func_800EB6D4, func_8012CA7C and func_8012E13C */
void func_800EB6D4(Man *, s32);
void func_8012CA7C(Man *, Man *, s32, s32);
s32 func_8012E13C(s32, s32);
#endif
s32 func_8012E294(s32, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012F848 */
void func_8012F848(Man *, s32, s32);
#endif
s32 func_80130364(Task *, s32, s32);

void func_800EAC40(Task *task) {
    func_8012CA7C(SLOT_PTR(Man, task->unk2C), SLOT_PTR(Man, task->unk30), 0, 0);
    switch (SLOT_PTR(Man, task->unk2C)->unk18) {
    case 0:
        SLOT_PTR(Man, task->unk2C)->unkB2 = 0;
        SLOT_PTR(Man, task->unk2C)->unk298 = func_8012E294(SLOT_PTR(Man, task->unk2C)->unk298, SLOT_PTR(Man, task->unk2C)->unk10C) / 20;
        SLOT_PTR(Man, task->unk2C)->unk18++;
    case 1:
        SLOT_PTR(Man, task->unk2C)->unk10C = func_8012E13C(SLOT_PTR(Man, task->unk2C)->unk10C, SLOT_PTR(Man, task->unk2C)->unk298);
        if (SLOT_PTR(Man, task->unk2C)->unkA6 == 0x310D && SLOT_PTR(Man, task->unk2C)->unkA2 <= 0) {
            func_8012F848(SLOT_PTR(Man, task->unk2C), func_80130364(task, 1, 0), 2);
        }
        if (++SLOT_PTR(Man, task->unk2C)->unkB2 > 20) {
            func_800EB6D4(SLOT_PTR(Man, task->unk2C), SLOT_PTR(Man, task->unk2C)->unkA6 == 0x310C ? 0x32 : 1);
        }
        break;
    }
}
