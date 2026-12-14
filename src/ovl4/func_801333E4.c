#include "common.h"

typedef struct Man {
    char pad0[0x18];
    s32 unk18;
    char pad1C[0x44];
    s32 unk60;
    char pad64[0x1E];
    u16 unk82;
    u16 unk84;
    char pad86[0x20];
    s16 unkA6;
} Man;

typedef struct Task {
    char pad0[0x2C];
    SLOT_OF(Man) unk2C;
    SLOT_OF(Man) unk30;
} Task;

#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012CA7C */
void func_8012CA7C(Man *, Man *, s32, s32);
#endif
s32 func_8012F660(Task *, s32);
void func_801336D4(Task *);
s32 func_80133C58(Task *);

void func_801333E4(Task *task) {
    s32 n;
    u16 flags;

    SLOT_PTR(Man, task->unk2C)->unk82 |= 0x1000;
    switch (SLOT_PTR(Man, task->unk2C)->unk18) {
    case 0:
        func_801336D4(task);
        if (SLOT_PTR(Man, task->unk2C)->unk84 & 6) {
            SLOT_PTR(Man, task->unk2C)->unk82 = 4;
        }
        SLOT_PTR(Man, task->unk2C)->unk18++;
    case 1:
        if (func_80133C58(task)) {
            SLOT_PTR(Man, task->unk2C)->unk18++;
        }
        break;
    case 2:
        if (!(SLOT_PTR(Man, task->unk2C)->unk84 & 6)) {
            n = 0;
            if (!(SLOT_PTR(Man, task->unk2C)->unk84 & 1) && !(SLOT_PTR(Man, task->unk2C)->unk82 & 0x3C0)) {
                if (SLOT_PTR(Man, task->unk30)->unk60 & 1) {
                    n = 0xC00;
                } else {
                    n = 0x300;
                }
            }
            func_8012CA7C(SLOT_PTR(void, task->unk2C), SLOT_PTR(void, task->unk30), 0, n);
        }
        flags = 0x200;
        switch (SLOT_PTR(Man, task->unk2C)->unkA6) {
        case 0x2E73:
            flags |= 0x4F;
            break;
        case 0x3271:
        case 0x3311:
            flags |= 0x50;
            break;
        case 0x3273:
        case 0x3313:
            flags |= 0x51;
            break;
        case 0x330F:
            flags |= 0x5E;
            break;
        }
        func_8012F660(task, flags);
        break;
    }
}
