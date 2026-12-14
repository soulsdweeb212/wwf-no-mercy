#include "common.h"

typedef struct Man {
    char pad0[0x14];
    s32 unk14;
    char pad18[0x9C];
    u16 unkB4;
    char padB6[0x236];
    u8 unk2EC;
} Man;
typedef struct Task {
    char pad0[0x2C];
    SLOT_OF(Man) unk2C;
    SLOT_OF(Man) unk30;
} Task;

void func_800EDA98(Task *task) {
    if (SLOT_PTR(Man, task->unk30)->unk14 - 0x31 < 2U) {
        SLOT_PTR(Man, task->unk30)->unkB4 += SLOT_PTR(Man, task->unk2C)->unk2EC;
    }
}
