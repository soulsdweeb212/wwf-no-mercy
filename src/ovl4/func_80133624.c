#include "common.h"

typedef struct Man {
    char pad0[0x18];
    s32 unk18;
    char pad1C[0x66];
    u16 unk82;
} Man;

typedef struct Task {
    char pad0[0x2C];
    SLOT_OF(Man) unk2C;
    SLOT_OF(Man) unk30;
} Task;

s32 func_8012F660(Task *, s32);
void func_801336D4(Task *);
s32 func_80133C58(Task *);

void func_80133624(Task *task) {
    SLOT_PTR(Man, task->unk2C)->unk82 |= 0x1000;
    switch (SLOT_PTR(Man, task->unk2C)->unk18) {
    case 0:
        func_801336D4(task);
        SLOT_PTR(Man, task->unk2C)->unk18++;
    case 1:
        if (func_80133C58(task)) {
            SLOT_PTR(Man, task->unk2C)->unk18++;
        }
        break;
    case 2:
        func_8012F660(task, 0x200);
        break;
    }
}
